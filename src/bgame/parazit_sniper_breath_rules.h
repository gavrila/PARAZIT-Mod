#ifndef PARAZIT_SNIPER_BREATH_RULES_H
#define PARAZIT_SNIPER_BREATH_RULES_H

namespace parazit {

// Fictional game stamina and spread recovery. No change to weapon damage,
// minimum scope sway, projectile direction formulas, or the wire format.
constexpr int BreathStaminaPerMs = 5;
constexpr int BreathMinimumStamina = 50;
inline bool BreathAvailable(int stamina) { return stamina >= BreathMinimumStamina; }
inline int BreathRemaining(int stamina, int elapsedMs) {
    if (stamina <= 0) return 0;
    if (elapsedMs <= 0) return stamina;
    const long long remaining = static_cast<long long>(stamina) -
        static_cast<long long>(elapsedMs) * BreathStaminaPerMs;
    return remaining > 0 ? static_cast<int>(remaining) : 0;
}
inline float BreathRecoveryMultiplier(bool requested, int stamina) {
    return requested && BreathAvailable(stamina) ? 2.f : 1.f;
}

} // namespace parazit
#endif
