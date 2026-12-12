#include <game/parazit_projectile_rules.h>
#include <cstdlib>

int main() {
    if (!ParazitCanThrowBackGrenade(1000, 1001, 1000, 90000.0f) ||
        ParazitCanThrowBackGrenade(1000, 1000, 999, 0.0f) ||
        ParazitCanThrowBackGrenade(1000, 2000, 1001, 0.0f) ||
        ParazitCanThrowBackGrenade(1000, 2000, 1000, 90001.0f) ||
        ParazitGrenadeKickCooldown(-1) != 0 ||
        ParazitGrenadeKickCooldown(500) != 500 ||
        ParazitGrenadeKickCooldown(6000) != 5000) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
