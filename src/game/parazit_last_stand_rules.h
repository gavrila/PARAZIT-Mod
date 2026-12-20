#pragma once

// Pure Last Stand policy. The player remains in the normal alive state;
// a qualifying hit can leave 1 HP once per spawn, never grant immunity.
namespace parazit {
inline int LastStandDuration(int ms) {
    return ms < 1000 ? 1000 : (ms > 10000 ? 10000 : ms);
}

inline bool LastStandCanTrigger(bool eligible, bool used, int health, int damage, int gibHealth) {
    return eligible && !used && health > 1 && damage >= health && damage <= 190 &&
        static_cast<long long>(health) - damage > gibHealth;
}

inline bool LastStandActive(bool enabled, int health, int now, int start, int duration) {
    const long long age = static_cast<long long>(now) - start;
    return enabled && health == 1 && duration > 0 && age >= 0 && age < duration;
}

inline int LastStandSpeedPercent() { return 50; }
}
