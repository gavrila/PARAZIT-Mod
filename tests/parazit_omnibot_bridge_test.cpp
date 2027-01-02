// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#include "../src/omnibot/common/BotExports.h"
#include <cassert>
#include <cstring>
#include <string>
#include <iostream>

void Omnibot_Load_PrintMsg(const char*) {}
void Omnibot_Load_PrintErr(const char*) {}

int main(int argc, char** argv) {
    assert(argc == 2);
    KeyVals kv;
    const char* text = nullptr;
    for (int i = 0; i < 1000; ++i) {
        const auto value = std::to_string(i);
        assert(kv.SetString("tag", value.c_str()));
        assert(kv.GetString("TAG", text) && value == text);
    }
    assert(kv.SetString("tag", text));
    assert(kv.GetString("tag", text) && !std::strcmp(text, "999"));
    assert(kv.SetString("tag", ""));
    assert(kv.SetString("other", "kept"));
    assert(kv.GetString("tag", text) && !*text);
    assert(kv.GetString("other", text) && !std::strcmp(text, "kept"));
    assert(kv.SetString("tag", nullptr));
    assert(!kv.SetString(nullptr, "bad"));
    assert(!kv.SetInt("", 1));
    assert(!kv.SetInt(std::string(KeyVals::MaxArgLength, 'x').c_str(), 2));
    int value = 77;
    assert(!kv.GetInt("tag", value) && value == 77);
    assert(!kv.GetInt(nullptr, value));
    assert(kv.SetInt("tag", 15) && kv.GetInt("tag", value) && value == 15);
    assert(!kv.GetString("tag", text));
    assert(kv.SetString("tag", std::string(500, 'a').c_str()));
    assert(kv.GetString("tag", text) && std::strlen(text) == KeyVals::MaxStringLength - 1);
    assert(!kv.SetVector("vec", static_cast<const float*>(nullptr)));
    assert(kv.SetVector("vec", 1.f, 2.f, 3.f));
    assert(!kv.GetVector("vec", static_cast<float*>(nullptr)));
    float vec[3]{};
    assert(kv.GetVector("vec", vec) && vec[2] == 3.f);
    obUserData data;
    kv.GetKV(-1, text, data);
    assert(data.IsNone() && !*text);
    kv.GetKV(KeyVals::MaxArgs, text, data);
    assert(data.IsNone() && !*text);

    kv.Reset();
    for (int i = 0; i < KeyVals::MaxArgs; ++i) {
        const auto key = std::to_string(i);
        assert(kv.SetString(key.c_str(), ""));
    }
    assert(!kv.SetString("overflow", "no"));
    assert(kv.SetString("0", "updated"));
    assert(kv.GetString("0", text) && !std::strcmp(text, "updated"));
    kv.Reset();
    assert(!kv.GetString("0", text));
    assert(kv.SetString("new", "value"));

    assert(!std::strcmp(Omnibot_FixPath(nullptr), ""));
    assert(!std::strcmp(Omnibot_FixPath("/"), "/"));
    assert(!std::strcmp(Omnibot_FixPath("/abc///"), "/abc"));
    assert(!std::strcmp(Omnibot_FixPath("C:\\"), "C:/"));
    assert(!std::strcmp(Omnibot_FixPath("C:\\abc\\"), "C:/abc"));
    // The test libraries are intentionally minimal ABI fixtures, not Omni-Bot.
    assert(Omnibot_LoadLibrary(1, "mock_incomplete", argv[1]) == BOT_ERROR_BAD_INTERFACE);
    assert(!IsOmnibotLoaded() && !g_BotFunctions.pfnUpdate);
    assert(Omnibot_LoadLibrary(1, "mock_noexport", argv[1]) == BOT_ERROR_CANTGETBOTFUNCTIONS);
    assert(!IsOmnibotLoaded());
    for (int i = 0; i < 20; ++i) {
        assert(Omnibot_LoadLibrary(1, "mock_good", argv[1]) == BOT_ERROR_NONE);
        assert(IsOmnibotLoaded() && g_BotFunctions.pfnUpdate);
        assert(Omnibot_LoadLibrary(1, "mock_good", argv[1]) == BOT_ERROR_NONE);
        g_BotFunctions.pfnUpdate();
        g_BotFunctions.pfnShutdown();
        Omnibot_FreeLibrary();
        assert(!IsOmnibotLoaded() && !g_BotFunctions.pfnUpdate);
        assert(!*Omnibot_GetLibraryPath());
        Omnibot_FreeLibrary();
    }
    std::cout << "PASS: Omni-Bot key storage and 20 mock library load/unload cycles\n";
}
