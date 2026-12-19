#pragma once

// Client presentation only: nearby, visible, existing impact events.
namespace parazit {
constexpr int SuppressionDurationMs = 800;
constexpr int SuppressionIntervalMs = 100;
constexpr float SuppressionRadius = 160.f;

inline float SuppressionImpactStrength(float distanceSquared) {
    const float radiusSquared = SuppressionRadius * SuppressionRadius;
    if (!(distanceSquared >= 0.f && distanceSquared < radiusSquared)) return 0.f;
    return 0.25f + 0.45f * (1.f - distanceSquared / radiusSquared);
}

inline float SuppressionLevel(int now, int last, float strength) {
    const long long age = static_cast<long long>(now) - last;
    if (!(strength > 0.f) || age < 0 || age >= SuppressionDurationMs) return 0.f;
    if (strength > 1.f) strength = 1.f;
    return strength * (1.f - static_cast<float>(age) / SuppressionDurationMs);
}

inline bool SuppressionCanRefresh(int now, int last, float strength) {
    const long long age = static_cast<long long>(now) - last;
    return !(strength > 0.f) || age < 0 || age >= SuppressionIntervalMs;
}

inline float SuppressionAfterImpact(float current, float impact) {
    if (!(impact > 0.f)) return current;
    if (!(current > 0.f)) current = 0.f;
    const float next = current + impact;
    return next > 1.f ? 1.f : next;
}
}
