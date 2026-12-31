#ifndef PARAZIT_BRIEFING_LAYOUT_H
#define PARAZIT_BRIEFING_LAYOUT_H

// Virtual pixels; use a fixed-height 480 design and adapt to the actual
// horizontal canvas (4:3, 16:9, ultrawide), not a stretched 640-wide screenshot.
namespace parazit_briefing {
struct Layout {
    float x, width, leftWidth, rightX, rightWidth;
};
inline Layout Fit(float screenWidth) {
    const float w = screenWidth > 1000.f ? 1000.f : screenWidth;
    const float x = (screenWidth - w) * .5f;
    const float right = w < 640.f ? w * .42f : (w * .38f > 365.f ? 365.f : w * .38f);
    return {x, w, w - right, x + w - right, right};
}
inline float Progress(int used, int expected) {
    if (expected <= 0 || used <= 0) return 0.f;
    if (used >= expected) return 1.f;
    return used / static_cast<float>(expected);
}
inline bool SafeMap(const char *name) {
    if (!name || !*name) return false;
    int n = 0;
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(name); *p; ++p) {
        if (++n >= 64 || (*p == '.' && p[1] == '.') ||
            !((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
              (*p >= '0' && *p <= '9') || *p == '_' || *p == '-' || *p == '.')) return false;
    }
    return true;
}
inline bool CampaignSlot(int slot, int count, int max) {
    return count > 0 && count <= max && slot >= 0 && slot < count;
}
}
#endif
