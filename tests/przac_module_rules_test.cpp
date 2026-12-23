#include <game/przac/md5_rules.h>
#include <cassert>
#include <string>

// PRZAC module-name matching must not permanently ban players running
// legitimate security software. Avast/AVG/Norton inject "aswhook.dll" into
// user processes; the old substring matching flagged it via the "hook.dll"
// cheat signature.
int main() {
    using przac::md5rules::matchModulePattern;
    using przac::md5rules::trustedModuleBasename;

    // Plain patterns are exact whole-basename matches, case-insensitive.
    assert(matchModulePattern("hook.dll", "hook.dll"));
    assert(matchModulePattern("Hook.DLL", "hook.dll"));
    assert(!matchModulePattern("aswhook.dll", "hook.dll"));
    assert(!matchModulePattern("aswhookx.dll", "hook.dll"));
    assert(!matchModulePattern("myinject.dll", "inject.dll"));
    assert(!matchModulePattern("hook.dllx", "hook.dll"));

    // '*' is the only wildcard; legacy glob patterns keep working.
    assert(matchModulePattern("cheatengine-x86_64.exe", "cheatengine*"));
    assert(matchModulePattern("CheatEngine.exe", "cheatengine*"));
    assert(!matchModulePattern("engine.dll", "cheatengine*"));
    assert(matchModulePattern("aswhook.dll", "*hook.dll"));
    assert(matchModulePattern("xhookydll", "*hook*dll"));
    assert(matchModulePattern("anything.dll", "*"));
    assert(!matchModulePattern("anything.dll", ""));

    // Known security-software hook DLLs are trusted for name-based rules.
    assert(trustedModuleBasename("aswhook.dll"));
    assert(trustedModuleBasename("ASWHOOKX.DLL"));
    assert(!trustedModuleBasename("hook.dll"));
    return 0;
}
