#include "../src/game/parazit_ai_assistant_rules.h"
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
    assert(DetectRole("who can revive?")==Role::Medic);
    assert(DetectRole("engineer")==Role::Engineer);
    assert(DetectRole("ammo")==Role::FieldOps);
    assert(NeedsClassSelection("which class should i choose?"));
    assert(!NeedsClassSelection("what is rconpassword?"));
    assert(SelectedRole("A")==Role::Medic&&SelectedRole("B")==Role::Engineer);
    for(auto invalid:{"F","AB","A;quit","a","","A "})assert(SelectedRole(invalid)==Role::None);
    assert(RoleAnswer(Role::Medic,Language::English).find("syringe")!=std::string::npos);
    assert(ParseAvailability("")==Availability::Off&&ParseAvailability("20")==Availability::Off);
    assert(ParseAvailability("1")==Availability::Help&&ParseAvailability("2")==Availability::Online);
    assert(PanelFits(152)&&!PanelFits(300)&&!PanelFits(-1));
}
