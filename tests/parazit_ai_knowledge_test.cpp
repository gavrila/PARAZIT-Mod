#include "../src/game/parazit_ai_knowledge.h"
#include <cassert>
#include <iostream>

using namespace parazit::ai::knowledge;
int main() {
    assert(Answer(Topic::ClientCvar, "CG_DrawFPS", Language::Romanian) ==
           "Arata FPS: /seta cg_drawFPS 1. Oprit: 0.");
    assert(Find(Topic::ServerCvar, "cg_drawFPS") == nullptr);
    assert(Find(Topic::ClientCvar, "auth_rconPassword") == nullptr);
    assert(Find(Topic::ServerCvar, "rconpassword") == nullptr);
    assert(Find(Topic::ClientCvar, "cg_drawFPS;quit") == nullptr);
    assert(Find(Topic::ClientCvar, "cg_drawFPS anything") == nullptr);
    assert(Find(Topic::ClientCvar, "cg_drawFPS\n") == nullptr);
    assert(Answer(Topic::ServerCvar, "g_parazitFunnyBotLanguage", Language::Polish).find("5 mieszane") != std::string::npos);
    assert(Answer(Topic::Bind, "playdead", Language::English).find("P for Play Dead") != std::string::npos);
    assert(Answer(Topic::Config, "backup", Language::English).find("/writeconfig") != std::string::npos);
    assert(Answer(Topic::Bind, "secret", static_cast<Language>(100)).empty());
    // Generated source-verified catalog: classes, weapons, maps, commands,
    // guides, features, version and public CVAR registrations.
    assert(Answer(Topic::Class, "medic", Language::English).find("syringe") != std::string::npos);
    assert(Answer(Topic::Weapon, "panzerfaust", Language::English).find("anti-tank") != std::string::npos);
    assert(Answer(Topic::Map, "radar", Language::English).find("radar") != std::string::npos);
    assert(Answer(Topic::Version, "version", Language::English).find("PARAZIT-Mod") != std::string::npos);
    assert(Answer(Topic::Guide, "fps", Language::Romanian).find("cg_drawFPS") != std::string::npos);
    assert(Find(Topic::ClientCvar, "cg_parazitAIAssistantHUD") != nullptr);
    assert(Find(Topic::ServerCvar, "g_parazitAIAssistant") != nullptr);
    assert(Find(Topic::ServerCvar, "g_unknown_public_cvar") == nullptr);
    // Deterministic, localized offline fallback for unknown keys (no model call).
    assert(Answer(Topic::ClientCvar, "cg_unknown", Language::English) ==
           "No verified public help entry for that setting.");
    assert(Answer(Topic::ClientCvar, "cg_unknown", Language::Romanian) ==
           "Nu exista o intrare publica verificata pentru aceasta setare.");
    assert(Answer(Topic::ServerCvar, "g_unknown", Language::Hungarian) ==
           "Ehhez a beallitashoz nincs ellenorzott nyilvanos leiras.");
    assert(Answer(Topic::Bind, "unknown", Language::Polish) ==
           "Brak zweryfikowanego publicznego opisu tego ustawienia.");
    // Every curated fact is addressable case-insensitively in all four languages.
    for (const auto& fact : Facts) for (const auto language : {Language::English, Language::Romanian,
                                                               Language::Hungarian, Language::Polish})
        assert(Answer(fact.topic, fact.key, language) == fact.answer[static_cast<std::size_t>(language)]);
    for (const auto& fact : Facts) for (const auto* answer : fact.answer) {
        const std::string line(answer);
        assert(!line.empty() && line.size() <= 120);
        for (unsigned char c : line) assert(c >= 32 && c < 127 && c != '"' && c != '\\' && c != ';');
    }
    std::cout << "PASS: curated multilingual knowledge, exact key matching, read-only output\n";
}
