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
