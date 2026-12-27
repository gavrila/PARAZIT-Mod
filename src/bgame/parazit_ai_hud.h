#ifndef PARAZIT_AI_HUD_H
#define PARAZIT_AI_HUD_H
#include <string_view>
namespace parazit { namespace assistant {
enum class Availability { Off, Help, Online };
inline Availability ParseAvailability(std::string_view s) { return s=="2" ? Availability::Online : s=="1" ? Availability::Help : Availability::Off; }
constexpr const char* AvailabilityKey="parazit_aiAssistant";
constexpr float PanelHeight=62.f, PanelWidth=154.f;
inline bool PanelFits(float y) { return y>=0.f && y+PanelHeight<=330.f; }
} }
#endif
