#include <game/parazit_discord.h>
#include <game/parazit_discord_rules.h>
#include <atomic>
#include <chrono>
#include <condition_variable>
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
    {
        // Network failure recovery: status 0 twice then success, plus bounded queue.
        std::atomic<int> calls{0};
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            const int call = ++calls;
            return call <= 2 ? 0 : 204;
        });
        service.configure(3, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/recover", "recover after network failure", nullptr),
              "network failure recovery queued");
        const auto results = waitResults(service, 1, 5000);
        check(results.size() == 1 && results[0].ok && results[0].attempts == 3 && calls.load() == 3,
              "status 0 transport failures retry and recover");
        service.stop();
    }
    {
        // Rate limiter: successive sends are spaced by at least the configured interval.
        std::vector<long long> sendTimes;
        std::mutex timesMutex;
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            std::lock_guard<std::mutex> lock(timesMutex);
            sendTimes.push_back(std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now().time_since_epoch()).count());
            return 204;
        });
        service.configure(0, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/rate", "one", nullptr), "rate msg 1");
        check(service.submit("https://discord.com/api/webhooks/1/rate", "two", nullptr), "rate msg 2");
        const auto results = waitResults(service, 2, 4000);
        check(results.size() == 2 && sendTimes.size() == 2, "rate messages delivered");
        if (sendTimes.size() == 2) check(sendTimes[1] - sendTimes[0] >= 220, "minimum send interval honored");
        service.stop();
    }
    {
        // Bounded queue: block the worker on first request, then fill 128 pending slots.
        std::atomic<bool> release{false};
        std::atomic<int> calls{0};
        std::mutex blockMutex;
        std::condition_variable blockCv;
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            ++calls;
            std::unique_lock<std::mutex> lock(blockMutex);
            blockCv.wait(lock, [&] { return release.load(); });
            return 204;
        });
        service.configure(1, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/queue", "first", nullptr), "first queued");
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while (calls.load() == 0 && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        check(calls.load() == 1, "worker started blocked request");
        int accepted = 1;
        for (int i = 0; i < 140; ++i) {
            if (service.submit("https://discord.com/api/webhooks/1/queue", "burst " + std::to_string(i), nullptr))
                ++accepted;
        }
        check(accepted == 129, "queue accepts exactly 128 pending entries and rejects overflow");
        release.store(true);
        blockCv.notify_all();
        const auto results = waitResults(service, 2, 4000);
        check(results.size() == 2 && results[0].ok && results[1].ok, "worker drains queued messages after unblock");
        service.stop();
    }
    {
        Service service([](const std::string&, const std::string&, int, std::string&, std::string&) {
            return 204;
        });
        service.configure(0, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/final", "shutdown pending", nullptr),
              "queued before stop");
        service.stop();
        check(!service.submit("https://discord.com/api/webhooks/1/final", "after stop", nullptr),
              "stopped service rejects new work");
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
