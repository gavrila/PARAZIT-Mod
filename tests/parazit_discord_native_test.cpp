#include <game/parazit_discord.h>
#include <game/parazit_discord_rules.h>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#endif

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

static std::vector<parazit::discord::SendResult> waitResults(parazit::discord::Service& service,
                                                              size_t count, int timeoutMs) {
    std::vector<parazit::discord::SendResult> all;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMs);
    while (std::chrono::steady_clock::now() < deadline && all.size() < count) {
        auto results = service.poll();
        for (auto& result : results) all.push_back(std::move(result));
        if (all.size() < count) std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    return all;
}

#if defined(_WIN32)
struct MockDiscordServer {
    SOCKET listener = INVALID_SOCKET;
    unsigned short port = 0;
    std::atomic<bool> ready{false};
    std::atomic<int> requests{0};
    std::vector<std::string> bodies;
    std::thread thread;

    bool start() {
        WSADATA data{};
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return false;
        listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (listener == INVALID_SOCKET) return false;
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        address.sin_port = 0;
        if (bind(listener, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) return false;
        if (listen(listener, 4) != 0) return false;
        sockaddr_in bound{};
        int length = sizeof(bound);
        if (getsockname(listener, reinterpret_cast<sockaddr*>(&bound), &length) != 0) return false;
        port = ntohs(bound.sin_port);
        ready.store(true);
        thread = std::thread(&MockDiscordServer::run, this);
        return true;
    }

    static bool readRequest(SOCKET client, std::string& body) {
        std::string data;
        char buffer[4096];
        size_t headerEnd = std::string::npos;
        size_t contentLength = 0;
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while (std::chrono::steady_clock::now() < deadline) {
            if (headerEnd == std::string::npos) {
                headerEnd = data.find("\r\n\r\n");
                if (headerEnd != std::string::npos) {
                    std::string headers = data.substr(0, headerEnd);
                    for (char& c : headers) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
                    const auto pos = headers.find("content-length:");
                    if (pos != std::string::npos) {
                        contentLength = static_cast<size_t>(std::strtoul(headers.c_str() + pos + 15, nullptr, 10));
                    }
                }
            }
            if (headerEnd != std::string::npos && data.size() >= headerEnd + 4 + contentLength) {
                body = data.substr(headerEnd + 4, contentLength);
                return true;
            }
            const int read = recv(client, buffer, sizeof(buffer), 0);
            if (read <= 0) return false;
            data.append(buffer, read);
            if (data.size() > 65536) return false;
        }
        return false;
    }

    void run() {
        for (int i = 0; i < 2; ++i) {
            SOCKET client = accept(listener, nullptr, nullptr);
            if (client == INVALID_SOCKET) return;
            std::string body;
            readRequest(client, body);
            {
                std::lock_guard<std::mutex> lock(mutex);
                bodies.push_back(body);
            }
            ++requests;
            const char* response = i == 0
                ? "HTTP/1.1 429 Too Many Requests\r\nRetry-After: 0.2\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
                : "HTTP/1.1 204 No Content\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            send(client, response, static_cast<int>(std::strlen(response)), 0);
            closesocket(client);
        }
    }

    std::mutex mutex;

    void stop() {
        if (listener != INVALID_SOCKET) {
            closesocket(listener);
            listener = INVALID_SOCKET;
        }
        if (thread.joinable()) thread.join();
        WSACleanup();
    }
};
#endif

int main() {
    using namespace parazit::discord;
    {
        std::atomic<int> calls{0};
        std::string capturedPayload;
        Service service([&](const std::string& url, const std::string& payload, int timeoutMs,
                            std::string& headers, std::string& diagnostic) {
            (void)url; (void)timeoutMs; (void)diagnostic;
            capturedPayload = payload;
            const int call = ++calls;
            if (call == 1) {
                headers = "Retry-After: 0.1\r\n";
                return 500;
            }
            headers.clear();
            return 204;
        });
        service.configure(3, 250, 1000);
        check(!service.submit("http://example.com/hook", "bad", nullptr), "non-loopback HTTP rejected");
        check(!service.submit("https://discord.com/api/webhooks/1/x", "", nullptr), "empty content rejected");
        uint64_t id = 0;
        check(service.submit("https://discord.com/api/webhooks/1/token", "hello retry", &id) && id == 1,
              "valid webhook queued");
        const auto results = waitResults(service, 1, 5000);
        check(results.size() == 1 && results[0].ok && results[0].attempts == 2 &&
              results[0].httpStatus == 204, "retryable 500 succeeded on second attempt");
        check(capturedPayload.find("\"content\":\"hello retry\"") != std::string::npos,
              "payload escaped and delivered");
        service.stop();
        service.stop();
    }
#if defined(_WIN32)
    {
        MockDiscordServer server;
        check(server.start(), "start local mock Discord HTTP server");
        const std::string url = "http://127.0.0.1:" + std::to_string(server.port) + "/webhook";
        Service service;
        service.configure(2, 250, 3000);
        check(service.supported(), "native WinHTTP transport supported");
        uint64_t id = 0;
        check(service.submit(url, "hello native", &id), "submit to local mock endpoint");
        const auto results = waitResults(service, 1, 8000);
        check(results.size() == 1 && results[0].ok && results[0].attempts == 2 &&
              results[0].httpStatus == 204, "native transport honored 429 retry then 204");
        check(server.requests.load() == 2, "mock server received two attempts");
        {
            std::lock_guard<std::mutex> lock(server.mutex);
            check(server.bodies.size() == 2 &&
                  server.bodies[0].find("\"content\":\"hello native\"") != std::string::npos &&
                  server.bodies[0].find("allowed_mentions") != std::string::npos,
                  "native request contained JSON payload");
        }
        service.stop();
        server.stop();
    }
#endif
    std::printf("PASS: native discord webhook queue and local mock endpoint\n");
    return 0;
}
