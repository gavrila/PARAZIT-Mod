#include <bgame/parazit_chat_shortcuts.h>
#include <cstdio>
#include <cstdlib>
#include <string>

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s (%s)\n", message, "");
        std::exit(1);
    }
}

static void checkEq(const std::string& actual, const std::string& expected, const char* message) {
    if (actual != expected) {
        std::fprintf(stderr, "FAIL: %s\n  actual:   [%s]\n  expected: [%s]\n",
                     message, actual.c_str(), expected.c_str());
        std::exit(1);
    }
}

int main() {
    using namespace parazit;
    ChatShortcutValues chat;
    chat.lastAmmo = "^1Ammo^7Giver";
    chat.lastKilled = "^3Killer^2Name";
    chat.lastHealth = "^4Medic^5Heal";
    chat.lastKill = "^6Victim^1Dead";
    chat.location = "Oasis North";
    chat.name = "^1{PRZ}^3Player";
    chat.target = "^2Teammate^4Target";
    chat.lastRevive = "^5Reviver^6Friend";
    chat.health = 87;
    chat.ammo = 64;
    chat.weapon = "Thompson";
    chat.hasWeapon = true;

    CustomCommandExpansion ctx;
    ctx.hasPlayer = true;
    ctx.shortcutsEnabled = true;
    ctx.legacyName = chat.name;
    ctx.chat = chat;
    ctx.args = {"TargetName", "two"};
    const std::string input =
        "A=[a] D=[d] H=[h] K=[k] L=[l] N=[n] P=[p] R=[r] S=[s] T=[t] W=[w] [1] [2] [9] [z] [A] [N] [D]";
    const std::string expected =
        "A=^1Ammo^7Giver^7 D=^3Killer^2Name^7 H=^4Medic^5Heal^7 K=^6Victim^1Dead^7 "
        "L=Oasis North N=^1{PRZ}^3Player^7 P=^2Teammate^4Target^7 R=^5Reviver^6Friend^7 "
        "S=87 T=64 W=Thompson TargetName two  [z] ^1Ammo^7Giver^7 ^1{PRZ}^3Player^7 ^3Killer^2Name^7";
    checkEq(ExpandCustomCommand(input, ctx, 1000), expected,
            "all chat shortcuts plus legacy arguments expand with player context");

    // Surrounding ET color codes are tracked and restored after colored names.
    CustomCommandExpansion colors;
    colors.hasPlayer = true;
    colors.shortcutsEnabled = true;
    colors.chat = chat;
    checkEq(ExpandCustomCommand("^4A=[a] ^1B=[n] C=[k]", colors, 1000),
            "^4A=^1Ammo^7Giver^4 ^1B=^1{PRZ}^3Player^1 C=^6Victim^1Dead^1",
            "surrounding color restored after name shortcuts");

    // Legacy [d] target placeholder wins when the first argument is a valid player.
    CustomCommandExpansion legacyTarget;
    legacyTarget.hasPlayer = true;
    legacyTarget.shortcutsEnabled = true;
    legacyTarget.chat = chat;
    legacyTarget.hasLegacyTarget = true;
    legacyTarget.legacyTarget = "^5Target^1Name";
    checkEq(ExpandCustomCommand("D=[d] K=[k] N=[n]", legacyTarget, 1000),
            "D=^5Target^1Name K=^6Victim^1Dead^7 N=^1{PRZ}^3Player^7",
            "legacy [d] target preserved while other shortcuts expand");

    // g_shortcuts 0 keeps classic placeholders and leaves chat shortcuts literal.
    CustomCommandExpansion disabled;
    disabled.hasPlayer = true;
    disabled.shortcutsEnabled = false;
    disabled.legacyName = "^1My^7Name";
    disabled.args = {"arg;quit", "q\"uote\\"};
    checkEq(ExpandCustomCommand("N=[n] K=[k] D=[d] [1] [2]", disabled, 1000),
            "N=^1My^7Name K=[k] D= arg quit q'uote/",
            "disabled shortcuts preserve legacy placeholders and sanitize arguments");

    // RCON/server console has no player context: legacy [n]=Server, [d] erased,
    // chat-only shortcuts stay literal and never leak a player's data.
    CustomCommandExpansion console;
    console.hasPlayer = false;
    console.shortcutsEnabled = false;
    console.legacyName = "Server";
    console.args = {"x"};
    checkEq(ExpandCustomCommand("A=[a] N=[n] D=[d] [1]", console, 1000),
            "A=[a] N=Server D= x",
            "console execution has no player context");

    // Sanitization: names/args cannot inject separators, quotes or newlines;
    // ET colors are preserved.
    CustomCommandExpansion hostile;
    hostile.hasPlayer = true;
    hostile.shortcutsEnabled = true;
    hostile.chat = chat;
    hostile.chat.name = "bad\";quit\\\n^1ok";
    hostile.legacyName = hostile.chat.name;
    hostile.legacyTarget = "target;quit";
    hostile.hasLegacyTarget = true;
    hostile.args = {"one;two", "q\"uote\\", "^1Red"};
    checkEq(ExpandCustomCommand("[n] [d] [1] [2] [3] x;y", hostile, 1000),
            "bad' quit/ ^1ok^7 target quit one two q'uote/ ^1Red x;y",
            "injection characters sanitized and template semicolons preserved");

    // Inserted shortcut values are never rescanned (no recursive expansion).
    CustomCommandExpansion recursive;
    recursive.hasPlayer = true;
    recursive.shortcutsEnabled = true;
    recursive.chat = chat;
    recursive.chat.lastKill = "[n][a][1]";
    recursive.args = {"ARG"};
    checkEq(ExpandCustomCommand("[k]", recursive, 1000), "[n][a][1]^7",
            "inserted values are not recursively expanded");

    // Bounded output and UTF-8 safety.
    CustomCommandExpansion bounded;
    bounded.hasPlayer = true;
    bounded.shortcutsEnabled = true;
    bounded.chat = chat;
    bounded.chat.name = "abcd\xc3\xa9";
    check(ExpandCustomCommand("[n]", bounded, 5) == "abcd", "bounded expansion never splits UTF-8");
    check(ExpandCustomCommand(std::string(2000, 'x'), bounded, 1000).size() == 1000,
          "custom expansion output is bounded");
    check(ExpandCustomCommand("[n]", bounded, 0).empty(), "zero limit returns empty");

    std::printf("PASS: custom command shortcut expansion and legacy compatibility\n");
    return 0;
}
