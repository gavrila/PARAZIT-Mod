# Deutsch — Erste Schritte

4.1.0 AI: [Game Assistant](../AI_ASSISTANT.md) | [Ollama](../AI_OLLAMA.md) | [Human-like AI](../HUMAN_AI.md) | [Runtime](../AI_RUNTIME.md).


[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Lade passende Client- und Serverdateien unter Releases herunter. Spieler nutzen PARAZIT Options. Administratoren bearbeiten parazit.cfg für Servereinstellungen und przac_forcecvar.cfg für erzwungene Clientwerte.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

[Funny Bot 4.0.5 guide and 8 examples (EN)](../FUNNY_BOT.md)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 0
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

## Client-Einstellungen

Entferne eine forcecvar-Regel, um Spielern die Wahl zu lassen. Ein Strich bedeutet, dass kein Beispiel in der Servervorlage gefunden wurde, nicht null.

| CVAR | Erzwungener Wert | Vorlagenbeispiel |
| --- | --- | --- |
| `cg_pmColor` | 0 | — |
| `cg_liveStats` | 1 | 0 |
| `cg_compactSelector` | 1 | 0 |
| `cg_advancedHealthIndicator` | 1 | 0 |
| `cg_constructionProgress` | 1 | 0 |
| `cg_parazitObjectiveProgress` | 1 | 0 |
| `cg_bleedingIndicator` | 1 | 0 |
| `cg_hitmarker` | 0 | 0 |
| `cg_hitmarkerDuration` | 300 | 300 |
| `cg_hitmarkerPalette` | 1 | 0 |
| `cg_hitmarkerElimination` | 0 | 0 |
| `cg_hitmarkerEliminationSound` | 0 | 0 |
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

## Servereinstellungen

Dies sind auskommentierte Beispiele der mitgelieferten Vorlage, nicht zwingend Standardwerte. Ändere aktive set-Zeilen in parazit.cfg; aktiviere nicht blind alle Beispiele.

| CVAR | Beispielwert |
| --- | --- |
| `g_airstrikeCooldown` | `0` |
| `g_allowDropWeapon` | `0` |
| `g_allowShareClip` | `1` |
| `g_antirush` | `0` |
| `g_antirushTime` | `30` |
| `g_artilleryCooldown` | `0` |
| `g_canisterKick` | `0` |
| `g_canisterKickDistance` | `250` |
| `g_canisterKickOwner` | `0` |
| `g_customVotes` | `""` |
| `g_dragCorpse` | `0` |
| `g_dynamiteTime` | `30` |
| `g_mapRecords` | `1` |
| `g_missileCams` | `47` |
| `g_packLifetime` | `30` |
| `g_parazitAmmoDrop` | `0` |
| `g_parazitAmmoDropLifetime` | `15` |
| `g_parazitArmInjury` | `0` |
| `g_parazitArmSpreadPenalty` | `15` |
| `g_parazitBestKill` | `0` |
| `g_parazitBestKillCriteria` | `3` |
| `g_parazitBleedDamage` | `2` |
| `g_parazitBleedDuration` | `6000` |
| `g_parazitBleeding` | `0` |
| `g_parazitBleedInterval` | `1500` |
| `g_parazitBleedMaxDuration` | `12000` |
| `g_parazitBleedMinDamage` | `20` |
| `g_parazitBounty` | `0` |
| `g_parazitBountyMinStreak` | `5` |
| `g_parazitBountyXP` | `5` |
| `g_parazitCPR` | `0` |
| `g_parazitDynamicDeaths` | `0` |
| `g_parazitEvidenceDashboard` | `0` |
| `g_parazitExplosionSlowdown` | `0` |
| `g_parazitExplosionSlowDuration` | `4000` |
| `g_parazitExplosionSlowMaxDuration` | `12000` |
| `g_parazitExplosionSlowMinDamage` | `20` |
| `g_parazitExplosionSlowPercent` | `20` |
| `g_parazitFirstBlood` | `0` |
| `g_parazitGrenadeKickCooldown` | `500` |
| `g_parazitGrenadeThrowback` | `0` |
| `g_parazitInjuries` | `0` |
| `g_parazitInjuryDuration` | `10000` |
| `g_parazitInjuryMaxDuration` | `30000` |
| `g_parazitInjuryMinDamage` | `20` |
| `g_parazitKillCam` | `1` |
| `g_parazitLegInjury` | `0` |
| `g_parazitLegSpeedPenalty` | `15` |
| `g_parazitMultiView` | `0` |
| `g_parazitMultiViewAuto` | `0` |
| `g_parazitMVP` | `0` |
| `g_parazitNemesis` | `0` |
| `g_parazitNemesisKills` | `3` |
| `g_parazitNemesisXP` | `2` |
| `g_parazitObjectiveCam` | `1` |
| `g_parazitPlayerReports` | `0` |
| `g_parazitRandomEventDuration` | `30` |
| `g_parazitRandomEventInterval` | `180` |
| `g_parazitRandomEvents` | `0` |
| `g_parazitRandomEventTypes` | `1023` |
| `g_parazitRevengeXP` | `1` |
| `g_parazitShellShock` | `0` |
| `g_parazitShellShockDuration` | `3000` |
| `g_parazitShellShockIntensity` | `100` |
| `g_parazitShellShockMaxDuration` | `9000` |
| `g_parazitShellShockMinDamage` | `20` |
| `g_parazitSniperBreath` | `0` |
| `g_parazitSuspiciousStats` | `0` |
| `g_parazitWeaponMelee` | `0` |
| `g_revenge` | `0` |
| `g_weapons` | `13754367` |
| `team_maxTripmines` | `3` |
| `przac_antiTamper` | `1` |
| `przac_autoBan` | `0` |
| `przac_autoKick` | `1` |
| `przac_cheatCvarFile` | `przac/przac_cvarscan.cfg` |
| `przac_cheatDbFile` | `przac/przac_cheats.cfg` |
| `przac_cheatFile` | `przac/przac_cheats.cfg` |
| `przac_checkCvars` | `1` |
| `przac_checkSpeedhack` | `0` |
| `przac_checkWallhack` | `1` |
| `przac_cvarFile` | `przac/przac_cvars.cfg` |
| `przac_cvarScan` | `0` |
| `przac_cvarScanDelay` | `750` |
| `przac_cvarScanInterval` | `300000` |
| `przac_cvarScanMaxWarnings` | `1` |
| `przac_cvarScanWait` | `10000` |
| `przac_enable` | `1` |
| `przac_forceCvarFile` | `przac/przac_forcecvar.cfg` |
| `przac_heartbeatTimeout` | `60000` |
| `przac_logFile` | `przac/przac.log` |
| `przac_md5File` | `przac/przac_md5.cfg` |
| `przac_memoryScan` | `0` |
| `przac_moduleScan` | `1` |
| `przac_screenshotPath` | `przac/screenshots/` |
| `przac_screenshotQuality` | `85` |
| `g_vpnBlockerBanMessageBlacklist` | `""` |
| `g_vpnBlockerBanMessageVPN` | `VPN/proxy connections are not allowed on this server.` |
| `g_vpnBlockerDBPath` | `vpnblocker.sqlite` |
| `g_vpnBlockerEnabled` | `0` |
| `g_vpnBlockerMaxLevel` | `0` |
| `g_parazitMapVote` | `0` |
| `g_parazitMapVoteTime` | `25` |
| `g_parazitMapVoteMaxMaps` | `6` |
| `g_parazitMapVoteMinAge` | `3` |
| `g_parazitMapVoteMaps` | `""` |
| `g_parazitMapVoteExclude` | `""` |
| `g_parazitMapVoteResultTime` | `4` |
| `g_parazitMapVoteRandom` | `1` |
| `g_parazitMapVotePersistHistory` | `1` |
| `g_parazitRotation` | `0` |
| `g_parazitRotationThreshold` | `12` |
| `g_parazitRotationSmallMaps` | `""` |
| `g_parazitRotationLargeMaps` | `""` |
| `g_parazitRotationLimits` | `""` |
| `g_parazitRotationFilterVotes` | `0` |
| `g_parazitRotationHours` | `""` |
| `g_parazitRotationMinAge` | `0` |
| `g_parazitRotationWeights` | `""` |
| `g_parazitRotationPopularity` | `0` |
| `g_parazitBotTarget` | `0` |
| `g_parazitBotReserve` | `2` |
| `g_parazitBotDifficulty` | `0` |
| `g_parazitBotMaps` | `""` |
| `g_parazitTeamBalance` | `0` |
| `g_parazitBalanceCountBots` | `0` |
| `g_parazitBalanceThreshold` | `2` |
| `g_parazitBalanceSkill` | `0` |
| `g_parazitPersistentStats` | `0` |
| `g_parazitRankStep` | `100` |
| `g_parazitDailyGoal` | `10` |
| `g_parazitWeeklyGoal` | `40` |
| `g_parazitReconnectWindow` | `0` |
| `g_parazitBackupInterval` | `0` |
| `g_parazitBackupRetention` | `7` |

## Administration

- `!help` — Erlaubte Befehle anzeigen
- `!adminaudit` — Letzte Berechtigungsentscheidungen anzeigen
- `!przac_status` — PRZAC-Scanabdeckung anzeigen
- `!przac_reload` — PRZAC-Regeldateien neu laden

[PRZAC (EN)](../PRZAC.md)

## Spielbefehle

- `/weaponmelee` — Nahkampfangriff mit der Waffe (Serverfreigabe erforderlich)
- `/cpr` — Wiederbelebung durch Sanitäter (Serverfreigabe erforderlich)
- `/hitregions` — Trefferzonenstatistik der Sitzung
- `/smgranks` — MP-Rangliste der Sitzung
- `/scorePage` — Punktetafelseiten wechseln

## Dynamit-Aussehen

0: Original; 1: braunes Bündel; 2: rotbraunes Bündel. Nur das Aussehen im ungezündeten Zustand ändert sich.

```cfg
seta cg_parazitDynamiteVariant "0"
```

## Installation und Aktualisierung
Laden Sie die zusammengehörigen offiziellen Server- und Client-Pakete für Ihre Plattform herunter und prüfen Sie die Archive anhand von SHA256SUMS.txt. Sichern Sie das bisherige Mod-Verzeichnis vollständig, insbesondere die SQLite-Spielerdatenbank, private Servereinstellungen und PRZAC-Daten. Installieren Sie zunächst in einem separaten Testverzeichnis. Die Originaldateien der Spiel-Engine bleiben erhalten. Aktualisieren Sie Client-PK3 und Servermodule gemeinsam, übernehmen Sie neue öffentliche Einstellungen und überschreiben Sie weder Datenbank noch Passwörter.

## Konfigurationsdateien und PRZAC
`server.cfg` enthält Host-Einstellungen, `parazit.cfg` Spieleinstellungen und `server-private.cfg` lokale Geheimnisse. Unterscheiden Sie registrierte Standardwerte von ausgelieferten Werten. Persönliche Client-Einstellungen gehören in die Spielerkonfiguration; `przac/przac_forcecvar.cfg` enthält dagegen die Serverregeln. Ein erzwungener Wert überschreibt die Client-Auswahl; `sv_cvar NAME IN MIN MAX` begrenzt den erlaubten Bereich. Berechtigte Administratoren laden die Regeln mit `!przac_reload` neu. Berichte, Screenshots, Zugangsdaten und Sicherungen bleiben privat.

## Funktionen und Prüfungen in 3.1.0
Optionale Kampfeffekte umfassen Blutungen, Arm- und Beinverletzungen, Verlangsamung nach Explosionen, Unterdrückungsfeuer, Schock, Nahkampf und vorhandene Standard-Todesanimationen. Die Oberfläche bietet optionale Gesundheits-, Ziel-, Treffer- und Schadensanzeigen, animierte Abschussmeldungen, Todeskamera, Zuschauer-MultiView, Willkommensmenü sowie lokale Bild- und Toneffekte. Aktivieren Sie einzelne Server- oder Client-Optionen gezielt; deaktivierte Standardoptionen erhalten das vertraute Spielverhalten. Spielermeldungen und Beweisübersicht erfordern Authentifizierung und eigene Moderatorrechte; Hinweise sind kein Beweis für Betrug. Eingestellte Waffen und Webintegration bleiben ausgeschlossen. Interaktive Spieltests wurden erlassen, nicht bestanden.

## Vollständige Referenz und Unterstützung

[Installation (EN)](../SERVER_SETUP.md) · [Client-CVARs (EN)](../CLIENT_CVARS.md) · [CVAR-Verlauf (EN)](../CVAR_HISTORY.md) · [Server-CVARs (EN)](../SERVER_CVARS.md) · [Administration (EN)](../PRZAC.md) · [Build-Anleitung (EN)](../BUILD_CURRENT.md) · [Versionshinweise](https://github.com/gavrila/PARAZIT-Mod/releases)


## 3.1.1 Beta 4 — MultiView

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Setze beide Einstellungen in der Serverkonfiguration auf 1, um bis zu vier private Kameras je berechtigtem freien Zuschauer automatisch aufzufüllen. Auto 0 stellt die manuelle Steuerung wieder her. Globales Limit: 32 Ansichten; kein Client-Forcecvar oder B4 erforderlich.

## Hinweise zu 3.2.6

- Chat-Kurzformen sind standardmaessig aktiviert (`set g_shortcuts "0"` deaktiviert sie). Alle elf Kurzformen erhalten die urspruenglichen ET-Namensfarben, stellen die umgebende Chatfarbe wieder her und setzen veraltete Spielerreferenzen nach Trennung oder Slot-Wiederverwendung zurueck.
- Die Molotow-Flasche nutzt nun einen eigenen Stoffdocht mit Wickelung, eine animierte Flamme in 1,75-facher Groesse der Bomber-Zuenderflamme und dezenten Rauch in Ego-, Verfolger- und Flugansicht.
- Normale Todesanimationen laufen vollstaendig ab, bevor die passende Endpose einfriert; Leichen setzen unvollstaendige Animationen ohne ploetzliches Neigen oder Drehen fort.
- Aktualisierte PRZAC-Clients melden SHA-256-Pruefsummen und Hinweise zum Windows-Authenticode-Status. Vom Client gemeldetes Vertrauen hebelt keine Server-Sperr- oder Freigaberegeln aus.

## 3.4.0 Entwicklungs-Kandidat (nicht veroffentlicht)

Der 3.4.0-Kandidat stellt die ursprunglichen Menus, Schriften, Farben, Hintergrunde, Texturen, das Layout und das PARAZIT-Clan-Branding aus PARAZIT-Mod 3.2.6 Stable exakt wieder her (aus den 3.2.6-Quell- und PK3-Dateien); die neuen 3.4.0-UI-Designs und -Themes wurden entfernt. Alle 3.4.0-Backend-Verbesserungen bleiben erhalten: Serverstabilitat, NCS/RPCS/XCS-Transport und `tinfo2`-Chunking mit Legacy-Fallback, Schutz vor Reliable-Command-Uberlauf, Hitbox-/Antilag-Korrekturen, Omni-Bot-Stabilitat, SQLite-Optimierungen, Profil-2.0-Persistenz-Backend (Waffen, Matchverlauf, Rekorde, Assists, Erfolge, Prestige, Datenschutz), PRZAC-Sicherheitsverbesserungen/CSV-Berichte, Benachrichtigungsschalter und Performance-Optimierungen. Dies ist keine veroffentlichte Stable-Version; siehe Entwicklungsberichte fur Validierungsstatus und ausstehende Laufzeittests.
