#ifndef BGAME_PRZAC_COMMON_H
#define BGAME_PRZAC_COMMON_H

///////////////////////////////////////////////////////////////////////////////
// PRZAC - Jays Parazit AntiCheat
// Common definitions shared between client and server
///////////////////////////////////////////////////////////////////////////////

// PRZAC Version
#define PRZAC_VERSION_MAJOR  1
#define PRZAC_VERSION_MINOR  2
#define PRZAC_VERSION_PATCH  1
#define PRZAC_VERSION_STRING "1.2.1"

// Binary Message Protocol Magic
#define PRZAC_BINARY_MAGIC   0x4A584143  // "PRZAC" in hex

// Binary Message Header (8 bytes)
#pragma pack(push, 1)
typedef struct przacBinaryHeader_s {
    unsigned int    magic;      // PRZAC_BINARY_MAGIC
    unsigned short  type;       // przacMessageType_t
    unsigned short  dataLen;    // Length of data following header
} przacBinaryHeader_t;
#pragma pack(pop)

// Network Protocol Message Types
typedef enum {
    PRZAC_MSG_HEARTBEAT      = 0,    // Client -> Server: Regular status update
    PRZAC_MSG_SS_REQUEST     = 1,    // Server -> Client: Request screenshot
    PRZAC_MSG_SS_DATA        = 2,    // Client -> Server: Screenshot data chunk
    PRZAC_MSG_SS_COMPLETE    = 3,    // Client -> Server: Screenshot transfer complete
    PRZAC_MSG_VIOLATION      = 4,    // Client -> Server: Self-reported violation
    PRZAC_MSG_STATUS         = 5,    // Server -> Client: PRZAC status/version check
    PRZAC_MSG_CVAR_REQUEST   = 6,    // Server -> Client: Request CVAR values
    PRZAC_MSG_CVAR_RESPONSE  = 7,    // Client -> Server: CVAR values response
    PRZAC_MSG_MODULE         = 8,    // Client -> Server: Module info (binary channel)
    PRZAC_MSG_MODULE_COMPLETE= 9,    // Client -> Server: Module scan complete
    _PRZAC_MSG_MAX
} przacMessageType_t;

// Violation Types
typedef enum {
    PRZAC_VIOLATION_NONE             = 0,
    PRZAC_VIOLATION_CVAR             = 1,    // Illegal CVAR detected
    PRZAC_VIOLATION_WALLHACK         = 2,    // Wallhack detected
    PRZAC_VIOLATION_CHECKSUM         = 4,    // File checksum mismatch
    PRZAC_VIOLATION_SS_BLOCKED       = 5,    // Screenshot blocked/faked
    PRZAC_VIOLATION_TAMPER           = 6,    // PRZAC client tampered/disabled
    PRZAC_VIOLATION_NO_RESPONSE      = 7,    // No response from client
    PRZAC_VIOLATION_GAMEHACK         = 8,    // Confirmed cheat; screenshot then kick or configured automatic ban
    _PRZAC_VIOLATION_MAX
} przacViolationType_t;

// Client Status Flags
typedef enum {
    PRZAC_STATUS_NONE        = 0x00,
    PRZAC_STATUS_CONNECTED   = 0x01, // PRZAC client connected
    PRZAC_STATUS_VERIFIED    = 0x02, // Client version verified
    PRZAC_STATUS_HEARTBEAT   = 0x04, // Recent heartbeat received
    PRZAC_STATUS_CLEAN       = 0x08, // No violations detected
    PRZAC_STATUS_FLAGGED     = 0x10, // Client flagged for investigation
    PRZAC_STATUS_BANNED      = 0x20, // Client banned by PRZAC
} przacStatusFlags_t;

// Screenshot Constants
#define PRZAC_SS_CHUNK_SIZE      8192    // Screenshot data chunk size (8KB)
#define PRZAC_SS_MAX_SIZE        (1024 * 1024 * 2) // Max screenshot size (2MB)
#define PRZAC_SS_QUALITY_MIN     1
#define PRZAC_SS_QUALITY_MAX     100
#define PRZAC_SS_QUALITY_DEFAULT 85

// Command Data Transmission Constants
#define PRZAC_CMD_DATA_CHUNK_SIZE 450    // Max binary data chunk for commands (450 bytes = 900 hex chars, fits in 1024 limit)

// Screenshot Request Obfuscation - use innocent-looking command names
#define PRZAC_NUM_OBFUSCATED_CMDS 5
// Declared here, defined in przac_server.cpp (server only)
extern const char* przacObfuscatedCmds[PRZAC_NUM_OBFUSCATED_CMDS];

// Heartbeat Constants
#define PRZAC_HEARTBEAT_INTERVAL 30000   // Heartbeat interval (30 seconds)
#define PRZAC_HEARTBEAT_TIMEOUT  60000   // Heartbeat timeout (60 seconds)

// Protected CVARs (examples - expand as needed)
#define PRZAC_MAX_PROTECTED_CVARS 64

// PRZAC Player Data Structure (Server-side)
typedef struct przacPlayerData_s {
    int             clientNum;
    int             status;             // przacStatusFlags_t
    int             lastHeartbeat;      // Last heartbeat time
    int             violations;         // Violation count
    int             lastViolation;      // Last violation type
    int             lastViolationTime;  // Last violation time
    char            guid[33];           // Player GUID
    qboolean        screenshotPending;  // Screenshot request pending
    int             screenshotRequestTime;
    int             ssDataReceived;     // Screenshot bytes received
    int             ssDataExpected;     // Screenshot bytes expected
    unsigned char*  ssBuffer;           // Screenshot data buffer
    qboolean        violationReported[_PRZAC_VIOLATION_MAX];  // Track if violation was already reported
    // Random timing for anti-timing attack
    qboolean        scheduledScreenshot;// Scheduled screenshot pending
    int             scheduledScreenshotTime; // Time when screenshot should be requested
    int             scheduledScreenshotQuality; // Quality for scheduled screenshot
    char            screenshotReason[128]; // Reason for screenshot request
} przacPlayerData_t;

// PRZAC Screenshot Request Structure
typedef struct przacSSRequest_s {
    int             clientNum;
    int             requestTime;
    int             quality;
} przacSSRequest_t;

// PRZAC CVAR Check Structure
typedef struct przacCvarCheck_s {
    char            name[64];
    char            expectedValue[128];
    qboolean        exactMatch;     // true = exact match, false = contains
} przacCvarCheck_t;

// PRZAC Violation Log Entry
typedef struct przacViolation_s {
    int             clientNum;
    int             timestamp;
    int             type;           // przacViolationType_t
    char            guid[33];
    char            playerName[36];
    char            details[256];
} przacViolation_t;

///////////////////////////////////////////////////////////////////////////////

#endif // BGAME_PRZAC_COMMON_H
