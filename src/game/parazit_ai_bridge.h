#ifndef PARAZIT_AI_BRIDGE_H
#define PARAZIT_AI_BRIDGE_H
#include <cstdint>
#include <string>
#include <vector>
namespace parazit { namespace assistant {
struct Reply { std::uint64_t id, map, connection; int slot; bool ok; bool selectionOnly; std::string choice; };
// Native-only, no engine callbacks on worker. Lifecycle called on game thread.
bool StartBridge(const std::string& ollamaModel = std::string(), int llamaPort = 8089);
void StopBridge();
std::uint64_t SubmitSelection(std::uint64_t map,int slot,std::uint64_t connection,const std::string& prompt);
std::uint64_t SubmitGeneral(std::uint64_t map,int slot,std::uint64_t connection,const std::string& prompt);
std::uint64_t SubmitAmbient(std::uint64_t map,int slot,std::uint64_t tag,const std::string& prompt);
std::vector<Reply> PollBridge();
bool BridgeBusy();
std::size_t BridgeDepth();
} }
#endif
