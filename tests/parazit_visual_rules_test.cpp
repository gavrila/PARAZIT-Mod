#include <bgame/parazit_chat_shortcuts.h>
#include <bgame/parazit_corpse_rules.h>
#include <bgame/parazit_molotov_rules.h>
#include <cassert>
#include <cmath>
#include <string>

static void TestMolotovRules() {
    assert(parazit::MolotovFlameScale() >= 1.5f && parazit::MolotovFlameScale() <= 2.0f);
    assert(parazit::MolotovFuseBaseRadius(5.55f) > 5.55f * 1.5f - 0.01f);
    assert(parazit::MOLOTOV_SMOKE_PUFFS == 2);
    for (int t = 0; t < 3000; t += 97) {
        for (int i = 0; i < parazit::MOLOTOV_SMOKE_PUFFS; ++i) {
            const auto puff = parazit::CalcMolotovSmokePuff(i, t);
            assert(puff.rise >= 0.3f && puff.rise <= 3.5f);
            assert(puff.radius >= 0.5f && puff.radius <= 2.5f);
            assert(puff.alpha >= 0 && puff.alpha <= 110);
        }
    }
    const auto negative = parazit::CalcMolotovSmokePuff(-1, -500);
    assert(negative.alpha >= 0 && negative.radius > 0.0f);
}

static void TestCorpseRules() {
    int elapsed = -1;
    const int encoded = parazit::EncodeCorpseAnimationElapsed(800);
    assert(parazit::DecodeCorpseAnimationElapsed(encoded, elapsed) && elapsed == 800);
    assert(parazit::DecodeCorpseAnimationElapsed(
        parazit::EncodeCorpseAnimationElapsed(999999), elapsed) &&
        elapsed == parazit::CORPSE_ANIM_TIME_MAX);
    assert(!parazit::DecodeCorpseAnimationElapsed(0, elapsed));
    assert(!parazit::DecodeCorpseAnimationElapsed(800, elapsed));
    assert(!parazit::DecodeCorpseAnimationElapsed(-1, elapsed));

    // Normal 32-frame @20fps death animation finishes at its recorded final
    // frame, never prematurely at ground contact.
    const auto begin = parazit::CalcCorpseAnimationFrame(0, 50, 32, false);
    assert(!begin.final && begin.oldFrameIndex == 0 && begin.frameIndex == 1);
    assert(begin.backlerp == 1.0f);
    const auto mid = parazit::CalcCorpseAnimationFrame(800, 50, 32, false);
    assert(!mid.final && mid.oldFrameIndex == 16 && mid.frameIndex == 17);
    const auto almost = parazit::CalcCorpseAnimationFrame(1549, 50, 32, false);
    assert(!almost.final && almost.frameIndex == 31);
    const auto done = parazit::CalcCorpseAnimationFrame(1550, 50, 32, false);
    assert(done.final && done.oldFrameIndex == 31 && done.frameIndex == 31);
    assert(done.backlerp == 0.0f);
    const auto reversed = parazit::CalcCorpseAnimationFrame(50, 50, 5, true);
    assert(!reversed.final && reversed.oldFrameIndex == 3 && reversed.frameIndex == 2);
    const auto single = parazit::CalcCorpseAnimationFrame(100, 50, 1, false);
    assert(single.final && single.frameIndex == 0);
    const auto invalidLerp = parazit::CalcCorpseAnimationFrame(100, 0, 32, false);
    assert(invalidLerp.final);

    assert(parazit::CorpseElapsedTime(800, 1000, 1200) == 1000);
    assert(parazit::CorpseElapsedTime(800, 1000, 900) == 800);
    assert(parazit::CorpseElapsedTime(59990, 0, 100) == parazit::CORPSE_ANIM_TIME_MAX);
}

static void TestChatShortcuts() {
    using parazit::ChatShortcutKind;
    for (char letter : std::string("adhklnprstwADHKLNPRSTW")) {
        assert(parazit::ChatShortcutKindFor(letter) != parazit::CHAT_SHORTCUT_NONE);
    }
    assert(parazit::ChatShortcutKindFor('z') == parazit::CHAT_SHORTCUT_NONE);

    parazit::ChatShortcutValues values;
    values.lastAmmo = "^1Ammo^7Giver";
    values.lastKilled = "^3Killer^2Name";
    values.lastHealth = "^4Medic^5Heal";
    values.lastKill = "^6Victim^1Dead";
    values.location = "Oasis North";
    values.name = "^1{PRZ}^3Player";
    values.target = "^2Teammate^4Target";
    values.lastRevive = "^5Reviver^6Friend";
    values.health = 87;
    values.ammo = 64;
    values.weapon = "Thompson";
    values.hasWeapon = true;

    const std::string input =
        "[a] [d] [h] [k] [l] [n] [p] [r] [s] [t] [w] [z] [A]";
    const std::string output =
        parazit::ExpandChatShortcuts(input, '2', values, 1000);
    assert(output ==
        "^1Ammo^7Giver^2 ^3Killer^2Name^2 ^4Medic^5Heal^2 "
        "^6Victim^1Dead^2 Oasis North ^1{PRZ}^3Player^2 "
        "^2Teammate^4Target^2 ^5Reviver^6Friend^2 87 64 Thompson [z] "
        "^1Ammo^7Giver^2");

    // Literal chat colors surrounding a shortcut are preserved and restored
    // after the colored nickname.
    const std::string colored = "^4hello ^1[n]^4 still blue";
    assert(parazit::ExpandChatShortcuts(colored, '7', values, 1000) ==
           "^4hello ^1^1{PRZ}^3Player^1^4 still blue");

    // Inserted names are not recursively expanded.
    parazit::ChatShortcutValues recursive = values;
    recursive.lastKill = "[n][a]";
    assert(parazit::ExpandChatShortcuts("[k]", '7', recursive, 1000) ==
           "[n][a]^7");

    // Missing/legacy targets, unknown input, and absent weapons.
    parazit::ChatShortcutValues empty;
    empty.target = "nobody";
    assert(parazit::ExpandChatShortcuts("[p] [w]", '7', empty, 1000) ==
           "nobody^7 nothing");

    // Safe sanitization in inserted values, literal user text untouched.
    parazit::ChatShortcutValues hostile;
    hostile.name = "bad\"name\\\n^1ok";
    assert(parazit::ExpandChatShortcuts("[n] \"literal\"", '7', hostile, 1000) ==
           "bad'name/ ^1ok^7 \"literal\"");

    // Bounded expansion never splits a color pair or UTF-8 codepoint.
    parazit::ChatShortcutValues unicode;
    unicode.name = "abcdé";
    const std::string unicodeOut = parazit::ExpandChatShortcuts("[n]", '7', unicode, 6);
    assert(unicodeOut == "abcdé"); // complete UTF-8 fits; restore color would exceed 6
    const std::string clippedUtf8 = parazit::ExpandChatShortcuts("[n]", '7', unicode, 5);
    assert(clippedUtf8 == "abcd"); // never split the two-byte UTF-8 sequence
    parazit::ChatShortcutValues maxColors;
    maxColors.name = "^1abcdef";
    assert(parazit::ExpandChatShortcuts("[n]", '7', maxColors, 10).size() <= 10);
    assert(parazit::ExpandChatShortcuts("[n]", '7', maxColors, 2) == "^1");

    // Reference validation rejects disconnected/reused slots.
    assert(parazit::ValidChatShortcutReference(3, 100, 10, true, 100));
    assert(!parazit::ValidChatShortcutReference(3, 100, 10, false, 100));
    assert(!parazit::ValidChatShortcutReference(3, 100, 10, true, 101));
    assert(!parazit::ValidChatShortcutReference(-1, 100, 10, true, 100));
    assert(!parazit::ValidChatShortcutReference(10, 100, 10, true, 100));
}

int main() {
    TestMolotovRules();
    TestCorpseRules();
    TestChatShortcuts();
    return 0;
}
