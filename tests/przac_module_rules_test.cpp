#include <game/przac/md5_rules.h>
#include <bgame/przac_heartbeat.h>
#include <cgame/przac/przac_authenticode_rules.h>
#include <bgame/parazit_sha256.h>
#include <cassert>
#include <string>
#include <vector>
#include <bgame/q_shared.h>

// PRZAC module-name matching must not permanently ban players running
// legitimate security software. Avast/AVG/Norton inject "aswhook.dll" into
// user processes; the old substring matching flagged it via the "hook.dll"
// cheat signature.
int main() {
    using przac::md5rules::matchModulePattern;
    using przac::md5rules::trustedModuleBasename;
    using przac::md5rules::matchesModuleSignature;
    using przac::md5rules::TrustState;

    // PARAZIT-private metadata must never reach engine CVAR registrations.
    static_assert(CVAR_ENGINE_FLAGS(CVAR_ARCHIVE | CVAR_PARAZITINFO) == CVAR_ARCHIVE,
        "PARAZITINFO leaked into engine flags");
    static_assert(CVAR_ENGINE_FLAGS(CVAR_ROM | CVAR_DELAYED | CVAR_PARAZITCB_INIT) == CVAR_ROM,
        "mod callback metadata leaked into engine flags");
    static_assert(CVAR_ENGINE_FLAGS(CVAR_PARAZITINFO | CVAR_DELAYED | CVAR_PARAZITCB_INIT) == 0,
        "private flags must not reach engine");
    static_assert(CVAR_ENGINE_FLAGS(CVAR_ARCHIVE | CVAR_USERINFO | CVAR_SERVERINFO |
        CVAR_SYSTEMINFO | CVAR_INIT | CVAR_LATCH | CVAR_ROM | CVAR_USER_CREATED |
        CVAR_TEMP | CVAR_CHEAT | CVAR_NORESTART | CVAR_WOLFINFO | CVAR_UNSAFE |
        CVAR_SERVERINFO_NOUPDATE) == 16383, "stock engine flags must remain intact");

    // Quiet security logging must never classify an unsigned or unavailable
    // signature as suspicious, or downgrade an invalid signature.
    assert(!przac::md5rules::shouldLogModuleTrust(TrustState::Verified));
    assert(!przac::md5rules::shouldLogModuleTrust(TrustState::Unsigned));
    assert(!przac::md5rules::shouldLogModuleTrust(TrustState::Unavailable));
    assert(przac::md5rules::shouldLogModuleTrust(TrustState::Invalid));

    // Heartbeat scheduling uses a wrapping local millisecond clock.
    using przac::heartbeat::due;
    assert(due(0, 0, true, 30000));
    assert(!due(29999, 0, false, 30000));
    assert(due(30000, 0, false, 30000));
    assert(!due(100, UINT32_MAX - 100, false, 30000));
    assert(due(30000, UINT32_MAX - 100, false, 30000));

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

    // Legacy signature matching semantics stay intact, with optional SHA-256.
    const std::string sha1(40, 'a');
    const std::string sha256(64, 'b');
    assert(matchesModuleSignature("cheat.dll", sha1, "dll", "cheat.dll", sha1.c_str()));
    assert(matchesModuleSignature("cheat.dll", sha1, "dll", "cheat.dll", "*"));
    assert(!matchesModuleSignature("cheat.dll", sha1, "dll", "cheat.dl", sha1.c_str()));
    assert(!matchesModuleSignature("cheat.dll", sha1, "exe", "cheat.dll", sha1.c_str()));
    assert(matchesModuleSignature("cheat.exe", sha256, "exe", "cheat*", sha256.c_str()));

    // Explicit server allow rules win regardless of order; client-claimed
    // verification cannot override an authoritative content deny decision.
    struct Rule { std::string type, name, checksum, action; };
    const std::vector<Rule> rules = {
        {"dll", "cheat.dll", "*", "kick"},
        {"dll", "cheat.dll", "*", "allow"},
    };
    bool allowed = false;
    auto matches = [&](const Rule& rule) {
        return matchesModuleSignature("cheat.dll", sha1, rule.type, rule.name, rule.checksum);
    };
    const Rule* match = przac::md5rules::FindMatchingModuleRule(rules, matches, allowed);
    assert(match && allowed && match->action == "allow");
    allowed = false;
    const std::vector<Rule> enforcing = {
        {"dll", "cheat.dll", "*", "kick"},
        {"dll", "other.dll", "*", "allow"},
    };
    match = przac::md5rules::FindMatchingModuleRule(enforcing, matches, allowed);
    assert(match && !allowed && match->action == "kick");

    // Trust tokens and bounded sanitized diagnostics.
    TrustState state;
    assert(przac::md5rules::parseTrustState("verified", state) && state == TrustState::Verified);
    assert(przac::md5rules::parseTrustState("unsigned", state) && state == TrustState::Unsigned);
    assert(przac::md5rules::parseTrustState("invalid", state) && state == TrustState::Invalid);
    assert(przac::md5rules::parseTrustState("unavailable", state) && state == TrustState::Unavailable);
    assert(!przac::md5rules::parseTrustState("trusted", state));
    assert(std::string(przac::md5rules::trustStateToken(TrustState::Unsigned)) == "unsigned");
    std::string publisher = "Bad\nName;^1\"";
    const std::string clean = przac::md5rules::sanitizePublisher(publisher, 96);
    assert(clean.find('\n') == std::string::npos && clean.find('"') == std::string::npos &&
           clean.find(';') == std::string::npos && clean.find('^') == std::string::npos);
    const std::string huge(200, 'x');
    const std::string line = przac::md5rules::formatModuleTrustDiagnostic(
        "with space.dll", TrustState::Verified, huge, 255);
    assert(line.size() <= 255 && line.find("verified") != std::string::npos);

    // Windows Authenticode status classification: invalid/unsigned/unavailable.
    using przac::rules::ClassifyAuthenticodeError;
    assert(ClassifyAuthenticodeError(0x800B0100UL) == przac::ModuleTrustState::Unsigned);
    assert(ClassifyAuthenticodeError(0x800B0003UL) == przac::ModuleTrustState::Unsigned);
    assert(ClassifyAuthenticodeError(0x80096010UL) == przac::ModuleTrustState::Invalid);
    assert(ClassifyAuthenticodeError(0x800B0109UL) == przac::ModuleTrustState::Invalid);
    assert(ClassifyAuthenticodeError(0x800B0111UL) == przac::ModuleTrustState::Invalid);
    assert(ClassifyAuthenticodeError(0x800B0001UL) == przac::ModuleTrustState::Unavailable);
    assert(ClassifyAuthenticodeError(5UL) == przac::ModuleTrustState::Unavailable);
    assert(ClassifyAuthenticodeError(0x8000000AUL) == przac::ModuleTrustState::Unavailable);
    assert(przac::rules::ValidModulePathForVerification("C:\\game\\cheat.dll"));
    assert(!przac::rules::ValidModulePathForVerification(""));
    assert(!przac::rules::ValidModulePathForVerification("bad\npath.dll"));

    // SHA-256 known vectors (empty, "abc", and NIST two-block message).
    assert(parazit_sha256::hashString("") ==
           "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    assert(parazit_sha256::hashString("abc") ==
           "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    assert(parazit_sha256::hashString("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") ==
           "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    return 0;
}
