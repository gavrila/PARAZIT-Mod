// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
#pragma once
#include <cstdlib>
#include <cstring>
namespace parazit { namespace downloadboost {
inline int parseFPS(const char* s) {
    if (!s || !*s) return -1;
    int value = 0;
    for (; *s; ++s) {
        if (*s < '0' || *s > '9' || value > 10000) return -1;
        value = value * 10 + (*s - '0');
    }
    return value;
}
inline int target(int mode, int cap) {
    const int requested = mode == 1 ? 250 : mode == 2 ? 500 : 0;
    if (cap < 0 || cap > 500) return 0;
    return requested < cap ? requested : cap;
}
inline bool shouldRaise(int original, int requested) {
    return original > 0 && original < requested && requested <= 500;
}
inline bool validRecovery(int applied, int original) {
    return shouldRaise(original, applied);
}
} }
