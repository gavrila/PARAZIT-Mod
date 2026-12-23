#ifndef GAME_PRZAC_SERVER_H
#define GAME_PRZAC_SERVER_H

///////////////////////////////////////////////////////////////////////////////
// PRZAC Server-Side Module
// Handles player tracking, violation detection, and admin actions
///////////////////////////////////////////////////////////////////////////////

#include <bgame/przac_common.h>

namespace przac {

///////////////////////////////////////////////////////////////////////////////

class Server {
public:
    // Initialize PRZAC server
    static void init();
    
    // Shutdown PRZAC server
    static void shutdown();
    
    // Frame update (called every server frame)
    static void frame();
    
    // Client connection events
    static void clientConnect( int clientNum );
    static void clientDisconnect( int clientNum );
    static void clientBegin( int clientNum, bool cgameRestart = false );
    
    // Screenshot functions
    static void requestScreenshot( int clientNum, int quality = PRZAC_SS_QUALITY_DEFAULT, const char* reason = "Requested by admin" );
    static void requestScreenshotAll( int quality = PRZAC_SS_QUALITY_DEFAULT, const char* reason = "Requested by admin" );
    static void handleScreenshotData( int clientNum, const void* data, int size );
    static void handleScreenshotComplete( int clientNum );
    static void handleScreenshotFailed( int clientNum, const char* reason );
    static void screenshotProgress( int clientNum );
    
    // Heartbeat handling
    static void handleHeartbeat( int clientNum );
    
    // CVAR checking
    static void requestCvarCheck( int clientNum );
    static void requestForcedCvarCheck( int clientNum );
    static void queueForcedCvars(int clientNum);
    static int sendPendingForcedCvar(int clientNum);
    static void handleCvarResponse( int clientNum, const char* cvarName, const char* value );
    static void loadCvarConfig( const char* filename );
    static bool reloadConfig();
    static int getMd5RuleCount();
    
    // Violation handling
    static void reportViolation( int clientNum, przacViolationType_t type, const char* details );
    static void reportGamehack( int clientNum, const char* details );
    static void handleViolation( int clientNum, przacViolationType_t type, const char* details );
    
    // Status and information
    static przacPlayerData_t* getPlayerData( int clientNum );
    static const char* getStatusString( int clientNum );
    static void printStatus( int clientNum, int recipient = -1 );
    static void printStatusAll( int recipient = -1 );
    
    // Admin actions
    static void kickPlayer( int clientNum, const char* reason );
    static void banPlayer( int clientNum, const char* reason );

    // Config file loading
    static void loadForceCvarConfig( const char* filename );
    static void loadCheatCvarConfig( const char* filename );
    static void loadCheatDatabase( const char* filename );
    static void checkForcedCvar( int clientNum, const char* cvarName, const char* value );
    static void requestCheatCvarScan( int clientNum );
    static void handleCheatCvarResponse( int clientNum, const char* cvarName, const char* value );
    static void checkModuleSignature( int clientNum, const char* moduleName, const char* checksum );
    static void handleModuleMd5( int clientNum, const char* md5, const char* sha1, const char* encodedBasename );
    static void handleModuleDigest( int clientNum, const char* encodedBasename, const char* md5,
                                    const char* sha256, const char* trustState, const char* publisherHex );
    static void handleModuleStart(int clientNum);
    static void handleModuleComplete(int clientNum, unsigned int sent);
    static void handleMemoryHit( int clientNum, const char* ruleId );
    static void handleMemoryStatus( int clientNum, const char* status );
    static const char* getMemoryStatusString( int clientNum );
    static bool loadMd5Config( const char* filename );

    // Binary message handling (uses trap_SendMessage channel)
    static void handleBinaryMessage( int clientNum, const char* buf, int buflen );
    static void sendBinaryMessage( int clientNum, przacMessageType_t type, const void* data, int dataLen );

private:
    static void recordViolation( int clientNum, przacViolationType_t type, const char* details, bool notifyAdmins = false );
    static void checkCachedModuleMd5( int clientNum );
    static bool saveScreenshot( int clientNum, const unsigned char* data, int size );
    static void beginEvidence( int clientNum, bool ban, const char* reason, const char* details );
    static void finishEvidence( int clientNum, const char* outcome, bool drop = true, bool refreshIdentity = true );
    static void logViolation( const przacViolation_t* violation );
    static void checkHeartbeats();
    static void checkTimeouts();
};

///////////////////////////////////////////////////////////////////////////////

} // namespace przac

#endif // GAME_PRZAC_SERVER_H
