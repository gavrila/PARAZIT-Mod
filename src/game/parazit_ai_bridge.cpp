#include "parazit_ai_bridge.h"
#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include "parazit_ai_http.h"
#include <memory>
namespace parazit { namespace assistant {
namespace { std::unique_ptr<ai::Queue> queue; }
bool StartBridge() {
    if(queue) return true;
    try { queue=std::make_unique<ai::Queue>([](const ai::Request& r,ai::Clock::time_point deadline,const std::atomic<bool>& cancel,std::string& text){return ai::LocalCompletion(8089,r,deadline,cancel,text);}); }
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
bool StartBridge(){return false;} void StopBridge(){}
std::uint64_t SubmitSelection(std::uint64_t,int,std::uint64_t,const std::string&){return 0;}
std::vector<Reply> PollBridge(){return {};}
} }
#endif
