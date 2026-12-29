#include <algorithm>
#include <array>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <bgame/impl.h>
#include "parazit_database.h"
#include "parazit_roadmap_rules.h"

namespace parazit {

///////////////////////////////////////////////////////////////////////////////

Database::Database() : db(nullptr), isOpen(false) {
}

Database::~Database() {
    close();
}

int Database::mapPopularity(const char* map) {
    if (!isOpen) return 0;
    sqlite3_stmt* statement = nullptr;
    int score = 0;
    if (sqlite3_prepare_v2(db, "SELECT votes FROM map_popularity WHERE map=? COLLATE NOCASE",
                           -1, &statement, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(statement, 1, map, -1, SQLITE_TRANSIENT);
        if (sqlite3_step(statement) == SQLITE_ROW) score = sqlite3_column_int(statement, 0);
    }
    sqlite3_finalize(statement);
    return score;
}

void Database::addMapVotes(const char* map, int votes) {
    if (!isOpen || votes <= 0) return;
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "INSERT INTO map_popularity VALUES (?,?) "
                           "ON CONFLICT(map) DO UPDATE SET votes=min(100,votes+excluded.votes)",
                           -1, &statement, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(statement, 1, map, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 2, votes);
        sqlite3_step(statement);
    }
    sqlite3_finalize(statement);
}

bool Database::savePlayerTotals(const std::map<int, PlayerTotals>& pending) {
    if (!isOpen || !executeSQL("BEGIN IMMEDIATE;")) return false;
    if (savePlayerTotalsRows(pending) && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::savePlayerTotalsRows(const std::map<int, PlayerTotals>& pending) {
    const char* sql =
        "INSERT INTO player_stats SELECT id,?,?,?,?,?,?,?,?,?,? FROM users WHERE id=? "
        "ON CONFLICT(user_id) DO UPDATE SET kills=kills+excluded.kills,deaths=deaths+excluded.deaths,"
        "headshots=headshots+excluded.headshots,hits=hits+excluded.hits,shots=shots+excluded.shots,"
        "xp=xp+excluded.xp,play_ms=play_ms+excluded.play_ms,wins=wins+excluded.wins,"
        "losses=losses+excluded.losses,objectives=objectives+excluded.objectives;";
    sqlite3_stmt* statement = nullptr;
    bool ok = sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) == SQLITE_OK;
    for (const auto& entry : pending) {
        if (!ok) break;
        for (int i = 0; i < PlayerTotals::Count; ++i) {
            sqlite3_bind_int64(statement, i + 1, entry.second.values[i]);
        }
        sqlite3_bind_int(statement, PlayerTotals::Count + 1, entry.first);
        ok = sqlite3_step(statement) == SQLITE_DONE;
        sqlite3_reset(statement);
    }
    sqlite3_finalize(statement);
    return ok;
}

bool Database::readPlayerTotals(int userId, PlayerTotals& totals) {
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "SELECT kills,deaths,headshots,hits,shots,xp,play_ms,wins,losses,objectives "
                      "FROM player_stats WHERE user_id=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    totals = {};
    const int result = sqlite3_step(statement);
    if (result == SQLITE_ROW) {
        for (int i = 0; i < PlayerTotals::Count; ++i) totals.values[i] = sqlite3_column_int64(statement, i);
    }
    sqlite3_finalize(statement);
    return result == SQLITE_ROW || result == SQLITE_DONE;
}

namespace {
constexpr int64_t daySeconds = 86400;
constexpr int pairDailyLimit = 3;
constexpr int pairCooldownSeconds = 60;

// Unix day zero was Thursday. Weeks start at 00:00 UTC on Monday.
int64_t weekOf(int64_t day) { return (day + 3) / 7; }
}

bool Database::recordProgressKill(int userId, int victimId, int64_t now) {
    if (!isOpen || !executeSQL("BEGIN IMMEDIATE;")) return false;
    const int64_t day = now / daySeconds;
    sqlite3_stmt* statement = nullptr;
    const char* pairSql =
        "INSERT INTO progression_pairs VALUES(?,?,?,1,?) "
        "ON CONFLICT(player,victim) DO UPDATE SET day=excluded.day,"
        "kills=CASE WHEN day=excluded.day THEN kills+1 ELSE 1 END,last_kill=excluded.last_kill "
        "WHERE excluded.day>=day AND excluded.last_kill>=last_kill+? "
        "AND (excluded.day>day OR kills<?);";
    bool ok = sqlite3_prepare_v2(db, pairSql, -1, &statement, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_int(statement, 2, victimId);
        sqlite3_bind_int64(statement, 3, day);
        sqlite3_bind_int64(statement, 4, now);
        sqlite3_bind_int(statement, 5, pairCooldownSeconds);
        sqlite3_bind_int(statement, 6, pairDailyLimit);
        ok = sqlite3_step(statement) == SQLITE_DONE;
    }
    const bool credited = ok && sqlite3_changes(db) == 1;
    sqlite3_finalize(statement);
    if (credited) {
        statement = nullptr;
        const char* sql =
            "INSERT INTO player_progress VALUES(?,1,?,1,?,1) ON CONFLICT(player) DO UPDATE SET "
            "kills=kills+1, daily=CASE WHEN day=excluded.day THEN daily+1 WHEN day<excluded.day THEN 1 ELSE daily END,"
            "day=max(day,excluded.day), weekly=CASE WHEN week=excluded.week THEN weekly+1 "
            "WHEN week<excluded.week THEN 1 ELSE weekly END,week=max(week,excluded.week);";
        ok = sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) == SQLITE_OK;
        if (ok) {
            sqlite3_bind_int(statement, 1, userId);
            sqlite3_bind_int64(statement, 2, day);
            sqlite3_bind_int64(statement, 3, weekOf(day));
            ok = sqlite3_step(statement) == SQLITE_DONE;
        }
        sqlite3_finalize(statement);
    }
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::readPlayerProgress(int userId, int64_t now, PlayerProgress& progress) {
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "SELECT COALESCE(p.kills,0),CASE WHEN p.day=? THEN p.daily ELSE 0 END,"
                      "CASE WHEN p.week=? THEN p.weekly ELSE 0 END,COALESCE(c.avatar,0),"
                      "COALESCE(c.title,u.title,'') FROM users u "
                      "LEFT JOIN player_progress p ON p.player=u.id "
                      "LEFT JOIN player_cosmetics c ON c.player=u.id WHERE u.id=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    const int64_t day = now / daySeconds;
    sqlite3_bind_int64(statement, 1, day);
    sqlite3_bind_int64(statement, 2, weekOf(day));
    sqlite3_bind_int(statement, 3, userId);
    progress = {};
    const int result = sqlite3_step(statement);
    if (result == SQLITE_ROW) {
        progress.kills = sqlite3_column_int64(statement, 0);
        progress.daily = sqlite3_column_int64(statement, 1);
        progress.weekly = sqlite3_column_int64(statement, 2);
        progress.avatar = sqlite3_column_int(statement, 3);
        progress.title = reinterpret_cast<const char*>(sqlite3_column_text(statement, 4));
    }
    sqlite3_finalize(statement);
    return result == SQLITE_ROW || result == SQLITE_DONE;
}

bool Database::setPlayerProfile(int userId, int avatar, const char* title, int privacyMask) {
    if (!isOpen) return false;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "INSERT INTO player_cosmetics VALUES(?,?,?) ON CONFLICT(player) "
                      "DO UPDATE SET avatar=excluded.avatar,title=excluded.title;";
    bool ok = sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_int(statement, 2, avatar);
        sqlite3_bind_text(statement, 3, title, -1, SQLITE_TRANSIENT);
        ok = sqlite3_step(statement) == SQLITE_DONE;
    }
    sqlite3_finalize(statement);
    if (ok && privacyMask >= 0) ok = setPlayerPrivacy(userId, privacyMask);
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::readPlayerMeta(int userId, PlayerMeta& meta) {
    meta = {};
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT prestige,privacy_mask FROM player_meta WHERE user_id=?;",
                           -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    const int result = sqlite3_step(statement);
    if (result == SQLITE_ROW) {
        meta.prestige = (std::max)(0, sqlite3_column_int(statement, 0));
        meta.privacyMask = sqlite3_column_int(statement, 1) & 3;
    }
    sqlite3_finalize(statement);
    return result == SQLITE_ROW || result == SQLITE_DONE;
}

bool Database::setPlayerPrivacy(int userId, int privacyMask) {
    if (!isOpen) return false;
    privacyMask &= 3;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "INSERT INTO player_meta(user_id,prestige,privacy_mask,updated_at) VALUES(?,0,?,?) "
                      "ON CONFLICT(user_id) DO UPDATE SET privacy_mask=excluded.privacy_mask,updated_at=excluded.updated_at;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    sqlite3_bind_int(statement, 2, privacyMask);
    sqlite3_bind_int64(statement, 3, static_cast<int64_t>(time(nullptr)));
    const bool ok = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    return ok;
}

bool Database::claimPrestige(int userId, int64_t pointsPerPrestige, int& outPrestige, int64_t now) {
    outPrestige = 0;
    if (!isOpen || pointsPerPrestige <= 0) return false;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    bool ok = true;
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "INSERT OR IGNORE INTO player_meta(user_id,prestige,privacy_mask,updated_at) VALUES(?,0,0,?);",
                           -1, &statement, nullptr) != SQLITE_OK) ok = false;
    if (ok) {
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_int64(statement, 2, now);
        ok = sqlite3_step(statement) == SQLITE_DONE;
    }
    sqlite3_finalize(statement);
    if (ok) {
        statement = nullptr;
        const char* sql = "UPDATE player_meta SET prestige=prestige+1,updated_at=? WHERE user_id=? "
                          "AND prestige < (SELECT COALESCE(kills,0) FROM player_progress WHERE player=?) / ?;";
        ok = sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) == SQLITE_OK;
        if (ok) {
            sqlite3_bind_int64(statement, 1, now);
            sqlite3_bind_int(statement, 2, userId);
            sqlite3_bind_int(statement, 3, userId);
            sqlite3_bind_int64(statement, 4, pointsPerPrestige);
            ok = sqlite3_step(statement) == SQLITE_DONE && sqlite3_changes(db) == 1;
        }
        sqlite3_finalize(statement);
    }
    statement = nullptr;
    if (ok && sqlite3_prepare_v2(db, "SELECT prestige FROM player_meta WHERE user_id=?;",
                                 -1, &statement, nullptr) == SQLITE_OK) {
        sqlite3_bind_int(statement, 1, userId);
        if (sqlite3_step(statement) == SQLITE_ROW) outPrestige = sqlite3_column_int(statement, 0);
    }
    sqlite3_finalize(statement);
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::addPlayerAssists(int userId, int64_t count) {
    if (!isOpen || count <= 0) return false;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "INSERT INTO player_records(user_id,assists,updated_at) VALUES(?,?,?) "
                      "ON CONFLICT(user_id) DO UPDATE SET assists=assists+excluded.assists,updated_at=excluded.updated_at;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    sqlite3_bind_int64(statement, 2, count);
    sqlite3_bind_int64(statement, 3, static_cast<int64_t>(time(nullptr)));
    const bool ok = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    return ok;
}

bool Database::recordWeaponStats(int userId, const std::vector<WeaponStatDelta>& deltas) {
    if (!isOpen || deltas.empty() || !executeSQL("BEGIN IMMEDIATE;")) return false;
    if (recordWeaponStatsRows(userId, deltas) && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::recordWeaponStatsRows(int userId, const std::vector<WeaponStatDelta>& deltas) {
    sqlite3_stmt* statement = nullptr;
    const char* sql = "INSERT INTO player_weapon_stats(user_id,weapon,kills,headshots,hits,shots) VALUES(?,?,?,?,?,?) "
                      "ON CONFLICT(user_id,weapon) DO UPDATE SET kills=kills+excluded.kills,"
                      "headshots=headshots+excluded.headshots,hits=hits+excluded.hits,shots=shots+excluded.shots;";
    bool ok = sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) == SQLITE_OK;
    for (const auto& delta : deltas) {
        if (!ok) break;
        if (delta.weapon.empty() || delta.weapon.size() > 32 ||
            delta.kills < 0 || delta.headshots < 0 || delta.hits < 0 || delta.shots < 0) continue;
        if (!delta.kills && !delta.headshots && !delta.hits && !delta.shots) continue;
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_text(statement, 2, delta.weapon.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(statement, 3, delta.kills);
        sqlite3_bind_int64(statement, 4, delta.headshots);
        sqlite3_bind_int64(statement, 5, delta.hits);
        sqlite3_bind_int64(statement, 6, delta.shots);
        ok = sqlite3_step(statement) == SQLITE_DONE;
        sqlite3_reset(statement);
    }
    sqlite3_finalize(statement);
    return ok;
}

bool Database::savePlayerStatisticsBatch(const std::map<int, PlayerTotals>& totals,
    const std::map<int, std::vector<WeaponStatDelta>>& weapons,
    const std::map<int, int64_t>& assists) {
    if (!isOpen) return false;
    if (totals.empty() && weapons.empty() && assists.empty()) return true;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    bool ok = totals.empty() || savePlayerTotalsRows(totals);
    for (const auto& entry : weapons) {
        if (!ok) break;
        if (!entry.second.empty()) ok = recordWeaponStatsRows(entry.first, entry.second);
    }
    for (const auto& entry : assists) {
        if (!ok) break;
        if (entry.second > 0) ok = addPlayerAssists(entry.first, entry.second);
    }
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::readWeaponStats(int userId, std::vector<WeaponStatRow>& rows, int limit) {
    if (!isOpen) return false;
    rows.clear();
    limit = (std::clamp)(limit, 1, 64);
    sqlite3_stmt* statement = nullptr;
    const char* sql = "SELECT weapon,kills,headshots,hits,shots FROM player_weapon_stats "
                      "WHERE user_id=? ORDER BY kills DESC,headshots DESC,weapon ASC LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    sqlite3_bind_int(statement, 2, limit);
    int step;
    while ((step = sqlite3_step(statement)) == SQLITE_ROW) {
        WeaponStatRow row;
        const char* weapon = reinterpret_cast<const char*>(sqlite3_column_text(statement, 0));
        row.weapon = weapon ? weapon : "";
        row.kills = sqlite3_column_int64(statement, 1);
        row.headshots = sqlite3_column_int64(statement, 2);
        row.hits = sqlite3_column_int64(statement, 3);
        row.shots = sqlite3_column_int64(statement, 4);
        rows.push_back(row);
    }
    sqlite3_finalize(statement);
    return step == SQLITE_DONE;
}

bool Database::recordMatch(int userId, const MatchRecord& match, int historyLimit) {
    if (!isOpen) return false;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    bool ok = true;
    sqlite3_stmt* statement = nullptr;
    const char* matchSql = "INSERT INTO match_history(user_id,map,winning_team,player_team,kills,deaths,"
                           "headshots,xp,objectives,duration_ms,ended_at) VALUES(?,?,?,?,?,?,?,?,?,?,?);";
    if (sqlite3_prepare_v2(db, matchSql, -1, &statement, nullptr) != SQLITE_OK) ok = false;
    if (ok) {
        const std::string map = match.map.size() > 64 ? match.map.substr(0, 64) : match.map;
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_text(statement, 2, map.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 3, match.winningTeam);
        sqlite3_bind_int(statement, 4, match.playerTeam);
        sqlite3_bind_int(statement, 5, match.kills);
        sqlite3_bind_int(statement, 6, match.deaths);
        sqlite3_bind_int(statement, 7, match.headshots);
        sqlite3_bind_int(statement, 8, match.xp);
        sqlite3_bind_int(statement, 9, match.objectives);
        sqlite3_bind_int64(statement, 10, match.durationMs);
        sqlite3_bind_int64(statement, 11, match.endedAt);
        ok = sqlite3_step(statement) == SQLITE_DONE;
    }
    sqlite3_finalize(statement);
    statement = nullptr;
    if (ok) {
        const int kdX100 = match.deaths > 0 ? static_cast<int>((std::min)(static_cast<int64_t>(1000000),
            static_cast<int64_t>(match.kills) * 100 / match.deaths)) : (std::min)(match.kills * 100, 1000000);
        const char* recSql =
            "INSERT INTO player_records(user_id,best_killstreak,best_match_kills,best_match_kd_x100,updated_at) "
            "VALUES(?,?,?,?,?) ON CONFLICT(user_id) DO UPDATE SET "
            "best_killstreak=max(best_killstreak,excluded.best_killstreak),"
            "best_match_kills=max(best_match_kills,excluded.best_match_kills),"
            "best_match_kd_x100=max(best_match_kd_x100,excluded.best_match_kd_x100),"
            "updated_at=excluded.updated_at;";
        ok = sqlite3_prepare_v2(db, recSql, -1, &statement, nullptr) == SQLITE_OK;
        if (ok) {
            sqlite3_bind_int(statement, 1, userId);
            sqlite3_bind_int(statement, 2, (std::max)(0, match.bestStreak));
            sqlite3_bind_int(statement, 3, (std::max)(0, match.kills));
            sqlite3_bind_int(statement, 4, kdX100);
            sqlite3_bind_int64(statement, 5, match.endedAt);
            ok = sqlite3_step(statement) == SQLITE_DONE;
        }
        sqlite3_finalize(statement);
    }
    statement = nullptr;
    if (ok) {
        historyLimit = (std::clamp)(historyLimit, 10, 2000);
        const char* pruneSql = "DELETE FROM match_history WHERE user_id=? AND id NOT IN "
                               "(SELECT id FROM match_history WHERE user_id=? ORDER BY ended_at DESC, id DESC LIMIT ?);";
        ok = sqlite3_prepare_v2(db, pruneSql, -1, &statement, nullptr) == SQLITE_OK;
        if (ok) {
            sqlite3_bind_int(statement, 1, userId);
            sqlite3_bind_int(statement, 2, userId);
            sqlite3_bind_int(statement, 3, historyLimit);
            ok = sqlite3_step(statement) == SQLITE_DONE;
        }
        sqlite3_finalize(statement);
    }
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::readMatchHistory(int userId, std::vector<MatchHistoryRow>& rows, int limit) {
    if (!isOpen) return false;
    rows.clear();
    limit = (std::clamp)(limit, 1, 20);
    sqlite3_stmt* statement = nullptr;
    const char* sql = "SELECT id,map,winning_team,player_team,kills,deaths,headshots,xp,objectives,duration_ms,ended_at "
                      "FROM match_history WHERE user_id=? ORDER BY ended_at DESC, id DESC LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    sqlite3_bind_int(statement, 2, limit);
    int step;
    while ((step = sqlite3_step(statement)) == SQLITE_ROW) {
        MatchHistoryRow row;
        row.id = sqlite3_column_int64(statement, 0);
        const char* map = reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));
        row.match.map = map ? map : "";
        row.match.winningTeam = sqlite3_column_int(statement, 2);
        row.match.playerTeam = sqlite3_column_int(statement, 3);
        row.match.kills = sqlite3_column_int(statement, 4);
        row.match.deaths = sqlite3_column_int(statement, 5);
        row.match.headshots = sqlite3_column_int(statement, 6);
        row.match.xp = sqlite3_column_int(statement, 7);
        row.match.objectives = sqlite3_column_int(statement, 8);
        row.match.durationMs = sqlite3_column_int64(statement, 9);
        row.match.endedAt = sqlite3_column_int64(statement, 10);
        rows.push_back(row);
    }
    sqlite3_finalize(statement);
    return step == SQLITE_DONE;
}

bool Database::readPlayerRecords(int userId, PlayerRecords& records) {
    records = {};
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT best_killstreak,best_match_kills,best_match_kd_x100,assists,updated_at "
                               "FROM player_records WHERE user_id=?;", -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    const int result = sqlite3_step(statement);
    if (result == SQLITE_ROW) {
        records.bestKillstreak = (std::max)(0, sqlite3_column_int(statement, 0));
        records.bestMatchKills = (std::max)(0, sqlite3_column_int(statement, 1));
        records.bestMatchKdX100 = (std::max)(0, sqlite3_column_int(statement, 2));
        records.assists = (std::max)(0, sqlite3_column_int(statement, 3));
        records.updatedAt = sqlite3_column_int64(statement, 4);
    }
    sqlite3_finalize(statement);
    return result == SQLITE_ROW || result == SQLITE_DONE;
}

bool Database::unlockAchievements(int userId, const std::vector<std::string>& ids, int64_t now) {
    if (!isOpen) return false;
    if (ids.empty()) return true;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    sqlite3_stmt* statement = nullptr;
    bool ok = sqlite3_prepare_v2(db, "INSERT OR IGNORE INTO player_achievements(user_id,achievement_id,unlocked_at) VALUES(?,?,?);",
                                 -1, &statement, nullptr) == SQLITE_OK;
    for (const auto& id : ids) {
        if (!ok) break;
        if (id.empty() || id.size() > 32 || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") != std::string::npos) continue;
        sqlite3_bind_int(statement, 1, userId);
        sqlite3_bind_text(statement, 2, id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(statement, 3, now);
        ok = sqlite3_step(statement) == SQLITE_DONE;
        sqlite3_reset(statement);
    }
    sqlite3_finalize(statement);
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::readAchievements(int userId, std::vector<std::pair<std::string, int64_t>>& rows) {
    if (!isOpen) return false;
    rows.clear();
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT achievement_id,unlocked_at FROM player_achievements WHERE user_id=? "
                               "ORDER BY unlocked_at ASC, achievement_id ASC;", -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    int step;
    while ((step = sqlite3_step(statement)) == SQLITE_ROW) {
        const char* id = reinterpret_cast<const char*>(sqlite3_column_text(statement, 0));
        rows.emplace_back(id ? id : "", sqlite3_column_int64(statement, 1));
    }
    sqlite3_finalize(statement);
    return step == SQLITE_DONE;
}

int Database::schemaVersion() const {
    if (!isOpen || !db) return 0;
    sqlite3_stmt* stmt = nullptr;
    int version = 0;
    if (sqlite3_prepare_v2(db, "PRAGMA user_version;", -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) version = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return version;
}

bool Database::rateMap(int userId, const std::string& map, int rating, int64_t now) {
    if (!isOpen || !db || userId <= 0 || map.empty() || map.size() > 64 ||
        rating < 1 || rating > 5) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO map_ratings(user_id,map,rating,updated_at) VALUES(?,?,?,?) "
                      "ON CONFLICT(user_id,map) DO UPDATE SET rating=excluded.rating,"
                      "updated_at=excluded.updated_at;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, map.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, rating);
    sqlite3_bind_int64(stmt, 4, now);
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

bool Database::readMapRating(const std::string& map, double& average, int& votes) {
    average = 0.0;
    votes = 0;
    if (!isOpen || !db || map.empty()) return false;
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT AVG(rating), COUNT(*) FROM map_ratings WHERE map=?;",
                           -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, map.c_str(), -1, SQLITE_TRANSIENT);
    const int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        average = sqlite3_column_double(stmt, 0);
        votes = sqlite3_column_int(stmt, 1);
    }
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW;
}

bool Database::readTopRatedMaps(std::vector<MapRatingRow>& rows, int limit) {
    rows.clear();
    if (!isOpen || !db) return false;
    limit = (std::clamp)(limit, 1, 100);
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT map, AVG(rating) AS avg_rating, COUNT(*) AS count "
                           "FROM map_ratings GROUP BY map HAVING count > 0 "
                           "ORDER BY avg_rating DESC, count DESC, map LIMIT ?;",
                           -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        MapRatingRow row;
        const char* map = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        row.map = map ? map : "";
        row.average = sqlite3_column_double(stmt, 1);
        row.votes = sqlite3_column_int(stmt, 2);
        rows.push_back(row);
    }
    sqlite3_finalize(stmt);
    return true;
}

bool Database::recordSeasonMatch(int userId, const std::string& seasonId, bool won,
                                 int kills, int deaths, int xp, int64_t now) {
    if (!isOpen || !db || userId <= 0 || seasonId.empty() || seasonId.size() > 32) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO season_stats(user_id,season,kills,deaths,wins,xp,updated_at) "
                      "VALUES(?,?,?,?,?,?,?) ON CONFLICT(user_id,season) DO UPDATE SET "
                      "kills=kills+excluded.kills,deaths=deaths+excluded.deaths,"
                      "wins=wins+excluded.wins,xp=xp+excluded.xp,updated_at=excluded.updated_at;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, seasonId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, (std::clamp)(kills, 0, 1000000000));
    sqlite3_bind_int(stmt, 4, (std::clamp)(deaths, 0, 1000000000));
    sqlite3_bind_int(stmt, 5, won ? 1 : 0);
    sqlite3_bind_int(stmt, 6, (std::clamp)(xp, 0, 1000000000));
    sqlite3_bind_int64(stmt, 7, now);
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

bool Database::readSeasonLeaderboard(const std::string& seasonId, std::vector<SeasonPlayerRow>& rows, int limit) {
    rows.clear();
    if (!isOpen || !db || seasonId.empty()) return false;
    limit = (std::clamp)(limit, 1, 100);
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT s.user_id, COALESCE(u.name,''), s.kills, s.deaths, s.wins, s.xp "
                      "FROM season_stats s JOIN users u ON u.id=s.user_id "
                      "LEFT JOIN player_meta m ON m.user_id=s.user_id "
                      "WHERE s.season=? AND (COALESCE(m.privacy_mask,0) & 1)=0 "
                      "ORDER BY s.xp DESC, s.kills DESC, s.deaths ASC, s.user_id LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, seasonId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        SeasonPlayerRow row;
        row.userId = sqlite3_column_int(stmt, 0);
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        row.name = name ? name : "";
        row.kills = sqlite3_column_int64(stmt, 2);
        row.deaths = sqlite3_column_int64(stmt, 3);
        row.wins = sqlite3_column_int64(stmt, 4);
        row.xp = sqlite3_column_int64(stmt, 5);
        rows.push_back(row);
    }
    sqlite3_finalize(stmt);
    return true;
}

bool Database::readSeasonPlayer(int userId, const std::string& seasonId, SeasonPlayerRow& row) {
    row = {};
    row.userId = userId;
    if (!isOpen || !db || userId <= 0 || seasonId.empty()) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT kills,deaths,wins,xp FROM season_stats WHERE user_id=? AND season=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, seasonId.c_str(), -1, SQLITE_TRANSIENT);
    const int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        row.kills = sqlite3_column_int64(stmt, 0);
        row.deaths = sqlite3_column_int64(stmt, 1);
        row.wins = sqlite3_column_int64(stmt, 2);
        row.xp = sqlite3_column_int64(stmt, 3);
    }
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW || rc == SQLITE_DONE;
}

bool Database::readPlayerElo(int userId, int& elo, int& matches) {
    elo = 1000;
    matches = 0;
    if (!isOpen || !db || userId <= 0) return false;
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT elo,matches FROM player_elo WHERE user_id=?;",
                           -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, userId);
    const int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        elo = sqlite3_column_int(stmt, 0);
        matches = sqlite3_column_int(stmt, 1);
    }
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW || rc == SQLITE_DONE;
}

bool Database::updatePlayerElo(int userId, int opponentElo, bool won, int kFactor, int& newElo) {
    if (!isOpen || !db || userId <= 0) return false;
    int current = 1000, matches = 0;
    if (!readPlayerElo(userId, current, matches)) return false;
    newElo = parazit::roadmap::UpdatedElo(current, opponentElo, won, kFactor);
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO player_elo(user_id,elo,matches,updated_at) VALUES(?,?,?,?) "
                      "ON CONFLICT(user_id) DO UPDATE SET elo=excluded.elo,"
                      "matches=player_elo.matches+1,updated_at=excluded.updated_at;";
    bool ok = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_int(stmt, 1, userId);
        sqlite3_bind_int(stmt, 2, newElo);
        sqlite3_bind_int(stmt, 3, (std::clamp)(matches + 1, 1, 1000000000));
        sqlite3_bind_int64(stmt, 4, static_cast<int64_t>(time(nullptr)));
        ok = sqlite3_step(stmt) == SQLITE_DONE;
    }
    sqlite3_finalize(stmt);
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

bool Database::readEloLeaderboard(std::vector<EloRow>& rows, int limit) {
    rows.clear();
    if (!isOpen || !db) return false;
    limit = (std::clamp)(limit, 1, 100);
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT e.user_id, COALESCE(u.name,''), e.elo, e.matches "
                      "FROM player_elo e JOIN users u ON u.id=e.user_id "
                      "LEFT JOIN player_meta m ON m.user_id=e.user_id "
                      "WHERE (COALESCE(m.privacy_mask,0) & 1)=0 "
                      "ORDER BY e.elo DESC, e.matches DESC, e.user_id LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        EloRow row;
        row.userId = sqlite3_column_int(stmt, 0);
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        row.name = name ? name : "";
        row.elo = sqlite3_column_int(stmt, 2);
        row.matches = sqlite3_column_int(stmt, 3);
        rows.push_back(row);
    }
    sqlite3_finalize(stmt);
    return true;
}

bool Database::recordClanMatch(const std::string& clan, bool won, int kills, int deaths) {
    if (!isOpen || !db || clan.empty() || clan.size() > 16) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO clan_stats(clan,wins,losses,kills,deaths,updated_at) "
                      "VALUES(?,?,?,?,?,?) ON CONFLICT(clan) DO UPDATE SET "
                      "wins=wins+excluded.wins,losses=losses+excluded.losses,"
                      "kills=kills+excluded.kills,deaths=deaths+excluded.deaths,"
                      "updated_at=excluded.updated_at;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, clan.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, won ? 1 : 0);
    sqlite3_bind_int(stmt, 3, won ? 0 : 1);
    sqlite3_bind_int(stmt, 4, (std::clamp)(kills, 0, 1000000000));
    sqlite3_bind_int(stmt, 5, (std::clamp)(deaths, 0, 1000000000));
    sqlite3_bind_int64(stmt, 6, static_cast<int64_t>(time(nullptr)));
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

bool Database::readClanStats(const std::string& clan, ClanRow& row) {
    row = {};
    row.clan = clan;
    if (!isOpen || !db || clan.empty()) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT clan,wins,losses,kills,deaths FROM clan_stats WHERE clan=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, clan.c_str(), -1, SQLITE_TRANSIENT);
    const int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        row.clan = name ? name : clan;
        row.wins = sqlite3_column_int64(stmt, 1);
        row.losses = sqlite3_column_int64(stmt, 2);
        row.kills = sqlite3_column_int64(stmt, 3);
        row.deaths = sqlite3_column_int64(stmt, 4);
    }
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW;
}

bool Database::readTopClans(std::vector<ClanRow>& rows, int limit) {
    rows.clear();
    if (!isOpen || !db) return false;
    limit = (std::clamp)(limit, 1, 100);
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT clan,wins,losses,kills,deaths FROM clan_stats "
                      "ORDER BY wins DESC, kills DESC, deaths ASC, clan LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        ClanRow row;
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        row.clan = name ? name : "";
        row.wins = sqlite3_column_int64(stmt, 1);
        row.losses = sqlite3_column_int64(stmt, 2);
        row.kills = sqlite3_column_int64(stmt, 3);
        row.deaths = sqlite3_column_int64(stmt, 4);
        rows.push_back(row);
    }
    sqlite3_finalize(stmt);
    return true;
}

bool Database::claimChallenge(int userId, const std::string& periodKey, const std::string& challenge, int64_t now) {
    if (!isOpen || !db || userId <= 0 || periodKey.empty() || periodKey.size() > 32 ||
        challenge.empty() || challenge.size() > 24) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT OR IGNORE INTO challenge_claims(user_id,period_key,challenge,claimed_at) "
                      "VALUES(?,?,?,?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, periodKey.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, challenge.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 4, now);
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    const bool claimed = ok && sqlite3_changes(db) == 1;
    sqlite3_finalize(stmt);
    return claimed;
}

bool Database::readChallengeClaims(int userId, std::vector<ChallengeClaimRow>& rows, int limit) {
    rows.clear();
    if (!isOpen || !db || userId <= 0) return false;
    limit = (std::clamp)(limit, 1, 100);
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT period_key,challenge,claimed_at FROM challenge_claims "
                      "WHERE user_id=? ORDER BY claimed_at DESC LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_int(stmt, 2, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        ChallengeClaimRow row;
        const char* key = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        const char* challenge = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        row.periodKey = key ? key : "";
        row.challenge = challenge ? challenge : "";
        row.claimedAt = sqlite3_column_int64(stmt, 2);
        rows.push_back(row);
    }
    sqlite3_finalize(stmt);
    return true;
}

bool Database::recordAdminAudit(const std::string& actor, const std::string& action,
                                const std::string& target, const std::string& detail, int64_t now) {
    if (!isOpen || !db || actor.empty() || action.empty()) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO admin_audit_log(actor,action,target,detail,created_at) "
                      "VALUES(?,?,?,?,?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, actor.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, action.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, target.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, detail.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 5, now);
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

bool Database::quickCheck(std::string* detail) {
    if (!isOpen || !db) return false;
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "PRAGMA quick_check;", -1, &statement, nullptr) != SQLITE_OK) {
        if (detail) *detail = sqlite3_errmsg(db);
        return false;
    }
    bool ok = false;
    if (sqlite3_step(statement) == SQLITE_ROW) {
        const char* result = reinterpret_cast<const char*>(sqlite3_column_text(statement, 0));
        ok = result && !std::strcmp(result, "ok");
        if (detail) *detail = result ? result : "unknown";
    }
    sqlite3_finalize(statement);
    return ok;
}

bool Database::resetPlayerTotals(int userId) {
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    if (sqlite3_prepare_v2(db, "DELETE FROM player_stats WHERE user_id=?;", -1, &statement,
                           nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    const bool ok = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    return ok;
}

bool Database::readPlayerLeaders(std::vector<std::pair<std::string, int64_t>>& rows, std::vector<int64_t>* progress) {
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "SELECT COALESCE(users.name,''),player_stats.kills,COALESCE(p.kills,0) FROM player_stats "
                      "JOIN users ON users.id=player_stats.user_id LEFT JOIN player_progress p ON p.player=users.id "
                      "LEFT JOIN player_meta meta ON meta.user_id=users.id "
                      "WHERE player_stats.kills>0 AND (COALESCE(meta.privacy_mask,0) & 1)=0 "
                      "ORDER BY player_stats.kills DESC,player_stats.deaths,users.id LIMIT 10;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    rows.clear();
    if (progress) progress->clear();
    int step;
    while ((step = sqlite3_step(statement)) == SQLITE_ROW) {
        if (progress) progress->push_back(sqlite3_column_int64(statement, 2));
        rows.emplace_back(reinterpret_cast<const char*>(sqlite3_column_text(statement, 0)),
                          sqlite3_column_int64(statement, 1));
    }
    sqlite3_finalize(statement);
    return step == SQLITE_DONE;
}

namespace {
struct WebMasteryQueryState { bool ok = false; };
}
bool Database::readWeaponMasteryLeaders(std::vector<WebWeaponMasteryRow>& rows, int limit) {
    rows.clear();
    if (!isOpen) return false;
    limit = (std::clamp)(limit, 1, 50);
    const char* sql = "SELECT COALESCE(u.name,''), wm.weapon, wm.kills, wm.deaths, wm.shots, wm.hits, wm.headshots, wm.longshots, wm.usage_ms "
        "FROM weapon_mastery wm JOIN users u ON u.id=wm.user_id "
        "LEFT JOIN player_meta pm ON pm.user_id=u.id "
        "WHERE COALESCE(pm.privacy_mask,0)&1=0 AND wm.kills>0 "
        "ORDER BY (wm.kills*10 + wm.headshots*5 + wm.longshots*4 + wm.usage_ms/60000 + "
        "CASE WHEN wm.shots>0 THEN (wm.hits*20)/wm.shots ELSE 0 END) DESC, wm.kills DESC, u.id LIMIT ?;";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, limit);
    int step;
    while ((step = sqlite3_step(st)) == SQLITE_ROW) {
        WebWeaponMasteryRow row;
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        const char* weapon = reinterpret_cast<const char*>(sqlite3_column_text(st, 1));
        row.name = name ? name : "";
        row.weapon = weapon ? weapon : "";
        row.kills = sqlite3_column_int64(st, 2);
        row.deaths = sqlite3_column_int64(st, 3);
        row.shots = sqlite3_column_int64(st, 4);
        row.hits = sqlite3_column_int64(st, 5);
        row.headshots = sqlite3_column_int64(st, 6);
        row.longshots = sqlite3_column_int64(st, 7);
        row.usageMs = sqlite3_column_int64(st, 8);
        rows.push_back(row);
    }
    sqlite3_finalize(st);
    return step == SQLITE_DONE;
}

bool Database::readClassMasteryLeaders(std::vector<WebClassMasteryRow>& rows, int limit) {
    rows.clear();
    if (!isOpen) return false;
    limit = (std::clamp)(limit, 1, 50);
    const char* sql = "SELECT COALESCE(u.name,''), cm.class_id, cm.combat, cm.revives, cm.healing, cm.ammo_support, cm.objectives, cm.defense, cm.recon "
        "FROM class_mastery cm JOIN users u ON u.id=cm.user_id "
        "LEFT JOIN player_meta pm ON pm.user_id=u.id "
        "WHERE COALESCE(pm.privacy_mask,0)&1=0 "
        "ORDER BY (cm.combat*8 + cm.revives*18 + cm.healing*2 + cm.ammo_support*10 + cm.objectives*25 + cm.defense*12 + cm.recon*8) DESC, "
        "u.id LIMIT ?;";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, limit);
    int step;
    while ((step = sqlite3_step(st)) == SQLITE_ROW) {
        WebClassMasteryRow row;
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        row.name = name ? name : "";
        row.classId = sqlite3_column_int(st, 1);
        row.combat = sqlite3_column_int64(st, 2);
        row.revives = sqlite3_column_int64(st, 3);
        row.healing = sqlite3_column_int64(st, 4);
        row.ammoSupport = sqlite3_column_int64(st, 5);
        row.objectives = sqlite3_column_int64(st, 6);
        row.defense = sqlite3_column_int64(st, 7);
        row.recon = sqlite3_column_int64(st, 8);
        rows.push_back(row);
    }
    sqlite3_finalize(st);
    return step == SQLITE_DONE;
}

bool Database::readPlayerProfilesForWeb(std::vector<WebPlayerProfileRow>& rows, int limit) {
    rows.clear();
    if (!isOpen) return false;
    limit = (std::clamp)(limit, 1, 50);
    const char* sql = "SELECT COALESCE(u.name,''), COALESCE(u.level,0), COALESCE(pm.prestige,0), "
        "COALESCE(ps.kills,0), COALESCE(ps.deaths,0), COALESCE(ps.xp,0), COALESCE(ps.play_ms,0), "
        "COALESCE(ps.wins,0), COALESCE(ps.losses,0), COALESCE(ps.objectives,0), "
        "COALESCE(NULLIF(pc.title,''), NULLIF(u.title,''), '') "
        "FROM player_stats ps JOIN users u ON u.id=ps.user_id "
        "LEFT JOIN player_meta pm ON pm.user_id=u.id "
        "LEFT JOIN player_cosmetics pc ON pc.player=u.id "
        "WHERE COALESCE(pm.privacy_mask,0)&1=0 "
        "ORDER BY ps.xp DESC, ps.kills DESC, u.id LIMIT ?;";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, limit);
    int step;
    while ((step = sqlite3_step(st)) == SQLITE_ROW) {
        WebPlayerProfileRow row;
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        const char* title = reinterpret_cast<const char*>(sqlite3_column_text(st, 10));
        row.name = name ? name : "";
        row.title = title ? title : "";
        row.level = sqlite3_column_int(st, 1);
        row.prestige = sqlite3_column_int(st, 2);
        row.kills = sqlite3_column_int64(st, 3);
        row.deaths = sqlite3_column_int64(st, 4);
        row.xp = sqlite3_column_int64(st, 5);
        row.playMs = sqlite3_column_int64(st, 6);
        row.wins = sqlite3_column_int64(st, 7);
        row.losses = sqlite3_column_int64(st, 8);
        row.objectives = sqlite3_column_int64(st, 9);
        rows.push_back(row);
    }
    sqlite3_finalize(st);
    return step == SQLITE_DONE;
}

bool Database::readRecentMatchesForWeb(std::vector<WebRecentMatchRow>& rows, int limit) {
    rows.clear();
    if (!isOpen) return false;
    limit = (std::clamp)(limit, 1, 50);
    const char* sql = "SELECT mh.map, COALESCE(u.name,''), mh.winning_team, mh.player_team, mh.kills, mh.deaths, "
        "mh.headshots, mh.xp, mh.objectives, mh.ended_at "
        "FROM match_history mh JOIN users u ON u.id=mh.user_id "
        "LEFT JOIN player_meta pm ON pm.user_id=u.id "
        "WHERE COALESCE(pm.privacy_mask,0)&1=0 "
        "ORDER BY mh.ended_at DESC, mh.id DESC LIMIT ?;";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, limit);
    int step;
    while ((step = sqlite3_step(st)) == SQLITE_ROW) {
        WebRecentMatchRow row;
        const char* map = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        const char* player = reinterpret_cast<const char*>(sqlite3_column_text(st, 1));
        row.map = map ? map : "";
        row.player = player ? player : "";
        row.winningTeam = sqlite3_column_int(st, 2);
        row.playerTeam = sqlite3_column_int(st, 3);
        row.kills = sqlite3_column_int(st, 4);
        row.deaths = sqlite3_column_int(st, 5);
        row.headshots = sqlite3_column_int(st, 6);
        row.xp = sqlite3_column_int(st, 7);
        row.objectives = sqlite3_column_int(st, 8);
        row.endedAt = sqlite3_column_int64(st, 9);
        rows.push_back(row);
    }
    sqlite3_finalize(st);
    return step == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::executeSQL(const char* sql) {
    if (!isOpen || !db) {
        return false;
    }

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    
    if (rc != SQLITE_OK) {
        if (errMsg) {
            G_Printf("SQL error: %s\n", errMsg);
            sqlite3_free(errMsg);
        }
        return false;
    }
    
    return true;
}

///////////////////////////////////////////////////////////////////////////////

// Execute SQL but don't log errors (used for migrations where duplicate column errors are expected)
bool Database::executeSQLSilent(const char* sql) {
    if (!isOpen || !db) {
        return false;
    }

    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
    
    if (errMsg) {
        sqlite3_free(errMsg);
    }
    
    return (rc == SQLITE_OK);
}

///////////////////////////////////////////////////////////////////////////////

bool Database::createTables() {
    // Keep schema creation and in-place migrations atomic so an interrupted
    // upgrade cannot leave an existing player database half-migrated.
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    const char* sql_users = 
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "guid TEXT UNIQUE NOT NULL,"
        "level INTEGER DEFAULT 0,"
        "lastSeen INTEGER,"
        "name TEXT,"
        "hwid TEXT,"
        "title TEXT,"
        "commands TEXT,"
        "greeting TEXT,"
        "xp_skills TEXT,"
        "muted INTEGER DEFAULT 0,"
        "muteTime INTEGER DEFAULT 0,"
        "muteExpiry INTEGER DEFAULT 0,"
        "muteReason TEXT,"
        "muteAuthority TEXT,"
        "nospam_expiry INTEGER DEFAULT 0,"
        "nospam_last_chat INTEGER DEFAULT 0"
        ");";

    const char* sql_bans = 
        "CREATE TABLE IF NOT EXISTS bans ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT,"
        "guid TEXT NOT NULL,"
        "hwid TEXT,"
        "ip TEXT,"
        "banned_by TEXT,"
        "ban_date TEXT,"
        "expires INTEGER,"
        "reason TEXT"
        ");";

    const char* sql_levels = 
        "CREATE TABLE IF NOT EXISTS levels ("
        "level INTEGER PRIMARY KEY,"
        "name TEXT,"
        "namex TEXT,"
        "greeting_text TEXT,"
        "greeting_audio TEXT,"
        "priv_granted TEXT,"
        "priv_denied TEXT"
        ");";

    const char* sql_maps = 
        "CREATE TABLE IF NOT EXISTS maps ("
        "map_name TEXT PRIMARY KEY,"
        "spree_record INTEGER,"
        "spree_player TEXT,"
        "spree_date INTEGER,"
        "frag_record INTEGER DEFAULT 0,"
        "frag_player TEXT,"
        "frag_date INTEGER DEFAULT 0"
        ");";

    const char* sql_names = 
        "CREATE TABLE IF NOT EXISTS names ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "clean_name TEXT,"
        "name TEXT UNIQUE,"
        "user_id INTEGER,"
        "FOREIGN KEY (user_id) REFERENCES users(id)"
        ");";

    // Create indexes for performance
    const char* sql_indexes = 
        "CREATE INDEX IF NOT EXISTS idx_users_guid ON users(guid);"
        "CREATE INDEX IF NOT EXISTS idx_users_hwid ON users(hwid);"
        "CREATE INDEX IF NOT EXISTS idx_bans_guid ON bans(guid);"
        "CREATE INDEX IF NOT EXISTS idx_bans_hwid ON bans(hwid);"
        "CREATE INDEX IF NOT EXISTS idx_bans_ip ON bans(ip);"
        "CREATE INDEX IF NOT EXISTS idx_names_user_id ON names(user_id);";

    bool result = executeSQL(sql_users) &&
           executeSQL(sql_bans) &&
           executeSQL(sql_levels) &&
           executeSQL(sql_maps) &&
           executeSQL(sql_names) &&
           executeSQL(sql_indexes) &&
           executeSQL("CREATE TABLE IF NOT EXISTS map_popularity ("
                      "map TEXT PRIMARY KEY COLLATE NOCASE, votes INTEGER NOT NULL);") &&
           executeSQL("CREATE TABLE IF NOT EXISTS player_stats ("
                      "user_id INTEGER PRIMARY KEY, kills INTEGER NOT NULL, deaths INTEGER NOT NULL,"
                      "headshots INTEGER NOT NULL, hits INTEGER NOT NULL, shots INTEGER NOT NULL,"
                      "xp INTEGER NOT NULL, play_ms INTEGER NOT NULL, wins INTEGER NOT NULL,"
                      "losses INTEGER NOT NULL, objectives INTEGER NOT NULL);"
                      "CREATE TRIGGER IF NOT EXISTS clear_player_stats AFTER DELETE ON users "
                      "BEGIN DELETE FROM player_stats WHERE user_id = OLD.id; END;") &&
           executeSQL("CREATE TABLE IF NOT EXISTS player_progress (player INTEGER PRIMARY KEY,"
                      "kills INTEGER NOT NULL,day INTEGER NOT NULL,daily INTEGER NOT NULL,"
                      "week INTEGER NOT NULL,weekly INTEGER NOT NULL);"
                      "CREATE TABLE IF NOT EXISTS player_cosmetics (player INTEGER PRIMARY KEY,"
                      "avatar INTEGER NOT NULL,title TEXT NOT NULL);"
                      "CREATE TRIGGER IF NOT EXISTS clear_player_cosmetics AFTER DELETE ON users BEGIN "
                      "DELETE FROM player_cosmetics WHERE player=OLD.id; END;"
                      "CREATE TABLE IF NOT EXISTS progression_pairs (player INTEGER NOT NULL,"
                      "victim INTEGER NOT NULL,day INTEGER NOT NULL,kills INTEGER NOT NULL,"
                      "last_kill INTEGER NOT NULL,PRIMARY KEY(player,victim));"
                      "CREATE INDEX IF NOT EXISTS progression_pairs_victim ON progression_pairs(victim);"
                      "CREATE TRIGGER IF NOT EXISTS clear_player_progress AFTER DELETE ON users BEGIN "
                      "DELETE FROM player_progress WHERE player=OLD.id;"
                      "DELETE FROM progression_pairs WHERE player=OLD.id OR victim=OLD.id; END;") &&
           executeSQL("CREATE TABLE IF NOT EXISTS player_meta ("
                      "user_id INTEGER PRIMARY KEY, prestige INTEGER NOT NULL DEFAULT 0,"
                      "privacy_mask INTEGER NOT NULL DEFAULT 0, updated_at INTEGER NOT NULL DEFAULT 0);"
                      "CREATE TABLE IF NOT EXISTS player_records ("
                      "user_id INTEGER PRIMARY KEY, best_killstreak INTEGER NOT NULL DEFAULT 0,"
                      "best_match_kills INTEGER NOT NULL DEFAULT 0,"
                      "best_match_kd_x100 INTEGER NOT NULL DEFAULT 0,"
                      "assists INTEGER NOT NULL DEFAULT 0, updated_at INTEGER NOT NULL DEFAULT 0);"
                      "CREATE TABLE IF NOT EXISTS player_weapon_stats ("
                      "user_id INTEGER NOT NULL, weapon TEXT NOT NULL,"
                      "kills INTEGER NOT NULL DEFAULT 0, headshots INTEGER NOT NULL DEFAULT 0,"
                      "hits INTEGER NOT NULL DEFAULT 0, shots INTEGER NOT NULL DEFAULT 0,"
                      "PRIMARY KEY(user_id, weapon));"
                      "CREATE TABLE IF NOT EXISTS match_history ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER NOT NULL,"
                      "map TEXT NOT NULL, winning_team INTEGER NOT NULL, player_team INTEGER NOT NULL,"
                      "kills INTEGER NOT NULL DEFAULT 0, deaths INTEGER NOT NULL DEFAULT 0,"
                      "headshots INTEGER NOT NULL DEFAULT 0, xp INTEGER NOT NULL DEFAULT 0,"
                      "objectives INTEGER NOT NULL DEFAULT 0, duration_ms INTEGER NOT NULL DEFAULT 0,"
                      "ended_at INTEGER NOT NULL);"
                      "CREATE TABLE IF NOT EXISTS player_achievements ("
                      "user_id INTEGER NOT NULL, achievement_id TEXT NOT NULL,"
                      "unlocked_at INTEGER NOT NULL, PRIMARY KEY(user_id, achievement_id));"
                      "CREATE TABLE IF NOT EXISTS admin_audit_log ("
                      "id INTEGER PRIMARY KEY AUTOINCREMENT, actor TEXT NOT NULL, action TEXT NOT NULL,"
                      "target TEXT, detail TEXT, created_at INTEGER NOT NULL);"
                      "CREATE INDEX IF NOT EXISTS idx_player_stats_leaders ON player_stats(kills DESC, deaths ASC, user_id);"
                      "CREATE INDEX IF NOT EXISTS idx_player_stats_xp ON player_stats(xp DESC, user_id);"
                      "CREATE INDEX IF NOT EXISTS idx_match_history_user ON match_history(user_id, ended_at DESC);"
                      "CREATE INDEX IF NOT EXISTS idx_match_history_ended ON match_history(ended_at);"
                      "CREATE INDEX IF NOT EXISTS idx_weapon_stats_kills ON player_weapon_stats(weapon, kills DESC);"
                      "CREATE INDEX IF NOT EXISTS idx_player_achievements_user ON player_achievements(user_id);"
                      "CREATE INDEX IF NOT EXISTS idx_admin_audit_created ON admin_audit_log(created_at DESC);"
                      "CREATE TRIGGER IF NOT EXISTS clear_profile2_meta AFTER DELETE ON users BEGIN "
                      "DELETE FROM player_meta WHERE user_id=OLD.id;"
                      "DELETE FROM player_records WHERE user_id=OLD.id;"
                      "DELETE FROM player_weapon_stats WHERE user_id=OLD.id;"
                      "DELETE FROM match_history WHERE user_id=OLD.id;"
                      "DELETE FROM player_achievements WHERE user_id=OLD.id; END;");
    // Roadmap 3.5.0-3.6.0 tables are purely additive so existing players and
    // statistics remain readable after upgrading an older database.
    if (result) result = executeSQL(
        "CREATE TABLE IF NOT EXISTS map_ratings ("
        "user_id INTEGER NOT NULL, map TEXT NOT NULL COLLATE NOCASE,"
        "rating INTEGER NOT NULL, updated_at INTEGER NOT NULL,"
        "PRIMARY KEY(user_id, map));"
        "CREATE TABLE IF NOT EXISTS season_stats ("
        "user_id INTEGER NOT NULL, season TEXT NOT NULL,"
        "kills INTEGER NOT NULL DEFAULT 0, deaths INTEGER NOT NULL DEFAULT 0,"
        "wins INTEGER NOT NULL DEFAULT 0, xp INTEGER NOT NULL DEFAULT 0,"
        "updated_at INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(user_id, season));"
        "CREATE TABLE IF NOT EXISTS player_elo ("
        "user_id INTEGER PRIMARY KEY, elo INTEGER NOT NULL DEFAULT 1000,"
        "matches INTEGER NOT NULL DEFAULT 0, updated_at INTEGER NOT NULL DEFAULT 0);"
        "CREATE TABLE IF NOT EXISTS clan_stats ("
        "clan TEXT PRIMARY KEY COLLATE NOCASE, wins INTEGER NOT NULL DEFAULT 0,"
        "losses INTEGER NOT NULL DEFAULT 0, kills INTEGER NOT NULL DEFAULT 0,"
        "deaths INTEGER NOT NULL DEFAULT 0, updated_at INTEGER NOT NULL DEFAULT 0);"
        "CREATE TABLE IF NOT EXISTS challenge_claims ("
        "user_id INTEGER NOT NULL, period_key TEXT NOT NULL, challenge TEXT NOT NULL,"
        "claimed_at INTEGER NOT NULL, PRIMARY KEY(user_id, period_key, challenge));"
        "CREATE INDEX IF NOT EXISTS idx_map_ratings_map ON map_ratings(map);"
        "CREATE INDEX IF NOT EXISTS idx_season_stats_season ON season_stats(season, xp DESC, kills DESC);"
        "CREATE INDEX IF NOT EXISTS idx_player_elo_elo ON player_elo(elo DESC, user_id);"
        "CREATE INDEX IF NOT EXISTS idx_clan_stats_wins ON clan_stats(wins DESC, clan);"
        "CREATE INDEX IF NOT EXISTS idx_challenge_claims_user ON challenge_claims(user_id, claimed_at DESC);"
        "CREATE TRIGGER IF NOT EXISTS clear_roadmap_progress AFTER DELETE ON users BEGIN "
        "DELETE FROM map_ratings WHERE user_id=OLD.id;"
        "DELETE FROM season_stats WHERE user_id=OLD.id;"
        "DELETE FROM player_elo WHERE user_id=OLD.id;"
        "DELETE FROM challenge_claims WHERE user_id=OLD.id; END;");

    if (result) result = executeSQL(ReportSchema);
    // Keep reports distinct from legacy data; prune only the new report table.
    if (result) ReportPrune(db, static_cast<int64_t>(time(nullptr)));

    // Add mute columns if they don't exist (migration for existing databases)
    // Use silent execution since these columns are already in the schema for new databases
    // For old databases without these columns, they will be added
    if (result) {
        // These will fail silently if columns already exist (which is expected for new databases)
        executeSQLSilent("ALTER TABLE users ADD COLUMN muteTime INTEGER DEFAULT 0;");
        executeSQLSilent("ALTER TABLE users ADD COLUMN muteExpiry INTEGER DEFAULT 0;");
        executeSQLSilent("ALTER TABLE users ADD COLUMN muteReason TEXT;");
        executeSQLSilent("ALTER TABLE users ADD COLUMN muteAuthority TEXT;");
        executeSQLSilent("ALTER TABLE users ADD COLUMN nospam_expiry INTEGER DEFAULT 0;");
        executeSQLSilent("ALTER TABLE users ADD COLUMN nospam_last_chat INTEGER DEFAULT 0;");
        executeSQLSilent("ALTER TABLE maps ADD COLUMN frag_record INTEGER DEFAULT 0;");
        executeSQLSilent("ALTER TABLE maps ADD COLUMN frag_player TEXT;");
        executeSQLSilent("ALTER TABLE maps ADD COLUMN frag_date INTEGER DEFAULT 0;");
        // Duplicate columns are expected; a failed migration must not leave the
        // database marked usable when the new fields are actually unavailable.
        result = executeSQL("SELECT nospam_expiry, nospam_last_chat FROM users LIMIT 0;") &&
                 executeSQL("SELECT frag_record, frag_player, frag_date FROM maps LIMIT 0;");
    }
    // PARAZIT 4.2.0 additive competitive tables (schema v4). Existing rows
    // and identities are never rewritten; routing guards every delete.
    if (result) result = executeSQL(
        "CREATE TABLE IF NOT EXISTS weapon_mastery ("
        "user_id INTEGER NOT NULL, weapon TEXT NOT NULL, kills INTEGER NOT NULL DEFAULT 0,"
        "deaths INTEGER NOT NULL DEFAULT 0, shots INTEGER NOT NULL DEFAULT 0,"
        "hits INTEGER NOT NULL DEFAULT 0, headshots INTEGER NOT NULL DEFAULT 0,"
        "longshots INTEGER NOT NULL DEFAULT 0, usage_ms INTEGER NOT NULL DEFAULT 0,"
        "updated_at INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(user_id, weapon));"
        "CREATE TABLE IF NOT EXISTS class_mastery ("
        "user_id INTEGER NOT NULL, class_id INTEGER NOT NULL, combat INTEGER NOT NULL DEFAULT 0,"
        "revives INTEGER NOT NULL DEFAULT 0, healing INTEGER NOT NULL DEFAULT 0,"
        "ammo_support INTEGER NOT NULL DEFAULT 0, objectives INTEGER NOT NULL DEFAULT 0,"
        "defense INTEGER NOT NULL DEFAULT 0, recon INTEGER NOT NULL DEFAULT 0,"
        "updated_at INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(user_id, class_id));"
        "CREATE TABLE IF NOT EXISTS daily_login ("
        "user_id INTEGER PRIMARY KEY, last_claim_day INTEGER NOT NULL DEFAULT -1,"
        "streak INTEGER NOT NULL DEFAULT 0, cycle_day INTEGER NOT NULL DEFAULT 0,"
        "total_claims INTEGER NOT NULL DEFAULT 0, last_known_day INTEGER NOT NULL DEFAULT -1,"
        "updated_at INTEGER NOT NULL DEFAULT 0);"
        "CREATE TABLE IF NOT EXISTS player_titles ("
        "user_id INTEGER NOT NULL, title_key TEXT NOT NULL, unlocked_at INTEGER NOT NULL,"
        "PRIMARY KEY(user_id, title_key));"
        "CREATE TABLE IF NOT EXISTS personal_match_reports ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER NOT NULL, map TEXT NOT NULL,"
        "team INTEGER NOT NULL, kills INTEGER NOT NULL, deaths INTEGER NOT NULL,"
        "assists INTEGER NOT NULL, headshots INTEGER NOT NULL, shots INTEGER NOT NULL,"
        "hits INTEGER NOT NULL, objectives INTEGER NOT NULL, revives INTEGER NOT NULL,"
        "heals INTEGER NOT NULL, xp INTEGER NOT NULL, mastery_points INTEGER NOT NULL,"
        "ended_at INTEGER NOT NULL);"
        "CREATE INDEX IF NOT EXISTS idx_personal_reports_user ON personal_match_reports(user_id, ended_at DESC);"
        "CREATE INDEX IF NOT EXISTS idx_weapon_mastery_user ON weapon_mastery(user_id);"
        "CREATE INDEX IF NOT EXISTS idx_class_mastery_user ON class_mastery(user_id);"
        "CREATE TRIGGER IF NOT EXISTS clear_competitive_420 AFTER DELETE ON users BEGIN "
        "DELETE FROM weapon_mastery WHERE user_id=OLD.id;"
        "DELETE FROM class_mastery WHERE user_id=OLD.id;"
        "DELETE FROM daily_login WHERE user_id=OLD.id;"
        "DELETE FROM player_titles WHERE user_id=OLD.id;"
        "DELETE FROM personal_match_reports WHERE user_id=OLD.id; END;");
    if (result) result = executeSQL("PRAGMA user_version = 4;");

    if (result && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::open(const std::string& path) {
    if (isOpen) {
        close();
    }

    dbPath = path;
    int rc = sqlite3_open(path.c_str(), &db);
    
    if (rc != SQLITE_OK) {
        G_Printf("Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        db = nullptr;
        return false;
    }

    isOpen = true;
    
    // Bound transient lock waits without blocking the game loop indefinitely.
    if (sqlite3_busy_timeout(db, 25) != SQLITE_OK) {
        close();
        return false;
    }

    // Create tables if they don't exist
    if (!createTables()) {
        G_Printf("Failed to create database tables\n");
        close();
        return false;
    }

    std::string checkDetail;
    if (!quickCheck(&checkDetail)) {
        G_Printf("SQLite integrity check failed: %s\n", checkDetail.c_str());
        close();
        return false;
    }

    G_Printf("SQLite database opened: %s\n", path.c_str());
    return true;
}

///////////////////////////////////////////////////////////////////////////////

void Database::close() {
    if (db) {
        sqlite3_close_v2(db);
        db = nullptr;
    }
    isOpen = false;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::addUser(const std::string& guid, const std::string& hwid, const std::string& name) {
    if (!isOpen || !db) return false;

    const char* sql = "INSERT INTO users (guid, hwid, name, lastSeen) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        G_Printf("Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return false;
    }

    time_t now = time(nullptr);
    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, hwid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 4, (sqlite3_int64)now);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE) {
        G_Printf("Failed to insert user: %s\n", sqlite3_errmsg(db));
        return false;
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::userExists(const std::string& guid) {
    if (!isOpen || !db) return false;

    const char* sql = "SELECT id FROM users WHERE guid = ? LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    rc = sqlite3_step(stmt);
    
    bool exists = (rc == SQLITE_ROW);
    sqlite3_finalize(stmt);
    
    return exists;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::userExistsById(int id) {
    if (!isOpen || !db) return false;

    const char* sql = "SELECT id FROM users WHERE id = ? LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    
    bool exists = (rc == SQLITE_ROW);
    sqlite3_finalize(stmt);
    
    return exists;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getUserData(const std::string& guid, UserData& data) {
    if (!isOpen || !db) return false;

    const char* sql = "SELECT id, guid, level, lastSeen, name, hwid, title, commands, greeting, xp_skills, "
                      "muted, muteTime, muteExpiry, muteReason, muteAuthority, nospam_expiry, nospam_last_chat "
                      "FROM users WHERE guid = ? LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        data.id = sqlite3_column_int(stmt, 0);
        data.guid = (const char*)sqlite3_column_text(stmt, 1);
        data.level = sqlite3_column_int(stmt, 2);
        data.lastSeen = (time_t)sqlite3_column_int64(stmt, 3);
        
        const char* name = (const char*)sqlite3_column_text(stmt, 4);
        data.name = name ? name : "";
        
        const char* hwid = (const char*)sqlite3_column_text(stmt, 5);
        data.hwid = hwid ? hwid : "";
        
        const char* title = (const char*)sqlite3_column_text(stmt, 6);
        data.title = title ? title : "";
        
        const char* commands = (const char*)sqlite3_column_text(stmt, 7);
        data.commands = commands ? commands : "";
        
        const char* greeting = (const char*)sqlite3_column_text(stmt, 8);
        data.greeting = greeting ? greeting : "";
        
        const char* xp_skills = (const char*)sqlite3_column_text(stmt, 9);
        data.xp_skills = xp_skills ? xp_skills : "";
        
        data.muted = sqlite3_column_int(stmt, 10) != 0;
        data.muteTime = (time_t)sqlite3_column_int64(stmt, 11);
        data.muteExpiry = (time_t)sqlite3_column_int64(stmt, 12);
        
        const char* muteReason = (const char*)sqlite3_column_text(stmt, 13);
        data.muteReason = muteReason ? muteReason : "";
        
        const char* muteAuthority = (const char*)sqlite3_column_text(stmt, 14);
        data.muteAuthority = muteAuthority ? muteAuthority : "";
        data.nospamExpiry = (time_t)sqlite3_column_int64(stmt, 15);
        data.nospamLastChat = (time_t)sqlite3_column_int64(stmt, 16);
        
        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getUserDataById(int id, UserData& data) {
    if (!isOpen || !db) return false;

    const char* sql = "SELECT id, guid, level, lastSeen, name, hwid, title, commands, greeting, xp_skills, "
                      "muted, muteTime, muteExpiry, muteReason, muteAuthority, nospam_expiry, nospam_last_chat "
                      "FROM users WHERE id = ? LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        data.id = sqlite3_column_int(stmt, 0);
        data.guid = (const char*)sqlite3_column_text(stmt, 1);
        data.level = sqlite3_column_int(stmt, 2);
        data.lastSeen = (time_t)sqlite3_column_int64(stmt, 3);
        
        const char* name = (const char*)sqlite3_column_text(stmt, 4);
        data.name = name ? name : "";
        
        const char* hwid = (const char*)sqlite3_column_text(stmt, 5);
        data.hwid = hwid ? hwid : "";
        
        const char* title = (const char*)sqlite3_column_text(stmt, 6);
        data.title = title ? title : "";
        
        const char* commands = (const char*)sqlite3_column_text(stmt, 7);
        data.commands = commands ? commands : "";
        
        const char* greeting = (const char*)sqlite3_column_text(stmt, 8);
        data.greeting = greeting ? greeting : "";
        
        const char* xp_skills = (const char*)sqlite3_column_text(stmt, 9);
        data.xp_skills = xp_skills ? xp_skills : "";
        
        data.muted = sqlite3_column_int(stmt, 10) != 0;
        data.muteTime = (time_t)sqlite3_column_int64(stmt, 11);
        data.muteExpiry = (time_t)sqlite3_column_int64(stmt, 12);
        
        const char* muteReason = (const char*)sqlite3_column_text(stmt, 13);
        data.muteReason = muteReason ? muteReason : "";
        
        const char* muteAuthority = (const char*)sqlite3_column_text(stmt, 14);
        data.muteAuthority = muteAuthority ? muteAuthority : "";
        data.nospamExpiry = (time_t)sqlite3_column_int64(stmt, 15);
        data.nospamLastChat = (time_t)sqlite3_column_int64(stmt, 16);
        
        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::setLevel(int id, int level) {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET level = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, level);
    sqlite3_bind_int(stmt, 2, id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::updateLastSeen(int id, time_t lastSeen) {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET lastSeen = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int64(stmt, 1, (sqlite3_int64)lastSeen);
    sqlite3_bind_int(stmt, 2, id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::updateName(int id, const std::string& name) {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET name = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::addHwid(int id, const std::string& hwid) {
    if (!isOpen || !db) return false;

    // Get current HWID
    UserData data;
    if (!getUserDataById(id, data)) {
        return false;
    }

    // Check if HWID already exists (exact match or in space-separated list)
    if (!data.hwid.empty()) {
        // Split existing HWIDs by space and check each one
        std::stringstream ss(data.hwid);
        std::string existingHwid;
        while (ss >> existingHwid) {
            if (existingHwid == hwid) {
                // Already exists, no need to add
                return true;
            }
        }
        
        // Not found, append with space separator
        std::string newHwid = data.hwid + " " + hwid;
        
        const char* sql = "UPDATE users SET hwid = ? WHERE id = ?;";
        sqlite3_stmt* stmt = nullptr;
        
        int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return false;
        }

        sqlite3_bind_text(stmt, 1, newHwid.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, id);
        
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        return rc == SQLITE_DONE;
    } else {
        // No existing HWID, just set it
        const char* sql = "UPDATE users SET hwid = ? WHERE id = ?;";
        sqlite3_stmt* stmt = nullptr;
        
        int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
        if (rc != SQLITE_OK) {
            return false;
        }

        sqlite3_bind_text(stmt, 1, hwid.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, id);
        
        rc = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        return rc == SQLITE_DONE;
    }
}

///////////////////////////////////////////////////////////////////////////////

bool Database::setXpSkills(int id, const std::string& xpSkills) {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET xp_skills = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, xpSkills.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::setMuted(int id, bool muted) {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET muted = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, muted ? 1 : 0);
    sqlite3_bind_int(stmt, 2, id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::setMuteData(int userId, bool muted, time_t muteTime, time_t muteExpiry, 
                          const std::string& reason, const std::string& authority) {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET muted = ?, muteTime = ?, muteExpiry = ?, "
                      "muteReason = ?, muteAuthority = ? WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, muted ? 1 : 0);
    sqlite3_bind_int64(stmt, 2, (sqlite3_int64)muteTime);
    sqlite3_bind_int64(stmt, 3, (sqlite3_int64)muteExpiry);
    sqlite3_bind_text(stmt, 4, reason.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, authority.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 6, userId);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getUserByGuid(const std::string& guid, UserData& data) {
    // Alias for getUserData for compatibility
    return getUserData(guid, data);
}

///////////////////////////////////////////////////////////////////////////////

bool Database::banUser(const std::string& guid, const std::string& hwid, const std::string& ip,
                       const std::string& name, const std::string& banned_by, 
                       const std::string& reason, time_t expires) {
    if (!isOpen || !db) return false;

    const char* sql = "INSERT INTO bans (guid, hwid, ip, name, banned_by, ban_date, expires, reason) "
                      "VALUES (?, ?, ?, ?, ?, datetime('now'), ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, hwid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, ip.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, banned_by.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 6, (sqlite3_int64)expires);
    sqlite3_bind_text(stmt, 7, reason.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::isBanned(const std::string& guid, const std::string& hwid, BanData& banData) {
    if (!isOpen || !db) return false;

    // Check for permanent ban or unexpired ban by GUID or HWID
    const char* sql = "SELECT id, name, guid, hwid, ip, banned_by, ban_date, expires, reason "
                      "FROM bans "
                      "WHERE ((guid = ? AND guid <> '') OR (hwid = ? AND hwid <> '')) "
                      "AND (expires = 0 OR expires > ?) "
                      "ORDER BY id DESC LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    time_t now = time(nullptr);
    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, hwid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 3, (sqlite3_int64)now);

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        banData.id = sqlite3_column_int(stmt, 0);
        
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        banData.name = name ? name : "";
        
        banData.guid = (const char*)sqlite3_column_text(stmt, 2);
        
        const char* hwid_val = (const char*)sqlite3_column_text(stmt, 3);
        banData.hwid = hwid_val ? hwid_val : "";
        
        const char* ip = (const char*)sqlite3_column_text(stmt, 4);
        banData.ip = ip ? ip : "";
        
        const char* banned_by = (const char*)sqlite3_column_text(stmt, 5);
        banData.banned_by = banned_by ? banned_by : "";
        
        const char* ban_date = (const char*)sqlite3_column_text(stmt, 6);
        banData.ban_date = ban_date ? ban_date : "";
        
        banData.expires = (time_t)sqlite3_column_int64(stmt, 7);
        
        const char* reason = (const char*)sqlite3_column_text(stmt, 8);
        banData.reason = reason ? reason : "";
        
        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::isIpBanned(const std::string& ip, BanData& banData) {
    if (!isOpen || !db) return false;

    const char* sql = "SELECT id, name, guid, hwid, ip, banned_by, ban_date, expires, reason "
                      "FROM bans "
                      "WHERE ip = ? AND ip <> '' AND (expires = 0 OR expires > ?) "
                      "ORDER BY id DESC LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    time_t now = time(nullptr);
    sqlite3_bind_text(stmt, 1, ip.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 2, (sqlite3_int64)now);

    rc = sqlite3_step(stmt);

    if (rc == SQLITE_ROW) {
        banData.id = sqlite3_column_int(stmt, 0);
        
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        banData.name = name ? name : "";
        
        const char* guid = (const char*)sqlite3_column_text(stmt, 2);
        banData.guid = guid ? guid : "";
        
        const char* hwid = (const char*)sqlite3_column_text(stmt, 3);
        banData.hwid = hwid ? hwid : "";
        
        banData.ip = (const char*)sqlite3_column_text(stmt, 4);
        
        const char* banned_by = (const char*)sqlite3_column_text(stmt, 5);
        banData.banned_by = banned_by ? banned_by : "";
        
        const char* ban_date = (const char*)sqlite3_column_text(stmt, 6);
        banData.ban_date = ban_date ? ban_date : "";
        
        banData.expires = (time_t)sqlite3_column_int64(stmt, 7);
        
        const char* reason = (const char*)sqlite3_column_text(stmt, 8);
        banData.reason = reason ? reason : "";
        
        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::unbanUser(const std::string& guid) {
    if (!isOpen || !db) return false;

    const char* sql = "DELETE FROM bans WHERE guid = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    // Only return true if rows were actually deleted
    return rc == SQLITE_DONE && sqlite3_changes(db) > 0;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::addNameAlias(int userId, const std::string& cleanName, const std::string& name) {
    if (!isOpen || !db) return false;

    const char* sql = "INSERT OR IGNORE INTO names (user_id, clean_name, name) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, userId);
    sqlite3_bind_text(stmt, 2, cleanName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, name.c_str(), -1, SQLITE_TRANSIENT);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::levelExists(int level) {
    if (!isOpen || !db) return false;

    const char* sql = "SELECT level FROM levels WHERE level = ? LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, level);
    rc = sqlite3_step(stmt);
    
    bool exists = (rc == SQLITE_ROW);
    sqlite3_finalize(stmt);
    
    return exists;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getMapRecords(const std::string& mapName, MapRecords& records) {
    records = MapRecords();
    if (!isOpen || !db || mapName.empty()) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT spree_record, spree_player, spree_date, frag_record, frag_player, frag_date "
                      "FROM maps WHERE map_name = ? LIMIT 1;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, mapName.c_str(), -1, SQLITE_TRANSIENT);
    const int rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW) {
        records.spreeRecord = sqlite3_column_int(stmt, 0);
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        records.spreePlayer = name ? name : "";
        records.spreeDate = (time_t)sqlite3_column_int64(stmt, 2);
        records.fragRecord = sqlite3_column_int(stmt, 3);
        name = (const char*)sqlite3_column_text(stmt, 4);
        records.fragPlayer = name ? name : "";
        records.fragDate = (time_t)sqlite3_column_int64(stmt, 5);
    }
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW || rc == SQLITE_DONE;
}

bool Database::updateMapRecords(const std::string& mapName, const MapRecords& records, int& changed) {
    changed = 0;
    if (!isOpen || !db || mapName.empty()) return false;
    if (records.spreeRecord <= 0 && records.fragRecord <= 0) return true;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    sqlite3_stmt* stmt = nullptr;
    bool ok = sqlite3_prepare_v2(db, "INSERT OR IGNORE INTO maps(map_name) VALUES(?);", -1, &stmt, nullptr) == SQLITE_OK;
    if (ok) {
        ok = sqlite3_bind_text(stmt, 1, mapName.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK &&
             sqlite3_step(stmt) == SQLITE_DONE;
    }
    sqlite3_finalize(stmt);
    const char* sql[] = {
        "UPDATE maps SET spree_record=?1, spree_player=?2, spree_date=?3 WHERE map_name=?4 AND COALESCE(spree_record,0)<?1;",
        "UPDATE maps SET frag_record=?1, frag_player=?2, frag_date=?3 WHERE map_name=?4 AND COALESCE(frag_record,0)<?1;"
    };
    for (int i = 0; ok && i < 2; ++i) {
        const int value = i ? records.fragRecord : records.spreeRecord;
        if (value <= 0) continue;
        const std::string& name = i ? records.fragPlayer : records.spreePlayer;
        const time_t date = i ? records.fragDate : records.spreeDate;
        stmt = nullptr;
        ok = sqlite3_prepare_v2(db, sql[i], -1, &stmt, nullptr) == SQLITE_OK;
        if (ok) {
            ok = sqlite3_bind_int(stmt, 1, value) == SQLITE_OK &&
                 sqlite3_bind_text(stmt, 2, name.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK &&
                 sqlite3_bind_int64(stmt, 3, (sqlite3_int64)date) == SQLITE_OK &&
                 sqlite3_bind_text(stmt, 4, mapName.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK &&
                 sqlite3_step(stmt) == SQLITE_DONE;
            if (ok && sqlite3_changes(db)) changed |= 1 << i;
        }
        sqlite3_finalize(stmt);
    }
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    changed = 0;
    return false;
}

bool Database::updateMapSpreeRecord(const std::string& mapName, int spreeRecord,
                                   const std::string& spreePlayer, time_t spreeDate) {
    MapRecords records;
    records.spreeRecord = spreeRecord;
    records.spreePlayer = spreePlayer;
    records.spreeDate = spreeDate;
    int changed;
    return updateMapRecords(mapName, records, changed);
}

bool Database::setNospamExpiry(int userId, time_t expiry) {
    if (!isOpen || !db || userId <= 0 || expiry < (time_t)-1) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "UPDATE users SET nospam_expiry=?, nospam_last_chat=0 WHERE id=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    const bool ok = sqlite3_bind_int64(stmt, 1, (sqlite3_int64)expiry) == SQLITE_OK &&
                    sqlite3_bind_int(stmt, 2, userId) == SQLITE_OK &&
                    sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) > 0;
    sqlite3_finalize(stmt);
    return ok;
}

bool Database::setNospamLastChat(int userId, time_t lastChat) {
    if (!isOpen || !db || userId <= 0 || lastChat < 0) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "UPDATE users SET nospam_last_chat=?1 WHERE id=?2 "
                      "AND (nospam_expiry=-1 OR nospam_expiry>?1) "
                      "AND (COALESCE(nospam_last_chat,0)=0 OR nospam_last_chat<=?1-60);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    const bool ok = sqlite3_bind_int64(stmt, 1, (sqlite3_int64)lastChat) == SQLITE_OK &&
                    sqlite3_bind_int(stmt, 2, userId) == SQLITE_OK &&
                    sqlite3_step(stmt) == SQLITE_DONE && sqlite3_changes(db) > 0;
    sqlite3_finalize(stmt);
    return ok;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::unbanById(int banId) {
    if (!isOpen || !db) return false;

    const char* sql = "DELETE FROM bans WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, banId);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    // Only return true if rows were actually deleted
    return rc == SQLITE_DONE && sqlite3_changes(db) > 0;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getBanList(std::vector<BanData>& bans) {
    if (!isOpen || !db) return false;

    bans.clear();
    
    const char* sql = "SELECT id, name, guid, hwid, ip, banned_by, ban_date, expires, reason "
                      "FROM bans ORDER BY id DESC;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        BanData banData;
        banData.id = sqlite3_column_int(stmt, 0);
        
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        banData.name = name ? name : "";
        
        const char* guid = (const char*)sqlite3_column_text(stmt, 2);
        banData.guid = guid ? guid : "";
        
        const char* hwid = (const char*)sqlite3_column_text(stmt, 3);
        banData.hwid = hwid ? hwid : "";
        
        const char* ip = (const char*)sqlite3_column_text(stmt, 4);
        banData.ip = ip ? ip : "";
        
        const char* banned_by = (const char*)sqlite3_column_text(stmt, 5);
        banData.banned_by = banned_by ? banned_by : "";
        
        const char* ban_date = (const char*)sqlite3_column_text(stmt, 6);
        banData.ban_date = ban_date ? ban_date : "";
        
        banData.expires = (time_t)sqlite3_column_int64(stmt, 7);
        
        const char* reason = (const char*)sqlite3_column_text(stmt, 8);
        banData.reason = reason ? reason : "";
        
        bans.push_back(banData);
    }

    sqlite3_finalize(stmt);
    return true;
}

///////////////////////////////////////////////////////////////////////////////

int Database::getBanCount() {
    if (!isOpen || !db) return 0;

    const char* sql = "SELECT COUNT(*) FROM bans;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return 0;
    }

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getUserList(std::vector<UserData>& users) {
    if (!isOpen || !db) return false;

    users.clear();
    
    const char* sql = "SELECT id, guid, level, lastSeen, name, hwid, title, commands, greeting, xp_skills, muted "
                      "FROM users ORDER BY lastSeen DESC;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        UserData data;
        data.id = sqlite3_column_int(stmt, 0);
        
        const char* guid = (const char*)sqlite3_column_text(stmt, 1);
        data.guid = guid ? guid : "";
        
        data.level = sqlite3_column_int(stmt, 2);
        data.lastSeen = (time_t)sqlite3_column_int64(stmt, 3);
        
        const char* name = (const char*)sqlite3_column_text(stmt, 4);
        data.name = name ? name : "";
        
        const char* hwid = (const char*)sqlite3_column_text(stmt, 5);
        data.hwid = hwid ? hwid : "";
        
        const char* title = (const char*)sqlite3_column_text(stmt, 6);
        data.title = title ? title : "";
        
        const char* commands = (const char*)sqlite3_column_text(stmt, 7);
        data.commands = commands ? commands : "";
        
        const char* greeting = (const char*)sqlite3_column_text(stmt, 8);
        data.greeting = greeting ? greeting : "";
        
        const char* xp_skills = (const char*)sqlite3_column_text(stmt, 9);
        data.xp_skills = xp_skills ? xp_skills : "";
        
        data.muted = sqlite3_column_int(stmt, 10) != 0;
        
        users.push_back(data);
    }

    sqlite3_finalize(stmt);
    return true;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::searchUsersByName(const std::string& name, std::vector<UserData>& users) {
    if (!isOpen || !db) return false;

    users.clear();
    
    const char* sql = "SELECT id, guid, level, lastSeen, name, hwid, title, commands, greeting, xp_skills, muted "
                      "FROM users WHERE name LIKE ? ESCAPE '\\' ORDER BY lastSeen DESC;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    // Escape SQL LIKE wildcards in the search pattern
    std::string escapedName;
    for (std::string::const_iterator it = name.begin(); it != name.end(); ++it) {
        if (*it == '%' || *it == '_') {
            escapedName += '\\';
        }
        escapedName += *it;
    }
    std::string pattern = "%" + escapedName + "%";
    sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_TRANSIENT);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        UserData data;
        data.id = sqlite3_column_int(stmt, 0);
        
        const char* guid = (const char*)sqlite3_column_text(stmt, 1);
        data.guid = guid ? guid : "";
        
        data.level = sqlite3_column_int(stmt, 2);
        data.lastSeen = (time_t)sqlite3_column_int64(stmt, 3);
        
        const char* name_col = (const char*)sqlite3_column_text(stmt, 4);
        data.name = name_col ? name_col : "";
        
        const char* hwid = (const char*)sqlite3_column_text(stmt, 5);
        data.hwid = hwid ? hwid : "";
        
        const char* title = (const char*)sqlite3_column_text(stmt, 6);
        data.title = title ? title : "";
        
        const char* commands = (const char*)sqlite3_column_text(stmt, 7);
        data.commands = commands ? commands : "";
        
        const char* greeting = (const char*)sqlite3_column_text(stmt, 8);
        data.greeting = greeting ? greeting : "";
        
        const char* xp_skills = (const char*)sqlite3_column_text(stmt, 9);
        data.xp_skills = xp_skills ? xp_skills : "";
        
        data.muted = sqlite3_column_int(stmt, 10) != 0;
        
        users.push_back(data);
    }

    sqlite3_finalize(stmt);
    return true;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::deleteUser(int id) {
    if (!isOpen || !db) return false;

    const char* sql = "DELETE FROM users WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, id);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::deleteUserByGuid(const std::string& guid) {
    if (!isOpen || !db) return false;

    const char* sql = "DELETE FROM users WHERE guid = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, guid.c_str(), -1, SQLITE_TRANSIENT);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return rc == SQLITE_DONE;
}

///////////////////////////////////////////////////////////////////////////////

int Database::getUserCount() {
    if (!isOpen || !db) return 0;

    const char* sql = "SELECT COUNT(*) FROM users;";
    sqlite3_stmt* stmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return 0;
    }

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;
}

///////////////////////////////////////////////////////////////////////////////

bool Database::resetAllXp() {
    if (!isOpen || !db) return false;

    const char* sql = "UPDATE users SET xp_skills = NULL;";
    return executeSQL(sql);
}

///////////////////////////////////////////////////////////////////////////////

bool Database::getOrCreateUser(const std::string& guid, const std::string& name, UserData& data) {
    if (!isOpen || !db) return false;

    // First try to get existing user
    if (getUserData(guid, data)) {
        return true;
    }

    // User doesn't exist, create new one
    if (!addUser(guid, "", name)) {
        return false;
    }

    // Now fetch the newly created user
    return getUserData(guid, data);
}

///////////////////////////////////////////////////////////////////////////////

bool Database::recordWeaponMastery(int userId, const progression::MasteryUpdate& d) {
    if (!isOpen || userId <= 0 || d.weapon.empty() || d.weapon.size() > 32) return false;
    const char* sql = "INSERT INTO weapon_mastery(user_id,weapon,kills,deaths,shots,hits,headshots,longshots,usage_ms,updated_at) "
        "VALUES(?,?,?,?,?,?,?,?,?,?) ON CONFLICT(user_id,weapon) DO UPDATE SET "
        "kills=kills+excluded.kills,deaths=deaths+excluded.deaths,shots=shots+excluded.shots,"
        "hits=hits+excluded.hits,headshots=headshots+excluded.headshots,longshots=longshots+excluded.longshots,"
        "usage_ms=usage_ms+excluded.usage_ms,updated_at=excluded.updated_at;";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    sqlite3_bind_text(st, 2, d.weapon.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(st, 3, (std::clamp)(d.kills, 0, 100000000));
    sqlite3_bind_int(st, 4, (std::clamp)(d.deaths, 0, 100000000));
    sqlite3_bind_int(st, 5, (std::clamp)(d.shots, 0, 100000000));
    sqlite3_bind_int(st, 6, (std::clamp)(d.hits, 0, 100000000));
    sqlite3_bind_int(st, 7, (std::clamp)(d.headshots, 0, 100000000));
    sqlite3_bind_int(st, 8, (std::clamp)(d.longshots, 0, 100000000));
    sqlite3_bind_int64(st, 9, std::clamp<int64_t>(d.usageMs, 0, 1000000000000LL));
    sqlite3_bind_int64(st, 10, static_cast<int64_t>(time(nullptr)));
    const bool ok = sqlite3_step(st) == SQLITE_DONE;
    sqlite3_finalize(st);
    return ok;
}
bool Database::readWeaponMastery(int userId, const std::string& weapon, progression::WeaponMasteryStats& out) {
    out = {};
    if (!isOpen || userId <= 0) return false;
    sqlite3_stmt* st = nullptr;
    const char* sql = "SELECT kills,deaths,shots,hits,headshots,longshots,usage_ms FROM weapon_mastery WHERE user_id=? AND weapon=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    sqlite3_bind_text(st, 2, weapon.c_str(), -1, SQLITE_TRANSIENT);
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        out.kills = sqlite3_column_int64(st, 0); out.deaths = sqlite3_column_int64(st, 1);
        out.shots = sqlite3_column_int64(st, 2); out.hits = sqlite3_column_int64(st, 3);
        out.headshots = sqlite3_column_int64(st, 4); out.longshots = sqlite3_column_int64(st, 5);
        out.usageMs = sqlite3_column_int64(st, 6);
        ok = true;
    }
    sqlite3_finalize(st);
    return ok;
}
bool Database::readBestWeaponMastery(int userId, std::string& weapon, progression::WeaponMasteryStats& out) {
    weapon.clear(); out = {};
    if (!isOpen || userId <= 0) return false;
    sqlite3_stmt* st = nullptr;
    const char* sql = "SELECT weapon,kills,deaths,shots,hits,headshots,longshots,usage_ms FROM weapon_mastery "
        "WHERE user_id=? ORDER BY (kills*10 + headshots*5 + longshots*4 + usage_ms/60000 + "
        "CASE WHEN shots>0 THEN (hits*20)/shots ELSE 0 END) DESC, weapon LIMIT 1;";
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        const char* w = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        weapon = w ? w : "";
        out.kills = sqlite3_column_int64(st, 1); out.deaths = sqlite3_column_int64(st, 2);
        out.shots = sqlite3_column_int64(st, 3); out.hits = sqlite3_column_int64(st, 4);
        out.headshots = sqlite3_column_int64(st, 5); out.longshots = sqlite3_column_int64(st, 6);
        out.usageMs = sqlite3_column_int64(st, 7);
        ok = !weapon.empty();
    }
    sqlite3_finalize(st);
    return ok;
}
bool Database::recordClassMastery(int userId, progression::PlayerClass cls, const progression::ClassMasteryStats& d) {
    if (!isOpen || userId <= 0) return false;
    const char* sql = "INSERT INTO class_mastery(user_id,class_id,combat,revives,healing,ammo_support,objectives,defense,recon,updated_at) "
        "VALUES(?,?,?,?,?,?,?,?,?,?) ON CONFLICT(user_id,class_id) DO UPDATE SET combat=combat+excluded.combat,"
        "revives=revives+excluded.revives,healing=healing+excluded.healing,ammo_support=ammo_support+excluded.ammo_support,"
        "objectives=objectives+excluded.objectives,defense=defense+excluded.defense,recon=recon+excluded.recon,updated_at=excluded.updated_at;";
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    sqlite3_bind_int(st, 2, static_cast<int>(cls));
    sqlite3_bind_int64(st, 3, std::clamp<int64_t>(d.combat, 0, 100000000));
    sqlite3_bind_int64(st, 4, std::clamp<int64_t>(d.revives, 0, 100000000));
    sqlite3_bind_int64(st, 5, std::clamp<int64_t>(d.healing, 0, 100000000));
    sqlite3_bind_int64(st, 6, std::clamp<int64_t>(d.ammoSupport, 0, 100000000));
    sqlite3_bind_int64(st, 7, std::clamp<int64_t>(d.objectives, 0, 100000000));
    sqlite3_bind_int64(st, 8, std::clamp<int64_t>(d.defense, 0, 100000000));
    sqlite3_bind_int64(st, 9, std::clamp<int64_t>(d.recon, 0, 100000000));
    sqlite3_bind_int64(st, 10, static_cast<int64_t>(time(nullptr)));
    const bool ok = sqlite3_step(st) == SQLITE_DONE;
    sqlite3_finalize(st);
    return ok;
}
bool Database::readClassMastery(int userId, progression::PlayerClass cls, progression::ClassMasteryStats& out) {
    out = {};
    if (!isOpen || userId <= 0) return false;
    sqlite3_stmt* st = nullptr;
    const char* sql = "SELECT combat,revives,healing,ammo_support,objectives,defense,recon FROM class_mastery WHERE user_id=? AND class_id=?;";
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    sqlite3_bind_int(st, 2, static_cast<int>(cls));
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        out.combat = sqlite3_column_int64(st, 0); out.revives = sqlite3_column_int64(st, 1);
        out.healing = sqlite3_column_int64(st, 2); out.ammoSupport = sqlite3_column_int64(st, 3);
        out.objectives = sqlite3_column_int64(st, 4); out.defense = sqlite3_column_int64(st, 5);
        out.recon = sqlite3_column_int64(st, 6); ok = true;
    }
    sqlite3_finalize(st);
    return ok;
}
bool Database::readAllClassMastery(int userId, std::vector<progression::ClassMasteryStats>& out) {
    out.assign(static_cast<std::size_t>(progression::PlayerClass::Count), progression::ClassMasteryStats{});
    if (!isOpen || userId <= 0) return false;
    for (int i = 0; i < static_cast<int>(progression::PlayerClass::Count); ++i)
        readClassMastery(userId, static_cast<progression::PlayerClass>(i), out[static_cast<std::size_t>(i)]);
    return true;
}
bool Database::claimDailyLogin(int userId, int64_t nowSeconds, int playedSecondsToday,
                               progression::DailyClaimResult& out) {
    out = {};
    if (!isOpen || userId <= 0 || !executeSQL("BEGIN IMMEDIATE;")) return false;
    progression::DailyLoginState state;
    sqlite3_stmt* st = nullptr;
    bool ok = sqlite3_prepare_v2(db, "SELECT last_claim_day,streak,cycle_day,total_claims,last_known_day FROM daily_login WHERE user_id=?;", -1, &st, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_int(st, 1, userId);
        if (sqlite3_step(st) == SQLITE_ROW) {
            state.lastClaimDay = sqlite3_column_int64(st, 0);
            state.streak = sqlite3_column_int(st, 1);
            state.cycleDay = sqlite3_column_int(st, 2);
            state.totalClaims = sqlite3_column_int(st, 3);
            state.lastKnownDay = sqlite3_column_int64(st, 4);
        }
    }
    sqlite3_finalize(st);
    if (ok) out = progression::ClaimDailyReward(state, nowSeconds, playedSecondsToday);
    if (ok && (out.claimed || out.duplicate || out.rollbackRejected)) {
        st = nullptr;
        const char* sql = "INSERT INTO daily_login(user_id,last_claim_day,streak,cycle_day,total_claims,last_known_day,updated_at) "
            "VALUES(?,?,?,?,?,?,?) ON CONFLICT(user_id) DO UPDATE SET last_claim_day=excluded.last_claim_day,"
            "streak=excluded.streak,cycle_day=excluded.cycle_day,total_claims=excluded.total_claims,"
            "last_known_day=excluded.last_known_day,updated_at=excluded.updated_at;";
        ok = sqlite3_prepare_v2(db, sql, -1, &st, nullptr) == SQLITE_OK;
        if (ok) {
            sqlite3_bind_int(st, 1, userId);
            sqlite3_bind_int64(st, 2, state.lastClaimDay);
            sqlite3_bind_int(st, 3, state.streak);
            sqlite3_bind_int(st, 4, state.cycleDay);
            sqlite3_bind_int(st, 5, state.totalClaims);
            sqlite3_bind_int64(st, 6, state.lastKnownDay);
            sqlite3_bind_int64(st, 7, nowSeconds);
            ok = sqlite3_step(st) == SQLITE_DONE;
        }
        sqlite3_finalize(st);
    }
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}
bool Database::readDailyLogin(int userId, progression::DailyLoginState& out) {
    out = {};
    if (!isOpen || userId <= 0) return false;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT last_claim_day,streak,cycle_day,total_claims,last_known_day FROM daily_login WHERE user_id=?;", -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        out.lastClaimDay = sqlite3_column_int64(st, 0); out.streak = sqlite3_column_int(st, 1);
        out.cycleDay = sqlite3_column_int(st, 2); out.totalClaims = sqlite3_column_int(st, 3);
        out.lastKnownDay = sqlite3_column_int64(st, 4); ok = true;
    }
    sqlite3_finalize(st);
    return ok;
}
bool Database::unlockTitle(int userId, const std::string& titleKey, int64_t nowSeconds) {
    if (!isOpen || userId <= 0 || titleKey.empty() || titleKey.size() > 40) return false;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, "INSERT OR IGNORE INTO player_titles(user_id,title_key,unlocked_at) VALUES(?,?,?);", -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    sqlite3_bind_text(st, 2, titleKey.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(st, 3, nowSeconds);
    const bool ok = sqlite3_step(st) == SQLITE_DONE;
    sqlite3_finalize(st);
    return ok;
}
bool Database::readTitles(int userId, std::vector<std::string>& out) {
    out.clear();
    if (!isOpen || userId <= 0) return false;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT title_key FROM player_titles WHERE user_id=? ORDER BY unlocked_at,title_key;", -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    while (sqlite3_step(st) == SQLITE_ROW) {
        const char* key = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        if (key) out.emplace_back(key);
    }
    sqlite3_finalize(st);
    return true;
}
bool Database::selectTitle(int userId, const std::string& titleKey) {
    if (!isOpen || userId <= 0 || titleKey.size() > 48) return false;
    sqlite3_stmt* st = nullptr;
    if (sqlite3_prepare_v2(db, "INSERT INTO player_cosmetics(player,avatar,title) VALUES(?,0,?) ON CONFLICT(player) DO UPDATE SET title=excluded.title;", -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    sqlite3_bind_text(st, 2, titleKey.c_str(), -1, SQLITE_TRANSIENT);
    const bool ok = sqlite3_step(st) == SQLITE_DONE;
    sqlite3_finalize(st);
    return ok;
}
bool Database::recordPersonalReport(int userId, const std::string& map, int team, int kills, int deaths,
    int assists, int headshots, int shots, int hits, int objectives, int revives, int heals, int xp,
    int masteryPoints, int64_t endedAt) {
    if (!isOpen || userId <= 0) return false;
    if (!executeSQL("BEGIN IMMEDIATE;")) return false;
    sqlite3_stmt* st = nullptr;
    const char* sql = "INSERT INTO personal_match_reports(user_id,map,team,kills,deaths,assists,headshots,shots,hits,objectives,revives,heals,xp,mastery_points,ended_at) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?);";
    bool ok = sqlite3_prepare_v2(db, sql, -1, &st, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_int(st, 1, userId);
        sqlite3_bind_text(st, 2, map.substr(0, 64).c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(st, 3, team); sqlite3_bind_int(st, 4, (std::max)(0, kills));
        sqlite3_bind_int(st, 5, (std::max)(0, deaths)); sqlite3_bind_int(st, 6, (std::max)(0, assists));
        sqlite3_bind_int(st, 7, (std::max)(0, headshots)); sqlite3_bind_int(st, 8, (std::max)(0, shots));
        sqlite3_bind_int(st, 9, (std::max)(0, hits)); sqlite3_bind_int(st, 10, (std::max)(0, objectives));
        sqlite3_bind_int(st, 11, (std::max)(0, revives)); sqlite3_bind_int(st, 12, (std::max)(0, heals));
        sqlite3_bind_int(st, 13, (std::max)(0, xp)); sqlite3_bind_int(st, 14, (std::max)(0, masteryPoints));
        sqlite3_bind_int64(st, 15, endedAt);
        ok = sqlite3_step(st) == SQLITE_DONE;
    }
    sqlite3_finalize(st);
    if (ok) executeSQLSilent("DELETE FROM personal_match_reports WHERE user_id IN (SELECT user_id FROM personal_match_reports GROUP BY user_id HAVING COUNT(*) > 20) AND id NOT IN (SELECT id FROM personal_match_reports p2 WHERE p2.user_id = personal_match_reports.user_id ORDER BY ended_at DESC LIMIT 20);");
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
}
bool Database::readRecentReport(int userId, std::string& out) {
    out.clear();
    if (!isOpen || userId <= 0) return false;
    sqlite3_stmt* st = nullptr;
    const char* sql = "SELECT r.map,r.kills,r.deaths,r.assists,r.headshots,r.shots,r.hits,r.objectives,r.revives,r.heals,r.xp,r.mastery_points,r.ended_at,"
        "COALESCE(u.level,0),COALESCE(pm.prestige,0),COALESCE(NULLIF(pc.title,''), NULLIF(u.title,''), ''),"
        "(SELECT COUNT(*) FROM player_achievements a WHERE a.user_id=r.user_id) "
        "FROM personal_match_reports r LEFT JOIN users u ON u.id=r.user_id "
        "LEFT JOIN player_meta pm ON pm.user_id=r.user_id "
        "LEFT JOIN player_cosmetics pc ON pc.player=r.user_id "
        "WHERE r.user_id=? ORDER BY r.ended_at DESC, r.id DESC LIMIT 1;";
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(st, 1, userId);
    bool ok = false;
    if (sqlite3_step(st) == SQLITE_ROW) {
        char buf[460];
        const char* map = reinterpret_cast<const char*>(sqlite3_column_text(st, 0));
        const char* title = reinterpret_cast<const char*>(sqlite3_column_text(st, 15));
        const int shots = sqlite3_column_int(st, 5), hits = sqlite3_column_int(st, 6);
        const int acc = shots > 0 ? (std::clamp)(hits * 100 / shots, 0, 100) : -1;
        char accBuf[16];
        if (acc >= 0) std::snprintf(accBuf, sizeof(accBuf), "%d pct", acc); else std::snprintf(accBuf, sizeof(accBuf), "n/a");
        std::snprintf(buf, sizeof(buf),
            "MATCH REPORT [%s]: K %d D %d A %d | acc %s HS %d | objectives %d revives %d heals %d | XP %d | mastery +%d | rank level %d prestige %d | title %s | achievements %d",
            map ? map : "unknown", sqlite3_column_int(st, 1), sqlite3_column_int(st, 2),
            sqlite3_column_int(st, 3), accBuf, sqlite3_column_int(st, 4),
            sqlite3_column_int(st, 7), sqlite3_column_int(st, 8), sqlite3_column_int(st, 9),
            sqlite3_column_int(st, 10), sqlite3_column_int(st, 11), sqlite3_column_int(st, 13),
            sqlite3_column_int(st, 14), (title && *title) ? title : "none", sqlite3_column_int(st, 16));
        out = buf;
        ok = true;
    }
    sqlite3_finalize(st);
    return ok;
}

int Database::migrateLevel(int fromLevel, int toLevel) {
    if (!isOpen || !db) return 0;

    // First count how many will be affected
    const char* countSql = "SELECT COUNT(*) FROM users WHERE level = ?;";
    sqlite3_stmt* countStmt = nullptr;
    
    int rc = sqlite3_prepare_v2(db, countSql, -1, &countStmt, nullptr);
    if (rc != SQLITE_OK) {
        return 0;
    }

    sqlite3_bind_int(countStmt, 1, fromLevel);
    int count = 0;
    if (sqlite3_step(countStmt) == SQLITE_ROW) {
        count = sqlite3_column_int(countStmt, 0);
    }
    sqlite3_finalize(countStmt);

    if (count == 0) {
        return 0;
    }

    // Now update all users from oldLevel to newLevel
    const char* sql = "UPDATE users SET level = ? WHERE level = ?;";
    sqlite3_stmt* stmt = nullptr;
    
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return 0;
    }

    sqlite3_bind_int(stmt, 1, toLevel);
    sqlite3_bind_int(stmt, 2, fromLevel);
    
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE) ? count : 0;
}

///////////////////////////////////////////////////////////////////////////////

int Database::importFromLegacyUserDB() {
    if (!isOpen || !db) return 0;

    G_Printf("^3[SQLite] Legacy UserDB migration is no longer supported.\n");
    G_Printf("^3[SQLite] The legacy user.db system has been removed.\n");
    G_Printf("^3[SQLite] User data is managed through the PARAZIT Database.\n");
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace parazit
