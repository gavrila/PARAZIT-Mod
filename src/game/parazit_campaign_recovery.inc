// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
// Campaign checkpoint v1: two alternating small records; a truncated write
// leaves the other record intact. Only a deliberate startup request restores.
namespace {
struct CampaignCheckpoint421 {
    unsigned sequence = 0;
    int index = -1;
    char campaign[256] = {}, map[MAX_QPATH] = {}, next[128] = {};
};
bool CampaignToken421(const char *s) {
    if (!s || !*s) return false;
    for (; *s; ++s)
        if (!((*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z') ||
              (*s >= '0' && *s <= '9') || *s == '_' || *s == '-' || *s == '.')) return false;
    return true;
}
bool ReadCampaignCheckpoint421(int slot, CampaignCheckpoint421 &c) {
    fileHandle_t file = 0;
    const int size = trap_FS_FOpenFile(va("parazit-campaign-%d.state", slot), &file, FS_READ);
    if (!file) return false;
    char data[600] = {};
    if (size <= 0 || size >= static_cast<int>(sizeof(data))) {
        trap_FS_FCloseFile(file); return false;
    }
    trap_FS_Read(data, size, file);
    trap_FS_FCloseFile(file);
    char extra = 0, end[8] = {};
    if (sscanf(data, "PRZC1 %u %d %255s %63s %127s %7s %c",
               &c.sequence, &c.index, c.campaign, c.map, c.next, end, &extra) != 6 ||
        strcmp(end, "END") || !c.sequence || c.index < 0 || c.index >= MAX_MAPS_PER_CAMPAIGN ||
        !CampaignToken421(c.campaign) || !CampaignToken421(c.map) || !CampaignToken421(c.next)) return false;
    return true;
}
CampaignCheckpoint421 LatestCampaignCheckpoint421() {
    CampaignCheckpoint421 a{}, b{};
    const bool va = ReadCampaignCheckpoint421(0, a), vb = ReadCampaignCheckpoint421(1, b);
    if (va && (!vb || a.sequence >= b.sequence)) return a;
    if (vb) return b;
    return {};
}
void SaveCampaignCheckpoint421() {
    if (g_gametype.integer != GT_WOLF_CAMPAIGN || level.currentCampaign < 0 ||
        level.currentCampaign >= level.campaignCount || level.currentCampaign >= MAX_CAMPAIGNS) return;
    const auto &c = g_campaigns[level.currentCampaign];
    if (c.current < 0 || c.current >= c.mapCount || c.current >= MAX_MAPS_PER_CAMPAIGN ||
        Q_stricmp(c.mapnames[c.current], level.rawmapname) ||
        !CampaignToken421(c.shortname) || !CampaignToken421(level.rawmapname)) return;
    char command[MAX_STRING_CHARS] = {}, next[128] = {}, extra = 0;
    trap_Cvar_VariableStringBuffer("nextcampaign", command, sizeof(command));
    // Only the normal "vstr name" form is safe to restore. Never replay
    // arbitrary saved console commands or RCON credentials.
    if (*command && (sscanf(command, "vstr %127s %c", next, &extra) != 1 || !CampaignToken421(next))) {
        G_Printf("PARAZIT campaign checkpoint: unsupported nextcampaign syntax; not saved\n");
        return;
    }
    if (!*next) Q_strncpyz(next, "-", sizeof(next));
    auto previous = LatestCampaignCheckpoint421();
    if (previous.sequence && previous.index == c.current && !Q_stricmp(previous.campaign, c.shortname) &&
        !Q_stricmp(previous.map, level.rawmapname) && !strcmp(previous.next, next)) return;
    if (previous.sequence == 0xffffffffu) return;
    const unsigned sequence = previous.sequence + 1u;
    char payload[600];
    Com_sprintf(payload, sizeof(payload), "PRZC1 %u %d %s %s %s END\n",
                sequence, c.current, c.shortname, level.rawmapname, next);
    fileHandle_t file = 0;
    trap_FS_FOpenFile(va("parazit-campaign-%d.state", int(sequence & 1u)), &file, FS_WRITE);
    if (!file) return;
    const int len = strlen(payload);
    const int written = trap_FS_Write(payload, len, file);
    trap_FS_FCloseFile(file);
    if (written != len) G_Printf("PARAZIT campaign checkpoint: incomplete write\n");
}
bool RestoreCampaignCheckpoint421() {
    if (!trap_Cvar_VariableIntegerValue("g_parazitCampaignResume")) return false;
    trap_Cvar_Set("g_parazitCampaignResume", "0"); // one-shot, no replay loop
    if (g_gametype.integer != GT_WOLF_CAMPAIGN) return false;
    const auto state = LatestCampaignCheckpoint421();
    if (!state.sequence) return false;
    for (int i = 0; i < level.campaignCount && i < MAX_CAMPAIGNS; ++i) {
        const auto &c = g_campaigns[i];
        if (Q_stricmp(state.campaign, c.shortname) || state.index >= c.mapCount ||
            Q_stricmp(state.map, c.mapnames[state.index]) || !G_CampaignMapAvailable(state.map)) continue;
        if (strcmp(state.next, "-")) {
            char command[MAX_STRING_CHARS] = {};
            trap_Cvar_VariableStringBuffer(state.next, command, sizeof(command));
            if (!*command) break; // startup must define the configured rotation
            trap_Cvar_Set("nextcampaign", va("vstr %s", state.next));
        } else trap_Cvar_Set("nextcampaign", "");
        if (!Q_stricmp(state.map, level.rawmapname) && level.currentCampaign == i &&
            c.current == state.index) return false;
        trap_Cvar_Set("g_currentCampaign", state.campaign);
        trap_Cvar_Set("g_currentCampaignMap", va("%i", state.index));
        G_Printf("PARAZIT campaign checkpoint: restoring %s map %d (%s)\n",
                 state.campaign, state.index + 1, state.map);
        level.parazitExitQueued = qtrue;
        trap_SendConsoleCommand(EXEC_APPEND, va("map %s\n", state.map));
        return true;
    }
    G_Printf("PARAZIT campaign checkpoint: stale or unavailable map; using configured startup\n");
    return false;
}
}
