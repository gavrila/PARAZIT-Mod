#include <bgame/impl.h>
#include <bgame/przac_common.h>
#include <bgame/przac_tcp.h>
#include <game/przac/przac_tcp_server.h>
#include <game/przac/przac_server.h>
#include <cstring>
#include <cstdlib>

namespace przac {

///////////////////////////////////////////////////////////////////////////////
// Static members
///////////////////////////////////////////////////////////////////////////////

static qboolean             tcpInitialized = qfalse;
static przac_socket_t        listenSocket = PRZAC_INVALID_SOCKET;
static int                  serverPort = 0;
static przacTcpClientConn_t  clients[PRZAC_TCP_MAX_CLIENTS];

static bool screenshotStillPending(const przacTcpClientConn_t* conn) {
    if (conn->clientNum < 0 || conn->clientNum >= MAX_CLIENTS) return false;
    const przacPlayerData_t* pd = Server::getPlayerData(conn->clientNum);
    return pd && pd->screenshotPending && pd->screenshotRequestTime == conn->ssRequestTime;
}

static void clearScreenshotTransfer(przacTcpClientConn_t* conn) {
    if (conn->ssBuffer) free(conn->ssBuffer);
    conn->ssBuffer = NULL;
    conn->ssSize = conn->ssReceived = 0;
    conn->ssQuality = conn->ssRequestTime = 0;
    conn->state = PRZAC_TCP_STATE_READY;
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpServer::start(int port) {
    if (tcpInitialized) {
        // Already running, no need to log
        return qtrue;
    }
    
    // Initialize socket library
    if (przac_socket_init() != 0) {
        Com_Printf("PRZAC TCP: Failed to initialize socket library\n");
        return qfalse;
    }
    
    // Create listening socket
    listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == PRZAC_INVALID_SOCKET) {
        Com_Printf("PRZAC TCP: Failed to create socket\n");
        przac_socket_cleanup();
        return qfalse;
    }
    
    // Set socket options
    przac_socket_setreuseaddr(listenSocket);
    przac_socket_setnonblocking(listenSocket);
    
    // Bind to port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    // A loopback-only game must not expose the PRZAC listener externally.
    char netIp[256] = {};
    trap_Cvar_VariableStringBuffer("net_ip", netIp, sizeof(netIp));
    addr.sin_addr.s_addr = !strcmp(netIp, "127.0.0.1") ? htonl(INADDR_LOOPBACK) : INADDR_ANY;
    addr.sin_port = htons((unsigned short)port);
    
    if (::bind(listenSocket, (struct sockaddr*)&addr, sizeof(addr)) == PRZAC_SOCKET_ERROR) {
        Com_Printf("PRZAC TCP: Failed to bind to port %d (errno %d)\n", port, przac_socket_errno);
        przac_closesocket(listenSocket);
        listenSocket = PRZAC_INVALID_SOCKET;
        przac_socket_cleanup();
        return qfalse;
    }
    
    // Start listening
    if (listen(listenSocket, 10) == PRZAC_SOCKET_ERROR) {
        Com_Printf("PRZAC TCP: Failed to listen on port %d\n", port);
        przac_closesocket(listenSocket);
        listenSocket = PRZAC_INVALID_SOCKET;
        przac_socket_cleanup();
        return qfalse;
    }
    
    // Initialize client slots
    memset(clients, 0, sizeof(clients));
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        clients[i].socket = PRZAC_INVALID_SOCKET;
        clients[i].state = PRZAC_TCP_STATE_DISCONNECTED;
        clients[i].clientNum = -1;
    }
    
    serverPort = port;
    tcpInitialized = qtrue;
    
    // Server started successfully
    return qtrue;
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::stop() {
    if (!tcpInitialized) {
        return;
    }
    
    // Close all client connections
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        if (clients[i].socket != PRZAC_INVALID_SOCKET) {
            closeClient(&clients[i]);
        }
    }
    
    // Close listening socket
    if (listenSocket != PRZAC_INVALID_SOCKET) {
        przac_closesocket(listenSocket);
        listenSocket = PRZAC_INVALID_SOCKET;
    }
    
    przac_socket_cleanup();
    tcpInitialized = qfalse;
    serverPort = 0;
    
    // Server stopped
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::frame() {
    if (!tcpInitialized) {
        return;
    }
    
    // Accept new connections
    acceptConnections();
    
    // Process existing clients
    processClients();
    
    // Check for timeouts
    checkTimeouts();
}

///////////////////////////////////////////////////////////////////////////////

qboolean TcpServer::isRunning() {
    return tcpInitialized;
}

///////////////////////////////////////////////////////////////////////////////

int TcpServer::getPort() {
    return serverPort;
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::disconnectClient(int clientNum) {
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        if (clients[i].clientNum == clientNum && clients[i].socket != PRZAC_INVALID_SOCKET) {
            closeClient(&clients[i]);
            break;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::acceptConnections() {
    struct sockaddr_in clientAddr;
#ifdef _WIN32
    int addrLen = sizeof(clientAddr);
#else
    socklen_t addrLen = sizeof(clientAddr);
#endif
    
    // Try to accept a new connection (non-blocking)
    przac_socket_t clientSocket = accept(listenSocket, (struct sockaddr*)&clientAddr, &addrLen);
    
    if (clientSocket == PRZAC_INVALID_SOCKET) {
        // No pending connection (or error)
        return;
    }
    
    // Find a free client slot
    przacTcpClientConn_t* conn = NULL;
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        if (clients[i].socket == PRZAC_INVALID_SOCKET) {
            conn = &clients[i];
            break;
        }
    }
    
    if (!conn) {
        // No free slots
        Com_Printf("PRZAC TCP: Max clients reached, rejecting connection\n");
        przac_closesocket(clientSocket);
        return;
    }
    
    // Initialize connection
    memset(conn, 0, sizeof(*conn));
    conn->socket = clientSocket;
    conn->state = PRZAC_TCP_STATE_CONNECTED;
    conn->clientNum = -1;  // Unknown until handshake
    conn->connectTime = level.time;
    conn->lastActivityTime = level.time;
    
    // Store client IP
    inet_ntop(AF_INET, &clientAddr.sin_addr, conn->clientIP, sizeof(conn->clientIP));
    conn->clientPort = ntohs(clientAddr.sin_port);
    
    // Set socket options
    przac_socket_setnonblocking(clientSocket);
    przac_socket_setnodelay(clientSocket);
    
    // Client connected successfully
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::processClients() {
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        przacTcpClientConn_t* conn = &clients[i];
        
        if (conn->socket == PRZAC_INVALID_SOCKET) {
            continue;
        }
        
        // Try to receive data
        int recvLen = recv(conn->socket, 
                          (char*)(conn->recvBuffer + conn->recvBufferLen),
                          PRZAC_TCP_RECV_BUFFER - conn->recvBufferLen,
                          0);
        
        if (recvLen > 0) {
            conn->recvBufferLen += recvLen;
            conn->lastActivityTime = level.time;
            
            // Process received data
            processClientData(conn);
        }
        else if (recvLen == 0) {
            // Connection closed by client
            // Client disconnected normally
            closeClient(conn);
        }
        else {
            // Error or would block
            if (!przac_socket_wouldblock()) {
                Com_Printf("PRZAC TCP: Error receiving from %s:%d (errno %d)\n",
                          conn->clientIP, conn->clientPort, przac_socket_errno);
                closeClient(conn);
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::processClientData(przacTcpClientConn_t* conn) {
    // Process complete messages in buffer
    while (conn->recvBufferLen >= (int)sizeof(przacTcpHeader_t)) {
        przacTcpHeader_t* header = (przacTcpHeader_t*)conn->recvBuffer;
        int totalMsgLen = sizeof(przacTcpHeader_t) + header->dataLen;
        
        // Check if we have the complete message
        if (conn->recvBufferLen < totalMsgLen) {
            break;  // Wait for more data
        }
        
        // Get data pointer
        unsigned char* data = conn->recvBuffer + sizeof(przacTcpHeader_t);
        
        // Handle message based on type
        switch (header->type) {
            case PRZAC_TCP_MSG_HANDSHAKE:
                if (header->dataLen >= sizeof(przacTcpHandshake_t)) {
                    handleHandshake(conn, (const przacTcpHandshake_t*)data);
                }
                break;
                
            case PRZAC_TCP_MSG_SS_START:
                if (header->dataLen >= sizeof(przacTcpSsStart_t)) {
                    handleScreenshotStart(conn, (const przacTcpSsStart_t*)data);
                }
                break;
                
            case PRZAC_TCP_MSG_SS_DATA:
                handleScreenshotData(conn, data, header->dataLen);
                break;
                
            case PRZAC_TCP_MSG_SS_END:
                handleScreenshotEnd(conn);
                break;
                
            case PRZAC_TCP_MSG_DISCONNECT:
                // Client sent disconnect
                closeClient(conn);
                return;  // Connection closed
                
            default:
                Com_Printf("PRZAC TCP: Unknown message type %d from %s:%d\n",
                          header->type, conn->clientIP, conn->clientPort);
                break;
        }

        // Completing evidence can synchronously ban/drop the game client and
        // close this TCP slot. closeClient already discarded its receive data.
        if (conn->socket == PRZAC_INVALID_SOCKET || conn->state == PRZAC_TCP_STATE_DISCONNECTED) return;
        
        // Remove processed message from buffer
        int remaining = conn->recvBufferLen - totalMsgLen;
        if (remaining > 0) {
            memmove(conn->recvBuffer, conn->recvBuffer + totalMsgLen, remaining);
        }
        conn->recvBufferLen = remaining;
    }
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::handleHandshake(przacTcpClientConn_t* conn, const przacTcpHandshake_t* handshake) {
    // Validate magic
    if (handshake->magic != PRZAC_BINARY_MAGIC) {
        Com_Printf("PRZAC TCP: Invalid handshake magic from %s:%d\n", conn->clientIP, conn->clientPort);
        closeClient(conn);
        return;
    }
    
    // Store client info
    conn->clientNum = handshake->clientNum;
    conn->state = PRZAC_TCP_STATE_READY;
    
    // Handshake completed successfully
    
    // Send acknowledgement
    sendAck(conn);
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::handleScreenshotStart(przacTcpClientConn_t* conn, const przacTcpSsStart_t* ssStart) {
    if (conn->state != PRZAC_TCP_STATE_READY) {
        Com_Printf("PRZAC TCP: Screenshot start in wrong state from %s:%d\n",
                  conn->clientIP, conn->clientPort);
        return;
    }

    // Transport data belongs only to an outstanding game-channel request.
    const przacPlayerData_t* pd = Server::getPlayerData(conn->clientNum);
    if (!pd || !pd->screenshotPending) return;
    
    // Validate size
    if (!ssStart->totalSize || ssStart->totalSize > PRZAC_TCP_MAX_SS_SIZE) {
        Com_Printf("PRZAC TCP: Screenshot too large (%u bytes) from client %d\n",
                  ssStart->totalSize, conn->clientNum);
        return;
    }
    
    // Allocate buffer
    clearScreenshotTransfer(conn);
    conn->ssBuffer = (unsigned char*)malloc(ssStart->totalSize);
    if (!conn->ssBuffer) {
        Com_Printf("PRZAC TCP: Failed to allocate screenshot buffer (%u bytes)\n", ssStart->totalSize);
        return;
    }
    
    conn->ssSize = ssStart->totalSize;
    conn->ssReceived = 0;
    conn->ssQuality = ssStart->quality;
    conn->ssRequestTime = pd->screenshotRequestTime;
    conn->state = PRZAC_TCP_STATE_TRANSFERRING;
    
    // Screenshot transfer started
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::handleScreenshotData(przacTcpClientConn_t* conn, const unsigned char* data, int dataLen) {
    if (conn->state != PRZAC_TCP_STATE_TRANSFERRING || !conn->ssBuffer) {
        return;
    }
    if (!screenshotStillPending(conn)) {
        clearScreenshotTransfer(conn);
        return;
    }
    if (!data || dataLen <= 0) return;
    
    // Check bounds
    if (conn->ssReceived > conn->ssSize || static_cast<unsigned int>(dataLen) > conn->ssSize - conn->ssReceived) {
        clearScreenshotTransfer(conn);
        return;
    }
    
    // Copy data to buffer
    memcpy(conn->ssBuffer + conn->ssReceived, data, dataLen);
    conn->ssReceived += dataLen;
    Server::screenshotProgress(conn->clientNum);
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::handleScreenshotEnd(przacTcpClientConn_t* conn) {
    if (conn->state != PRZAC_TCP_STATE_TRANSFERRING || !conn->ssBuffer) {
        return;
    }
    if (!screenshotStillPending(conn)) {
        clearScreenshotTransfer(conn);
        return;
    }
    
    // Verify we received all data
    if (conn->ssReceived != conn->ssSize) {
        Com_Printf("PRZAC TCP: Screenshot incomplete from client %d (%u/%u bytes)\n",
                  conn->clientNum, conn->ssReceived, conn->ssSize);
        clearScreenshotTransfer(conn);
        return;
    }
    
    // Detach ownership and acknowledge receipt before callbacks: completing
    // evidence may drop the game client and synchronously close this TCP slot.
    const int clientNum = conn->clientNum;
    const unsigned int size = conn->ssSize;
    unsigned char* data = conn->ssBuffer;
    conn->ssBuffer = NULL;
    clearScreenshotTransfer(conn);
    sendAck(conn);

    Server::handleScreenshotData(clientNum, data, size);
    Server::handleScreenshotComplete(clientNum);
    free(data);
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::sendAck(przacTcpClientConn_t* conn) {
    przacTcpHeader_t header;
    header.type = PRZAC_TCP_MSG_SS_ACK;
    header.flags = 0;
    header.dataLen = 0;
    
    int sent = send(conn->socket, (const char*)&header, sizeof(header), 0);
    if (sent != sizeof(header)) {
        Com_Printf("PRZAC TCP: Failed to send ACK to %s:%d\n", conn->clientIP, conn->clientPort);
    }
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::closeClient(przacTcpClientConn_t* conn) {
    if (conn->socket != PRZAC_INVALID_SOCKET) {
        przac_closesocket(conn->socket);
        conn->socket = PRZAC_INVALID_SOCKET;
    }
    
    clearScreenshotTransfer(conn);
    
    conn->state = PRZAC_TCP_STATE_DISCONNECTED;
    conn->clientNum = -1;
    conn->recvBufferLen = 0;
}

///////////////////////////////////////////////////////////////////////////////

void TcpServer::checkTimeouts() {
    int currentTime = level.time;
    
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        przacTcpClientConn_t* conn = &clients[i];
        
        if (conn->socket == PRZAC_INVALID_SOCKET) {
            continue;
        }
        
        // Check for timeout
        if (currentTime - conn->lastActivityTime > PRZAC_TCP_TIMEOUT) {
            // Client timed out
            closeClient(conn);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////

przacTcpClientConn_t* TcpServer::findClientByNum(int clientNum) {
    for (int i = 0; i < PRZAC_TCP_MAX_CLIENTS; i++) {
        if (clients[i].clientNum == clientNum && clients[i].socket != PRZAC_INVALID_SOCKET) {
            return &clients[i];
        }
    }
    return NULL;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace przac
