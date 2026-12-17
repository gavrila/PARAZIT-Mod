#pragma once

#include <cstdint>

namespace parazit {

struct PopupVisual {
    float alpha;
    float offsetX;
};

inline int KillFeedAnimationDuration(int value) {
    return value < 80 ? 80 : value > 600 ? 600 : value;
}

inline float PopupClamp01(float value) {
    return value < 0.f ? 0.f : value > 1.f ? 1.f : value;
}

inline float PopupEase(float t) {
    t = PopupClamp01(t);
    return t * t * (3.f - 2.f * t);
}

// Use the existing popup timestamps and lifetime, not a second event queue.
// This also defines the zero-fade case without division by zero.
inline PopupVisual PopupAppearance(int now, int start, int holdMs, int fadeMs,
                                   bool animatedDeath, int animationMs) {
    const std::int64_t age = static_cast<std::int64_t>(now) - start;
    const int hold = holdMs > 0 ? holdMs : 0;
    const int fade = fadeMs > 0 ? fadeMs : 0;
    const std::int64_t pastHold = age - hold;
    const float opacity = pastHold <= 0 ? 1.f :
        fade > 0 ? PopupClamp01(1.f - static_cast<float>(pastHold) / fade) : 0.f;
    PopupVisual visual = { opacity, 0.f };
    // A clock reset/seek must not leave the popup transparent or slide it.
    if (!animatedDeath || age < 0 || opacity <= 0.f)
        return visual;

    int entryMs = KillFeedAnimationDuration(animationMs);
    const int available = hold > 0 ? hold : fade;
    if (entryMs > available) entryMs = available;
    if (entryMs > 0 && age < entryMs) {
        const float eased = PopupEase(static_cast<float>(age) / entryMs);
        // Keep a newly visible row readable even with a very fast popup queue.
        visual.alpha *= .25f + .75f * eased;
        visual.offsetX = 12.f * (1.f - eased);
    } else if (pastHold > 0 && fade > 0) {
        visual.offsetX = 8.f * PopupEase(1.f - opacity);
    }
    return visual;
}

} // namespace parazit
