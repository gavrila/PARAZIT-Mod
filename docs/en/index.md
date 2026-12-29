# English — Getting started

4.1.0 AI: [Game Assistant](../AI_ASSISTANT.md) | [Ollama](../AI_OLLAMA.md) | [Human-like AI](../HUMAN_AI.md) | [Runtime](../AI_RUNTIME.md).


[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Download matching client and server files from Releases. Players use PARAZIT Options. Administrators edit parazit.cfg for server settings and przac_forcecvar.cfg for enforced client values.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

[Funny Bot 4.0.5 guide and 8 examples (EN)](../FUNNY_BOT.md)

[PARAZIT-Mod 4.0.0 visual overview and benchmarks](../VISUAL_OVERVIEW_4_0_0.md) · [4.0.0 release notes](../RELEASE_NOTES_4_0_0.md) · [4.0.0 status](https://github.com/gavrila/PARAZIT-Mod/blob/main/KNOWN_ISSUES.md)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 0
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

## Client settings

Remove a forcecvar rule to restore player choice. A dash means no example was found in the server template; it does not mean zero.

| CVAR | Forced value | Template example |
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

## Server settings

These are commented examples from the shipped template, not necessarily registered defaults. Change active set lines in parazit.cfg; do not enable every example blindly.

| CVAR | Example value |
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

- `!help` — List permitted commands
- `!adminaudit` — View recent permission decisions
- `!przac_status` — Show PRZAC scan coverage
- `!przac_reload` — Reload PRZAC rule files

[PRZAC (EN)](../PRZAC.md)

## Gameplay commands

- `/weaponmelee` — Weapon melee (server must enable it)
- `/cpr` — Medic CPR (server must enable it)
- `/hitregions` — Session hit-region statistics
- `/smgranks` — Session SMG rankings
- `/scorePage` — Cycle scoreboard pages

## Dynamite appearance

0: stock; 1: brown bundle; 2: red-brown bundle. Only the unarmed appearance changes.

```cfg
seta cg_parazitDynamiteVariant "0"
```

## Installation and upgrades
Download the official matching server and client artifacts for your platform. Verify each archive against SHA256SUMS.txt before unpacking. Back up the entire current mod directory, especially the SQLite player database, private server settings and PRZAC data. Install in a separate test directory first; keep the engine's original game files. Upgrade client PK3 and server modules together. Merge new public settings into your existing configuration; do not overwrite your working database or passwords.

## Configuration ownership and PRZAC
Use `server.cfg` for host settings, `parazit.cfg` for game settings, and `server-private.cfg` for local secrets. Distinguish registered defaults from shipped values. Client preferences belong in the player's own config; `przac/przac_forcecvar.cfg` is the server policy, not the player's config. A forced value overrides the client choice; `sv_cvar NAME IN MIN MAX` limits the allowed range. Reload the server's rule files with `!przac_reload` when authorized. Never expose private reports, screenshots, credentials or backups.

## 3.1.0 features and testing
The optional combat effects include bleeding, arm/leg injuries, explosion slowdown, suppression, shell shock, melee and existing-stock death animations. Optional interface improvements include health and objective progress, damage and hit indicators, kill feed, death camera, spectator MultiView, welcome menu, and local visual/audio effects. Enable individual server switches or client preferences as appropriate; leave defaults off to preserve the familiar gameplay. Player reports and the evidence dashboard require authentication and separate moderator permissions; indicators are not proof of cheating. No retired weapons or web integration are included. Interactive gameplay tests were waived, not passed.

## Full reference and support

[Installation](../SERVER_SETUP.md) · [Client CVARs](../CLIENT_CVARS.md) · [Historical CVARs](../CVAR_HISTORY.md) · [Server CVARs](../SERVER_CVARS.md) · [Administration](../PRZAC.md) · [Build instructions](../BUILD_CURRENT.md) · [Release notes](https://github.com/gavrila/PARAZIT-Mod/releases)


## 3.1.1 Beta 4 — MultiView

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Set both settings to 1 in the server configuration to keep up to four private cameras per authorized free spectator, automatically refilling empty views. Set Auto to 0 for manual control. The global limit is 32 views; no client forcecvar or B4 is required.

## 3.2.6 notes

- Chat shortcuts are enabled by default (`set g_shortcuts "0"` disables them). All eleven shortcuts preserve original ET nickname colors, restore the surrounding chat color and reset stale player references after disconnect or slot reuse.
- The Molotov now uses an original cloth wick/wrap, an animated flame 1.75 times the Engineer Bomb fuse flame and subtle smoke in first person, third person and flight.
- Normal death animations play fully before freezing the matching final pose; corpses continue unfinished animations without a sudden lean or yaw snap.
- Updated PRZAC clients report SHA-256 digests and advisory Windows Authenticode status. Client-reported trust never overrides server deny or allow rules.

## 3.4.0 Development candidate (unpublished)

The 3.4.0 candidate restores the original PARAZIT-Mod 3.2.6 Stable menus, fonts, colors, backgrounds, textures, layout and PARAZIT-Clan branding exactly from the 3.2.6 source/PK3 assets; the new 3.4.0 UI redesign screens and theme were removed. All 3.4.0 backend improvements remain: server stability, NCS/RPCS/XCS transport and `tinfo2` chunking with legacy fallback, reliable command overflow protection, hitbox/antilag fixes, Omni-Bot stability, SQLite optimizations, Profile 2.0 persistence backend (weapons, match history, records, assists, achievements, prestige, privacy), PRZAC security improvements/CSV reports, notification switches and performance optimizations. This is not a published Stable release; see the repository development reports for validation status and runtime checks remaining.
