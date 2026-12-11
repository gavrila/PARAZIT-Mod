#ifndef CGAME_PRZAC_CLIENT_H
#define CGAME_PRZAC_CLIENT_H

///////////////////////////////////////////////////////////////////////////////
// PRZAC Client-Side Module
// Handles screenshot capture, heartbeat, and anti-tamper
///////////////////////////////////////////////////////////////////////////////

#include <bgame/przac_common.h>

namespace przac {

///////////////////////////////////////////////////////////////////////////////

class Client {
public:
    // Initialize PRZAC client
    static void init();
    
    // Shutdown PRZAC client
    static void shutdown();
    
    // Frame update (called every client frame)
    static void frame();
    static void onMapRestart();
    
    // Heartbeat
    static void sendHeartbeat();
    
    // Screenshot handling
    static void handleScreenshotRequest( int quality );
    static void captureScreenshot( int quality );
    static void sendScreenshotData( const void* data, int size );
    static void sendScreenshotComplete();
    
    // CVAR handling
    static void handleCvarRequest( const char* cvarName );
    
    // Binary message handling (uses trap_SendMessage channel)
    static void handleBinaryMessage( const char* buf, int buflen );
    static void sendBinaryMessage( przacMessageType_t type, const void* data, int dataLen );
    
    // Status
    static qboolean isEnabled();
    static const char* getVersion();
    
private:
    static void compressScreenshot( const unsigned char* rawData, int width, int height, 
                                     int quality, unsigned char** outData, int* outSize );
};

///////////////////////////////////////////////////////////////////////////////

} // namespace przac

#endif // CGAME_PRZAC_CLIENT_H
