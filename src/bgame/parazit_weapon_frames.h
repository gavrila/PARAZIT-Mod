// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
#pragma once
#include <cstdint>
namespace parazit {
inline int weaponFrameIndex(std::int64_t elapsed, int frameLerp, int frames, int loops) {
    if (frameLerp <= 0 || frames <= 0 || elapsed <= 0) return 0;
    const auto index = elapsed / frameLerp;
    if (index < frames) return static_cast<int>(index);
    if (loops <= 0 || loops > frames) return frames - 1;
    return frames - loops + static_cast<int>((index - frames) % loops);
}
// Frame interval is never zero, even for broken or extreme FPS metadata.
inline int weaponFrameInterval(double fps) {
    if (!(fps >= 1.0 && fps <= 1000.0)) return 1000;
    const int interval = static_cast<int>(1000.0 / fps);
    return interval > 0 ? interval : 1;
}
}
