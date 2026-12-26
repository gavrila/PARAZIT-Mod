#pragma once

#include <cstdlib>
#include <cerrno>
#include <initializer_list>

namespace parazit {
enum HudCategory { HudKillFeed, HudObjective, HudCenterPrint, HudGameNotification,
                   HudChat, HudAnnouncement, HudPersonalKill, HudCategoryCount };
struct HudLayout {
    int position = 0, x = 50, y = 50, scale = 100, opacity = 100;
    int duration = 0, maxLines = 0, spacing = 0, alignment = 0, enabled = 1;
    bool custom() const { return position != 0; }
};
struct HudPolicy { int mode = 0; HudLayout layouts[HudCategoryCount]; };
constexpr int HudClamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
inline HudLayout NormalizeHudLayout(HudLayout v) {
    v.position = HudClamp(v.position, 0, 10);
    v.x = HudClamp(v.x, 0, 100); v.y = HudClamp(v.y, 0, 100);
    v.scale = HudClamp(v.scale, 25, 200); v.opacity = HudClamp(v.opacity, 0, 100);
    v.duration = HudClamp(v.duration, 0, 15000); v.maxLines = HudClamp(v.maxLines, 0, 20);
    v.spacing = HudClamp(v.spacing, 0, 48); v.alignment = HudClamp(v.alignment, 0, 3);
    v.enabled = v.enabled != 0;
    return v;
}
inline bool ReadHudInt(const char*& p, int& value) {
    while (*p == ' ') ++p;
    if (!*p) return false;
    char* end = nullptr; errno = 0;
    const long n = std::strtol(p, &end, 10);
    if (end == p || errno == ERANGE || n < -1000000 || n > 1000000 ||
        (*end && *end != ' ')) return false;
    p = end; value = static_cast<int>(n); return true;
}
inline bool ReadHudLayout(const char*& p, HudLayout& v) {
    HudLayout tmp;
    for (int* field : {&tmp.position, &tmp.x, &tmp.y, &tmp.scale, &tmp.opacity,
                       &tmp.duration, &tmp.maxLines, &tmp.spacing, &tmp.alignment,
                       &tmp.enabled}) {
        if (!ReadHudInt(p, *field)) return false;
    }
    v = NormalizeHudLayout(tmp); return true;
}
inline bool HudAtEnd(const char* p) { while (*p == ' ') ++p; return !*p; }
inline bool ParseHudLayout(const char* p, HudLayout& v) {
    HudLayout tmp;
    if (!p || !ReadHudLayout(p, tmp) || !HudAtEnd(p)) return false;
    v = tmp; return true;
}
inline HudPolicy ParseHudPolicy(const char* p) {
    HudPolicy policy;
    if (!p || !ReadHudInt(p, policy.mode) || policy.mode < 0 || policy.mode > 2)
        return {};
    for (auto& layout : policy.layouts) if (!ReadHudLayout(p, layout)) return {};
    return HudAtEnd(p) ? policy : HudPolicy{};
}
struct HudPoint { float x, y; };
inline HudPoint HudRow(const HudLayout& v, float screenWidth, float width,
                       float height, float rowHeight, int row, int count) {
    const float pad = 8.f;
    const int col = v.position == 10 ? 1 : (v.position - 1) % 3;
    const int band = v.position == 10 ? 1 : (v.position - 1) / 3;
    const float anchorX = v.position == 10 ? screenWidth * v.x / 100.f :
        col == 0 ? pad : col == 1 ? screenWidth * .5f : screenWidth - pad;
    const float blockHeight = height + (count > 0 ? count - 1 : 0) * rowHeight;
    const float anchorY = v.position == 10 ? 480.f * v.y / 100.f :
        band == 0 ? pad : band == 1 ? 240.f : 480.f - pad;
    const int align = v.alignment ? v.alignment : col + 1;
    float x = anchorX - (align == 1 ? 0.f : align == 2 ? width * .5f : width);
    float y = anchorY - (band == 0 ? 0.f : band == 1 ? blockHeight * .5f : blockHeight);
    const float maxX = screenWidth - pad - width;
    const float maxY = 480.f - pad - blockHeight;
    x = x < pad ? pad : x > maxX ? (maxX > pad ? maxX : pad) : x;
    y = y < pad ? pad : y > maxY ? (maxY > pad ? maxY : pad) : y;
    return {x, y + row * rowHeight};
}
} // namespace parazit
