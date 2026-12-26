#pragma once
#include <game/parazit_perf_rules.h>

namespace parazit {
namespace clientperf {

enum Stage { Frame, FrameGap, Snapshot, Prediction, Entities, Particles, LocalEffects,
             Smoke, AudioCalls, Render, Cameras, PrzacFrame, PrzacModuleDiscovery,
             PrzacModuleHash, PrzacTrust, PrzacMemory, PrzacScreenshot, StageCount };
inline constexpr const char* Names[] = {
    "frame", "frame_gap", "snapshots", "prediction", "packet_entities", "particles",
    "local_effects", "smoke", "audio_calls", "render", "cameras", "przac_frame",
    "przac_module_discovery", "przac_module_hash", "przac_trust", "przac_memory", "przac_screenshot"
};
static_assert(sizeof(Names) / sizeof(Names[0]) == StageCount);
struct State {
    std::array<perf::Timing, StageCount> stages{};
    perf::Clock::time_point previous{}, lastReport{};
    bool enabled = false;
};
inline State& Data() { static State state; return state; }
inline void Reset() { Data() = State{}; }
inline void Begin(bool active) {
    auto& state = Data();
    if (active != state.enabled) {
        Reset();
        state.enabled = active;
    }
    if (!active) return;
    const auto now = perf::Clock::now();
    if (state.previous != perf::Clock::time_point{})
        state.stages[FrameGap].add(perf::Micros(now - state.previous), 100000);
    state.previous = now;
}
inline bool ShouldReport(perf::Clock::time_point now) {
    auto& state = Data();
    if (!state.enabled) return false;
    if (state.lastReport != perf::Clock::time_point{} &&
        now - state.lastReport < std::chrono::seconds(5)) return false;
    state.lastReport = now;
    return true;
}
class Scope {
    Stage stage;
    bool enabled;
    perf::Clock::time_point start;
public:
    explicit Scope(Stage s) : stage(s), enabled(Data().enabled),
        start(enabled ? perf::Clock::now() : perf::Clock::time_point{}) {}
    ~Scope() {
        if (enabled)
            Data().stages[stage].add(perf::Micros(perf::Clock::now() - start),
                                     stage == Frame ? 100000 : 0);
    }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};
} // namespace clientperf
} // namespace parazit
