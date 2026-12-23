#include <cgame/przac/przac_authenticode.h>
#include <cgame/przac/przac_authenticode_rules.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <wintrust.h>
#include <softpub.h>
#include <wincrypt.h>
#include <vector>
#endif

namespace przac {

ModuleTrustReport VerifyModuleAuthenticode(const std::string& path) {
    ModuleTrustReport report;
#ifndef _WIN32
    (void)path;
    report.state = ModuleTrustState::Unavailable;
    return report;
#else
    if (!rules::ValidModulePathForVerification(path))
        return report;

    // Convert UTF-8 module path to UTF-16 for WinVerifyTrust.
    const int needed = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                           path.c_str(), static_cast<int>(path.size()), NULL, 0);
    if (needed <= 0) {
        report.state = ModuleTrustState::Unavailable;
        return report;
    }
    std::vector<wchar_t> widePath(static_cast<size_t>(needed) + 1, L'\0');
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path.c_str(),
                            static_cast<int>(path.size()), widePath.data(), needed) != needed) {
        report.state = ModuleTrustState::Unavailable;
        return report;
    }

    WINTRUST_FILE_INFO fileInfo = {};
    fileInfo.cbStruct = sizeof(fileInfo);
    fileInfo.pcwszFilePath = widePath.data();
    fileInfo.hFile = NULL;
    fileInfo.pgKnownSubject = NULL;

    WINTRUST_DATA trustData = {};
    trustData.cbStruct = sizeof(trustData);
    trustData.pPolicyCallbackData = NULL;
    trustData.pSIPClientData = NULL;
    trustData.dwUIChoice = WTD_UI_NONE;
    trustData.fdwRevocationChecks = WTD_REVOKE_NONE;
    trustData.dwUnionChoice = WTD_CHOICE_FILE;
    trustData.pFile = &fileInfo;
    trustData.dwStateAction = WTD_STATEACTION_VERIFY;
    trustData.dwProvFlags = WTD_CACHE_ONLY_URL_RETRIEVAL;
    trustData.hWVTStateData = NULL;
    trustData.pwszURLReference = NULL;
    trustData.dwUIContext = 0;

    GUID action = WINTRUST_ACTION_GENERIC_VERIFY_V2;
    const LONG status = WinVerifyTrust(NULL, &action, &trustData);
    report.status = status;

    if (status == ERROR_SUCCESS) {
        report.state = ModuleTrustState::Verified;
        // Extract the signer certificate publisher display name. WinVerifyTrust
        // validated the Authenticode digest, certificate chain and EKU.
        HCERTSTORE store = NULL;
        HCRYPTMSG message = NULL;
        DWORD encoding = 0, contentType = 0, formatType = 0;
        if (CryptQueryObject(CERT_QUERY_OBJECT_FILE, widePath.data(),
                             CERT_QUERY_CONTENT_FLAG_PKCS7_SIGNED_EMBED,
                             CERT_QUERY_FORMAT_FLAG_BINARY, 0,
                             &encoding, &contentType, &formatType,
                             &store, &message, NULL)) {
            DWORD signerSize = 0;
            if (message && CryptMsgGetParam(message, CMSG_SIGNER_INFO_PARAM, 0, NULL, &signerSize) &&
                signerSize > 0 && signerSize <= 65536) {
                std::vector<unsigned char> signerBuffer(signerSize);
                if (CryptMsgGetParam(message, CMSG_SIGNER_INFO_PARAM, 0,
                                     signerBuffer.data(), &signerSize)) {
                    const CMSG_SIGNER_INFO* signerInfo =
                        reinterpret_cast<const CMSG_SIGNER_INFO*>(signerBuffer.data());
                    CERT_INFO certInfo = {};
                    certInfo.Issuer = signerInfo->Issuer;
                    certInfo.SerialNumber = signerInfo->SerialNumber;
                    PCCERT_CONTEXT signer = CertFindCertificateInStore(
                        store, X509_ASN_ENCODING | PKCS_7_ASN_ENCODING, 0,
                        CERT_FIND_SUBJECT_CERT, &certInfo, NULL);
                    if (signer) {
                        char name[512] = {};
                        if (CertGetNameStringA(signer, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0,
                                               NULL, name, sizeof(name)) > 1) {
                            report.publisher = rules::SanitizePublisher(name, 127);
                        }
                        CertFreeCertificateContext(signer);
                    }
                }
            }
            if (message) CryptMsgClose(message);
            if (store) CertCloseStore(store, 0);
        }
        if (report.publisher.empty()) {
            // A valid signed PE can theoretically omit a displayable CN. Keep
            // the verified state but do not invent a publisher.
            report.publisher.clear();
        }
    } else {
        report.state = rules::ClassifyAuthenticodeError(static_cast<unsigned long>(status));
    }

    // Release WinVerifyTrust state data when verification ran.
    trustData.dwStateAction = WTD_STATEACTION_CLOSE;
    WinVerifyTrust(NULL, &action, &trustData);
    return report;
#endif
}

} // namespace przac
