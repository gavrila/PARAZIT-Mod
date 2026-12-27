#include "parazit_ai_bridge.h"
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include "parazit_ai_http.h"
#include <memory>
namespace parazit { namespace assistant {
namespace { std::unique_ptr<ai::Queue> queue; }
bool StartBridge(const std::string& ollamaModel) {
    if(queue) return true;
    try {
        const std::string model=ollamaModel;
        queue=std::make_unique<ai::Queue>([model](const ai::Request& r,ai::Clock::time_point deadline,const std::atomic<bool>& cancel,std::string& text){
            if(ai::LocalCompletion(8089,r,deadline,cancel,text)) return true;
            // Optional loopback Ollama fallback for constrained selection only.
            if(!model.empty() && r.selectionOnly && ai::Clock::now()+std::chrono::milliseconds(250)<deadline)
                return ai::LocalOllamaCompletion(11434,model,r,deadline,cancel,text);
            return false;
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
std::vector<Reply> PollBridge(){
    std::vector<Reply> replies;
    if(!queue)return replies;
    for(auto& r:queue->poll()) replies.push_back({r.id,r.recipient.map,r.recipient.connection,r.recipient.slot,ai::CanDeliver(r,r.recipient),std::move(r.text)});
    return replies;
}
} }
#else
namespace parazit { namespace assistant {
bool StartBridge(const std::string&){return false;} void StopBridge(){}
std::uint64_t SubmitSelection(std::uint64_t,int,std::uint64_t,const std::string&){return 0;}
std::vector<Reply> PollBridge(){return {};}
} }
#endif
