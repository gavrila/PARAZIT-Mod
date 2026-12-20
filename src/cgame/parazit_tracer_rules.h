#pragma once
namespace parazit {
inline bool TracerLengthValid(float length) { return length > 0.f && length <= 8192.f; }
inline bool TracerWidthValid(float width) { return width > 0.f && width <= 64.f; }
inline int TracerTravelMs(float distance, float speed) {
    if (!(distance > 0.f && distance <= 131072.f && speed > 0.f && speed <= 100000.f)) return 0;
    const float ms = 1000.f * distance / speed;
    return ms >= 1.f && ms <= 10000.f ? static_cast<int>(ms) : 0;
}
}
