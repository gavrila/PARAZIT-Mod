// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
// UI remains present for HTTP redirects even before cgame is loaded.
#include <bgame/parazit_download_boost.h>
namespace {
constexpr char downloadRecovery[] = "ui_parazitDownloadRecovery";
int downloadApplied = 0, downloadOriginal = 0;
bool downloadUserOverride = false;
int DownloadCurrentFPS() {
    char value[32] = {};
    trap_Cvar_VariableStringBuffer("com_maxfps", value, sizeof(value));
    return parazit::downloadboost::parseFPS(value);
}
void DownloadRestore() {
    if (downloadApplied && DownloadCurrentFPS() == downloadApplied)
        trap_Cvar_Set("com_maxfps", va("%d", downloadOriginal));
    downloadApplied = downloadOriginal = 0;
    trap_Cvar_Set(downloadRecovery, "");
}
void DownloadInit() {
    trap_Cvar_Register(nullptr, downloadRecovery, "", CVAR_ARCHIVE);
    char recovery[64] = {};
    trap_Cvar_VariableStringBuffer(downloadRecovery, recovery, sizeof(recovery));
    char* split = strchr(recovery, ':');
    if (split) {
        *split++ = 0;
        const int applied = parazit::downloadboost::parseFPS(recovery);
        const int original = parazit::downloadboost::parseFPS(split);
        if (parazit::downloadboost::validRecovery(applied, original)) {
            downloadApplied = applied;
            downloadOriginal = original;
        }
    }
    DownloadRestore();
    downloadUserOverride = false;
}
void DownloadUpdate() {
    char url[16] = {};
    trap_Cvar_VariableStringBuffer("cl_downloadName", url, sizeof(url));
    uiClientState_t state{};
    trap_GetClientState(&state);
    bool active = (!Q_stricmpn(url, "http://", 7) || !Q_stricmpn(url, "https://", 8)) &&
        (state.connState == CA_CONNECTED || state.connState == CA_DISCONNECTED);
    if (!active) {
        if (downloadApplied) DownloadRestore();
        downloadUserOverride = false;
        return;
    }
    if (downloadApplied && DownloadCurrentFPS() != downloadApplied) {
        DownloadRestore();
        downloadUserOverride = true;
    }
    if (downloadUserOverride) return;
    char policy[32] = {};
    int cap = 500;
    if (trap_GetConfigString(CS_PARAZIT_DOWNLOAD_FPS, policy, sizeof(policy)) &&
        !strncmp(policy, "przdl1:", 7))
        cap = parazit::downloadboost::parseFPS(policy + 7);
    const float mode = trap_Cvar_VariableValue("cg_downloadBoost");
    const int requested = parazit::downloadboost::target(mode == 1 ? 1 : mode == 2 ? 2 : 0, cap);
    if (requested == downloadApplied) return;
    if (downloadApplied) DownloadRestore();
    if (trap_Cvar_VariableValue("cl_downloadCount") <= 0) return;
    const int original = DownloadCurrentFPS();
    if (!parazit::downloadboost::shouldRaise(original, requested)) return;
    downloadOriginal = original;
    downloadApplied = requested;
    trap_Cvar_Set(downloadRecovery, va("%d:%d", requested, original));
    trap_Cvar_Set("com_maxfps", va("%d", requested));
}
}
