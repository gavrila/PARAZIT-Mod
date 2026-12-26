// PARAZIT-Mod 3.7.0 asynchronous Discord webhook queue.
// Standard-library only interface; the game module calls it from event hooks.
#ifndef PARAZIT_DISCORD_H
#define PARAZIT_DISCORD_H

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace parazit {
namespace discord {

struct SendResult {
    uint64_t id = 0;
    int httpStatus = 0;
    int attempts = 0;
    bool ok = false;
    std::string diagnostic;
};

// Returns an HTTP status (2xx success, 429 rate limited, 5xx retryable) and
// optional raw response headers. Injected in tests; default uses WinHTTP.
using Transport = std::function<int(const std::string& url, const std::string& payload,
    int timeoutMs, std::string& responseHeaders, std::string& diagnostic)>;

std::string BuildEventMessage(const std::string& kind, const std::string& actor,
                              const std::string& detail);

class Service {
public:
    explicit Service(Transport transport = Transport());
    ~Service();
    Service(const Service&) = delete;
    Service& operator=(const Service&) = delete;

    void configure(int maxRetries, int minimumIntervalMs, int timeoutMs);
    // Never blocks on HTTP. Returns false for invalid URLs, empty content or a full queue.
    bool submit(const std::string& url, const std::string& content, uint64_t* outId = nullptr,
                const std::string& threadName = std::string());
    std::vector<SendResult> poll();
    // Cancel pending work and join the worker; safe to call more than once.
    void stop();
    bool supported() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Exposed for the native loopback HTTP test and diagnostics.
int DefaultTransport(const std::string& url, const std::string& payload, int timeoutMs,
                     std::string& responseHeaders, std::string& diagnostic);

} // namespace discord
} // namespace parazit

#endif // PARAZIT_DISCORD_H
