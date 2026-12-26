#include <bgame/parazit_display_name.h>
#include <game/parazit_stats_schedule.h>
#include <algorithm>
#include <filesystem>
#include <chrono>
#include <cstring>
#include <fstream>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <sddl.h>
#elif !defined(__EMSCRIPTEN__)
#include <cerrno>
#include <sys/stat.h>
#include <unistd.h>
#endif
#include <bgame/impl.h>
#include <bgame/parazit_sha1.h>
#include "parazit_globals.h"

// Reference to global CVAR
extern vmCvar_t g_userConfig;

namespace parazit {

///////////////////////////////////////////////////////////////////////////////

namespace {

bool backupDatabase(const std::string& sourcePath, const std::string& destinationPath) {
    sqlite3* source = nullptr;
    sqlite3* destination = nullptr;
    int result = sqlite3_open_v2(sourcePath.c_str(), &source, SQLITE_OPEN_READONLY, nullptr);
    if (result == SQLITE_OK) {
        result = sqlite3_open_v2(destinationPath.c_str(), &destination,
                                SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);
    }
    if (result == SQLITE_OK) {
        sqlite3_busy_timeout(source, 1000);
        auto* backup = sqlite3_backup_init(destination, "main", source, "main");
        if (backup) {
            const int step = sqlite3_backup_step(backup, -1);
            const int finish = sqlite3_backup_finish(backup);
            result = step == SQLITE_DONE ? finish : step;
        } else {
            result = sqlite3_errcode(destination);
        }
    }
    sqlite3_close(destination);
    sqlite3_close(source);
    return result == SQLITE_OK;
}

bool verifyBackupDatabase(const std::string& path) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;
    const bool opened = sqlite3_open_v2(path.c_str(), &db, SQLITE_OPEN_READONLY, nullptr) == SQLITE_OK;
    bool ok = false;
    if (opened && sqlite3_prepare_v2(db, "PRAGMA quick_check", -1, &statement, nullptr) == SQLITE_OK &&
        sqlite3_step(statement) == SQLITE_ROW) {
        const auto* result = reinterpret_cast<const char*>(sqlite3_column_text(statement, 0));
        ok = result && !std::strcmp(result, "ok") && sqlite3_step(statement) == SQLITE_DONE;
    }
    sqlite3_finalize(statement);
    sqlite3_close(db);
    return ok;
}

bool ensurePrivateBackupDirectory(const std::filesystem::path& path) {
#ifdef _WIN32
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            L"D:P(A;OICI;FA;;;OW)(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)",
            SDDL_REVISION_1, &descriptor, nullptr)) return false;
    SECURITY_ATTRIBUTES security = {sizeof(SECURITY_ATTRIBUTES), descriptor, FALSE};
    const bool available = CreateDirectoryW(path.c_str(), &security) || GetLastError() == ERROR_ALREADY_EXISTS;
    const DWORD attributes = available ? GetFileAttributesW(path.c_str()) : INVALID_FILE_ATTRIBUTES;
    const bool secured = attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) &&
        !(attributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
        SetFileSecurityW(path.c_str(), DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
                         descriptor);
    LocalFree(descriptor);
    return secured;
#elif defined(__EMSCRIPTEN__)
    return false;
#else
    if (mkdir(path.c_str(), S_IRWXU) != 0 && errno != EEXIST) return false;
    struct stat status = {};
    return lstat(path.c_str(), &status) == 0 && S_ISDIR(status.st_mode) &&
           status.st_uid == geteuid() && !(status.st_mode & (S_IRWXG | S_IRWXO));
#endif
}

bool copyBackupFile(const std::filesystem::path& source, const std::filesystem::path& destination) {
    namespace fs = std::filesystem;
    std::error_code error;
    const auto type = fs::symlink_status(source, error).type();
    if (type == fs::file_type::not_found &&
        (!error || error == std::errc::no_such_file_or_directory)) return true;
    if (error || type != fs::file_type::regular) return false;
    return fs::copy_file(source, destination, error) && !error;
}

bool isBackupName(const std::string& name) {
    if (name.size() != 30 || name.compare(0, 7, "backup-") || name[20] != '-') return false;
    return name.find_first_not_of("0123456789", 7) == 20 &&
           name.find_first_not_of("0123456789abcdef", 21) == std::string::npos;
}

void rotateServerBackups(const std::filesystem::path& directory, size_t retain) {
    namespace fs = std::filesystem;
    std::error_code error;
    fs::directory_iterator entry(directory, error), end;
    std::vector<fs::path> backups;
    for (; !error && entry != end; entry.increment(error)) {
        if (isBackupName(entry->path().filename().string()) &&
            entry->symlink_status(error).type() == fs::file_type::directory && !error &&
            fs::symlink_status(entry->path() / "COMPLETE", error).type() == fs::file_type::regular)
            backups.push_back(entry->path());
        if (error == std::errc::no_such_file_or_directory) error.clear();
    }
    if (error) return;
    std::sort(backups.begin(), backups.end(), std::greater<fs::path>());
    for (size_t index = retain; index < backups.size(); ++index) {
        fs::remove_all(backups[index], error);
        if (error) {
            G_Printf("PARAZIT Backup: retention could not remove an old snapshot.\n");
            break;
        }
    }
}

std::string selectDatabasePath(const std::string& directory, const std::string& filename) {
    namespace fs = std::filesystem;
    if (filename != "parazit.db" && filename != "xmod.db" && !filename.empty()) {
        return directory + filename;
    }

    const std::string current = directory + "parazit.db";
    const std::string legacy = directory + "xmod.db";
    std::error_code error;
    if (fs::exists(current, error) || error) return current;
    if (!fs::exists(legacy, error) && !error) return current;

    uint8_t bytes[12];
    char suffix[sizeof(bytes) * 2 + 1];
    sqlite3_randomness(sizeof(bytes), bytes);
    parazit_sha1::toHex(bytes, sizeof(bytes), suffix);
    const std::string staging = current + ".migration-" + suffix;
    const std::string stagedBackup = staging + ".bak";
    const std::string backup = legacy + ".bak";
    bool migrated = false;
    if (!error && backupDatabase(legacy, staging)) {
        // Keep a consistent snapshot in addition to the untouched legacy file.
        if (!fs::exists(backup, error) && !error) {
            fs::copy_file(staging, stagedBackup, error);
            if (!error) fs::create_hard_link(stagedBackup, backup, error);
            if (error == std::errc::file_exists) error.clear();
        }
        if (!error) {
            // Both names are in the same directory. Publishing the completed
            // snapshot this way cannot replace another server's database.
            fs::create_hard_link(staging, current, error);
            migrated = !error;
        }
    }
    fs::remove(staging, error);
    fs::remove(stagedBackup, error);
    if (migrated) {
        G_Printf("PARAZIT Database: migrated existing player records and saved a backup.\n");
        return current;
    }
    if (fs::exists(current, error)) return current;
    G_Printf("^3PARAZIT Database: migration did not complete. Using the original database.\n");
    return legacy;
}

} // namespace

// Global database instance
Database* g_database = nullptr;

// Session instances (one per client slot)
Session* g_sessions[MAX_CLIENTS] = { nullptr };

namespace {
struct WeaponSample {
    uint32_t kills = 0;
    uint32_t headshots = 0;
    uint32_t hits = 0;
    uint32_t shots = 0;
};
struct WeaponCounters {
    int64_t kills = 0;
    int64_t headshots = 0;
    int64_t hits = 0;
    int64_t shots = 0;
};
const char* const weaponStatIds[WS_MAX] = {
    "KNIFE", "LUGER", "COLT", "MP40", "THOMPSON", "STEN", "FG42", "PANZERFAUST",
    "FLAMETHROWER", "GRENADE", "MORTAR", "DYNAMITE", "AIRSTRIKE", "ARTILLERY",
    "SYRINGE", "SMOKE", "SATCHEL", "GRENADELAUNCHER", "LANDMINE", "MG42", "GARAND",
    "K43", "POISON_SYRINGE", "THROWING_KNIFE", "M97", "POISON_GAS", "GOOMBA",
    "MOLOTOV", "BOMB", "PPSH", "PARAZIT_RIFLE"
};
static_assert(sizeof(weaponStatIds) / sizeof(weaponStatIds[0]) == WS_MAX, "weapon stat table must match WS_MAX");
struct PlayerSample {
    int userId = 0;
    int at = 0;
    PlayerTotals totals;
    std::array<WeaponSample, WS_MAX> weapons{};
};
struct ReconnectState {
    int joinedTeamTime;
    int expires;
    bool hasRoundXp;
    float roundXp[SK_NUM_SKILLS];
};
PlayerSample samples[MAX_CLIENTS];
std::map<int, PlayerTotals> pendingTotals;
std::map<int, std::array<WeaponCounters, WS_MAX>> pendingWeapons;
std::map<int, int64_t> pendingAssists;
std::map<int, ReconnectState> recentDisconnects;
int nextStatisticsSample;
StatisticsFlushSchedule statisticsFlushSchedule;
int lastFinishedMatchAt = -1;

bool statisticsEnabled() {
    return trap_Cvar_VariableIntegerValue("g_parazitPersistentStats") != 0;
}

bool onPlayingTeam(const gclient_t& client) {
    return client.sess.sessionTeam == TEAM_AXIS || client.sess.sessionTeam == TEAM_ALLIES;
}

void samplePlayer(int slot, bool playing) {
    auto& previous = samples[slot];
    const int user = authenticatedPlayerId(slot);
    if (!user || !playing || !onPlayingTeam(level.clients[slot])) {
        previous = {};
        return;
    }

    const auto& client = level.clients[slot];
    PlayerTotals current;
    auto& value = current.values;
    value[PlayerTotals::Kills] = client.sess.kills;
    value[PlayerTotals::Deaths] = client.sess.deaths;
    value[PlayerTotals::Headshots] = client.sess.headshots;
    value[PlayerTotals::Objectives] = client.pers.roundAwards.engineerObjectives;
    for (const auto& weapon : client.sess.aWeaponStats) {
        value[PlayerTotals::Hits] += weapon.hits;
        value[PlayerTotals::Shots] += weapon.subshots ? weapon.subshots : weapon.atts;
    }
    for (const auto points : client.sess.skillpoints) {
        value[PlayerTotals::Xp] += static_cast<int64_t>(points * 100);
    }
    std::array<WeaponSample, WS_MAX> weaponSample{};
    for (int weapon = 0; weapon < WS_MAX; ++weapon) {
        const auto& stats = client.sess.aWeaponStats[weapon];
        weaponSample[weapon].kills = stats.kills;
        weaponSample[weapon].headshots = stats.headshots;
        weaponSample[weapon].hits = stats.hits;
        weaponSample[weapon].shots = stats.subshots ? stats.subshots : stats.atts;
    }

    if (previous.userId == user) {
        auto& pending = pendingTotals[user].values;
        for (size_t field = 0; field < value.size(); ++field) {
            const auto older = previous.totals.values[field];
            if (value[field] > older) pending[field] += value[field] - older;
        }
        auto& pendingWeapon = pendingWeapons[user];
        for (int weapon = 0; weapon < WS_MAX; ++weapon) {
            const auto& older = previous.weapons[weapon];
            const auto& current = weaponSample[weapon];
            if (current.kills > older.kills) pendingWeapon[weapon].kills += current.kills - older.kills;
            if (current.headshots > older.headshots) pendingWeapon[weapon].headshots += current.headshots - older.headshots;
            if (current.hits > older.hits) pendingWeapon[weapon].hits += current.hits - older.hits;
            if (current.shots > older.shots) pendingWeapon[weapon].shots += current.shots - older.shots;
        }
        const int elapsed = level.timeCurrent - previous.at;
        if (elapsed > 0) pending[PlayerTotals::PlayMs] += elapsed;
    }
    previous = {user, level.timeCurrent, current, weaponSample};
}
}

int authenticatedPlayerId(int slot) {
    if (slot < 0 || slot >= level.maxclients ||
        level.clients[slot].pers.connected != CON_CONNECTED ||
        (g_entities[slot].r.svFlags & SVF_BOT) || !g_sessions[slot] ||
        !g_sessions[slot]->isAuthenticated() || g_sessions[slot]->getUserId() <= 0) return 0;
    return g_sessions[slot]->getUserId();
}

void recordProgressKill(int attacker, int victim) {
    if (!statisticsEnabled() || !g_database || cvars::gameState.ivalue != GS_PLAYING) return;
    const int user = authenticatedPlayerId(attacker);
    const int opponent = authenticatedPlayerId(victim);
    if (!user || !opponent || user == opponent) return;
    const auto& killer = level.clients[attacker];
    const auto& target = level.clients[victim];
    if (!onPlayingTeam(killer) || !onPlayingTeam(target) ||
        killer.sess.sessionTeam == target.sess.sessionTeam) return;
    g_database->recordProgressKill(user, opponent, std::time(nullptr));
}

void recordPlayerAssist(int slot) {
    if (!statisticsEnabled() || !g_database) return;
    const int user = authenticatedPlayerId(slot);
    if (!user) return;
    auto& pending = pendingAssists[user];
    if (pending < 1000000000) ++pending;
}

void sendPlayerProfile(int slot) {
    const int user = authenticatedPlayerId(slot);
    if (!user || !statisticsEnabled() || !g_database) {
        trap_SendServerCommand(slot, "parazitprofile unavailable");
        trap_SendServerCommand(slot, "parazitleaderboard unavailable");
        return;
    }
    // Profile views must not force a global disk commit during combat.
    samplePlayer(slot, cvars::gameState.ivalue == GS_PLAYING);
    PlayerTotals totals;
    PlayerProgress progress;
    if (!g_database->readPlayerTotals(user, totals) ||
        !g_database->readPlayerProgress(user, std::time(nullptr), progress)) {
        trap_SendServerCommand(slot, "parazitprofile unavailable");
        trap_SendServerCommand(slot, "parazitleaderboard unavailable");
        return;
    }
    const auto pending = pendingTotals.find(user);
    if (pending != pendingTotals.end()) {
        for (size_t field = 0; field < totals.values.size(); ++field)
            totals.values[field] = addPendingStatistic(totals.values[field], pending->second.values[field]);
    }
    const auto setting = [](const char* name, int fallback, int maximum) {
        const int value = trap_Cvar_VariableIntegerValue(name);
        return value > 0 ? (std::min)(value, maximum) : fallback;
    };
    const int step = setting("g_parazitRankStep", 100, 100000);
    const int daily = setting("g_parazitDailyGoal", 10, 1000);
    const int weekly = setting("g_parazitWeeklyGoal", 40, 10000);
    std::string command = "parazitprofile";
    for (const auto value : totals.values) command += ' ' + std::to_string(value);
    for (const auto value : {progress.kills, progress.daily, progress.weekly,
                             int64_t(step), int64_t(daily), int64_t(weekly)}) {
        command += ' ' + std::to_string(value);
    }
    command += ' ' + std::to_string(level.clients[slot].sess.uci);
    command += ' ' + std::to_string(std::clamp(progress.avatar, 0, 2));
    progress.title.resize((std::min)(progress.title.size(), size_t(48)));
    for (auto& ch : progress.title) {
        if (ch < 32 || ch == 127 || ch == '"' || ch == '\\') ch = ' ';
    }
    command += " \"" + progress.title + "\"";
    trap_SendServerCommand(slot, command.c_str());

    PlayerMeta meta;
    PlayerRecords records;
    std::vector<WeaponStatRow> weapons;
    std::vector<MatchHistoryRow> matches;
    g_database->readPlayerMeta(user, meta);
    g_database->readPlayerRecords(user, records);
    const auto assists = pendingAssists.find(user);
    if (assists != pendingAssists.end())
        records.assists = static_cast<int>((std::min)(int64_t(INT32_MAX),
            addPendingStatistic(records.assists, assists->second)));
    // Include every known weapon before ranking; an uncommitted weapon can
    // enter the visible top five without forcing a database write.
    g_database->readWeaponStats(user, weapons, 64);
    const auto weaponPending = pendingWeapons.find(user);
    if (weaponPending != pendingWeapons.end()) {
        for (int weapon = 0; weapon < WS_MAX; ++weapon) {
            const auto& delta = weaponPending->second[weapon];
            if (!delta.kills && !delta.headshots && !delta.hits && !delta.shots) continue;
            const std::string id = weaponStatIds[weapon];
            auto row = std::find_if(weapons.begin(), weapons.end(), [&](const WeaponStatRow& candidate) {
                return candidate.weapon == id;
            });
            if (row == weapons.end()) {
                WeaponStatRow created;
                created.weapon = id;
                weapons.push_back(created);
                row = weapons.end() - 1;
            }
            row->kills = addPendingStatistic(row->kills, delta.kills);
            row->headshots = addPendingStatistic(row->headshots, delta.headshots);
            row->hits = addPendingStatistic(row->hits, delta.hits);
            row->shots = addPendingStatistic(row->shots, delta.shots);
        }
    }
    std::sort(weapons.begin(), weapons.end(), [](const WeaponStatRow& a, const WeaponStatRow& b) {
        if (a.kills != b.kills) return a.kills > b.kills;
        if (a.headshots != b.headshots) return a.headshots > b.headshots;
        return a.weapon < b.weapon;
    });
    if (weapons.size() > 5) weapons.resize(5);
    g_database->readMatchHistory(user, matches, 5);
    const auto achievementSetting = [](const char* name, int fallback, int maximum) {
        const int value = trap_Cvar_VariableIntegerValue(name);
        return value > 0 ? (std::min)(value, maximum) : fallback;
    };
    const int achKills1 = achievementSetting("g_parazitAchKills1", 100, 1000000);
    const int achKills2 = achievementSetting("g_parazitAchKills2", 500, 1000000);
    const int achKills3 = achievementSetting("g_parazitAchKills3", 1000, 1000000);
    const int achHeadshots = achievementSetting("g_parazitAchHeadshots", 50, 1000000);
    const int achAssists = achievementSetting("g_parazitAchAssists", 25, 1000000);
    const int achWins = achievementSetting("g_parazitAchWins", 25, 1000000);
    const int achStreak = achievementSetting("g_parazitAchKillstreak", 5, 1000);
    const int achHours = achievementSetting("g_parazitAchPlaytimeHours", 10, 100000);
    const int achPrestige = achievementSetting("g_parazitAchPrestige", 1, 100);
    const int64_t playMs = totals.values[PlayerTotals::PlayMs];
    const int64_t killsTotal = totals.values[PlayerTotals::Kills];
    const int64_t headshotTotal = totals.values[PlayerTotals::Headshots];
    const int64_t winsTotal = totals.values[PlayerTotals::Wins];
    const int64_t pointsPerPrestige = static_cast<int64_t>(step) * 12;
    unsigned int achievementBits = 0;
    std::vector<std::string> unlocked;
    auto ach = [&](int index, bool ok, const char* id) {
        if (!ok) return;
        achievementBits |= (1u << index);
        unlocked.emplace_back(id);
    };
    ach(0, killsTotal >= achKills1, "kills_bronze");
    ach(1, killsTotal >= achKills2, "kills_silver");
    ach(2, killsTotal >= achKills3, "kills_gold");
    ach(3, headshotTotal >= achHeadshots, "headshots");
    ach(4, records.assists >= achAssists, "assists");
    ach(5, winsTotal >= achWins, "wins");
    ach(6, records.bestKillstreak >= achStreak, "killstreak");
    ach(7, playMs >= int64_t(achHours) * 3600 * 1000, "veteran");
    ach(8, meta.prestige >= achPrestige, "prestige");
    // Do not open a write transaction on every refresh of existing medals.
    std::vector<std::pair<std::string, int64_t>> existingAchievements;
    if (g_database->readAchievements(user, existingAchievements)) {
        unlocked.erase(std::remove_if(unlocked.begin(), unlocked.end(), [&](const std::string& id) {
            return std::any_of(existingAchievements.begin(), existingAchievements.end(),
                [&](const auto& entry) { return entry.first == id; });
        }), unlocked.end());
    }
    if (!unlocked.empty()) g_database->unlockAchievements(user, unlocked, std::time(nullptr));
    const int earnedPrestige = pointsPerPrestige > 0 ? static_cast<int>((std::min)(int64_t(99), progress.kills / pointsPerPrestige)) : 0;
    trap_SendServerCommand(slot, va("parazitprofilemeta %d %d %d %d %d %d %u %d",
        meta.prestige, meta.privacyMask, records.assists, records.bestKillstreak,
        records.bestMatchKills, records.bestMatchKdX100, achievementBits, earnedPrestige));
    for (size_t i = 0; i < weapons.size(); ++i) {
        const auto& row = weapons[i];
        const auto name = parazit::DisplayName(row.weapon.c_str(), 24);
        trap_SendServerCommand(slot, va("parazitweapon %d %lld %lld %lld %lld \"%s\"",
            int(i + 1), static_cast<long long>(row.kills), static_cast<long long>(row.headshots),
            static_cast<long long>(row.hits), static_cast<long long>(row.shots), name.c_str()));
    }
    for (size_t i = 0; i < matches.size(); ++i) {
        const auto& row = matches[i].match;
        const auto map = parazit::DisplayName(row.map.c_str(), 24);
        trap_SendServerCommand(slot, va("parazitmatch %d %d %d %d %d %d %d %lld \"%s\"",
            int(i + 1), row.winningTeam, row.playerTeam, row.kills, row.deaths,
            row.headshots, row.xp / 100, static_cast<long long>(row.endedAt), map.c_str()));
    }
    std::vector<std::pair<std::string, int64_t>> leaders;
    std::vector<int64_t> points;
    if (!g_database->readPlayerLeaders(leaders, &points)) {
        trap_SendServerCommand(slot, "parazitleaderboard unavailable");
        return;
    }
    trap_SendServerCommand(slot, "parazitleaderboard clear");
    const size_t count = (std::min)(leaders.size(), size_t(10));
    for (size_t i = 0; i < count; ++i) {
        const auto name = parazit::DisplayName(leaders[i].first.c_str(), 40);
        const std::string row = "parazitleaderboard " + std::to_string(i + 1) + " " +
            std::to_string(leaders[i].second) + " \"" + name + "\" " +
            std::to_string(1 + (std::min)(int64_t(11), points[i] / step));
        trap_SendServerCommand(slot, row.c_str());
    }
    trap_SendServerCommand(slot, leaders.empty() ? "parazitleaderboard empty" :
                           "parazitleaderboard complete");
}

bool flushPlayerStatistics() {
    const auto finish = [](bool success) {
        statisticsFlushSchedule.complete(static_cast<uint32_t>(trap_Milliseconds()), success);
        return success;
    };
    if (pendingTotals.empty() && pendingWeapons.empty() && pendingAssists.empty()) return finish(true);
    if (!g_database) return finish(false);
    std::map<int, std::vector<WeaponStatDelta>> weapons;
    for (const auto& entry : pendingWeapons) {
        std::vector<WeaponStatDelta> deltas;
        deltas.reserve(WS_MAX);
        for (int weapon = 0; weapon < WS_MAX; ++weapon) {
            const auto& counters = entry.second[weapon];
            if (!counters.kills && !counters.headshots && !counters.hits && !counters.shots) continue;
            WeaponStatDelta delta;
            delta.weapon = weaponStatIds[weapon];
            delta.kills = static_cast<int>((std::min)(counters.kills, int64_t(1000000000)));
            delta.headshots = static_cast<int>((std::min)(counters.headshots, int64_t(1000000000)));
            delta.hits = static_cast<int>((std::min)(counters.hits, int64_t(1000000000)));
            delta.shots = static_cast<int>((std::min)(counters.shots, int64_t(1000000000)));
            deltas.push_back(delta);
        }
        if (!deltas.empty()) weapons.emplace(entry.first, std::move(deltas));
    }
    // A single commit replaces one totals commit plus per-player weapon and
    // assist commits. Keep every pending delta intact if the batch fails.
    if (!g_database->savePlayerStatisticsBatch(pendingTotals, weapons, pendingAssists)) return finish(false);
    pendingTotals.clear();
    pendingWeapons.clear();
    pendingAssists.clear();
    return finish(true);
}

void createServerBackup() {
    namespace fs = std::filesystem;
    if (!g_database || !g_database->isOpened() || !flushPlayerStatistics()) {
        G_Printf("PARAZIT Backup: the player database is unavailable.\n");
        return;
    }
    const fs::path database(g_database->path());
    const fs::path mod = database.parent_path();
    const fs::path parent = mod.parent_path() / ".parazit-backups";
    const fs::path root = parent / mod.filename();
    if (!database.is_absolute() || mod.filename().empty() ||
        !ensurePrivateBackupDirectory(parent) || !ensurePrivateBackupDirectory(root)) {
        G_Printf("PARAZIT Backup: cannot secure the backup directory.\n");
        return;
    }

    uint8_t bytes[4];
    char suffix[sizeof(bytes) * 2 + 1];
    sqlite3_randomness(sizeof(bytes), bytes);
    parazit_sha1::toHex(bytes, sizeof(bytes), suffix);
    const auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    const std::string name = "backup-" + std::to_string(now) + "-0" + suffix;
    const fs::path staging = root / (".partial-" + name);
    const fs::path published = root / name;
    std::error_code error;
    if (!fs::create_directory(staging, error)) {
        G_Printf("PARAZIT Backup: could not create staging directory.\n");
        return;
    }
    const fs::path snapshot = staging / "players.sqlite";
    bool complete = backupDatabase(database.string(), snapshot.string()) && verifyBackupDatabase(snapshot.string());
    for (const char* file : {"server.cfg", "parazit.cfg", "server-private.cfg", "level.db", "commands.db"}) {
        if (complete) complete = copyBackupFile(mod / file, staging / file);
    }
    if (complete) {
        std::ofstream marker(staging / "COMPLETE", std::ios::binary);
        marker << "PARAZIT backup format 1\n" << database.filename().string() << '\n';
        marker.close();
        complete = !marker.fail();
    }
    if (complete) {
        fs::rename(staging, published, error);
        complete = !error;
    }
    if (!complete) {
        fs::remove_all(staging, error);
        G_Printf("PARAZIT Backup: snapshot failed verification or could not be saved.\n");
        return;
    }

    const int configured = trap_Cvar_VariableIntegerValue("g_parazitBackupRetention");
    const int retain = configured > 0 ? (std::min)(configured, 100) : 7;
    rotateServerBackups(root, retain);
    G_Printf("PARAZIT Backup: verified snapshot %s saved.\n", name.c_str());
}

bool resetPlayerStatistics(int slot) {
    const int user = authenticatedPlayerId(slot);
    if (!user || !g_database) return false;
    if (statisticsEnabled()) samplePlayer(slot, cvars::gameState.ivalue == GS_PLAYING);
    if (!g_database->resetPlayerTotals(user)) return false;
    pendingTotals.erase(user);
    pendingWeapons.erase(user);
    pendingAssists.erase(user);
    return true;
}

void samplePlayerStatistics() {
    if (level.time < nextStatisticsSample) return;
    nextStatisticsSample = level.time + 1000;
    const bool playing = statisticsEnabled() && cvars::gameState.ivalue == GS_PLAYING;
    for (int slot = 0; slot < level.maxclients; ++slot) samplePlayer(slot, playing);
    // Keep counters in memory during combat; persist once an hour or at
    // explicit round/shutdown/manual-backup boundaries. Retry a failed batch
    // after one minute without dropping counters.
    if (statisticsFlushSchedule.due(static_cast<uint32_t>(trap_Milliseconds())))
        flushPlayerStatistics();
}

void finishPlayerStatistics(int winningTeam) {
    if (!statisticsEnabled()) return;
    struct FinishedMatch {
        int user;
        MatchRecord record;
    };
    std::vector<FinishedMatch> finished;
    for (int slot = 0; slot < level.maxclients; ++slot) {
        samplePlayer(slot, cvars::gameState.ivalue == GS_PLAYING);
        const int user = authenticatedPlayerId(slot);
        const auto& client = level.clients[slot];
        if (user && onPlayingTeam(client)) {
            if (winningTeam == TEAM_AXIS || winningTeam == TEAM_ALLIES) {
                auto& field = pendingTotals[user].values[client.sess.sessionTeam == winningTeam ?
                    PlayerTotals::Wins : PlayerTotals::Losses];
                ++field;
            }
            if (g_database && lastFinishedMatchAt != level.timeCurrent && level.timeCurrent > 0) {
                MatchRecord record;
                record.map = level.rawmapname ? level.rawmapname : "";
                record.winningTeam = (winningTeam == TEAM_AXIS || winningTeam == TEAM_ALLIES) ? winningTeam : 0;
                record.playerTeam = client.sess.sessionTeam;
                record.kills = std::clamp(client.sess.kills, 0, 1000000000);
                record.deaths = std::clamp(client.sess.deaths, 0, 1000000000);
                record.headshots = std::clamp(client.sess.headshots, 0, 1000000000);
                record.objectives = std::clamp(client.pers.roundAwards.engineerObjectives, 0, 1000000000);
                for (const auto points : client.sess.skillpoints) {
                    record.xp += std::clamp(static_cast<int>(points * 100), 0, 100000000);
                }
                record.bestStreak = std::clamp((std::max)(client.pers.roundAwards.bestSpree, 0), 0, 1000000);
                record.durationMs = level.timeCurrent >= level.startTime ? (level.timeCurrent - level.startTime) : 0;
                record.endedAt = static_cast<int64_t>(time(nullptr));
                finished.push_back({user, record});
            }
        }
        samples[slot] = {};
    }
    flushPlayerStatistics();
    if (g_database && !finished.empty() && lastFinishedMatchAt != level.timeCurrent) {
        lastFinishedMatchAt = level.timeCurrent;
        const int configuredLimit = trap_Cvar_VariableIntegerValue("g_parazitMatchHistoryLimit");
        const int historyLimit = configuredLimit > 0 ? (std::min)(configuredLimit, 2000) : 200;
        for (const auto& entry : finished) g_database->recordMatch(entry.user, entry.record, historyLimit);
    }
}

void resetPlayerReconnects(bool restart) {
    if (!restart) recentDisconnects.clear();
    else for (auto& entry : recentDisconnects) entry.second.hasRoundXp = false;
    for (auto& sample : samples) sample = {};
    nextStatisticsSample = 0;
}

void rememberPlayerDisconnect(int slot) {
    if (statisticsEnabled()) samplePlayer(slot, cvars::gameState.ivalue == GS_PLAYING);
    samples[slot] = {};
    const int user = authenticatedPlayerId(slot);
    int seconds = trap_Cvar_VariableIntegerValue("g_parazitReconnectWindow");
    if (!user || seconds <= 0) return;
    if (seconds > 300) seconds = 300;
    for (auto entry = recentDisconnects.begin(); entry != recentDisconnects.end();) {
        if (entry->second.expires <= level.time) entry = recentDisconnects.erase(entry);
        else ++entry;
    }
    if (recentDisconnects.size() >= 256 && !recentDisconnects.count(user)) return;
    const auto& client = level.clients[slot];
    ReconnectState record = {client.pers.joinedTeamTime, level.time + seconds * 1000, false, {}};
    if (!g_xpSave.integer && cvars::gameState.ivalue == GS_PLAYING && onPlayingTeam(client)) {
        std::copy_n(client.sess.skillpoints, SK_NUM_SKILLS, record.roundXp);
        record.hasRoundXp = true;
    }
    recentDisconnects[user] = record;
}

void restorePlayerReconnect(int slot) {
    if (!g_sessions[slot] || !g_sessions[slot]->isAuthenticated() ||
        trap_Cvar_VariableIntegerValue("g_parazitReconnectWindow") <= 0) return;
    const auto found = recentDisconnects.find(g_sessions[slot]->getUserId());
    if (found == recentDisconnects.end()) return;
    const auto record = found->second;
    recentDisconnects.erase(found);
    if (record.expires <= level.time) return;
    auto& client = level.clients[slot];
    if (client.pers.joinedTeamTime < record.joinedTeamTime) {
        client.pers.joinedTeamTime = record.joinedTeamTime;
        G_LogPrintf("PARAZIT Reconnect: team cooldown restored for slot %d\n", slot);
    }
    if (record.hasRoundXp && !g_xpSave.integer && cvars::gameState.ivalue == GS_PLAYING) {
        client.ps.stats[STAT_XP] = 0;
        for (int skill = 0; skill < SK_NUM_SKILLS; ++skill) {
            client.sess.skillpoints[skill] = (std::max)(client.sess.skillpoints[skill], record.roundXp[skill]);
            client.ps.stats[STAT_XP] += static_cast<int>(client.sess.skillpoints[skill]);
        }
        G_CalcRank(&client);
        G_LogPrintf("PARAZIT Reconnect: round XP restored for slot %d\n", slot);
    }
}

///////////////////////////////////////////////////////////////////////////////

void initParazit() {
    // Check if already initialized
    if (g_database && g_database->isOpened()) {
        G_Printf("PARAZIT Database already initialized\n");
        return;
    }
    
    G_Printf("Initializing PARAZIT Database...\n");
    
    // Create database instance if needed
    if (!g_database) {
        g_database = new Database();
    }
    
    // Get database filename from CVAR
    const char* dbFilename = g_userConfig.string;
    
    if (!dbFilename || !dbFilename[0]) {
        dbFilename = "parazit.db";
    }
    
    // Ensure filename is just a filename, not a path (security: prevent directory traversal)
    // Strip any path separators to ensure database stays in mod folder
    std::string safeFilename = dbFilename;
    size_t lastSlash = safeFilename.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        safeFilename = safeFilename.substr(lastSlash + 1);
        G_Printf("^3[SQLite] Stripped path from filename, using: %s\n", safeFilename.c_str());
    }
    
    // Both architectures use the same writable server mod directory.
    char buffer[MAX_CVAR_VALUE_STRING];
    std::string dbPath;
    
    trap_Cvar_VariableStringBuffer("fs_homepath", buffer, sizeof(buffer));
    dbPath = buffer;
    dbPath += "/";
    
    trap_Cvar_VariableStringBuffer("fs_game", buffer, sizeof(buffer));
    dbPath += buffer;
    dbPath += "/";
    dbPath = selectDatabasePath(dbPath, safeFilename);
    
    G_Printf("^2[SQLite] Database will be created in mod folder: %s\n", dbPath.c_str());
    
    // Open database with full path
    if (!g_database->open(dbPath)) {
        G_Printf("^1ERROR: Failed to open PARAZIT Database: %s\n", dbPath.c_str());
        delete g_database;
        g_database = nullptr;
        // Don't return here - still need to initialize sessions even without database
    }
    
    // Initialize session slots (even if database failed to open)
    // Sessions can operate without database, they just won't persist data
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (!g_sessions[i]) {
            g_sessions[i] = new Session(g_database);
        }
    }
    
    // Legacy userDB migration is no longer supported (removed)
    // All user data is managed through the PARAZIT Database.
    if (g_database && g_database->isOpened()) {
        G_Printf("PARAZIT Database initialized successfully\n");
    } else {
        G_Printf("^3[SQLite] Database unavailable, sessions will operate without persistence\n");
    }
}

///////////////////////////////////////////////////////////////////////////////

void shutdownParazit() {
    G_Printf("Closing PARAZIT Database...\n");
    flushPlayerStatistics();
    
    // Clean up sessions
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (g_sessions[i]) {
            delete g_sessions[i];
            g_sessions[i] = nullptr;
        }
    }
    
    // Close and cleanup database
    if (g_database) {
        g_database->close();
        delete g_database;
        g_database = nullptr;
    }
    
    G_Printf("PARAZIT Database closed\n");
}

///////////////////////////////////////////////////////////////////////////////

void updateClientSession(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    if (!g_sessions[clientNum]) {
        return;
    }
    
    g_sessions[clientNum]->writeSessionData();
}

///////////////////////////////////////////////////////////////////////////////
// Global helper functions for accessing session data
///////////////////////////////////////////////////////////////////////////////

bool isClientMuted(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return false;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->isMuted();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->muted;
    }
    
    return false;
}

void setClientMuted(int clientNum, bool muted) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setMuted(muted);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->muted = muted;
    }
}

bool isClientNospammed(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return false;
    }
    
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->isNospammed();
    }
    
    return false;
}

void setClientNospammed(int clientNum, bool nospammed) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setNospammed(nospammed);
    }
}

void setClientNospamExpiry(int clientNum, time_t expiry) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setNospamExpiry(expiry);
    }
}

time_t getClientNospamExpiry(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getNospamExpiry();
    }
    
    return 0;
}

time_t getClientNospamLastChat(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getNospamLastChat();
    }
    
    return 0;
}

void setClientNospamLastChat(int clientNum, time_t lastChat) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setNospamLastChat(lastChat);
    }
}

bool saveClientNospam(int clientNum, time_t expiry) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS || !g_database || !g_database->isOpened()) return false;
    Session* session = g_sessions[clientNum];
    return session && session->isAuthenticated() &&
           g_database->setNospamExpiry(session->getUserId(), expiry);
}

bool isClientNospamAllowed(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) return false;
    Session* session = g_sessions[clientNum];
    // A reconnect must not create a window for bypassing persistent sanctions
    // before the client has supplied its GUID. Bots do not authenticate.
    if (!(g_entities[clientNum].r.svFlags & SVF_BOT) &&
        (!session || !session->isAuthenticated())) return false;
    if (!isClientNospammed(clientNum)) return true;
    const time_t now = time(NULL);
    const time_t expiry = getClientNospamExpiry(clientNum);
    if (expiry > 0 && now >= expiry) return true;
    const time_t lastChat = getClientNospamLastChat(clientNum);
    if (lastChat && (now < lastChat || now - lastChat < 60)) return false;
    // Commit before sending so reconnects cannot reset the one-minute window.
    if (!g_database || !g_database->isOpened() || !session || !session->isAuthenticated() ||
        !g_database->setNospamLastChat(session->getUserId(), now)) return false;
    setClientNospamLastChat(clientNum, now);
    return true;
}

bool checkClientNospam(int clientNum) {
    if (isClientNospamAllowed(clientNum)) return true;
    if (clientNum >= 0 && clientNum < MAX_CLIENTS &&
        (!g_sessions[clientNum] || !g_sessions[clientNum]->isAuthenticated())) {
        trap_SendServerCommand(clientNum, "cp \"^3Please wait for authentication before sending messages.\"");
        return false;
    }
    trap_SendServerCommand(clientNum, "cp \"^xNospam: ^7You can only send 1 message or sound per minute.\n\"");
    return false;
}

const std::string& getClientGuid(int clientNum) {
    static const std::string empty = "";
    
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return empty;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() && 
        !g_sessions[clientNum]->getGuid().empty()) {
        return g_sessions[clientNum]->getGuid();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->guid;
    }
    
    return empty;
}

const std::string& getClientName(int clientNum) {
    static const std::string empty = "";
    
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return empty;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() && 
        !g_sessions[clientNum]->getName().empty()) {
        return g_sessions[clientNum]->getName();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->name;
    }
    
    return empty;
}

const std::string& getClientNamex(int clientNum) {
    static const std::string empty = "";
    
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return empty;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() && 
        !g_sessions[clientNum]->getNamex().empty()) {
        return g_sessions[clientNum]->getNamex();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->namex;
    }
    
    return empty;
}

int getClientLevel(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isAuthenticated()) {
        return g_sessions[clientNum]->getUserLevel();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->authLevel;
    }
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////

void setClientFakeGuid(int clientNum, bool fakeguid)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setFakeGuid(fakeguid);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->fakeguid = fakeguid;
    }
}

///////////////////////////////////////////////////////////////////////////////

bool isClientFakeGuid(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return false;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->isFakeGuid();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->fakeguid;
    }
    
    return false;
}

///////////////////////////////////////////////////////////////////////////////

time_t getClientMuteExpiry(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getMuteExpiry();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->muteExpiry;
    }
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////

bool hasClientPrivilege(int clientNum, const Privilege& privilege)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return false;
    }
    
    // Use User for privilege checks (User has privDenied/privGranted)
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->hasPrivilege(privilege);
    }
    
    return false;
}

///////////////////////////////////////////////////////////////////////////////

void setClientMuteData(int clientNum, time_t muteTime, const std::string& reason, 
                       const std::string& authority, const std::string& authorityx, time_t expiry)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setMuteTime(muteTime);
        g_sessions[clientNum]->setMuteReason(reason);
        g_sessions[clientNum]->setMuteAuthority(authority);
        g_sessions[clientNum]->setMuteAuthorityx(authorityx);
        g_sessions[clientNum]->setMuteExpiry(expiry);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->muteTime = muteTime;
        connectedUsers[clientNum]->muteReason = reason;
        connectedUsers[clientNum]->muteAuthority = authority;
        connectedUsers[clientNum]->muteAuthorityx = authorityx;
        connectedUsers[clientNum]->muteExpiry = expiry;
    }
}

///////////////////////////////////////////////////////////////////////////////

void clearClientMuteData(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Clear on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setMuteTime(0);
        g_sessions[clientNum]->setMuteReason("");
        g_sessions[clientNum]->setMuteAuthority("");
        g_sessions[clientNum]->setMuteAuthorityx("");
        g_sessions[clientNum]->setMuteExpiry(0);
    }
    
    // Also clear on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->muteTime = 0;
        connectedUsers[clientNum]->muteReason = "";
        connectedUsers[clientNum]->muteAuthority = "";
        connectedUsers[clientNum]->muteAuthorityx = "";
        connectedUsers[clientNum]->muteExpiry = 0;
    }
}

///////////////////////////////////////////////////////////////////////////////

static const std::string EMPTY_STRING;

const std::string& getClientIp(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_STRING;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getIp();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->ip;
    }
    
    return EMPTY_STRING;
}

///////////////////////////////////////////////////////////////////////////////

void setClientLevel(int clientNum, int level)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setUserLevel(level);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->authLevel = level;
    }
}

///////////////////////////////////////////////////////////////////////////////

const std::string& getClientMac(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_STRING;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getMac();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->mac;
    }
    
    return EMPTY_STRING;
}

///////////////////////////////////////////////////////////////////////////////

time_t getClientTimestamp(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getTimestamp();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->timestamp;
    }
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////

void setClientTimestamp(int clientNum, time_t ts)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setTimestamp(ts);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->timestamp = ts;
    }
}

///////////////////////////////////////////////////////////////////////////////

const std::string& getClientGreetingText(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_STRING;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() &&
        !g_sessions[clientNum]->getGreetingText().empty()) {
        return g_sessions[clientNum]->getGreetingText();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->greetingText;
    }
    
    return EMPTY_STRING;
}

///////////////////////////////////////////////////////////////////////////////

void setClientGreetingText(int clientNum, const std::string& text)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setGreetingText(text);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->greetingText = text;
    }
}

///////////////////////////////////////////////////////////////////////////////

const std::string& getClientGreetingAudio(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_STRING;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() &&
        !g_sessions[clientNum]->getGreetingAudio().empty()) {
        return g_sessions[clientNum]->getGreetingAudio();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->greetingAudio;
    }
    
    return EMPTY_STRING;
}

///////////////////////////////////////////////////////////////////////////////

void setClientGreetingAudio(int clientNum, const std::string& audio)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return;
    }
    
    // Set on session if available
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        g_sessions[clientNum]->setGreetingAudio(audio);
    }
    
    // Also set on User for backward compatibility
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        connectedUsers[clientNum]->greetingAudio = audio;
    }
}

///////////////////////////////////////////////////////////////////////////////

const std::string& getClientMuteAuthorityx(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_STRING;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() &&
        !g_sessions[clientNum]->getMuteAuthorityx().empty()) {
        return g_sessions[clientNum]->getMuteAuthorityx();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->muteAuthorityx;
    }
    
    return EMPTY_STRING;
}

///////////////////////////////////////////////////////////////////////////////

time_t getClientBanExpiry(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    // Fallback to User (ban expiry not stored in Session)
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->banExpiry;
    }
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////

time_t getClientMuteTime(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return 0;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized()) {
        return g_sessions[clientNum]->getMuteTime();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->muteTime;
    }
    
    return 0;
}

///////////////////////////////////////////////////////////////////////////////

const std::string& getClientMuteReason(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_STRING;
    }
    
    // Try session first
    if (g_sessions[clientNum] && g_sessions[clientNum]->isInitialized() &&
        !g_sessions[clientNum]->getMuteReason().empty()) {
        return g_sessions[clientNum]->getMuteReason();
    }
    
    // Fallback to User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->muteReason;
    }
    
    return EMPTY_STRING;
}

///////////////////////////////////////////////////////////////////////////////

const PrivilegeSet* getClientPrivGranted(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return nullptr;
    }
    
    // Only available from User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->privGranted;
    }
    
    return nullptr;
}

///////////////////////////////////////////////////////////////////////////////

const PrivilegeSet* getClientPrivDenied(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return nullptr;
    }
    
    // Only available from User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->privDenied;
    }
    
    return nullptr;
}

///////////////////////////////////////////////////////////////////////////////

static const std::vector<std::string> EMPTY_NOTES;

const std::vector<std::string>& getClientNotes(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return EMPTY_NOTES;
    }
    
    // Only available from User
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return connectedUsers[clientNum]->notes;
    }
    
    return EMPTY_NOTES;
}

///////////////////////////////////////////////////////////////////////////////

const User& getClientUser(int clientNum)
{
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        return User::BAD;
    }
    
    if (connectedUsers[clientNum] && connectedUsers[clientNum] != &User::BAD) {
        return *connectedUsers[clientNum];
    }
    
    return User::BAD;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace parazit
