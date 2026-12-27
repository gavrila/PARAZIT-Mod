#define byte qbyte
#include "../src/game/parazit_funny_bot_rules.h"
#ifndef byte
#error Legacy engine macro was not restored
#endif
#undef byte
#include <cassert>
#include <cstring>
#include <limits>
#include <set>
#include <string>

using namespace parazit::funnybot;
int main() {
    assert(Modes(-1) == 0 && Modes(64) == 0 && Modes(7) == 7 && Modes(63) == 63);
    assert(Chance(-1) == 0 && Chance(101) == 100);
    assert(Interval(0) == 1000 && Interval(3000) == 3000 && Interval(999999) == 120000);
    assert(DebugLevel(-1) == 0 && DebugLevel(1) == 1 && DebugLevel(2) == 2 && DebugLevel(9) == 2);
    assert(ClampLanguage(-5) == 0 && ClampLanguage(5) == 5 && ClampLanguage(99) == 5);
    assert(ClampProfanity(-3) == 0 && ClampProfanity(3) == 3 && ClampProfanity(77) == 3);
    assert(ClampChance(-1) == 0 && ClampChance(0) == 0 && ClampChance(100) == 100 && ClampNoRepeat(999) == 800);
    assert(std::strcmp(LanguageCode(Language::Polish), "PL") == 0);
    assert(std::strcmp(ProfanityName(Profanity::Strong), "STRONG") == 0);
    assert(std::strcmp(EventCode(FunnyEvent::KarmaKill), "KARMA_KILL") == 0);
    assert(EventPriority(FunnyEvent::ObjectiveCapture) > EventPriority(FunnyEvent::NormalKill));
    assert(EventPriority(FunnyEvent::Defeat) >= 8);

    Round<64> r;
    r.Reset(1234);
    r.SetModes(7);
    assert(r.EnemyKill(-1, 0, true, false, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(0, 64, true, false, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(1, 1, true, true, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(1, 2, false, false, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(1, 2, true, false, false, true).reaction == Reaction::Headshot);
    assert(r.EnemyKill(1, 2, true, false, true, false).reaction == Reaction::Knife);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction == Reaction::Streak);
    assert(r.EnemyKill(2, 1, false, true, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(2, 1, false, true, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(2, 1, false, true, false, false).reaction == Reaction::SerialVictim);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction == Reaction::Revenge);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction != Reaction::Revenge);
    r.EnemyKill(2, 1, false, true, false, false);
    r.ResetSlot(2);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction != Reaction::Revenge);

    auto event = r.OtherDeath(1, true);
    assert(event.reaction == Reaction::EpicFail);
    assert(!r.AllowChat(event, 0, 0, 0));
    assert(r.AllowChat(event, 0, 0, 100));
    auto other = r.OtherDeath(3, true);
    assert(!r.AllowChat(other, 999, 0, 100));
    assert(r.AllowChat(other, 1000, 0, 100));
    assert(!r.AllowChat(event, 29999, 0, 100));
    assert(r.AllowChat(event, 30000, 0, 100));
    assert(std::strlen(Text(event.reaction, event.variant)) > 0);
    assert(r.Finish(true).reaction == Reaction::EpicFail);
    assert(r.Finish(true).reaction == Reaction::None);
    r.ResetSlot(1);
    assert(r.slots[1].best.reaction == Reaction::None);

    r.Reset(12);
    r.SetModes(7);
    r.QueueHop(1, 0, 0);
    assert(!r.TakeHop(1, 10, true));
    r.QueueHop(1, 0, 100);
    assert(!r.TakeHop(1, 100, false)); // Never override a busy bot.
    assert(r.TakeHop(1, 1500, true));
    assert(!r.TakeHop(1, 1500, true));
    r.QueueHop(1, 2000, 100);
    assert(!r.TakeHop(1, 2000, true));
    r.QueueHop(1, 30000, 100);
    assert(!r.TakeHop(1, 33001, true));
    r.QueueHop(1, 60000, 100);
    r.CancelHop(1);
    assert(!r.TakeHop(1, 60001, true));
    r.QueueHop(1, 90000, 100);
    r.EnemyKill(2, 1, false, true, false, false);
    assert(!r.TakeHop(1, 90001, true));
    r.QueueHop(1, 120000, 100);
    r.ResetSlot(1);
    assert(!r.TakeHop(1, 120001, true));

    // A real teammate revive yields the appropriate bot speaker; human-only
    // and invalid/self events never generate a reaction.
    r.Reset(42);
    r.SetModes(Recap | LiveChat);
    assert(r.Revive(1, 2, false, false).reaction == Reaction::None);
    assert(r.Revive(-1, 2, true, false).reaction == Reaction::None);
    assert(r.Revive(1, 64, true, false).reaction == Reaction::None);
    assert(r.Revive(1, 1, true, true).reaction == Reaction::None);
    auto medic = r.Revive(1, 2, true, false);
    assert(medic.bot == 1 && medic.reaction == Reaction::Medic);
    auto thanks = r.Revive(3, 4, false, true);
    assert(thanks.bot == 4 && thanks.reaction == Reaction::Thanks);
    assert(r.Revive(5, 6, true, true).bot == 5);
    assert(r.AllowChat(medic, 0, 10000, 100));
    assert(!r.AllowChat(thanks, 9999, 10000, 100)); // shared live budget
    assert(r.AllowChat(thanks, 10000, 10000, 100));
    for (unsigned int i = 0; i < 10; ++i) {
        assert(std::strlen(Text(Reaction::Medic, i)) > 0);
        assert(std::strlen(Text(Reaction::Thanks, i)) > 0);
    }
    assert(Priority(Reaction::Win) < Priority(Reaction::Medic));
    assert(Priority(Reaction::Medic) < Priority(Reaction::EpicFail));

    // Retain a different valid bot moment if the best speaker disconnects,
    // moves to spectators or is muted. Emit only one recap.
    r.OtherDeath(0, true);
    r.OtherDeath(7, true);
    r.ResetSlot(0);
    r.EnemyKill(8, 9, true, false, true, false);
    auto fallback = r.Finish(true, [](int slot) { return slot != 7; });
    assert(fallback.bot == 8 && fallback.reaction == Reaction::Knife);
    assert(r.Finish(true).reaction == Reaction::None);

    // Mode changes clear stale recaps/hops, not rate limits.
    r.Reset(42);
    r.SetModes(7);
    auto first = r.Revive(1, 2, true, false);
    assert(r.AllowChat(first, 0, 10000, 100));
    r.QueueHop(1, 0, 100);
    assert(r.HasHop(1));
    r.SetModes(LiveChat);
    assert(!r.HasHop(1));
    assert(r.slots[1].best.reaction == Reaction::None);
    r.Revive(1, 2, true, false);
    assert(r.slots[1].best.reaction == Reaction::None);
    r.SetModes(0);
    r.SetModes(7);
    assert(!r.AllowChat(first, 1, 10000, 100));
    r.QueueHop(1, 1, 100);
    assert(!r.HasHop(1));
    assert(r.Finish(true).reaction == Reaction::None);

    // Streak detection must continue past the old 100-counter saturation.
    r.Reset(42);
    r.SetModes(7);
    for (int i = 1; i <= 330; ++i) {
        const auto m = r.EnemyKill(1, 2, true, false, false, false);
        assert((m.reaction == Reaction::Streak) == (i % 3 == 0));
    }
    for (int i = 1; i <= 330; ++i) {
        const auto m = r.EnemyKill(2, 1, false, true, false, false);
        assert((m.reaction == Reaction::SerialVictim) == (i % 3 == 0));
    }

    // Stable optional personalities and literal, public sound command parsing.
    assert(PersonalityForName("^1Toast^3Master") == PersonalityForName("^4toast^7master"));
    assert(PersonalityForName("^1[BOT]^3Panzer^1Pizza") == Personality::PanzerManiac);
    assert(PersonalityForName("^4[BOT]^3Chicken^3Chuck") == Personality::Coward);
    assert(PersonalityForName("^3Doctor^2Oops") == Personality::CrazyMedic);
    assert(PersonalityChance(Personality::Rage, 0) == 0);
    assert(PersonalityChance(Personality::SilentKiller, 50) == 20);
    assert(PersonalityChance(Personality::Rage, 25) == 31);
    assert(PersonalityChance(Personality::DramaQueen, 100) == 100);
    assert(std::strlen(Text(Reaction::Surrender, 0)) > 0);
    assert(PublicSoundPath("playsound sound/fun/dada.wav") == "sound/fun/dada.wav");
    assert(PublicSoundPath("  playsound \"sound/fun/dada.wav\"  ") == "sound/fun/dada.wav");
    assert(PublicSoundPath("playsound  sound/parazitsound/dada.wav; chat ^ADa da [d]") ==
        "sound/parazitsound/dada.wav");
    assert(PublicSoundPath("playsound \"sound/a.wav\" ; qsay hello there") == "sound/a.wav");
    PublicFunny parsed;
    assert(ParsePublicFunnyCommand("playsound  sound/parazitsound/dada.wav; chat ^ADa da sa sugi [d]", parsed));
    assert(parsed.sound == "sound/parazitsound/dada.wav");
    assert(parsed.chat == "^ADa da sa sugi [d]");
    assert(parsed.count == 2 && parsed.instructions[0].kind == PublicFunnyKind::Sound &&
        parsed.instructions[0].value == "sound/parazitsound/dada.wav" &&
        parsed.instructions[1].kind == PublicFunnyKind::Chat &&
        parsed.instructions[1].value == "^ADa da sa sugi [d]");
    assert(ParsePublicFunnyCommand("qsay hello", parsed) && parsed.sound.empty() && parsed.chat == "hello");
    // Every segment is preserved in definition order, including repeated
    // sounds/chats, ET colors such as ^A and apostrophes in sound filenames.
    assert(ParsePublicFunnyCommand(
        "chat ^Afirst [a]; playsound sound/parazitsound/dada.wav; "
        "playsound \"sound/parazitsound3/Rock'n_Roll_is_King.wav\"; qsay ^Bsecond [w] [1]", parsed));
    assert(parsed.count == 4);
    assert(parsed.sound == "sound/parazitsound/dada.wav" && parsed.chat == "^Afirst [a]");
    assert(parsed.instructions[0].kind == PublicFunnyKind::Chat &&
        parsed.instructions[0].value == "^Afirst [a]");
    assert(parsed.instructions[1].kind == PublicFunnyKind::Sound &&
        parsed.instructions[1].value == "sound/parazitsound/dada.wav");
    assert(parsed.instructions[2].kind == PublicFunnyKind::Sound &&
        parsed.instructions[2].value == "sound/parazitsound3/Rock'n_Roll_is_King.wav");
    assert(parsed.instructions[3].kind == PublicFunnyKind::Chat &&
        parsed.instructions[3].value == "^Bsecond [w] [1]");
    assert(PublicSoundPath("playsound sound/parazitsound3/Rock'n_Roll_is_King.wav") ==
        "sound/parazitsound3/Rock'n_Roll_is_King.wav");
    assert(PublicSoundPath("chat only; playsound sound/a.wav") == "sound/a.wav");
    for (auto bad : {"!dada", "playsound sound/../bad.wav", "playsound sound/a.wav;map test",
        "playsound sound/a.wav\nquit", "playsound [1] sound/a.wav", "playsound sound/[n].wav",
        "playsound_env bob sound/a.wav", "playsound sound/a.wav extra", "playsound ../../a.wav",
        "playsound sound//a.wav", "playsound sound/a.mp3", "qsay hello",
        "playsound sound/a.wav; !putteam [n] s", "chat hello; !kick someone", "playsound sound/a.wav extra; chat hi",
        "chat ok; rcon quit", "chat ok; playsound sound/a.wav; exec evil.cfg", "chat ok; chat \"unterminated"})
        assert(PublicSoundPath(bad).empty());
    assert(!ParsePublicFunnyCommand("playsound sound/a.wav; !putteam [n] s", parsed));
    assert(!ParsePublicFunnyCommand("chat hello; !kick someone", parsed));
    assert(!ParsePublicFunnyCommand("chat one; map test; chat two", parsed));
    // Bound segment count without silently dropping trailing instructions.
    std::string many;
    for (unsigned int i = 0; i < kMaxPublicFunnyInstructions; ++i) {
        if (i) many += ';';
        many += "chat line";
        many += char('A' + (i % 26));
    }
    assert(ParsePublicFunnyCommand(many, parsed));
    assert(parsed.count == kMaxPublicFunnyInstructions);
    many += "; chat overflow";
    assert(!ParsePublicFunnyCommand(many, parsed));
    assert(ParsePublicFunnyCommand("chat first; ; playsound sound/a.wav;", parsed));
    assert(parsed.count == 2 && parsed.instructions[0].value == "first" &&
        parsed.instructions[1].value == "sound/a.wav");

    // All three Gavrila (Sounds) voice menus, including both submenus of each
    // category, are represented by unique original voice-macro IDs.
    assert(kGavrilaVoiceCount == 57 && kGavrilaVoicesPerCategory == 19);
    std::set<std::string> voiceIds;
    std::set<std::string> voiceSubmenus;
    int voicePerCategory[3] = {0, 0, 0};
    int teamVoices = 0;
    for (std::size_t i = 0; i < kGavrilaVoiceCount; ++i) {
        const auto& voice = kGavrilaVoices[i];
        assert(voice.id && *voice.id && std::strlen(voice.id) < 8);
        assert(voice.category && *voice.category && voice.submenu && *voice.submenu);
        assert(voiceIds.insert(voice.id).second);
        voiceSubmenus.insert(voice.submenu);
        const int category = voice.category[1] - '1';
        assert(category >= 0 && category < 3);
        assert(static_cast<std::size_t>(category) == i / kGavrilaVoicesPerCategory);
        ++voicePerCategory[category];
        if (voice.mode == GavrilaVoiceMode::Team) ++teamVoices;
    }
    assert(voiceIds.size() == kGavrilaVoiceCount && voiceSubmenus.size() == 6);
    for (int c = 0; c < 3; ++c) assert(voicePerCategory[c] == 19);
    assert(teamVoices == 1 && std::strcmp(kGavrilaVoices[39].id, "n6") == 0);

    r.Reset(4);
    r.SetModes(63);
    assert(r.AllowSound(1, 0, 100));
    assert(!r.AllowSound(2, 44999, 100));
    assert(r.AllowSound(2, 45000, 100));
    assert(!r.AllowSound(1, 60000, 100));
    assert(r.AllowSound(1, 90000, 100));
    assert(!r.AllowSound(64, 200000, 100));
    r.QueueGesture(1, Gesture::Dance, 0, 100);
    assert(r.TakeGesture(1, 0, true) == GestureStep::LeanLeft);
    assert(r.TakeGesture(1, 249, true) == GestureStep::LeanLeft);
    assert(r.TakeGesture(1, 250, true) == GestureStep::LeanRight);
    assert(r.TakeGesture(1, 499, true) == GestureStep::LeanRight);
    assert(r.TakeGesture(1, 500, true) == GestureStep::Jump);
    assert(r.TakeGesture(1, 799, true) == GestureStep::Jump);
    assert(r.TakeGesture(1, 800, true) == GestureStep::None);
    assert(r.TakeGesture(1, 801, true) == GestureStep::None);
    r.QueueGesture(1, Gesture::Salute, 30000, 100);
    assert(r.TakeGesture(1, 30001, true) == GestureStep::Crouch);
    assert(r.TakeGesture(1, 30200, true) == GestureStep::Crouch);
    assert(r.TakeGesture(1, 30301, true) == GestureStep::None);
    r.QueueGesture(1, Gesture::FakeDeath, 60000, 100);
    assert(r.TakeGesture(1, 60001, true) == GestureStep::PlayDead);
    assert(r.TakeGesture(1, 60002, true) == GestureStep::None);
    r.QueueGesture(2, Gesture::Dance, 60000, 100);
    assert(r.TakeGesture(2, 60001, true) == GestureStep::LeanLeft);
    assert(r.TakeGesture(2, 60002, false) == GestureStep::None);
    assert(r.TakeGesture(2, 60500, true) == GestureStep::Jump);
    assert(r.TakeGesture(2, 60801, true) == GestureStep::None);
    r.QueueGesture(3, Gesture::Dance, 0, 100);
    assert(r.TakeGesture(3, 2001, true) == GestureStep::None);
    r.QueueGesture(4, Gesture::Dance, 0, 100);
    r.SetModes(7);
    assert(r.TakeGesture(4, 1, true) == GestureStep::None);
    assert(!r.AllowSound(1, 200000, 100));

    // Unsigned elapsed times handle timer wrap without signed overflow.
    r.Reset(0);
    r.SetModes(7);
    const auto nearWrap = std::numeric_limits<std::uint32_t>::max() - 10;
    r.QueueHop(1, nearWrap, 100);
    assert(r.TakeHop(1, 10, true));
    auto m = r.OtherDeath(1, true);
    assert(r.AllowChat(m, nearWrap, 10000, 100));
    assert(!r.AllowChat(m, 10, 10000, 100));
    assert(r.AllowChat(m, 30000, 10000, 100));

    r.Reset(0);
    r.SetModes(7);
    for (int i = 0; i < 100000; ++i) {
        const int a = i % 64, b = (i + 1) % 64;
        auto event = r.EnemyKill(a, b, true, true, false, false);
        assert(event.bot >= 0 && event.bot < 64);
        r.AllowChat(event, i, 10000, 100);
        r.QueueHop(a, i, 100);
        r.TakeHop(a, i, (i % 3) == 0);
    }
    assert(r.Finish(false).reaction == Reaction::None);
    assert(r.Finish(true).reaction == Reaction::None);
}
