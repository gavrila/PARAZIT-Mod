#ifndef PARAZIT_AI_HUD_H
#define PARAZIT_AI_HUD_H
#include <cstdio>
#include <string_view>
namespace parazit { namespace assistant {
enum class Availability { Off, Help, Online };
inline Availability ParseAvailability(std::string_view s) { return s=="2" ? Availability::Online : s=="1" ? Availability::Help : Availability::Off; }
constexpr const char* AvailabilityKey="parazit_aiAssistant";
constexpr const char* HudInfoKey="parazit_aiHud";
constexpr int HudMaxDurationSeconds=86400;
constexpr int HudMaxFadeMs=60000;
constexpr int HudMinScaleMilli=500;
constexpr int HudMaxScaleMilli=1500;
constexpr int HudDefaultScaleMilli=700;
struct HudInfo {
    bool enabled=false;
    int durationSeconds=0;
    int fadeMs=0;
    int startTime=-1;
    int scaleMilli=HudDefaultScaleMilli;
};
inline int ClampHudDuration(int seconds){return seconds<0?0:seconds>HudMaxDurationSeconds?HudMaxDurationSeconds:seconds;}
inline int ClampHudFade(int ms){return ms<0?0:ms>HudMaxFadeMs?HudMaxFadeMs:ms;}
inline int ClampHudScaleMilli(int milli){return milli<HudMinScaleMilli?HudMinScaleMilli:milli>HudMaxScaleMilli?HudMaxScaleMilli:milli;}
inline bool ParseHudInfo(const char* text,HudInfo& out){
    int enabled=0,duration=0,fade=0,start=-1,scale=HudDefaultScaleMilli;
    if(!text||std::sscanf(text,"%d %d %d %d %d",&enabled,&duration,&fade,&start,&scale)!=5)return false;
    out.enabled=enabled!=0;
    out.durationSeconds=ClampHudDuration(duration);
    out.fadeMs=ClampHudFade(fade);
    out.startTime=start;
    out.scaleMilli=ClampHudScaleMilli(scale);
    return true;
}
inline float HudVisibilityAlpha(const HudInfo& info,int serverTimeMs){
    if(!info.enabled||info.startTime<0)return 0.f;
    if(info.durationSeconds==0)return 1.f;
    const long long durationMs=static_cast<long long>(info.durationSeconds)*1000;
    long long elapsed=static_cast<long long>(serverTimeMs)-info.startTime;
    if(elapsed<0)elapsed=0;
    if(elapsed>=durationMs)return 0.f;
    if(info.fadeMs<=0)return 1.f;
    const int fade=info.fadeMs>durationMs?static_cast<int>(durationMs):info.fadeMs;
    const long long fadeStart=durationMs-fade;
    if(elapsed<=fadeStart)return 1.f;
    return static_cast<float>(durationMs-elapsed)/static_cast<float>(fade);
}
constexpr float PanelHeight=62.f, PanelWidth=154.f;
inline bool PanelFits(float y) { return y>=0.f && y+PanelHeight<=330.f; }
} }
#endif
