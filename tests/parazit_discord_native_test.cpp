#include <game/parazit_discord.h>
#include <game/parazit_discord_rules.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

static long long NowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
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

static std::string HttpReply(int status, const std::string& extraHeaders = std::string()) {
    std::string response = "HTTP/1.1 " + std::to_string(status) + " Status\r\n";
    response += extraHeaders;
    response += "Content-Length: 0\r\nConnection: close\r\n\r\n";
    return response;
}

#if defined(_WIN32)
struct ScriptedHttpServer {
    SOCKET listener = INVALID_SOCKET;
    unsigned short port = 0;
    std::vector<std::string> responses;
    std::vector<std::string> bodies;
    std::vector<long long> acceptMs;
    std::mutex mutex;
    std::thread thread;

    explicit ScriptedHttpServer(std::vector<std::string> scripted) : responses(std::move(scripted)) {}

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
        if (listen(listener, 8) != 0) return false;
        sockaddr_in bound{};
        int length = sizeof(bound);
        if (getsockname(listener, reinterpret_cast<sockaddr*>(&bound), &length) != 0) return false;
        port = ntohs(bound.sin_port);
        thread = std::thread(&ScriptedHttpServer::run, this);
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
        for (size_t i = 0; i < responses.size(); ++i) {
            SOCKET client = accept(listener, nullptr, nullptr);
            if (client == INVALID_SOCKET) break;
            const long long at = NowMs();
            std::string body;
            readRequest(client, body);
            {
                std::lock_guard<std::mutex> lock(mutex);
                bodies.push_back(body);
                acceptMs.push_back(at);
            }
            const std::string& response = responses[i];
            send(client, response.data(), static_cast<int>(response.size()), 0);
            closesocket(client);
        }
    }

    std::string url() const { return "http://127.0.0.1:" + std::to_string(port) + "/webhook"; }

    long long elapsedMs() {
        std::lock_guard<std::mutex> lock(mutex);
        if (acceptMs.size() < 2) return -1;
        return acceptMs[1] - acceptMs[0];
    }

    void stop() {
        if (listener != INVALID_SOCKET) {
            closesocket(listener);
            listener = INVALID_SOCKET;
        }
        if (thread.joinable()) thread.join();
        WSACleanup();
    }
    ~ScriptedHttpServer() { stop(); }
};

struct SlowHttpServer {
    SOCKET listener = INVALID_SOCKET;
    SOCKET client = INVALID_SOCKET;
    unsigned short port = 0;
    std::atomic<bool> accepted{false};
    std::mutex mutex;
    std::condition_variable cv;
    bool stopRequested = false;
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
        thread = std::thread(&SlowHttpServer::run, this);
        return true;
    }

    void run() {
        client = accept(listener, nullptr, nullptr);
        accepted.store(client != INVALID_SOCKET);
        std::unique_lock<std::mutex> lock(mutex);
        cv.wait_for(lock, std::chrono::seconds(6), [this] { return stopRequested; });
        if (client != INVALID_SOCKET) {
            closesocket(client);
            client = INVALID_SOCKET;
        }
    }

    std::string url() const { return "http://127.0.0.1:" + std::to_string(port) + "/slow"; }

    void stop() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopRequested = true;
        }
        cv.notify_all();
        if (thread.joinable()) thread.join();
        if (listener != INVALID_SOCKET) {
            closesocket(listener);
            listener = INVALID_SOCKET;
        }
        WSACleanup();
    }
    ~SlowHttpServer() { stop(); }
};
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
static void ClosePosixSocket(int& socketFd) {
    if (socketFd >= 0) {
        ::shutdown(socketFd, SHUT_RDWR);
        ::close(socketFd);
        socketFd = -1;
    }
}

static int CreateLoopbackListener(unsigned short& port) {
    int listener = ::socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) return -1;
    int reuse = 1;
    ::setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (::bind(listener, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 ||
        ::listen(listener, 8) != 0) {
        ::close(listener);
        return -1;
    }
    sockaddr_in bound{};
    socklen_t length = sizeof(bound);
    if (::getsockname(listener, reinterpret_cast<sockaddr*>(&bound), &length) != 0) {
        ::close(listener);
        return -1;
    }
    port = ntohs(bound.sin_port);
    return listener;
}

static bool ReadPosixHttpRequest(int client, std::string& body) {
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
        const ssize_t read = ::recv(client, buffer, sizeof(buffer), 0);
        if (read <= 0) return false;
        data.append(buffer, static_cast<size_t>(read));
        if (data.size() > 65536) return false;
    }
    return false;
}

struct ScriptedHttpServer {
    int listener = -1;
    unsigned short port = 0;
    std::vector<std::string> responses;
    std::vector<std::string> bodies;
    std::vector<long long> acceptMs;
    std::mutex mutex;
    std::thread thread;

    explicit ScriptedHttpServer(std::vector<std::string> scripted) : responses(std::move(scripted)) {}

    bool start() {
        listener = CreateLoopbackListener(port);
        if (listener < 0) return false;
        thread = std::thread(&ScriptedHttpServer::run, this);
        return true;
    }

    void run() {
        for (size_t i = 0; i < responses.size(); ++i) {
            pollfd entry{};
            entry.fd = listener;
            entry.events = POLLIN;
            const int ready = ::poll(&entry, 1, 5000);
            if (ready <= 0) break;
            const long long at = NowMs();
            int client = ::accept(listener, nullptr, nullptr);
            if (client < 0) break;
            std::string body;
            ReadPosixHttpRequest(client, body);
            {
                std::lock_guard<std::mutex> lock(mutex);
                bodies.push_back(body);
                acceptMs.push_back(at);
            }
            const std::string& response = responses[i];
            size_t sent = 0;
            while (sent < response.size()) {
                const ssize_t written = ::send(client, response.data() + sent,
                                                response.size() - sent, MSG_NOSIGNAL);
                if (written <= 0) break;
                sent += static_cast<size_t>(written);
            }
            ::close(client);
        }
    }

    std::string url() const { return "http://127.0.0.1:" + std::to_string(port) + "/webhook"; }

    long long elapsedMs() {
        std::lock_guard<std::mutex> lock(mutex);
        if (acceptMs.size() < 2) return -1;
        return acceptMs[1] - acceptMs[0];
    }

    void stop() {
        ClosePosixSocket(listener);
        if (thread.joinable()) thread.join();
    }
    ~ScriptedHttpServer() { stop(); }
};

struct SlowHttpServer {
    int listener = -1;
    int client = -1;
    unsigned short port = 0;
    std::atomic<bool> accepted{false};
    std::mutex mutex;
    std::condition_variable cv;
    bool stopRequested = false;
    std::thread thread;

    bool start() {
        listener = CreateLoopbackListener(port);
        if (listener < 0) return false;
        thread = std::thread(&SlowHttpServer::run, this);
        return true;
    }

    void run() {
        pollfd entry{};
        entry.fd = listener;
        entry.events = POLLIN;
        if (::poll(&entry, 1, 5000) <= 0) return;
        client = ::accept(listener, nullptr, nullptr);
        accepted.store(client >= 0);
        if (client < 0) return;
        {
            std::unique_lock<std::mutex> lock(mutex);
            cv.wait_for(lock, std::chrono::seconds(6), [this] { return stopRequested; });
        }
        if (client >= 0) {
            ::close(client);
            client = -1;
        }
    }

    std::string url() const { return "http://127.0.0.1:" + std::to_string(port) + "/slow"; }

    void stop() {
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopRequested = true;
        }
        cv.notify_all();
        if (thread.joinable()) thread.join();
        ClosePosixSocket(listener);
    }
    ~SlowHttpServer() { stop(); }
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
        // Retry limit is honored.
        std::atomic<int> calls{0};
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            ++calls;
            return 500;
        });
        service.configure(2, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/fail", "always 500", nullptr),
              "retry limit queued");
        const auto results = waitResults(service, 1, 5000);
        check(results.size() == 1 && !results[0].ok && results[0].attempts == 3 && calls.load() == 3,
              "max retries bounds attempts");
        service.stop();
    }
    {
        // Network failure recovery: status 0 twice then success.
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
            sendTimes.push_back(NowMs());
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
        // Retry delay is not shortened when another submit wakes the worker.
        std::mutex timesMutex;
        std::vector<long long> callTimes;
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            int call = 0;
            {
                std::lock_guard<std::mutex> lock(timesMutex);
                callTimes.push_back(NowMs());
                call = static_cast<int>(callTimes.size());
            }
            return call == 1 ? 500 : 204;
        });
        service.configure(1, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/backoff", "first backoff", nullptr),
              "first backoff request queued");
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while (std::chrono::steady_clock::now() < deadline) {
            std::lock_guard<std::mutex> lock(timesMutex);
            if (!callTimes.empty()) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(60));
        check(service.submit("https://discord.com/api/webhooks/1/backoff", "second queued", nullptr),
              "second request wakes worker during backoff");
        const auto results = waitResults(service, 2, 5000);
        check(results.size() == 2 && results[0].ok && results[1].ok, "backoff requests delivered");
        long long elapsedBackoff = 0;
        {
            std::lock_guard<std::mutex> lock(timesMutex);
            check(callTimes.size() >= 2, "backoff attempts recorded");
            if (callTimes.size() >= 2) elapsedBackoff = callTimes[1] - callTimes[0];
        }
        check(elapsedBackoff >= 400, "submit notification does not shorten retry backoff");
        service.stop();
    }
    {
        // Concurrent reconfiguration, submission and polling stay race-free.
        std::atomic<int> delivered{0};
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            ++delivered;
            return 204;
        });
        service.configure(1, 250, 500);
        std::thread configurer([&] {
            for (int i = 0; i < 600; ++i) {
                service.configure(i % 5, 250 + (i % 3) * 10, 500 + (i % 4) * 100);
            }
        });
        std::vector<SendResult> results;
        std::mutex resultsMutex;
        std::condition_variable resultsCv;
        std::thread poller([&] {
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(6);
            while (std::chrono::steady_clock::now() < deadline) {
                auto batch = service.poll();
                {
                    std::lock_guard<std::mutex> lock(resultsMutex);
                    for (auto& result : batch) results.push_back(std::move(result));
                }
                if (!batch.empty()) resultsCv.notify_all();
                {
                    std::lock_guard<std::mutex> lock(resultsMutex);
                    if (results.size() >= 4) break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        });
        for (int i = 0; i < 4; ++i) {
            check(service.submit("https://discord.com/api/webhooks/1/reconfig",
                                 "reconfig " + std::to_string(i), nullptr), "reconfig submit");
        }
        configurer.join();
        {
            std::unique_lock<std::mutex> lock(resultsMutex);
            resultsCv.wait_for(lock, std::chrono::seconds(5), [&] { return results.size() >= 4; });
        }
        poller.join();
        {
            std::lock_guard<std::mutex> lock(resultsMutex);
            check(results.size() == 4, "concurrent reconfiguration delivered all messages");
            for (const auto& result : results) check(result.ok, "concurrent reconfiguration result ok");
        }
        service.stop();
    }
    {
        // Stop wakes promptly from retry delay and discards pending results.
        std::atomic<int> calls{0};
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            ++calls;
            return 500;
        });
        service.configure(5, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/stop", "stop during retry", nullptr),
              "queued stop during retry");
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while (calls.load() == 0 && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        const long long started = NowMs();
        service.stop();
        const long long elapsed = NowMs() - started;
        check(calls.load() == 1 && elapsed < 450, "stop interrupts retry backoff promptly");
        service.stop();
        check(service.poll().empty(), "stop discards pending results");
    }
    {
        // Stop joins an in-flight transport without detaching the worker.
        std::mutex mutex;
        std::condition_variable cv;
        bool started = false;
        bool release = false;
        std::atomic<bool> stopReturned{false};
        Service service([&](const std::string&, const std::string&, int, std::string& headers,
                            std::string&) {
            headers.clear();
            std::unique_lock<std::mutex> lock(mutex);
            started = true;
            cv.notify_all();
            cv.wait(lock, [&] { return release; });
            return 204;
        });
        service.configure(0, 250, 500);
        check(service.submit("https://discord.com/api/webhooks/1/join", "joined stop", nullptr),
              "queued joined stop");
        {
            std::unique_lock<std::mutex> lock(mutex);
            cv.wait_for(lock, std::chrono::seconds(2), [&] { return started; });
            check(started, "worker entered transport");
        }
        std::thread stopper([&] { service.stop(); stopReturned.store(true); });
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
        check(!stopReturned.load(), "stop waits for in-flight transport instead of detaching");
        {
            std::lock_guard<std::mutex> lock(mutex);
            release = true;
        }
        cv.notify_all();
        stopper.join();
        check(stopReturned.load(), "stop returned after transport finished");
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
        ScriptedHttpServer server({HttpReply(429, "Retry-After: 0.85\r\n"), HttpReply(204)});
        check(server.start(), "start local mock Discord HTTP server");
        Service service;
        service.configure(2, 250, 3000);
        check(service.supported(), "native WinHTTP transport supported");
        uint64_t id = 0;
        check(service.submit(server.url(), "hello native", &id), "submit to local mock endpoint");
        const auto results = waitResults(service, 1, 8000);
        check(results.size() == 1 && results[0].ok && results[0].attempts == 2 &&
              results[0].httpStatus == 204, "native transport honored 429 retry then 204");
        const long long elapsed = server.elapsedMs();
        size_t bodyCount = 0;
        std::string firstBody;
        {
            std::lock_guard<std::mutex> lock(server.mutex);
            bodyCount = server.bodies.size();
            if (!server.bodies.empty()) firstBody = server.bodies[0];
        }
        check(elapsed >= 700, "native transport honored fractional Retry-After elapsed delay");
        check(bodyCount == 2 &&
              firstBody.find("\"content\":\"hello native\"") != std::string::npos &&
              firstBody.find("allowed_mentions") != std::string::npos,
              "native request contained JSON payload");
        service.stop();
        server.stop();
    }
    {
        // Malformed, missing and oversized Retry-After values fall back to bounded backoff.
        const std::vector<std::pair<std::string, std::string>> cases = {
            {"missing", std::string()},
            {"malformed", "Retry-After: soon\r\n"},
            {"fractional", "Retry-After: 1.05\r\n"},
            {"oversized", "Retry-After: " + std::string(40, '9') + "\r\n"}
        };
        for (const auto& item : cases) {
            ScriptedHttpServer server({HttpReply(429, item.second), HttpReply(204)});
            check(server.start(), "start Retry-After test server");
            Service service;
            service.configure(1, 250, 3000);
            check(service.submit(server.url(), "retry-after " + item.first, nullptr), "submit retry-after case");
            const auto results = waitResults(service, 1, 8000);
            check(results.size() == 1 && results[0].ok && results[0].attempts == 2,
                  "Retry-After case retried and succeeded");
            const long long elapsed = server.elapsedMs();
            if (item.first == "fractional") {
                check(elapsed >= 900, "fractional Retry-After 1.05s honored");
            } else if (item.first == "oversized") {
                check(elapsed >= 400 && elapsed < 2000, "oversized Retry-After ignored with bounded fallback");
            } else {
                check(elapsed >= 400 && elapsed < 2000, "missing/malformed Retry-After uses bounded fallback");
            }
            service.stop();
            server.stop();
        }
    }
    {
        // Slow endpoint: normal request timeout is bounded and stop cancels an active WinHTTP request.
        SlowHttpServer server;
        check(server.start(), "start slow HTTP server");
        {
            Service service;
            service.configure(0, 250, 500);
            check(service.submit(server.url(), "slow timeout", nullptr), "submit slow timeout");
            const auto results = waitResults(service, 1, 5000);
            check(results.size() == 1 && !results[0].ok && results[0].attempts == 1,
                  "slow endpoint times out with bounded attempts");
            service.stop();
        }
        server.stop();
    }
    {
        SlowHttpServer server;
        check(server.start(), "start slow HTTP server for cancellation");
        Service service;
        service.configure(0, 250, 5000);
        check(service.submit(server.url(), "slow cancel", nullptr), "submit slow cancellation");
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (!server.accepted.load() && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        check(server.accepted.load(), "slow server accepted request");
        const long long started = NowMs();
        service.stop();
        const long long elapsed = NowMs() - started;
        check(elapsed < 1500, "stop cancels active native HTTP request promptly");
        server.stop();
    }
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    {
        ScriptedHttpServer server({HttpReply(429, "Retry-After: 0.85\r\n"), HttpReply(204)});
        check(server.start(), "start local mock Discord HTTP server (POSIX)");
        Service service;
        service.configure(2, 250, 3000);
        check(service.supported(), "native libcurl transport supported");
        uint64_t id = 0;
        check(service.submit(server.url(), "hello native curl", &id), "submit to local mock endpoint");
        const auto results = waitResults(service, 1, 8000);
        check(results.size() == 1 && results[0].ok && results[0].attempts == 2 &&
              results[0].httpStatus == 204, "libcurl transport honored 429 retry then 204");
        const long long elapsed = server.elapsedMs();
        size_t bodyCount = 0;
        std::string firstBody;
        {
            std::lock_guard<std::mutex> lock(server.mutex);
            bodyCount = server.bodies.size();
            if (!server.bodies.empty()) firstBody = server.bodies[0];
        }
        check(elapsed >= 700, "libcurl transport honored fractional Retry-After elapsed delay");
        check(bodyCount == 2 &&
              firstBody.find("\"content\":\"hello native curl\"") != std::string::npos &&
              firstBody.find("allowed_mentions") != std::string::npos,
              "libcurl request contained JSON payload");
        service.stop();
        server.stop();
    }
    {
        const std::vector<std::pair<std::string, std::string>> cases = {
            {"missing", std::string()},
            {"malformed", "Retry-After: soon\r\n"},
            {"oversized", "Retry-After: " + std::string(40, '9') + "\r\n"}
        };
        for (const auto& item : cases) {
            ScriptedHttpServer server({HttpReply(429, item.second), HttpReply(204)});
            check(server.start(), "start libcurl Retry-After test server");
            Service service;
            service.configure(1, 250, 3000);
            check(service.submit(server.url(), "curl retry-after " + item.first, nullptr),
                  "submit libcurl retry-after case");
            const auto results = waitResults(service, 1, 8000);
            check(results.size() == 1 && results[0].ok && results[0].attempts == 2,
                  "libcurl Retry-After case retried and succeeded");
            const long long elapsed = server.elapsedMs();
            check(elapsed >= 400 && elapsed < 2000,
                  "libcurl missing/malformed/oversized Retry-After uses bounded fallback");
            service.stop();
            server.stop();
        }
    }
    {
        SlowHttpServer server;
        check(server.start(), "start slow HTTP server for libcurl timeout");
        {
            Service service;
            service.configure(0, 250, 500);
            check(service.submit(server.url(), "slow timeout", nullptr), "submit libcurl slow timeout");
            const auto results = waitResults(service, 1, 5000);
            check(results.size() == 1 && !results[0].ok && results[0].attempts == 1,
                  "libcurl slow endpoint times out with bounded attempts");
            service.stop();
        }
        server.stop();
    }
    {
        SlowHttpServer server;
        check(server.start(), "start slow HTTP server for libcurl cancellation");
        Service service;
        service.configure(0, 250, 5000);
        check(service.submit(server.url(), "slow cancel", nullptr), "submit libcurl slow cancellation");
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(3);
        while (!server.accepted.load() && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        check(server.accepted.load(), "slow server accepted libcurl request");
        const long long started = NowMs();
        service.stop();
        const long long elapsed = NowMs() - started;
        check(elapsed < 1500, "stop cancels active libcurl HTTP request promptly");
        server.stop();
    }
#endif
    std::printf("PASS: native discord webhook queue, reconfiguration, cancellation and local mock endpoint\n");
    return 0;
}
