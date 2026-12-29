#include <bgame/impl.h>
#include <game/parazit_database.h>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>

// Regression host for Profile 2.0 storage. Uses the production Database class
// and in-memory SQLite; no running ET server or map assets are needed.
static intptr_t QDECL syscallStub(intptr_t command, ...)
{
    if (command == G_PRINT) return 0;
    return 0;
}

static void check(bool condition, const char *message)
{
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

int main()
{
    Engine::ptr = syscallStub;
    parazit::Database database;
    check(database.open(":memory:"), "open in-memory Profile 2.0 database");
    check(database.quickCheck(), "database quick_check passes after migration");
    check(database.schemaVersion() == 4, "schema upgrades additively to user_version 4");
    check(database.addUser(std::string(40, 'a'), std::string(40, 'b'), "PlayerA"), "seed user A");
    check(database.addUser(std::string(40, 'c'), std::string(40, 'd'), "PlayerB"), "seed user B");
    parazit::UserData a{}, b{};
    check(database.getUserData(std::string(40, 'a'), a), "read user A");
    check(database.getUserData(std::string(40, 'c'), b), "read user B");

    constexpr int64_t monday = 4 * 86400;
    for (int i = 0; i < 3; ++i)
        check(database.recordProgressKill(a.id, b.id, monday + i * 70), "record eligible progression kill");
    parazit::PlayerProgress progress;
    check(database.readPlayerProgress(a.id, monday + 300, progress) && progress.kills == 3,
          "progression remains compatible with existing player_progress data");

    check(database.setPlayerProfile(a.id, 2, "Clan Veteran", 0), "save profile title/avatar/privacy");
    parazit::PlayerMeta meta;
    check(database.readPlayerMeta(a.id, meta) && meta.prestige == 0 && meta.privacyMask == 0,
          "new profile metadata defaults are readable");
    check(database.setPlayerProfile(a.id, 1, "Clan Veteran", -1), "legacy 3-arg save preserves privacy");
    check(database.readPlayerMeta(a.id, meta) && meta.privacyMask == 0 && meta.prestige == 0,
          "legacy save did not clamp or wipe metadata");

    int prestige = 0;
    check(!database.claimPrestige(a.id, 100000, prestige, monday + 500), "insufficient prestige claim rejected");
    check(database.claimPrestige(a.id, 3, prestige, monday + 600) && prestige == 1,
          "prestige claim increments stored permanent prestige");
    check(!database.claimPrestige(a.id, 3, prestige, monday + 700),
          "prestige cannot be claimed twice from the same progression cycle");
    check(database.readPlayerMeta(a.id, meta) && meta.prestige == 1, "prestige persisted");

    std::vector<parazit::WeaponStatDelta> deltas;
    deltas.push_back({"MP40", 5, 2, 20, 100});
    deltas.push_back({"KNIFE", 1, 0, 1, 1});
    check(database.recordWeaponStats(a.id, deltas), "record per-weapon deltas");
    deltas.clear();
    deltas.push_back({"MP40", 1, 1, 3, 10});
    check(database.recordWeaponStats(a.id, deltas), "accumulate per-weapon stats");
    std::vector<parazit::WeaponStatRow> weapons;
    check(database.readWeaponStats(a.id, weapons, 5) && weapons.size() == 2 &&
          weapons[0].weapon == "MP40" && weapons[0].kills == 6 && weapons[0].headshots == 3 &&
          weapons[0].hits == 23 && weapons[0].shots == 110, "weapon stats ordered and accumulated");

    parazit::MatchRecord match;
    match.map = "oasis"; match.winningTeam = 2; match.playerTeam = 2;
    match.kills = 12; match.deaths = 4; match.headshots = 3; match.xp = 5000;
    match.objectives = 2; match.bestStreak = 5; match.durationMs = 900000; match.endedAt = monday + 1000;
    check(database.recordMatch(a.id, match, 10), "record first match history row");
    match.kills = 7; match.deaths = 7; match.playerTeam = 1; match.winningTeam = 2;
    match.endedAt = monday + 2000;
    check(database.recordMatch(a.id, match, 10), "record second match history row");
    std::vector<parazit::MatchHistoryRow> history;
    check(database.readMatchHistory(a.id, history, 5) && history.size() == 2 &&
          history[0].match.endedAt == monday + 2000 && history[1].match.kills == 12,
          "match history is newest-first and preserves match data");
    parazit::PlayerRecords records;
    check(database.readPlayerRecords(a.id, records) && records.bestKillstreak == 5 &&
          records.bestMatchKills == 12 && records.bestMatchKdX100 == 300,
          "personal records track best match and killstreak");

    check(database.addPlayerAssists(a.id, 3), "record assists");
    check(database.addPlayerAssists(a.id, 0) == false, "zero assist update is rejected");
    check(database.readPlayerRecords(a.id, records) && records.assists == 3, "assists accumulated");

    check(database.unlockAchievements(a.id, {"kills_bronze", "headshots", "Invalid ID"}, monday + 3000),
          "unlock achievements ignores invalid ids");
    std::vector<std::pair<std::string, int64_t>> achievements;
    check(database.readAchievements(a.id, achievements) && achievements.size() == 2,
          "only valid achievements persisted");
    check(database.unlockAchievements(a.id, {"kills_bronze"}, monday + 4000) &&
          database.readAchievements(a.id, achievements) && achievements.size() == 2,
          "achievement unlock is idempotent");

    // Leaderboard recognizes the privacy mask and keeps legacy public rows visible.
    parazit::PlayerTotals totalsA{}, totalsB{};
    totalsA.values[parazit::PlayerTotals::Kills] = 10;
    totalsB.values[parazit::PlayerTotals::Kills] = 50;
    check(database.savePlayerTotals({{a.id, totalsA}, {b.id, totalsB}}), "seed player totals");
    std::vector<std::pair<std::string, int64_t>> leaders;
    check(database.readPlayerLeaders(leaders) && leaders.size() == 2 && leaders[0].first == "PlayerB",
          "public leaderboard contains eligible users");
    check(database.setPlayerPrivacy(b.id, 1), "hide user B from leaderboards");
    check(database.readPlayerLeaders(leaders) && leaders.size() == 1 && leaders[0].first == "PlayerA",
          "privacy mask hides user from leaderboard");
    check(database.setPlayerPrivacy(b.id, 0), "restore user B leaderboard visibility");
    check(database.readPlayerLeaders(leaders) && leaders.size() == 2, "visibility restored");

    std::string detail;
    check(database.quickCheck(&detail) && detail == "ok", "final integrity check");

    parazit::PlayerReport report;
    report.reporter = a.id;
    report.target = b.id;
    report.category = 1;
    report.created = time(nullptr);
    report.matchSeconds = 30;
    report.reporterName = "^1PlayerA";
    report.targetName = "PlayerB";
    report.map = "oasis";
    report.description = "test export";
    check(database.submitReport(report) == parazit::ReportInsert::Saved, "store report for export query");
    std::vector<parazit::PlayerReport> exportRows;
    check(database.readReportsForExport(report.created - 10, exportRows, 10) && exportRows.size() == 1 &&
          exportRows[0].reporterName == "PlayerA" && exportRows[0].targetName == "PlayerB",
          "bounded export query returns sanitized recent report history");
    check(database.readReportsForExport(report.created + 10, exportRows, 10) && exportRows.empty(),
          "export query honors retention window");
    // PARAZIT-Mod 4.2.0 schema v4 tables (weapon/class mastery, titles, daily
    // rewards, bounded personal reports) with rollback/duplicate/delete guards.
    parazit::progression::MasteryUpdate wu;
    wu.weapon = "MP40"; wu.kills = 7; wu.headshots = 3; wu.longshots = 1; wu.usageMs = 180000;
    check(database.recordWeaponMastery(a.id, wu), "record weapon mastery");
    wu.kills = 2; wu.headshots = 0; wu.longshots = 0; wu.usageMs = 60000;
    check(database.recordWeaponMastery(a.id, wu), "accumulate weapon mastery");
    parazit::progression::WeaponMasteryStats ws;
    check(database.readWeaponMastery(a.id, "MP40", ws) && ws.kills == 9 && ws.headshots == 3 &&
          ws.longshots == 1 && ws.usageMs == 240000, "weapon mastery persisted with caps");
    parazit::progression::ClassMasteryStats cd; cd.revives = 2; cd.healing = 10;
    check(database.recordClassMastery(a.id, parazit::progression::PlayerClass::Medic, cd), "record class mastery");
    cd.revives = 1; cd.healing = 0;
    check(database.recordClassMastery(a.id, parazit::progression::PlayerClass::Medic, cd), "accumulate class mastery");
    parazit::progression::ClassMasteryStats cs;
    check(database.readClassMastery(a.id, parazit::progression::PlayerClass::Medic, cs) && cs.revives == 3 && cs.healing == 10,
          "class mastery persisted");
    std::vector<parazit::progression::ClassMasteryStats> allClasses;
    check(database.readAllClassMastery(a.id, allClasses) && allClasses.size() == 5, "read all five classes");
    check(database.unlockTitle(a.id, "veteran", monday), "unlock title idempotently");
    check(database.unlockTitle(a.id, "veteran", monday + 1), "unlock title duplicate ignored");
    std::vector<std::string> titles;
    check(database.readTitles(a.id, titles) && titles.size() == 1 && titles[0] == "veteran", "title listed once");
    check(database.selectTitle(a.id, "Veteran"), "select title");
    const int64_t day0 = 20000LL * 86400LL + 100;
    parazit::progression::DailyClaimResult claim;
    check(database.claimDailyLogin(a.id, day0, 0, claim) && !claim.claimed, "daily reward requires active playtime");
    check(database.claimDailyLogin(a.id, day0, 300, claim) && claim.claimed && claim.streak == 1, "daily reward claimed once");
    check(database.claimDailyLogin(a.id, day0 + 100, 500, claim) && !claim.claimed && claim.duplicate, "daily duplicate rejected");
    check(database.claimDailyLogin(a.id, day0 - 86400, 500, claim) && !claim.claimed && claim.rollbackRejected, "daily rollback rejected");
    check(database.claimDailyLogin(a.id, day0 + 86400, 300, claim) && claim.claimed && claim.streak == 2 && claim.cycleDay == 2,
          "daily consecutive streak advances");
    parazit::progression::DailyLoginState dls;
    check(database.readDailyLogin(a.id, dls) && dls.streak == 2 && dls.cycleDay == 2, "daily state persisted");
    check(database.recordPersonalReport(a.id, "radar", 2, 12, 3, 4, 5, 100, 50, 2, 1, 4, 400, 120, day0 + 86400),
          "record personal report");
    std::string recent;
    check(database.readRecentReport(a.id, recent) && recent.find("MATCH REPORT [radar]") != std::string::npos &&
          recent.find("K 12 D 3 A 4") != std::string::npos, "recent report readable and bounded");
    check(database.quickCheck(), "quick_check passes with schema v4 tables");
    std::puts("PASS: Profile 2.0 schema, prestige, weapon stats, match history, records, assists, achievements, privacy, report export and integrity");
    return 0;
}
