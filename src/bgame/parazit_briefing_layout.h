// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
#ifndef PARAZIT_BRIEFING_LAYOUT_H
#define PARAZIT_BRIEFING_LAYOUT_H

#include <cstring>
#include <cstdio>

// Virtual pixels; use a fixed-height 480 design and adapt to the actual
// horizontal canvas (4:3, 16:9, ultrawide), not a stretched 640-wide screenshot.
namespace parazit_briefing {
struct Layout {
    float x, width, leftWidth, rightX, rightWidth;
};
inline Layout Fit(float screenWidth) {
    const float w = screenWidth > 1000.f ? 1000.f : screenWidth;
    const float x = (screenWidth - w) * .5f;
    const float right = w * .35f;
    return {x, w, w - right, x + w - right, right};
}
// All positions are inside the original dossier art, shared by UI and cgame.
inline float PhotoX(const Layout &b) { return b.x + b.width * .052f; }
inline float PhotoW(const Layout &b) { return b.width * .555f; }
constexpr float PhotoY=150.f, PhotoH=286.f;
inline float PaperX(const Layout &b) { return b.x + b.width * .678f; }
inline float PaperW(const Layout &b) { return b.width * .278f; }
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
// Use a namespace that cannot collide with stock map TGA or shader names.
inline void LowerMap(const char *name, char (&lower)[64]) {
    lower[0]=0;
    if (!SafeMap(name)) return;
    size_t i=0;
    for (;name[i];++i) lower[i]=(name[i]>='A'&&name[i]<='Z')?char(name[i]+'a'-'A'):name[i];
    lower[i]=0;
}
template<class Register>
inline int RegisterPreview(const char *name, Register reg, bool *modern=nullptr) {
    if (modern) *modern=false;
    if (!SafeMap(name)) return 0;
    char lower[64], path[128]; LowerMap(name,lower);
    std::snprintf(path,sizeof(path),"gfx/parazit/levelshots/%s.jpg",lower);
    int image=reg(path);
    if (image) { if (modern) *modern=true; return image; }
    std::snprintf(path,sizeof(path),"levelshots/%s.jpg",name);
    image=reg(path);
    if (image) return image;
    std::snprintf(path,sizeof(path),"levelshots/%s.tga",name);
    image=reg(path);
    if (image) return image;
    std::snprintf(path,sizeof(path),"levelshots/%s",name);
    image=reg(path);
    if (image || !std::strcmp(lower,name)) return image;
    std::snprintf(path,sizeof(path),"levelshots/%s.jpg",lower);
    image=reg(path);
    if (image) return image;
    std::snprintf(path,sizeof(path),"levelshots/%s.tga",lower);
    image=reg(path);
    if (image) return image;
    std::snprintf(path,sizeof(path),"levelshots/%s",lower);
    return reg(path);
}
template<class Register>
inline int RegisterUnknownPreview(Register reg) {
    return reg("gfx/parazit/briefing/unknownmap.jpg");
}
// Flatten ET colour controls, line separators and repeated whitespace before
// wrapping. Keep the original data untouched and avoid losing word boundaries.
inline void CleanText(char *text) {
    if (!text) return;
    char *out=text;
    bool space=true;
    for (const unsigned char *p=reinterpret_cast<const unsigned char *>(text); *p; ++p) {
        if (*p=='^') { if(p[1]) ++p; continue; }
        if (*p=='\\' && (p[1]=='n'||p[1]=='r'||p[1]=='t')) { ++p; if(!space) *out++=' '; space=true; continue; }
        if (*p=='*'||*p<=32||*p>=127) { if(!space) *out++=' '; space=true; continue; }
        *out++=char(*p); space=false;
    }
    if (out>text && out[-1]==' ') --out;
    *out=0;
}
inline bool CampaignSlot(int slot, int count, int max) {
    return count > 0 && count <= max && slot >= 0 && slot < count;
}
}
#endif
