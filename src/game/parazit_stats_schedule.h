#ifndef GAME_PARAZIT_STATS_SCHEDULE_H
#define GAME_PARAZIT_STATS_SCHEDULE_H

#include <cstdint>

namespace parazit {

// Unsigned elapsed time tolerates the engine millisecond counter wrapping.
// Do not start a disk write on the first frame or immediately after a failure.
class StatisticsFlushSchedule {
public:
    static constexpr uint32_t IntervalMs = 60u * 60u * 1000u;
    static constexpr uint32_t RetryMs = 60u * 1000u;

    bool due(uint32_t now) {
        if (!armed_) {
            complete(now, true);
            return false;
        }
        return now - started_ >= delay_;
    }

    void complete(uint32_t now, bool success) {
        armed_ = true;
        started_ = now;
        delay_ = success ? IntervalMs : RetryMs;
    }

private:
    bool armed_ = false;
    uint32_t started_ = 0;
    uint32_t delay_ = IntervalMs;
};

// Keep additions of uncommitted positive counters safe even if a database has
// already reached the largest representable value.
inline int64_t addPendingStatistic(int64_t persisted, int64_t delta) {
    if (delta <= 0) return persisted;
    return persisted > INT64_MAX - delta ? INT64_MAX : persisted + delta;
}

} // namespace parazit
#endif
