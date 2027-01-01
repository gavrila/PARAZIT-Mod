// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod: bounded rotation of the existing multilingual catalog.
#pragma once
#include <cstddef>
#include <limits>
#include <string>

namespace parazit { namespace ai420 {
constexpr std::size_t Unseen = (std::numeric_limits<std::size_t>::max)();

template<class History>
std::size_t RecentAge(const History& history, const std::string& text) {
    std::size_t age = 0;
    for (auto it = history.rbegin(); it != history.rend(); ++it, ++age)
        if (*it == text) return age;
    return Unseen;
}

// Select an unseen variant first; if every variant is in the history,
// deliberately use the least recent. Never stall a small catalog forever.
template<class Age>
unsigned LeastRecentVariant(unsigned count, Age age) {
    unsigned best = 0;
    std::size_t oldest = 0;
    for (unsigned i = 0; i < count; ++i) {
        const auto candidate = age(i);
        if (candidate == Unseen) return i;
        if (candidate > oldest) { oldest = candidate; best = i; }
    }
    return best;
}
}}
