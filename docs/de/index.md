# Deutsch — Erste Schritte

[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Lade passende Client- und Serverdateien unter Releases herunter. Spieler nutzen PARAZIT Options. Administratoren bearbeiten parazit.cfg für Servereinstellungen und przac_forcecvar.cfg für erzwungene Clientwerte.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 1
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Spieler- und Serverbefehle

Speichere persönliche Einstellungen in der Spielkonsole. Serverregeln können sie überschreiben.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Wiederholten Countdown starten |
| `/reinfTimer 0` | Countdown stoppen |
| `/seta cg_hitmarker 1` | Trefferanzeige aktivieren |

Administratoren bearbeiten parazit.cfg; erzwungene Clientwerte gehören in przac_forcecvar.cfg. Sichere die Dateien vor Änderungen.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```
