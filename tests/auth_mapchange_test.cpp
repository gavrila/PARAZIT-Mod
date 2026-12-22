#include <bgame/impl.h>
#include <game/parazit_globals.h>
#include <game/parazit_main_ext.h>
#include <cstdio>
#include <cstdlib>

// Exercise the production command handler, session, UserManager and SQLite.
// Only the engine boundary is mocked; no map assets or running ET server needed.
static std::string guidArg, hwidArg;
static int drops;
static int reconnectWindow;

static void check(bool condition, const char *message)
{
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

static intptr_t QDECL syscallStub(intptr_t command, ...)
{
    va_list args;
    va_start(args, command);
    switch (command) {
    case G_CVAR_VARIABLE_INTEGER_VALUE: {
        const char* name = va_arg(args, const char*);
        va_end(args);
        return !Q_stricmp(name, "g_parazitReconnectWindow") ? reconnectWindow : 0;
    }
    case G_ARGV: {
        int index = va_arg(args, int);
        char *buffer = va_arg(args, char *);
        int size = va_arg(args, int);
        Q_strncpyz(buffer, index == 1 ? guidArg.c_str() : hwidArg.c_str(), size);
        break;
    }
    case G_GET_USERINFO: {
        (void)va_arg(args, int);
        char *buffer = va_arg(args, char *);
        int size = va_arg(args, int);
        Q_strncpyz(buffer, "\\ip\\127.0.0.1\\cl_mac\\AA:BB:CC:DD:EE:FF", size);
        break;
    }
    case G_DROP_CLIENT:
        ++drops;
        break;
    case G_PRINT:
        break;
    default:
        std::fprintf(stderr, "Unexpected engine call: %lld\n", (long long)command);
        std::exit(2);
    }
    va_end(args);
    return 0;
}

int main()
{
    Engine::ptr = syscallStub;
    level.clients = g_clients;
    level.maxclients = MAX_CLIENTS;
    level.numConnectedClients = 1;
    level.sortedClients[0] = 0;
    g_entities[0].client = &g_clients[0];
    Q_strncpyz(g_clients[0].pers.netname, "^2Admin", sizeof(g_clients[0].pers.netname));
    g_xpSave.integer = 0;

    parazit::Database database;
    check(database.open(":memory:"), "open isolated SQLite database");
    check(database.addUser(std::string(40, 'a'), std::string(40, 'c'), "Profile A"), "seed profile");
    check(database.addUser(std::string(40, 'd'), std::string(40, 'e'), "Profile B"), "seed opponent");
    parazit::UserData profile{}, opponent{};
    check(database.getUserData(std::string(40, 'a'), profile), "read profile account");
    check(database.getUserData(std::string(40, 'd'), opponent), "read opponent account");
    constexpr int64_t monday = 4 * 86400;
    for (const int seconds : {0, 5, 65, 130, 195}) {
        check(database.recordProgressKill(profile.id, opponent.id, monday + seconds),
              "write or limit eligible kill");
    }
    parazit::PlayerProgress progress;
    check(database.readPlayerProgress(profile.id, monday + 195, progress) &&
          progress.kills == 3 && progress.daily == 3 && progress.weekly == 3,
          "repeat pair throttled to three per UTC day");
    check(database.readPlayerProgress(profile.id, monday + 86400, progress) &&
          progress.kills == 3 && progress.daily == 0 && progress.weekly == 3,
          "UTC midnight clears daily progress");
    check(database.recordProgressKill(profile.id, opponent.id, monday + 86400) &&
          database.readPlayerProgress(profile.id, monday + 86400, progress) &&
          progress.kills == 4 && progress.daily == 1 && progress.weekly == 4,
          "new UTC day permits the pair to earn progression again");
    check(database.readPlayerProgress(profile.id, monday + 7 * 86400, progress) &&
          progress.kills == 4 && progress.daily == 0 && progress.weekly == 0,
          "Monday UTC clears weekly progress without clearing permanent rank points");
    parazit::PlayerTotals saved{};
    saved.values[0] = 12;
    std::vector<std::pair<std::string, int64_t>> leaders;
    std::vector<int64_t> points;
    check(database.savePlayerTotals({{profile.id, saved}}) &&
          database.updateName(profile.id, "{PRZ}Gavrila") &&
          database.readPlayerLeaders(leaders, &points) && leaders.size() == 1 &&
          leaders.front().first == "{PRZ}Gavrila" && leaders.front().second == 12 &&
          points.size() == 1 && points.front() == 4, "renamed leader retains totals and earned rank");
    database.addMapVotes("Oasis", 2);
    database.addMapVotes("oasis", 3);
    check(database.mapPopularity("OASIS") == 5, "map popularity preserves case-insensitive vote totals");
    check(database.mapPopularity("radar") == 0, "maps without votes keep their base rotation weight");
    PrivilegeSet granted, denied;
    PrivilegeSet::decode(granted, denied, "+c/jxac_status", "");
    check(granted.contains(cmd::builtins::przacStatus._privilege),
          "previous PRZAC status permissions migrate to the current command");
    parazit::g_database = &database;
    parazit::Session session(&database);
    parazit::g_sessions[0] = &session;
    std::string err;
    Level& admin = levelDB.fetchByKey(5, err, true);
    admin.privGranted.insert(priv::base::adminChat);
    hwidArg = std::string(40, 'b');

    // Repeat fresh-map authentication in both connection states. Distinct GUIDs
    // ensure no previously authenticated User cache can conceal the regression.
    for (int pass = 0; pass < 8; ++pass) {
        guidArg = std::string(40, char('1' + pass));
        check(database.addUser(guidArg, hwidArg, "Admin"), "seed account");
        parazit::UserData data;
        check(database.getUserData(guidArg, data), "read account");
        check(database.setLevel(data.id, 5), "seed admin level");
        check(database.setMuteData(data.id, true, 10, time(nullptr) + 3600, "test", "console"), "seed mute");
        User& pending = userManager.fetchByKey("PENDING00" + std::string(31, '0'), err, true);
        pending.authLevel = 0;
        pending.fakeguid = true;
        connectedUsers[0] = &pending;
        g_clientObjects[0].authenticated = false;
        g_clientObjects[0].authGuid.clear();
        g_clients[0].pers.connected = pass % 2 ? CON_CONNECTED : CON_CONNECTING;
        session.init(0, "127.0.0.1");
        check(parazit::OnClientCommand(0, "authenticate") == qtrue, "handle authenticate");
        check(drops == 0, "successful auth must not drop client");
        check(session.isAuthenticated() && g_clientObjects[0].authenticated, "both auth flags");
        check(connectedUsers[0]->guid == guidArg, "bind confirmed GUID");
        check(connectedUsers[0]->authLevel == 5 && parazit::getClientLevel(0) == 5, "level immediately restored");
        check(connectedUsers[0]->hasPrivilege(priv::base::adminChat), "admin rights immediately restored");
        check(connectedUsers[0]->muted && session.isMuted(), "mute state belongs to confirmed user");
        check(pending.authLevel == 0 && pending.fakeguid, "never authenticate the pending user");
        check(database.getUserData(guidArg, data) && data.level == 5, "database level unchanged");

        check(data.name == g_clients[0].pers.netname, "authentication refreshes the current display name");
        // Repeated auth and the session-restoration path used by ClientBegin.
        parazit::OnClientCommand(0, "authenticate");
        connectedUsers[0] = &User::BAD;
        session.init(0, "127.0.0.1");
        session.onGuidReceived(guidArg, hwidArg);
        check(connectedUsers[0]->authLevel == 5, "session restore binds even without a pending user");
    }

    reconnectWindow = 30;
    level.time = 10000;
    g_clients[0].pers.joinedTeamTime = 9000;
    parazit::rememberPlayerDisconnect(0);
    g_clients[0].pers.joinedTeamTime = 0;
    level.time = 12000;
    parazit::restorePlayerReconnect(0);
    check(g_clients[0].pers.joinedTeamTime == 9000, "eligible reconnect restores team cooldown");
    g_clients[0].pers.joinedTeamTime = 0;
    parazit::restorePlayerReconnect(0);
    check(g_clients[0].pers.joinedTeamTime == 0, "reconnect record is consumed once");

    parazit::UserData expiredMute;
    check(database.getUserData(guidArg, expiredMute), "read the known authenticated account");
    const time_t expiredAt = time(nullptr) - 1;
    check(database.setMuteData(expiredMute.id, true, expiredAt - 60, expiredAt, "test mute", "console"),
          "persist a mute that expired offline");
    session.init(0, "127.0.0.1");
    check(session.onGuidReceived(guidArg, hwidArg), "authenticate after mute expiry");
    check(!session.isMuted() && !connectedUsers[0]->muted, "offline expired mute is not reapplied");
    check(database.getUserData(guidArg, expiredMute) && !expiredMute.muted && expiredMute.muteExpiry == 0,
          "expire the persisted mute and clear its metadata");

    session.init(0, "127.0.0.1");
    g_clientObjects[0].authenticated = false;
    connectedUsers[0] = &User::BAD;
    guidArg = "invalid";
    parazit::OnClientCommand(0, "authenticate");
    check(!session.isAuthenticated() && !g_clientObjects[0].authenticated && drops == 0,
          "invalid GUID does not authenticate");

    guidArg = std::string(40, '8');
    level.numConnectedClients = 2;
    level.sortedClients[1] = 1;
    g_clientObjects[1].authenticated = true;
    g_clientObjects[1].authGuid = guidArg;
    parazit::OnClientCommand(0, "authenticate");
    check(drops == 1 && !session.isAuthenticated(), "duplicate GUID is rejected");
    level.numConnectedClients = 1;
    g_clientObjects[1].authenticated = false;

    g_entities[0].r.svFlags |= SVF_BOT;
    parazit::OnClientCommand(0, "authenticate");
    check(drops == 1 && !session.isAuthenticated(), "bots cannot submit authenticate commands");
    g_entities[0].r.svFlags &= ~SVF_BOT;

    check(database.banUser(guidArg, hwidArg, "", "Admin", "console", "test", 0), "seed ban");
    parazit::OnClientCommand(0, "authenticate");
    check(drops == 2 && !session.isAuthenticated() && !g_clientObjects[0].authenticated,
          "banned account never gets authenticated flags");
    check(connectedUsers[0] == &User::BAD, "ban does not change runtime identity");

    // Failed database authentication must never be announced as successful.
    session.init(0, "127.0.0.1");
    g_clientObjects[0].authenticated = false;
    connectedUsers[0] = &User::BAD;
    database.close();
    parazit::OnClientCommand(0, "authenticate");
    check(drops == 3 && !session.isAuthenticated() && !g_clientObjects[0].authenticated,
          "database failure stops authentication");
    check(connectedUsers[0] == &User::BAD, "failed auth leaves runtime identity unchanged");
    parazit::g_sessions[0] = nullptr;
    parazit::g_database = nullptr;
    std::puts("PASS: early/late authentication, repeated auth, session restore, rights, mute, invalid/duplicate GUID, bots, bans and DB failure");
    return 0;
}
