#ifndef PRZAC_OPENGL_H
#define PRZAC_OPENGL_H

// Direct OpenGL function loading for screenshot capture
// Bypasses engine syscall system and calls OpenGL directly
// Based on nitmod/StackOverflow approach

// Calling convention for OpenGL functions
// CRITICAL: On Windows 32-bit, OpenGL uses __stdcall (APIENTRY/WINAPI)
// On 64-bit and Linux, calling convention doesn't matter
#ifdef _WIN32
    #define PRZAC_GL_CALL __stdcall
#else
    #define PRZAC_GL_CALL
#endif

namespace przac {
namespace OpenGL {

// OpenGL constants
#define PRZAC_GL_FRONT               0x0404
#define PRZAC_GL_BACK                0x0405
#define PRZAC_GL_RGB                 0x1907
#define PRZAC_GL_RGBA                0x1908
#define PRZAC_GL_UNSIGNED_BYTE       0x1401
#define PRZAC_GL_PACK_ALIGNMENT      0x0D05
#define PRZAC_GL_FRAMEBUFFER         0x8D40
#define PRZAC_GL_NO_ERROR            0

// Function pointer types with correct calling convention
// CRITICAL: Must use APIENTRY (__stdcall) on Windows 32-bit or it will crash!
typedef void (PRZAC_GL_CALL *glReadPixels_t)(int x, int y, int width, int height, unsigned int format, unsigned int type, void *pixels);
typedef void (PRZAC_GL_CALL *glReadBuffer_t)(unsigned int mode);
typedef void (PRZAC_GL_CALL *glPixelStorei_t)(unsigned int pname, int param);
typedef unsigned int (PRZAC_GL_CALL *glGetError_t)(void);
typedef void (PRZAC_GL_CALL *glBindFramebuffer_t)(unsigned int target, unsigned int framebuffer);

// Initialize OpenGL function pointers
// Returns true if successful, false otherwise
bool init();

// Shutdown (unload library on Linux)
void shutdown();

// Check if initialized
bool isInitialized();

// Capture framebuffer to buffer
// Returns true on success, false on failure
// buffer must be pre-allocated with width*height*3 bytes (RGB output)
// Windows copies the displayed framebuffer into a temporary texture and reads
// that texture without glReadPixels; GL state is restored even on failure.
// On Android (OpenGL ES), internally captures RGBA and converts to RGB
bool captureFramebuffer(int x, int y, int width, int height, unsigned char* buffer);

} // namespace OpenGL
} // namespace przac

#endif // PRZAC_OPENGL_H
