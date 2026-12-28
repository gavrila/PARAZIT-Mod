#include "parazit_ai_http.h"

#if !defined(__EMSCRIPTEN__) && !defined(__ANDROID__)
#include <json/json.h>
#include <limits>
#include <memory>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#else
#include <curl/curl.h>
#endif

namespace parazit {
namespace ai {
namespace {

constexpr std::size_t MaxBody = 64 * 1024;
constexpr const char* ModelAlias = "parazit-qwen";

std::string Payload(const std::string& model, const Request& request) {
    Json::Value root;
    root["model"] = model;
    root["stream"] = false;
    root["max_tokens"] = request.maxTokens;
    root["temperature"] = request.selectionOnly ? 0.0 : 0.35;
    // Disable Qwen3 thinking for short game chat; harmless to other backends.
    root["chat_template_kwargs"]["enable_thinking"] = false;
    if (request.selectionOnly) {
        root["seed"] = 42;
        root["grammar"] = "root ::= \"A\" | \"B\" | \"C\" | \"D\" | \"E\" | \"F\"";
    }
    Json::Value system;
    system["role"] = "system";
    system["content"] = request.selectionOnly ? "Select exactly one permitted answer ID, never output other text." : "You are PARAZIT AI, a friendly concise WW2 game teammate. Answer in the user's language in under 110 ASCII characters. Never claim to execute commands, never reveal passwords or private data. Help with general knowledge, math, coding, translation, jokes and stories.";
    Json::Value message;
    message["role"] = "user";
    message["content"] = request.prompt;
    root["messages"].append(system);
    root["messages"].append(message);
    Json::StreamWriterBuilder writer;
    writer["indentation"] = "";
    return Json::writeString(writer, root);
}

bool Parse(const std::string& body, int tokenLimit, std::string& content) {
    if (body.empty() || body.size() > MaxBody) return false;
    Json::CharReaderBuilder builder;
    builder["collectComments"] = false;
    builder["allowComments"] = false;
    builder["strictRoot"] = true;
    builder["failIfExtra"] = true;
    builder["rejectDupKeys"] = true;
    builder["stackLimit"] = 32;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    Json::Value root;
    if (!reader->parse(body.data(), body.data() + body.size(), &root, nullptr) ||
        !root.isObject() || !root["choices"].isArray() || root["choices"].size() != 1 ||
        !root["usage"].isObject()) return false;
    const auto& choice = root["choices"][0];
    const auto& usage = root["usage"]["completion_tokens"];
    if (!choice.isObject() || !choice["message"].isObject() ||
        !choice["message"]["content"].isString() || !usage.isInt() ||
        usage.asInt() < 1 || usage.asInt() > tokenLimit) return false;
    // Refuse truncated output and tool/function calls. This is chat only.
    if (!choice["finish_reason"].isString() || choice["finish_reason"].asString() != "stop" ||
        choice["message"].isMember("tool_calls") || choice["message"].isMember("function_call")) return false;
    content = choice["message"]["content"].asString();
    return !content.empty() && content.size() <= ResponseLimit * 3;
}

std::string OllamaPayload(const std::string& model, const Request& request) {
    Json::Value root;
    root["model"] = model;
    root["stream"] = false;
    // Thinking models otherwise spend tiny budgets on hidden reasoning.
    root["think"] = false;
    // Keep the small model resident and cap context so prefill stays inside
    // the assistant deadline on CPU/older hosts.
    root["keep_alive"] = "10m";
    Json::Value options;
    options["num_predict"] = request.maxTokens;
    options["num_ctx"] = 512;
    if (request.selectionOnly) {
        root["prompt"] = "Reply with exactly one letter A-F. " + request.prompt;
        options["temperature"] = 0.0;
    } else {
        root["system"] = "You are PARAZIT AI, a friendly concise WW2 game teammate. Answer in the user's language, under 110 ASCII characters. Never claim to run commands, never reveal secrets or passwords. Help with general knowledge, math, coding, translation, jokes and stories.";
        root["prompt"] = request.prompt;
        options["temperature"] = 0.4;
        options["top_p"] = 0.9;
        options["repeat_penalty"] = 1.05;
    }
    root["options"] = options;
    Json::StreamWriterBuilder writer;
    writer["indentation"] = "";
    return Json::writeString(writer, root);
}

bool ParseOllama(const std::string& body, bool selectionOnly, std::string& content) {
    if (body.empty() || body.size() > MaxBody) return false;
    Json::CharReaderBuilder builder;
    builder["collectComments"] = false;
    builder["allowComments"] = false;
    builder["strictRoot"] = true;
    builder["failIfExtra"] = true;
    builder["rejectDupKeys"] = true;
    builder["stackLimit"] = 32;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    Json::Value root;
    if (!reader->parse(body.data(), body.data() + body.size(), &root, nullptr) ||
        !root.isObject() || !root["done"].isBool() || !root["done"].asBool() ||
        !root["response"].isString()) return false;
    std::string value = root["response"].asString();
    if (selectionOnly) {
        while (!value.empty() && (value.back() == '\n' || value.back() == '\r' || value.back() == ' ' || value.back() == '\t'))
            value.pop_back();
        while (!value.empty() && (value.front() == '\n' || value.front() == '\r' || value.front() == ' ' || value.front() == '\t'))
            value.erase(value.begin());
        if (value.size() != 1 || value[0] < 'A' || value[0] > 'F') return false;
        content = value;
        return true;
    }
    std::string cleaned;
    cleaned.reserve(value.size());
    bool space = false;
    for (unsigned char c : value) {
        if (c == '\r' || c == '\n' || c == '\t' || c == ' ') {
            space = !cleaned.empty();
            continue;
        }
        if (c < 32 || c == 127) return false;
        if (space) cleaned += ' ';
        space = false;
        cleaned += static_cast<char>(c);
        if (cleaned.size() > ResponseLimit * 3) return false;
    }
    if (cleaned.empty()) return false;
    content = cleaned;
    return true;
}

bool ValidModelName(const std::string& model) {
    if (model.empty() || model.size() > 64) return false;
    for (unsigned char c : model)
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.' || c == ':')) return false;
    return true;
}

#if defined(_WIN32)

// Asynchronous WinHTTP follows the existing VPN worker lifecycle pattern.
// Callback state and read buffers remain alive until HANDLE_CLOSING.
struct Handle {
    HINTERNET value;
    explicit Handle(HINTERNET h) : value(h) {}
    ~Handle() { if (value) WinHttpCloseHandle(value); }
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
};

struct Completion {
    std::mutex mutex;
    std::condition_variable changed;
    DWORD status = 0, bytes = 0;
    bool failed = false, closed = false;
    static void CALLBACK Callback(HINTERNET, DWORD_PTR context, DWORD event, void*, DWORD length) {
        if (!context) return;
        auto& self = *reinterpret_cast<Completion*>(context);
        std::lock_guard<std::mutex> lock(self.mutex);
        if (event == WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING) self.closed = true;
        else if (event == WINHTTP_CALLBACK_STATUS_REQUEST_ERROR) self.failed = true;
        else { self.status = event; self.bytes = length; }
        self.changed.notify_one();
    }
    void reset() {
        std::lock_guard<std::mutex> lock(mutex);
        status = bytes = 0;
    }
    bool wait(DWORD expected, const std::atomic<bool>& cancelled, Clock::time_point deadline) {
        std::unique_lock<std::mutex> lock(mutex);
        while (!failed && status != expected && !cancelled.load() && Clock::now() < deadline)
            changed.wait_until(lock, std::min(deadline, Clock::now() + std::chrono::milliseconds(25)));
        return !failed && status == expected && !cancelled.load() && Clock::now() < deadline;
    }
};

struct AsyncRequest {
    HINTERNET value;
    Completion& completion;
    bool registered = false;
    ~AsyncRequest() {
        if (!value) return;
        WinHttpCloseHandle(value);
        if (registered) {
            std::unique_lock<std::mutex> lock(completion.mutex);
            completion.changed.wait(lock, [this] { return completion.closed; });
        }
    }
};

bool Http(bool get, int port, const std::string& path, const std::string& payload, Clock::time_point deadline,
          const std::atomic<bool>& cancelled, std::string& body) {
    Handle session(WinHttpOpen(L"PARAZIT Local AI", WINHTTP_ACCESS_TYPE_NO_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, WINHTTP_FLAG_ASYNC));
    if (!session.value) return false;
    if (!WinHttpSetTimeouts(session.value, 2000, 2000, 2000, 15000)) return false;
    Handle connection(WinHttpConnect(session.value, L"127.0.0.1", static_cast<INTERNET_PORT>(port), 0));
    if (!connection.value) return false;
    Completion completion;
    char buffer[8192];
    const std::wstring widePath(path.begin(), path.end());
    AsyncRequest request{WinHttpOpenRequest(connection.value, get ? L"GET" : L"POST", widePath.c_str(),
        nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0), completion};
    if (!request.value) return false;
    if (WinHttpSetStatusCallback(request.value, Completion::Callback,
        WINHTTP_CALLBACK_FLAG_SENDREQUEST_COMPLETE | WINHTTP_CALLBACK_FLAG_HEADERS_AVAILABLE |
        WINHTTP_CALLBACK_FLAG_READ_COMPLETE | WINHTTP_CALLBACK_FLAG_REQUEST_ERROR |
        WINHTTP_CALLBACK_FLAG_HANDLES, 0) == WINHTTP_INVALID_STATUS_CALLBACK) return false;
    DWORD_PTR context = reinterpret_cast<DWORD_PTR>(&completion);
    if (!WinHttpSetOption(request.value, WINHTTP_OPTION_CONTEXT_VALUE, &context, sizeof(context))) return false;
    request.registered = true;
    DWORD redirectPolicy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    if (!WinHttpSetOption(request.value, WINHTTP_OPTION_REDIRECT_POLICY, &redirectPolicy, sizeof(redirectPolicy))) return false;
    DWORD disable = WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_AUTHENTICATION | WINHTTP_DISABLE_REDIRECTS;
    if (!WinHttpSetOption(request.value, WINHTTP_OPTION_DISABLE_FEATURE, &disable, sizeof(disable))) return false;
    const DWORD size = static_cast<DWORD>(payload.size());
    if (cancelled.load() || Clock::now() >= deadline) return false;
    const bool sent = get
        ? WinHttpSendRequest(request.value, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
            WINHTTP_NO_REQUEST_DATA, 0, 0, context)
        : WinHttpSendRequest(request.value, L"Content-Type: application/json\r\n",
            static_cast<DWORD>(-1L), const_cast<char*>(payload.data()), size, size, context);
    if (!sent || !completion.wait(WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE, cancelled, deadline)) return false;
    completion.reset();
    if (!WinHttpReceiveResponse(request.value, nullptr) ||
        !completion.wait(WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE, cancelled, deadline)) return false;
    DWORD code = 0, codeSize = sizeof(code);
    if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &code, &codeSize, WINHTTP_NO_HEADER_INDEX) || code != 200) return false;
    for (;;) {
        completion.reset();
        if (!WinHttpReadData(request.value, buffer, sizeof(buffer), nullptr) ||
            !completion.wait(WINHTTP_CALLBACK_STATUS_READ_COMPLETE, cancelled, deadline)) return false;
        DWORD bytes;
        {
            std::lock_guard<std::mutex> lock(completion.mutex);
            bytes = completion.bytes;
        }
        if (!bytes) return true;
        if (bytes > MaxBody - body.size()) return false;
        body.append(buffer, bytes);
    }
}

#else

std::size_t Write(char* data, std::size_t size, std::size_t count, void* context) {
    auto& body = *static_cast<std::string*>(context);
    if (size && count > std::numeric_limits<std::size_t>::max() / size) return 0;
    const auto bytes = size * count;
    if (bytes > MaxBody - body.size()) return 0;
    try { body.append(data, bytes); } catch (...) { return 0; }
    return bytes;
}

struct Progress {
    const std::atomic<bool>& cancelled;
    Clock::time_point deadline;
};

int CheckProgress(void* context, curl_off_t, curl_off_t, curl_off_t, curl_off_t) {
    const auto& state = *static_cast<const Progress*>(context);
    return state.cancelled.load() || Clock::now() >= state.deadline ? 1 : 0;
}

bool Http(bool get, int port, const std::string& path, const std::string& payload, Clock::time_point deadline,
          const std::atomic<bool>& cancelled, std::string& body) {
    static std::once_flag init;
    static CURLcode initialized = CURLE_FAILED_INIT;
    std::call_once(init, [] { initialized = curl_global_init(CURL_GLOBAL_DEFAULT); });
    if (initialized != CURLE_OK || cancelled.load()) return false;
    const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - Clock::now()).count();
    if (remaining <= 0) return false;
    const long budget = static_cast<long>(std::min<std::int64_t>(remaining, 15000));
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(curl_easy_init(), curl_easy_cleanup);
    if (!handle) return false;
    std::unique_ptr<curl_slist, decltype(&curl_slist_free_all)> headers(
        curl_slist_append(nullptr, "Content-Type: application/json"), curl_slist_free_all);
    if (!headers) return false;
    const std::string url = "http://127.0.0.1:" + std::to_string(port) + path;
    Progress progress{cancelled, deadline};
    auto* curl = handle.get();
    // Reject redirects and explicitly disable proxy environment settings.
    if (curl_easy_setopt(curl, CURLOPT_URL, url.c_str()) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_PROXY, "") != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_NOPROXY, "*") != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 0L) != CURLE_OK ||
        (get ? curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L) != CURLE_OK
             : (curl_easy_setopt(curl, CURLOPT_POST, 1L) != CURLE_OK ||
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.data()) != CURLE_OK ||
                curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(payload.size())) != CURLE_OK ||
                curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers.get()) != CURLE_OK)) ||
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, std::min(2000L, budget)) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, budget) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Write) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, CheckProgress) != CURLE_OK ||
        curl_easy_setopt(curl, CURLOPT_XFERINFODATA, &progress) != CURLE_OK) return false;
    const auto result = curl_easy_perform(curl);
    long status = 0;
    return result == CURLE_OK && curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status) == CURLE_OK &&
           status == 200 && !cancelled.load() && Clock::now() < deadline;
}
#endif

bool Post(int port, const std::string& path, const std::string& payload, Clock::time_point deadline,
          const std::atomic<bool>& cancelled, std::string& body) {
    return Http(false, port, path, payload, deadline, cancelled, body);
}

bool Get(int port, const std::string& path, Clock::time_point deadline,
         const std::atomic<bool>& cancelled, std::string& body) {
    return Http(true, port, path, std::string(), deadline, cancelled, body);
}

bool ParseModelList(const std::string& body, std::string& model) {
    if (body.empty() || body.size() > MaxBody) return false;
    Json::CharReaderBuilder builder;
    builder["collectComments"] = false;
    builder["allowComments"] = false;
    builder["strictRoot"] = true;
    builder["failIfExtra"] = true;
    builder["rejectDupKeys"] = true;
    builder["stackLimit"] = 32;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    Json::Value root;
    if (!reader->parse(body.data(), body.data() + body.size(), &root, nullptr) ||
        !root.isObject() || !root["data"].isArray() || root["data"].empty()) return false;
    for (const auto& item : root["data"]) {
        if (!item.isObject() || !item["id"].isString()) continue;
        const std::string id = item["id"].asString();
        if (id.empty() || id.size() > 128) continue;
        bool valid = true;
        for (unsigned char c : id)
            if (c < 32 || c == 127 || c == '"' || c == '\\' || c == '\n' || c == '\r') { valid = false; break; }
        if (!valid) continue;
        model = id;
        return true;
    }
    return false;
}

} // namespace

bool LocalCompletion(int port, const Request& request, Clock::time_point deadline,
                     const std::atomic<bool>& cancelled, std::string& content) {
    content.clear();
    if (port < 1024 || port > 65535 || request.prompt.empty() || request.prompt.size() > PromptLimit ||
        request.maxTokens < 1 || request.maxTokens > 60 || cancelled.load() || Clock::now() >= deadline)
        return false;
    // Detect the native llama.cpp model ID from GET /v1/models; fall back to the
    // safe local alias when the endpoint does not expose metadata.
    static std::mutex modelMutex;
    static std::string cachedModel;
    static int cachedPort = 0;
    static Clock::time_point cachedUntil{};
    std::string model = ModelAlias;
    {
        std::lock_guard<std::mutex> lock(modelMutex);
        if (cachedPort == port && Clock::now() < cachedUntil && !cachedModel.empty()) model = cachedModel;
    }
    if (model == ModelAlias) {
        std::string listing;
        if (Get(port, "/v1/models", std::min(deadline, Clock::now() + std::chrono::milliseconds(1200)), cancelled, listing)) {
            std::string id;
            if (ParseModelList(listing, id)) {
                model = id;
                std::lock_guard<std::mutex> lock(modelMutex);
                cachedModel = id;
                cachedPort = port;
                cachedUntil = Clock::now() + std::chrono::minutes(10);
            }
        }
    }
    std::string body;
    const auto timeoutCap = request.selectionOnly ? std::chrono::seconds(15) : std::chrono::seconds(25);
    if (!Post(port, "/v1/chat/completions", Payload(model, request),
              std::min(deadline, Clock::now() + timeoutCap), cancelled, body))
        return false;
    if (!Parse(body, request.maxTokens, content)) { content.clear(); return false; }
    return !cancelled.load() && Clock::now() < deadline;
}

bool LocalOllamaCompletion(int port, const std::string& model, const Request& request,
                           Clock::time_point deadline, const std::atomic<bool>& cancelled,
                           std::string& content) {
    content.clear();
    if (port < 1024 || port > 65535 || !ValidModelName(model) ||
        request.prompt.empty() || request.prompt.size() > PromptLimit ||
        request.maxTokens < 1 || (request.selectionOnly ? request.maxTokens > 4 : request.maxTokens > 60) ||
        cancelled.load() || Clock::now() >= deadline)
        return false;
    std::string body;
    const auto timeoutCap = request.selectionOnly ? std::chrono::seconds(15) : std::chrono::seconds(25);
    if (!Post(port, "/api/generate", OllamaPayload(model, request),
              std::min(deadline, Clock::now() + timeoutCap), cancelled, body))
        return false;
    if (!ParseOllama(body, request.selectionOnly, content)) { content.clear(); return false; }
    return !cancelled.load() && Clock::now() < deadline;
}

} // namespace ai
} // namespace parazit
#endif
