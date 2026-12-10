#include <bgame/impl.h>

namespace {

struct PrzacAlias {
    Cvar* active;
    vmCvar_t legacy;
};

using namespace cvar::objects;
PrzacAlias aliases[] = {
    {&g_przacEnable, {}}, {&g_przacScreenshotQuality, {}}, {&g_przacScreenshotPath, {}},
    {&g_przacCheckCvars, {}}, {&g_przacCheckWallhack, {}}, {&g_przacAutoBan, {}},
    {&g_przacAutoKick, {}}, {&g_przacLogFile, {}}, {&g_przacHeartbeatTimeout, {}},
    {&g_przacCvarFile, {}}, {&g_przacCheatFile, {}}, {&g_przacModuleScan, {}},
    {&g_przacMemoryScan, {}},
    {&g_przacAntiTamper, {}}, {&g_przacCheckSpeedhack, {}}, {&g_przacCvarScan, {}},
    {&g_przacCvarScanWait, {}}, {&g_przacCvarScanDelay, {}}, {&g_przacCvarScanInterval, {}},
    {&g_przacCvarScanMaxWarnings, {}}, {&g_przacForceCvarFile, {}}, {&g_przacCheatCvarFile, {}},
    {&g_przacCheatDbFile, {}}, {&g_przacMd5File, {}},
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
