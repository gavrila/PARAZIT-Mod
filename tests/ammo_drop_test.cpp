#include <game/parazit_ammo_drop_rules.h>

int main() {
    return !ParazitMagazineFits(30, 60, 30) ||
           ParazitMagazineFits(31, 60, 30) ||
           ParazitMagazineFits(60, 60, 30) ||
           ParazitMagazineFits(15, 60, 0) ||
           ParazitMagazineFits(-1, 60, 30) ||
           ParazitMagazineFits(0, -1, 30);
}
