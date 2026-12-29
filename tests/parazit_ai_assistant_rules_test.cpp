#include "../src/game/parazit_ai_assistant_rules.h"
#include "../src/game/parazit_ai_chat_rules.h"
#include "../src/bgame/parazit_ai_hud.h"
#include <cassert>
using namespace parazit::assistant;
int main(){
    assert(Parse("hello !ai").route==Route::None);
    assert(Parse("!airstrike").route==Route::None);
    assert(Parse("!Aihelp RO").language==Language::Romanian);
    assert(Parse("!ai pl jak ustawic fps").language==Language::Polish);
    assert(Parse("!ai cum modific FOV-ul?").language==Language::Romanian);
    auto fps=Parse("!ai Cum arat FPS-ul?");assert(FindFact(fps)&&std::string(FindFact(fps)->key)=="cg_drawFPS");
    assert(FindFact(Parse("!aicvar cg_fov")));
    assert(!FindFact(Parse("!aibind cg_fov")));
    assert(!FindFact(Parse("!aicvar rconpassword")));
    assert(!FindFact(Parse("!ai supersfps")));
    assert(Parse("!ai foo;quit").text.empty());
    assert(Parse("!ai foo\nbar").text.empty());
    assert(Parse("!ai ^1fake").text.empty());
    assert(Parse("!ai "+std::string(129,'x')).text.empty());
    assert(Parse("!aimap").route==Route::Map);
    assert(Parse("!aiobjective").route==Route::Objective);
    assert(Parse("!aifunny").route==Route::Funny);
    assert(FindMap("what are the objectives on radar?") &&
           std::string(FindMap("what are the objectives on radar?")->key) == "radar");
    const auto version = Parse("!ai version");
    const auto* versionFact = FindFact(version);
    assert(versionFact && std::string(versionFact->key) == "version");
    const auto hud = Parse("!ai how do i change hud");
    const auto* hudFact = FindFact(hud);
    assert(hudFact && hudFact->topic == Topic::Guide && std::string(hudFact->key) == "hud");
    assert(FindFact(Parse("!aicvar fps")) &&
           std::string(FindFact(Parse("!aicvar fps"))->key) == "cg_drawFPS");
    assert(FindFact(Parse("!aibind beer")) == nullptr);
    assert(FindFact(Parse("!aifunny beer")) &&
           FindFact(Parse("!aifunny beer"))->topic == Topic::Command);
    assert(IsRoleId("F") && !IsRoleId("G") && SelectedRole("F") == Role::None);
    SelectionCache cache;
    assert(cache.Get("medic question",1000)==0);
    cache.Put("medic question",'A',1000);
    assert(cache.Get("medic question",2000)=='A');
    assert(cache.Get("medic question",1000+SelectionCache::TtlMs)==0);
    cache.Put("bad",'Z',1000); assert(cache.Get("bad",1000)==0);
    cache.Put("medic question",'B',3000); assert(cache.Get("medic question",3001)=='B');
    cache.Clear(); assert(cache.Get("medic question",3001)==0);
    assert(DetectRole("who can revive?")==Role::Medic);
    assert(DetectRole("engineer")==Role::Engineer);
    assert(DetectRole("ammo")==Role::FieldOps);
    assert(NeedsClassSelection("which class should i choose?"));
    assert(!NeedsClassSelection("what is rconpassword?"));
    assert(SelectedRole("A")==Role::Medic&&SelectedRole("B")==Role::Engineer);
    for(auto invalid:{"F","AB","A;quit","a","","A "})assert(SelectedRole(invalid)==Role::None);
    assert(RoleAnswer(Role::Medic,Language::English).find("syringe")!=std::string::npos);
    for (auto lang : {Language::English, Language::Romanian, Language::Hungarian, Language::Polish})
        for (auto role : {Role::Medic, Role::Engineer, Role::FieldOps, Role::CovertOps, Role::Soldier}) {
            assert(!RoleAnswer(role, lang).empty());
            assert(Unknown(lang) != Unknown(Language::English) || lang == Language::English);
        }
    assert(Parse("!ai ro care clasa?").language == Language::Romanian);
    assert(Parse("!ai hu melyik osztaly?").language == Language::Hungarian);
    assert(Parse("!ai pl klasa dla mnie?").language == Language::Polish);
    assert(Parse("!ai en which class?").language == Language::English);
    assert(DetectLanguage("the server is what", Language::Romanian) == Language::English);
    assert(DetectLanguage("care este rezultatul pentru mine", Language::English) == Language::Romanian);
    bool calc = false;
    assert(CalculateAnswer("what is 2+2*3?", Language::English, calc) == "Result: 2+2*3 = 8" && calc);
    assert(CalculateAnswer("calculeaza (10-4)/4", Language::Romanian, calc) == "Rezultat: (10-4)/4 = 1.5" && calc);
    assert(CalculateAnswer("oblicz 2^8", Language::Polish, calc) == "Wynik: 2^8 = 256" && calc);
    assert(!CalculateAnswer("1/0", Language::English, calc).empty() && calc);
    calc = false; assert(CalculateAnswer("what is love", Language::English, calc).empty() && !calc);
    assert(ChatFallback(Language::English, "tell me a joke").find("programmers") != std::string::npos);
    assert(!ChatFallback(Language::Romanian, "hello").empty());
    std::string hist[4] = {"User: hi\nAssistant: hello", "User: who are you\nAssistant: PARAZIT AI"};
    const auto prompt = BuildGeneralPrompt("and a joke?", Language::English, 2, hist, 2);
    assert(prompt.find("Answer in English") == 0 && prompt.find("who are you") != std::string::npos && prompt.size() <= 420);
    assert(ChatCacheKey("  Tell  ME a joke? ", Language::English) == ChatCacheKey("tell me a joke", Language::English));
    assert(ChatCacheKey("tell me a joke", Language::English) != ChatCacheKey("tell me a joke", Language::Romanian));
    assert(AsksMemoryRecall(Lower("What word did I ask you to remember?")));
    assert(AsksMemoryRecall(Lower("Iti amintesti ce cuvant?")));
    assert(AsksMemoryRecall(Lower("Emlkszel mit mondtam?")));
    assert(AsksMemoryRecall(Lower("Pamietasz co mowilem?")));
    assert(!AsksMemoryRecall(Lower("remember this word: bluefalcon")));
    assert(ExtractRememberedWord("remember this word: bluefalcon") == "bluefalcon");
    assert(ExtractRememberedWord("my lucky number is 77.") == "my lucky number is 77");
    assert(ParseAvailability("")==Availability::Off&&ParseAvailability("20")==Availability::Off);
    assert(ParseAvailability("1")==Availability::Help&&ParseAvailability("2")==Availability::Online);
    assert(PanelFits(152)&&!PanelFits(300)&&!PanelFits(-1));
    HudInfo hudInfo;
    assert(!ParseHudInfo("",hudInfo));
    assert(!ParseHudInfo("1 60 1000 1000",hudInfo));
    assert(ParseHudInfo("0 60 1000 1000 700",hudInfo)&&!hudInfo.enabled&&HudVisibilityAlpha(hudInfo,2000)==0.f);
    assert(ParseHudInfo("1 60 1000 1000 700",hudInfo)&&hudInfo.enabled&&hudInfo.scaleMilli==700);
    assert(HudVisibilityAlpha(hudInfo,1000)==1.f);
    assert(HudVisibilityAlpha(hudInfo,59000)==1.f);
    assert(HudVisibilityAlpha(hudInfo,60500)>0.49f&&HudVisibilityAlpha(hudInfo,60500)<0.51f);
    assert(HudVisibilityAlpha(hudInfo,61000)==0.f);
    assert(HudVisibilityAlpha(hudInfo,121000)==0.f);
    assert(ParseHudInfo("1 0 1000 1000 700",hudInfo)&&HudVisibilityAlpha(hudInfo,999999)==1.f);
    assert(ParseHudInfo("1 60 0 1000 700",hudInfo)&&HudVisibilityAlpha(hudInfo,60999)==1.f&&HudVisibilityAlpha(hudInfo,61000)==0.f);
    assert(ParseHudInfo("1 60 1000 -1 700",hudInfo)&&HudVisibilityAlpha(hudInfo,2000)==0.f);
    assert(ParseHudInfo("1 -5 -5 1000 700",hudInfo)&&hudInfo.durationSeconds==0&&hudInfo.fadeMs==0);
    assert(ParseHudInfo("1 999999 999999 1000 9999",hudInfo)&&hudInfo.durationSeconds==HudMaxDurationSeconds&&hudInfo.fadeMs==HudMaxFadeMs&&hudInfo.scaleMilli==HudMaxScaleMilli);
    assert(ParseHudInfo("1 60 1000 1000 10",hudInfo)&&hudInfo.scaleMilli==HudMinScaleMilli);
}
