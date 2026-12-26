#include <filesystem>
#include <bgame/impl.h>
#include <game/parazit_database.h>
#include <game/parazit_roadmap_rules.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

static intptr_t QDECL syscallStub(intptr_t command, ...) {
    (void)command;
    return 0;
}

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

int main() {
    Engine::ptr = syscallStub;
    parazit::Database db;
    check(db.open(":memory:"), "open in-memory database");
    check(db.schemaVersion() == 3, "schema upgraded to version 3");
    check(db.quickCheck(), "quick_check after roadmap schema");
    const std::string guidA(40, 'a'), guidB(40, 'c');
    check(db.addUser(guidA, std::string(40, 'b'), "PlayerA"), "seed A");
    check(db.addUser(guidB, std::string(40, 'd'), "PlayerB"), "seed B");
    parazit::UserData a{}, b{};
    check(db.getUserData(guidA, a) && db.getUserData(guidB, b), "read users");

    // A single statistics batch commits all groups together; failed SQL leaves
    // no partial totals for a future retry to double-count.
    std::map<int, parazit::PlayerTotals> totals;
    totals[a.id].values[parazit::PlayerTotals::Kills] = 4;
    totals[b.id].values[parazit::PlayerTotals::Kills] = 2;
    std::map<int, std::vector<parazit::WeaponStatDelta>> weaponBatch;
    weaponBatch[a.id].push_back({"MP40", 4, 1, 7, 12});
    std::map<int, int64_t> assists{{a.id, 3}, {b.id, 2}};
    check(db.savePlayerStatisticsBatch(totals, weaponBatch, assists), "atomic stats batch");
    parazit::PlayerTotals total;
    parazit::PlayerRecords records;
    std::vector<parazit::WeaponStatRow> weapons;
    check(db.readPlayerTotals(a.id, total) && total.values[parazit::PlayerTotals::Kills] == 4, "batched player totals");
    check(db.readWeaponStats(a.id, weapons) && weapons.size() == 1 && weapons[0].kills == 4, "batched weapons");
    check(db.readPlayerRecords(a.id, records) && records.assists == 3, "batched assists");
    check(db.savePlayerStatisticsBatch({}, {}, {}), "empty batch");
    check(db.quickCheck(), "integrity after batched stats");

    // Map ratings: invalid values rejected, per-user updates replace, averages readable.
    check(!db.rateMap(a.id, "oasis", 0, 100) && !db.rateMap(a.id, "oasis", 6, 100), "invalid rating rejected");
    check(!db.rateMap(0, "oasis", 5, 100) && !db.rateMap(a.id, "", 5, 100), "invalid rating input rejected");
    check(db.rateMap(a.id, "oasis", 5, 100), "rate map A");
    check(db.rateMap(b.id, "oasis", 3, 101), "rate map B");
    double average = 0.0; int votes = 0;
    check(db.readMapRating("oasis", average, votes) && votes == 2 && average > 3.99 && average < 4.01,
          "map rating average");
    check(db.rateMap(a.id, "oasis", 1, 102), "update rating A");
    check(db.readMapRating("oasis", average, votes) && votes == 2 && average > 1.99 && average < 2.01,
          "rating update replaces previous vote");
    std::vector<parazit::MapRatingRow> rated;
    check(db.readTopRatedMaps(rated, 5) && rated.size() == 1 && rated[0].map == "oasis", "top rated maps");

    // Seasons.
    check(db.recordSeasonMatch(a.id, "S1", true, 10, 2, 5000, 1000), "season record A");
    check(db.recordSeasonMatch(b.id, "S1", false, 2, 10, 1500, 1000), "season record B");
    check(db.recordSeasonMatch(a.id, "S1", true, 3, 1, 1000, 1001), "season accumulate");
    parazit::SeasonPlayerRow seasonRow;
    check(db.readSeasonPlayer(a.id, "S1", seasonRow) && seasonRow.kills == 13 && seasonRow.deaths == 3 &&
          seasonRow.wins == 2 && seasonRow.xp == 6000, "season player totals");
    std::vector<parazit::SeasonPlayerRow> seasonRows;
    check(db.readSeasonLeaderboard("S1", seasonRows, 10) && seasonRows.size() == 2 &&
          seasonRows[0].userId == a.id && seasonRows[0].xp == 6000 && seasonRows[1].userId == b.id,
          "season leaderboard order");
    check(db.setPlayerPrivacy(b.id, 1), "hide B from leaderboards");
    check(db.readSeasonLeaderboard("S1", seasonRows, 10) && seasonRows.size() == 1 &&
          seasonRows[0].userId == a.id, "privacy hides B from season leaderboard");
    check(db.setPlayerPrivacy(b.id, 0), "restore B privacy");
    check(db.readSeasonPlayer(9999, "S1", seasonRow) && seasonRow.kills == 0, "missing season row defaults");

    // ELO.
    int elo = 0, matches = 0;
    check(db.readPlayerElo(a.id, elo, matches) && elo == 1000 && matches == 0, "elo default");
    int newElo = 0;
    check(db.updatePlayerElo(a.id, 1000, true, 32, newElo) && newElo == 1016, "elo win update");
    check(db.updatePlayerElo(a.id, 1016, false, 32, newElo) && newElo == 1000, "elo loss update");
    check(db.readPlayerElo(a.id, elo, matches) && elo == 1000 && matches == 2, "elo persisted");
    check(db.updatePlayerElo(b.id, 1000, false, 32, newElo) && newElo == 984, "elo B");
    std::vector<parazit::EloRow> eloRows;
    check(db.readEloLeaderboard(eloRows, 10) && eloRows.size() == 2 && eloRows[0].userId == a.id &&
          eloRows[0].elo == 1000 && eloRows[1].userId == b.id, "elo leaderboard");

    // Clans.
    check(!db.recordClanMatch("", true, 1, 1), "empty clan rejected");
    check(db.recordClanMatch("PRZ", true, 12, 4), "clan win");
    check(db.recordClanMatch("PRZ", false, 5, 9), "clan loss");
    parazit::ClanRow clan;
    check(db.readClanStats("prz", clan) && clan.clan == "PRZ" && clan.wins == 1 && clan.losses == 1 &&
          clan.kills == 17 && clan.deaths == 13, "clan case-insensitive stats");
    check(!db.readClanStats("NOPE", clan), "missing clan not found");
    std::vector<parazit::ClanRow> clans;
    check(db.readTopClans(clans, 5) && clans.size() == 1 && clans[0].clan == "PRZ", "top clans");

    // Challenge claims are idempotent per period.
    check(db.claimChallenge(a.id, "D19700", "daily", 100), "first claim accepted");
    check(!db.claimChallenge(a.id, "D19700", "daily", 101), "duplicate claim rejected");
    check(db.claimChallenge(a.id, "D19701", "daily", 102), "next day claim accepted");
    std::vector<parazit::ChallengeClaimRow> claims;
    check(db.readChallengeClaims(a.id, claims, 10) && claims.size() == 2, "challenge claims listed");
    check(!db.claimChallenge(0, "D19700", "daily", 100), "invalid user claim rejected");

    // Structured admin audit.
    check(db.recordAdminAudit("Gavrila", "kick", "PlayerB", "test", 500), "record audit");
    check(!db.recordAdminAudit("", "kick", "B", "", 500), "empty actor audit rejected");

    // Legacy v2 database upgrade preserves existing users and defaults.
    const std::filesystem::path temp = std::filesystem::temp_directory_path() / "parazit_roadmap_migration_test.sqlite";
    std::error_code ec;
    std::filesystem::remove(temp, ec);
    {
        sqlite3* legacy = nullptr;
        check(sqlite3_open(temp.string().c_str(), &legacy) == SQLITE_OK, "create legacy database");
        const char* sql = "CREATE TABLE users(id INTEGER PRIMARY KEY AUTOINCREMENT, guid TEXT UNIQUE NOT NULL,"
                          "level INTEGER DEFAULT 0,lastSeen INTEGER,name TEXT,hwid TEXT,title TEXT,commands TEXT,"
                          "greeting TEXT,xp_skills TEXT,muted INTEGER DEFAULT 0);"
                          "INSERT INTO users(guid,level,name) VALUES('legacy-guid',2,'LegacyPlayer');"
                          "PRAGMA user_version=2;";
        check(sqlite3_exec(legacy, sql, nullptr, nullptr, nullptr) == SQLITE_OK, "seed legacy schema");
        sqlite3_close(legacy);
    }
    {
        parazit::Database upgraded;
        check(upgraded.open(temp.string()), "upgrade legacy database");
        check(upgraded.schemaVersion() == 3, "legacy database version bumped");
        check(upgraded.quickCheck(), "upgraded database quick_check");
        parazit::UserData legacyUser{};
        check(upgraded.getUserData("legacy-guid", legacyUser) && legacyUser.name == "LegacyPlayer" &&
              legacyUser.level == 2, "legacy player preserved");
        check(upgraded.rateMap(legacyUser.id, "radar", 4, 999), "new tables usable after migration");
        // Force a real SQLite failure after player totals were written.
        sqlite3* inject = nullptr;
        check(sqlite3_open(temp.string().c_str(), &inject) == SQLITE_OK, "open failure injector");
        check(sqlite3_exec(inject, "CREATE TRIGGER reject_batch BEFORE INSERT ON player_weapon_stats "
            "WHEN NEW.weapon='FAIL' BEGIN SELECT RAISE(ABORT,'test failure'); END;",
            nullptr, nullptr, nullptr) == SQLITE_OK, "install failure trigger");
        std::map<int, parazit::PlayerTotals> retryTotals;
        retryTotals[legacyUser.id].values[parazit::PlayerTotals::Kills] = 4;
        std::map<int, std::vector<parazit::WeaponStatDelta>> retryWeapons;
        retryWeapons[legacyUser.id].push_back({"FAIL", 4, 0, 4, 4});
        std::map<int, int64_t> retryAssists{{legacyUser.id, 2}};
        check(!upgraded.savePlayerStatisticsBatch(retryTotals, retryWeapons, retryAssists), "reject failed batch");
        parazit::PlayerTotals afterFailure;
        check(upgraded.readPlayerTotals(legacyUser.id, afterFailure) &&
            afterFailure.values[parazit::PlayerTotals::Kills] == 0, "failed batch rolled back totals");
        check(sqlite3_exec(inject, "DROP TRIGGER reject_batch;", nullptr, nullptr, nullptr) == SQLITE_OK,
            "remove failure trigger");
        sqlite3_close(inject);
        check(upgraded.savePlayerStatisticsBatch(retryTotals, retryWeapons, retryAssists), "retry batch");
        check(upgraded.readPlayerTotals(legacyUser.id, afterFailure) &&
            afterFailure.values[parazit::PlayerTotals::Kills] == 4, "retry totals exactly once");
        check(upgraded.readPlayerRecords(legacyUser.id, records) && records.assists == 2, "retry assists exactly once");
        upgraded.close();
    }
    std::filesystem::remove(temp, ec);
    std::printf("PASS: roadmap database schema and operations\n");
    return 0;
}
