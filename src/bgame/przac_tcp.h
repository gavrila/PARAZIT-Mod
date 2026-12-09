#ifndef BGAME_PRZAC_TCP_H
#define BGAME_PRZAC_TCP_H

///////////////////////////////////////////////////////////////////////////////
// PRZAC TCP Socket Abstraction Layer
// Cross-platform TCP socket for screenshot transfer
// Uses same port as game server (net_port) but TCP protocol
///////////////////////////////////////////////////////////////////////////////

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET przac_socket_t;
#define PRZAC_INVALID_SOCKET INVALID_SOCKET
#define PRZAC_SOCKET_ERROR SOCKET_ERROR
#define przac_closesocket closesocket
#define przac_socket_errno WSAGetLastError()
#define PRZAC_EWOULDBLOCK WSAEWOULDBLOCK
#define PRZAC_EINPROGRESS WSAEINPROGRESS
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <netdb.h>
typedef int przac_socket_t;
#define PRZAC_INVALID_SOCKET (-1)
#define PRZAC_SOCKET_ERROR (-1)
#define przac_closesocket close
#define przac_socket_errno errno
#define PRZAC_EWOULDBLOCK EWOULDBLOCK
#define PRZAC_EINPROGRESS EINPROGRESS
#endif

// TCP Message Types (different from UDP binary channel)
typedef enum {
    PRZAC_TCP_MSG_HANDSHAKE      = 0x01,   // Client hello / server ack
    PRZAC_TCP_MSG_SS_START       = 0x02,   // Screenshot transfer start (includes size)
    PRZAC_TCP_MSG_SS_DATA        = 0x03,   // Screenshot data chunk
    PRZAC_TCP_MSG_SS_END         = 0x04,   // Screenshot transfer complete
    PRZAC_TCP_MSG_SS_ACK         = 0x05,   // Screenshot received acknowledgement
    PRZAC_TCP_MSG_DISCONNECT     = 0xFF,   // Clean disconnect
} przacTcpMessageType_t;

// TCP Protocol Header (4 bytes)
#pragma pack(push, 1)
typedef struct przacTcpHeader_s {
    unsigned char   type;       // przacTcpMessageType_t
    unsigned char   flags;      // Reserved for future use
    unsigned short  dataLen;    // Length of data following header (max 65535)
} przacTcpHeader_t;
#pragma pack(pop)

// TCP Handshake payload
#pragma pack(push, 1)
typedef struct przacTcpHandshake_s {
    unsigned int    magic;          // PRZAC_BINARY_MAGIC
    unsigned short  clientNum;      // Client slot number
    char            guid[33];       // Client GUID (null-terminated)
} przacTcpHandshake_t;
#pragma pack(pop)

// Screenshot transfer start payload
#pragma pack(push, 1)
typedef struct przacTcpSsStart_s {
    unsigned int    totalSize;      // Total screenshot size in bytes
    unsigned short  quality;        // JPEG quality
    unsigned short  reserved;       // Alignment padding
} przacTcpSsStart_t;
#pragma pack(pop)

// TCP Buffer size for screenshot transfer
#define PRZAC_TCP_CHUNK_SIZE     (32 * 1024)     // 32KB chunks
#define PRZAC_TCP_MAX_SS_SIZE    (4 * 1024 * 1024)  // 4MB max screenshot
#define PRZAC_TCP_RECV_BUFFER    (64 * 1024)     // 64KB receive buffer

// Connection state
typedef enum {
    PRZAC_TCP_STATE_DISCONNECTED = 0,
    PRZAC_TCP_STATE_CONNECTING,
    PRZAC_TCP_STATE_CONNECTED,
    PRZAC_TCP_STATE_HANDSHAKING,
    PRZAC_TCP_STATE_READY,
    PRZAC_TCP_STATE_TRANSFERRING,
    PRZAC_TCP_STATE_ERROR
} przacTcpState_t;

///////////////////////////////////////////////////////////////////////////////
// Platform-independent socket helpers
///////////////////////////////////////////////////////////////////////////////

// Initialize socket library (Windows needs WSAStartup)
static inline int przac_socket_init(void) {
#ifdef _WIN32
    WSADATA wsaData;
    return WSAStartup(MAKEWORD(2, 2), &wsaData);
#else
    return 0;
#endif
}

// Cleanup socket library
static inline void przac_socket_cleanup(void) {
#ifdef _WIN32
    WSACleanup();
#endif
}

// Set socket to non-blocking mode
static inline int przac_socket_setnonblocking(przac_socket_t sock) {
#ifdef _WIN32
    unsigned long mode = 1;
    return ioctlsocket(sock, FIONBIO, &mode);
#else
    int flags = fcntl(sock, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(sock, F_SETFL, flags | O_NONBLOCK);
#endif
}

// Set TCP_NODELAY (disable Nagle's algorithm for lower latency)
static inline int przac_socket_setnodelay(przac_socket_t sock) {
    int flag = 1;
    return setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, (const char*)&flag, sizeof(flag));
}

// Set SO_REUSEADDR (allow port reuse)
static inline int przac_socket_setreuseaddr(przac_socket_t sock) {
    int flag = 1;
    return setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (const char*)&flag, sizeof(flag));
}

// Check if error is "would block" (non-blocking socket)
static inline int przac_socket_wouldblock(void) {
    int err = przac_socket_errno;
    return (err == PRZAC_EWOULDBLOCK || err == PRZAC_EINPROGRESS);
}

///////////////////////////////////////////////////////////////////////////////

#endif // BGAME_PRZAC_TCP_H
