#ifndef CGAME_PRZAC_AUTHENTICODE_H
#define CGAME_PRZAC_AUTHENTICODE_H

#include <string>

namespace przac {

// Advisory Authenticode state reported by the client for a loaded module.
// This is diagnostic information only and must never override server content
// denylists or configured cheat-module signatures.
enum class ModuleTrustState {
    Unavailable = 0,
    Unsigned = 1,
    Invalid = 2,
    Verified = 3
};

struct ModuleTrustReport {
    ModuleTrustState state = ModuleTrustState::Unavailable;
    std::string publisher;
    long status = 0;
};

// Verify a module using WinVerifyTrust with publisher extraction. On non-Windows
// builds or whenever verification cannot be performed, Unavailable is returned.
ModuleTrustReport VerifyModuleAuthenticode(const std::string& path);

} // namespace przac

#endif // CGAME_PRZAC_AUTHENTICODE_H
