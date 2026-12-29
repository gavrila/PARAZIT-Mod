#include "../src/game/parazit_ai_human.h"
#include <cassert>
#include <iostream>
#include <set>
#include <string>

using namespace parazit::aihuman;

static void CheckAscii(const std::string& text) {
    assert(!text.empty());
    assert(text.size() <= 220);
    for (unsigned char c : text) assert(c >= 32 && c < 127);
}

int main() {
    std::set<std::string> keys, cvars;
    for (int i = 0; i < SystemCount; ++i) {
        const auto system = static_cast<System>(i);
        keys.insert(SystemKey(system));
        cvars.insert(SystemCvar(system));
        assert(SystemKey(system) != std::string("unknown"));
        assert(SystemCvar(system)[0] == 'g');
    }
    assert(keys.size() == static_cast<std::size_t>(SystemCount));
    assert(cvars.size() == static_cast<std::size_t>(SystemCount));
    assert(AllSystems == ((1u << 20) - 1u));

    // Each system is independently selectable by its own bit.
    for (int i = 0; i < SystemCount; ++i) {
        State state;
        state.systems = 1u << i;
        state.initialized = true;
        CountEnabled(state);
        assert(state.enabledCount == 1);
        for (int j = 0; j < SystemCount; ++j)
            assert(Enabled(state, static_cast<System>(j)) == (i == j));
    }

    State state;
    StartMap(state, 1234, AllSystems);
    assert(state.initialized && state.enabledCount == SystemCount && state.mapNumber == 1);
    for (int slot = 0; slot < 4; ++slot) InitBot(state, slot, slot * 3, 100);
    for (int slot = 0; slot < 4; ++slot) {
        const auto& t = state.bots[slot].traits;
        for (int v : {t.aggression, t.sociability, t.caution, t.loyalty, t.humor, t.focus})
            assert(v >= 0 && v <= 100);
        assert(state.bots[slot].initialized);
    }
    assert(TraitsForPersonality(0, 1).aggression != TraitsForPersonality(7, 1).aggression ||
           TraitsForPersonality(0, 1).caution != TraitsForPersonality(7, 1).caution);
    const int oldHumor = state.bots[0].traits.humor;
    StartMap(state, 999, AllSystems);
    assert(state.mapNumber == 2);
    assert(state.bots[0].initialized && state.bots[0].traits.humor == oldHumor);
    assert(state.totalKills == 0 && state.storyReady == false);

    // Core event outcomes update profiles, bounded traits and suggestions.
    Outcome kill = OnKill(state, 0, 1, true, true, true, true, 1000);
    assert(state.totalKills == 1 && state.bots[0].profile.kills == 1 && state.bots[1].profile.deaths == 1);
    assert((kill.suggest & Bit(System::MatchCommentator)) != 0);
    assert((kill.suggest & Bit(System::HumanReactions)) != 0);
    assert((kill.suggest & Bit(System::ArgumentsDrama)) != 0);
    assert((kill.suggest & Bit(System::MemoryRivalry)) != 0);
    assert(kill.variant == 2);
    assert(state.bots[0].adaptationSteps > 0 && state.bots[0].evolutionSteps > 0);
    Outcome death = OnDeath(state, 2, true, 1100);
    assert(state.totalDeaths == 1 && state.bots[2].profile.deaths == 1);
    assert((death.suggest & Bit(System::HumanReactions)) != 0);
    Outcome revive = OnRevive(state, 0, 1, true, 1200);
    assert(state.totalRevives == 1 && state.bots[0].profile.revives == 1);
    assert((revive.suggest & Bit(System::NaturalConversation)) != 0);
    Outcome objective = OnObjective(state, 1, true, 1300);
    assert(state.totalObjectives == 1 && state.bots[1].profile.objectives == 1);
    assert((objective.suggest & Bit(System::TacticalCommander)) != 0);
    Outcome voice = OnVoiceRequest(state, 2, false, true, 1400);
    assert(state.totalSupport == 1 && state.bots[2].profile.ammo == 1);
    assert((voice.suggest & Bit(System::HumanReactions)) != 0 && voice.variant == 4 && voice.slot == 2);
    Outcome medic = OnVoiceRequest(state, 3, true, true, 1500);
    assert(state.bots[3].profile.medic == 1);
    assert((medic.suggest & Bit(System::NaturalConversation)) != 0 && medic.variant == 3 && medic.slot == 3);
    Outcome human = OnHumanConnect(state, 7, 1600);
    assert((human.suggest & Bit(System::PlayerRecognition)) != 0 && human.variant == 0);
    assert(OnHumanConnect(state, 7, 1700).variant == 1);
    Outcome round = OnRoundEnd(state, 1, 1800);
    assert(state.storyReady && !state.storyShown);
    assert((round.suggest & (Bit(System::IntermissionShow) | Bit(System::MatchStory))) != 0);

    // Bounded cooldown/ready helper and dynamic sound bias.
    const auto system = System::MatchCommentator;
    const std::uint32_t now = 100000;
    assert(Ready(state, system, now, 12000));
    Mark(state, system, now);
    assert(!Ready(state, system, now + 500, 12000));
    assert(Ready(state, system, now + 12000, 12000));
    const auto beforeIndex = AdjustIndex(state, 0, 3, 10);
    assert(beforeIndex < 10);
    State noSound;
    noSound.initialized = true;
    noSound.systems = 0;
    InitBot(noSound, 0, 3, 100);
    assert(AdjustIndex(noSound, 0, 3, 10) == 3);

    // Local challenge flow: start, advance, complete; no invented rewards.
    State challengeState;
    StartMap(challengeState, 42, AllSystems);
    for (int slot = 0; slot < 3; ++slot) InitBot(challengeState, slot, slot, 100);
    assert(StartChallenge(challengeState, 1000));
    assert(challengeState.challenge.active);
    bool completed = false;
    for (int i = 0; i < 6 && !completed; ++i) {
        Outcome out;
        if (challengeState.challenge.kind == 0) out = OnKill(challengeState, 0, 1, true, true, false, false, 2000 + i);
        else if (challengeState.challenge.kind == 1) out = OnRevive(challengeState, 0, 1, true, 2000 + i);
        else if (challengeState.challenge.kind == 2) out = OnObjective(challengeState, 0, true, 2000 + i);
        else out = OnVoiceRequest(challengeState, 0, false, true, 2000 + i);
        completed = completed || out.challengeCompleted;
    }
    assert(completed && challengeState.lastChallenge.completed);

    // Every fixed localized line is ASCII, bounded and non-empty in all languages.
    for (Lang lang : {Lang::En, Lang::Ro, Lang::Hu, Lang::Pl}) {
        CheckAscii(CommanderText(lang, 2, 5, true));
        CheckAscii(CommanderText(lang, 0, 0, false));
        for (int v = 0; v < 4; ++v) {
            CheckAscii(CommentatorText(lang, v));
            CheckAscii(DramaText(lang, v));
            CheckAscii(NaturalText(lang, v));
        }
        for (int v = 0; v < 5; ++v) CheckAscii(ReactionText(lang, v));
        CheckAscii(ChallengeText(challengeState, lang));
        CheckAscii(ChallengeCompleteText(challengeState, lang));
        CheckAscii(StoryText(state, lang));
        CheckAscii(ProfileText(state, 0, lang));
        CheckAscii(RecognitionText(lang, false));
        CheckAscii(RecognitionText(lang, true));
        CheckAscii(AdminText(state, lang));
    }
    assert(ProfileText(state, 99, Lang::En).empty());
    assert(AdminText(state, Lang::En).find("20/20") != std::string::npos);
    std::cout << "PASS: 20 independent human-like AI systems, bounded state, challenges, profiles and localized ASCII lines\n";
}
