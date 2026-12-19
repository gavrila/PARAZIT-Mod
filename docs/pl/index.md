# Polski — Pierwsze kroki

[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Pobierz pliki klienta i serwera z tej samej wersji w Releases. Gracze korzystają z PARAZIT Options. Administratorzy edytują parazit.cfg dla serwera oraz przac_forcecvar.cfg dla wymuszanych ustawień klienta.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 1
```

[Configuration reference (EN)](../CONFIGURATION_GUIDE.md) · [Server CVARs (EN)](../SERVER_CVARS.md) · [PRZAC (EN)](../PRZAC.md)

## Komendy gracza i serwera

Zapisuj własne ustawienia w konsoli gry. Reguły serwera mogą je nadpisać.

| Command | Description |
| --- | --- |
| `/reinfTimer 15` | Uruchom powtarzane odliczanie |
| `/reinfTimer 0` | Zatrzymaj odliczanie |
| `/seta cg_hitmarker 1` | Włącz wskaźnik trafienia |

Administratorzy edytują parazit.cfg; wymuszane ustawienia klienta należą do przac_forcecvar.cfg. Przed zmianami wykonaj kopię zapasową.

```cfg
sv_cvar cg_fov IN 90 120
forcecvar cg_drawFireteamOverlay 2
```
