// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#include <bgame/impl.h>
#include <omnibot/et/g_etbot_interface.h>
#include <omnibot/common/BotExports.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

extern bool g_IsOmnibotLoaded;
extern void Bot_Util_CheckForGoalEntity(GameEntity);

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

int main() {
    check(!IsBot(nullptr), "null player is not a bot");
    gentity_t entity{};
    std::string name = "the bridge-##((!";
    entity.track = name.data();
    check(std::strcmp(_GetEntityName(&entity), "bridge_") == 0,
          "consecutive punctuation is removed and separator retained");
    name = std::string(254, 'a') + "!";
    entity.track = name.data();
    check(std::strlen(_GetEntityName(&entity)) == 254,
          "terminal punctuation at buffer boundary does not advance beyond NUL");
    name = "!!!";
    entity.track = name.data();
    check(std::strcmp(_GetEntityName(&entity), "") == 0, "punctuation-only name");
    check(_GetEntityName(nullptr) == nullptr, "missing entity name");

    // Exercise the actual game callback without a live external bot DLL.
    g_IsOmnibotLoaded = true;
    Bot_Util_CheckForGoalEntity(GameEntity());
    Bot_Util_CheckForGoalEntity(GameEntity(MAX_GENTITIES, 0));
    Bot_Util_CheckForGoalEntity(GameEntity(1, 123));
    g_IsOmnibotLoaded = false;
    std::puts("PASS: Omni-Bot goal name boundaries and stale entity callbacks");
}
