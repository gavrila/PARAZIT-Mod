# Magyar — Első lépések

4.1.0 AI: [Game Assistant](../AI_ASSISTANT.md) | [Ollama](../AI_OLLAMA.md) | [Human-like AI](../HUMAN_AI.md) | [Runtime](../AI_RUNTIME.md).


[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

A Releases oldalról azonos verziójú kliens- és szerverfájlokat tölts le. A játékosok a PARAZIT Options menüt használják. Az adminisztrátorok a parazit.cfg fájlban állítják be a szervert, a przac_forcecvar.cfg fájlban pedig a kötelező kliensértékeket.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

[Funny Bot 4.0.5 guide and 8 examples (EN)](../FUNNY_BOT.md)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 0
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

## Szerverbeállítások

Ezek a mellékelt sablon megjegyzésként szereplő példái, nem feltétlenül alapértékek. A parazit.cfg aktív set sorait módosítsd; ne engedélyezz minden példát automatikusan.

| CVAR | Példaérték |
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

## Adminisztráció

- `!help` — Engedélyezett parancsok listája
- `!adminaudit` — Legutóbbi jogosultsági döntések
- `!przac_status` — PRZAC vizsgálati lefedettség
- `!przac_reload` — PRZAC szabályfájlok újratöltése

[PRZAC (EN)](../PRZAC.md)

## Játékparancsok

- `/weaponmelee` — Közelharci támadás fegyverrel (szerverengedély szükséges)
- `/cpr` — Szanitéc újraélesztés (szerverengedély szükséges)
- `/hitregions` — Találati zónák munkamenet-statisztikái
- `/smgranks` — SMG munkamenet-rangsor
- `/scorePage` — Eredménytábla lapozása

## Dinamit megjelenése

0: eredeti; 1: barna köteg; 2: vörösbarna köteg. Csak az élesítetlen dinamit megjelenése változik.

```cfg
seta cg_parazitDynamiteVariant "0"
```

## Telepítés és frissítés
Töltse le a platformhoz tartozó, azonos verziójú hivatalos szerver- és klienscsomagokat. Kicsomagolás előtt ellenőrizze az archívumokat a SHA256SUMS.txt alapján. Mentse el a teljes jelenlegi modkönyvtárat, különösen a játékosok SQLite-adatbázisát, a privát szerverbeállításokat és a PRZAC-adatokat. Először külön tesztkönyvtárba telepítsen, a motor eredeti játékfájljait megtartva. A kliens PK3-fájlját és a szervermodulokat együtt frissítse. Az új nyilvános beállításokat illessze a meglévő konfigurációba, ne írja felül az adatbázist vagy a jelszavakat.

## Konfiguráció és PRZAC
A `server.cfg` a hoszt-, a `parazit.cfg` a játékbeállításokat, a `server-private.cfg` a helyi titkos adatokat tartalmazza. A regisztrált alapérték eltérhet a csomagban szereplő értéktől. A személyes kliensbeállítások a játékos konfigurációjába tartoznak; a `przac/przac_forcecvar.cfg` a szerver szabályzata. A kényszerített érték felülírja a kliens választását; az `sv_cvar NAME IN MIN MAX` a megengedett tartományt határozza meg. A jogosult adminisztrátor a `!przac_reload` paranccsal töltheti újra a szabályokat. A jelentések, képernyőképek, jelszavak és biztonsági mentések maradjanak privátak.

## A 3.1.0 funkciói és ellenőrzése
Az opcionális harci hatások közé tartozik a vérzés, a kar- és lábsérülés, a robbanás utáni lassulás, a lefogó tűz hatása, a sokk, a közelharc és a meglévő halálanimációk. Opcionális felületi bővítések: élet- és célállapot, találat- és sérülésjelző, animált ölési lista, halálkamera, nézői MultiView, üdvözlőmenü, helyi kép- és hanghatások. Egyenként engedélyezze a megfelelő szerver- vagy kliensbeállításokat; az alaphelyzetben kikapcsolt funkciók megőrzik a klasszikus játékmenetet. A játékosjelentésekhez és a bizonyítékok áttekintéséhez hitelesítés és külön moderátori jogosultság kell; a jelzések önmagukban nem bizonyítják a csalást. A kivont fegyvereket és a webintegrációt nem tartalmazza a kiadás. Az interaktív játékteszteket elengedték, nem teljesítették.

## Teljes referencia és támogatás

[Telepítés (EN)](../SERVER_SETUP.md) · [Kliens-CVAR-ok (EN)](../CLIENT_CVARS.md) · [CVAR-előzmények (EN)](../CVAR_HISTORY.md) · [Szerver-CVAR-ok (EN)](../SERVER_CVARS.md) · [Adminisztráció (EN)](../PRZAC.md) · [Fordítási útmutató (EN)](../BUILD_CURRENT.md) · [Kiadási megjegyzések](https://github.com/gavrila/PARAZIT-Mod/releases)


## 3.1.1 Beta 4 — MultiView

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Állítsd mindkét szerverbeállítást 1-re: az engedélyezett szabad nézők legfeljebb négy privát kamerát kapnak, az üres helyek automatikusan feltöltődnek. Auto 0: kézi vezérlés. Globális korlát: 32 nézet; kliens forcecvar és B4 nem szükséges.

## 3.2.6 megjegyzesek

- A chat roviditesek alapbol be vannak kapcsolva (`set g_shortcuts "0"` kikapcsolja oket). Mind a tizenegy rovidites megorzi az eredeti ET nevszineket, visszaallitja a korulvevo chat szinet, es elavult jatekos-hivatkozast torol leválasztas vagy slot-ujrafelhasznalas utan.
- A Molotov uj, eredeti szovet kanocot es burkolatot, a mernok bomba gyujto langjanak 1,75-szoros meretu animált langot es diszkret fustot hasznal elsoszemu, harmadik szemelyu es repulo nezetben.
- A normal halal-animaciok teljesen lejatszodnak, majd a pontos vegso pozban megfagynak; a holttestek a be nem fejezett animaciot folytatjak hirtelen doles vagy elfordulas nelkul.
- A frissitett PRZAC kliensek SHA-256 lenyomatot es tanacsado Windows Authenticode allapotot jelentenek. A kliens altal jelzett bizalom soha nem irja felul a szerver tiltasi vagy engedelyezesi szabalyait.

## 3.4.0 Fejlesztesi jelolt (nem publikalt)

A 3.4.0 jelolt pontosan visszaallitja a PARAZIT-Mod 3.2.6 Stable eredeti menuit, betuit, szineit, hattereit, texturait, elrendezeset es PARAZIT-Clan arculatat (a 3.2.6 forrasbol es PK3-bol); az uj 3.4.0 UI tervek es tema eltavolitasra kerultek. Minden 3.4.0 backend fejlesztes megmarad: szerverstabilitas, NCS/RPCS/XCS szallitas es `tinfo2` darabolas legacy fallbackkel, reliable parancs tulcsordulas elleni vedelem, hitbox/antilag javitasok, Omni-Bot stabilitas, SQLite optimalizaciok, Profil 2.0 adatbazis-backend (fegyverek, meccstortenet, rekordok, asszisztok, eredmenyek, presztizs, adatvedelem), PRZAC biztonsagi fejlesztesek/CSV riportok, ertesitesi kapcsolok es teljesitmeny-optimalizaciok. Ez nem publikalt Stable kiadas; a validacios allapotert es a hatralevo futasideju tesztekert lasd a fejlesztoi jelenteseket.
