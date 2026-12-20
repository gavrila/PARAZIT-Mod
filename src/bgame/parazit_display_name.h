#pragma once

#include <string>

namespace parazit {

// Display only. Never use a colored name as an identity or log key.
inline std::string DisplayName(const char* source, std::size_t limit, std::size_t width = 0) {
    std::string result;
    std::size_t visible = 0;
    for (; *source && result.size() < limit; ++source) {
        const unsigned char ch = *source;
        if (ch == '^') {
            const unsigned char code = source[1];
            if (code > 32 && code < 127 && code != '^' && code != '"' &&
                code != '\\' && code != ';' && result.size() + 2 <= limit) {
                result += '^';
                result += *++source;
                continue;
            }
        }
        result += ch < 32 || ch == 127 || ch == '^' || ch == '"' ||
                  ch == '\\' || ch == ';' ? '_' : ch;
        ++visible;
    }
    if (visible < width) result.append(width - visible, ' ');
    return result;
}

} // namespace parazit
