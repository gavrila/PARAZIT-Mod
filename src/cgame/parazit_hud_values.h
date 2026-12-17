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
