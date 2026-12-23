#ifndef BGAME_PARAZIT_MOLOTOV_RULES_H
#define BGAME_PARAZIT_MOLOTOV_RULES_H

namespace parazit {

// Visual-only Molotov presentation constants. The flame deliberately exceeds
// the Engineer Bomb fuse visual: 1.75x is inside the approved 1.5-2x range.
static const float MOLOTOV_FLAME_SCALE = 1.75f;
static const float MOLOTOV_HELD_MODEL_RADIUS = 5.55f;
static const float MOLOTOV_MISSILE_MODEL_RADIUS = 8.8f;
static const int MOLOTOV_SMOKE_PUFFS = 2;
static const int MOLOTOV_SMOKE_CYCLE_MS = 1400;

struct MolotovSmokePuff {
    float rise;
    float radius;
    int alpha;
};

inline float MolotovFlameScale() {
    return MOLOTOV_FLAME_SCALE;
}

inline float MolotovFuseBaseRadius(float bombBaseRadius) {
    return bombBaseRadius * MOLOTOV_FLAME_SCALE;
}

inline MolotovSmokePuff CalcMolotovSmokePuff(int index, int timeMs) {
    if (timeMs < 0) timeMs = 0;
    int slot = index % MOLOTOV_SMOKE_PUFFS;
    if (slot < 0) slot += MOLOTOV_SMOKE_PUFFS;
    const int offset = slot * (MOLOTOV_SMOKE_CYCLE_MS / MOLOTOV_SMOKE_PUFFS);
    const int phase = (timeMs + offset) % MOLOTOV_SMOKE_CYCLE_MS;
    const float progress = static_cast<float>(phase) / static_cast<float>(MOLOTOV_SMOKE_CYCLE_MS);
    MolotovSmokePuff puff;
    puff.rise = 0.35f + progress * 3.1f;
    puff.radius = 0.55f + progress * 1.85f;
    float fade = (1.0f - progress);
    if (fade > 0.75f) fade = 0.75f + (fade - 0.75f) * 0.4f;
    puff.alpha = static_cast<int>(fade * 86.0f);
    if (puff.alpha < 0) puff.alpha = 0;
    if (puff.alpha > 110) puff.alpha = 110;
    return puff;
}

} // namespace parazit

#endif // BGAME_PARAZIT_MOLOTOV_RULES_H
