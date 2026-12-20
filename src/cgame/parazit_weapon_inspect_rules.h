#pragma once

namespace parazit {
constexpr int WeaponInspectDuration = 1500;
inline float WeaponInspectEase(float x) { return x * x * (3.f - 2.f * x); }

inline float WeaponInspectAmount(int now, int start) {
    const long long age = static_cast<long long>(now) - start;
    if (age < 0 || age >= WeaponInspectDuration) return 0.f;
    if (age < 450) return WeaponInspectEase(static_cast<float>(age) / 450.f);
    if (age <= 900) return 1.f;
    return WeaponInspectEase(static_cast<float>(WeaponInspectDuration - age) / 600.f);
}

inline bool WeaponInspectContinue(bool eligible, int weapon, int startedWeapon, int now, int start) {
    const long long age = static_cast<long long>(now) - start;
    return eligible && weapon == startedWeapon && age >= 0 && age < WeaponInspectDuration;
}
}
