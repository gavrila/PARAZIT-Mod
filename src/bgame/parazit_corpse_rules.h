#ifndef BGAME_PARAZIT_CORPSE_RULES_H
#define BGAME_PARAZIT_CORPSE_RULES_H

// Do not include C++ standard library headers here. This header is included
// after q_shared.h in game/cgame translation units, where ET's min()/max()
// macros conflict with <algorithm> and std::clamp on GCC/Linux.

namespace parazit {

// Entity-state field reuse marker for carrying death-animation elapsed time
// on ET_CORPSE. Legacy servers omit the marker; newer clients then retain the
// historical immediate final-frame behavior. This field is ignored by stock
// ET 2.60b and ET:Legacy clients for corpse entities.
static const int CORPSE_ANIM_TIME_MARKER = 0x5A000000;
static const int CORPSE_ANIM_TIME_MASK = 0x0000FFFF;
static const int CORPSE_ANIM_TIME_MAX = 60000;

inline int EncodeCorpseAnimationElapsed(int elapsedMs) {
    if (elapsedMs < 0) elapsedMs = 0;
    if (elapsedMs > CORPSE_ANIM_TIME_MAX) elapsedMs = CORPSE_ANIM_TIME_MAX;
    return CORPSE_ANIM_TIME_MARKER | elapsedMs;
}

inline bool DecodeCorpseAnimationElapsed(int encoded, int& elapsedMs) {
    if ((encoded & ~CORPSE_ANIM_TIME_MASK) != CORPSE_ANIM_TIME_MARKER) return false;
    const int value = encoded & CORPSE_ANIM_TIME_MASK;
    if (value > CORPSE_ANIM_TIME_MAX) return false;
    elapsedMs = value;
    return true;
}

struct CorpseAnimationFrame {
    int oldFrameIndex = 0;
    int frameIndex = 0;
    float backlerp = 0.0f;
    bool final = true;
};

// Continue a non-looping death animation from its recorded elapsed time, then
// hold the exact final frame. oldFrame/frame are indices relative to the
// animation's firstFrame (0 .. totalFrames-1).
inline CorpseAnimationFrame CalcCorpseAnimationFrame(int elapsedMs, int frameLerp,
                                                      int totalFrames, bool reversed) {
    CorpseAnimationFrame result;
    if (totalFrames <= 1 || frameLerp <= 0 || elapsedMs < 0) {
        result.final = true;
        result.oldFrameIndex = result.frameIndex = 0;
        return result;
    }
    const int totalMs = (totalFrames - 1) * frameLerp;
    if (elapsedMs >= totalMs) {
        result.final = true;
        result.oldFrameIndex = result.frameIndex = totalFrames - 1;
        return result;
    }
    const float exact = static_cast<float>(elapsedMs) / static_cast<float>(frameLerp);
    int current = static_cast<int>(exact);
    if (current < 0) current = 0;
    if (current >= totalFrames - 1) current = totalFrames - 2;
    const int next = current + 1;
    const float fraction = exact - static_cast<float>(current);
    result.final = false;
    if (reversed) {
        result.oldFrameIndex = totalFrames - 1 - current;
        result.frameIndex = totalFrames - 1 - next;
    } else {
        result.oldFrameIndex = current;
        result.frameIndex = next;
    }
    float clampedFraction = fraction;
    if (clampedFraction < 0.0f) clampedFraction = 0.0f;
    else if (clampedFraction > 1.0f) clampedFraction = 1.0f;
    result.backlerp = 1.0f - clampedFraction;
    return result;
}

inline int CorpseElapsedTime(int recordedElapsed, int localStartTime, int now) {
    if (recordedElapsed < 0) recordedElapsed = 0;
    const int delta = now - localStartTime;
    if (delta <= 0) return recordedElapsed;
    if (delta > CORPSE_ANIM_TIME_MAX - recordedElapsed) return CORPSE_ANIM_TIME_MAX;
    return recordedElapsed + delta;
}

} // namespace parazit

#endif // BGAME_PARAZIT_CORPSE_RULES_H
