#pragma once

// Shared PARAZIT-Mod 4.2.0 "Dual Weapons" integration helpers.
//
// Logical variants reuse existing ET wire weapon IDs (MP40, Thompson, Sten,
// Kar98, Carbine) and never extend MAX_WEAPONS. The complete predicted dual
// state is stored in four replicated playerState stats entries (12..15), so
// client prediction and authoritative server pmove replay the same state.

#include <bgame/bg_public.h>
#include <bgame/parazit_dual_rules.h>

namespace parazit::dual {

constexpr int MaxVariantId = 5;
constexpr int FireSequenceBits = 14;
constexpr uint32_t FireSequenceMask = (1u << FireSequenceBits) - 1u;

inline Variant variantFromId(int id) {
    if (id < 1 || id > MaxVariantId) return Variant::None;
    return static_cast<Variant>(id);
}

inline int variantId(Variant v) {
    return static_cast<int>(v);
}

inline bool isVariantId(int id) {
    return id >= 1 && id <= MaxVariantId;
}

// Wire weapon ID kept in playerState.weapon / weapons bitmask.
inline weapon_t baseWeapon(Variant v) {
    switch (v) {
        case Variant::MP40: return WP_MP40;
        case Variant::Thompson: return WP_THOMPSON;
        case Variant::Sten: return WP_STEN;
        case Variant::Kar98Grenade: return WP_KAR98;
        case Variant::CarbineGrenade: return WP_CARBINE;
        default: return WP_NONE;
    }
}

// Existing stock weapon whose ammo table, view model and fire routine feed
// the dual variant. SMGs feed from themselves; rifle grenades use the stock
// launcher ammo/fire definitions while remaining a pair of rifles.
inline weapon_t feedWeapon(Variant v) {
    switch (v) {
        case Variant::MP40: return WP_MP40;
        case Variant::Thompson: return WP_THOMPSON;
        case Variant::Sten: return WP_STEN;
        case Variant::Kar98Grenade: return WP_GPG40;
        case Variant::CarbineGrenade: return WP_M7;
        default: return WP_NONE;
    }
}

inline bool isLauncherVariant(Variant v) {
    return launcher(v);
}

inline bool isTeamAllowed(Variant v, int team) {
    switch (v) {
        case Variant::MP40:
        case Variant::Kar98Grenade:
            return team == TEAM_AXIS;
        case Variant::Thompson:
        case Variant::CarbineGrenade:
            return team == TEAM_ALLIES;
        case Variant::Sten:
            return team == TEAM_AXIS || team == TEAM_ALLIES;
        default:
            return false;
    }
}

// CVAR teamMode: 0 keeps the variant's stock team, 1 Axis only, 2 Allies only,
// 3 both living teams (Sten-style for every enabled variant).
inline bool teamAllowedWithMode(Variant v, int team, int teamMode) {
    if (v == Variant::None || (team != TEAM_AXIS && team != TEAM_ALLIES)) return false;
    switch (dclamp(teamMode, 0, 3)) {
        case 1: return team == TEAM_AXIS;
        case 2: return team == TEAM_ALLIES;
        case 3: return true;
        default: return isTeamAllowed(v, team);
    }
}

inline const char *displayName(Variant v) {
    switch (v) {
        case Variant::MP40: return "Dual MP40";
        case Variant::Thompson: return "Dual Thompson";
        case Variant::Sten: return "Dual Sten";
        case Variant::Kar98Grenade: return "Dual Kar98 Rifle Grenade";
        case Variant::CarbineGrenade: return "Dual Carbine Rifle Grenade";
        default: return "";
    }
}

inline const char *shortName(Variant v) {
    switch (v) {
        case Variant::MP40: return "DUAL MP40";
        case Variant::Thompson: return "DUAL THOMPSON";
        case Variant::Sten: return "DUAL STEN";
        case Variant::Kar98Grenade: return "DUAL KAR98 GRENADE";
        case Variant::CarbineGrenade: return "DUAL CARBINE GRENADE";
        default: return "";
    }
}

inline Policy makePolicy(bool enabled, int typesMask, bool allClasses, int fireMode,
                         int classMask = 31, int teamMode = 0) {
    Policy p{};
    p.enabled = enabled;
    p.enabledVariants = static_cast<uint8_t>(typesMask & 31);
    p.allClasses = allClasses;
    switch (fireMode) {
        case 1: p.mode = Mode::Simultaneous; break;
        case 2: p.mode = Mode::Independent; break;
        default: p.mode = Mode::Alternate; break;
    }
    p.classMask = static_cast<uint8_t>(classMask & 31);
    p.teamMode = static_cast<uint8_t>(dclamp(teamMode, 0, 3));
    return p;
}

// Normal class primary list, matching Limbo selection. Sten keeps the
// existing SBW_ENGI engineer/medic unlock and Cover Ops access.
inline bool stockClassAllows(Variant v, int team, int playerClass, bool engiSten) {
    if (team != TEAM_AXIS && team != TEAM_ALLIES) return false;
    if (playerClass < PC_SOLDIER || playerClass > PC_COVERTOPS) return false;
    bg_playerclass_t *info = BG_GetPlayerClassInfo(team, playerClass);
    if (!info) return false;
    const weapon_t base = baseWeapon(v);
    if (base == WP_NONE) return false;
    if (v == Variant::Sten) {
        if (BG_ClassHasWeapon(info, WP_STEN)) return true;
        return engiSten && (playerClass == PC_ENGINEER || playerClass == PC_MEDIC);
    }
    return BG_ClassHasWeapon(info, base);
}

inline bool variantAllowed(const Policy &policy, Variant v, int team, int playerClass,
                           bool engiSten, bool restrictionAllows) {
    if (playerClass < PC_SOLDIER || playerClass > PC_COVERTOPS) return false;
    if (!(policy.classMask & (1u << static_cast<unsigned>(playerClass)))) return false;
    return allowed(policy, v, teamAllowedWithMode(v, team, policy.teamMode),
                   stockClassAllows(v, team, playerClass, engiSten), restrictionAllows);
}

inline Variant variantForBaseWeapon(int weapon) {
    switch (weapon) {
        case WP_MP40: return Variant::MP40;
        case WP_THOMPSON: return Variant::Thompson;
        case WP_STEN: return Variant::Sten;
        case WP_KAR98: return Variant::Kar98Grenade;
        case WP_CARBINE: return Variant::CarbineGrenade;
        default: return Variant::None;
    }
}

inline Variant variantForIdAndWeapon(int id, int weapon) {
    const Variant v = variantFromId(id);
    if (v == Variant::None) return Variant::None;
    return baseWeapon(v) == weapon ? v : Variant::None;
}

// Audited replicated representation (all four stats are transmitted in
// ET 2.60 playerState snapshots; MAX_STATS is 16):
//   stats[STAT_PARAZIT_DUAL]        variant(3) reloading(1) nextHand(1)
//                                   primaryHeld(1) secondaryHeld(1)
//                                   clipR(7) clipL(7) reserve(10)
//   stats[STAT_PARAZIT_DUAL_TIMERS] low16(nextShotR) | low16(nextShotL)
//   stats[STAT_PARAZIT_DUAL_TIMERS2] low16(reloadEnds) | low16(nextAlternate)
//   stats[STAT_PARAZIT_DUAL_SEQ]    firing sequence
// Timers are stored as the low 16 bits of the absolute command time. Active
// timers are always < 32 s in the future (shot interval/reload), so signed
// 16-bit modular comparison is unambiguous and wraps safely. Expired timers
// are packed as (now - 1) so no sentinel collides with a live timer.
inline uint16_t packTimer16(int64_t due, int64_t now) {
    if (due <= now) return static_cast<uint16_t>(static_cast<uint32_t>(now - 1) & 0xFFFFu);
    int64_t delta = due - now;
    if (delta > 32767) delta = 32767;
    return static_cast<uint16_t>(static_cast<uint32_t>(now + delta) & 0xFFFFu);
}

inline int64_t unpackTimer16(uint16_t stored, int64_t now) {
    int32_t diff = static_cast<int32_t>(
        static_cast<uint16_t>(stored - static_cast<uint16_t>(now & 0xFFFF)));
    if (diff >= 32768) diff -= 65536;
    return now + diff;
}

inline uint32_t packStateWord(const State &s, Variant v) {
    uint32_t w = 0;
    const int clipR = s.clip[0] < 0 ? 0 : (s.clip[0] > 127 ? 127 : s.clip[0]);
    const int clipL = s.clip[1] < 0 ? 0 : (s.clip[1] > 127 ? 127 : s.clip[1]);
    const int res = s.reserve < 0 ? 0 : (s.reserve > 1023 ? 1023 : s.reserve);
    w |= static_cast<uint32_t>(variantId(v) & 7);
    w |= (s.reloading ? 1u : 0u) << 3;
    w |= (s.nextHand == Left ? 1u : 0u) << 4;
    w |= (s.primaryHeld ? 1u : 0u) << 5;
    w |= (s.secondaryHeld ? 1u : 0u) << 6;
    w |= static_cast<uint32_t>(clipR) << 7;
    w |= static_cast<uint32_t>(clipL) << 14;
    w |= static_cast<uint32_t>(res) << 21;
    return w;
}

inline Variant unpackStateWord(uint32_t w, State &s) {
    const Variant v = variantFromId(static_cast<int>(w & 7u));
    s.reloading = ((w >> 3) & 1u) != 0;
    s.nextHand = ((w >> 4) & 1u) ? Left : Right;
    s.primaryHeld = ((w >> 5) & 1u) != 0;
    s.secondaryHeld = ((w >> 6) & 1u) != 0;
    s.clip[0] = static_cast<int>((w >> 7) & 0x7Fu);
    s.clip[1] = static_cast<int>((w >> 14) & 0x7Fu);
    s.reserve = static_cast<int>((w >> 21) & 0x3FFu);
    return v;
}

inline void writeStateToStats(const State &s, Variant v, int64_t now, int stats[MAX_STATS]) {
    stats[STAT_PARAZIT_DUAL] = static_cast<int>(packStateWord(s, v));
    const uint16_t shotR = packTimer16(s.nextShot[0], now);
    const uint16_t shotL = packTimer16(s.nextShot[1], now);
    stats[STAT_PARAZIT_DUAL_TIMERS] = static_cast<int>(uint32_t(shotR) | (uint32_t(shotL) << 16));
    const uint16_t reloadEnds = packTimer16(s.reloading ? s.reloadEnds : now - 1, now);
    const uint16_t alternate = packTimer16(s.nextAlternate, now);
    stats[STAT_PARAZIT_DUAL_TIMERS2] = static_cast<int>(uint32_t(reloadEnds) | (uint32_t(alternate) << 16));
    stats[STAT_PARAZIT_DUAL_SEQ] = static_cast<int>(s.sequence);
}

inline void clearStats(int stats[MAX_STATS]) {
    stats[STAT_PARAZIT_DUAL] = 0;
    stats[STAT_PARAZIT_DUAL_TIMERS] = 0;
    stats[STAT_PARAZIT_DUAL_TIMERS2] = 0;
    stats[STAT_PARAZIT_DUAL_SEQ] = 0;
}

// Returns false when the stats do not describe an active dual loadout for
// `weapon`. Header word is validated before timers are expanded.
inline bool readStateFromStats(const int stats[MAX_STATS], int weapon, int64_t now,
                               Variant &v, State &s, bool *reloadingOut = nullptr) {
    const uint32_t w = static_cast<uint32_t>(stats[STAT_PARAZIT_DUAL]);
    State decoded{};
    const Variant dv = unpackStateWord(w, decoded);
    if (dv == Variant::None || baseWeapon(dv) != weapon || !isVariantId(variantId(dv))) {
        if (reloadingOut) *reloadingOut = false;
        return false;
    }
    const uint32_t t1 = static_cast<uint32_t>(stats[STAT_PARAZIT_DUAL_TIMERS]);
    const uint32_t t2 = static_cast<uint32_t>(stats[STAT_PARAZIT_DUAL_TIMERS2]);
    decoded.nextShot[0] = unpackTimer16(static_cast<uint16_t>(t1 & 0xFFFFu), now);
    decoded.nextShot[1] = unpackTimer16(static_cast<uint16_t>((t1 >> 16) & 0xFFFFu), now);
    decoded.reloadEnds = decoded.reloading
        ? unpackTimer16(static_cast<uint16_t>(t2 & 0xFFFFu), now)
        : now - 1;
    decoded.nextAlternate = unpackTimer16(static_cast<uint16_t>((t2 >> 16) & 0xFFFFu), now);
    decoded.sequence = static_cast<uint32_t>(stats[STAT_PARAZIT_DUAL_SEQ]);
    v = dv;
    s = decoded;
    if (reloadingOut) *reloadingOut = decoded.reloading;
    return true;
}

// Fire event payload (16-bit safe for stock eventParms):
// low 2 bits = fired hand mask, upper 14 bits = sequence.
inline int packFireEvent(uint32_t sequence, uint8_t mask) {
    return static_cast<int>(((sequence & FireSequenceMask) << 2) | (mask & Both));
}

inline void unpackFireEvent(int parm, uint16_t &sequence14, uint8_t &mask) {
    sequence14 = static_cast<uint16_t>((static_cast<uint32_t>(parm) >> 2) & FireSequenceMask);
    mask = static_cast<uint8_t>(parm & Both);
}

// Bounded out-of-order tolerant tracker for a 14-bit wrap-around sequence.
struct SmallTracker {
    uint16_t last{};
    uint8_t seen{};
    bool initialized{};

    void reset() { last = 0; seen = 0; initialized = false; }

    uint8_t accept(uint16_t seq, uint8_t mask) {
        mask &= Both;
        if (!mask) return 0;
        if (!initialized) {
            initialized = true;
            last = seq & static_cast<uint16_t>(FireSequenceMask);
            seen = 0;
        } else {
            const uint16_t masked = seq & static_cast<uint16_t>(FireSequenceMask);
            const int32_t delta = static_cast<int32_t>(
                static_cast<uint16_t>(masked - last));
            const int32_t signedDelta = delta >= 8192 ? delta - 16384 : delta;
            if (signedDelta != 0) {
                if (signedDelta < 0) return 0; // older event after a newer sequence
                last = masked;
                seen = 0;
            }
        }
        const uint8_t fresh = static_cast<uint8_t>(mask & ~seen);
        seen = static_cast<uint8_t>(seen | fresh);
        return fresh;
    }
};

// Stock launcher limits (ammo table + existing skill reserve cap) define the
// dual profile. Never invents balance values for the core.
// ammoPercent (10..200) scales the shared reserve capacity and the total
// starting ammunition; reloadPercent (25..300) scales the reload duration.
// Both are mirrored to prediction so client and server step the same profile.
inline Profile profileFor(Variant v, int *skill, int ammoPercent = 100, int reloadPercent = 100) {
    Profile p{};
    const weapon_t feed = feedWeapon(v);
    if (feed == WP_NONE) return p;
    const ammotable_t *a = GetAmmoTableData(feed);
    if (!a) return p;
    const int ammoPct = dclamp(ammoPercent, 10, 200);
    const int reloadPct = dclamp(reloadPercent, 25, 300);
    p.clipCapacity = a->maxclip;
    const int baseReserve = skill ? BG_MaxAmmoForWeapon(feed, skill) : a->maxammo;
    p.reserveCapacity = dclamp((baseReserve * ammoPct) / 100, 0, 1023);
    p.shotIntervalMs = a->nextShotTime;
    p.reloadMs = dmax(50, (a->reloadTime * reloadPct) / 100);
    p.semiAutomatic = launcher(v);
    if (!valid(p)) {
        p.clipCapacity = 1;
        p.reserveCapacity = 1;
        p.shotIntervalMs = 400;
        p.reloadMs = 1000;
        p.semiAutomatic = true;
    }
    return p;
}

// Total stock spawn ammunition for the feed weapon, redistributed into the
// two clips/shared reserve by the core's fromAmmo() transfer (never creates
// extra ammunition beyond the configured ammoPercent scaling).
inline State spawnState(Variant v, int *skill, int ammoPercent = 100, int reloadPercent = 100) {
    const Profile p = profileFor(v, skill, ammoPercent, reloadPercent);
    const weapon_t feed = feedWeapon(v);
    if (!valid(p) || feed == WP_NONE) return State{};
    const ammotable_t *a = GetAmmoTableData(feed);
    const int stockTotal = a->defaultStartingClip + a->defaultStartingAmmo;
    const int total = dmax(1, (stockTotal * dclamp(ammoPercent, 10, 200)) / 100);
    return fromAmmo(p, total, 0);
}

inline void syncStockAmmo(playerState_t *ps, Variant v, const State &s) {
    if (!ps) return;
    const weapon_t feed = feedWeapon(v);
    if (feed == WP_NONE) return;
    const weapon_t ammoSlot = BG_FindAmmoForWeapon(feed);
    const weapon_t clipSlot = BG_FindClipForWeapon(feed);
    if (ammoSlot != WP_NONE) ps->ammo[ammoSlot] = s.reserve;
    if (clipSlot != WP_NONE) ps->ammoclip[clipSlot] = s.clip[0];
}

// Absorb stock ammo added between pmove frames (ammo packs, magazines).
inline void absorbStockReserve(playerState_t *ps, Variant v, State &s, Profile p) {
    if (!ps) return;
    const weapon_t feed = feedWeapon(v);
    if (feed == WP_NONE) return;
    const weapon_t ammoSlot = BG_FindAmmoForWeapon(feed);
    if (ammoSlot == WP_NONE) return;
    int reserve = ps->ammo[ammoSlot];
    if (reserve < 0) reserve = 0;
    if (reserve > p.reserveCapacity) reserve = p.reserveCapacity;
    s.reserve = reserve;
}

// Build a dual state from whatever stock ammo arrays currently hold (used on
// pickup / re-activation). Total ammunition is preserved.
inline State stateFromStockAmmo(const playerState_t *ps, Variant v, int *skill,
                                int ammoPercent = 100, int reloadPercent = 100) {
    State out{};
    const weapon_t feed = feedWeapon(v);
    if (!ps || feed == WP_NONE) return out;
    const Profile p = profileFor(v, skill, ammoPercent, reloadPercent);
    if (!valid(p)) return out;
    const weapon_t ammoSlot = BG_FindAmmoForWeapon(feed);
    const weapon_t clipSlot = BG_FindClipForWeapon(feed);
    int total = 0;
    if (clipSlot != WP_NONE) total += ps->ammoclip[clipSlot];
    if (ammoSlot != WP_NONE) total += ps->ammo[ammoSlot];
    if (total < 0) total = 0;
    return fromAmmo(p, total, 0);
}

// Fold the second hand clip into stock arrays before drop/transfer so no
// ammunition is lost or duplicated.
inline void foldToStock(playerState_t *ps, Variant v, const State &s) {
    if (!ps) return;
    const weapon_t feed = feedWeapon(v);
    if (feed == WP_NONE) return;
    const weapon_t ammoSlot = BG_FindAmmoForWeapon(feed);
    const weapon_t clipSlot = BG_FindClipForWeapon(feed);
    if (ammoSlot != WP_NONE) ps->ammo[ammoSlot] = s.reserve;
    if (clipSlot != WP_NONE) ps->ammoclip[clipSlot] = s.clip[0] + s.clip[1];
}

} // namespace parazit::dual
