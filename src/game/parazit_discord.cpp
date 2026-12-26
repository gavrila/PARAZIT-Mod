#include "parazit_discord.h"
#include "parazit_discord_rules.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <memory>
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
    if (MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), &wide[0], length) != length) {
        return std::wstring();
    }
    return wide;
}

std::string NarrowUtf8(const wchar_t* text, int length) {
    if (!text || length <= 0) return std::string();
    const int needed = WideCharToMultiByte(CP_UTF8, 0, text, length, nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return std::string();
    std::string out(static_cast<size_t>(needed), '\0');
    const int written = WideCharToMultiByte(CP_UTF8, 0, text, length, &out[0], needed, nullptr, nullptr);
    if (written != needed) return std::string();
    return out;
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

// Per-request cancellation state shared with the worker thread. The thread
// calling the transport registers through a thread-local pointer so the
// public Transport callback signature stays unchanged.
struct CancelControl {
    std::mutex mutex;
    std::atomic<bool> cancelled{false};
#if defined(_WIN32)
    HINTERNET requestHandle = nullptr;

    bool RegisterRequest(HINTERNET handle) {
        std::lock_guard<std::mutex> lock(mutex);
        if (cancelled.load(std::memory_order_acquire) || requestHandle) return false;
        requestHandle = handle;
        return true;
    }

    // Returns true when this function closed the handle; false if Cancel()
    // already closed it (or a different request owns the slot).
    bool UnregisterAndMaybeClose(HINTERNET handle) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (requestHandle != handle) return false;
            requestHandle = nullptr;
        }
        WinHttpCloseHandle(handle);
        return true;
    }
#endif

    void Cancel() {
        cancelled.store(true, std::memory_order_release);
#if defined(_WIN32)
        HINTERNET handle = nullptr;
        {
            std::lock_guard<std::mutex> lock(mutex);
            handle = requestHandle;
            requestHandle = nullptr;
        }
        if (handle) WinHttpCloseHandle(handle);
#endif
    }

    bool IsCancelled() const {
        return cancelled.load(std::memory_order_acquire);
    }
};

thread_local CancelControl* g_threadCancel = nullptr;

struct CancelThreadScope {
    CancelControl* previous = nullptr;
    explicit CancelThreadScope(CancelControl* control) : previous(g_threadCancel) {
        g_threadCancel = control;
    }
    ~CancelThreadScope() { g_threadCancel = previous; }
    CancelThreadScope(const CancelThreadScope&) = delete;
    CancelThreadScope& operator=(const CancelThreadScope&) = delete;
};

#if defined(_WIN32)
struct RequestHandleRegistration {
    HINTERNET value = nullptr;
    CancelControl* control = nullptr;
    RequestHandleRegistration(HINTERNET handle, CancelControl* cancelControl)
        : value(handle), control(cancelControl) {
        if (control && value) {
            if (!control->RegisterRequest(value)) {
                WinHttpCloseHandle(value);
                value = nullptr;
            }
        }
    }
    ~RequestHandleRegistration() {
        if (!value) return;
        if (control) {
            control->UnregisterAndMaybeClose(value);
        } else {
            WinHttpCloseHandle(value);
        }
    }
    bool Valid() const { return value != nullptr && !(control && control->IsCancelled()); }
    RequestHandleRegistration(const RequestHandleRegistration&) = delete;
    RequestHandleRegistration& operator=(const RequestHandleRegistration&) = delete;
};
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
    if (message.size() > 1800) message = TruncateUtf8(message, 1800);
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
    CancelControl* cancel = g_threadCancel;
    if (cancel && cancel->IsCancelled()) {
        diagnostic = "request cancelled";
        return 0;
    }
    Handle session(WinHttpOpen(L"Parazit/4.0 Discord Webhook", WINHTTP_ACCESS_TYPE_NO_PROXY,
                               WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session.value) { diagnostic = "WinHTTP session failed"; return 0; }
    WinHttpSetTimeouts(session.value, timeoutMs, timeoutMs, timeoutMs, timeoutMs);
    Handle connection(WinHttpConnect(session.value, host.c_str(), port, 0));
    if (!connection.value) { diagnostic = "webhook connection failed"; return 0; }
    HINTERNET rawRequest = WinHttpOpenRequest(connection.value, L"POST", path.c_str(), nullptr,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, secure ? WINHTTP_FLAG_SECURE : 0);
    if (!rawRequest) { diagnostic = "webhook request failed"; return 0; }
    RequestHandleRegistration request(rawRequest, cancel);
    if (!request.Valid()) { diagnostic = "request cancelled"; return 0; }
    DWORD redirectPolicy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    WinHttpSetOption(request.value, WINHTTP_OPTION_REDIRECT_POLICY, &redirectPolicy, sizeof(redirectPolicy));
    const wchar_t* headers = L"Content-Type: application/json\r\nAccept: application/json\r\n";
    const DWORD payloadLength = static_cast<DWORD>(payload.size());
    if (cancel && cancel->IsCancelled()) { diagnostic = "request cancelled"; return 0; }
    if (!WinHttpSendRequest(request.value, headers, static_cast<DWORD>(-1L),
                            const_cast<char*>(payload.data()), payloadLength, payloadLength, 0)) {
        diagnostic = (cancel && cancel->IsCancelled()) ? "request cancelled" : "webhook send failed";
        return 0;
    }
    if (cancel && cancel->IsCancelled()) { diagnostic = "request cancelled"; return 0; }
    if (!WinHttpReceiveResponse(request.value, nullptr)) {
        diagnostic = (cancel && cancel->IsCancelled()) ? "request cancelled" : "webhook response failed";
        return 0;
    }
    if (cancel && cancel->IsCancelled()) { diagnostic = "request cancelled"; return 0; }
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
        const size_t capacity = static_cast<size_t>(headerSize) / sizeof(wchar_t) + 2;
        std::wstring wideHeaders(capacity, L'\0');
        DWORD headerBytes = static_cast<DWORD>(capacity * sizeof(wchar_t));
        if (WinHttpQueryHeaders(request.value, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX,
                                &wideHeaders[0], &headerBytes, WINHTTP_NO_HEADER_INDEX)) {
            const int chars = static_cast<int>(wcsnlen(wideHeaders.c_str(), capacity));
            if (chars > 0) responseHeaders = NarrowUtf8(wideHeaders.c_str(), chars);
        }
    }
    if (cancel && cancel->IsCancelled()) { diagnostic = "request cancelled"; return 0; }
    // Drain a small bounded response body so the request can complete cleanly.
    char buffer[2048];
    DWORD total = 0;
    while (total < 8192) {
        DWORD read = 0;
        if (!WinHttpReadData(request.value, buffer, sizeof(buffer), &read) || read == 0) break;
        total += read;
        if (cancel && cancel->IsCancelled()) { diagnostic = "request cancelled"; return 0; }
    }
    diagnostic = status >= 200 && status < 300 ? "ok" : "webhook rejected the request";
    return static_cast<int>(status);
#elif !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
    if (!ValidWebhookUrl(url)) {
        diagnostic = "invalid webhook URL";
        return 0;
    }
    static std::once_flag curlOnce;
    static CURLcode curlInitResult = CURLE_OK;
    std::call_once(curlOnce, [] { curlInitResult = curl_global_init(CURL_GLOBAL_DEFAULT); });
    if (!CurlGlobalInitOk(static_cast<int>(curlInitResult))) {
        diagnostic = CurlGlobalInitFailureDiagnostic(static_cast<int>(curlInitResult));
        return 0;
    }
    CancelControl* cancel = g_threadCancel;
    if (cancel && cancel->IsCancelled()) {
        diagnostic = "request cancelled";
        return 0;
    }
    CURL* curl = curl_easy_init();
    if (!curl) {
        diagnostic = "libcurl handle initialization failed";
        return 0;
    }
    struct curl_slist* headers = nullptr;
    if (struct curl_slist* contentHeader = curl_slist_append(headers, "Content-Type: application/json")) {
        headers = contentHeader;
    }
    if (headers) {
        if (struct curl_slist* acceptHeader = curl_slist_append(headers, "Accept: application/json")) {
            headers = acceptHeader;
        } else {
            diagnostic = "libcurl header allocation failed";
            curl_slist_free_all(headers);
            curl_easy_cleanup(curl);
            return 0;
        }
    }
    if (!headers) {
        diagnostic = "libcurl header allocation failed";
        curl_easy_cleanup(curl);
        return 0;
    }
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
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION,
        +[](void* context, curl_off_t, curl_off_t, curl_off_t, curl_off_t) -> int {
            auto* state = static_cast<CancelControl*>(context);
            return (state && state->IsCancelled()) ? 1 : 0;
        });
    curl_easy_setopt(curl, CURLOPT_XFERINFODATA, cancel);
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
    if (cancel && cancel->IsCancelled()) {
        diagnostic = "request cancelled";
        return 0;
    }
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
    std::mutex stopMutex;
    std::condition_variable changed;
    std::deque<Request> requests;
    std::vector<SendResult> results;
    std::thread worker;
    std::atomic<bool> stopping{false};
    std::shared_ptr<CancelControl> activeControl;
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
                changed.wait(lock, [this] { return stopping.load() || !requests.empty(); });
                if (stopping.load()) return;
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
                        if (stopping.load()) return;
                        const int64_t now = NowMs();
                        waitMs = NextSendTime(lastSendMs, now, minimumIntervalMs);
                        if (waitMs <= 0) { lastSendMs = now; break; }
                    }
                    std::unique_lock<std::mutex> lock(mutex);
                    changed.wait_for(lock, std::chrono::milliseconds(std::min<int64_t>(waitMs, 100)),
                        [this] { return stopping.load(); });
                    if (stopping.load()) return;
                }
                std::string headers, diagnostic;
                int status = 0;
                std::shared_ptr<CancelControl> control = std::make_shared<CancelControl>();
                int timeoutSnapshot = 0;
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    if (stopping.load()) return;
                    timeoutSnapshot = timeoutMs;
                    activeControl = control;
                }
                {
                    CancelThreadScope cancelScope(control.get());
#if defined(__EMSCRIPTEN__) || defined(__ANDROID__)
                    status = transport(request.url, request.payload, timeoutSnapshot, headers, diagnostic);
#else
                    try {
                        status = transport(request.url, request.payload, timeoutSnapshot, headers, diagnostic);
                    } catch (...) {
                        status = 0;
                        diagnostic = "transport exception";
                    }
#endif
                }
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    if (activeControl == control) activeControl.reset();
                }
                if (stopping.load()) return;
                ++result.attempts;
                result.httpStatus = status;
                if (status >= 200 && status < 300) {
                    result.ok = true;
                    result.diagnostic = "ok";
                    break;
                }
                result.diagnostic = diagnostic.empty() ? "webhook request failed" : diagnostic;
                int retryLimit = 0;
                {
                    std::lock_guard<std::mutex> lock(mutex);
                    retryLimit = maxRetries;
                }
                if (!ShouldRetry(status) || retries >= retryLimit) break;
                int delay = BackoffMs(retries, 500, 30000);
                if (status == 429) {
                    const int retryAfter = RetryAfterMs(HeaderValue(headers, "Retry-After"));
                    if (retryAfter > delay) delay = retryAfter;
                }
                ++retries;
                // Use an absolute deadline so notifications from submit() or
                // spurious condition-variable wakeups never shorten backoff.
                const int64_t retryDeadline = NowMs() + delay;
                std::unique_lock<std::mutex> lock(mutex);
                for (;;) {
                    if (stopping.load()) return;
                    const int64_t remaining = retryDeadline - NowMs();
                    if (remaining <= 0) break;
                    changed.wait_for(lock, std::chrono::milliseconds(std::min<int64_t>(remaining, 100)),
                        [this] { return stopping.load(); });
                }
                if (stopping.load()) return;
            }
            std::lock_guard<std::mutex> lock(mutex);
            if (results.size() >= 256) results.erase(results.begin());
            results.push_back(std::move(result));
            if (stopping.load()) return;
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
    if (impl_->stopping.load() || impl_->requests.size() >= 128) return false;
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
    std::lock_guard<std::mutex> stopLock(impl_->stopMutex);
    std::shared_ptr<CancelControl> active;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        if (!impl_->stopping.load()) {
            impl_->stopping.store(true);
            impl_->requests.clear();
            active = impl_->activeControl;
            impl_->changed.notify_all();
        }
    }
    // Cancel any native request currently in flight before joining. The
    // worker is always joined (never detached) so it cannot touch destroyed
    // service state or unloaded modules after stop() returns.
    if (active) active->Cancel();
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
