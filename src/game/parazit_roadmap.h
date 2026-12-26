#ifndef GAME_PARAZIT_ROADMAP_H
#define GAME_PARAZIT_ROADMAP_H

#include <string>
#include <vector>

struct gentity_s;
typedef struct gentity_s gentity_t;

namespace parazit {
namespace roadmap {

void onGameInit();
void onGameShutdown();
void onFrame();
void onMatchFinished(int winningTeam);
void onClientConnect(gentity_t* ent, bool bot);
void onClientDisconnect(gentity_t* ent);
void onClientSpawn(gentity_t* ent);
void onPlayerKilled(gentity_t* attacker, gentity_t* victim, int mod);
void onChat(gentity_t* ent, const std::string& text);
bool onClientCommand(gentity_t* ent, const char* cmd);
void enableDestructibleObjects();

// Structured event/audit export and optional Discord webhook queue.
void emitEvent(const std::string& kind, const std::string& actor,
               const std::string& detail, int discordBit);
void audit(const std::string& actor, const std::string& action,
           const std::string& target, const std::string& detail);

std::string buildPerfReport();
void printProfiler();
void printNetworkDiagnostics();
std::vector<std::string> validateConfiguration();

} // namespace roadmap
} // namespace parazit

#endif // GAME_PARAZIT_ROADMAP_H
