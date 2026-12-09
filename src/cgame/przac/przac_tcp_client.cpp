#include <bgame/impl.h>
#include <bgame/przac_common.h>
#include <bgame/przac_tcp.h>
#include <cgame/przac/przac_tcp_client.h>
#include <cstring>

namespace przac {

///////////////////////////////////////////////////////////////////////////////
// Static members
///////////////////////////////////////////////////////////////////////////////

static qboolean             tcpInitialized = qfalse;
static przac_socket_t        clientSocket = PRZAC_INVALID_SOCKET;
static przacTcpState_t       clientState = PRZAC_TCP_STATE_DISCONNECTED;
static char                 serverAddress[256] = {0};
static int                  serverPort = 0;
static int                  connectStartTime = 0;
static int                  lastActivityTime = 0;

// Send buffer for screenshot transfer
static const unsigned char* sendBuffer = NULL;
static int                  sendSize = 0;
static int                  sendOffset = 0;
static int                  sendQuality = 0;

// Receive buffer for responses
static unsigned char        recvBuffer[1024];
static int                  recvBufferLen = 0;

#define PRZAC_TCP_CONNECT_TIMEOUT    5000    // 5 second connect timeout

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::connect(const char* serverIP, int port) {
    if (clientSocket != PRZAC_INVALID_SOCKET) {
        disconnect();
    }
    
    // Initialize socket library
    if (!tcpInitialized) {
        if (przac_socket_init() != 0) {
            return qfalse;
        }
        tcpInitialized = qtrue;
    }
    
    // Create socket
    clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSocket == PRZAC_INVALID_SOCKET) {
        return qfalse;
    }
    
    // Set non-blocking before connect
    przac_socket_setnonblocking(clientSocket);
    
    // Build server address - use getaddrinfo for DNS resolution
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((unsigned short)port);
    
    // First try direct IP conversion
    if (inet_pton(AF_INET, serverIP, &addr.sin_addr) <= 0) {
        // Not a valid IP - try DNS resolution
        struct addrinfo hints, *result = NULL;
        memset(&hints, 0, sizeof(hints));
        hints.ai_family = AF_INET;       // IPv4 only
        hints.ai_socktype = SOCK_STREAM; // TCP
        
        int gai_result = getaddrinfo(serverIP, NULL, &hints, &result);
        if (gai_result != 0 || result == NULL) {
            przac_closesocket(clientSocket);
            clientSocket = PRZAC_INVALID_SOCKET;
            return qfalse;
        }
        
        // Copy resolved address
        struct sockaddr_in* resolved = (struct sockaddr_in*)result->ai_addr;
        addr.sin_addr = resolved->sin_addr;
        
        freeaddrinfo(result);
    }
    
    // Store connection info
    Q_strncpyz(serverAddress, serverIP, sizeof(serverAddress));
    serverPort = port;
    
    // Start async connect
    int result = ::connect(clientSocket, (struct sockaddr*)&addr, sizeof(addr));
    
    if (result == PRZAC_SOCKET_ERROR) {
        if (!przac_socket_wouldblock()) {
            przac_closesocket(clientSocket);
            clientSocket = PRZAC_INVALID_SOCKET;
            return qfalse;
        }
        // Connect in progress (expected for non-blocking)
    }
    
    clientState = PRZAC_TCP_STATE_CONNECTING;
    connectStartTime = cg.time;
    lastActivityTime = cg.time;
    
    return qtrue;
}

///////////////////////////////////////////////////////////////////////////////

void TcpClient::disconnect() {
    if (clientSocket != PRZAC_INVALID_SOCKET) {
        // Send disconnect message if connected
        if (clientState == PRZAC_TCP_STATE_READY || clientState == PRZAC_TCP_STATE_CONNECTED) {
            sendMessage(PRZAC_TCP_MSG_DISCONNECT, NULL, 0);
        }
        
        przac_closesocket(clientSocket);
        clientSocket = PRZAC_INVALID_SOCKET;
    }
    
    clientState = PRZAC_TCP_STATE_DISCONNECTED;
    sendBuffer = NULL;
    sendSize = 0;
    sendOffset = 0;
    recvBufferLen = 0;
}

///////////////////////////////////////////////////////////////////////////////

void TcpClient::frame() {
    if (clientSocket == PRZAC_INVALID_SOCKET) {
        return;
    }
    
    switch (clientState) {
        case PRZAC_TCP_STATE_CONNECTING:
            processConnecting();
            break;
            
        case PRZAC_TCP_STATE_CONNECTED:
            sendHandshake();
            break;
            
        case PRZAC_TCP_STATE_HANDSHAKING:
            processReceive();
            break;
            
        case PRZAC_TCP_STATE_READY:
        case PRZAC_TCP_STATE_TRANSFERRING:
            processConnected();
            break;
            
        default:
            break;
    }
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::isConnected() {
    if (clientSocket != PRZAC_INVALID_SOCKET &&
        clientState != PRZAC_TCP_STATE_DISCONNECTED &&
        clientState != PRZAC_TCP_STATE_ERROR) {
        return qtrue;
    }
    return qfalse;
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::isReady() {
    return (clientState == PRZAC_TCP_STATE_READY) ? qtrue : qfalse;
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::isTransferring() {
    return (clientState == PRZAC_TCP_STATE_TRANSFERRING) ? qtrue : qfalse;
}

///////////////////////////////////////////////////////////////////////////////

void TcpClient::processConnecting() {
    // Check connect timeout
    if (cg.time - connectStartTime > PRZAC_TCP_CONNECT_TIMEOUT) {
        disconnect();
        return;
    }
    
    // Check if connect completed using select()
    fd_set writeSet;
    fd_set errorSet;
    struct timeval tv = {0, 0};  // Immediate return
    
    FD_ZERO(&writeSet);
    FD_ZERO(&errorSet);
    FD_SET(clientSocket, &writeSet);
    FD_SET(clientSocket, &errorSet);
    
    int result = select((int)clientSocket + 1, NULL, &writeSet, &errorSet, &tv);
    
    if (result > 0) {
        if (FD_ISSET(clientSocket, &errorSet)) {
            disconnect();
            return;
        }
        
        if (FD_ISSET(clientSocket, &writeSet)) {
            // Connected!
            przac_socket_setnodelay(clientSocket);
            clientState = PRZAC_TCP_STATE_CONNECTED;
            lastActivityTime = cg.time;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////

void TcpClient::sendHandshake() {
    przacTcpHandshake_t handshake;
    memset(&handshake, 0, sizeof(handshake));
    
    handshake.magic = PRZAC_BINARY_MAGIC;
    handshake.clientNum = cg.clientNum;
    
    // Get GUID from userinfo
    char userinfo[MAX_INFO_STRING];
    const char* configStr = CG_ConfigString(CS_PLAYERS + cg.clientNum);
    Q_strncpyz(userinfo, configStr, sizeof(userinfo));
    const char* guid = Info_ValueForKey(userinfo, "guid");
    if (guid && *guid) {
        Q_strncpyz(handshake.guid, guid, sizeof(handshake.guid));
    }
    
    if (sendMessage(PRZAC_TCP_MSG_HANDSHAKE, &handshake, sizeof(handshake))) {
        clientState = PRZAC_TCP_STATE_HANDSHAKING;
    } else {
        disconnect();
    }
}

///////////////////////////////////////////////////////////////////////////////

void TcpClient::processConnected() {
    // Continue screenshot transfer if in progress
    if (clientState == PRZAC_TCP_STATE_TRANSFERRING && sendBuffer && sendOffset < sendSize) {
        // Send next chunk
        int chunkSize = sendSize - sendOffset;
        if (chunkSize > PRZAC_TCP_CHUNK_SIZE) {
            chunkSize = PRZAC_TCP_CHUNK_SIZE;
        }
        
        if (sendMessage(PRZAC_TCP_MSG_SS_DATA, sendBuffer + sendOffset, chunkSize)) {
            sendOffset += chunkSize;
            lastActivityTime = cg.time;
            
            // Check if transfer complete
            if (sendOffset >= sendSize) {
                // Send end marker
                sendMessage(PRZAC_TCP_MSG_SS_END, NULL, 0);
                
                sendBuffer = NULL;
                sendSize = 0;
                sendOffset = 0;
                clientState = PRZAC_TCP_STATE_READY;
            }
        }
    }
    
    // Process any incoming data
    processReceive();
}

///////////////////////////////////////////////////////////////////////////////

void TcpClient::processReceive() {
    // Try to receive data (non-blocking)
    int recvLen = recv(clientSocket, 
                       (char*)(recvBuffer + recvBufferLen),
                       sizeof(recvBuffer) - recvBufferLen,
                       0);
    
    if (recvLen > 0) {
        recvBufferLen += recvLen;
        lastActivityTime = cg.time;
        
        // Process complete messages
        while (recvBufferLen >= (int)sizeof(przacTcpHeader_t)) {
            przacTcpHeader_t* header = (przacTcpHeader_t*)recvBuffer;
            int totalMsgLen = sizeof(przacTcpHeader_t) + header->dataLen;
            
            if (recvBufferLen < totalMsgLen) {
                break;  // Wait for more data
            }
            
            // Handle message
            switch (header->type) {
                case PRZAC_TCP_MSG_SS_ACK:
                    if (clientState == PRZAC_TCP_STATE_HANDSHAKING) {
                        clientState = PRZAC_TCP_STATE_READY;
                    }
                    break;
                    
                case PRZAC_TCP_MSG_DISCONNECT:
                    disconnect();
                    return;
                    
                default:
                    break;
            }
            
            // Remove processed message
            int remaining = recvBufferLen - totalMsgLen;
            if (remaining > 0) {
                memmove(recvBuffer, recvBuffer + totalMsgLen, remaining);
            }
            recvBufferLen = remaining;
        }
    }
    else if (recvLen == 0) {
        // Connection closed
        disconnect();
    }
    else {
        // Error or would block
        if (!przac_socket_wouldblock()) {
            disconnect();
        }
    }
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::sendScreenshot(const unsigned char* data, int size, int quality) {
    if (clientState != PRZAC_TCP_STATE_READY) {
        return qfalse;
    }
    
    if (!data || size <= 0 || size > PRZAC_TCP_MAX_SS_SIZE) {
        return qfalse;
    }
    
    // Send start message
    przacTcpSsStart_t ssStart;
    ssStart.totalSize = size;
    ssStart.quality = quality;
    ssStart.reserved = 0;
    
    if (!sendMessage(PRZAC_TCP_MSG_SS_START, &ssStart, sizeof(ssStart))) {
        return qfalse;
    }
    
    // Store buffer for chunked transfer
    sendBuffer = data;
    sendSize = size;
    sendOffset = 0;
    sendQuality = quality;
    clientState = PRZAC_TCP_STATE_TRANSFERRING;
    
    return qtrue;
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::sendMessage(przacTcpMessageType_t type, const void* data, int dataLen) {
    przacTcpHeader_t header;
    header.type = type;
    header.flags = 0;
    header.dataLen = (unsigned short)dataLen;
    
    // Send header
    if (!sendRaw(&header, sizeof(header))) {
        return qfalse;
    }
    
    // Send data if present
    if (data && dataLen > 0) {
        if (!sendRaw(data, dataLen)) {
            return qfalse;
        }
    }
    
    return qtrue;
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpClient::sendRaw(const void* data, int dataLen) {
    const char* ptr = (const char*)data;
    int remaining = dataLen;
    int totalSent = 0;
    
    while (remaining > 0) {
        int sent = send(clientSocket, ptr, remaining, 0);
        
        if (sent > 0) {
            ptr += sent;
            remaining -= sent;
            totalSent += sent;
        }
        else if (sent == PRZAC_SOCKET_ERROR) {
            if (przac_socket_wouldblock()) {
                return qfalse;
            }
            return qfalse;
        }
    }
    
    return qtrue;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace przac
