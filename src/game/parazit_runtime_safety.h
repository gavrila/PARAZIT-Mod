// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace parazit::runtime {
constexpr bool validIndex(std::intptr_t index, int limit) {
    return index >= 0 && index < limit;
}

constexpr bool validClient(std::intptr_t index, int activeSlots, int capacity) {
    return validIndex(index, capacity) && validIndex(index, activeSlots);
}

// The engine drops server commands over 1022 bytes. Reserve seven bytes
// for the chat command prefix, opening quote and closing quote.
constexpr std::size_t greetingLimit = 1022u - 7u;

inline std::string greeting(std::string_view format, std::string_view player,
                            std::string_view level) {
    std::string out;
    out.reserve(greetingLimit);
    const auto append = [&](std::string_view value) {
        for (char c : value) {
            if (out.size() == greetingLimit) break;
            const auto byte = static_cast<unsigned char>(c);
            if (c == '"') c = '\'';
            else if (byte < 32u || byte == 127u) c = ' ';
            out.push_back(c);
        }
    };
    while (!format.empty() && out.size() < greetingLimit) {
        if (format.substr(0, 8) == "[player]") {
            append(player);
            format.remove_prefix(8);
        } else if (format.substr(0, 7) == "[level]") {
            append(level);
            format.remove_prefix(7);
        } else {
            append(format.substr(0, 1));
            format.remove_prefix(1);
        }
    }
    return out;
}
} // namespace parazit::runtime
