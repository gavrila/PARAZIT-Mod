#include <algorithm>
#include <array>
#include <cctype>
#include <chrono>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <filesystem>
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
#include <game/parazit_stats_schedule.h>
#include <game/parazit_event_log.h>
#include <game/przac/advisory_log.h>

#include <bgame/impl.h>
#include <game/parazit_globals.h>
#include <game/parazit_roadmap.h>
#include <game/parazit_roadmap_rules.h>
#include <game/parazit_discord.h>
#include <game/parazit_discord_rules.h>
#include <game/parazit_sysinfo.h>
#include <game/parazit_perf_rules.h>

namespace parazit {
namespace roadmap {

namespace {

int frameCount = 0;
int lastWeatherSent = -1;
int nextWeatherSend = 0;
int lastLmsAlive = -1;
int nextPerfWrite = 0;
std::array<StatisticsReadGate, MAX_CLIENTS> statisticsReadGates{};
std::chrono::steady_clock::time_point startedAt = std::chrono::steady_clock::now();
std::unique_ptr<discord::Service> discordService;
przac::AdvisoryLog eventLog(EventLogSink);

std::string CvarString(const char* name) {
    char buffer[MAX_CVAR_VALUE_STRING] = {};
    trap_Cvar_VariableStringBuffer(name, buffer, sizeof(buffer));
    return std::string(buffer);
}

int CvarInt(const char* name, int fallback = 0) {
    const int value = trap_Cvar_VariableIntegerValue(name);
    if (value == 0 && fallback != 0) {
        // Distinguish an explicitly stored "0" from an unset cvar only when the
        // caller needs a real fallback; callers use fallback for optional names.
        char buffer[32] = {};
        trap_Cvar_VariableStringBuffer(name, buffer, sizeof(buffer));
        if (!buffer[0]) return fallback;
    }
    return value;
}

std::string SafeText(const std::string& input, size_t limit = 160) {
    std::string out;
    out.reserve(input.size());
    for (unsigned char c : input) {
        if (c < 32 || c == 127 || c == '"' || c == '\\' || c == ';') out.push_back(' ');
        else out.push_back(static_cast<char>(c));
    }
    return discord::TruncateUtf8(out, limit);
}

std::string ModDirectory() {
    if (g_database && !g_database->path().empty()) {
        std::filesystem::path db(g_database->path());
        if (db.has_parent_path()) return db.parent_path().string();
    }
    std::string home = CvarString("fs_homepath");
    std::string game = CvarString("fs_game");
    if (home.empty()) return ".";
    if (game.empty()) game = "parazit";
    return (std::filesystem::path(home) / game).string();
}

void AppendJsonLine(const std::string& filename, const std::string& line) {
    perf::Scope timing(perf::EventLog);
    const std::filesystem::path dir(ModDirectory());
    const std::filesystem::path path = dir / filename;
    if (!EventLogSink(path.string(), line + "\n"))
        G_Printf("PARAZIT: could not write %s\n", filename.c_str());
}

void ReportEventLogFailures() {
    const auto failures = eventLog.takeFailures();
    if (failures) G_Printf("PARAZIT: %u event log writes failed\n", failures);
}

void AppendEventLine(const std::string& line) {
    perf::Scope timing(perf::EventLog);
    const auto path = std::filesystem::path(ModDirectory()) / "parazit-events.jsonl";
    if (!eventLog.append(path.string(), line + "\n"))
        G_Printf("PARAZIT: event log write failed\n");
}

std::string JsonString(const std::string& text) {
    return "\"" + discord::JsonEscape(text, 900) + "\"";
}

void Print(int slot, const std::string& text) {
    const std::string safe = SafeText(text, 220);
    if (!safe.empty()) trap_SendServerCommand(slot, va("print \"%s\n\"", safe.c_str()));
}

void PrintHeader(int slot, const char* text) {
    Print(slot, std::string("^3") + text);
}

discord::Service* Discord() {
    if (!discordService) discordService.reset(new discord::Service());
    return discordService.get();
}

bool ForwardDiscord(int bit, const std::string& kind, const std::string& actor, const std::string& detail) {
    const int mask = CvarInt("g_parazitDiscordEvents");
    if (!discord::EventEnabled(mask, bit)) return false;
    const std::string url = CvarString("g_parazitDiscordWebhook");
    if (!discord::ValidWebhookUrl(url)) return false;
    discord::Service* service = Discord();
    service->configure(CvarInt("g_parazitDiscordMaxRetries", 3),
                       CvarInt("g_parazitDiscordRateLimitMs", 1200), 4000);
    std::string message = CvarString("g_parazitDiscordPrefix");
    for (char& c : message) if (static_cast<unsigned char>(c) < 32) c = ' ';
    message = discord::TruncateUtf8(message, 80);
    if (!message.empty()) message += " ";
    message += discord::BuildEventMessage(kind, actor, detail);
    message = discord::TruncateUtf8(message, 1800);
    std::string threadName = CvarString("g_parazitDiscordThreadName");
    for (char& c : threadName) if (static_cast<unsigned char>(c) < 32) c = ' ';
    threadName = discord::TruncateUtf8(threadName, 100);
    uint64_t id = 0;
    if (!service->submit(url, message, &id, threadName)) {
        G_Printf("PARAZIT Discord: event queue rejected %s notification\n", kind.c_str());
        return false;
    }
    return true;
}

bool HumanClient(const gentity_t* ent) {
    if (!ent || !ent->client) return false;
    if (ent->r.svFlags & SVF_BOT) return false;
    if (ent->client->pers.connected != CON_CONNECTED) return false;
    const int team = ent->client->sess.sessionTeam;
    return team == TEAM_AXIS || team == TEAM_ALLIES;
}

int CurrentSeasonDays() {
    return std::clamp(CvarInt("g_parazitSeasonDays", 30), 1, 3650);
}

bool PersistentStatsEnabled() {
    return CvarInt("g_parazitPersistentStats") != 0 && g_database && g_database->isOpened();
}

int DayKey(int64_t now) { return static_cast<int>(now / 86400); }
int WeekKey(int64_t now) { return static_cast<int>((now / 86400 + 3) / 7); }

} // namespace

void emitEvent(const std::string& kind, const std::string& actor,
               const std::string& detail, int discordBit) {
    const bool logEnabled = CvarInt("g_parazitEventLog") != 0;
    const bool discordMaybe = discordBit > 0 && discord::EventEnabled(CvarInt("g_parazitDiscordEvents"), discordBit);
    if (!logEnabled && !discordMaybe) return;
    const bool nativeQueued = discordBit > 0 ? ForwardDiscord(discordBit, kind, actor, detail) : false;
    if (logEnabled) {
        const int64_t now = static_cast<int64_t>(std::time(nullptr));
        const std::string line = "{\"ts\":" + std::to_string(now) +
            ",\"kind\":" + JsonString(kind) +
            ",\"actor\":" + JsonString(actor) +
            ",\"detail\":" + JsonString(detail) +
            ",\"map\":" + JsonString(level.rawmapname ? level.rawmapname : "") +
            ",\"gametype\":" + std::to_string(g_gametype.integer) +
            ",\"levelTime\":" + std::to_string(level.time) +
            (nativeQueued ? ",\"nativeDiscord\":true" : "") + "}";
        AppendEventLine(line);
    }
}

void audit(const std::string& actor, const std::string& action,
           const std::string& target, const std::string& detail) {
    const int64_t now = static_cast<int64_t>(std::time(nullptr));
    if (CvarInt("g_parazitAuditLog") != 0) {
        const std::string line = "{\"ts\":" + std::to_string(now) +
            ",\"actor\":" + JsonString(actor) + ",\"action\":" + JsonString(action) +
            ",\"target\":" + JsonString(target) + ",\"detail\":" + JsonString(detail) + "}";
        AppendJsonLine("parazit-audit.jsonl", line);
    }
    if (g_database && g_database->isOpened()) {
        g_database->recordAdminAudit(actor.empty() ? "server" : actor, action, target, detail, now);
    }
    emitEvent("audit", actor, action + " " + target + " " + detail, discord::EventAudit);
}

void enableDestructibleObjects() {
    if (CvarInt("g_parazitDestructibles") == 0) return;
    int updated = 0;
    for (int i = 0; i < level.num_entities && i < MAX_GENTITIES; ++i) {
        gentity_t* ent = &g_entities[i];
        if (!ent->inuse || !ent->classname || !ent->die) continue;
        const bool prop = Q_stricmpn(ent->classname, "props_", 6) == 0 ||
                          Q_stricmpn(ent->classname, "prop_", 5) == 0;
        if (!prop && !ent->isProp) continue;
        if (ent->health <= 0) ent->health = 25;
        if (!ent->takedamage) ent->takedamage = qtrue;
        ++updated;
    }
    G_Printf("PARAZIT Destructibles: enabled damage for %d map objects\n", updated);
}

void onGameInit() {
    frameCount = 0;
    lastWeatherSent = -1;
    nextWeatherSend = 0;
    lastLmsAlive = -1;
    nextPerfWrite = 0;
    statisticsReadGates = {};
    eventLog.start();
    ReportEventLogFailures();
    startedAt = std::chrono::steady_clock::now();
    enableDestructibleObjects();
    const auto issues = validateConfiguration();
    for (const auto& issue : issues) G_Printf("PARAZIT Config warning: %s\n", issue.c_str());
    emitEvent("match_start", "server",
              "map=" + std::string(level.rawmapname ? level.rawmapname : "unknown") +
              " gametype=" + std::to_string(g_gametype.integer), discord::EventMatchStart);
}

void onGameShutdown() {
    eventLog.stop();
    ReportEventLogFailures();
    if (discordService) {
        discordService->stop();
        discordService.reset();
    }
}

void onFrame() {
    ++frameCount;
    ReportEventLogFailures();
    const int now = level.time;
    const int weather = parazit::roadmap::WeatherType(CvarInt("g_parazitWeather"));
    if ((weather != lastWeatherSent || now >= nextWeatherSend) && g_gametype.integer >= 0) {
        if (weather != lastWeatherSent || weather != 0) {
            trap_SendServerCommand(-1, va("parazitWeather %d", weather));
        }
        lastWeatherSent = weather;
        nextWeatherSend = now + 15000;
    }
    if (discordService) {
        for (const auto& result : discordService->poll()) {
            if (result.ok) {
                G_Printf("PARAZIT Discord: delivery ok id=%llu status=%d attempts=%d\n",
                         static_cast<unsigned long long>(result.id), result.httpStatus, result.attempts);
            } else {
                G_Printf("PARAZIT Discord: delivery failed id=%llu status=%d attempts=%d: %s\n",
                         static_cast<unsigned long long>(result.id), result.httpStatus,
                         result.attempts, result.diagnostic.c_str());
            }
        }
    }
    if (CvarInt("g_parazitPerfStats") != 0 && now >= nextPerfWrite) {
        nextPerfWrite = now + 60000;
        const auto metrics = ReadProcessMetrics();
        const std::string line = "{\"ts\":" + std::to_string(static_cast<int64_t>(std::time(nullptr))) +
            ",\"map\":" + JsonString(level.rawmapname ? level.rawmapname : "") +
            ",\"frames\":" + std::to_string(frameCount) +
            ",\"rssMb\":" + std::to_string(metrics.rssMb) +
            ",\"rssAvailable\":" + (metrics.rssAvailable ? "true" : "false") +
            ",\"peakRssMb\":" + std::to_string(metrics.peakRssMb) +
            ",\"peakRssAvailable\":" + (metrics.peakRssAvailable ? "true" : "false") +
            ",\"cpuPercent\":" + std::to_string(metrics.cpuPercent) +
            ",\"clients\":" + std::to_string(level.numConnectedClients) +
            ",\"entities\":" + std::to_string(level.num_entities) +
            ",\"cpuAvailable\":" + (metrics.cpuAvailable ? "true" : "false") +
            ",\"processUptime\":" + std::to_string(metrics.processUptimeSeconds) +
            ",\"frameMaxMs\":" + std::to_string(perf::Data().stages[perf::Frame].maxMs()) +
            ",\"frameGapMaxMs\":" + std::to_string(perf::Data().stages[perf::FrameGap].maxMs()) +
            ",\"frameOverBudget\":" + std::to_string(perf::Data().stages[perf::Frame].overBudget) +
            ",\"gameplayFrames\":" + std::to_string(perf::Data().gameplayFrame.samples) +
            ",\"frameGameplayAvgMs\":" + std::to_string(perf::Data().gameplayFrame.averageMs()) +
            ",\"frameGameplayP50Ms\":" + std::to_string(perf::Data().gameplayFrame.percentileMs(50)) +
            ",\"frameGameplayP95Ms\":" + std::to_string(perf::Data().gameplayFrame.percentileMs(95)) +
            ",\"frameGameplayP99Ms\":" + std::to_string(perf::Data().gameplayFrame.percentileMs(99)) +
            ",\"frameGameplayMaxMs\":" + std::to_string(perf::Data().gameplayFrame.maxMs()) + "}";
        AppendJsonLine("parazit-perf.jsonl", line);
    }
}

void onClientConnect(gentity_t* ent, bool bot) {
    if (bot || !ent || !ent->client) return;
    const int slot = ent - g_entities;
    if (slot >= 0 && slot < MAX_CLIENTS) statisticsReadGates[slot] = {};
    emitEvent("join", SafeText(ent->client->pers.netname), "connected", discord::EventJoin);
}

void onClientDisconnect(gentity_t* ent) {
    if (!ent || !ent->client) return;
    if (ent->r.svFlags & SVF_BOT) return;
    const int slot = ent - g_entities;
    if (slot >= 0 && slot < MAX_CLIENTS) statisticsReadGates[slot] = {};
    emitEvent("leave", SafeText(ent->client->pers.netname), "disconnected", discord::EventLeave);
}

void onClientSpawn(gentity_t* ent) {
    if (!ent || !ent->client || (ent->r.svFlags & SVF_BOT)) return;
    const int slot = ent - g_entities;
    if (slot < 0 || slot >= level.maxclients) return;
    const int weather = parazit::roadmap::WeatherType(CvarInt("g_parazitWeather"));
    trap_SendServerCommand(slot, va("parazitWeather %d", weather));
}

void onPlayerKilled(gentity_t* attacker, gentity_t* victim, int mod) {
    if (!victim || !victim->client) return;
    const bool victimHuman = HumanClient(victim);
    const bool attackerHuman = HumanClient(attacker);
    if (!victimHuman && !attackerHuman) return;
    const char* killerName = attacker && attacker->client ? attacker->client->pers.netname : "<world>";
    const char* victimName = victim->client->pers.netname;
    if (attacker && attacker->client && attacker != victim && !OnSameTeam(attacker, victim)) {
        emitEvent("kill", SafeText(killerName), SafeText(victimName) + " (" + std::to_string(mod) + ")",
                  discord::EventKill);
    }

    // Last Man Standing events (disabled by default; classic LMS behaviour is preserved when off).
    if (g_gametype.integer == GT_WOLF_LMS && CvarInt("g_parazitLMSAnnounce") != 0 &&
        cvars::gameState.ivalue == GS_PLAYING) {
        int alive = 0, total = 0, survivor = -1;
        for (int slot = 0; slot < level.maxclients; ++slot) {
            gentity_t* ent = &g_entities[slot];
            if (!ent->client || !ent->inuse) continue;
            const int team = ent->client->sess.sessionTeam;
            if (team != TEAM_AXIS && team != TEAM_ALLIES) continue;
            if (ent->client->pers.connected != CON_CONNECTED) continue;
            ++total;
            if (ent->client->ps.pm_type != PM_DEAD && ent->health > 0 &&
                !(ent->client->ps.pm_flags & PMF_LIMBO)) {
                ++alive;
                survivor = slot;
            }
        }
        if (alive == 1 && total >= 2 && (lastLmsAlive < 0 || lastLmsAlive > 1) && survivor >= 0) {
            gentity_t* winner = &g_entities[survivor];
            const char* name = winner->client->pers.netname;
            const int reward = std::clamp(CvarInt("g_parazitLMSRewardXP"), 0, 100);
            if (reward > 0) G_AddSkillPoints(winner, SK_BATTLE_SENSE, static_cast<float>(reward));
            AP(va("cp \"^3LAST MAN STANDING: ^7%s ^3(+%d XP)\n\" 2", SafeText(name, 32).c_str(), reward));
            audit("server", "lms_last_man", SafeText(name, 64), "reward=" + std::to_string(reward));
        }
        lastLmsAlive = alive;
    }

    // Optional configurable killstreak rewards.
    if (attacker && attacker->client && attacker != victim && !OnSameTeam(attacker, victim) &&
        cvars::gameState.ivalue == GS_PLAYING) {
        const int every = std::clamp(CvarInt("g_parazitKillstreakEvery", 5), 1, 100);
        const int configuredXp = std::clamp(CvarInt("g_parazitKillstreakXP"), 0, 100);
        const int streak = attacker->client->pers.killspreekills;
        const int reward = parazit::roadmap::KillstreakReward(streak, every, configuredXp);
        if (reward > 0) {
            G_AddSkillPoints(attacker, SK_BATTLE_SENSE, static_cast<float>(reward));
            const int slot = attacker - g_entities;
            if (slot >= 0 && slot < level.maxclients)
                trap_SendServerCommand(slot, va("xassist \"^3Killstreak %d! ^7(+%dXP)\"", streak, reward));
        }
        // Optional squad bonus for living teammates near the attacker.
        if (CvarInt("g_parazitSquadBonus") != 0) {
            const int radius = std::clamp(CvarInt("g_parazitSquadRadius", 512), 64, 4096);
            const int xp = std::clamp(CvarInt("g_parazitSquadXP", 2), 0, 100);
            if (xp > 0) {
                for (int slot = 0; slot < level.maxclients; ++slot) {
                    gentity_t* mate = &g_entities[slot];
                    if (mate == attacker || !mate->client || !mate->inuse) continue;
                    if (mate->client->pers.connected != CON_CONNECTED) continue;
                    if (mate->client->sess.sessionTeam != attacker->client->sess.sessionTeam) continue;
                    if (mate->client->ps.pm_type == PM_DEAD || mate->health <= 0 ||
                        (mate->client->ps.pm_flags & PMF_LIMBO)) continue;
                    const float dx = mate->r.currentOrigin[0] - attacker->r.currentOrigin[0];
                    const float dy = mate->r.currentOrigin[1] - attacker->r.currentOrigin[1];
                    const float dz = mate->r.currentOrigin[2] - attacker->r.currentOrigin[2];
                    const int distanceSquared = static_cast<int>(dx * dx + dy * dy + dz * dz);
                    if (!parazit::roadmap::SquadBonusEligible(distanceSquared, radius)) continue;
                    G_AddSkillPoints(mate, SK_BATTLE_SENSE, static_cast<float>(xp));
                    if (CvarInt("g_parazitNotifyAssist", 1) != 0)
                        trap_SendServerCommand(slot, va("xassist \"^3Squad Bonus! ^7(+%dXP)\"", xp));
                }
            }
        }
    }
}

void onChat(gentity_t* ent, const std::string& text) {
    if (!HumanClient(ent)) return;
    emitEvent("chat", SafeText(ent->client->pers.netname), SafeText(text, 240), discord::EventChat);
}

void onMatchFinished(int winningTeam) {
    const int64_t now = static_cast<int64_t>(std::time(nullptr));
    const char* map = level.rawmapname ? level.rawmapname : "";
    int players = 0;
    if (PersistentStatsEnabled() && (winningTeam == TEAM_AXIS || winningTeam == TEAM_ALLIES)) {
        const std::string season = parazit::roadmap::SeasonId(now, CurrentSeasonDays());
        const int kFactor = std::clamp(CvarInt("g_parazitEloK", 32), 1, 128);
        const bool ranked = CvarInt("g_parazitRanked") != 0;
        const bool clans = CvarInt("g_parazitClans") != 0;
        int elo[2][MAX_CLIENTS] = {};
        int playerCount[2] = {};
        int eloSum[2] = {};
        for (int slot = 0; slot < level.maxclients; ++slot) {
            const int user = authenticatedPlayerId(slot);
            if (!user) continue;
            const int team = level.clients[slot].sess.sessionTeam;
            if (team != TEAM_AXIS && team != TEAM_ALLIES) continue;
            int eloValue = 1000, matches = 0;
            g_database->readPlayerElo(user, eloValue, matches);
            elo[team][slot] = eloValue;
            eloSum[team] += eloValue;
            ++playerCount[team];
        }
        for (int slot = 0; slot < level.maxclients; ++slot) {
            const int user = authenticatedPlayerId(slot);
            if (!user) continue;
            const auto& client = level.clients[slot];
            const int team = client.sess.sessionTeam;
            if (team != TEAM_AXIS && team != TEAM_ALLIES) continue;
            ++players;
            const bool won = team == winningTeam;
            int kills = std::clamp(client.sess.kills, 0, 1000000000);
            int deaths = std::clamp(client.sess.deaths, 0, 1000000000);
            int xp = 0;
            for (const auto points : client.sess.skillpoints)
                xp += std::clamp(static_cast<int>(points * 100), 0, 100000000);
            g_database->recordSeasonMatch(user, season, won, kills, deaths, xp, now);
            if (ranked) {
                const int other = team == TEAM_AXIS ? TEAM_ALLIES : TEAM_AXIS;
                const int opponentAvg = playerCount[other] > 0 ? eloSum[other] / playerCount[other] : 1000;
                int newElo = elo[team][slot];
                g_database->updatePlayerElo(user, opponentAvg, won, kFactor, newElo);
            }
            if (clans) {
                const std::string clan = parazit::roadmap::ExtractClanTag(client.pers.netname);
                if (!clan.empty()) g_database->recordClanMatch(clan, won, kills, deaths);
            }
        }
    }
    emitEvent("match_end", "server",
              "map=" + std::string(map) + " winner=" + std::to_string(winningTeam) +
              " players=" + std::to_string(players), discord::EventMatchEnd);
}

bool onClientCommand(gentity_t* ent, const char* cmd) {
    if (!ent || !ent->client || !cmd) return false;
    const int slot = ent - g_entities;
    if (slot < 0 || slot >= level.maxclients || slot >= MAX_CLIENTS) return false;
    const bool persistent = PersistentStatsEnabled();
    const int user = authenticatedPlayerId(slot);
    // Read-only stats commands can query several tables and return multiple
    // reliable messages. Share one gate so alternating names cannot bypass it.
    const auto allowStatisticsRead = [&] {
        return statisticsReadGates[slot].allow(static_cast<uint32_t>(trap_Milliseconds()));
    };

    if (!Q_stricmp(cmd, "rate") || !Q_stricmp(cmd, "maprate") || !Q_stricmp(cmd, "maprating")) {
        if (CvarInt("g_parazitMapRating") == 0) return false;
        if (!persistent) { Print(slot, "^1Map rating requires persistent statistics."); return true; }
        if (!Q_stricmp(cmd, "rate") || !Q_stricmp(cmd, "maprate")) {
            if (trap_Argc() < 2) { Print(slot, "Usage: maprate <1-5> [map]"); return true; }
            char ratingArg[16] = {};
            trap_Argv(1, ratingArg, sizeof(ratingArg));
            const int rating = atoi(ratingArg);
            if (!parazit::roadmap::ValidMapRating(rating)) {
                Print(slot, "Rating must be an integer between 1 and 5.");
                return true;
            }
            if (!user) { Print(slot, "^1Authenticate before rating maps."); return true; }
            std::string map = level.rawmapname ? level.rawmapname : "";
            if (trap_Argc() >= 3) {
                char mapArg[64] = {};
                trap_Argv(2, mapArg, sizeof(mapArg));
                std::string candidate;
                for (size_t i = 0; mapArg[i] && candidate.size() < 48; ++i) {
                    const char c = mapArg[i];
                    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                        (c >= '0' && c <= '9') || c == '_' || c == '-') candidate.push_back(c);
                }
                if (candidate.empty()) { Print(slot, "Invalid map name."); return true; }
                map = candidate;
            }
            if (!g_database->rateMap(user, map, rating, static_cast<int64_t>(std::time(nullptr)))) {
                Print(slot, "^1Rating could not be saved.");
                return true;
            }
            double average = 0.0; int votes = 0;
            g_database->readMapRating(map, average, votes);
            Print(slot, va("^2Rated %s %.0f/5. Average %.2f (%d votes)", map.c_str(), (double)rating, average, votes));
            audit("player", "map_rate", map, "rating=" + std::to_string(rating));
            return true;
        }
        // maprating [map]
        if (!allowStatisticsRead()) return true;
        std::string map = level.rawmapname ? level.rawmapname : "";
        if (trap_Argc() >= 2) { char a[64] = {}; trap_Argv(1, a, sizeof(a)); if (a[0]) map = a; }
        double average = 0.0; int votes = 0;
        g_database->readMapRating(map, average, votes);
        if (votes > 0) Print(slot, va("^3Map rating %s: %.2f / 5 (%d votes)", map.c_str(), average, votes));
        else Print(slot, va("^3Map rating %s: no votes yet. Use: rate 1-5", map.c_str()));
        std::vector<MapRatingRow> rows;
        if (g_database->readTopRatedMaps(rows, 5)) {
            for (const auto& row : rows) Print(slot, va("  %-16s %.2f (%d)", row.map.c_str(), row.average, row.votes));
        }
        return true;
    }

    if (!Q_stricmp(cmd, "season") || !Q_stricmp(cmd, "seasonlb")) {
        if (!persistent) return false;
        if (!allowStatisticsRead()) return true;
        const std::string season = parazit::roadmap::SeasonId(static_cast<int64_t>(std::time(nullptr)), CurrentSeasonDays());
        if (!Q_stricmp(cmd, "season")) {
            if (!user) { Print(slot, "^1Authenticate to view season statistics."); return true; }
            SeasonPlayerRow row;
            g_database->readSeasonPlayer(user, season, row);
            PrintHeader(slot, va("^3Season %s (last %d days)", season.c_str(), CurrentSeasonDays()));
            Print(slot, va("Kills %lld  Deaths %lld  Wins %lld  XP %lld",
                (long long)row.kills, (long long)row.deaths, (long long)row.wins, (long long)row.xp));
            return true;
        }
        std::vector<SeasonPlayerRow> rows;
        g_database->readSeasonLeaderboard(season, rows, 10);
        PrintHeader(slot, va("^3Season %s leaderboard", season.c_str()));
        if (rows.empty()) Print(slot, "No seasonal results recorded yet.");
        for (size_t i = 0; i < rows.size(); ++i) {
            Print(slot, va("%d. %s  XP %lld  K %lld  D %lld  W %lld", int(i + 1),
                SafeText(rows[i].name, 28).c_str(), (long long)rows[i].xp, (long long)rows[i].kills,
                (long long)rows[i].deaths, (long long)rows[i].wins));
        }
        return true;
    }

    if (!Q_stricmp(cmd, "elo") || !Q_stricmp(cmd, "ranked")) {
        if (!persistent || CvarInt("g_parazitRanked") == 0) return false;
        if (!allowStatisticsRead()) return true;
        if (!Q_stricmp(cmd, "elo")) {
            if (!user) { Print(slot, "^1Authenticate to view ELO."); return true; }
            int elo = 1000, matches = 0;
            g_database->readPlayerElo(user, elo, matches);
            Print(slot, va("^3ELO %d  Rank: %s (tier %d)  Matches: %d", elo,
                parazit::roadmap::RankName(elo), parazit::roadmap::RankFromElo(elo), matches));
            return true;
        }
        std::vector<EloRow> rows;
        g_database->readEloLeaderboard(rows, 10);
        PrintHeader(slot, "^3Ranked ELO leaderboard");
        if (rows.empty()) Print(slot, "No ranked matches recorded yet.");
        for (size_t i = 0; i < rows.size(); ++i) {
            Print(slot, va("%d. %s  ELO %d  %s  (%d matches)", int(i + 1),
                SafeText(rows[i].name, 28).c_str(), rows[i].elo,
                parazit::roadmap::RankName(rows[i].elo), rows[i].matches));
        }
        return true;
    }

    if (!Q_stricmp(cmd, "clan")) {
        if (!persistent || CvarInt("g_parazitClans") == 0) return false;
        if (!allowStatisticsRead()) return true;
        if (trap_Argc() >= 2) {
            char tagArg[32] = {};
            trap_Argv(1, tagArg, sizeof(tagArg));
            const std::string tag = parazit::roadmap::ExtractClanTag(std::string("[") + tagArg + "]");
            ClanRow row;
            if (tag.empty() || !g_database->readClanStats(tag, row)) {
                Print(slot, "No statistics recorded for that clan tag.");
                return true;
            }
            Print(slot, va("^3Clan [%s]  Wins %lld  Losses %lld  Kills %lld  Deaths %lld",
                row.clan.c_str(), (long long)row.wins, (long long)row.losses,
                (long long)row.kills, (long long)row.deaths));
            return true;
        }
        std::vector<ClanRow> rows;
        g_database->readTopClans(rows, 10);
        PrintHeader(slot, "^3Clan leaderboard");
        if (rows.empty()) Print(slot, "No clan statistics recorded yet.");
        for (size_t i = 0; i < rows.size(); ++i) {
            Print(slot, va("%d. [%s]  W %lld  L %lld  K %lld  D %lld", int(i + 1),
                rows[i].clan.c_str(), (long long)rows[i].wins, (long long)rows[i].losses,
                (long long)rows[i].kills, (long long)rows[i].deaths));
        }
        return true;
    }

    if (!Q_stricmp(cmd, "mastery")) {
        if (!persistent) return false;
        if (!allowStatisticsRead()) return true;
        if (!user) { Print(slot, "^1Authenticate to view weapon mastery."); return true; }
        std::vector<WeaponStatRow> rows;
        if (!readLiveWeaponStats(slot, rows, 10)) {
            Print(slot, "^1Weapon statistics unavailable.");
            return true;
        }
        PrintHeader(slot, "^3Weapon mastery");
        if (rows.empty()) Print(slot, "No weapon statistics recorded yet.");
        for (const auto& row : rows) {
            const int level = parazit::roadmap::MasteryLevel(row.kills);
            Print(slot, va("%s  Kills %lld  HS %lld  Mastery %s (%d)",
                row.weapon.c_str(), (long long)row.kills, (long long)row.headshots,
                parazit::roadmap::MasteryTitle(level), level));
        }
        return true;
    }

    if (!Q_stricmp(cmd, "career")) {
        if (!persistent) return false;
        if (!allowStatisticsRead()) return true;
        if (!user) { Print(slot, "^1Authenticate to view your career profile."); return true; }
        PlayerTotals totals; PlayerRecords records; PlayerMeta meta; PlayerProgress progress;
        if (!readLivePlayerTotals(slot, totals) || !readLivePlayerRecords(slot, records)) {
            Print(slot, "^1Career statistics unavailable.");
            return true;
        }
        g_database->readPlayerMeta(user, meta);
        g_database->readPlayerProgress(user, static_cast<int64_t>(std::time(nullptr)), progress);
        int elo = 1000, matches = 0;
        g_database->readPlayerElo(user, elo, matches);
        std::vector<std::pair<std::string, int64_t>> achievements;
        g_database->readAchievements(user, achievements);
        PrintHeader(slot, "^3Career profile");
        Print(slot, va("Kills %lld  Deaths %lld  Headshots %lld  Assists %lld  Objectives %lld",
            (long long)totals.values[PlayerTotals::Kills], (long long)totals.values[PlayerTotals::Deaths],
            (long long)totals.values[PlayerTotals::Headshots], (long long)records.assists,
            (long long)totals.values[PlayerTotals::Objectives]));
        Print(slot, va("Best streak %d  Best match kills %d  Achievements %d  Prestige %d",
            records.bestKillstreak, records.bestMatchKills, int(achievements.size()), meta.prestige));
        Print(slot, va("Daily %lld  Weekly %lld  ELO %d (%s)  Season %s", (long long)progress.daily,
            (long long)progress.weekly, elo, parazit::roadmap::RankName(elo),
            parazit::roadmap::SeasonId(static_cast<int64_t>(std::time(nullptr)), CurrentSeasonDays()).c_str()));
        return true;
    }

    if (!Q_stricmp(cmd, "claim")) {
        if (!persistent) return false;
        const int dailyReward = std::clamp(CvarInt("g_parazitDailyReward"), 0, 100);
        const int weeklyReward = std::clamp(CvarInt("g_parazitWeeklyReward"), 0, 100);
        if (!dailyReward && !weeklyReward) return false;
        if (!user) { Print(slot, "^1Authenticate to claim challenge rewards."); return true; }
        if (trap_Argc() != 2) { Print(slot, "Usage: claim daily|weekly"); return true; }
        char which[16] = {};
        trap_Argv(1, which, sizeof(which));
        const bool daily = !Q_stricmp(which, "daily");
        const bool weekly = !Q_stricmp(which, "weekly");
        if (!daily && !weekly) { Print(slot, "Usage: claim daily|weekly"); return true; }
        const int64_t now = static_cast<int64_t>(std::time(nullptr));
        PlayerProgress progress;
        if (!g_database->readPlayerProgress(user, now, progress)) {
            Print(slot, "^1Challenge progress unavailable.");
            return true;
        }
        const int goal = (std::max)(1, CvarInt(daily ? "g_parazitDailyGoal" : "g_parazitWeeklyGoal", daily ? 10 : 40));
        const int64_t value = daily ? progress.daily : progress.weekly;
        if (value < goal) {
            Print(slot, va("Challenge not complete yet: %lld / %d", (long long)value, goal));
            return true;
        }
        const std::string period = daily ? "D" + std::to_string(DayKey(now)) : "W" + std::to_string(WeekKey(now));
        const std::string challenge = daily ? "daily" : "weekly";
        const bool claimed = g_database->claimChallenge(user, period, challenge, now);
        if (!claimed) { Print(slot, "Reward already claimed for this period."); return true; }
        const int reward = daily ? dailyReward : weeklyReward;
        if (reward > 0) G_AddSkillPoints(ent, SK_BATTLE_SENSE, static_cast<float>(reward));
        Print(slot, va("^2%s challenge reward claimed: +%d XP", daily ? "Daily" : "Weekly", reward));
        audit("player", "claim_challenge", challenge, "reward=" + std::to_string(reward));
        return true;
    }

    if (!Q_stricmp(cmd, "perf")) {
        const std::string report = buildPerfReport();
        PrintHeader(slot, "^3PARAZIT server performance");
        size_t start = 0;
        while (start < report.size()) {
            size_t end = report.find('\n', start);
            if (end == std::string::npos) end = report.size();
            Print(slot, report.substr(start, end - start));
            start = end + 1;
        }
        return true;
    }

    if (!Q_stricmp(cmd, "configcheck")) {
        const auto issues = validateConfiguration();
        if (issues.empty()) Print(slot, "^2Configuration check OK: no out-of-range PARAZIT settings.");
        else {
            PrintHeader(slot, "^1Configuration check found issues:");
            for (const auto& issue : issues) Print(slot, "  " + issue);
        }
        return true;
    }

    return false;
}

std::string buildPerfReport() {
    const auto metrics = ReadProcessMetrics();
    const int64_t uptimeGame = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::steady_clock::now() - startedAt).count();
    int humans = 0, bots = 0;
    for (int slot = 0; slot < level.maxclients; ++slot) {
        const gclient_t& c = level.clients[slot];
        if (c.pers.connected != CON_CONNECTED) continue;
        const bool bot = (g_entities[slot].r.svFlags & SVF_BOT) != 0;
        if (bot) { if (g_entities[slot].inuse) ++bots; continue; }
        if (c.sess.sessionTeam == TEAM_AXIS || c.sess.sessionTeam == TEAM_ALLIES) ++humans;
    }
    const double fps = uptimeGame > 0 ? double(frameCount) / double(uptimeGame) : 0.0;
    char buffer[1024];
    Com_sprintf(buffer, sizeof(buffer),
        "map=%s gametype=%d uptime=%llds frames=%d avg_game_fps=%.1f\n"
        "clients=%d humans=%d bots=%d entities=%d\n"
        "process_rss=%.2fMB process_cpu=%.1f%% process_uptime=%llus\n"
        "server_fps=%d sv_maxclients=%d",
        level.rawmapname ? level.rawmapname : "unknown", g_gametype.integer,
        (long long)uptimeGame, frameCount, fps,
        level.numConnectedClients, humans, bots, level.num_entities,
        metrics.rssMb, metrics.cpuPercent, (unsigned long long)metrics.processUptimeSeconds,
        (int)trap_Cvar_VariableIntegerValue("sv_fps"), level.maxclients);
    std::ostringstream report;
    report << buffer << "\nprocess_cpu_available=" << metrics.cpuAvailable
           << " process_uptime_available=" << metrics.uptimeAvailable
           << "\nprocess_rss_available=" << metrics.rssAvailable
           << " process_peak_rss_mb=" << metrics.peakRssMb
           << " process_peak_rss_available=" << metrics.peakRssAvailable;
    const auto& frames = perf::Data().stages[perf::Frame];
    const auto& gaps = perf::Data().stages[perf::FrameGap];
    report << "\nframe_samples=" << frames.samples << " frame_avg_ms=" << frames.averageMs()
           << " frame_max_ms=" << frames.maxMs() << " frame_recent_max_ms=" << frames.recentMaxMs()
           << " frame_over_budget=" << frames.overBudget
           << "\nframe_gap_max_ms=" << gaps.maxMs() << " frame_gap_recent_max_ms=" << gaps.recentMaxMs()
           << " frame_gap_hitches=" << gaps.overBudget;
    return report.str();
}

void printProfiler() {
    G_Printf("PARAZIT profiler: map lifetime, recent max over last 128 samples; ms\n");
    for (int i = 0; i < perf::StageCount; ++i) {
        const auto& stage = perf::Data().stages[i];
        G_Printf("%s count=%llu avg=%.3f max=%.3f recent_max=%.3f over_budget=%llu\n",
            perf::StageNames[i], (unsigned long long)stage.samples, stage.averageMs(),
            stage.maxMs(), stage.recentMaxMs(), (unsigned long long)stage.overBudget);
    }
}

void printNetworkDiagnostics() {
    G_Printf("PARAZIT network: game callback gaps and sampled ping, not UDP packet loss; enable g_parazitPerfStats 1\n");
    const auto& traffic = perf::Data().network;
    G_Printf("mod_payload_sampling=%s (since last enabled or map init; not wire bytes) peak_dispatch_interval_bytes=%llu\n",
        traffic.enabled ? "on" : "off", (unsigned long long)traffic.peakIntervalBytes);
    const char* names[] = {"direct_command", "broadcast_command_once", "configstring_write"};
    for (int kind = 0; kind < perf::NetworkKindCount; ++kind) {
        const auto& counter = traffic.counters[kind];
        G_Printf("%s calls=%llu payload_bytes=%llu max_payload_bytes=%llu\n", names[kind],
            (unsigned long long)counter.calls, (unsigned long long)counter.bytes,
            (unsigned long long)counter.maximum);
    }
    for (int i = 0; i < level.maxclients && i < (int)perf::Data().clients.size(); ++i) {
        if (level.clients[i].pers.connected != CON_CONNECTED ||
            (g_entities[i].r.svFlags & SVF_BOT)) continue;
        const auto& client = perf::Data().clients[i];
        G_Printf("slot=%d ping_samples=%llu ping_min=%d ping_avg=%.1f ping_max=%d ping_delta_avg=%.1f cmd_gaps=%llu gap_max_ms=%.1f gap_recent_max_ms=%.1f gaps_over_250ms=%llu\n",
            i, (unsigned long long)client.pingSamples, client.minPing,
            client.pingSamples ? double(client.pingTotal)/client.pingSamples : 0.0, client.maxPing,
            client.pingChanges ? double(client.pingDelta)/client.pingChanges : 0.0,
            (unsigned long long)client.gaps.samples, client.gaps.maxMs(), client.gaps.recentMaxMs(),
            (unsigned long long)client.gaps.overBudget);
    }
}

std::vector<std::string> validateConfiguration() {
    std::vector<std::string> issues;
    auto range = [&](const char* name, int low, int high) {
        const int value = trap_Cvar_VariableIntegerValue(name);
        if (value < low || value > high)
            issues.push_back(std::string(name) + "=" + std::to_string(value) +
                             " expected " + std::to_string(low) + ".." + std::to_string(high));
    };
    range("g_parazitAssistXP", 0, 50);
    range("g_parazitKillstreakXP", 0, 100);
    range("g_parazitKillstreakEvery", 1, 100);
    range("g_parazitSquadRadius", 64, 4096);
    range("g_parazitSquadXP", 0, 100);
    range("g_parazitWeather", 0, 2);
    range("g_parazitLMSRewardXP", 0, 100);
    range("g_parazitSeasonDays", 1, 3650);
    range("g_parazitEloK", 1, 128);
    range("g_parazitDailyReward", 0, 100);
    range("g_parazitWeeklyReward", 0, 100);
    range("g_parazitDiscordEvents", 0, discord::EventAll);
    range("g_parazitDiscordMaxRetries", 0, 10);
    range("g_parazitDiscordRateLimitMs", 250, 60000);
    range("sv_maxclients", 1, 64);
    for (const char* flag : {"g_parazitMapRating", "g_parazitRanked", "g_parazitClans",
                             "g_parazitPersistentStats", "g_parazitDestructibles",
                             "g_parazitSquadBonus", "g_parazitEventLog", "g_parazitAuditLog"}) {
        range(flag, 0, 1);
    }
    const std::string webhook = CvarString("g_parazitDiscordWebhook");
    if (!webhook.empty() && !discord::ValidWebhookUrl(webhook))
        issues.push_back("g_parazitDiscordWebhook is not a valid Discord or loopback URL");
    if (!issues.empty() && issues.back().empty()) issues.pop_back();
    return issues;
}

} // namespace roadmap
} // namespace parazit

