// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
// Temporary editor fields; the seven archived gameplay CVARs are written only on Apply.
#include <bgame/parazit_hud_message_rules.h>
namespace {
constexpr const char* hudEditTargets[] = {
    "cg_hudKillFeedLayout", "cg_hudObjectiveLayout", "cg_hudCenterPrintLayout",
    "cg_hudGameNotificationLayout", "cg_hudChatLayout", "cg_hudAnnouncementLayout",
    "cg_hudPersonalKillLayout"
};
constexpr const char* hudEditNames[] = {
    "Kill feed", "Objectives", "Center print", "Game notifications",
    "Chat", "Announcements", "Personal kill"
};
struct HudEditField { const char* name; int parazit::HudLayout::* member; };
constexpr HudEditField hudEditFields[] = {
    {"ui_przHudPosition", &parazit::HudLayout::position},
    {"ui_przHudX", &parazit::HudLayout::x}, {"ui_przHudY", &parazit::HudLayout::y},
    {"ui_przHudScale", &parazit::HudLayout::scale}, {"ui_przHudOpacity", &parazit::HudLayout::opacity},
    {"ui_przHudDuration", &parazit::HudLayout::duration}, {"ui_przHudLines", &parazit::HudLayout::maxLines},
    {"ui_przHudSpacing", &parazit::HudLayout::spacing}, {"ui_przHudAlign", &parazit::HudLayout::alignment},
    {"ui_przHudEnabled", &parazit::HudLayout::enabled}
};
int hudEditCategory = 0;
parazit::HudLayout UI_ReadHudDraft() {
    parazit::HudLayout out;
    for (const auto& field : hudEditFields) {
        char value[64] = {};
        trap_Cvar_VariableStringBuffer(field.name, value, sizeof(value));
        char* end = nullptr;
        const long n = strtol(value, &end, 10);
        if (end != value && n >= -1000000 && n <= 1000000)
            out.*(field.member) = static_cast<int>(n);
    }
    return parazit::NormalizeHudLayout(out);
}
void UI_LoadHudDraft(int category) {
    if (category < 0 || category >= parazit::HudCategoryCount) return;
    hudEditCategory = category;
    trap_Cvar_Set("ui_przHudLabel", hudEditNames[category]);
    char value[256] = {};
    trap_Cvar_VariableStringBuffer(hudEditTargets[category], value, sizeof(value));
    parazit::HudLayout layout;
    parazit::ParseHudLayout(value, layout);
    for (const auto& field : hudEditFields) {
        trap_Cvar_Register(nullptr, field.name, "0", CVAR_TEMP);
        trap_Cvar_SetValue(field.name, layout.*(field.member));
    }
    trap_Cvar_Set("ui_przHudStatus", "Edit the selected category, then press APPLY.");
}
void UI_ApplyHudDraft() {
    const auto v = UI_ReadHudDraft();
    trap_Cvar_Set(hudEditTargets[hudEditCategory], va("%d %d %d %d %d %d %d %d %d %d",
        v.position, v.x, v.y, v.scale, v.opacity, v.duration, v.maxLines, v.spacing, v.alignment, v.enabled));
    trap_Cvar_Set("ui_przHudStatus", "Saved. A server-enforced HUD policy takes precedence.");
}
void UI_ResetHudDraft() {
    trap_Cvar_Set(hudEditTargets[hudEditCategory], "");
    UI_LoadHudDraft(hudEditCategory);
    trap_Cvar_Set("ui_przHudStatus", "Local override cleared; original / server layout restored.");
}
void UI_DrawHudDraft(float x, float y, float w, float h) {
    vec4_t bg = {.04f,.05f,.04f,1.f}, grid = {.43f,.48f,.38f,.35f};
    UI_FillRect(x,y,w,h,bg);
    UI_FillRect(x+w/3,y,1,h,grid); UI_FillRect(x+2*w/3,y,1,h,grid);
    UI_FillRect(x,y+h/3,w,1,grid); UI_FillRect(x,y+2*h/3,w,1,grid);
    const auto v = UI_ReadHudDraft();
    if (!v.enabled) return;
    if (!v.custom()) {
        vec4_t muted = {.8f,.8f,.7f,1.f};
        Text_Paint(x+8,y+16,.18f,muted,"Original / server layout",0,0,0);
        return;
    }
    const float rowH = 16.f*v.scale/100.f;
    const float stride = v.spacing ? static_cast<float>(v.spacing) : rowH+2.f;
    const int count = v.maxLines == 1 ? 1 : 2;
    const float lineW = 180.f*v.scale/100.f;
    for (int i=0;i<count;++i) {
        const auto point = parazit::HudRow(v,640.f,lineW,rowH,stride,i,count);
        vec4_t shade = {.22f,.33f,.21f,v.opacity/100.f};
        vec4_t ink = {.96f,.86f,.59f,v.opacity/100.f};
        UI_FillRect(x+point.x*w/640.f,y+point.y*h/480.f,lineW*w/640.f,rowH*h/480.f,shade);
        Text_Paint(x+point.x*w/640.f+2,y+(point.y+rowH*.83f)*h/480.f,
                   .18f*v.scale/100.f*h/160.f,ink,i ? "Second line" : "Sample message",0,0,0);
    }
}
}
