#ifndef PARAZIT_REPORT_RULES_H
#define PARAZIT_REPORT_RULES_H
#include <cstdint>
#include <string>

namespace parazit {
constexpr int ReportCategories = 5;
constexpr int ReportDescriptionMax = 120;
inline const char* ReportCategory(int category) {
    switch (category) {
    case 1: return "Suspected cheating";
    case 2: return "Harassment";
    case 3: return "Griefing";
    case 4: return "Abusive name";
    case 5: return "Other";
    default: return nullptr;
    }
}
inline const char* ReportStatus(int status) {
    switch (status) {
    case 0: return "Open";
    case 1: return "Reviewing";
    case 2: return "Resolved";
    case 3: return "Dismissed";
    default: return nullptr;
    }
}
inline bool ReportNumber(const char* s, int64_t limit, int64_t& value) {
    if (!s || !*s || limit < 0) return false;
    int64_t n = 0;
    for (; *s; ++s) {
        if (*s < '0' || *s > '9') return false;
        int digit = *s - '0';
        if (digit > limit || n > (limit - digit) / 10) return false;
        n = n * 10 + digit;
    }
    value = n;
    return true;
}
// Use plain ASCII for reliable command/UI/log presentation. Never interpolate
// untrusted quotes, command separators or color escapes.
inline std::string ReportClean(const char* input, size_t maxBytes) {
    std::string out;
    if (!input) return out;
    for (; *input && out.size() < maxBytes; ++input) {
        unsigned char c = static_cast<unsigned char>(*input);
        if (c == '^' && input[1]) { ++input; continue; }
        if (c < 32 || c > 126 || c == '"' || c == '\\' || c == ';' || c == '^') c = ' ';
        out += static_cast<char>(c);
    }
    const auto first = out.find_first_not_of(' ');
    if (first == std::string::npos) return {};
    return out.substr(first, out.find_last_not_of(' ') - first + 1);
}
inline uint32_t ReportNameHash(const char* name) {
    uint32_t hash = 2166136261u;
    if (name) for (; *name; ++name) { hash ^= static_cast<unsigned char>(*name); hash *= 16777619u; }
    return hash;
}
}
#endif
