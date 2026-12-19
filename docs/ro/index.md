# Română — Primii pași

[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Descarcă fișierele client și server din aceeași versiune, din Releases. Jucătorii folosesc PARAZIT Options. Administratorii modifică parazit.cfg pentru server și przac_forcecvar.cfg pentru valorile impuse clienților.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 1
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Comenzi client și server

Salvează preferințele personale în consola jocului. Regulile serverului le pot suprascrie.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Pornește cronometrul repetitiv |
| `/reinfTimer 0` | Oprește cronometrul |
| `/seta cg_hitmarker 1` | Activează hitmarker |

Administratorii modifică parazit.cfg; valorile client impuse aparțin fișierului przac_forcecvar.cfg. Fă copii de siguranță înainte de modificări.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```
