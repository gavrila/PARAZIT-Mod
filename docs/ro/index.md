# Română — Primii pași

4.1.0 AI: [Game Assistant](../AI_ASSISTANT.md) | [Ollama](../AI_OLLAMA.md) | [Human-like AI](../HUMAN_AI.md) | [Runtime](../AI_RUNTIME.md).


[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Descarcă fișierele client și server din aceeași versiune, din Releases. Jucătorii folosesc PARAZIT Options. Administratorii modifică parazit.cfg pentru server și przac_forcecvar.cfg pentru valorile impuse clienților.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

[Funny Bot 4.0.5 guide and 8 examples (EN)](../FUNNY_BOT.md)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 0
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

## Setări client

Elimină regula forcecvar pentru a reda jucătorului libertatea de alegere. Linia indică lipsa unui exemplu în șablonul serverului, nu valoarea zero.

| CVAR | Valoare impusă | Exemplu din șablon |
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

## Setări server

Acestea sunt exemple comentate din șablon, nu neapărat valori implicite. Modifică liniile set active din parazit.cfg; nu activa toate exemplele automat.

| CVAR | Valoare exemplu |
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

## Administrare

- `!help` — Afișează comenzile permise
- `!adminaudit` — Afișează deciziile recente de autorizare
- `!przac_status` — Afișează acoperirea scanării PRZAC
- `!przac_reload` — Reîncarcă fișierele de reguli PRZAC

[PRZAC (EN)](../PRZAC.md)

## Comenzi de joc

- `/weaponmelee` — Lovitură corp la corp cu arma (necesită activare pe server)
- `/cpr` — Resuscitare Medic (necesită activare pe server)
- `/hitregions` — Statistici ale zonelor lovite în sesiune
- `/smgranks` — Clasament SMG al sesiunii
- `/scorePage` — Schimbă pagina clasamentului

## Aspectul dinamitei

0: original; 1: pachet maro; 2: pachet roșu-maroniu. Se schimbă numai aspectul dinamitei nearmate.

```cfg
seta cg_parazitDynamiteVariant "0"
```

## Instalare și actualizare
Descarcă pachetele oficiale de server și client corespunzătoare platformei. Verifică fiecare arhivă folosind SHA256SUMS.txt înainte de extragere. Salvează integral directorul vechi al modului, în special baza SQLite a jucătorilor, configurația privată și datele PRZAC. Instalează întâi într-un director separat de test, fără să modifici fișierele originale ale motorului jocului. Actualizează împreună PK3-ul clientului și modulele serverului. Integrează setările noi în configurația existentă; nu suprascrie baza de date sau parolele.

## Configurații și PRZAC
`server.cfg` conține setările gazdei, `parazit.cfg` setările modului, iar `server-private.cfg` datele secrete locale. Valoarea înregistrată în cod poate fi diferită de cea livrată în pachet. Preferințele personale aparțin configurației clientului; `przac/przac_forcecvar.cfg` este politica serverului. O valoare impusă înlocuiește alegerea clientului; `sv_cvar NAME IN MIN MAX` limitează intervalul acceptat. Administratorii autorizați reîncarcă regulile cu `!przac_reload`. Păstrează rapoartele, capturile, parolele și copiile de siguranță private.

## Funcționalități și testare în 3.1.0
Efectele de luptă opționale includ sângerarea, rănile la brațe și picioare, încetinirea după explozii, suprimarea, șocul, lupta corp la corp și animațiile originale de moarte existente în joc. Interfața include opțional indicatori de viață, obiective, lovituri și daune, kill feed animat, camera de moarte, MultiView pentru spectatori, meniul de bun venit și efecte locale vizuale și sonore. Activează separat opțiunile de server sau client; setările implicit dezactivate păstrează jocul clasic. Rapoartele jucătorilor și tabloul de dovezi necesită autentificare și permisiuni distincte de moderator; indicatorii nu dovedesc trișarea. Armele retrase și integrarea web nu fac parte din versiune. Testele interactive au fost exceptate, nu trecute.

## Referință completă și asistență

[Instalare (EN)](../SERVER_SETUP.md) · [CVAR-uri client (EN)](../CLIENT_CVARS.md) · [Istoric CVAR (EN)](../CVAR_HISTORY.md) · [CVAR-uri server (EN)](../SERVER_CVARS.md) · [Administrare (EN)](../PRZAC.md) · [Compilare (EN)](../BUILD_CURRENT.md) · [Note de versiune](https://github.com/gavrila/PARAZIT-Mod/releases)


## 3.1.1 Beta 4 — MultiView

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Setează ambele comenzi la 1 în configurația serverului pentru a menține automat până la patru camere private pentru fiecare spectator liber autorizat. Auto 0 permite control manual. Limita globală este de 32 de camere; nu este necesar niciun forcecvar de client sau B4.

## Note pentru 3.2.6

- Scurtaturile de chat sunt activate implicit (`set g_shortcuts "0"` le dezactiveaza). Toate cele unsprezece scurtaturi pastreaza culorile originale ale numelor ET, restaureaza culoarea chatului si reseteaza referintele vechi dupa deconectare sau reutilizarea slotului.
- Molotov-ul foloseste acum un fitil si o infasurare din material textil, o flacara animata de 1,75 ori flacara fitilului bombei de geniu si fum discret in perspectiva proprie, la persoana a treia si in zbor.
- Animatiile normale de moarte ruleaza complet inainte de inghetarea pozitiei finale; cadavrele continua animatiile neterminate fara o rotire sau inclinare brusca.
- Clientii PRZAC actualizati raporteaza sume SHA-256 si starea Windows Authenticode cu rol consultativ. Increderea raportata de client nu anuleaza regulile de blocare sau permitere ale serverului.

## 3.4.0 - Candidat de dezvoltare (nepublicat)

Candidatul 3.4.0 restaureaza exact meniurile, fonturile, culorile, fundalurile, texturile, aspectul si brandingul PARAZIT-Clan din PARAZIT-Mod 3.2.6 Stable (din sursa si PK3-ul 3.2.6); noile ecrane si tema UI 3.4.0 au fost eliminate. Toate imbunatatirile backend 3.4.0 raman: stabilitatea serverului, transportul NCS/RPCS/XCS si chunking-ul `tinfo2` cu fallback legacy, protectia impotriva depasirii comenzilor reliable, corectiile hitbox/antilag, stabilitatea Omni-Bot, optimizarile SQLite, backend-ul Persistenta Profil 2.0 (arme, istoric meciuri, recorduri, asistenta, realizari, prestigiu, confidentialitate), imbunatatirile de securitate PRZAC si rapoartele CSV, comutatoarele pentru notificari si optimizarile de performanta. Aceasta nu este o versiune Stable publicata; consultati rapoartele de dezvoltare pentru starea validarii si testele runtime ramase.
