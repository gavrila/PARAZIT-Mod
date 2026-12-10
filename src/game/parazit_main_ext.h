#ifndef GAME_PARAZIT_MAIN_EXT_H
#define GAME_PARAZIT_MAIN_EXT_H

///////////////////////////////////////////////////////////////////////////////
// PARAZIT Main Extensions
// Handles commands that need to be processed before client state checks
// Similar to ETJump's OnClientCommand pattern
///////////////////////////////////////////////////////////////////////////////

#include <bgame/q_shared.h>

// Forward declaration
struct gentity_s;
typedef struct gentity_s gentity_t;

namespace parazit {

///////////////////////////////////////////////////////////////////////////////

// Called from ClientCommand BEFORE the ent->client check
// This allows handling of commands like 'authenticate' that arrive
// before the client is fully connected.
// Returns qtrue if command was handled, qfalse to continue normal processing
qboolean OnClientCommand(int clientNum, const char* cmd);
void RequestAutoRoleProof(int clientNum);

///////////////////////////////////////////////////////////////////////////////

} // namespace parazit

#endif // GAME_PARAZIT_MAIN_EXT_H
