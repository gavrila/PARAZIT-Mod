# PRZAC

## Overview

PRZAC is the client and server integrity system included with PARAZIT-Mod. See
the upstream credits and license below.

## Upgrade an existing server

Stop the server before installing the updated build. On startup, the server imports
previous rules, logs, and screenshots into `przac/`, leaving the originals intact. Rule and log
copies are also stored in `przac/legacy/` so you can recover them if a configured PRZAC file
already exists. An unedited factory rule can be replaced by its legacy counterpart. Existing
custom PRZAC files and screenshots with the same name are preserved.

Use the `przac_*` settings and `!przac_*` commands for new configurations. A
non-default PRZAC setting takes precedence when migrating older settings.

**Version:** Bundled with PARAZIT-Mod 2.5.x

**Author:** jay1110

**License:** GPLv3 for the combined mod; existing Apache 2.0 grants preserved (see repository LICENSE).

---

## Features

### Screenshot System
- ✅ **FULLY FUNCTIONAL** - Works with stock ET engine (no modifications needed)
- Server can request screenshots from any connected client
- **Format: JPG** (JPEG format via engine's screenshotJPEG command)
- Screenshots transmitted to server, then deleted from client
- Naming convention: `przac/screenshots/<timestamp>_<guid-suffix>.jpg`
- 5-second timeout for file polling
- **Implementation**: File-based using engine's native screenshot functionality

### Cheat Detection
- **CVAR scanning**: Detect modified/illegal CVARs (✅ ACTIVE)
- **Forced CVAR enforcement**: Server can force specific CVAR values or ranges (✅ ACTIVE)
- **Cheat CVAR detection**: Detect presence of known cheat CVARs (✅ ACTIVE)
- **Module/DLL scanning**: Scan loaded modules for known cheat signatures (✅ ACTIVE)
- **Wallhack detection**: Monitor renderer CVARs for illegal modifications (✅ ACTIVE)
- **Checksum validation**: Validate modules against known cheat database (✅ ACTIVE)

### Server-Side Features
- Player tracking with PRZAC status monitoring
- Violation logging with timestamps to `fs_homepath/fs_game/przac/przac.log`
- Configurable auto-kick/ban on detection
- Admin notifications of violations
- Screenshot storage with metadata

### Client-Side Features
- Regular heartbeat messages to the server
- Screenshot capture and transmission through the engine API
- Configurable CVAR checks and forced-CVAR enforcement
- Loaded-module path and hash reporting when `przac_moduleScan` is enabled
- Windows process-memory fingerprint scanning only when `przac_memoryScan` is explicitly enabled
- Renderer-flag tamper reporting for modified render submissions and player-head depth flags

PRZAC does not enumerate other processes, detect debuggers, inspect private keys, or
claim general function-hook/code-integrity detection. The optional memory scanner
reads selected readable regions of the current game process on Windows; it does not
send memory contents to the server, only fixed server-defined rule identifiers and
scan status. It is disabled by default.

---

## Server Configuration

### CVARs

Add these to your server configuration:

```
// Enable/disable PRZAC
seta przac_enable "1"

// Screenshot quality (1-100, default: 85)
seta przac_screenshotQuality "85"

// Screenshot storage path
seta przac_screenshotPath "przac/screenshots/"

// Enable CVAR checking
seta przac_checkCvars "1"

// Enable wallhack detection
seta przac_checkWallhack "1"

// Auto-ban on detection (0=disabled, 1=enabled)
seta przac_autoBan "0"

// Auto-kick on detection (0=disabled, 1=enabled)
seta przac_autoKick "1"

// Log file path
seta przac_logFile "przac/przac.log"

// Heartbeat timeout in milliseconds (default: 60000 = 60 seconds)
seta przac_heartbeatTimeout "60000"

// CVAR configuration file path
seta przac_cvarFile "przac/przac_cvars.cfg"

// Cheat signature database file path
seta przac_cheatFile "przac/przac_cheats.cfg"

// Forced CVAR configuration file
seta przac_forceCvarFile "przac/przac_forcecvar.cfg"

// Cheat CVAR scanner configuration file
seta przac_cheatCvarFile "przac/przac_cvarscan.cfg"

// Cheat database file
seta przac_cheatDbFile "przac/przac_cheats.cfg"

// Loaded-module hash reports (0=disabled, 1=enabled; default: 1)
seta przac_moduleScan "1"

// Optional Windows process-memory fingerprint scan (0=disabled, 1=enabled; default: 0)
seta przac_memoryScan "0"
```

`przac_moduleScan` reports loaded client modules and checks configured module
signatures. Existing clients and servers keep the MD5/SHA-1 report format;
updated clients also send a supplemental SHA-256 digest and bounded advisory
Windows Authenticode status (verified, unsigned, invalid or unavailable with a
sanitized publisher name) when the server advertises support. Client-reported
trust is diagnostic only and never overrides the server MD5 denylist, module
signatures or explicit `allow` rules. Diagnostic output is bounded to four
sanitized per-module lines and one summary per scan. `przac_memoryScan` is an
independent opt-in for the Windows-only process-memory fingerprint scanner.
Disabling it leaves module reports unchanged. It has no effect on non-Windows
clients. Both settings require PRZAC to be enabled.

### Cheat signature database (`przac_cheats.cfg`)

Each rule is `type,name_pattern,sha1_checksum,action`:

- **type**: `exe`, `dll` or `process`.
- **name_pattern**: whole module basename, case-insensitive. `*` is the only
  wildcard (for example `cheatengine*`); plain names are exact matches, so
  `hook.dll` does not match the legitimate `aswhook.dll` security module.
- **sha1_checksum**: full SHA1 of the module, or `*` for any checksum.
- **action**: `kick`, `ban`, `log` or `allow`. `allow` marks a trusted module
  and wins over every enforcement rule regardless of rule order.

The shipped database trusts the Avast/AVG/Norton hook modules
(`aswhook.dll`, `aswhookx.dll`) with `allow` rules, and name-based signatures
never fire on these basenames even without the rules. The MD5 denylist
(`przac_md5.cfg`) still applies to their content, so a real cheat cannot hide
behind those names. Explicit `allow` rules always take precedence over
enforcement rules regardless of file order. If older packages banned players
for `aswhook.dll`, remove those false-positive bans from the admin database.

### Module digest and Authenticode reporting

Updated Windows clients validate loaded module files with the operating
system Authenticode verifier (WinVerifyTrust), extract a bounded sanitized
publisher display name from the signer certificate and compute SHA-256 in
addition to the historical MD5/SHA-1 digests. Results are sent in a separate
optional command only when the server advertises support; legacy clients send
only the original command and legacy servers ignore the extra key. The new
digest command is validated, bounded and logged at most four sanitized module
lines plus one summary per scan. The trust result is strictly advisory
telemetry: it never clears an MD5 denylist entry, disables a module signature,
or changes server enforcement rules. On non-Windows or unavailable
verification, the status is `unavailable`.

---

## Admin Commands

Forced cvars from `przac_forceCvarFile` are enforced continuously by updated PARAZIT-Mod
clients while PRZAC is enabled. `forcecvar name value` and `sv_cvar name EQ value`
lock a value; `sv_cvar name IN minimum maximum` permits changes within the range.
Rules are restored after `vid_restart` and replaced when the configuration is
reloaded. Background status and module reports wait for a quiet interval in the
client command stream so they can coexist with engine flood protection.

All PRZAC commands require admin privileges. Use the `!` prefix in-game chat.

| Command | Description | Usage |
|---------|-------------|-------|
| `!przac_screenshot` | Request screenshot from specific player | `!przac_screenshot <player> [quality]` |
| `!przac_screenshotall` | Request screenshot from all players | `!przac_screenshotall [quality]` |
| `!przac_status` | Show PRZAC status for all or specific player | `!przac_status [player]` |
| `!przac_reload` | Reload the rule files | `!przac_reload` |

### Numeric CVAR rules

`przac_cvarFile` loads optional numeric validation rules. Each non-comment line
uses `cvar_name,expected_value,tolerance`; the accepted inclusive range is
`expected_value - tolerance` through `expected_value + tolerance`. For example,
`r_fullbright,0,0` requires exactly `0`. Names may contain only ASCII letters,
digits, underscores and periods. Values and tolerances must be finite decimal
numbers, tolerance cannot be negative, and the loader accepts at most 128
unique rules from a file no larger than 64 KiB. Duplicate names replace earlier
entries. Invalid lines are skipped with a line-number diagnostic. A successfully
loaded rule overrides the built-in range for that CVAR. The shipped file
contains the conservative `r_fullbright,0,0` rule, which matches the built-in
policy; additional rules should be added only after validation on the supported
client and renderer versions. Built-in protection remains active when the file
is empty.
If the file cannot be read, the previously loaded custom rules are retained.

For a selected player the status output distinguishes reports accepted by the
server from the number the client claimed when completing its last scan. A
difference can indicate dropped commands or an incomplete scan. Neither a
completion report nor matching counts certify a clean client.
Client cvar replies exclude the local auto-role key and engine passwords.

**Note:** The `!przac_kick` and `!przac_ban` commands have been removed. Use the standard parazit `!kick` and `!ban` commands instead.

### Examples

```
// Request screenshot from player "john" with quality 90
!przac_screenshot john 90

// Request screenshots from all players with default quality (85)
!przac_screenshotall

// Show PRZAC status for all connected players
!przac_status

// Show PRZAC status for specific player
!przac_status john

// Use standard parazit commands for kicking/banning:
!kick john Suspected wallhack
!ban john Confirmed aimbot
```

---

## Network Protocol

PRZAC uses the following message types for client-server communication:

| Message Type | Direction | Description |
|--------------|-----------|-------------|
| `PRZAC_MSG_HEARTBEAT` | Client → Server | Regular status update (every 30 seconds) |
| `PRZAC_MSG_SS_REQUEST` | Server → Client | Request screenshot |
| `PRZAC_MSG_SS_DATA` | Client → Server | Screenshot data (450 byte chunks, hex-encoded) |
| `PRZAC_MSG_SS_COMPLETE` | Client → Server | Screenshot transfer complete |
| `PRZAC_MSG_VIOLATION` | Client → Server | Self-reported violation |
| `PRZAC_MSG_STATUS` | Server → Client | PRZAC status/version check |
| `PRZAC_MSG_CVAR_REQUEST` | Server → Client | Request CVAR values |
| `PRZAC_MSG_CVAR_RESPONSE` | Client → Server | CVAR values response |

**Note:** Screenshot data is sent in 450-byte chunks (900 hex characters) with 2 chunks per frame to prevent command buffer overflow.

---

## Violation Types

PRZAC can detect and log the following violation types:

| Violation Type | Description |
|----------------|-------------|
| `PRZAC_VIOLATION_CVAR` | Illegal CVAR detected or forced CVAR mismatch |
| `PRZAC_VIOLATION_WALLHACK` | Wallhack detected (via CVAR monitoring) |
| `PRZAC_VIOLATION_CHECKSUM` | File/module checksum mismatch or known cheat detected |
| `PRZAC_VIOLATION_SS_BLOCKED` | Screenshot blocked/faked |
| `PRZAC_VIOLATION_TAMPER` | PRZAC client tampered/disabled or cheat CVAR detected |
| `PRZAC_VIOLATION_NO_RESPONSE` | No response from client |

---

## Platform Support and Scope

Loaded-module discovery and hashing has platform-specific implementations for
Windows, macOS, Linux, Android, FreeBSD, and NetBSD; WebAssembly excludes the
native module scanner. Process-memory fingerprint scanning is implemented only
for Windows and remains off unless `przac_memoryScan` is enabled. Feature support
also depends on the client build and engine APIs. Server configuration and
diagnostic commands are listed above; runtime acceptance should be performed with
the exact client build deployed to the server.

## Implemented Components

- Server heartbeat and client status tracking.
- Screenshot request, capture, bounded transfer, validation, and server storage.
- Forced-CVAR rules, numeric CVAR validation, and cheat-CVAR scanning.
- Loaded-module path/hash reporting and configured signature checks.
- Optional Windows process-memory fingerprint matching (disabled by default).
- Renderer-flag tamper reports, limited to the checks described above.
- Violation logging, administrative status and screenshot commands, and configurable
  kick/ban handling.

---

## Technical Notes

### Screenshot Implementation

**Current Status - WORKING**:
- ✅ **Screenshot capture is ENABLED** using engine's native screenshot command
- ✅ File-based approach works with stock ET engine (no modifications needed)
- ✅ JPEG format using engine's native screenshotJPEG command
- ✅ Hex-encoded transmission in 450-byte chunks
- ✅ Network protocol for screenshots implemented

**How It Works**:
The screenshot system uses the stock Wolfenstein: Enemy Territory engine's built-in screenshot functionality:

1. **Trigger**: Client sends `screenshotJPEG <filename>` command to engine
2. **Capture**: Engine captures framebuffer and saves JPEG to disk
3. **Poll**: Client polls each frame for file existence
4. **Read**: Once file exists, client reads it from disk
5. **Send**: Client transmits file data to server in chunks
6. **Cleanup**: Client deletes screenshot file after transmission

**Implementation Details**:
- Uses `trap_SendConsoleCommand("screenshotJPEG filename")` to trigger capture
- Polls for file using `trap_FS_FOpenFile()` each frame
- 5-second timeout if file doesn't appear
- File is deleted after successful transmission using `trap_FS_Delete()`
- Works with standard ET engine - no custom engine required

**Advantages**:
- ✅ No engine modifications needed
- ✅ Uses proven, stable engine screenshot code
- ✅ Compatible with all ET engine versions
- ✅ Screenshot quality controlled by engine cvars

### Network Integration

The network protocol is fully implemented and operational:

1. ✅ Server commands registered and working
2. ✅ Client command handlers implemented
3. ✅ PRZAC message parsing on both client and server
4. ✅ Screenshot data transmission with hex encoding
5. ✅ CVAR request/response system active
6. ✅ Heartbeat system operational
7. ✅ **Module/DLL scanning integrated**
8. ✅ **Client violation reporting system**
9. ✅ **Anti-tamper detection integrated**

### Anti-Tamper System

The implemented renderer checks observe render submissions and world-space player
head flags. They report a fixed reason code when unexpected render flags are changed
or `RF_DEPTHHACK` appears on a player head. Checks wait for the renderer to warm up,
skip demo playback, and send at most one report until reset. This is a narrow renderer
integrity signal; it is not debugger, process, network-tool, general code-integrity,
or function-hook detection.

---

## Future Enhancements

- **Real-time screenshot viewing**: View screenshots directly in admin panel
- **Automated analysis**: Machine learning-based cheat detection
- **Replay system**: Record suspicious player actions for review
- **Integration with ban databases**: Share ban information across servers
- **Web dashboard**: Monitor PRZAC status and violations via web interface

---

## Credits

- **Original Parazit**: Jaybird
- **PRZAC Implementation**: jay1110
- **Inspired by**: Nitmod anticheat, PunkBuster

---

## License

PRZAC is part of the combined GPLv3 mod distribution; existing Apache 2.0 grants for applicable original code remain in force.

See LICENSE file for details.

## 3.4.0 PRZAC 2.0 additions

- **Structured detection log retention:** `przac_logRetentionDays` defaults to 30 days (`przac_logRetentionDays 0` disables pruning; positive values are clamped to 1-3650). At PRZAC initialization, old lines whose `[YYYY-MM-DD HH:MM:SS]` timestamp is older than the window are removed atomically; unparseable lines are retained. The log path remains `przac_logFile`.
- **Security status backend:** the server-authoritative `securitypanel` handler and client response handler remain implemented. Regular connected players receive only their own protection state and retention; moderators with `evidenceReview` receive additional aggregate counts (flagged clients, recorded events, loaded MD5 rules). Client-reported trust never overrides server deny rules. The original 3.2.6 Stable menus remain in use; new 3.4.0 panel screens were removed.
- **Existing protections preserved:** readable `aswhook.dll` exemption, exact basename / explicit wildcard matching, MD5 deny-rule precedence over valid Authenticode, SHA-256 advisory reports, server-side deny/allow policy, screenshots and report review remain unchanged. The handler never exposes credentials or raw logs.
- **Administration backend:** the separate `adminpanel` handler requires an authenticated admin level and is retained as a read-only server-authoritative summary. Existing commands (mute/unmute/kick/spectate/putteam/slap) retain their permission checks and audit logging; no privilege bypass is introduced.
- **Private report export:** reviewers can export up to 1000 sanitized reports from the last 90 days to `przac/reports/reports-<epoch>.csv` using client command `reportexport` (5-second per-slot limit). CSV fields are sanitized and spreadsheet-formula neutralized; only the relative file name is returned to the client.
