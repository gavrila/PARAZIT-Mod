#include "bgame/parazit_420_rules.h"
#include "bgame/parazit_tactical_icon_rules.h"
#include "game/parazit_ai_420_content.h"
#include "game/parazit_ai_rotation.h"
#include <deque>
#include <cassert>
#include <string>
int main() {
    assert(parazit_420::TacticalSendDue(true, 101, 100));
    assert(!parazit_420::TacticalSendDue(false, 499, 0));
    assert(parazit_420::TacticalSendDue(false, 500, 0));
    assert(parazit_420::TacticalSendDue(false, 0, 1000));

    using namespace parazit_tactical;
    Player sender{Team::Allies,Role::Soldier,true,true,false,false};
    Player viewer{Team::Allies,Role::Medic,true,true,false,false};
    auto allowed=[&](Icon icon, bool sight=false) {
        return recipientAllowed(icon,sender,viewer,false,false,true,true,sight,true);
    };
    assert(voiceIcon("Medic")==static_cast<int>(Icon::NeedMedic));
    assert(voiceIcon("NeedAmmo")==static_cast<int>(Icon::NeedAmmo));
    assert(allowed(Icon::NeedMedic));
    assert(!allowed(Icon::NeedAmmo));
    viewer.role=Role::FieldOps;
    assert(allowed(Icon::NeedAmmo));
    assert(!allowed(Icon::NeedMedic));
    viewer.team=Team::Axis;
    assert(!allowed(Icon::NeedAmmo,true));
    assert(parazit_420::KickDamage(true,true,50,false,50)==0);
    assert(parazit_420::KickDamage(false,true,70,false,0)==50);
    assert(parazit_420::KickCooldown(100)==500);
    using namespace parazit::ai420;
    for(int l=0;l<LanguageCount;++l) {
        auto lng=static_cast<Lang>(l);
        for(int e=0;e<EventCount;++e) {
            assert(std::string(EventClause(lng,static_cast<Event420>(e))).size()>3);
        }
        for(int i=0;i<WelcomeCategoryCount;++i) {
            auto msg=WelcomeCategoryText(lng,static_cast<WelcomeCategory>(i));
            assert(std::string(msg).find("{PLAYER_NAME}")!=std::string::npos);
        }
    }
    // Localized level openers never inject English emphasis into other locales.
    for (int l = 1; l < LanguageCount; ++l) {
        const auto lng = static_cast<Lang>(l);
        for (unsigned v = 0; v < 6; ++v) {
            const std::string opener = LevelOpener(lng, 3, v);
            assert(opener.find("seriously") == std::string::npos);
            assert(opener.find(" again") == std::string::npos);
            assert(opener.find("again!") == std::string::npos);
        }
    }
    assert(LevelOpener(Lang::Romanian, 3, 1).find("serios") != std::string::npos);
    assert(LevelOpener(Lang::Romanian, 3, 2).find("iar!") != std::string::npos);
    assert(SelectWelcomeCategory(true,0,false,false,0,20)==WelcomeCategory::ExperiencedPlayer);
    std::deque<std::string> history{"old", "new", "newest"};
    assert(RecentAge(history, "old") == 2);
    assert(RecentAge(history, "missing") == Unseen);
    const std::array<std::string, 4> variants{"newest", "new", "old", "missing"};
    const auto age = [&](unsigned i) { return RecentAge(history, variants[i]); };
    assert(LeastRecentVariant(4, age) == 3);
    assert(LeastRecentVariant(3, age) == 2);
    // Saturated small catalogs rotate rather than repeat the same fallback.
    for (int i = 0; i < 20; ++i) {
        const auto chosen = LeastRecentVariant(3, age);
        assert(variants[chosen] != history.back());
        history.push_back(variants[chosen]);
        history.pop_front();
    }
    assert(LeastRecentVariant(4, [](unsigned) { return Unseen; }) == 0);
    WelcomeFacts facts; facts.playerName="^1Gavrila";
    assert(RenderWelcome("Hi {PLAYER_NAME}",facts).find("^1Gavrila^7")!=std::string::npos);
}
