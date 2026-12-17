#pragma once

// Keep HUD calculations independent of rendering and network layout.
namespace parazit_hud {

constexpr int HealthCapacity(int maxHealth, bool medicBonus) {
    if (maxHealth <= 0) return 0;
    // The server truncates the stock medic regeneration cap to an integer.
    return medicBonus ? static_cast<int>(maxHealth * 1.12f) : maxHealth;
}

constexpr int HealthPercent(int health, int capacity) {
    if (health <= 0 || capacity <= 0) return 0;
    if (health >= capacity) return 100;
    return static_cast<int>(100LL * health / capacity);
}

// Construction completes at 250 server progress units, not at 255.
// Values come from HINT_CONSTRUCTIBLE, never the MG42 repair-health hint.
constexpr int ConstructionPercent(int progress) {
    return progress <= 0 ? 0 : progress >= 250 ? 100 : progress * 100 / 250;
}

// MG repair completes at 255 accumulated repair units, not restored MG HP.
constexpr int RepairPercent(int progress) {
    return progress <= 0 ? 0 : progress >= 255 ? 100 : progress * 100 / 255;
}
static_assert(RepairPercent(0) == 0);
static_assert(RepairPercent(128) == 50);
static_assert(RepairPercent(254) == 99);
static_assert(RepairPercent(255) == 100);

// The server packs one wrapping four-bit counter per hit region. Use the
// existing enemy-hit notification only; a change is not a kill or damage value.
enum class HitmarkerKind { None, Body, Head };
constexpr HitmarkerKind HitmarkerFromCounters(int previous, int current) {
    if ((previous & 0x000f) != (current & 0x000f)) return HitmarkerKind::Head;
    if ((previous & 0xfff0) != (current & 0xfff0)) return HitmarkerKind::Body;
    return HitmarkerKind::None;
}
constexpr int HitmarkerDuration(int value) {
    return value < 100 ? 100 : value > 750 ? 750 : value;
}
static_assert(HitmarkerFromCounters(0, 0) == HitmarkerKind::None);
static_assert(HitmarkerFromCounters(0x000f, 0) == HitmarkerKind::Head);
static_assert(HitmarkerFromCounters(0x00f0, 0) == HitmarkerKind::Body);
static_assert(HitmarkerFromCounters(0, 0x0101) == HitmarkerKind::Head);
static_assert(HitmarkerDuration(0) == 100);
static_assert(HitmarkerDuration(10000) == 750);

// The authoritative playerstate describes the incoming vector, not an attacker
// position. Reverse its yaw to indicate the source sector. Near-vertical and
// world damage have no reliable horizontal direction.
constexpr int DamageSourceYaw(int yaw, int pitch) {
    if (yaw < 0 || yaw > 255 || pitch < 0 || pitch > 255 ||
        (yaw == 255 && pitch == 255) ||
        (pitch >= 56 && pitch <= 72) || (pitch >= 184 && pitch <= 200)) return -1;
    return (yaw + 128) % 256;
}
// Sector 0 is front, 1 front-left, 2 left, ..., 7 front-right.
constexpr int DamageSector(int sourceYaw, int viewYaw) {
    return sourceYaw < 0 || sourceYaw > 255 || viewYaw < 0 || viewYaw > 255
        ? -1 : ((sourceYaw - viewYaw + 272) % 256) / 32;
}
constexpr int DamageIndicatorDuration(int value) {
    return value < 150 ? 150 : value > 1500 ? 1500 : value;
}
constexpr int DamageIndicatorPercent(int value, int low, int high) {
    return value < low ? low : value > high ? high : value;
}
static_assert(DamageSourceYaw(128, 0) == 0);
static_assert(DamageSourceYaw(255, 255) == -1);
static_assert(DamageSourceYaw(0, 64) == -1);
static_assert(DamageSector(0, 0) == 0);
static_assert(DamageSector(64, 0) == 2);
static_assert(DamageSector(128, 0) == 4);
static_assert(DamageSector(192, 0) == 6);
static_assert(DamageSector(255, 0) == 0);
static_assert(DamageSector(0, 64) == 6);
static_assert(DamageIndicatorDuration(0) == 150);
static_assert(DamageIndicatorDuration(2000) == 1500);

static_assert(HealthCapacity(125, true) == 140);
static_assert(HealthCapacity(125, false) == 125);
static_assert(HealthPercent(25, 100) == 25);
static_assert(HealthPercent(150, 100) == 100);
static_assert(HealthPercent(25, 0) == 0);
static_assert(ConstructionPercent(0) == 0);
static_assert(ConstructionPercent(125) == 50);
static_assert(ConstructionPercent(249) == 99);
static_assert(ConstructionPercent(255) == 100);

} // namespace parazit_hud
