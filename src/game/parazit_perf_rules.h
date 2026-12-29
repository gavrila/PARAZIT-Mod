#pragma once

// q_shared.h maps byte to qbyte; libstdc++ 11 can declare std::byte
// transitively from <algorithm>. Keep that macro out of C++ headers.
#pragma push_macro("byte")
#pragma push_macro("min")
#pragma push_macro("max")
#undef byte
#undef min
#undef max

#include <cstddef>
#include <array>
#include <chrono>
#include <cstdint>
#include <algorithm>

namespace parazit {
namespace perf {

using Clock = std::chrono::steady_clock;
inline uint64_t Micros(Clock::duration d) {
    return d > Clock::duration::zero()
        ? static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(d).count()) : 0;
}

enum Stage { Frame, FrameGap, Roadmap, Entities, Clients, Maintenance, Sync, Lua, Bots, Statistics, Backup, EventLog,
             ClientThink, SnapshotCallback, PrzacFrame, PrzacTcp, PrzacCvar, PrzacModuleReport,
             PrzacLog, PrzacScreenshotSave, StageCount };
inline constexpr const char* StageNames[] = {
    "frame", "frame_gap", "roadmap", "entities", "clients", "maintenance", "sync",
    "lua", "bots", "statistics", "backup", "event_log", "client_think", "snapshot_callback",
    "przac_frame", "przac_tcp", "przac_cvar", "przac_module_report", "przac_log", "przac_screenshot_save"
};
static_assert(sizeof(StageNames) / sizeof(StageNames[0]) == StageCount);

// Bounded in-memory statistics: no logging or allocation on the game hot path.
struct Timing {
    uint64_t samples = 0, total = 0, maximum = 0, overBudget = 0;
    std::array<uint64_t, 128> recent{};
    void add(uint64_t us, uint64_t budget = 0) {
        recent[samples % recent.size()] = us;
        ++samples;
        total += us;
        maximum = std::max(maximum, us);
        if (budget && us > budget) ++overBudget;
    }
    double averageMs() const { return samples ? double(total) / double(samples) / 1000.0 : 0; }
    double maxMs() const { return double(maximum) / 1000.0; }
    double recentMaxMs() const {
        return double(*std::max_element(recent.begin(), recent.end())) / 1000.0;
    }
};

// Fixed 1 ms resolution histogram for real per-frame gameplay percentiles.
// Map init/warmup frames are intentionally not added; perf::Reset() clears it.
struct GameplayFrameHistogram {
    static constexpr std::size_t Buckets = 2048;
    std::array<uint32_t, Buckets> counts{};
    uint64_t samples = 0, total = 0, maximum = 0;
    void add(uint64_t us) {
        ++samples; total += us;
        maximum = std::max(maximum, us);
        const std::size_t bucket = static_cast<std::size_t>(us / 1000);
        ++counts[bucket < Buckets ? bucket : Buckets - 1];
    }
    double percentileMs(int percent) const {
        if (!samples) return 0;
        const uint64_t target = (samples * static_cast<uint64_t>(percent) + 99) / 100;
        uint64_t seen = 0;
        for (std::size_t i = 0; i < Buckets; ++i) {
            seen += counts[i];
            if (seen >= target) return double(i) + 0.5;
        }
        return maxMs();
    }
    double averageMs() const { return samples ? double(total) / double(samples) / 1000.0 : 0; }
    double maxMs() const { return double(maximum) / 1000.0; }
};

struct ClientArrival {
    Clock::time_point last{};
    Timing gaps;
    uint64_t pingSamples = 0, pingTotal = 0, pingChanges = 0, pingDelta = 0;
    int minPing = 0, maxPing = 0, lastPing = 0;
    void observe(Clock::time_point now, int ping) {
        if (last != Clock::time_point{} && now >= last)
            gaps.add(Micros(now - last), 250000);
        last = now;
        if (ping < 0 || ping >= 999) return;
        if (!pingSamples) minPing = maxPing = ping;
        else {
            minPing = std::min(minPing, ping); maxPing = std::max(maxPing, ping);
            pingDelta += static_cast<uint64_t>(ping > lastPing ? ping - lastPing : lastPing - ping);
            ++pingChanges;
        }
        ++pingSamples; pingTotal += ping; lastPing = ping;
    }
};

// Payload sizes at the mod/engine boundary only. The engine can fan out,
// suppress, compress, fragment or retransmit; these are not wire-byte totals.
enum NetworkKind { DirectCommand, BroadcastCommand, ConfigstringWrite, NetworkKindCount };
struct NetworkCounter {
    uint64_t calls = 0, bytes = 0, maximum = 0;
    void add(uint64_t size) {
        ++calls;
        bytes += size;
        maximum = std::max(maximum, size);
    }
};
struct NetworkTraffic {
    bool enabled = false;
    std::array<NetworkCounter, NetworkKindCount> counters{};
    uint64_t intervalBytes = 0, peakIntervalBytes = 0;
    void setEnabled(bool active) {
        if (active && !enabled) *this = NetworkTraffic{};
        enabled = active;
    }
    void record(NetworkKind kind, uint64_t size) {
        if (!enabled) return;
        counters[kind].add(size);
        intervalBytes += size;
        peakIntervalBytes = std::max(peakIntervalBytes, intervalBytes);
    }
    void beginFrame() { intervalBytes = 0; }
};

struct State {
    std::array<Timing, StageCount> stages{};
    std::array<ClientArrival, 64> clients{};
    Clock::time_point previousFrame{};
    GameplayFrameHistogram gameplayFrame;
    bool clientSampling = false;
    NetworkTraffic network;
    void beginFrame(Clock::time_point now, uint64_t budget) {
        network.beginFrame();
        if (previousFrame != Clock::time_point{} && now >= previousFrame)
            stages[FrameGap].add(Micros(now - previousFrame), budget + budget / 2);
        previousFrame = now;
    }
};
inline State& Data() { static State state; return state; }
inline void Reset() { Data() = State{}; }

class Scope {
    Stage stage;
    uint64_t budget;
    bool enabled;
    Clock::time_point start;
public:
    explicit Scope(Stage s, bool active = true, uint64_t b = 0)
        : stage(s), budget(b), enabled(active), start(active ? Clock::now() : Clock::time_point{}) {}
    ~Scope() { finish(); }
    void finish() {
        if (!enabled) return;
        Data().stages[stage].add(Micros(Clock::now() - start), budget);
        enabled = false;
    }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};
} // namespace perf
} // namespace parazit

#pragma pop_macro("max")
#pragma pop_macro("min")
#pragma pop_macro("byte")
