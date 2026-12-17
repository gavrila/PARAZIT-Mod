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
