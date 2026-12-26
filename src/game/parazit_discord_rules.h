// PARAZIT-Mod 3.7.0 Discord webhook rules. Header-only for unit testing.
#ifndef GAME_PARAZIT_DISCORD_RULES_H
#define GAME_PARAZIT_DISCORD_RULES_H

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>

namespace parazit {
namespace discord {

enum EventBits {
    EventKill = 1 << 0,
    EventJoin = 1 << 1,
    EventLeave = 1 << 2,
    EventMatchStart = 1 << 3,
    EventMatchEnd = 1 << 4,
    EventChat = 1 << 5,
    EventAudit = 1 << 6,
    EventAll = (1 << 7) - 1
};

inline bool EventEnabled(int mask, int bit) {
    return bit > 0 && (mask & bit) != 0;
}

// Truncates to at most maxBytes without leaving a partial UTF-8 sequence.
inline std::string TruncateUtf8(const std::string& input, size_t maxBytes) {
    if (input.size() <= maxBytes) return input;
    size_t length = maxBytes;
    while (length > 0 && (static_cast<unsigned char>(input[length]) & 0xC0) == 0x80) --length;
    return input.substr(0, length);
}

inline std::string JsonEscape(const std::string& input, size_t maxBytes = 1800) {
    std::string out;
    out.reserve((std::min)(maxBytes, input.size()) + 16);
    const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < input.size() && out.size() < maxBytes;) {
        const unsigned char c = static_cast<unsigned char>(input[i]);
        if (c < 0x80) {
            std::string piece;
            switch (c) {
                case '"': piece = "\\\""; break;
                case '\\': piece = "\\\\"; break;
                case '\n': piece = "\\n"; break;
                case '\r': piece = "\\r"; break;
                case '\t': piece = "\\t"; break;
                default:
                    if (c < 0x20 || c == 0x7f) {
                        piece = "\\u00";
                        piece.push_back(hex[c >> 4]);
                        piece.push_back(hex[c & 15]);
                    } else {
                        piece.push_back(static_cast<char>(c));
                    }
                    break;
            }
            if (out.size() + piece.size() > maxBytes) break;
            out += piece;
            ++i;
            continue;
        }
        size_t sequence = 0;
        if ((c & 0xE0) == 0xC0) sequence = 2;
        else if ((c & 0xF0) == 0xE0) sequence = 3;
        else if ((c & 0xF8) == 0xF0) sequence = 4;
        bool valid = sequence > 0 && i + sequence <= input.size();
        for (size_t j = 1; valid && j < sequence; ++j) {
            if ((static_cast<unsigned char>(input[i + j]) & 0xC0) != 0x80) valid = false;
        }
        if (valid) {
            if (out.size() + sequence > maxBytes) break;
            out.append(input, i, sequence);
            i += sequence;
        } else {
            const std::string replacement = "\\ufffd";
            if (out.size() + replacement.size() > maxBytes) break;
            out += replacement;
            ++i;
        }
    }
    return out;
}

// libcurl global initialization returns 0 (CURLE_OK) on success.
inline bool CurlGlobalInitOk(int result) { return result == 0; }
inline std::string CurlGlobalInitFailureDiagnostic(int result) {
    return "libcurl initialization failed (code " + std::to_string(result) + ")";
}

inline std::string BuildPayload(const std::string& content, const std::string& username = "PARAZIT-Mod",
                                const std::string& threadName = std::string()) {
    std::string payload = "{\"username\":\"" + JsonEscape(username, 80) + "\",\"content\":\"" +
           JsonEscape(content) + "\",\"allowed_mentions\":{\"parse\":[]}";
    if (!threadName.empty()) {
        // Forum-channel webhooks require thread_name (creates a forum post) or
        // thread_id. Configurable so normal text-channel webhooks stay unchanged.
        payload += ",\"thread_name\":\"" + JsonEscape(threadName, 100) + "\"";
    }
    payload += "}";
    return payload;
}

inline bool HostIsLocal(const std::string& host) {
    return host == "localhost" || host == "127.0.0.1" || host == "[::1]" || host == "::1";
}

// Webhooks must use HTTPS on Discord domains. Plain HTTP is accepted only for
// explicit loopback mock endpoints used by local tests.
inline bool ValidWebhookUrl(const std::string& url, size_t* hostStart = nullptr, size_t* hostLength = nullptr) {
    if (url.size() < 16 || url.size() > 512) return false;
    bool https = false;
    size_t pos = 0;
    if (url.compare(0, 8, "https://") == 0) { https = true; pos = 8; }
    else if (url.compare(0, 7, "http://") == 0) { pos = 7; }
    else return false;
    for (unsigned char c : url) if (c <= 0x20 || c == 0x7f) return false;
    const size_t slash = url.find('/', pos);
    const size_t end = slash == std::string::npos ? url.size() : slash;
    if (end <= pos) return false;
    std::string host = url.substr(pos, end - pos);
    std::string lower;
    lower.reserve(host.size());
    for (unsigned char c : host) lower.push_back(static_cast<char>(std::tolower(c)));
    std::string hostOnly = lower;
    if (!lower.empty() && lower[0] == '[') {
        const size_t close = lower.find(']');
        if (close == std::string::npos) return false;
        if (close + 1 < lower.size()) {
            if (lower[close + 1] != ':') return false;
            const std::string port = lower.substr(close + 2);
            if (port.empty() || port.size() > 5 || port.find_first_not_of("0123456789") != std::string::npos) return false;
        }
        hostOnly = lower.substr(0, close + 1);
    } else {
        const size_t colon = lower.rfind(':');
        if (colon != std::string::npos) {
            const std::string port = lower.substr(colon + 1);
            if (port.empty() || port.size() > 5 || port.find_first_not_of("0123456789") != std::string::npos) return false;
            hostOnly = lower.substr(0, colon);
        }
    }
    const bool local = HostIsLocal(hostOnly);
    if (!https && !local) return false;
    if (https) {
        const bool discord = hostOnly == "discord.com" || hostOnly == "discordapp.com" ||
            hostOnly == "www.discord.com" || hostOnly == "canary.discord.com" ||
            hostOnly == "ptb.discord.com";
        if (!discord && !local) return false;
        if (local) return true;
        if (url.find("/api/webhooks/", end) == std::string::npos) return false;
    } else if (!local) {
        return false;
    }
    if (slash == std::string::npos) return false;
    if (hostStart) *hostStart = pos;
    if (hostLength) *hostLength = end - pos;
    return true;
}

inline int BackoffMs(int attempt, int baseMs = 500, int maxMs = 30000) {
    baseMs = (std::max)(50, baseMs);
    maxMs = (std::max)(baseMs, maxMs);
    int delay = baseMs;
    for (int i = 0; i < attempt && i < 16 && delay < maxMs; ++i) {
        if (delay > maxMs / 2) { delay = maxMs; break; }
        delay *= 2;
    }
    return (std::min)(delay, maxMs);
}

inline bool ShouldRetry(int httpStatus) {
    return httpStatus == 0 || httpStatus == 429 || httpStatus >= 500;
}

// Parses numeric Retry-After seconds (fractions allowed), clamped to 0-60s.
inline int RetryAfterMs(const std::string& value) {
    if (value.empty() || value.size() > 32) return 0;
    double seconds = 0.0;
    bool dot = false, digits = false;
    double fraction = 0.1;
    for (unsigned char c : value) {
        if (c == ' ' || c == '\t') continue;
        if (c >= '0' && c <= '9') {
            digits = true;
            if (!dot) seconds = seconds * 10.0 + (c - '0');
            else { seconds += (c - '0') * fraction; fraction *= 0.1; }
        } else if (c == '.' && !dot) {
            dot = true;
        } else {
            return 0;
        }
    }
    if (!digits) return 0;
    if (seconds < 0) return 0;
    if (seconds > 60.0) seconds = 60.0;
    return static_cast<int>(seconds * 1000.0 + 0.5);
}

inline int64_t NextSendTime(int64_t lastSendMs, int64_t nowMs, int minimumIntervalMs) {
    if (lastSendMs <= 0) return 0;
    const int64_t earliest = lastSendMs + (std::max)(0, minimumIntervalMs);
    return earliest > nowMs ? earliest : 0;
}

inline bool IsZeroWidthOrControl(unsigned char c) {
    return c < 0x20 || c == 0x7f;
}

} // namespace discord
} // namespace parazit

#endif // GAME_PARAZIT_DISCORD_RULES_H

