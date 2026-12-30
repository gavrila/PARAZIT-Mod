#pragma once
#include <array>
#include <cmath>
namespace parazit::dual {
struct Vec { float x{},y{},z{}; };
constexpr Vec operator+(Vec a,Vec b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
constexpr Vec operator*(Vec a,float s){return {a.x*s,a.y*s,a.z*s};}
struct Pose { Vec offset, angles; }; // in camera forward/right/up basis; angle pitch/yaw/roll
// Suggested starting offsets (engine units, not visually calibrated). Use a real local
// model to tune. No negative scale or reflected winding: both meshes remain right-handed.
struct ViewPair { Pose right,left; };
constexpr ViewPair initialPose(bool longWeapon) {
    return longWeapon ? ViewPair{{{3,8,-8},{0,-3,2}},{{3,-8,-8},{0,3,-2}}}
                      : ViewPair{{{2,7,-7},{0,-3,2}},{{2,-7,-7},{0,3,-2}}};
}
constexpr Vec position(Vec origin, const std::array<Vec,3>& axes, Pose p) {
    return origin+axes[0]*p.offset.x+axes[1]*p.offset.y+axes[2]*p.offset.z;
}
// Recoil is per hand, using that hand's accepted shot timestamp; purely visual.
inline Pose recoil(Pose p, float elapsedMs, float durationMs, float kick) {
    if(!std::isfinite(elapsedMs)||!std::isfinite(durationMs)||!std::isfinite(kick)||
       elapsedMs<0||durationMs<=0||elapsedMs>=durationMs) return p;
    const float t=1-elapsedMs/durationMs;
    p.offset.x-=kick*t*t;
    p.angles.x-=2*kick*t*t;
    return p;
}
}
