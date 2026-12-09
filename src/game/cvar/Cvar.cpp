#include <bgame/impl.h>

namespace {

struct PrzacAlias {
    Cvar* active;
    vmCvar_t legacy;
};

using namespace cvar::objects;
PrzacAlias aliases[] = {
    {&g_jxacEnable, {}}, {&g_jxacScreenshotQuality, {}}, {&g_jxacScreenshotPath, {}},
    {&g_jxacCheckCvars, {}}, {&g_jxacCheckWallhack, {}}, {&g_jxacAutoBan, {}},
    {&g_jxacAutoKick, {}}, {&g_jxacLogFile, {}}, {&g_jxacHeartbeatTimeout, {}},
    {&g_jxacCvarFile, {}}, {&g_jxacCheatFile, {}}, {&g_jxacModuleScan, {}},
    {&g_jxacAntiTamper, {}}, {&g_jxacCheckSpeedhack, {}}, {&g_jxacCvarScan, {}},
    {&g_jxacCvarScanWait, {}}, {&g_jxacCvarScanDelay, {}}, {&g_jxacCvarScanInterval, {}},
    {&g_jxacCvarScanMaxWarnings, {}}, {&g_jxacForceCvarFile, {}}, {&g_jxacCheatCvarFile, {}},
    {&g_jxacCheatDbFile, {}}, {&g_jxacMd5File, {}},
};

constexpr char UNSET_ALIAS[] = "__przac_legacy_unset__";

void applyPrzacAlias(const PrzacAlias& alias) {
    const string value = alias.legacy.string;
    if (value == UNSET_ALIAS) return;
    string translated = value;
    if (value == "jxac/screenshots/" || value == "jxac/jxac.log" ||
        value == "jxac/jxac_cvars.cfg" || value == "jxac/jxac_cheats.cfg" ||
        value == "jxac/jxac_cvarscan.cfg" || value == "jxac/jxac_forcecvar.cfg" ||
        value == "jxac/jxac_md5.cfg") {
        translated.replace(0, 4, "przac");
        if (translated.compare(6, 4, "jxac") == 0) translated.replace(6, 4, "przac");
    }
    if (translated != alias.active->svalue) alias.active->set(translated);
}

}

void G_InitPrzacAliases() {
    for (auto& alias : aliases) {
        const string name = "jxac_" + alias.active->name.substr(6);
        trap_Cvar_Register(&alias.legacy, name.c_str(), UNSET_ALIAS, 0);
        if (alias.active->svalue == alias.active->defaultValue) applyPrzacAlias(alias);
    }
}

///////////////////////////////////////////////////////////////////////////////

void
Cvar::update()
{
    for (auto& alias : aliases) {
        const int before = alias.legacy.modificationCount;
        trap_Cvar_Update(&alias.legacy);
        if (before != alias.legacy.modificationCount) applyPrzacAlias(alias);
    }
    const list<Cvar*>::iterator end = Cvar::UPDATE.end();
    for ( list<Cvar*>::iterator it = Cvar::UPDATE.begin(); it != end; it++ )
        (*it)->trapUpdate();
}
