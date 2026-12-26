#ifndef PARAZIT_REPORT_STORE_H
#define PARAZIT_REPORT_STORE_H
#include <bgame/parazit_report_rules.h>
#include <sqlite3/sqlite3.h>
#include <vector>

namespace parazit {
struct PlayerReport {
    int64_t id = 0, created = 0, updated = 0;
    int reporter = 0, target = 0, category = 0, status = 0, matchSeconds = 0;
    std::string reporterName, targetName, map, description;
};
enum class ReportInsert { Saved, Limited, Error };
constexpr char ReportSchema[] =
    "CREATE TABLE IF NOT EXISTS player_reports ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,reporter INTEGER NOT NULL,target INTEGER NOT NULL,"
    "category INTEGER NOT NULL CHECK(category BETWEEN 1 AND 5),"
    "reporter_name TEXT NOT NULL,target_name TEXT NOT NULL,map TEXT NOT NULL,"
    "match_seconds INTEGER NOT NULL,description TEXT NOT NULL,created INTEGER NOT NULL,"
    "status INTEGER NOT NULL DEFAULT 0 CHECK(status BETWEEN 0 AND 3),updated INTEGER NOT NULL,"
    "reviewer INTEGER NOT NULL DEFAULT 0,CHECK(reporter<>target));"
    "CREATE INDEX IF NOT EXISTS player_reports_reporter_time ON player_reports(reporter,created);"
    "CREATE INDEX IF NOT EXISTS player_reports_time ON player_reports(created);"
    "CREATE INDEX IF NOT EXISTS player_reports_target ON player_reports(target);"
    "CREATE TRIGGER IF NOT EXISTS clear_player_reports AFTER DELETE ON users BEGIN "
    "DELETE FROM player_reports WHERE reporter=OLD.id OR target=OLD.id;"
    "UPDATE player_reports SET reviewer=0 WHERE reviewer=OLD.id; END;";

inline bool ReportPrune(sqlite3* db, int64_t now) {
    if (!db || now <= 0) return false;
    sqlite3_stmt* s = nullptr;
    bool ok = sqlite3_prepare_v2(db, "DELETE FROM player_reports WHERE created < ?1", -1, &s, nullptr) == SQLITE_OK;
    if (ok) ok = sqlite3_bind_int64(s, 1, now - 90LL * 86400) == SQLITE_OK && sqlite3_step(s) == SQLITE_DONE;
    sqlite3_finalize(s);
    return ok;
}
inline ReportInsert StorePlayerReport(sqlite3* db, PlayerReport& row) {
    if (!db || row.reporter <= 0 || row.target <= 0 || row.reporter == row.target ||
        !ReportCategory(row.category) || row.created <= 0 || row.matchSeconds < 0 ||
        row.reporterName.empty() || row.targetName.empty() || row.map.empty()) return ReportInsert::Error;
    row.reporterName = ReportClean(row.reporterName.c_str(), 64);
    row.targetName = ReportClean(row.targetName.c_str(), 64);
    row.map = ReportClean(row.map.c_str(), 64);
    row.description = ReportClean(row.description.c_str(), ReportDescriptionMax);
    if (row.reporterName.empty() || row.targetName.empty() || row.map.empty()) return ReportInsert::Error;
    // One atomic statement enforces persisted cooldown, duplicate window and daily quota across reconnects.
    const char* sql = "INSERT INTO player_reports(reporter,target,category,reporter_name,target_name,map,"
        "match_seconds,description,created,updated) SELECT ?1,?2,?3,?4,?5,?6,?7,?8,?9,?9 "
        "WHERE EXISTS(SELECT 1 FROM users WHERE id=?1) AND EXISTS(SELECT 1 FROM users WHERE id=?2) "
        "AND NOT EXISTS(SELECT 1 FROM player_reports WHERE reporter=?1 AND created>?9-60) "
        "AND NOT EXISTS(SELECT 1 FROM player_reports WHERE reporter=?1 AND target=?2 AND category=?3 AND created>?9-600) "
        "AND (SELECT count(*) FROM player_reports WHERE reporter=?1 AND created>?9-86400)<10";
    sqlite3_stmt* s = nullptr;
    bool ok = sqlite3_prepare_v2(db, sql, -1, &s, nullptr) == SQLITE_OK;
    if (ok) {
        ok = sqlite3_bind_int(s,1,row.reporter)==SQLITE_OK && sqlite3_bind_int(s,2,row.target)==SQLITE_OK &&
            sqlite3_bind_int(s,3,row.category)==SQLITE_OK &&
            sqlite3_bind_text(s,4,row.reporterName.c_str(),-1,SQLITE_TRANSIENT)==SQLITE_OK &&
            sqlite3_bind_text(s,5,row.targetName.c_str(),-1,SQLITE_TRANSIENT)==SQLITE_OK &&
            sqlite3_bind_text(s,6,row.map.c_str(),-1,SQLITE_TRANSIENT)==SQLITE_OK &&
            sqlite3_bind_int(s,7,row.matchSeconds)==SQLITE_OK &&
            sqlite3_bind_text(s,8,row.description.c_str(),-1,SQLITE_TRANSIENT)==SQLITE_OK &&
            sqlite3_bind_int64(s,9,row.created)==SQLITE_OK && sqlite3_step(s)==SQLITE_DONE;
    }
    const bool saved = ok && sqlite3_changes(db) == 1;
    if (saved) row.id = sqlite3_last_insert_rowid(db);
    sqlite3_finalize(s);
    if (saved) ReportPrune(db, row.created);
    return !ok ? ReportInsert::Error : saved ? ReportInsert::Saved : ReportInsert::Limited;
}
inline bool ReadPlayerReports(sqlite3* db, int owner, int64_t before, int64_t now, std::vector<PlayerReport>& rows) {
    rows.clear();
    if (!db || owner < 0 || before < 0 || now <= 0) return false;
    sqlite3_stmt* s = nullptr;
    bool ok = sqlite3_prepare_v2(db, "SELECT id,reporter_name,target_name,category,map,match_seconds,description,created,status,updated "
        "FROM player_reports WHERE (?1=0 OR reporter=?1) AND (?2=0 OR id<?2) AND created>=?3 ORDER BY id DESC LIMIT 10",
        -1,&s,nullptr)==SQLITE_OK;
    if (ok) ok = sqlite3_bind_int(s,1,owner)==SQLITE_OK && sqlite3_bind_int64(s,2,before)==SQLITE_OK &&
        sqlite3_bind_int64(s,3,now-90LL*86400)==SQLITE_OK;
    int rc = SQLITE_ERROR;
    auto str = [&](int col) { const auto* p = sqlite3_column_text(s,col); return p ? std::string(reinterpret_cast<const char*>(p)) : std::string(); };
    while (ok && (rc=sqlite3_step(s))==SQLITE_ROW) {
        PlayerReport r;
        r.id=sqlite3_column_int64(s,0); r.reporterName=str(1); r.targetName=str(2);
        r.category=sqlite3_column_int(s,3); r.map=str(4); r.matchSeconds=sqlite3_column_int(s,5);
        r.description=str(6); r.created=sqlite3_column_int64(s,7); r.status=sqlite3_column_int(s,8); r.updated=sqlite3_column_int64(s,9);
        rows.push_back(r);
    }
    sqlite3_finalize(s);
    if (!ok || rc!=SQLITE_DONE) { rows.clear(); return false; }
    return true;
}
// Full recent history for authorized reviewer CSV export. Bounded to keep
// files, memory and blocking query time predictable.
inline bool ReadPlayerReportsForExport(sqlite3* db, int64_t since, int limit, std::vector<PlayerReport>& rows) {
    rows.clear();
    if (!db || since < 0 || limit <= 0) return false;
    limit = limit < 10 ? 10 : limit > 5000 ? 5000 : limit;
    sqlite3_stmt* s = nullptr;
    bool ok = sqlite3_prepare_v2(db, "SELECT id,reporter_name,target_name,category,map,match_seconds,description,created,status,updated "
        "FROM player_reports WHERE created>=?1 ORDER BY id DESC LIMIT ?2", -1, &s, nullptr) == SQLITE_OK;
    if (ok) ok = sqlite3_bind_int64(s, 1, since) == SQLITE_OK && sqlite3_bind_int(s, 2, limit) == SQLITE_OK;
    int rc = SQLITE_ERROR;
    auto str = [&](int col) { const auto* p = sqlite3_column_text(s, col); return p ? std::string(reinterpret_cast<const char*>(p)) : std::string(); };
    while (ok && (rc = sqlite3_step(s)) == SQLITE_ROW) {
        PlayerReport r;
        r.id = sqlite3_column_int64(s, 0); r.reporterName = str(1); r.targetName = str(2);
        r.category = sqlite3_column_int(s, 3); r.map = str(4); r.matchSeconds = sqlite3_column_int(s, 5);
        r.description = str(6); r.created = sqlite3_column_int64(s, 7); r.status = sqlite3_column_int(s, 8);
        r.updated = sqlite3_column_int64(s, 9);
        rows.push_back(r);
    }
    sqlite3_finalize(s);
    if (!ok || rc != SQLITE_DONE) { rows.clear(); return false; }
    return true;
}
// Aggregate cheating-allegation counts only; no reporter names, text or IDs.
struct ReportReviewCounts { int64_t status[4]; };
inline bool CountTargetCheatingReports(sqlite3* db, int target, int64_t now, ReportReviewCounts& counts) {
    counts = {};
    if (!db || target <= 0 || now <= 0) return false;
    sqlite3_stmt* s = nullptr;
    bool ok = sqlite3_prepare_v2(db, "SELECT status, count(*) FROM player_reports "
        "WHERE target=?1 AND category=1 AND created>=?2 GROUP BY status", -1, &s, nullptr)==SQLITE_OK;
    if (ok) ok=sqlite3_bind_int(s,1,target)==SQLITE_OK &&
        sqlite3_bind_int64(s,2,now-90LL*86400)==SQLITE_OK;
    int rc=SQLITE_ERROR;
    while (ok && (rc=sqlite3_step(s))==SQLITE_ROW) {
        const int status=sqlite3_column_int(s,0);
        if (!ReportStatus(status)) { ok=false; break; }
        counts.status[status]=sqlite3_column_int64(s,1);
    }
    sqlite3_finalize(s);
    if (!ok || rc!=SQLITE_DONE) { counts={}; return false; }
    return true;
}
inline bool UpdatePlayerReport(sqlite3* db, int64_t id, int reviewer, int status, int64_t now) {
    if (!db || id<=0 || reviewer<=0 || !ReportStatus(status) || now<=0) return false;
    sqlite3_stmt* s=nullptr;
    bool ok=sqlite3_prepare_v2(db,"UPDATE player_reports SET status=?1,reviewer=?2,updated=?3 "
        "WHERE id=?4 AND created>=?3-7776000 AND EXISTS(SELECT 1 FROM users WHERE id=?2)",-1,&s,nullptr)==SQLITE_OK;
    if (ok) ok=sqlite3_bind_int(s,1,status)==SQLITE_OK && sqlite3_bind_int(s,2,reviewer)==SQLITE_OK &&
        sqlite3_bind_int64(s,3,now)==SQLITE_OK && sqlite3_bind_int64(s,4,id)==SQLITE_OK &&
        sqlite3_step(s)==SQLITE_DONE && sqlite3_changes(db)==1;
    sqlite3_finalize(s);
    return ok;
}
}
#endif
