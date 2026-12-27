#ifndef PARAZIT_AI_ASSISTANT_H
#define PARAZIT_AI_ASSISTANT_H
// Game-thread-only service; the worker never receives game pointers.
namespace parazit { namespace assistant {
void Init(); void Shutdown(); void Frame(); void ResetClient(int slot);
bool HandleChat(int slot, const char* text);
} }
#endif
