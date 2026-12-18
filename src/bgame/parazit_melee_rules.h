#ifndef PARAZIT_MELEE_RULES_H
#define PARAZIT_MELEE_RULES_H

namespace parazit {

// Game-world units, health points and milliseconds; no new weapon identity.
constexpr int MeleeReach = 64;
constexpr int MeleeDamage = 25;
constexpr int MeleeCooldown = 800;
constexpr int MeleeWeaponLock = 650;
constexpr int MeleeSwingDuration = 360;

inline bool MeleeReady(bool used, int now, int last) {
    const long long age = static_cast<long long>(now) - last;
    return !used || age < 0 || age >= MeleeCooldown;
}

inline float MeleeSwingAmount(int now, int start) {
    const long long age = static_cast<long long>(now) - start;
    if (age < 0 || age >= MeleeSwingDuration) return 0.f;
    const float t = static_cast<float>(age) / MeleeSwingDuration;
    const float swing = t < .4f ? t / .4f : (1.f - t) / .6f;
    return swing * swing * (3.f - 2.f * swing);
}

} // namespace parazit
#endif
