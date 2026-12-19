# Français — Premiers pas

[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Téléchargez les fichiers client et serveur de la même version dans Releases. Les joueurs utilisent PARAZIT Options. Les administrateurs modifient parazit.cfg pour le serveur et przac_forcecvar.cfg pour les valeurs client imposées.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 1
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Commandes du joueur et du serveur

Enregistrez vos préférences dans la console du jeu. Les règles du serveur peuvent les remplacer.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Démarrer un compte à rebours répétitif |
| `/reinfTimer 0` | Arrêter le compte à rebours |
| `/seta cg_hitmarker 1` | Activer l’indicateur de touche |

Les administrateurs modifient parazit.cfg ; les valeurs client imposées figurent dans przac_forcecvar.cfg. Sauvegardez les fichiers avant modification.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```
