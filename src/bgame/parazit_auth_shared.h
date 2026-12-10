#ifndef BGAME_PARAZIT_AUTH_SHARED_H
#define BGAME_PARAZIT_AUTH_SHARED_H

#include <bgame/parazit_sha1.h>

///////////////////////////////////////////////////////////////////////////////
// Authentication constants shared between client (cgame) and server (game)
// Based on ETJump implementation
///////////////////////////////////////////////////////////////////////////////

namespace parazit_auth {
    // Server -> Client commands
    const char* const CMD_GUID_REQUEST = "guid_request";
    
    // Client -> Server commands
    // Using "authenticate" like ETJump does - no trap_AddCommand needed
    const char* const CMD_AUTHENTICATE = "authenticate";

    // Constants
    const int GUID_LENGTH = 40;  // SHA1 hash length in hex
    const int HWID_LENGTH = 40;  // SHA1 hash length in hex

    constexpr int ROLE_KEY_LENGTH = 32;
    constexpr int ROLE_NONCE_LENGTH = 32;
    constexpr int ROLE_PROOF_LENGTH = 40;
    constexpr char CMD_ROLE_CHALLENGE[] = "parazit_role_challenge";
    constexpr char CMD_ROLE_PROOF[] = "parazit_role_proof";
    constexpr char CMD_ROLE_ACK[] = "parazit_role_ack";

    inline bool isRoleHex(const std::string& value, size_t length) {
        return value.size() == length &&
            value.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos;
    }

    // Both endpoints use the existing Parazit SHA1 implementation.
    // Callers validate the fixed-length key before computing the keyed proof.
    inline std::string roleProof(const std::string& key, const std::string& nonce,
                                 const std::string& guid) {
        std::string innerPad(64, '\x36');
        std::string outerPad(64, '\x5c');
        for (size_t i = 0; i < ROLE_KEY_LENGTH; ++i) {
            innerPad[i] ^= key[i];
            outerPad[i] ^= key[i];
        }

        const std::string message = innerPad + "PARAZIT auto roles v1:" + nonce + guid;
        uint8_t digest[20];
        parazit_sha1::SHA1 inner;
        inner.update(reinterpret_cast<const uint8_t*>(message.data()), message.size());
        inner.finalize(digest);
        outerPad.append(reinterpret_cast<const char*>(digest), sizeof(digest));
        return parazit_sha1::hashString(outerPad);
    }
}

#endif // BGAME_PARAZIT_AUTH_SHARED_H
