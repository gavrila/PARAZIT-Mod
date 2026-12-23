#pragma once

#include <cstddef>
#include <string>
#include <cgame/przac/przac_authenticode.h>

// Shared, compile-time independent classification used by the Windows
// Authenticode verifier and by regression tests on every platform.
namespace przac {
namespace rules {

inline bool ValidModulePathForVerification(const std::string& path) {
    if (path.empty() || path.size() > 32767) return false;
    for (unsigned char c : path) {
        if (c == 0 || c == '\n' || c == '\r') return false;
    }
    return true;
}

inline ModuleTrustState ClassifyAuthenticodeError(unsigned long status) {
    // WinVerifyTrust returns HRESULT-like codes. Keep classifications narrow:
    // only explicit missing/unsigned outcomes are treated as unsigned; bad
    // hashes, expired chains, untrusted roots, and distrust are invalid.
    constexpr unsigned long TRUST_E_NOSIGNATURE = 0x800B0100UL;
    constexpr unsigned long TRUST_E_SUBJECT_FORM_UNKNOWN = 0x800B0003UL;
    constexpr unsigned long TRUST_E_PROVIDER_UNKNOWN = 0x800B0001UL;
    constexpr unsigned long TRUST_E_SUBJECT_NOT_TRUSTED = 0x800B0004UL;
    constexpr unsigned long TRUST_E_BAD_DIGEST = 0x80096010UL;
    constexpr unsigned long TRUST_E_BASIC_CONSTRAINTS = 0x80096019UL;
    constexpr unsigned long TRUST_E_CERT_SIGNATURE = 0x80096004UL;
    constexpr unsigned long TRUST_E_EXPLICIT_DISTRUST = 0x800B0111UL;
    constexpr unsigned long TRUST_E_TIME_STAMP = 0x80096005UL;
    constexpr unsigned long CRYPT_E_SECURITY_SETTINGS = 0x80092026UL;
    constexpr unsigned long CRYPT_E_NO_MATCH = 0x80092009UL;
    constexpr unsigned long CERT_E_UNTRUSTEDROOT = 0x800B0109UL;
    constexpr unsigned long CERT_E_UNTRUSTEDTESTROOT = 0x800B010DUL;
    constexpr unsigned long CERT_E_CHAINING = 0x800B010AUL;
    constexpr unsigned long CERT_E_EXPIRED = 0x800B0101UL;
    constexpr unsigned long CERT_E_WRONG_USAGE = 0x800B0110UL;
    constexpr unsigned long CERT_E_REVOKED = 0x800B010CUL;
    constexpr unsigned long CERT_E_REVOCATION_FAILURE = 0x800B010EUL;
    constexpr unsigned long CERT_E_INVALID_NAME = 0x800B0114UL;
    constexpr unsigned long CERT_E_INVALID_POLICY = 0x800B0113UL;
    constexpr unsigned long CERT_E_CRITICAL = 0x800B0105UL;
    constexpr unsigned long NTE_BAD_SIGNATURE = 0x80090006UL;
    constexpr unsigned long NTE_NOT_FOUND = 0x80090011UL;
    constexpr unsigned long ERROR_FILE_NOT_FOUND = 2UL;
    constexpr unsigned long ERROR_PATH_NOT_FOUND = 3UL;
    constexpr unsigned long ERROR_ACCESS_DENIED = 5UL;
    constexpr unsigned long ERROR_NOT_ENOUGH_MEMORY = 8UL;
    constexpr unsigned long ERROR_OUTOFMEMORY = 14UL;
    constexpr unsigned long ERROR_INVALID_HANDLE = 6UL;
    constexpr unsigned long ERROR_SHARING_VIOLATION = 32UL;

    switch (status) {
        case TRUST_E_NOSIGNATURE:
        case TRUST_E_SUBJECT_FORM_UNKNOWN:
        case NTE_NOT_FOUND:
            return ModuleTrustState::Unsigned;
        case TRUST_E_BAD_DIGEST:
        case TRUST_E_BASIC_CONSTRAINTS:
        case TRUST_E_CERT_SIGNATURE:
        case TRUST_E_EXPLICIT_DISTRUST:
        case TRUST_E_TIME_STAMP:
        case TRUST_E_SUBJECT_NOT_TRUSTED:
        case CRYPT_E_SECURITY_SETTINGS:
        case CRYPT_E_NO_MATCH:
        case CERT_E_UNTRUSTEDROOT:
        case CERT_E_UNTRUSTEDTESTROOT:
        case CERT_E_CHAINING:
        case CERT_E_EXPIRED:
        case CERT_E_WRONG_USAGE:
        case CERT_E_REVOKED:
        case CERT_E_REVOCATION_FAILURE:
        case CERT_E_INVALID_NAME:
        case CERT_E_INVALID_POLICY:
        case CERT_E_CRITICAL:
        case NTE_BAD_SIGNATURE:
            return ModuleTrustState::Invalid;
        case TRUST_E_PROVIDER_UNKNOWN:
        case ERROR_FILE_NOT_FOUND:
        case ERROR_PATH_NOT_FOUND:
        case ERROR_ACCESS_DENIED:
        case ERROR_NOT_ENOUGH_MEMORY:
        case ERROR_OUTOFMEMORY:
        case ERROR_INVALID_HANDLE:
        case ERROR_SHARING_VIOLATION:
            return ModuleTrustState::Unavailable;
        default:
            // Unknown errors are not trusted as verified or unsigned.
            return ModuleTrustState::Unavailable;
    }
}

// ET's color escape is '^' followed by one printable non-'^' byte. Preserve
// valid pairs and replace non-printable/command-breaking bytes with spaces.
inline std::string SanitizePublisher(const char* source, size_t limit) {
    if (!source || !limit) return std::string();
    std::string result;
    for (size_t i = 0; source[i] && result.size() < limit; ++i) {
        const unsigned char c = static_cast<unsigned char>(source[i]);
        if (c < 32 || c == 127 || c == '"' || c == '\\' || c == ';' || c == '^') {
            result.push_back(' ');
        } else {
            result.push_back(static_cast<char>(c));
        }
    }
    while (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}

} // namespace rules
} // namespace przac
