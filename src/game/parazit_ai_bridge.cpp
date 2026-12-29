#include "parazit_ai_bridge.h"
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include "parazit_ai_http.h"
#include <memory>
namespace parazit { namespace assistant {
namespace { std::unique_ptr<ai::Queue> queue; }
bool StartBridge(const std::string& ollamaModel, int llamaPort) {
    if(queue) return true;
    try {
        const std::string model=ollamaModel;
        if(llamaPort<1024||llamaPort>65535)llamaPort=8089;
        queue=std::make_unique<ai::Queue>([model,llamaPort](const ai::Request& r,ai::Clock::time_point deadline,const std::atomic<bool>& cancel,std::string& text){
            const bool canOllama=!model.empty()&&ai::Clock::now()+std::chrono::milliseconds(250)<deadline;
            const bool canLlama=ai::Clock::now()+std::chrono::milliseconds(250)<deadline;
            if(r.selectionOnly){
                if(ai::LocalCompletion(llamaPort,r,deadline,cancel,text)) return true;
                return canOllama&&ai::Clock::now()+std::chrono::milliseconds(250)<deadline&&
                    ai::LocalOllamaCompletion(11434,model,r,deadline,cancel,text);
            }
            // Free-form hybrid routing: Ollama is the primary conversational engine,
            // llama.cpp (OpenAI-compatible endpoint) is the local alternative.
            // Backend detection is automatic: a failed/404 format falls through.
            if(canOllama&&ai::LocalOllamaCompletion(11434,model,r,deadline,cancel,text)) return true;
            return canLlama&&ai::Clock::now()+std::chrono::milliseconds(250)<deadline&&
                ai::LocalCompletion(llamaPort,r,deadline,cancel,text);
        });
    }
    catch(...) {return false;}
    return true;
}
void StopBridge(){queue.reset();}
std::uint64_t SubmitSelection(std::uint64_t map,int slot,std::uint64_t connection,const std::string& prompt){
    if(!queue)return 0;
    ai::Request r; r.recipient={map,slot,connection}; r.priority=ai::Priority::PlayerQuestion; r.prompt=prompt; r.maxTokens=4; r.selectionOnly=true; std::uint64_t id=0;
    return queue->submit(std::move(r),id)==ai::Admission::Accepted?id:0;
}
std::uint64_t SubmitGeneral(std::uint64_t map,int slot,std::uint64_t connection,const std::string& prompt){
    if(!queue||prompt.empty()||prompt.size()>ai::PromptLimit)return 0;
    ai::Request r; r.recipient={map,slot,connection}; r.priority=ai::Priority::PlayerQuestion; r.prompt=prompt; r.maxTokens=32; r.ttl=std::chrono::milliseconds(25000); r.selectionOnly=false; std::uint64_t id=0;
    return queue->submit(std::move(r),id)==ai::Admission::Accepted?id:0;
}
std::uint64_t SubmitAmbient(std::uint64_t map,int slot,std::uint64_t tag,const std::string& prompt){
    if(!queue||prompt.empty()||prompt.size()>ai::PromptLimit)return 0;
    // Ambient bot chat is low priority: a short TTL lets an in-flight ambient
    // inference abort quickly when a player question is waiting in the queue.
    ai::Request r; r.recipient={map,slot,tag}; r.priority=ai::Priority::Ambient; r.prompt=prompt; r.maxTokens=16; r.ttl=std::chrono::milliseconds(10000); r.selectionOnly=false; std::uint64_t id=0;
    return queue->submit(std::move(r),id)==ai::Admission::Accepted?id:0;
}
std::vector<Reply> PollBridge(){
    std::vector<Reply> replies;
    if(!queue)return replies;
    for(auto& r:queue->poll()) replies.push_back({r.id,r.recipient.map,r.recipient.connection,r.recipient.slot,ai::CanDeliver(r,r.recipient),r.selectionOnly,std::move(r.text)});
    return replies;
}
bool BridgeBusy(){return queue&&queue->Busy();}
std::size_t BridgeDepth(){return queue?queue->Depth():0;}

} }
#else
namespace parazit { namespace assistant {
bool StartBridge(const std::string&, int){return false;} void StopBridge(){}
std::uint64_t SubmitSelection(std::uint64_t,int,std::uint64_t,const std::string&){return 0;}
std::uint64_t SubmitGeneral(std::uint64_t,int,std::uint64_t,const std::string&){return 0;}
std::uint64_t SubmitAmbient(std::uint64_t,int,std::uint64_t,const std::string&){return 0;}
std::vector<Reply> PollBridge(){return {};}
bool BridgeBusy(){return false;}
std::size_t BridgeDepth(){return 0;}
} }
#endif
