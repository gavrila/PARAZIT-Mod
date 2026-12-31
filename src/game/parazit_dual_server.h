#pragma once

// Server-side helpers for PARAZIT-Mod 4.2.0 Dual Weapons.
// Header-only inline functions shared by g_client/g_cmds/g_items/g_weapon.

// Every includer must include <bgame/impl.h> first (the ET make build uses
// impl.h as its precompiled-header anchor, so it must not be re-included from
// a secondary header).
#include <bgame/parazit_dual.h>

namespace parazit::dual {

inline Policy serverPolicy() {
    return makePolicy(cvars::parazitDualWeapons.ivalue != 0,
                      cvars::parazitDualWeaponTypes.ivalue,
                      cvars::parazitDualAllClasses.ivalue != 0,
                      cvars::parazitDualFireMode.ivalue,
                      cvars::parazitDualClassMask.ivalue,
                      cvars::parazitDualTeamMode.ivalue);
}

inline int serverAmmoPercent() {
    return dclamp(cvars::parazitDualAmmo.ivalue, 10, 200);
}
inline int serverReloadPercent() {
    return dclamp(cvars::parazitDualReload.ivalue, 25, 300);
}
inline int serverDamagePercent() {
    return dclamp(cvars::parazitDualDamage.ivalue, 10, 300);
}
inline int serverRecoilPercent() {
    return dclamp(cvars::parazitDualRecoil.ivalue, 0, 200);
}

inline bool serverEngiStenEnabled() {
    return (cvars::bg_weapons.ivalue & SBW_ENGI) != 0;
}

// Policy/team/class check without ability caps.
inline bool serverVariantEligible(int variantId, int team, int playerClass) {
    const Variant v = variantFromId(variantId);
    if (v == Variant::None) return false;
    return variantAllowed(serverPolicy(), v, team, playerClass, serverEngiStenEnabled(), true);
}

// Full server validation including existing weapon caps/restrictions.
inline bool serverVariantAllowed(const gentity_t *ent, int variantId, int team,
                                 int playerClass, bool checkRestriction) {
    if (!ent || !ent->client) return false;
    const Variant v = variantFromId(variantId);
    if (v == Variant::None) return false;
    bool restrictionAllows = true;
    if (checkRestriction) {
        restrictionAllows = !G_IsWeaponDisabled(const_cast<gentity_t *>(ent), baseWeapon(v), qtrue);
    }
    return variantAllowed(serverPolicy(), v, team, playerClass, serverEngiStenEnabled(), restrictionAllows);
}

inline int parseVariantArg(const char *text, int weapon) {
    if (!text || !text[0]) return 0;
    int id = 0;
    for (int i = 0; text[i]; ++i) {
        if (text[i] < '0' || text[i] > '9' || i >= 2) return 0;
        id = id * 10 + (text[i] - '0');
    }
    return (variantForIdAndWeapon(id, weapon) != Variant::None) ? id : 0;
}

} // namespace parazit::dual
