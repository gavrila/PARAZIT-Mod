#ifndef GAME_PRZAC_MD5_RULES_H
#define GAME_PRZAC_MD5_RULES_H

#include <map>
#include <string>
#include <vector>

namespace przac {
namespace md5rules {

static const size_t MAX_FILE_BYTES = 1024 * 1024;
static const size_t MAX_RULES = 8192;
static const size_t MAX_MODULE_NAME = 127;

inline int hexValue(unsigned char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

inline bool normalizeHash(const std::string& source, size_t length, std::string& result) {
    if (source.size() != length) return false;
    result.clear();
    for (unsigned char c : source) {
        const int value = hexValue(c);
        if (value < 0) return false;
        result += "0123456789abcdef"[value];
    }
    return true;
}

inline std::string trim(const std::string& source) {
    const size_t first = source.find_first_not_of(" \t\r");
    if (first == std::string::npos) return "";
    return source.substr(first, source.find_last_not_of(" \t\r") - first + 1);
}

// Reports carry only a basename. Reject controls and path components before
// logging; replace command/color metacharacters only in human-readable output.
inline bool validBasename(const std::string& name) {
    if (name.empty() || name.size() > MAX_MODULE_NAME || name == "." || name == "..") return false;
    for (unsigned char c : name) if (c < 32 || c == 127 || c == '/' || c == '\\' || c == ':') return false;
    return true;
}

inline std::string safeText(const std::string& source, size_t limit = 255) {
    std::string result;
    for (unsigned char c : source) {
        if (result.size() == limit) break;
        result += c < 32 || c == 127 || c == '"' || c == '\\' || c == ';' || c == '^' ? '_' : c;
    }
    return result;
}

inline bool decodeHexBytes(const std::string& encoded, std::string& bytes, size_t maxBytes) {
    if (encoded.empty() || encoded.size() % 2 || encoded.size() > maxBytes * 2) return false;
    bytes.clear();
    bytes.reserve(encoded.size() / 2);
    for (size_t i = 0; i < encoded.size(); i += 2) {
        const int hi = hexValue(encoded[i]), lo = hexValue(encoded[i + 1]);
        if (hi < 0 || lo < 0) return false;
        bytes += static_cast<char>((hi << 4) | lo);
    }
    return true;
}

inline bool decodeBasename(const std::string& encoded, std::string& name) {
    if (!decodeHexBytes(encoded, name, MAX_MODULE_NAME)) return false;
    return validBasename(name);
}

typedef std::map<std::string, std::string> Rules;

inline char lowerChar(char c) {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

// Case-insensitive module-name matching for cheat signatures. A pattern
// without '*' must equal the WHOLE basename: the previous substring matching
// permanently banned Avast/AVG/Norton users because the legitimate security
// module "aswhook.dll" contains the cheat name "hook.dll". '*' matches any
// run of characters, so legacy globs such as "cheatengine*" or "*hook.dll"
// remain expressible.
inline bool matchModulePattern(const std::string& name, const std::string& pattern) {
    if (pattern.empty()) return false;
    size_t n = 0, p = 0, star = std::string::npos, retry = 0;
    while (n < name.size()) {
        if (p < pattern.size() && pattern[p] != '*' && lowerChar(pattern[p]) == lowerChar(name[n])) {
            ++n; ++p;
        } else if (p < pattern.size() && pattern[p] == '*') {
            star = p++; retry = n;
        } else if (star != std::string::npos) {
            p = star + 1; n = ++retry;
        } else {
            return false;
        }
    }
    while (p < pattern.size() && pattern[p] == '*') ++p;
    return p == pattern.size();
}

// Well-known security-software modules injected into user processes. They are
// not game cheats, so name-based signatures must never fire on them. The MD5
// denylist still applies to these files, and servers can extend the set with
// "allow" rules in the cheat database.
inline bool trustedModuleBasename(const std::string& name) {
    // Avast/AVG/Norton 360 hook DLLs (32-bit and 64-bit variants).
    return matchModulePattern(name, "aswhook.dll") || matchModulePattern(name, "aswhookx.dll");
}

inline bool equalsIgnoreCase(const std::string& left, const std::string& right) {
    if (left.size() != right.size()) return false;
    for (size_t i = 0; i < left.size(); ++i) {
        if (lowerChar(left[i]) != lowerChar(right[i])) return false;
    }
    return true;
}

inline bool containsIgnoreCase(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) return true;
    if (needle.size() > haystack.size()) return false;
    for (size_t i = 0; i + needle.size() <= haystack.size(); ++i) {
        bool equal = true;
        for (size_t j = 0; j < needle.size(); ++j) {
            if (lowerChar(haystack[i + j]) != lowerChar(needle[j])) {
                equal = false;
                break;
            }
        }
        if (equal) return true;
    }
    return false;
}

// Preserve the existing server matching semantics in one testable place:
// type substring (dll accepts .dll/.so, exe accepts .exe, process is any),
// whole-basename wildcard pattern and SHA-1 digest (SHA-256 can be passed by
// future signature databases with a 64-character checksum).
inline bool matchesModuleSignature(const std::string& moduleName,
                                   const std::string& digest,
                                   const std::string& type,
                                   const std::string& namePattern,
                                   const std::string& checksum) {
    bool typeMatch = false;
    if (equalsIgnoreCase(type, "dll")) {
        typeMatch = containsIgnoreCase(moduleName, ".dll") ||
                    containsIgnoreCase(moduleName, ".so");
    } else if (equalsIgnoreCase(type, "exe")) {
        typeMatch = containsIgnoreCase(moduleName, ".exe");
    } else if (equalsIgnoreCase(type, "process")) {
        typeMatch = true;
    }
    if (!typeMatch) return false;
    if (namePattern != "*" && !matchModulePattern(moduleName, namePattern)) return false;
    return checksum == "*" || equalsIgnoreCase(digest, checksum);
}

// Explicit "allow" rules win over enforcement rules regardless of file order.
// The caller has already checked content denylists (MD5); client-reported
// Authenticode trust must never bypass either check.
template <typename Rule, typename MatchFn>
inline const Rule* FindMatchingModuleRule(const std::vector<Rule>& rules,
                                          MatchFn matches,
                                          bool& allowed) {
    for (const auto& rule : rules) {
        if (equalsIgnoreCase(rule.action, "allow") && matches(rule)) {
            allowed = true;
            return &rule;
        }
    }
    for (const auto& rule : rules) {
        if (!equalsIgnoreCase(rule.action, "allow") && matches(rule)) {
            allowed = false;
            return &rule;
        }
    }
    return nullptr;
}

// Windows Authenticode module trust tokens are bounded strings carried by the
// optional digest report. Legacy clients omit them entirely.
enum class TrustState : unsigned char {
    Unavailable = 0,
    Unsigned = 1,
    Invalid = 2,
    Verified = 3
};

// Signature trust is advisory; unsigned/unavailable modules are normal on
// many supported clients. Invalid signatures merit review, not a cheat verdict.
inline bool shouldLogModuleTrust(TrustState state) {
    return state == TrustState::Invalid;
}

inline const char* trustStateToken(TrustState state) {
    switch (state) {
        case TrustState::Unsigned: return "unsigned";
        case TrustState::Invalid: return "invalid";
        case TrustState::Verified: return "verified";
        case TrustState::Unavailable:
        default: return "unavailable";
    }
}

inline bool parseTrustState(const std::string& token, TrustState& state) {
    if (equalsIgnoreCase(token, "unavailable")) { state = TrustState::Unavailable; return true; }
    if (equalsIgnoreCase(token, "unsigned")) { state = TrustState::Unsigned; return true; }
    if (equalsIgnoreCase(token, "invalid")) { state = TrustState::Invalid; return true; }
    if (equalsIgnoreCase(token, "verified")) { state = TrustState::Verified; return true; }
    return false;
}

inline std::string sanitizePublisher(const std::string& source, size_t limit = 127) {
    std::string result;
    for (unsigned char c : source) {
        if (result.size() == limit) break;
        if (c < 32 || c == 127 || c == '"' || c == '\\' || c == ';' || c == '^') {
            result.push_back(' ');
        } else {
            result.push_back(static_cast<char>(c));
        }
    }
    while (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}

inline std::string formatModuleTrustDiagnostic(const std::string& moduleName,
                                                TrustState state,
                                                const std::string& publisher,
                                                size_t limit = 255) {
    std::string line = "Authenticode " + std::string(trustStateToken(state)) +
                       " module " + safeText(moduleName, 127);
    if (state == TrustState::Verified && !publisher.empty()) {
        line += " publisher " + sanitizePublisher(publisher, 96);
    }
    if (line.size() > limit) line.resize(limit);
    return line;
}

// Parse transactionally: callers retain their active list on any failure.
inline bool parse(const std::string& contents, Rules& result, size_t& errorLine, std::string& error) {
    Rules parsed;
    errorLine = 0;
    if (contents.size() > MAX_FILE_BYTES) { error = "file exceeds 1 MiB"; return false; }
    size_t at = contents.compare(0, 3, "\xef\xbb\xbf") == 0 ? 3 : 0;
    size_t lineNumber = 0;
    while (at < contents.size()) {
        ++lineNumber;
        const size_t end = contents.find('\n', at);
        std::string line = contents.substr(at, end == std::string::npos ? end : end - at);
        at = end == std::string::npos ? contents.size() : end + 1;
        errorLine = lineNumber;
        if (line.size() > 512) { error = "line exceeds 512 bytes"; return false; }
        for (unsigned char c : line) {
            if ((c < 32 && c != '\r' && c != '\t') || c == 127) {
                error = "invalid control character or incomplete read"; return false;
            }
        }
        const size_t hashComment = line.find('#'), slashComment = line.find("//");
        const size_t comment = hashComment < slashComment ? hashComment : slashComment;
        if (comment != std::string::npos) line.resize(comment);
        line = trim(line);
        if (line.empty()) continue;
        const size_t space = line.find_first_of(" \t\r");
        std::string digest;
        if (!normalizeHash(line.substr(0, space), 32, digest)) {
            error = "expected a 32-digit hexadecimal MD5 followed by an optional label";
            return false;
        }
        const std::string label = space == std::string::npos ? "" : trim(line.substr(space));
        if (label.size() > 127) { error = "label exceeds 127 bytes"; return false; }
        parsed.insert(std::make_pair(digest, safeText(label, 127)));
        if (parsed.size() > MAX_RULES) { error = "more than 8192 distinct hashes"; return false; }
    }
    result.swap(parsed);
    errorLine = 0;
    error.clear();
    return true;
}

} // namespace md5rules
} // namespace przac
#endif
