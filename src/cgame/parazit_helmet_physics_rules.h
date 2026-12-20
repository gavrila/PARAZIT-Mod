#pragma once

namespace parazit {
constexpr int HelmetPhysicsLifetime = 12000;
constexpr float HelmetPhysicsBounce = 0.38f;
inline float HelmetBounceSpin(float speed, bool resting) {
    if (resting) return 0.f;
    const float damped = speed * .55f;
    return damped > -10.f && damped < 10.f ? 0.f : damped;
}
}
