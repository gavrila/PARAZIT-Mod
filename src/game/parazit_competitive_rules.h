#ifndef PARAZIT_COMPETITIVE_RULES_H
#define PARAZIT_COMPETITIVE_RULES_H
// PARAZIT-Mod 4.2.0 - pure deterministic rules for competitive/gameplay systems.
// No engine calls, no file/network I/O and no unbounded containers.
#include "parazit_progression_rules.h"
// q_shared.h defines min/max macros; protect standard headers on all platforms.
#pragma push_macro("min")
#pragma push_macro("max")
#pragma push_macro("byte")
#undef min
#undef max
#undef byte
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

namespace parazit { namespace comp {
template <typename T> inline T pminmax(T a, T b) { return a < b ? b : a; } // std::max replacement
 template <typename T> inline T pminimum(T a, T b) { return a < b ? a : b; } // std::min replacement
 template <typename T> inline T pclamp(T v, T lo, T hi) { return v < lo ? lo : v > hi ? hi : v; }

using progression::ClampInt;
using progression::Clamp64;

// ---------------------------------------------------------------------------
// Play of the Game + bounded chronological match timeline
// ---------------------------------------------------------------------------
enum class TimelineType : std::uint8_t {
    MatchStart = 0, Kill, Multikill, Revenge, Objective, Support, Streak,
    LastMinuteObjective, MatchFinish, PlayerOfMatch, PlayOfGame, Count
};
inline const char* TimelineName(TimelineType type) {
    static constexpr const char* names[] = {
        "match_start", "kill", "multikill", "revenge", "objective", "support",
        "streak", "last_minute_objective", "match_finish", "player_of_match", "play_of_game"
    };
    const auto i = static_cast<std::size_t>(type);
    return i < static_cast<std::size_t>(TimelineType::Count) ? names[i] : "event";
}
struct TimelineEvent {
    std::uint32_t timeMs = 0;
    TimelineType type = TimelineType::Kill;
    int slot = -1;
    int victim = -1;
    int team = 0;
    int value = 0;
    int value2 = 0;
    std::string actor;
    std::string detail;
};
inline constexpr int TimelineCapacity = 256;
inline constexpr int HighlightCapacity = 128;
struct Highlight {
    std::uint32_t timeMs = 0;
    int slot = -1;
    int team = 0;
    int classId = 0;
    int mod = 0;
    int distanceM = 0;
    int attackerHealth = 0;
    int hitLocation = 0;
    bool headshot = false;
    bool lastMinute = false;
    bool revenge = false;
    bool objective = false;
    bool defense = false;
    bool support = false;
    int points = 0;
    int kills = 0;
    int headshots = 0;
    int objectives = 0;
    float attackerOrigin[3]{};
    float victimOrigin[3]{};
    float attackerYaw = 0.f;
    float attackerPitch = 0.f;
    std::string player;
    std::string weapon;
    std::string reason;
    std::string action;
};
struct MatchTimeline {
    std::array<TimelineEvent, TimelineCapacity> events{};
    int count = 0;
    int next = 0;
    void Reset() { events = {}; count = 0; next = 0; }
    bool Push(const TimelineEvent& event) {
        events[static_cast<std::size_t>(next)] = event;
        next = (next + 1) % TimelineCapacity;
        if (count < TimelineCapacity) ++count;
        return true;
    }
    // Returns events in chronological order (oldest to newest).
    std::vector<TimelineEvent> Ordered() const {
        std::vector<TimelineEvent> out;
        out.reserve(static_cast<std::size_t>(count));
        const int start = count == TimelineCapacity ? next : 0;
        for (int i = 0; i < count; ++i)
            out.push_back(events[static_cast<std::size_t>((start + i) % TimelineCapacity)]);
        return out;
    }
    int CountType(TimelineType type) const {
        int n = 0;
        for (int i = 0; i < count; ++i)
            if (events[static_cast<std::size_t>(i)].type == type) ++n;
        return n;
    }
};
struct PlayOfGameState {
    std::array<Highlight, HighlightCapacity> highlights{};
    int count = 0;
    int next = 0;
    int bestIndex = -1;
    MatchTimeline timeline;
    std::array<std::uint32_t, 64> killTimes{};
    std::array<int, 64> recentKills{};
    std::array<std::uint32_t, 64> streakStart{};
    void Reset() { highlights = {}; count = 0; next = 0; bestIndex = -1; timeline.Reset(); killTimes.fill(0); recentKills.fill(0); streakStart.fill(0); }
    void Add(const Highlight& h) {
        if (h.points <= 0) return;
        const int index = next;
        const bool overwritingBest = bestIndex == index && count > 0;
        highlights[static_cast<std::size_t>(index)] = h;
        next = (next + 1) % HighlightCapacity;
        if (count < HighlightCapacity) ++count;
        if (bestIndex < 0 || overwritingBest) {
            // The previous best slot may be overwritten by the ring; rescan the
            // bounded live entries so Best() never points at a stale or weaker slot.
            bestIndex = 0;
            for (int i = 1; i < count; ++i)
                if (highlights[static_cast<std::size_t>(i)].points > highlights[static_cast<std::size_t>(bestIndex)].points)
                    bestIndex = i;
        } else if (h.points > highlights[static_cast<std::size_t>(bestIndex)].points) {
            bestIndex = index;
        }
    }
    const Highlight* Best() const {
        if (bestIndex < 0 || count == 0) return nullptr;
        const auto& best = highlights[static_cast<std::size_t>(bestIndex)];
        return best.points > 0 ? &best : nullptr;
    }
};
inline int PlayOfGameScore(int multikill, int distanceM, bool headshot, bool objective,
                           bool defense, bool revenge, int streak, bool support,
                           bool lastMinute, int classId) {
    int score = 0;
    score += ClampInt(multikill, 0, 5) * 22;
    score += ClampInt(distanceM, 0, 200) / 4;
    if (headshot) score += 18;
    if (objective) score += 35;
    if (defense) score += 25;
    if (revenge) score += 16;
    score += ClampInt(streak, 0, 15) * 5;
    if (support) score += 14;
    if (lastMinute) score += 45;
    if (classId == 1 && objective) score += 8; // Medic objective play
    return ClampInt(score, 0, 1000);
}
inline std::string PlayOfGameReason(const Highlight& h) {
    if (h.lastMinute && h.objectives > 0) return "Last-minute objective completion";
    if (h.objectives >= 2) return "Multiple objective actions";
    if (h.objectives > 0 && h.defense) return "Objective capture and defense";
    if (h.objectives > 0) return "Objective capture";
    if (h.kills >= 3) return "Multikill";
    if (h.headshot && h.distanceM >= 40) return "Long-distance headshot";
    if (h.headshot) return "Headshot";
    if (h.reason.size()) return h.reason;
    return "Key combat contribution";
}
inline int ClampReplayDuration(int seconds) { return ClampInt(seconds, 8, 12); }
inline int ClampReplayHistorySeconds(int seconds) { return ClampInt(seconds, 8, 30); }
inline std::string PlayOfGameText(const Highlight& h, int replaySeconds) {
    char buf[320];
    std::snprintf(buf, sizeof(buf),
        "PLAY OF THE GAME: %s | %s | %s | %s | K %d HS %d OBJ %d dist %dm | %d pts | replay %ds",
        h.player.empty() ? "Player" : h.player.c_str(),
        progression::ClassName(static_cast<progression::PlayerClass>(ClampInt(h.classId, 0, 4))),
        h.weapon.empty() ? (h.action.empty() ? "battlefield action" : h.action.c_str()) : h.weapon.c_str(),
        PlayOfGameReason(h).c_str(), h.kills, h.headshots, h.objectives, h.distanceM, h.points,
        ClampReplayDuration(replaySeconds));
    return buf;
}
// POTG replay is bounded and only available after the match or for authorized
// cinematic/intermission viewers; never leaks live enemy positions.
inline bool PlayOfGameReplayAllowed(bool intermission, bool spectator, bool authorized) {
    return intermission && (spectator || authorized);
}
inline bool KillCam3Allowed(bool clientEnabled, int mode, bool serverEnabled, bool sameTeamDisallowed,
                            bool intermission, bool authorizedHistorical, bool overloaded) {
    if (!clientEnabled || !serverEnabled || mode <= 0) return false;
    if (overloaded && mode > 1) return false; // graceful fallback under load
    if (serverEnabled && (mode == 1 || mode == 2 || mode == 3)) return true;
    return intermission && authorizedHistorical;
}

// ---------------------------------------------------------------------------
// Kill Cam 3.0 metadata / replay buffer
// ---------------------------------------------------------------------------
inline constexpr int ReplaySnapshotCapacity = 64;
struct ReplaySnapshot {
    std::uint32_t timeMs = 0;
    int slot = -1;
    float origin[3]{};
    float angles[3]{};
    int health = 0;
    int weapon = 0;
};
struct ReplayBuffer {
    std::array<ReplaySnapshot, ReplaySnapshotCapacity> entries{};
    int count = 0;
    int next = 0;
    void Reset() { entries = {}; count = 0; next = 0; }
    void Push(const ReplaySnapshot& s) {
        entries[static_cast<std::size_t>(next)] = s;
        next = (next + 1) % ReplaySnapshotCapacity;
        if (count < ReplaySnapshotCapacity) ++count;
    }
    // Oldest snapshot not older than window before the requested event time.
    const ReplaySnapshot* Around(std::uint32_t eventTimeMs, int windowMs) const {
        if (count == 0) return nullptr;
        const int start = count == ReplaySnapshotCapacity ? next : 0;
        const ReplaySnapshot* chosen = nullptr;
        for (int i = 0; i < count; ++i) {
            const auto& s = entries[static_cast<std::size_t>((start + i) % ReplaySnapshotCapacity)];
            if (s.timeMs <= eventTimeMs && eventTimeMs - s.timeMs <= static_cast<std::uint32_t>(ClampInt(windowMs, 1000, 15000))) chosen = &s;
        }
        return chosen;
    }
};
struct KillCamDetails {
    int mode = 1;            // 1 attacker, 2 victim spectator-safe, 3 cinematic
    int mod = 0;
    int hitLocation = 0;     // 0 body, 1 head, 2 limbs
    int distanceM = 0;
    int attackerHealth = 0;
    bool slowMotion = false;
    bool canSkip = true;
    bool historical = false;
};
inline const char* HitLocationName(int loc) {
    switch (ClampInt(loc, 0, 2)) {
        case 1: return "headshot";
        case 2: return "limb";
        default: return "body";
    }
}
inline std::string KillCam3Text(const std::string& weapon, const KillCamDetails& d) {
    char buf[220];
    std::snprintf(buf, sizeof(buf), "KILL CAM 3.0: %s | %s | %dm | attacker HP %d | %s%s%s",
        weapon.empty() ? "unknown weapon" : weapon.c_str(), HitLocationName(d.hitLocation),
        ClampInt(d.distanceM, 0, 999), ClampInt(d.attackerHealth, 0, 1000),
        d.mode == 1 ? "attacker" : d.mode == 2 ? "victim" : "cinematic",
        d.slowMotion ? " | slow-motion" : "", d.canSkip ? " | skip" : "");
    return buf;
}
// Configurable replay progress: normal or slow-motion, skip-safe bounded.
inline float KillCamProgress(std::uint32_t elapsedMs, int durationMs, bool slowMotion) {
    const int duration = ClampInt(durationMs, 1000, 15000);
    const float scale = slowMotion ? 1.8f : 1.f;
    const float p = static_cast<float>(elapsedMs) * scale / static_cast<float>(duration);
    return p < 0.f ? 0.f : p > 1.f ? 1.f : p;
}

// ---------------------------------------------------------------------------
// Advanced suppression + medic indicators
// ---------------------------------------------------------------------------
struct SuppressionCurve {
    // Smooth attack/decay curve; never creates permanent visual impairment.
    static float Level(float intensity, std::uint32_t elapsedMs, int durationMs) {
        if (intensity <= 0.f || durationMs <= 0) return 0.f;
        const float t = static_cast<float>(elapsedMs) / static_cast<float>(ClampInt(durationMs, 250, 10000));
        if (t < 0.f || t >= 1.f) return 0.f;
        const float fade = t < 0.15f ? t / 0.15f : (1.f - (t - 0.15f) / 0.85f);
        return pclamp(intensity * pclamp(fade, 0.f, 1.f), 0.f, 1.f);
    }
    static float ClampScale(float v) { return pclamp(v, 0.25f, 1.5f); }
    static bool GameplayEffectAllowed(int gameplayOption) { return gameplayOption == 1; } // disabled by default
};
struct MedicIndicator {
    bool valid = false;
    int distanceM = 0;
    int severity = 0; // 0 light, 1 wounded, 2 critical
    bool eligible = true;
    bool request = false;
};
inline MedicIndicator EvaluateMedicIndicator(int health, int maxHealth, int distanceUnits,
                                             bool sameTeam, bool teammateAlive, bool medicNearby,
                                             bool requestPending, bool teamVisible) {
    MedicIndicator out;
    if (!sameTeam || !teamVisible || !teammateAlive) return out;
    const int maxHp = pminmax(1, maxHealth);
    if (health <= 0 || health >= maxHp) return out;
    out.valid = true;
    out.distanceM = ClampInt(distanceUnits / 39, 0, 999);
    const float ratio = static_cast<float>(health) / static_cast<float>(maxHp);
    out.severity = ratio <= 0.25f ? 2 : ratio <= 0.5f ? 1 : 0;
    out.request = requestPending || ratio <= 0.5f;
    out.eligible = !medicNearby;
    return out;
}
inline const char* MedicSeverityName(int severity) {
    switch (ClampInt(severity, 0, 2)) {
        case 2: return "critical";
        case 1: return "wounded";
        default: return "light";
    }
}

// ---------------------------------------------------------------------------
// Cinematic spectator (safe auto-target, respects locks/restrictions)
// ---------------------------------------------------------------------------
struct SpectatorTarget {
    int slot = -1;
    bool valid = false;
    bool thirdPerson = false;
    bool objectiveFocused = false;
};
inline bool SpectatorTargetAllowed(int slot, int targetSlot, int targetTeam, int viewerTeam,
                                   bool targetAlive, bool targetConnected, bool teamLocked,
                                   bool tournamentLocked, bool admin) {
    if (slot < 0 || targetSlot < 0 || slot == targetSlot) return false;
    if (!targetAlive || !targetConnected) return false;
    if (targetTeam != progression::TeamAxis && targetTeam != progression::TeamAllies) return false;
    if (teamLocked && !admin && (viewerTeam == progression::TeamAxis || viewerTeam == progression::TeamAllies) &&
        viewerTeam != targetTeam) return false;
    if (tournamentLocked && !admin) return false;
    return true;
}
inline int PickCinematicTarget(const std::array<int, 64>& candidates, int count, int current,
                               std::uint32_t rotationSeed, bool objectivePriority) {
    if (count <= 0) return -1;
    const int start = (rotationSeed + (objectivePriority ? 1u : 0u)) % static_cast<std::uint32_t>(count);
    for (int i = 0; i < count; ++i) {
        const int idx = (start + i) % count;
        if (candidates[static_cast<std::size_t>(idx)] >= 0 && candidates[static_cast<std::size_t>(idx)] != current)
            return candidates[static_cast<std::size_t>(idx)];
    }
    return candidates[0];
}

// ---------------------------------------------------------------------------
// Network optimization 2.0 + performance monitor
// ---------------------------------------------------------------------------
struct NetworkPolicy {
    int minSnapshotIntervalMs = 50;
    int maxReliablePerSecond = 20;
    int effectBudgetPerSecond = 40;
    bool skipUnchangedStats = true;
    bool compressSpectatorUpdates = true;
};
inline bool AllowReliableCommand(NetworkPolicy&, int& inWindow, std::uint32_t nowMs,
                                 std::uint32_t& windowStartMs) {
    if (windowStartMs == 0 || nowMs < windowStartMs || nowMs - windowStartMs >= 1000u) {
        windowStartMs = nowMs;
        inWindow = 0;
    }
    if (inWindow >= 20) return false;
    ++inWindow;
    return true;
}
inline bool AllowNonEssentialEffect(NetworkPolicy& policy, int& used, int& budget, std::uint32_t nowMs,
                                    std::uint32_t& windowStartMs, bool highPriority, bool serverLoaded) {
    if (windowStartMs == 0 || nowMs < windowStartMs || nowMs - windowStartMs >= 1000u) {
        windowStartMs = nowMs;
        used = 0;
    }
    const int limit = highPriority ? ClampInt(policy.effectBudgetPerSecond, 1, 200)
                                   : ClampInt(policy.effectBudgetPerSecond / (serverLoaded ? 3 : 1), 0, 200);
    if (used >= limit) return false;
    ++used;
    return true;
}
inline bool ChangedSnapshotState(float aX, float aY, float aZ, float bX, float bY, float bZ, float epsilon = 0.01f) {
    return std::fabs(aX - bX) > epsilon || std::fabs(aY - bY) > epsilon || std::fabs(aZ - bZ) > epsilon;
}
inline int Percentile(const std::vector<int>& samples, int p) {
    if (samples.empty()) return 0;
    std::vector<int> sorted = samples;
    std::sort(sorted.begin(), sorted.end());
    const int rank = ClampInt((ClampInt(p, 0, 100) * (static_cast<int>(sorted.size()) - 1) + 99) / 100, 0,
                              static_cast<int>(sorted.size()) - 1);
    return sorted[static_cast<std::size_t>(rank)];
}
struct PerfSample {
    std::uint32_t timeMs = 0;
    int frameTimeUs = 0;
    int cpuPermille = 0;
    int rssKb = 0;
    int snapshotBytes = 0;
    int players = 0;
    int bots = 0;
    int entities = 0;
    int reliableQueued = 0;
    int dbQueue = 0;
    bool aiBusy = false;
};
struct PerfMonitor {
    static constexpr int Capacity = 120;
    std::array<PerfSample, Capacity> samples{};
    int count = 0;
    int next = 0;
    void Reset() { samples = {}; count = 0; next = 0; }
    void Add(const PerfSample& s) {
        samples[static_cast<std::size_t>(next)] = s;
        next = (next + 1) % Capacity;
        if (count < Capacity) ++count;
    }
    const PerfSample* Latest() const {
        if (!count) return nullptr;
        return &samples[static_cast<std::size_t>((next + Capacity - 1) % Capacity)];
    }
    std::string Summary() const {
        if (!count) return "PERF no samples";
        std::vector<int> frame;
        frame.reserve(static_cast<std::size_t>(count));
        int cpuSum = 0, rssMax = 0, snapAvg = 0;
        const int start = count == Capacity ? next : 0;
        for (int i = 0; i < count; ++i) {
            const auto& s = samples[static_cast<std::size_t>((start + i) % Capacity)];
            frame.push_back(s.frameTimeUs);
            cpuSum += s.cpuPermille;
            rssMax = pminmax(rssMax, s.rssKb);
            snapAvg += s.snapshotBytes;
        }
        const auto* latest = Latest();
        char buf[260];
        std::snprintf(buf, sizeof(buf),
            "PERF samples=%d frame_p50=%dus p95=%dus p99=%dus cpu_avg=%d/1000 rss_max=%dKB snapshot_avg=%dB players=%d bots=%d entities=%d reliableQ=%d dbQ=%d ai=%s",
            count, Percentile(frame, 50), Percentile(frame, 95), Percentile(frame, 99),
            cpuSum / count, rssMax, snapAvg / count,
            latest ? latest->players : 0, latest ? latest->bots : 0, latest ? latest->entities : 0,
            latest ? latest->reliableQueued : 0, latest ? latest->dbQueue : 0,
            latest && latest->aiBusy ? "busy" : "idle");
        return buf;
    }
};

// ---------------------------------------------------------------------------
// Advanced scoreboard, weapon stats HUD, damage indicator, personal report
// ---------------------------------------------------------------------------
struct ScoreboardRow {
    int slot = -1;
    std::string name;
    int kills = 0;
    int deaths = 0;
    int assists = 0;
    int accuracy = 0;
    int headshots = 0;
    int damage = 0;
    int objectives = 0;
    int revives = 0;
    int classId = 0;
    int rank = 0;
    int prestige = 0;
    std::string title;
    int medals = 0;
};
enum class ScoreboardPage : std::uint8_t { Standard = 0, Combat, Accuracy, Teamwork, Progression, Count };
inline const char* ScoreboardPageName(ScoreboardPage page) {
    static constexpr const char* names[] = {"standard", "combat", "accuracy", "teamwork", "progression"};
    const auto i = static_cast<std::size_t>(page);
    return i < 5 ? names[i] : "standard";
}
inline void SortScoreboard(std::vector<ScoreboardRow>& rows, int team, ScoreboardPage page) {
    std::sort(rows.begin(), rows.end(), [team, page](const ScoreboardRow& a, const ScoreboardRow& b) {
        if ((a.slot == team) != (b.slot == team)) return a.slot == team;
        auto score = [page](const ScoreboardRow& r) {
            switch (page) {
                case ScoreboardPage::Combat: return r.kills * 100 - r.deaths * 10;
                case ScoreboardPage::Accuracy: return r.accuracy * 10 + r.headshots * 3;
                case ScoreboardPage::Teamwork: return r.assists * 20 + r.objectives * 35 + r.revives * 15;
                case ScoreboardPage::Progression: return r.prestige * 1000 + r.rank * 100 + r.medals * 10;
                default: return r.kills * 50 - r.deaths * 10 + r.assists * 15 + r.objectives * 20;
            }
        };
        const int sa = score(a), sb = score(b);
        if (sa != sb) return sa > sb;
        return a.name < b.name;
    });
}
inline std::string WeaponStatsHudText(const std::string& weapon, const progression::WeaponMasteryStats& stats,
                                      const progression::MasteryThresholds& thresholds = progression::MasteryThresholds{}) {
    const int64_t pts = stats.points();
    const auto level = progression::WeaponLevelForPoints(pts, thresholds);
    char buf[160];
    std::snprintf(buf, sizeof(buf), "%s | %s %d pct | K %lld | Acc %d pct | HS %lld",
        weapon.empty() ? "weapon" : weapon.c_str(), progression::MasteryName(level),
        progression::MasteryProgressPercent(pts, thresholds),
        static_cast<long long>(stats.kills), stats.accuracyPercent(),
        static_cast<long long>(stats.headshots));
    return buf;
}
// Direction sector relative to player view: 0 front, 1 front-right, 2 right, ...
inline int DamageDirectionSector(float sourceYaw, float viewYaw) {
    float delta = std::fmod(sourceYaw - viewYaw, 360.f);
    if (delta < 0.f) delta += 360.f;
    const int sector = static_cast<int>((delta + 22.5f) / 45.f) % 8;
    return sector;
}
inline const char* DamageDirectionName(int sector) {
    static constexpr const char* names[] = {"front", "front-right", "right", "rear-right",
                                            "rear", "rear-left", "left", "front-left"};
    return names[((sector % 8) + 8) % 8];
}
struct DamageIndicatorConfig {
    int style = 1;          // 1 8-direction, 0 4-direction, 2 off
    float scale = 1.f;
    float opacity = 0.8f;
    int durationMs = 1200;
    int fadeMs = 300;
    int color = 0;          // 0 palette default, 1 red, 2 amber, 3 user
};
inline DamageIndicatorConfig ClampDamageIndicator(DamageIndicatorConfig c) {
    c.style = ClampInt(c.style, 0, 2);
    c.scale = pclamp(c.scale, 0.25f, 2.f);
    c.opacity = pclamp(c.opacity, 0.f, 1.f);
    c.durationMs = ClampInt(c.durationMs, 100, 5000);
    c.fadeMs = ClampInt(c.fadeMs, 0, 2000);
    c.color = ClampInt(c.color, 0, 3);
    return c;
}
inline float IndicatorAlpha(int elapsedMs, int durationMs, int fadeMs) {
    if (elapsedMs < 0 || durationMs <= 0) return 0.f;
    if (elapsedMs >= durationMs) return 0.f;
    if (fadeMs <= 0 || elapsedMs <= durationMs - fadeMs) return 1.f;
    return pclamp(static_cast<float>(durationMs - elapsedMs) / static_cast<float>(fadeMs), 0.f, 1.f);
}
struct PersonalMatchReport {
    std::string map;
    int team = 0;
    int kills = 0, deaths = 0, assists = 0, headshots = 0, shots = 0, hits = 0;
    int objectives = 0, revives = 0, heals = 0, xp = 0;
    int bestWeaponKills = 0;
    std::string bestWeapon;
    int classId = 0;
    int masteryPoints = 0;
    int rank = 0, prestige = 0;
    std::string title;
    int awards = 0;
    int durationMs = 0;
};
inline std::string PersonalReportText(const PersonalMatchReport& r) {
    const int acc = r.shots > 0 ? ClampInt(r.hits * 100 / r.shots, 0, 100) : -1;
    char accText[16];
    if (acc >= 0) std::snprintf(accText, sizeof(accText), "%d pct", acc); else std::snprintf(accText, sizeof(accText), "n/a");
    char buf[400];
    std::snprintf(buf, sizeof(buf),
        "MATCH REPORT [%s]: K %d D %d A %d | acc %s | HS %d | best weapon %s (%d) | class %s | obj %d | revives %d | heals %d | XP %d | mastery +%d | rank %d prestige %d | title %s | awards %d",
        r.map.empty() ? "unknown" : r.map.c_str(), r.kills, r.deaths, r.assists, accText, r.headshots,
        r.bestWeapon.empty() ? "n/a" : r.bestWeapon.c_str(), r.bestWeaponKills,
        progression::ClassName(static_cast<progression::PlayerClass>(ClampInt(r.classId, 0, 4))),
        r.objectives, r.revives, r.heals, r.xp, r.masteryPoints, r.rank, r.prestige,
        r.title.empty() ? "none" : r.title.c_str(), r.awards);
    return buf;
}

// ---------------------------------------------------------------------------
// Dynamic battlefield plan + HUD editor / crosshair editor rules
// ---------------------------------------------------------------------------
struct BattlefieldConfig {
    int weatherMode = 0;      // 0 off, 1 rain, 2 snow
    int intensity = 50;       // 0-100
    int fog = 0;              // 0-100
    int smoke = 0;            // 0-100
    int thunderChance = 0;    // 0-100
    int ambientSounds = 0;    // 0/1
    int lightTransitions = 0; // 0/1
    int quality = 1;          // 0 low, 1 medium, 2 high
    bool mapSupportsFog = true;
    bool mapSupportsSmoke = true;
    bool mapSupportsLight = false;
};
struct BattlefieldPlan {
    bool rain = false;
    bool snow = false;
    int intensity = 0;
    int fog = 0;
    int smoke = 0;
    int thunderChance = 0;
    bool ambientSounds = false;
    bool lightTransitions = false;
    int particleBudget = 0;
};
inline BattlefieldPlan PlanBattlefield(BattlefieldConfig cfg) {
    BattlefieldPlan p;
    cfg.intensity = ClampInt(cfg.intensity, 0, 100);
    cfg.fog = ClampInt(cfg.fog, 0, 100);
    cfg.smoke = ClampInt(cfg.smoke, 0, 100);
    cfg.thunderChance = ClampInt(cfg.thunderChance, 0, 100);
    cfg.quality = ClampInt(cfg.quality, 0, 2);
    p.rain = cfg.weatherMode == 1;
    p.snow = cfg.weatherMode == 2;
    p.intensity = p.rain || p.snow ? cfg.intensity : 0;
    p.fog = cfg.mapSupportsFog ? cfg.fog : 0;
    p.smoke = cfg.mapSupportsSmoke ? cfg.smoke : 0;
    p.thunderChance = p.rain ? cfg.thunderChance : 0;
    p.ambientSounds = cfg.ambientSounds != 0;
    p.lightTransitions = cfg.mapSupportsLight && cfg.lightTransitions != 0;
    const int qualityScale = cfg.quality == 0 ? 25 : cfg.quality == 1 ? 60 : 100;
    p.particleBudget = ClampInt((p.fog + p.smoke + p.intensity) * qualityScale / 100, 0, 600);
    return p;
}
struct HudElement {
    const char* key;
    float x, y, scale, opacity;
    int align;
    bool visible;
};
enum class HudElementId : int { Health = 0, Xp, Ammo, WeaponStats, KillFeed, Chat, Objectives, Compass, Notifications, DamageDirection, AiBanner, Crosshair, Count };
inline const char* HudElementKey(HudElementId id) {
    static constexpr const char* keys[] = {"health", "xp", "ammo", "weaponstats", "killfeed", "chat",
        "objectives", "compass", "notifications", "damagedirection", "aibanner", "crosshair"};
    const int i = static_cast<int>(id);
    return i >= 0 && i < static_cast<int>(HudElementId::Count) ? keys[i] : "unknown";
}
inline HudElement ClampHudElement(HudElement e) {
    e.x = pclamp(e.x, 0.f, 100.f);
    e.y = pclamp(e.y, 0.f, 100.f);
    e.scale = pclamp(e.scale, 0.5f, 2.f);
    e.opacity = pclamp(e.opacity, 0.f, 1.f);
    e.align = ClampInt(e.align, 0, 2);
    return e;
}
inline HudElement SnapHudElement(HudElement e, float grid, int screenW, int screenH, float elementW, float elementH) {
    e = ClampHudElement(e);
    if (grid > 0.01f) {
        e.x = std::round(e.x / grid) * grid;
        e.y = std::round(e.y / grid) * grid;
    }
    const float maxX = screenW > 0 ? pminmax(0.f, 100.f - (elementW * e.scale) * 100.f / screenW) : 100.f;
    const float maxY = screenH > 0 ? pminmax(0.f, 100.f - (elementH * e.scale) * 100.f / screenH) : 100.f;
    e.x = pclamp(e.x, 0.f, maxX);
    e.y = pclamp(e.y, 0.f, maxY);
    return e;
}
struct CrosshairConfig {
    int type = 0;      // 0 cross, 1 line, 2 circle, 3 dot
    int color = 0;
    float size = 24.f;
    float opacity = 1.f;
    float thickness = 1.f;
    bool centerDot = false;
    bool outline = false;
    float gap = 0.f;
    bool valid = true;
};
inline CrosshairConfig ClampCrosshair(CrosshairConfig c) {
    c.type = ClampInt(c.type, 0, 3);
    c.color = ClampInt(c.color, 0, 10);
    c.size = pclamp(c.size, 4.f, 80.f);
    c.opacity = pclamp(c.opacity, 0.1f, 1.f);
    c.thickness = pclamp(c.thickness, 1.f, 8.f);
    c.gap = pclamp(c.gap, 0.f, 40.f);
    return c;
}
inline bool CrosshairEditorAllowsAimAssist(bool) { return false; } // never any aim assistance
// Crosshair color is restricted to a safe palette; free text is never parsed.
inline const char* CrosshairColorHex(int index) {
    static constexpr const char* palette[] = {
        "#ffffff", "#ff4d5a", "#ffc857", "#2d8ceb", "#57d68d", "#ff8c42",
        "#c77dff", "#00e5ff", "#e6e6e6", "#ff00ff", "#000000"
    };
    return palette[ClampInt(index, 0, 10)];
}

// ---------------------------------------------------------------------------
// Safe web statistics rendering (HTML escaping; no SQL/JS injection)
// ---------------------------------------------------------------------------
inline std::string EscapeHtml(std::string_view input) {
    std::string out;
    out.reserve(input.size());
    for (char c : input) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            case '\'': out += "&#39;"; break;
            default:
                if (static_cast<unsigned char>(c) >= 32) out += c;
                break;
        }
    }
    return out;
}
inline std::string EscapeJson(std::string_view input) {
    std::string out;
    for (char c : input) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) >= 32) out += c;
                break;
        }
    }
    return out;
}
inline std::string WebStatsPage(const std::string& title, const std::string& body, bool admin, int refreshSeconds = 0) {
    std::string html = "<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\">"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
    if (refreshSeconds > 0) html += "<meta http-equiv=\"refresh\" content=\"" + std::to_string(ClampInt(refreshSeconds, 5, 300)) + "\">";
    html += "<title>" + EscapeHtml(title) + "</title><style>"
        ":root{color-scheme:dark;--red:#d7333f;--gold:#f2b134;--blue:#2f7fd8;--panel:#121923;--line:#2a3544;--text:#e9eef5;--muted:#98a7ba}"
        "*{box-sizing:border-box}body{margin:0;font-family:Inter,system-ui,Segoe UI,sans-serif;background:#0a0d12;color:var(--text)}"
        "header{background:linear-gradient(100deg,#6c1118 0%,var(--red) 28%,#0d1320 55%,var(--blue) 100%);padding:18px 22px;color:#fff;border-bottom:3px solid var(--gold);box-shadow:0 4px 18px rgba(0,0,0,.45)}"
        "header small{display:block;color:#ffd98a;letter-spacing:.12em;text-transform:uppercase;margin-bottom:3px}"
        "header h1{margin:0;font-size:22px;letter-spacing:.04em}"
        "main{padding:20px;max-width:1320px;margin:auto}h2{margin:26px 0 8px;color:var(--gold);font-size:15px;letter-spacing:.08em;text-transform:uppercase;border-left:4px solid var(--red);padding-left:9px}"
        ".cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:10px;margin-bottom:16px}"
        ".card{background:linear-gradient(160deg,#141d2a,#0e141d);border:1px solid var(--line);border-top:3px solid var(--red);border-radius:8px;padding:11px 13px;min-height:72px}"
        ".card span{display:block;color:var(--muted);font-size:11px;text-transform:uppercase;letter-spacing:.09em}"
        ".card strong{display:block;margin-top:5px;font-size:15px;word-break:break-word}.card.gold{border-top-color:var(--gold)}.card.blue{border-top-color:var(--blue)}"
        "table{width:100%;border-collapse:collapse;background:var(--panel);border:1px solid var(--line);border-radius:8px;overflow:hidden}"
        "td,th{border-bottom:1px solid var(--line);padding:7px 9px;text-align:left;font-size:13px}th{background:#182231;color:#fff;font-size:11px;text-transform:uppercase;letter-spacing:.06em;white-space:nowrap}tr:nth-child(even) td{background:#0f1620}tr:hover td{background:#172231}"
        ".live{color:#57d68d}.hist{color:#ffc857}.badge{display:inline-block;padding:2px 7px;border-radius:9px;background:#1c2634;color:#dfe8f3}"
        "pre{background:#0d141e;border:1px solid var(--line);border-left:3px solid var(--blue);border-radius:6px;padding:10px;white-space:pre-wrap;color:#bfe3ff;font-size:12px;overflow:auto}"
        "footer{color:var(--muted);font-size:12px;padding:8px 20px 22px;max-width:1320px;margin:auto}"
        "@media(max-width:720px){table{font-size:11px;display:block;overflow-x:auto}main{padding:10px}h2{margin-top:18px}}"
        "</style></head><body><header><small>PARAZIT-Clan // Enemy Territory</small><h1>PARAZIT-Mod 4.2.0 - "
        + (admin ? "Authorized Web Statistics" : "Live Statistics") + "</h1></header><main>" + body +
        "</main><footer>PARAZIT-Mod 4.2.0 Advanced Gameplay &amp; Competitive Experience - read-only server snapshot</footer></body></html>";
    return html;
}
inline std::string WebStatsTable(const std::string& heading, const std::vector<std::vector<std::string>>& rows) {
    std::string html = "<h2>" + EscapeHtml(heading) + "</h2><table>";
    if (!rows.empty()) {
        html += "<tr>";
        for (const auto& cell : rows[0]) html += "<th>" + EscapeHtml(cell) + "</th>";
        html += "</tr>";
        for (std::size_t r = 1; r < rows.size(); ++r) {
            html += "<tr>";
            for (const auto& cell : rows[r]) html += "<td>" + EscapeHtml(cell) + "</td>";
            html += "</tr>";
        }
    }
    html += "</table>";
    return html;
}
inline std::string SparklineSvg(const std::string& label, const std::vector<int>& values, int width = 640, int height = 120) {
    std::string svg = "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " + std::to_string(width) + " " +
        std::to_string(height) + "\" width=\"100%\" role=\"img\" aria-label=\"" + EscapeHtml(label) + "\">"
        "<rect width=\"100%\" height=\"100%\" fill=\"#121821\"/><polyline fill=\"none\" stroke=\"#57d68d\" stroke-width=\"2\" points=\"";
    if (values.size() > 1) {
        int maxV = 1;
        for (int v : values) maxV = pminmax(maxV, v);
        for (std::size_t i = 0; i < values.size(); ++i) {
            const int x = static_cast<int>(i * static_cast<std::size_t>(width - 16) / (values.size() - 1)) + 8;
            const int y = height - 8 - ClampInt(values[i] * (height - 16) / maxV, 0, height - 16);
            char point[32];
            std::snprintf(point, sizeof(point), "%d,%d ", x, y);
            svg += point;
        }
    }
    svg += "\"/></svg>";
    return svg;
}
inline std::string WebMatchJson(const std::string& map, int allies, int axis, int durationSec,
                                const std::string& status) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%d", durationSec);
    return "{\"map\":\"" + EscapeJson(map) + "\",\"allies\":" + std::to_string(allies) +
        ",\"axis\":" + std::to_string(axis) + ",\"duration\":" + buf +
        ",\"status\":\"" + EscapeJson(status) + "\"}";
}

} }
#pragma pop_macro("byte")
#pragma pop_macro("max")
#pragma pop_macro("min")
#endif