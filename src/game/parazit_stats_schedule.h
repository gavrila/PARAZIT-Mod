#ifndef GAME_PARAZIT_STATS_SCHEDULE_H
#define GAME_PARAZIT_STATS_SCHEDULE_H

#include <cstdint>
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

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

// Shared by the GUI and console statistics views. Neither view commits data.
template<class Row, class Delta>
void mergePendingWeapon(std::vector<Row>& rows, const std::string& id, const Delta& delta) {
    if (!delta.kills && !delta.headshots && !delta.hits && !delta.shots) return;
    auto row = std::find_if(rows.begin(), rows.end(), [&](const Row& existing) {
        return existing.weapon == id;
    });
    if (row == rows.end()) {
        Row created{};
        created.weapon = id;
        rows.push_back(created);
        row = rows.end() - 1;
    }
    row->kills = addPendingStatistic(row->kills, delta.kills);
    row->headshots = addPendingStatistic(row->headshots, delta.headshots);
    row->hits = addPendingStatistic(row->hits, delta.hits);
    row->shots = addPendingStatistic(row->shots, delta.shots);
}

template<class Row>
void rankPendingWeapons(std::vector<Row>& rows, std::size_t limit) {
    std::sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
        if (a.kills != b.kills) return a.kills > b.kills;
        if (a.headshots != b.headshots) return a.headshots > b.headshots;
        return a.weapon < b.weapon;
    });
    if (rows.size() > limit) rows.resize(limit);
}

// Bound a series of expensive read commands across command names; elapsed
// time uses the engine's unsigned millisecond clock, including wraparound.
class StatisticsReadGate {
public:
    static constexpr uint32_t IntervalMs = 2000;
    bool allow(uint32_t now) {
        if (armed_ && now - last_ < IntervalMs) return false;
        armed_ = true;
        last_ = now;
        return true;
    }
private:
    bool armed_ = false;
    uint32_t last_ = 0;
};

} // namespace parazit
#endif
