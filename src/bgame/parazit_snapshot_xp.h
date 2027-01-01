// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
#pragma once
#include <cstdint>
namespace parazit { namespace snapshotxp {
constexpr int format = 0x505A;
inline int highWord(int value) {
    return static_cast<int>((static_cast<std::int64_t>(value) -
        (static_cast<std::uint32_t>(value) & 0xffffu)) / 65536);
}
inline int decode(int low, int high, int marker) {
    if (marker != format) return low < -535 ? (low & 0xffff) : low;
    const unsigned word = static_cast<unsigned>(high) & 0xffffu;
    const int signedHigh = static_cast<int>(word & 0x7fffu) - static_cast<int>(word & 0x8000u);
    return signedHigh * 65536 + (low & 0xffff);
}
} }
