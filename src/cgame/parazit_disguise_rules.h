#pragma once

namespace parazit {
enum class DisguiseCue { None, Active, Lost };

inline DisguiseCue DisguiseStatus(bool enabled, bool eligible, bool disguised,
    bool objective, bool lostActive, int now, int lostTime) {
    if (!enabled || !eligible || objective) return DisguiseCue::None;
    if (disguised) return DisguiseCue::Active;
    const long long age = static_cast<long long>(now) - lostTime;
    return lostActive && age >= 0 && age < 1800 ? DisguiseCue::Lost : DisguiseCue::None;
}
}
