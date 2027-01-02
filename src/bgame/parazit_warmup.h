// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
#pragma once
#include <climits>
#include <cstdint>
namespace parazit { namespace warmup {
inline int add(int now, std::int64_t delta) {
    const std::int64_t end = static_cast<std::int64_t>(now) + delta;
    return end > INT_MAX ? INT_MAX : static_cast<int>(end);
}
inline int deadline(int now, int seconds) {
    return add(now, 1000LL * (seconds < 10 ? 10 : seconds));
}
inline int retry(int now) { return add(now, 1000); }
inline bool due(int now, int end, int next) {
    return end > 0 && now >= end && now >= next && now < INT_MAX;
}
} }
