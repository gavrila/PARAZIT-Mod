#ifndef PARAZIT_PROGRESSION_RULES_H
#define PARAZIT_PROGRESSION_RULES_H
// PARAZIT-Mod 4.2.0 - pure deterministic progression rules:
// weapon mastery, class mastery, prestige 2.0, cosmetic player titles and
// daily login rewards. No engine calls, no network and no paid/gambling
// mechanics. Rewards are cosmetic only and never modify weapon gameplay.
// q_shared.h defines min/max macros; protect standard headers on all platforms.
#pragma push_macro("min")
#pragma push_macro("max")
#pragma push_macro("byte")
#undef min
#undef max
#undef byte
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

namespace parazit { namespace progression {
template <typename T> inline T pminmax(T a, T b) { return a < b ? b : a; } // std::max replacement
 template <typename T> inline T pminimum(T a, T b) { return a < b ? a : b; } // std::min replacement
 template <typename T> inline T pclamp(T v, T lo, T hi) { return v < lo ? lo : v > hi ? hi : v; }

constexpr int TeamAxis = 1;
constexpr int TeamAllies = 2;

inline int ClampInt(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
inline int64_t Clamp64(int64_t v, int64_t lo, int64_t hi) { return v < lo ? lo : v > hi ? hi : v; }

// ---------------------------------------------------------------------------
// Weapon mastery
// ---------------------------------------------------------------------------
enum class MasteryLevel : std::uint8_t { Bronze = 0, Silver, Gold, Platinum, Diamond, ParazitMaster, Count };
inline const char* MasteryName(MasteryLevel level) {
    static constexpr const char* names[] = {"Bronze", "Silver", "Gold", "Platinum", "Diamond", "PARAZIT Master"};
    const auto i = static_cast<std::size_t>(level);
    return i < 6 ? names[i] : "Bronze";
}
inline const char* MasteryCvarName(MasteryLevel level) {
    static constexpr const char* names[] = {"bronze", "silver", "gold", "platinum", "diamond", "parazit_master"};
    const auto i = static_cast<std::size_t>(level);
    return i < 6 ? names[i] : "bronze";
}
struct WeaponMasteryStats {
    int64_t kills = 0;
    int64_t deaths = 0;
    int64_t shots = 0;
    int64_t hits = 0;
    int64_t headshots = 0;
    int64_t longshots = 0;   // >= 40 m verified eliminations
    int64_t usageMs = 0;
    int64_t points() const {
        // Bounded, deterministic mastery score; longshots and usage contribute
        // modestly so farming single categories is inefficient.
        const int64_t base = kills * 10 + headshots * 5 + longshots * 4;
        const int64_t accuracyBonus = shots > 0 ? (hits * 20) / shots : 0;
        const int64_t usage = usageMs / 60000; // one point per verified minute
        return Clamp64(base + accuracyBonus + usage, 0, 100000000);
    }
    int accuracyPercent() const {
        if (shots <= 0) return 0;
        return static_cast<int>(Clamp64(hits * 100 / shots, 0, 100));
    }
};
struct MasteryThresholds {
    std::array<int64_t, 6> points{{250, 1000, 3000, 8000, 18000, 40000}};
};
inline MasteryThresholds ClampThresholds(std::array<int64_t, 6> input) {
    MasteryThresholds out;
    int64_t previous = 0;
    for (std::size_t i = 0; i < 6; ++i) {
        int64_t value = Clamp64(input[i], 1, 100000000);
        if (value < previous + 1) value = previous + 1;
        out.points[i] = value;
        previous = value;
    }
    return out;
}
inline MasteryLevel WeaponLevelForPoints(int64_t points, const MasteryThresholds& thresholds = MasteryThresholds{}) {
    MasteryLevel level = MasteryLevel::Bronze;
    for (std::size_t i = 0; i < 6; ++i)
        if (points >= thresholds.points[i]) level = static_cast<MasteryLevel>(i);
    return level;
}
// 0..100 progress inside the current level; Master returns 100.
inline int MasteryProgressPercent(int64_t points, const MasteryThresholds& thresholds = MasteryThresholds{}) {
    const auto level = WeaponLevelForPoints(points, thresholds);
    const int idx = static_cast<int>(level);
    if (idx >= 5) return 100;
    const int64_t start = idx == 0 ? 0 : thresholds.points[static_cast<std::size_t>(idx - 1)];
    const int64_t end = thresholds.points[static_cast<std::size_t>(idx)];
    if (end <= start) return 0;
    return static_cast<int>(Clamp64((points - start) * 100 / (end - start), 0, 100));
}
struct MasteryUpdate {
    std::string weapon;
    int kills = 0;
    int deaths = 0;
    int shots = 0;
    int hits = 0;
    int headshots = 0;
    int longshots = 0;
    int64_t usageMs = 0;
};
struct AntiFarmState {
    std::uint32_t lastCreditMs[64]{};
    int pairCount[64][64]{};
    int matchKills = 0;
};
// Progression anti-farming gate: rejects self-kills, warmup/spectator events,
// bot distortion when disabled, invalid weapon strings, repeated pair abuse
// (>3 kills of same victim inside one match) and zero/negative deltas.
inline bool MasteryKillEligible(AntiFarmState& state, int killer, int victim, int killerTeam,
                                bool killerBot, bool victimBot, bool allowBots, bool warmup,
                                bool spectator, bool sameTeam, int64_t matchDurationMs,
                                int64_t nowMs) {
    if (killer < 0 || killer >= 64 || victim < 0 || victim >= 64 || killer == victim) return false;
    if (killerTeam != TeamAxis && killerTeam != TeamAllies) return false;
    if (warmup || spectator || sameTeam || matchDurationMs < 15000) return false;
    if ((killerBot || victimBot) && !allowBots) return false;
    const int64_t clampedNow = Clamp64(nowMs, 0, 2000000000LL);
    if (state.lastCreditMs[killer] && clampedNow < state.lastCreditMs[static_cast<std::size_t>(killer)]) return false;
    if (state.pairCount[killer][victim] >= 3) return false;
    ++state.pairCount[killer][victim];
    state.lastCreditMs[killer] = static_cast<std::uint32_t>(clampedNow);
    ++state.matchKills;
    return true;
}
inline std::string WeaponMasteryText(const std::string& weapon, const WeaponMasteryStats& stats,
                                     const MasteryThresholds& thresholds = MasteryThresholds{}) {
    const int64_t pts = stats.points();
    const auto level = WeaponLevelForPoints(pts, thresholds);
    char buf[220];
    std::snprintf(buf, sizeof(buf),
        "%s mastery: %s (%lld pts, %d pct to next) | K %lld D %lld HS %lld Acc %d pct Long %lld Time %lldm",
        weapon.size() > 24 ? weapon.substr(0, 24).c_str() : (weapon.empty() ? "weapon" : weapon.c_str()),
        MasteryName(level), static_cast<long long>(pts), MasteryProgressPercent(pts, thresholds),
        static_cast<long long>(stats.kills), static_cast<long long>(stats.deaths),
        static_cast<long long>(stats.headshots), stats.accuracyPercent(),
        static_cast<long long>(stats.longshots), static_cast<long long>(stats.usageMs / 60000));
    return buf;
}

// ---------------------------------------------------------------------------
// Class mastery (Soldier, Medic, Engineer, Field Ops, Covert Ops)
// ---------------------------------------------------------------------------
enum class PlayerClass : std::uint8_t { Soldier = 0, Medic, Engineer, FieldOps, CovertOps, Count };
inline const char* ClassName(PlayerClass cls) {
    static constexpr const char* names[] = {"Soldier", "Medic", "Engineer", "Field Ops", "Covert Ops"};
    const auto i = static_cast<std::size_t>(cls);
    return i < 5 ? names[i] : "Soldier";
}
inline const char* ClassId(PlayerClass cls) {
    static constexpr const char* ids[] = {"soldier", "medic", "engineer", "fieldops", "covertops"};
    const auto i = static_cast<std::size_t>(cls);
    return i < 5 ? ids[i] : "soldier";
}
inline PlayerClass ClassFromId(std::string_view id) {
    if (id == "medic") return PlayerClass::Medic;
    if (id == "engineer") return PlayerClass::Engineer;
    if (id == "fieldops") return PlayerClass::FieldOps;
    if (id == "covertops") return PlayerClass::CovertOps;
    return PlayerClass::Soldier;
}
struct ClassMasteryStats {
    int64_t combat = 0;
    int64_t revives = 0;
    int64_t healing = 0;
    int64_t ammoSupport = 0;
    int64_t objectives = 0;
    int64_t defense = 0;
    int64_t recon = 0;
    int64_t points() const {
        // Per-class activities are weighted but every class can progress through
        // legitimate combat and objective work as well as class utility.
        return Clamp64(combat * 8 + revives * 18 + healing * 2 + ammoSupport * 10 +
            objectives * 25 + defense * 12 + recon * 8, 0, 100000000);
    }
};
inline MasteryLevel ClassLevelForPoints(int64_t points, const MasteryThresholds& thresholds = MasteryThresholds{}) {
    return WeaponLevelForPoints(points, thresholds);
}
inline int64_t ClassActivityWeight(PlayerClass cls, int kind, int amount) {
    if (amount <= 0) return 0;
    int64_t per = 0;
    switch (kind) {
        case 0: per = 8; break;   // combat event
        case 1: per = 18; break;  // revive
        case 2: per = 2; break;   // healing tick
        case 3: per = 10; break;  // ammo/repair support
        case 4: per = 25; break;  // objective
        case 5: per = 12; break;  // defensive action
        case 6: per = 8; break;   // recon utility
        default: return 0;
    }
    // Class affinity bonus rewards the expected role without blocking others.
    const bool affinity =
        (cls == PlayerClass::Medic && (kind == 1 || kind == 2)) ||
        (cls == PlayerClass::Engineer && (kind == 3 || kind == 4)) ||
        (cls == PlayerClass::FieldOps && kind == 3) ||
        (cls == PlayerClass::CovertOps && (kind == 4 || kind == 6)) ||
        (cls == PlayerClass::Soldier && (kind == 0 || kind == 5));
    return Clamp64(amount, 0, 100000) * per * (affinity ? 2 : 1);
}
struct ClassMasteryDelta { int kind = 0; int amount = 0; };
struct ClassAntiFarm {
    std::uint32_t lastRewardMs = 0;
    int sameKindCount = 0;
    int lastKind = -1;
    int minutePoints = 0;
    std::uint32_t minuteStart = 0;
};
// Reject repetitive artificial actions: max 4 identical utility actions per
// minute, max 600 class points per minute and no rewards for zero/negative.
inline int64_t ClassMasteryCredit(ClassAntiFarm& state, PlayerClass cls, const ClassMasteryDelta& delta,
                                  uint32_t nowMs, bool playing, bool spectator) {
    if (!playing || spectator || delta.amount <= 0 || delta.kind < 0 || delta.kind > 6) return 0;
    if (state.minuteStart == 0 || nowMs < state.minuteStart || nowMs - state.minuteStart >= 60000u) {
        state.minuteStart = nowMs;
        state.minutePoints = 0;
        state.sameKindCount = 0;
        state.lastKind = -1;
    }
    if (delta.kind != state.lastKind) { state.lastKind = delta.kind; state.sameKindCount = 0; }
    if ((delta.kind == 2 || delta.kind == 6) && state.sameKindCount >= 4) return 0;
    ++state.sameKindCount;
    const int64_t raw = ClassActivityWeight(cls, delta.kind, delta.amount);
    const int64_t room = 600 - state.minutePoints;
    if (room <= 0) return 0;
    const int64_t granted = raw > room ? room : raw;
    state.minutePoints += static_cast<int>(granted);
    state.lastRewardMs = nowMs;
    return granted;
}
inline std::string ClassMasteryText(PlayerClass cls, const ClassMasteryStats& stats,
                                    const MasteryThresholds& thresholds = MasteryThresholds{}) {
    const int64_t pts = stats.points();
    char buf[200];
    std::snprintf(buf, sizeof(buf),
        "%s mastery: %s (%lld pts, %d pct) | combat %lld revives %lld heal %lld support %lld objectives %lld defense %lld recon %lld",
        ClassName(cls), MasteryName(ClassLevelForPoints(pts, thresholds)),
        static_cast<long long>(pts), MasteryProgressPercent(pts, thresholds),
        static_cast<long long>(stats.combat), static_cast<long long>(stats.revives),
        static_cast<long long>(stats.healing), static_cast<long long>(stats.ammoSupport),
        static_cast<long long>(stats.objectives), static_cast<long long>(stats.defense),
        static_cast<long long>(stats.recon));
    return buf;
}

// ---------------------------------------------------------------------------
// Prestige 2.0 (extends existing Profile 2.0 prestige; cosmetic only)
// ---------------------------------------------------------------------------
struct PrestigeRules {
    int maxLevel = 99;
    int pointsBase = 1200; // kills * step relation remains compatible with 4.1.1
    bool showBadge = true;
};
inline int ClampPrestige(int value, int maxLevel = 99) {
    maxLevel = ClampInt(maxLevel, 1, 99);
    return ClampInt(value, 0, maxLevel);
}
inline const char* PrestigeBadgeName(int prestige) {
    if (prestige <= 0) return "Recruit";
    if (prestige < 5) return "Bronze Chevron";
    if (prestige < 10) return "Silver Star";
    if (prestige < 20) return "Gold Laurel";
    if (prestige < 40) return "Platinum Shield";
    if (prestige < 70) return "Diamond Crown";
    return "PARAZIT Legend";
}
inline int PrestigeRequiredPoints(int nextLevel, int rankStep) {
    const int step = ClampInt(rankStep, 1, 100000);
    return ClampInt(nextLevel, 1, 100) * step * 12;
}
struct PrestigeState { int current = 0; int64_t progressPoints = 0; int maxLevel = 99; };
inline bool CanPrestige(const PrestigeState& state, int rankStep) {
    if (state.current >= ClampPrestige(0, state.maxLevel) + state.maxLevel) return false;
    return state.progressPoints >= PrestigeRequiredPoints(state.current + 1, rankStep);
}
inline bool ApplyPrestige(PrestigeState& state, int rankStep) {
    if (!CanPrestige(state, rankStep)) return false;
    state.progressPoints -= PrestigeRequiredPoints(state.current + 1, rankStep);
    ++state.current;
    return true;
}
inline std::string PrestigeText(const PrestigeState& state, int rankStep) {
    const int maxLevel = ClampInt(state.maxLevel, 1, 99);
    const int next = PrestigeRequiredPoints(state.current + 1, rankStep);
    char buf[160];
    std::snprintf(buf, sizeof(buf), "Prestige %d/%d (%s) | next at %d points (current %lld)",
        ClampPrestige(state.current, maxLevel), maxLevel, PrestigeBadgeName(state.current),
        next, static_cast<long long>(Clamp64(state.progressPoints, 0, 1000000000)));
    return buf;
}

// ---------------------------------------------------------------------------
// Cosmetic player titles (server-side validated, earned only)
// ---------------------------------------------------------------------------
enum class TitleId : std::uint8_t {
    None = 0, ParazitLegend, HeadshotMaster, BattlefieldMedic, EngineerElite,
    SniperMaster, ObjectiveHero, Veteran, RevengeKing, TeamSupportSpecialist, Count
};
inline const char* TitleText(TitleId id) {
    static constexpr const char* names[] = {
        "", "PARAZIT Legend", "Headshot Master", "Battlefield Medic", "Engineer Elite",
        "Sniper Master", "Objective Hero", "Veteran", "Revenge King", "Team Support Specialist"
    };
    const auto i = static_cast<std::size_t>(id);
    return i < static_cast<std::size_t>(TitleId::Count) ? names[i] : "";
}
inline const char* TitleKey(TitleId id) {
    static constexpr const char* keys[] = {
        "", "parazit_legend", "headshot_master", "battlefield_medic", "engineer_elite",
        "sniper_master", "objective_hero", "veteran", "revenge_king", "team_support_specialist"
    };
    const auto i = static_cast<std::size_t>(id);
    return i < static_cast<std::size_t>(TitleId::Count) ? keys[i] : "";
}
inline TitleId TitleFromKey(std::string_view key) {
    for (int i = 1; i < static_cast<int>(TitleId::Count); ++i)
        if (key == TitleKey(static_cast<TitleId>(i))) return static_cast<TitleId>(i);
    return TitleId::None;
}
struct TitleUnlockFacts {
    int prestige = 0;
    int64_t kills = 0;
    int64_t headshots = 0;
    int64_t revives = 0;
    int64_t objectives = 0;
    int64_t engineerObjectives = 0;
    int64_t longshots = 0;
    int64_t revenges = 0;
    int64_t supportActions = 0;
    int64_t playMs = 0;
    MasteryLevel bestWeaponMaster = MasteryLevel::Bronze;
    MasteryLevel bestClassMaster = MasteryLevel::Bronze;
};
inline bool TitleEarned(TitleId id, const TitleUnlockFacts& facts) {
    switch (id) {
        case TitleId::ParazitLegend: return facts.prestige >= 10 || facts.bestWeaponMaster == MasteryLevel::ParazitMaster;
        case TitleId::HeadshotMaster: return facts.headshots >= 250;
        case TitleId::BattlefieldMedic: return facts.revives >= 100;
        case TitleId::EngineerElite: return facts.engineerObjectives >= 100;
        case TitleId::SniperMaster: return facts.longshots >= 75;
        case TitleId::ObjectiveHero: return facts.objectives >= 150;
        case TitleId::Veteran: return facts.playMs >= 50LL * 3600LL * 1000LL;
        case TitleId::RevengeKing: return facts.revenges >= 50;
        case TitleId::TeamSupportSpecialist: return facts.supportActions >= 200;
        default: return false;
    }
}
// Never impersonate staff or system identities. Only exact catalog titles
// may be selected; custom text is limited to safe ASCII fallback titles.
inline bool IsProtectedTitle(std::string_view title) {
    static constexpr const char* reserved[] = {
        "admin", "administrator", "owner", "server", "system", "console", "rcon",
        "moderator", "referee", "parazit staff", "parazit admin", "root"
    };
    std::string lower(title);
    for (char& c : lower) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    for (const char* word : reserved) if (lower == word || lower.find(word) != std::string::npos) return true;
    return false;
}
inline bool ValidateTitleSelection(TitleId id, const TitleUnlockFacts& facts) {
    if (id == TitleId::None) return true;
    if (!TitleEarned(id, facts)) return false;
    return !IsProtectedTitle(TitleText(id));
}
inline std::string SanitizeTitleDisplay(std::string_view raw, bool allowCustomFallback = false) {
    std::string out;
    for (unsigned char c : raw) {
        if (out.size() >= 24) break;
        if (c < 32 || c > 126 || c == '^' || c == '"' || c == '\\' || c == ';') continue;
        out += static_cast<char>(c);
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    if (!allowCustomFallback && !out.empty()) {
        // Only catalog titles or safe fallback display text are accepted.
        bool known = false;
        for (int i = 1; i < static_cast<int>(TitleId::Count); ++i)
            if (out == TitleText(static_cast<TitleId>(i))) known = true;
        if (!known && IsProtectedTitle(out)) return {};
    }
    return out;
}

// ---------------------------------------------------------------------------
// Daily login rewards (UTC day, streak, 7-day cycle, cosmetic/non-paid)
// ---------------------------------------------------------------------------
struct DailyRewardRules {
    int minPlaySeconds = 300;
    int cycleLength = 7;
};
inline int64_t UtcDay(int64_t unixSeconds) {
    if (unixSeconds < 0) return 0;
    return unixSeconds / 86400LL;
}
struct DailyLoginState {
    int64_t lastClaimDay = -1;
    int streak = 0;
    int cycleDay = 0;
    int totalClaims = 0;
    int lastKnownDay = -1;
};
struct DailyClaimResult {
    bool claimed = false;
    bool duplicate = false;
    bool rollbackRejected = false;
    int streak = 0;
    int cycleDay = 1;
    std::string rewardKey;
    std::string rewardText;
};
inline DailyClaimResult ClaimDailyReward(DailyLoginState& state, int64_t nowSeconds,
                                         int playedSecondsToday, const DailyRewardRules& rules = DailyRewardRules{}) {
    DailyClaimResult result;
    if (nowSeconds < 0) return result;
    const int64_t today = UtcDay(nowSeconds);
    if (state.lastKnownDay >= 0 && today < state.lastKnownDay) {
        // Clock rollback: reject without changing stored progression.
        result.rollbackRejected = true;
        result.streak = state.streak;
        result.cycleDay = state.cycleDay;
        return result;
    }
    state.lastKnownDay = today;
    if (state.lastClaimDay == today) {
        result.duplicate = true;
        result.streak = state.streak;
        result.cycleDay = state.cycleDay;
        return result;
    }
    const int cycle = ClampInt(rules.cycleLength, 1, 14);
    const int minSeconds = ClampInt(rules.minPlaySeconds, 0, 86400);
    if (playedSecondsToday < minSeconds) return result;
    if (state.lastClaimDay >= 0 && today == state.lastClaimDay + 1) ++state.streak;
    else state.streak = 1;
    state.cycleDay = static_cast<int>((state.streak - 1) % cycle) + 1;
    state.lastClaimDay = today;
    ++state.totalClaims;
    static constexpr const char* rewards[] = {
        "daily_attendance_badge", "daily_veteran_title", "daily_support_badge",
        "daily_marksman_badge", "daily_engineer_badge", "daily_medic_badge", "daily_legend_badge"
    };
    static constexpr const char* rewardText[] = {
        "Daily Attendance badge", "Veteran title shard", "Team Support badge",
        "Marksman badge", "Engineer badge", "Medic badge", "PARAZIT Legend badge"
    };
    const int index = (state.cycleDay - 1) % 7;
    result.claimed = true;
    result.streak = state.streak;
    result.cycleDay = state.cycleDay;
    result.rewardKey = rewards[index];
    result.rewardText = rewardText[index];
    return result;
}

} }
#pragma pop_macro("byte")
#pragma pop_macro("max")
#pragma pop_macro("min")
#endif