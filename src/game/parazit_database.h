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

public:
    Database();
    ~Database();

    // Database operations
    bool open(const std::string& path);
    void close();
    bool isOpened() const { return isOpen; }
    const std::string& path() const { return dbPath; }
    bool savePlayerTotals(const std::map<int, PlayerTotals>& pending);
    bool readPlayerTotals(int userId, PlayerTotals& totals);
    bool resetPlayerTotals(int userId);
    bool recordProgressKill(int userId, int victimId, int64_t now);
    bool readPlayerProgress(int userId, int64_t now, PlayerProgress& progress);
    bool setPlayerProfile(int userId, int avatar, const char* title);
    bool readPlayerLeaders(std::vector<std::pair<std::string, int64_t>>& rows, std::vector<int64_t>* progress = nullptr);
    ReportInsert submitReport(PlayerReport& report) { return isOpen ? StorePlayerReport(db, report) : ReportInsert::Error; }
    bool readReports(int owner, int64_t before, int64_t now, std::vector<PlayerReport>& rows) { return isOpen && ReadPlayerReports(db, owner, before, now, rows); }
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
