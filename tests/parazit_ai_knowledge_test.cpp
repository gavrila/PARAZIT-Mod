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
    for (const auto& fact : Facts) for (const auto* answer : fact.answer) {
        const std::string line(answer);
        assert(!line.empty() && line.size() <= 120);
        for (unsigned char c : line) assert(c >= 32 && c < 127 && c != '"' && c != '\\' && c != ';');
    }
    std::cout << "PASS: curated multilingual knowledge, exact key matching, read-only output\n";
}
