#pragma once
#include <array>
#include <cstdint>

namespace parazit::dual {
inline int dmax(int a,int b){return a>b?a:b;}
inline int dmin(int a,int b){return a<b?a:b;}
inline int dclamp(int v,int lo,int hi){return v<lo?lo:(v>hi?hi:v);}
inline int64_t dmin64(int64_t a,int64_t b){return a<b?a:b;}
enum class Variant : uint8_t { None, MP40, Thompson, Sten, Kar98Grenade, CarbineGrenade };
enum class Mode : uint8_t { Alternate, Simultaneous, Independent };
enum Hand : uint8_t { Right = 1, Left = 2 };
constexpr uint8_t Both = Right | Left;
constexpr uint8_t variantBit(Variant v) {
    auto n = static_cast<unsigned>(v);
    return n >= 1 && n <= 5 ? uint8_t(1u << (n - 1)) : 0;
}
constexpr bool launcher(Variant v) { return v == Variant::Kar98Grenade || v == Variant::CarbineGrenade; }
struct Policy {
    bool enabled{};
    uint8_t enabledVariants{31};
    bool allClasses{};
    Mode mode{Mode::Alternate};
    // 4.2.0 CVAR audit: bitmask of allowed player classes (bit 0 = Soldier ..
    // bit 4 = Covert Ops) and team mode: 0 variant stock team, 1 Axis only,
    // 2 Allies only, 3 both teams.
    uint8_t classMask{31};
    uint8_t teamMode{};
};
// stockAllowed must come from the current mod's authoritative team/class/weapon rules.
inline bool allowed(Policy p, Variant v, bool teamAllowed, bool stockAllowed, bool restrictionAllows) {
    return p.enabled && (p.enabledVariants & variantBit(v)) && teamAllowed &&
           (p.allClasses || stockAllowed) && restrictionAllows;
}
// Capacities and timing must come from the audited game weapon definitions, not this kit.
struct Profile {
    int clipCapacity;
    int reserveCapacity; // total pool for both hands
    int shotIntervalMs;
    int reloadMs;
    bool semiAutomatic;
};
inline bool valid(Profile p) {
    return p.clipCapacity > 0 && p.clipCapacity <= 32767 &&
           p.reserveCapacity >= 0 && p.reserveCapacity <= 32767 &&
           p.shotIntervalMs > 0 && p.reloadMs > 0;
}
struct State {
    std::array<int,2> clip{};
    int reserve{};
    std::array<int64_t,2> nextShot{};
    int64_t reloadEnds{}, nextAlternate{};
    bool reloading{};
    bool primaryHeld{}, secondaryHeld{};
    uint8_t nextHand{Right};
    uint32_t sequence{};
};
struct Input {
    bool primary{}, secondary{}, reload{}, canFire{true}, canReload{true};
};
struct Event {
    uint8_t fired{}, dry{};
    bool reloadBegan{}, reloadCompleted{};
    uint32_t sequence{};
};
inline int total(const State& s) { return s.clip[0]+s.clip[1]+s.reserve; }
inline bool invariant(const State& s, Profile p) {
    return valid(p) && s.clip[0]>=0 && s.clip[1]>=0 && s.clip[0]<=p.clipCapacity &&
        s.clip[1]<=p.clipCapacity && s.reserve>=0 && s.reserve<=p.reserveCapacity &&
        (s.nextHand==Right || s.nextHand==Left);
}
// Transfer the old loadout's actual ammunition; do not manufacture a fresh pool.
inline State fromAmmo(Profile p, int loaded, int reserve) {
    State s{};
    if (!valid(p)) return s;
    loaded=dmax(0,loaded);
    reserve=dmax(0,reserve);
    s.clip[0]=dmin(p.clipCapacity,loaded);
    s.clip[1]=dmin(p.clipCapacity,loaded-s.clip[0]);
    const int64_t remaining=int64_t(reserve)+loaded-s.clip[0]-s.clip[1];
    s.reserve=int(dmin64(int64_t(p.reserveCapacity),remaining));
    return s;
}
inline int addReserve(State& s, Profile p, int ammo) {
    if (!invariant(s,p) || ammo<=0) return 0;
    const int added=dmin(ammo,p.reserveCapacity-s.reserve);
    s.reserve+=added;
    return added;
}
inline void cancelReload(State& s) { s.reloading=false; s.reloadEnds=0; }
// Call on each predicted/authoritative usercmd with that command's simulation time.
// Rewind by restoring the entire State; never use wall clock time.
// This function owns consumption exclusively; dispatch stock weapon effects/damage
// only for its fired mask, not a second run through the stock ammo-consumption path.
inline Event step(State& s, Profile p, Mode mode, Input in, int64_t now) {
    Event e{};
    e.sequence=s.sequence;
    if (!invariant(s,p) || now<0 || now>INT64_MAX-INT32_MAX) return e;
    const bool pe=in.primary && !s.primaryHeld, se=in.secondary && !s.secondaryHeld;
    s.primaryHeld=in.primary; s.secondaryHeld=in.secondary;
    if (!in.canReload) cancelReload(s);
    if (s.reloading) {
        if (now<s.reloadEnds) return e;
        // Fill in alternating order so a small reserve doesn't always favor right hand.
        const unsigned first=s.nextHand==Right?0u:1u;
        while (s.reserve && (s.clip[0]<p.clipCapacity || s.clip[1]<p.clipCapacity)) {
            for (unsigned j=0;j<2 && s.reserve;++j) {
                unsigned i=(first+j)%2;
                if(s.clip[i]<p.clipCapacity) { ++s.clip[i]; --s.reserve; }
            }
        }
        cancelReload(s); e.reloadCompleted=true;
    }
    if (in.reload && in.canReload && s.reserve>0 &&
        (s.clip[0]<p.clipCapacity || s.clip[1]<p.clipCapacity) &&
        now>=s.nextShot[0] && now>=s.nextShot[1]) {
        s.reloading=true; s.reloadEnds=now+p.reloadMs; e.reloadBegan=true; return e;
    }
    if (!in.canFire) return e;
    const bool primary=p.semiAutomatic?pe:in.primary;
    const bool secondary=p.semiAutomatic?se:in.secondary;
    auto ready=[&](unsigned i){return s.clip[i]>0 && now>=s.nextShot[i];};
    auto shot=[&](unsigned i, bool edge) {
        const auto h=uint8_t(1u<<i);
        if (ready(i)) { --s.clip[i]; s.nextShot[i]=now+p.shotIntervalMs; e.fired|=h; }
        else if (edge && s.clip[i]==0) e.dry|=h;
    };
    switch(mode) {
        case Mode::Alternate:
            if (primary && now>=s.nextAlternate) {
                unsigned i=s.nextHand==Right?0u:1u;
                if (!ready(i) && ready(1-i)) i=1-i;
                shot(i,pe);
                if(e.fired) { s.nextHand=i==0?Left:Right; s.nextAlternate=now+dmax(1,p.shotIntervalMs/2); }
            }
            break;
        case Mode::Simultaneous:
            // No shots from an empty/unready hand; other hand may still fire.
            if(primary) { shot(0,pe); shot(1,pe); }
            break;
        case Mode::Independent:
            if(primary) shot(0,pe);
            if(secondary) shot(1,se);
            break;
        default: break;
    }
    if(e.fired) e.sequence=++s.sequence;
    return e;
}
// A shot is identified by (player/life-generation, sequence, hand).
// Use separate trackers for first-person and world presentations.
struct VisualTracker {
    uint32_t last{};
    uint8_t seen{};
    bool initialized{};
    uint8_t accept(uint32_t seq, uint8_t mask) {
        mask &= Both;
        if(!mask) return 0;
        if(!initialized || (uint32_t(seq-last)!=0 && uint32_t(seq-last)<0x80000000u)) {
            initialized=true; last=seq; seen=0;
        } else if(seq!=last) return 0;
        const auto fresh=uint8_t(mask & ~seen);
        seen|=fresh;
        return fresh;
    }
};
}
