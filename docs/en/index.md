# English — Getting started

[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Download matching client and server files from Releases. Players use PARAZIT Options. Administrators edit parazit.cfg for server settings and przac_forcecvar.cfg for enforced client values.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 1
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Player and server commands

Save personal preferences in the game console. Server rules may override them.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Start a repeating countdown |
| `/reinfTimer 0` | Stop the countdown |
| `/seta cg_hitmarker 1` | Enable hitmarker |

Server administrators edit parazit.cfg; enforced client values belong in przac_forcecvar.cfg. Back up files before changing them.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```
