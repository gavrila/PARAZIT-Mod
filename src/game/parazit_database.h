#ifndef GAME_PARAZIT_DATABASE_H
#define GAME_PARAZIT_DATABASE_H

#include <string>
#include <vector>
#include <ctime>
#include <array>
#include <map>
#include <cstdint>
#include <sqlite3.h>
#include "parazit_report_store.h"
#include "parazit_progression_rules.h"

///////////////////////////////////////////////////////////////////////////////
// SQLite-based database for parazit authentication and user management
///////////////////////////////////////////////////////////////////////////////

namespace parazit {

struct PlayerTotals {
    enum Field { Kills, Deaths, Headshots, Hits, Shots, Xp, PlayMs, Wins, Losses, Objectives, Count };
    std::array<int64_t, Count> values{};
};

struct PlayerProgress {
    int64_t kills = 0;
    int64_t daily = 0;
    int64_t weekly = 0;
    int avatar = 0;
    std::string title;
};

// Profile 2.0 extensions. Stored in separate tables so existing user rows remain intact.
struct PlayerMeta {
    int prestige = 0;
    int privacyMask = 0;
};

struct PlayerRecords {
    int bestKillstreak = 0;
    int bestMatchKills = 0;
    int bestMatchKdX100 = 0;
    int assists = 0;
    int64_t updatedAt = 0;
};

struct WeaponStatDelta {
    std::string weapon;
    int kills = 0;
    int headshots = 0;
    int hits = 0;
    int shots = 0;
};

struct WeaponStatRow {
    std::string weapon;
    int64_t kills = 0;
    int64_t headshots = 0;
    int64_t hits = 0;
    int64_t shots = 0;
};

struct MatchRecord {
    std::string map;
    int winningTeam = 0;
    int playerTeam = 0;
    int kills = 0;
    int deaths = 0;
    int headshots = 0;
    int xp = 0;
    int objectives = 0;
    int bestStreak = 0;
    int64_t durationMs = 0;
    int64_t endedAt = 0;
};

struct MatchHistoryRow {
    int64_t id = 0;
    MatchRecord match;
};

struct MapRatingRow {
    std::string map;
    double average = 0.0;
    int votes = 0;
};

struct SeasonPlayerRow {
    int userId = 0;
    std::string name;
    int64_t kills = 0;
    int64_t deaths = 0;
    int64_t wins = 0;
    int64_t xp = 0;
};

struct EloRow {
    int userId = 0;
    std::string name;
    int elo = 1000;
    int matches = 0;
};

struct ClanRow {
    std::string clan;
    int64_t wins = 0;
    int64_t losses = 0;
    int64_t kills = 0;
    int64_t deaths = 0;
};

struct ChallengeClaimRow {
    std::string periodKey;
    std::string challenge;
    int64_t claimedAt = 0;
};

struct UserData {
    int id;
    std::string guid;
    int level;
    time_t lastSeen;
    std::string name;
    std::string hwid;
    std::string title;
    std::string commands;
    std::string greeting;
    std::string xp_skills;
    bool muted;
    time_t muteTime;
    time_t muteExpiry;
    std::string muteReason;
    std::string muteAuthority;
    time_t nospamExpiry = 0; // 0: disabled, -1: permanent, otherwise Unix expiry
    time_t nospamLastChat = 0;
};

// Read-only aggregates for the 4.2.0 live web statistics snapshot.
struct WebWeaponMasteryRow {
    std::string name, weapon;
    int64_t kills = 0, deaths = 0, shots = 0, hits = 0, headshots = 0, longshots = 0, usageMs = 0;
};
struct WebClassMasteryRow {
    std::string name;
    int classId = 0;
    int64_t combat = 0, revives = 0, healing = 0, ammoSupport = 0, objectives = 0, defense = 0, recon = 0;
};
struct WebPlayerProfileRow {
    std::string name, title;
    int level = 0, prestige = 0;
    int64_t kills = 0, deaths = 0, xp = 0, playMs = 0, wins = 0, losses = 0, objectives = 0;
};
struct WebRecentMatchRow {
    std::string map, player;
    int winningTeam = 0, playerTeam = 0, kills = 0, deaths = 0, headshots = 0, xp = 0, objectives = 0;
    int64_t endedAt = 0;
};

struct MapRecords {
    int spreeRecord = 0;
    std::string spreePlayer;
    time_t spreeDate = 0;
    int fragRecord = 0;
    std::string fragPlayer;
    time_t fragDate = 0;
};

struct BanData {
    int id;
    std::string name;
    std::string guid;
    std::string hwid;
    std::string ip;
    std::string banned_by;
    std::string ban_date;
    time_t expires;
    std::string reason;
};

class Database {
private:
    sqlite3* db;
    std::string dbPath;
    bool isOpen;

    bool executeSQL(const char* sql);
    bool executeSQLSilent(const char* sql);
    bool createTables();
    bool savePlayerTotalsRows(const std::map<int, PlayerTotals>& pending);
    bool recordWeaponStatsRows(int userId, const std::vector<WeaponStatDelta>& deltas);

public:
    Database();
    ~Database();

    // Database operations
    bool open(const std::string& path);
    void close();
    bool isOpened() const { return isOpen; }
    const std::string& path() const { return dbPath; }
    bool savePlayerTotals(const std::map<int, PlayerTotals>& pending);
    // Persist all statistics groups atomically, on the game thread.
    bool savePlayerStatisticsBatch(const std::map<int, PlayerTotals>& totals,
        const std::map<int, std::vector<WeaponStatDelta>>& weapons,
        const std::map<int, int64_t>& assists);
    bool readPlayerTotals(int userId, PlayerTotals& totals);
    bool resetPlayerTotals(int userId);
    bool recordProgressKill(int userId, int victimId, int64_t now);
    bool readPlayerProgress(int userId, int64_t now, PlayerProgress& progress);
    bool setPlayerProfile(int userId, int avatar, const char* title, int privacyMask = -1);
    bool readPlayerMeta(int userId, PlayerMeta& meta);
    bool setPlayerPrivacy(int userId, int privacyMask);
    bool claimPrestige(int userId, int64_t pointsPerPrestige, int& outPrestige, int64_t now);
    bool addPlayerAssists(int userId, int64_t count);
    bool recordWeaponStats(int userId, const std::vector<WeaponStatDelta>& deltas);
    bool readWeaponStats(int userId, std::vector<WeaponStatRow>& rows, int limit = 5);
    bool recordMatch(int userId, const MatchRecord& match, int historyLimit = 200);
    bool readMatchHistory(int userId, std::vector<MatchHistoryRow>& rows, int limit = 5);
    bool readPlayerRecords(int userId, PlayerRecords& records);
    bool unlockAchievements(int userId, const std::vector<std::string>& ids, int64_t now);
    bool readAchievements(int userId, std::vector<std::pair<std::string, int64_t>>& rows);
    int schemaVersion() const;
    // PARAZIT-Mod 4.2.0 competitive progression (schema v4, additive tables).
    bool recordWeaponMastery(int userId, const progression::MasteryUpdate& delta);
    bool readWeaponMastery(int userId, const std::string& weapon, progression::WeaponMasteryStats& out);
    bool readBestWeaponMastery(int userId, std::string& weapon, progression::WeaponMasteryStats& out);
    bool recordClassMastery(int userId, progression::PlayerClass cls, const progression::ClassMasteryStats& delta);
    bool readClassMastery(int userId, progression::PlayerClass cls, progression::ClassMasteryStats& out);
    bool readAllClassMastery(int userId, std::vector<progression::ClassMasteryStats>& out);
    bool claimDailyLogin(int userId, int64_t nowSeconds, int playedSecondsToday,
                         progression::DailyClaimResult& out);
    bool readDailyLogin(int userId, progression::DailyLoginState& out);
    bool unlockTitle(int userId, const std::string& titleKey, int64_t nowSeconds);
    bool readTitles(int userId, std::vector<std::string>& titleKeys);
    bool selectTitle(int userId, const std::string& titleKey);
    bool recordPersonalReport(int userId, const std::string& map, int team, int kills, int deaths,
                              int assists, int headshots, int shots, int hits, int objectives,
                              int revives, int heals, int xp, int masteryPoints, int64_t endedAt);
    bool readRecentReport(int userId, std::string& out);
    // 3.5.0 map rating system (1-5 stars; checked in caller and storage).
    bool rateMap(int userId, const std::string& map, int rating, int64_t now);
    bool readMapRating(const std::string& map, double& average, int& votes);
    bool readTopRatedMaps(std::vector<MapRatingRow>& rows, int limit = 10);
    // 3.6.0 seasons, ELO, clans, challenge claims and structured admin audit.
    bool recordSeasonMatch(int userId, const std::string& seasonId, bool won,
                           int kills, int deaths, int xp, int64_t now);
    bool readSeasonLeaderboard(const std::string& seasonId, std::vector<SeasonPlayerRow>& rows, int limit = 10);
    bool readSeasonPlayer(int userId, const std::string& seasonId, SeasonPlayerRow& row);
    bool readPlayerElo(int userId, int& elo, int& matches);
    bool updatePlayerElo(int userId, int opponentElo, bool won, int kFactor, int& newElo);
    bool readEloLeaderboard(std::vector<EloRow>& rows, int limit = 10);
    bool recordClanMatch(const std::string& clan, bool won, int kills, int deaths);
    bool readClanStats(const std::string& clan, ClanRow& row);
    bool readTopClans(std::vector<ClanRow>& rows, int limit = 10);
    bool claimChallenge(int userId, const std::string& periodKey, const std::string& challenge, int64_t now);
    bool readChallengeClaims(int userId, std::vector<ChallengeClaimRow>& rows, int limit = 20);
    bool recordAdminAudit(const std::string& actor, const std::string& action,
                          const std::string& target, const std::string& detail, int64_t now);
    bool quickCheck(std::string* detail = nullptr);
    bool readPlayerLeaders(std::vector<std::pair<std::string, int64_t>>& rows, std::vector<int64_t>* progress = nullptr);
    bool readWeaponMasteryLeaders(std::vector<WebWeaponMasteryRow>& rows, int limit = 10);
    bool readClassMasteryLeaders(std::vector<WebClassMasteryRow>& rows, int limit = 10);
    bool readPlayerProfilesForWeb(std::vector<WebPlayerProfileRow>& rows, int limit = 10);
    bool readRecentMatchesForWeb(std::vector<WebRecentMatchRow>& rows, int limit = 10);
    ReportInsert submitReport(PlayerReport& report) { return isOpen ? StorePlayerReport(db, report) : ReportInsert::Error; }
    bool readReports(int owner, int64_t before, int64_t now, std::vector<PlayerReport>& rows) { return isOpen && ReadPlayerReports(db, owner, before, now, rows); }
    bool readReportsForExport(int64_t since, std::vector<PlayerReport>& rows, int limit = 1000) {
        return isOpen && ReadPlayerReportsForExport(db, since, limit, rows);
    }
    bool countTargetCheatingReports(int target, int64_t now, ReportReviewCounts& counts) { return isOpen && CountTargetCheatingReports(db, target, now, counts); }
    bool updateReport(int64_t id, int reviewer, int status, int64_t now) { return isOpen && UpdatePlayerReport(db, id, reviewer, status, now); }
    int mapPopularity(const char* map);
    void addMapVotes(const char* map, int votes);

    // User operations
    bool addUser(const std::string& guid, const std::string& hwid, const std::string& name);
    bool userExists(const std::string& guid);
    bool userExistsById(int id);
    bool getUserData(const std::string& guid, UserData& data);
    bool getUserDataById(int id, UserData& data);
    bool getUserByGuid(const std::string& guid, UserData& data); // Alias for getUserData
    bool setLevel(int id, int level);
    bool updateLastSeen(int id, time_t lastSeen);
    bool updateName(int id, const std::string& name);
    bool addHwid(int id, const std::string& hwid);
    bool setXpSkills(int id, const std::string& xpSkills);
    bool setMuted(int id, bool muted);
    bool setNospamExpiry(int userId, time_t expiry);
    bool setNospamLastChat(int userId, time_t lastChat);
    bool setMuteData(int userId, bool muted, time_t muteTime, time_t muteExpiry, 
                     const std::string& reason, const std::string& authority);

    // Ban operations
    bool banUser(const std::string& guid, const std::string& hwid, const std::string& ip,
                 const std::string& name, const std::string& banned_by, 
                 const std::string& reason, time_t expires);
    bool isBanned(const std::string& guid, const std::string& hwid, BanData& banData);
    bool isIpBanned(const std::string& ip, BanData& banData);
    bool unbanUser(const std::string& guid);
    bool unbanById(int banId);
    bool getBanList(std::vector<BanData>& bans);
    int getBanCount();

    // Name tracking
    bool addNameAlias(int userId, const std::string& cleanName, const std::string& name);
    
    // Level operations
    bool levelExists(int level);
    
    // Map records: missing maps are returned as an empty record, not an error.
    bool getMapRecords(const std::string& mapName, MapRecords& records);
    // Atomically stores only improvements. changed: 1 = spree, 2 = frags.
    bool updateMapRecords(const std::string& mapName, const MapRecords& records, int& changed);
    bool updateMapSpreeRecord(const std::string& mapName, int spreeRecord, 
                             const std::string& spreePlayer, time_t spreeDate);

    // User listing and searching
    bool getUserList(std::vector<UserData>& users);
    bool searchUsersByName(const std::string& name, std::vector<UserData>& users);
    bool deleteUser(int id);
    bool deleteUserByGuid(const std::string& guid);
    int getUserCount();
    
    // XP operations
    bool resetAllXp();
    
    // User/GUID fetch/create (like fetchByKey)
    bool getOrCreateUser(const std::string& guid, const std::string& name, UserData& data);
    
    // Level migration
    int migrateLevel(int fromLevel, int toLevel);
    
    // Migration from old userDB
    int importFromLegacyUserDB();
};

} // namespace parazit

#endif // GAME_PARAZIT_DATABASE_H
