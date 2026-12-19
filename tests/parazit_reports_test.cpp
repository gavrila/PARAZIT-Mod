#include "../src/game/parazit_report_store.h"
#include <cassert>
#include <climits>
#include <iostream>

using namespace parazit;
static void exec(sqlite3* db, const char* sql) {
    assert(sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == SQLITE_OK);
}
static PlayerReport row(int reporter, int target, int category, int64_t now) {
    PlayerReport r;
    r.reporter = reporter; r.target = target; r.category = category; r.created = now;
    r.reporterName = "^1Alice"; r.targetName = "^4Bob"; r.map = "testmap";
    r.description = "test \"quote\"; \\path\nnext";
    r.matchSeconds = 12;
    return r;
}
int main() {
    int64_t n = -1;
    assert(ReportNumber("0", 0, n) && n == 0);
    assert(ReportNumber("4294967295", UINT32_MAX, n) && n == UINT32_MAX);
    assert(ReportNumber("9223372036854775807", INT64_MAX, n) && n == INT64_MAX);
    for (const char* bad : {"", "-1", "+1", "1.0", "1 ", "9223372036854775808", "00009"})
        assert(!ReportNumber(bad, 8, n));
    assert(!ReportCategory(0) && !ReportCategory(6) && !ReportStatus(4));
    assert(ReportClean("^1A;B\"C\\D\nE", 64) == "A B C D E");
    assert(ReportClean("abcdef", 3) == "abc");
    assert(ReportNameHash("Alice") != ReportNameHash("Bob"));
    sqlite3* db = nullptr;
    assert(sqlite3_open(":memory:", &db) == SQLITE_OK);
    // Migrate a database with existing users; repeat safely.
    exec(db, "CREATE TABLE users(id INTEGER PRIMARY KEY);INSERT INTO users VALUES(1),(2),(3),(4);");
    exec(db, ReportSchema); exec(db, ReportSchema);
    const int64_t now = 1700000000;
    auto r = row(1,2,1,now);
    assert(StorePlayerReport(db,r) == ReportInsert::Saved && r.id > 0);
    const auto first = r.id;
    assert(r.reporterName == "Alice" && r.targetName == "Bob");
    auto same = row(1,2,1,now+60);
    assert(StorePlayerReport(db,same) == ReportInsert::Limited);
    same.created = now+600;
    assert(StorePlayerReport(db,same) == ReportInsert::Saved);
    auto cooldown = row(1,3,2,now+601);
    assert(StorePlayerReport(db,cooldown) == ReportInsert::Limited);
    auto other = row(2,1,1,now+601);
    assert(StorePlayerReport(db,other) == ReportInsert::Saved);
    auto invalid = row(1,1,1,now+700);
    assert(StorePlayerReport(db,invalid) == ReportInsert::Error);
    invalid = row(1,99,1,now+700);
    assert(StorePlayerReport(db,invalid) != ReportInsert::Saved);
    invalid = row(3,2,6,now+700);
    assert(StorePlayerReport(db,invalid) == ReportInsert::Error);
    for (int i=0;i<8;i++) {
        auto extra = row(1,3,2,now+1200+600*i);
        assert(StorePlayerReport(db,extra) == ReportInsert::Saved);
    }
    auto quota = row(1,4,5,now+6000);
    assert(StorePlayerReport(db,quota) == ReportInsert::Limited);
    std::vector<PlayerReport> rows;
    assert(ReadPlayerReports(db,1,0,now+6000,rows) && rows.size()==10);
    for (const auto& entry : rows) assert(entry.reporterName=="Alice");
    assert(ReadPlayerReports(db,2,0,now+6000,rows) && rows.size()==1 && rows[0].id==other.id);
    assert(ReadPlayerReports(db,0,0,now+6000,rows) && rows.size()==10);
    assert(ReadPlayerReports(db,0,rows.back().id,now+6000,rows) && rows.size()==1 && rows[0].id==first);
    ReportReviewCounts counts = {};
    assert(CountTargetCheatingReports(db,2,now+6000,counts) && counts.status[0]==2);
    assert(CountTargetCheatingReports(db,3,now+6000,counts) && counts.status[0]==0); // category 2 omitted
    assert(!CountTargetCheatingReports(db,0,now+6000,counts));
    assert(!UpdatePlayerReport(db,first,99,1,now+6000));
    assert(!UpdatePlayerReport(db,first,3,9,now+6000));
    assert(UpdatePlayerReport(db,first,3,2,now+6000));
    assert(CountTargetCheatingReports(db,2,now+6000,counts) && counts.status[0]==1 && counts.status[2]==1);
    assert(CountTargetCheatingReports(db,2,now+100LL*86400,counts) && counts.status[0]==0 && counts.status[2]==0);
    assert(ReadPlayerReports(db,1,first+1,now+6000,rows) && rows.size()==1 && rows[0].status==2);
    exec(db,"DELETE FROM users WHERE id=2;");
    assert(CountTargetCheatingReports(db,2,now+6000,counts) && counts.status[0]==0 && counts.status[2]==0);
    assert(ReadPlayerReports(db,2,0,now+6000,rows) && rows.empty());
    assert(ReadPlayerReports(db,1,first+1,now+6000,rows) && rows.empty());
    assert(ReportPrune(db,now+100LL*86400));
    assert(ReadPlayerReports(db,0,0,now+100LL*86400,rows) && rows.empty());
    sqlite3_stmt* check=nullptr;
    assert(sqlite3_prepare_v2(db,"SELECT count(*) FROM player_reports",-1,&check,nullptr)==SQLITE_OK);
    assert(sqlite3_step(check)==SQLITE_ROW && sqlite3_column_int(check,0)==0);
    sqlite3_finalize(check);
    sqlite3_close(db);
    std::cout << "Player report storage and sanitization passed\n";
}
