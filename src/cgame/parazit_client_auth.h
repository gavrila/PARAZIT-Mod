#ifndef CGAME_PARAZIT_CLIENT_AUTH_H
#define CGAME_PARAZIT_CLIENT_AUTH_H

#include <string>

// Undefine min/max macros that conflict with C++ Standard Library
// These are defined in q_shared.h but conflict with std::min/std::max used internally by STL
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

///////////////////////////////////////////////////////////////////////////////
// Client-side authentication module
///////////////////////////////////////////////////////////////////////////////

namespace parazit_client_auth {

// Initialize authentication system
void init();

// Process per-frame authentication tasks
void frame();

// Shutdown authentication system
void shutdown();

// Handle server command for GUID request
void handleGuidRequest();
void handleRoleChallenge(const std::string& nonce);
void acknowledgeRoleProof();

// Login function - sends authentication to server
void login();

// Get or generate GUID
std::string getGuid();

// Collect hardware ID
std::string getHwid();

} // namespace parazit_client_auth

#endif // CGAME_PARAZIT_CLIENT_AUTH_H
