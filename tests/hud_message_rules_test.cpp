#include "bgame/parazit_hud_message_rules.h"
#include <cstdlib>
#include <string>

using namespace parazit;

int main() {
    HudLayout layout;
    if (ParseHudLayout("1 2", layout) || layout.custom()) return EXIT_FAILURE;
    if (!ParseHudLayout("10 150 -2 400 -10 50000 100 80 7 0", layout) ||
        layout.position != 10 || layout.x != 100 || layout.y != 0 ||
        layout.scale != 200 || layout.opacity != 0 || layout.duration != 15000 ||
        layout.maxLines != 20 || layout.spacing != 48 || layout.alignment != 3 ||
        layout.enabled) return EXIT_FAILURE;
    if (ParseHudLayout("1 50 50 100 100 0 0 0 0 1 junk", layout) ||
        ParseHudLayout("9999999999999999999 50 50 100 100 0 0 0 0 1", layout))
        return EXIT_FAILURE;
    std::string wire = "2";
    for (int i = 0; i < HudCategoryCount; ++i) wire += " 8 50 50 75 90 5000 4 14 2 1";
    const auto policy = ParseHudPolicy(wire.c_str());
    if (policy.mode != 2 || policy.layouts[HudKillFeed].position != 8 ||
        policy.layouts[HudAnnouncement].scale != 75 ||
        ParseHudPolicy("").mode != 0 || ParseHudPolicy("2 8").mode != 0 ||
        ParseHudPolicy((wire + " 1").c_str()).mode != 0) return EXIT_FAILURE;
    for (float screenWidth : {640.f, 854.f, 1140.f}) {
        for (int pos = 1; pos <= 10; ++pos) {
            HudLayout v; v.position = pos;
            for (int row = 0; row < 3; ++row) {
                auto p = HudRow(v, screenWidth, 120.f, 16.f, 18.f, row, 3);
                if (p.x < 8 || p.x + 120 > screenWidth - 8 ||
                    p.y < 8 || p.y + 16 > 472) return EXIT_FAILURE;
            }
        }
        HudLayout v; v.position = 8;
        auto p = HudRow(v, screenWidth, 120.f, 16.f, 18.f, 0, 3);
        if (p.x != (screenWidth - 120.f) * .5f || p.y != 420.f) return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
