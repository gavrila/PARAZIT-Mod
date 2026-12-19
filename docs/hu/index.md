# Magyar — Első lépések

[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

A Releases oldalról azonos verziójú kliens- és szerverfájlokat tölts le. A játékosok a PARAZIT Options menüt használják. Az adminisztrátorok a parazit.cfg fájlban állítják be a szervert, a przac_forcecvar.cfg fájlban pedig a kötelező kliensértékeket.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 1
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Játékos- és szerverparancsok

A személyes beállításokat a játékkonzolban mentheted. A szerver szabályai felülírhatják őket.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Ismétlődő visszaszámlálás indítása |
| `/reinfTimer 0` | Visszaszámlálás leállítása |
| `/seta cg_hitmarker 1` | Találatjelző bekapcsolása |

Az adminisztrátorok a parazit.cfg fájlt szerkesztik; a kötelező kliensértékek a przac_forcecvar.cfg fájlba kerülnek. Módosítás előtt készíts biztonsági mentést.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```

## Kliensbeállítások

A forcecvar szabály eltávolításával visszaadható a játékos választási lehetősége. A kötőjel hiányzó sablonpéldát jelöl, nem nullát.

| CVAR | Kötelező érték | Sablonpélda |
| --- | --- | --- |
| `cg_pmColor` | 0 | — |
| `cg_liveStats` | 1 | 0 |
| `cg_compactSelector` | 1 | 0 |
| `cg_advancedHealthIndicator` | 1 | 0 |
| `cg_constructionProgress` | 1 | 0 |
| `cg_parazitObjectiveProgress` | 1 | 0 |
| `cg_bleedingIndicator` | 1 | 0 |
| `cg_hitmarker` | 1 | 0 |
| `cg_hitmarkerDuration` | 300 | 300 |
| `cg_hitmarkerPalette` | 1 | 0 |
| `cg_hitmarkerElimination` | 1 | 0 |
| `cg_hitmarkerEliminationSound` | 1 | 0 |
| `cg_damageIndicator` | 1 | 0 |
| `cg_damageIndicatorPalette` | 0 | 0 |
| `cg_damageIndicatorOpacity` | 80 | 80 |
| `cg_damageIndicatorDuration` | 650 | 650 |
| `cg_damageIndicatorIntensity` | 100 | 100 |
| `cg_shellShockEffects` | 7 | 7 |
| `cg_parazitSuppression` | 1 | 0 |
| `cg_parazitDisguiseStatus` | 1 | 0 |
| `cg_parazitWeaponRecoil` | 1 | 0 |
| `cg_parazitRecoilScale` | 100 | 100 |
| `cg_parazitRecoilRecovery` | 100 | 100 |
| `cg_parazitRecoilMaxAngle` | 12 | 12 |
| `cg_parazitWoundEffects` | 1 | 0 |
| `cg_parazitWoundIntensity` | 100 | 100 |
| `cg_parazitWoundMinInterval` | 80 | 80 |
| `cg_parazitMuzzleFlash` | 1 | 0 |
| `cg_parazitImpactEffects` | 1 | 0 |
| `cg_parazitSmokeDetail` | 1 | 0 |
| `cg_parazitAnnouncer` | 1 | 0 |
| `cg_parazitKillFeedAnim` | 1 | 0 |
| `cg_parazitKillFeedAnimTime` | 200 | 200 |
| `cg_parazitMissileCamTypes` | 47 | 47 |
| `cg_parazitKillCam` | 1 | 1 |
| `cg_parazitCinematicDeathCam` | 1 | 0 |
| `cg_parazitSupportCam` | 1 | 0 |
| `cg_parazitObjectiveCam` | 1 | 1 |
| `cg_parazitDynamiteVariant` | 0 | 0 |
| `cg_parazitExplosionDetail` | 1 | 0 |
| `cg_parazitKillDetails` | 1 | 0 |
| `cg_parazitHeadshotSound` | 1 | 0 |
| `cg_parazitScoreboardRoles` | 1 | 0 |
| `cg_parazitScoreboardIntegrity` | 1 | 0 |
| `cg_parazitScoreboardRank` | 1 | 0 |
| `cg_parazitArtilleryAlert` | 1 | 0 |
| `ui_parazitWelcomeAuto` | 1 | 0 |
| `ui_parazitAnimatedLogo` | 1 | 0 |
| `ui_parazitDynamicBackground` | 1 | 0 |
| `cg_drawFireteamOverlay` | 2 | — |
| `cg_obituaryLocation` | 2 | — |
| `cg_atmosphericEffects` | 1 | — |
| `cg_wolfparticles` | 1 | — |
