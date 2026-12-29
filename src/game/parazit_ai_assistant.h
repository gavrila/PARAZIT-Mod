#ifndef PARAZIT_AI_ASSISTANT_H
#define PARAZIT_AI_ASSISTANT_H
// Game-thread-only service; the worker never receives game pointers.
#include <string>
#include <vector>
namespace parazit { namespace assistant {
struct BotReply { int slot = -1; std::string text; };
void Init(); void Shutdown(); void Frame(); void ResetClient(int slot);
bool HandleChat(int slot, const char* text);
bool PlayerRecentlyActive(int windowMs);
bool SubmitBotChat(int slot, const std::string& prompt);
std::vector<BotReply> PollBotChat();
} }
#endif
