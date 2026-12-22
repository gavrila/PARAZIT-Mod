#include <bgame/impl.h>
#include "parazit_database.h"
#include <cstring>
#include <sstream>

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
    if (ok && executeSQL("COMMIT;")) return true;
    executeSQL("ROLLBACK;");
    return false;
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

bool Database::setPlayerProfile(int userId, int avatar, const char* title) {
    if (!isOpen) return false;
    sqlite3_stmt* statement = nullptr;
    const char* sql = "INSERT INTO player_cosmetics VALUES(?,?,?) ON CONFLICT(player) "
                      "DO UPDATE SET avatar=excluded.avatar,title=excluded.title;";
    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(statement, 1, userId);
    sqlite3_bind_int(statement, 2, avatar);
    sqlite3_bind_text(statement, 3, title, -1, SQLITE_TRANSIENT);
    const bool ok = sqlite3_step(statement) == SQLITE_DONE;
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
                      "JOIN users ON users.id=player_stats.user_id LEFT JOIN player_progress p ON p.player=users.id WHERE player_stats.kills>0 "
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
                      "DELETE FROM progression_pairs WHERE player=OLD.id OR victim=OLD.id; END;");
    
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
    
    return result;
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
