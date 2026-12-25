#include "parazit_discord.h"
#include "parazit_discord_rules.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include <curl/curl.h>
#endif

namespace parazit {
namespace discord {

namespace {

std::string LowerAscii(std::string value) {
    for (char& c : value) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return value;
}

std::string HeaderValue(const std::string& headers, const std::string& name) {
    const std::string lowerHeaders = LowerAscii(headers);
    const std::string lowerName = LowerAscii(name);
    size_t pos = 0;
    while (pos < lowerHeaders.size()) {
        const size_t end = lowerHeaders.find("\r\n", pos);
        const std::string line = lowerHeaders.substr(pos, end == std::string::npos ? std::string::npos : end - pos);
        if (line.compare(0, lowerName.size(), lowerName) == 0 && line.size() > lowerName.size() &&
            line[lowerName.size()] == ':') {
            std::string value = headers.substr(pos + lowerName.size() + 1,
                (end == std::string::npos ? headers.size() : end) - (pos + lowerName.size() + 1));
            while (!value.empty() && (value.front() == ' ' || value.front() == '\t')) value.erase(value.begin());
            while (!value.empty() && (value.back() == ' ' || value.back() == '\t')) value.pop_back();
            return value;
        }
        if (end == std::string::npos) break;
        pos = end + 2;
    }
    return std::string();
}

#if defined(_WIN32)
std::wstring Widen(const std::string& text) {
    if (text.empty()) return std::wstring();
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    if (length <= 0) return std::wstring();
    std::wstring wide(static_cast<size_t>(length), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &wide[0], length);
    return wide;
}

struct Handle {
    HINTERNET value = nullptr;
    ~Handle() { if (value) WinHttpCloseHandle(value); }
    Handle() = default;
    explicit Handle(HINTERNET h) : value(h) {}
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
};

bool ParseUrl(const std::string& url, bool& secure, std::wstring& host, INTERNET_PORT& port,
              std::wstring& path) {
    URL_COMPONENTS parts{};
    parts.dwStructSize = sizeof(parts);
    wchar_t hostBuffer[256] = {};
    wchar_t pathBuffer[1024] = {};
    parts.lpszHostName = hostBuffer;
    parts.dwHostNameLength = static_cast<DWORD>(std::size(hostBuffer));
    parts.lpszUrlPath = pathBuffer;
    parts.dwUrlPathLength = static_cast<DWORD>(std::size(pathBuffer));
    const std::wstring wideUrl = Widen(url);
    if (wideUrl.empty() || !WinHttpCrackUrl(wideUrl.c_str(), static_cast<DWORD>(wideUrl.size()), 0, &parts)) {
        return false;
    }
    secure = parts.nScheme == INTERNET_SCHEME_HTTPS;
    host.assign(hostBuffer, parts.dwHostNameLength);
    path.assign(pathBuffer, parts.dwUrlPathLength);
    if (parts.lpszExtraInfo && parts.dwExtraInfoLength) {
        path.append(parts.lpszExtraInfo, parts.dwExtraInfoLength);
    }
    port = parts.nPort;
    return !host.empty() && !path.empty();
}
#endif

} // namespace

std::string BuildEventMessage(const std::string& kind, const std::string& actor,
                              const std::string& detail) {
    std::string message;
    if (kind == "kill") message = "**Kill** " + actor + " -> " + detail;
    else if (kind == "join") message = "**Player joined** " + actor + " " + detail;
    else if (kind == "leave") message = "**Player left** " + actor + " " + detail;
    else if (kind == "match_start") message = "**Match started** " + detail;
    else if (kind == "match_end") message = "**Match ended** " + detail;
    else if (kind == "audit") message = "**Audit** " + actor + ": " + detail;
    else if (kind == "chat") message = "**Chat** " + actor + ": " + detail;
    else message = "**" + kind + "** " + actor + " " + detail;
    if (message.size() > 1800) message.resize(1800);
    return message;
}

int DefaultTransport(const std::string& url, const std::string& payload, int timeoutMs,
                     std::string& responseHeaders, std::string& diagnostic) {
    responseHeaders.clear();
#if defined(_WIN32)
    if (!ValidWebhookUrl(url)) {
        diagnostic = "invalid webhook URL";
        return 0;
    }
    bool secure = false;
    std::wstring host, path;
    INTERNET_PORT port = 0;
    if (!ParseUrl(url, secure, host, port, path)) {
        diagnostic = "webhook URL could not be parsed";
        return 0;
    }
    timeoutMs = std::clamp(timeoutMs, 500, 15000);
    Handle session(WinHttpOpen(L"Parazit/4.0 Discord Webhook", WINHTTP_ACCESS_TYPE_NO_PROXY,
                               WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.value) { diagnostic = "WinHTTP session failed"; return 0; }
    WinHttpSetTimeouts(session.value, timeoutMs, timeoutMs, timeoutMs, timeoutMs);
    Handle connection(WinHttpConnect(session.value, host.c_str(), port, 0));
    if (!connection.value) { diagnostic = "webhook connection failed"; return 0; }
    Handle request(WinHttpOpenRequest(connection.value, L"POST", path.c_str(), nullptr,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, secure ? WINHTTP_FLAG_SECURE : 0));
    if (!request.value) { diagnostic = "webhook request failed"; return 0; }
    DWORD redirectPolicy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    WinHttpSetOption(request.value, WINHTTP_OPTION_REDIRECT_POLICY, &redirectPolicy, sizeof(redirectPolicy));
    const wchar_t* headers = L"Content-Type: application/json\r\nAccept: application/json\r\n";
    const DWORD payloadLength = static_cast<DWORD>(payload.size());
    if (!WinHttpSendRequest(request.value, headers, static_cast<DWORD>(-1L),
                            const_cast<char*>(payload.data()), payloadLength, payloadLength, 0)) {
        diagnostic = "webhook send failed";
        return 0;
    }
    if (!WinHttpReceiveResponse(request.value, nullptr)) {
        diagnostic = "webhook response failed";
        return 0;
    }
    DWORD status = 0, statusSize = sizeof(status);
    if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize, WINHTTP_NO_HEADER_INDEX)) {
        diagnostic = "webhook status unavailable";
        return 0;
    }
    DWORD headerSize = 0;
    WinHttpQueryHeaders(request.value, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX,
                        WINHTTP_NO_OUTPUT_BUFFER, &headerSize, WINHTTP_NO_HEADER_INDEX);
    if (headerSize > 0 && headerSize < 16384) {
        std::wstring wideHeaders(headerSize / sizeof(wchar_t) + 1, L'\0');
        if (WinHttpQueryHeaders(request.value, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX,
                                &wideHeaders[0], &headerSize, WINHTTP_NO_HEADER_INDEX)) {
            const int bytes = WideCharToMultiByte(CP_UTF8, 0, wideHeaders.c_str(), -1, nullptr, 0, nullptr, nullptr);
            if (bytes > 1) {
                std::string utf8(static_cast<size_t>(bytes - 1), '\0');
                WideCharToMultiByte(CP_UTF8, 0, wideHeaders.c_str(), -1, &utf8[0], bytes - 1, nullptr, nullptr);
                responseHeaders = utf8;
            }
        }
    }
    // Drain a small bounded response body so the request can complete cleanly.
    char buffer[2048];
    DWORD total = 0;
    while (total < 8192) {
        DWORD read = 0;
        if (!WinHttpReadData(request.value, buffer, sizeof(buffer), &read) || read == 0) break;
        total += read;
    }
    diagnostic = status >= 200 && status < 300 ? "ok" : "webhook rejected the request";
    return static_cast<int>(status);
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    if (!ValidWebhookUrl(url)) {
        diagnostic = "invalid webhook URL";
        return 0;
    }
    static std::once_flag curlOnce;
    std::call_once(curlOnce, [] { curl_global_init(CURL_GLOBAL_DEFAULT); });
    CURL* curl = curl_easy_init();
    if (!curl) {
        diagnostic = "libcurl initialization failed";
        return 0;
    }
    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "Accept: application/json");
    timeoutMs = std::clamp(timeoutMs, 500, 15000);
    responseHeaders.clear();
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.data());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(payload.size()));
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Parazit/4.0 Discord Webhook");
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, static_cast<long>(timeoutMs));
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, static_cast<long>(timeoutMs));
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION,
        +[](char* data, size_t size, size_t count, void* context) -> size_t {
            if (size && count > (static_cast<size_t>(-1)) / size) return 0;
            const size_t bytes = size * count;
            auto* out = static_cast<std::string*>(context);
            if (out->size() < 16384) {
                const size_t room = 16384 - out->size();
                out->append(data, bytes < room ? bytes : room);
            }
            return bytes;
        });
    curl_easy_setopt(curl, CURLOPT_HEADERDATA, &responseHeaders);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,
        +[](char*, size_t size, size_t count, void*) -> size_t {
            if (size && count > (static_cast<size_t>(-1)) / size) return 0;
            return size * count;
        });
    const CURLcode result = curl_easy_perform(curl);
    long code = 0;
    if (result == CURLE_OK) curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    if (result != CURLE_OK) {
        diagnostic = curl_easy_strerror(result);
        return 0;
    }
    diagnostic = code >= 200 && code < 300 ? "ok" : "webhook rejected the request";
    return static_cast<int>(code);
#else
    (void)url; (void)payload; (void)timeoutMs;
    diagnostic = "native transport unavailable on this platform; use the Python companion service";
    return 0;
#endif
}

struct Service::Impl {
    struct Request {
        uint64_t id = 0;
        std::string url;
        std::string payload;
    };
    Transport transport;
    std::mutex mutex;
    std::condition_variable changed;
    std::deque<Request> requests;
    std::vector<SendResult> results;
    std::thread worker;
    bool stopping = false;
    uint64_t nextId = 1;
    int maxRetries = 3;
    int minimumIntervalMs = 1200;
    int timeoutMs = 4000;
    int64_t lastSendMs = 0;

    explicit Impl(Transport injected) : transport(injected ? std::move(injected) : Transport(DefaultTransport)) {
        worker = std::thread(&Impl::run, this);
    }

    static int64_t NowMs() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    void run() {
        for (;;) {
            Request request;
            {
                std::unique_lock<std::mutex> lock(mutex);
                changed.wait(lock, [this] { return stopping || !requests.empty(); });
                if (stopping) return;
                request = std::move(requests.front());
                requests.pop_front();
            }
            SendResult result;
            result.id = request.id;
            int retries = 0;
            for (;;) {
                // Minimum interval between webhook requests keeps us below normal
                // channel rate limits; sleep in short slices so stop() stays fast.
                for (;;) {
                    int64_t waitMs = 0;
                    {
                        std::lock_guard<std::mutex> lock(mutex);
                        if (stopping) return;
                        const int64_t now = NowMs();
                        waitMs = NextSendTime(lastSendMs, now, minimumIntervalMs);
                        if (waitMs <= 0) { lastSendMs = now; break; }
                    }
                    std::unique_lock<std::mutex> lock(mutex);
                    changed.wait_for(lock, std::chrono::milliseconds(std::min<int64_t>(waitMs, 100)),
                        [this] { return stopping; });
                    if (stopping) return;
                }
                std::string headers, diagnostic;
                int status = 0;
#if defined(__EMSCRIPTEN__) || defined(__ANDROID__)
                status = transport(request.url, request.payload, timeoutMs, headers, diagnostic);
#else
                try {
                    status = transport(request.url, request.payload, timeoutMs, headers, diagnostic);
                } catch (...) {
                    status = 0;
                    diagnostic = "transport exception";
                }
#endif
                ++result.attempts;
                result.httpStatus = status;
                if (status >= 200 && status < 300) {
                    result.ok = true;
                    result.diagnostic = "ok";
                    break;
                }
                result.diagnostic = diagnostic.empty() ? "webhook request failed" : diagnostic;
                if (!ShouldRetry(status) || retries >= maxRetries) break;
                int delay = BackoffMs(retries, 500, 30000);
                if (status == 429) {
                    const int retryAfter = RetryAfterMs(HeaderValue(headers, "Retry-After"));
                    if (retryAfter > delay) delay = retryAfter;
                }
                ++retries;
                std::unique_lock<std::mutex> lock(mutex);
                changed.wait_for(lock, std::chrono::milliseconds(std::min(delay, 1000)),
                    [this] { return stopping; });
                // Continue waiting for long backoffs in bounded slices.
                int remaining = delay - std::min(delay, 1000);
                while (remaining > 0 && !stopping) {
                    changed.wait_for(lock, std::chrono::milliseconds(std::min(remaining, 1000)),
                        [this] { return stopping; });
                    remaining -= 1000;
                }
                if (stopping) return;
            }
            std::lock_guard<std::mutex> lock(mutex);
            if (results.size() >= 256) results.erase(results.begin());
            results.push_back(std::move(result));
        }
    }
};

Service::Service(Transport transport) : impl_(new Impl(std::move(transport))) {}
Service::~Service() { stop(); }

void Service::configure(int maxRetries, int minimumIntervalMs, int timeoutMs) {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->maxRetries = std::clamp(maxRetries, 0, 10);
    impl_->minimumIntervalMs = std::clamp(minimumIntervalMs, 250, 60000);
    impl_->timeoutMs = std::clamp(timeoutMs, 500, 15000);
}

bool Service::submit(const std::string& url, const std::string& content, uint64_t* outId,
                     const std::string& threadName) {
    if (!ValidWebhookUrl(url) || content.empty() || content.size() > 1800 || threadName.size() > 100) return false;
    std::lock_guard<std::mutex> lock(impl_->mutex);
    if (impl_->stopping || impl_->requests.size() >= 128) return false;
    Impl::Request request;
    request.id = impl_->nextId++;
    request.url = url;
    request.payload = BuildPayload(content, "PARAZIT-Mod", threadName);
    if (outId) *outId = request.id;
    impl_->requests.push_back(std::move(request));
    impl_->changed.notify_all();
    return true;
}

std::vector<SendResult> Service::poll() {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    std::vector<SendResult> out;
    out.swap(impl_->results);
    return out;
}

void Service::stop() {
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        if (impl_->stopping) return;
        impl_->stopping = true;
        impl_->requests.clear();
        impl_->changed.notify_all();
    }
    if (impl_->worker.joinable()) impl_->worker.join();
}

bool Service::supported() const {
#if defined(_WIN32)
    return true;
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    return true;
#else
    return false;
#endif
}

} // namespace discord
} // namespace parazit
