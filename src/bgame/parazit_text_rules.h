#ifndef BGAME_PARAZIT_TEXT_RULES_H
#define BGAME_PARAZIT_TEXT_RULES_H

// Display-safe player text shared by game and cgame.
//
// ET player names may contain colour escapes (^ followed by a colour
// character). Console/menu renderers understand them, but names also reach
// command strings and logs. Keep complete escapes for display, drop a dangling
// caret, replace control/command metacharacters, and bound the number of
// visible characters.

#include <cstddef>
#include <string>

namespace parazit {

inline std::string DisplayName(const std::string& source, std::size_t maxVisible = 36) {
    std::string result;
    std::size_t visible = 0;
    for (std::size_t i = 0; i < source.size() && visible < maxVisible; ++i) {
        const unsigned char c = static_cast<unsigned char>(source[i]);
        if (c == '^') {
            // Preserve a complete colour escape; never emit a trailing caret.
            if (i + 1 < source.size() && source[i + 1] != '^') {
                result += '^';
                result += source[++i];
            }
            continue;
        }
        result += (c < 32 || c == 127 || c == '"' || c == '\\' || c == ';')
                      ? ' ' : static_cast<char>(c);
        ++visible;
    }
    return result;
}

} // namespace parazit

#endif // BGAME_PARAZIT_TEXT_RULES_H
