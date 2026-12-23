#include <cgame/przac/przac_authenticode.h>
#include <cgame/przac/przac_authenticode_rules.h>
#include <cassert>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vector>

static std::string WideToUtf8(const wchar_t* input) {
    if (!input || !*input) return std::string();
    const int length = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
        input, -1, NULL, 0, NULL, NULL);
    if (length <= 1) return std::string();
    std::string output(static_cast<size_t>(length), '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
        input, -1, output.data(), length, NULL, NULL)) return std::string();
    output.resize(static_cast<size_t>(length - 1));
    return output;
}
#endif

int main() {
    using przac::ModuleTrustState;
    using przac::VerifyModuleAuthenticode;

    // Missing, overlong and non-verifiable inputs must fail closed.
    assert(VerifyModuleAuthenticode("").state == ModuleTrustState::Unavailable);
    assert(VerifyModuleAuthenticode(std::string(40000, 'a')).state ==
           ModuleTrustState::Unavailable);
    assert(!przac::rules::ValidModulePathForVerification("bad\npath.dll"));
    assert(przac::rules::ClassifyAuthenticodeError(0x800B0100UL) ==
           ModuleTrustState::Unsigned);
    assert(przac::rules::ClassifyAuthenticodeError(0x80096010UL) ==
           ModuleTrustState::Invalid);
    assert(przac::rules::ClassifyAuthenticodeError(0x800B0001UL) ==
           ModuleTrustState::Unavailable);

    const auto clean = przac::rules::SanitizePublisher(
        "Bad;Name^1\"\\\nPublisher", 96);
    assert(clean == "Bad Name 1   Publisher");
    assert(clean.find(';') == std::string::npos);
    assert(clean.find('^') == std::string::npos);
    assert(clean.find('"') == std::string::npos);

#ifndef _WIN32
    // Non-Windows builds never claim Authenticode verification.
    assert(VerifyModuleAuthenticode("/nonexistent/parazit/module.dll").state ==
           ModuleTrustState::Unavailable);
    assert(VerifyModuleAuthenticode("/tmp").state ==
           ModuleTrustState::Unavailable);
#else
    // Missing file and directory inputs report unavailable, not trusted.
    assert(VerifyModuleAuthenticode("C:\\parazit-no-such-dir\\module.dll").state ==
           ModuleTrustState::Unavailable);

    wchar_t systemDirectory[MAX_PATH] = {};
    const UINT systemLength = GetSystemDirectoryW(systemDirectory, MAX_PATH);
    assert(systemLength > 0 && systemLength < MAX_PATH);
    const std::string systemUtf8 = WideToUtf8(systemDirectory);
    assert(!systemUtf8.empty());
    assert(VerifyModuleAuthenticode(systemUtf8).state ==
           ModuleTrustState::Unavailable);

    // This regression binary is built unsigned; verification must say so
    // instead of trusting it or treating an unsigned binary as verified.
    std::vector<wchar_t> modulePath(32768);
    const DWORD moduleLength = GetModuleFileNameW(
        NULL, modulePath.data(), static_cast<DWORD>(modulePath.size()));
    assert(moduleLength > 0 && moduleLength < modulePath.size());
    const auto unsignedReport =
        VerifyModuleAuthenticode(WideToUtf8(modulePath.data()));
    assert(unsignedReport.state == ModuleTrustState::Unsigned);

    // A trusted Microsoft-signed system module must verify and expose its
    // sanitized publisher certificate name.
    const std::wstring ntdllPath =
        std::wstring(systemDirectory) + L"\\ntdll.dll";
    const auto verifiedReport = VerifyModuleAuthenticode(WideToUtf8(ntdllPath.c_str()));
    assert(verifiedReport.state == ModuleTrustState::Verified);
    assert(!verifiedReport.publisher.empty());

    // Tampering with a signed module must be classified invalid, never
    // unsigned/trusted, proving WinVerifyTrust validated the content digest.
    wchar_t tempDirectory[MAX_PATH] = {};
    wchar_t tempName[MAX_PATH] = {};
    const DWORD tempLength = GetTempPathW(MAX_PATH, tempDirectory);
    assert(tempLength > 0 && tempLength < MAX_PATH);
    assert(GetTempFileNameW(tempDirectory, L"prz", 0, tempName) != 0);
    assert(CopyFileW(ntdllPath.c_str(), tempName, FALSE) != 0);
    HANDLE handle = CreateFileW(tempName, GENERIC_READ | GENERIC_WRITE, 0, NULL,
                                OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    assert(handle != INVALID_HANDLE_VALUE);
    const DWORD tamperOffset = 0x1000;
    assert(SetFilePointer(handle, tamperOffset, NULL, FILE_BEGIN) == tamperOffset);
    unsigned char originalByte = 0;
    DWORD transferred = 0;
    assert(ReadFile(handle, &originalByte, 1, &transferred, NULL) &&
           transferred == 1);
    originalByte ^= 0xFF;
    assert(SetFilePointer(handle, tamperOffset, NULL, FILE_BEGIN) == tamperOffset);
    assert(WriteFile(handle, &originalByte, 1, &transferred, NULL) &&
           transferred == 1);
    assert(FlushFileBuffers(handle) != 0);
    CloseHandle(handle);
    const auto tamperedReport = VerifyModuleAuthenticode(WideToUtf8(tempName));
    DeleteFileW(tempName);
    assert(tamperedReport.state == ModuleTrustState::Invalid);
#endif
    return 0;
}
