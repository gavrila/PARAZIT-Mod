# Polski — Pierwsze kroki

4.1.0 AI: [Game Assistant](../AI_ASSISTANT.md) | [Ollama](../AI_OLLAMA.md) | [Human-like AI](../HUMAN_AI.md) | [Runtime](../AI_RUNTIME.md).


[English](../en/index.md) · [Deutsch](../de/index.md) · [Română](../ro/index.md) · [Magyar](../hu/index.md) · [Polski](../pl/index.md) · [Français](../fr/index.md)

Pobierz pliki klienta i serwera z tej samej wersji w Releases. Gracze korzystają z PARAZIT Options. Administratorzy edytują parazit.cfg dla serwera oraz przac_forcecvar.cfg dla wymuszanych ustawień klienta.

[Releases](https://github.com/gavrila/PARAZIT-Mod/releases)

[Funny Bot 4.0.5 guide and 8 examples (EN)](../FUNNY_BOT.md)

```cfg
set g_weapons "13754367"
```

```cfg
forcecvar cg_hitmarker 0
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

## Ustawienia klienta

Usuń regułę forcecvar, aby przywrócić graczowi wybór. Kreska oznacza brak przykładu w szablonie serwera, a nie zero.

| CVAR | Wymuszana wartość | Przykład z szablonu |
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

## Ustawienia serwera

To zakomentowane przykłady z dostarczonego szablonu, niekoniecznie wartości domyślne. Zmieniaj aktywne linie set w parazit.cfg; nie włączaj wszystkich przykładów automatycznie.

| CVAR | Wartość przykładowa |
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

## Administracja

- `!help` — Lista dozwolonych komend
- `!adminaudit` — Ostatnie decyzje o uprawnieniach
- `!przac_status` — Zakres skanowania PRZAC
- `!przac_reload` — Przeładuj pliki reguł PRZAC

[PRZAC (EN)](../PRZAC.md)

## Komendy gry

- `/weaponmelee` — Atak wręcz bronią (wymaga włączenia na serwerze)
- `/cpr` — Resuscytacja medyka (wymaga włączenia na serwerze)
- `/hitregions` — Statystyki trafionych części ciała w sesji
- `/smgranks` — Ranking SMG w sesji
- `/scorePage` — Przełącz strony tabeli wyników

## Wygląd dynamitu

0: oryginalny; 1: brązowy pakiet; 2: czerwonobrązowy pakiet. Zmienia się tylko wygląd nieuzbrojonego dynamitu.

```cfg
seta cg_parazitDynamiteVariant "0"
```

## Instalacja i aktualizacja
Pobierz oficjalne pakiety serwera i klienta w zgodnej wersji dla swojej platformy. Przed rozpakowaniem zweryfikuj archiwa na podstawie SHA256SUMS.txt. Wykonaj kopię całego bieżącego katalogu moda, w szczególności bazy graczy SQLite, prywatnej konfiguracji serwera i danych PRZAC. Najpierw zainstaluj mod w oddzielnym katalogu testowym, zachowując oryginalne pliki silnika gry. Aktualizuj razem plik PK3 klienta i moduły serwera. Połącz nowe ustawienia publiczne z istniejącą konfiguracją, nie nadpisuj bazy ani haseł.

## Konfiguracja i PRZAC
`server.cfg` zawiera ustawienia hosta, `parazit.cfg` ustawienia gry, a `server-private.cfg` lokalne dane poufne. Zarejestrowane wartości domyślne mogą różnić się od wartości w pakiecie. Osobiste preferencje należą do konfiguracji klienta; `przac/przac_forcecvar.cfg` definiuje politykę serwera. Wymuszona wartość zastępuje wybór klienta; `sv_cvar NAME IN MIN MAX` wyznacza dopuszczalny zakres. Uprawnieni administratorzy mogą przeładować reguły poleceniem `!przac_reload`. Raporty, zrzuty ekranu, hasła i kopie zapasowe muszą pozostać prywatne.

## Funkcje i weryfikacja 3.1.0
Opcjonalne efekty walki obejmują krwawienie, urazy rąk i nóg, spowolnienie po eksplozji, efekt ostrzału, szok, walkę wręcz i istniejące standardowe animacje śmierci. Opcjonalne usprawnienia interfejsu obejmują wskaźniki zdrowia, celów, trafień i obrażeń, animowany rejestr zabójstw, kamerę śmierci, MultiView obserwatora, menu powitalne oraz lokalne efekty obrazu i dźwięku. Włączaj poszczególne ustawienia serwera lub klienta świadomie; domyślnie wyłączone funkcje zachowują klasyczną rozgrywkę. Zgłoszenia graczy i panel dowodów wymagają uwierzytelnienia oraz odrębnych uprawnień moderatora; wskaźniki nie dowodzą oszustwa. Wycofana broń i integracja internetowa są wykluczone. Interaktywne testy rozgrywki zostały zwolnione z obowiązku wykonania, nie zaliczone.

## Pełna dokumentacja i pomoc

[Instalacja (EN)](../SERVER_SETUP.md) · [CVAR-y klienta (EN)](../CLIENT_CVARS.md) · [Historia CVAR (EN)](../CVAR_HISTORY.md) · [CVAR-y serwera (EN)](../SERVER_CVARS.md) · [Administracja (EN)](../PRZAC.md) · [Instrukcje kompilacji (EN)](../BUILD_CURRENT.md) · [Informacje o wydaniu](https://github.com/gavrila/PARAZIT-Mod/releases)


## 3.1.1 Beta 4 — MultiView

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Ustaw obie opcje na 1 w konfiguracji serwera, aby automatycznie uzupełniać maksymalnie cztery prywatne kamery dla każdego uprawnionego wolnego obserwatora. Auto 0 przywraca sterowanie ręczne. Limit globalny: 32 widoki; bez forcecvar klienta i B4.

## Uwagi do 3.2.6

- Skroty czatu sa domyslnie wlaczone (`set g_shortcuts "0"` je wylacza). Wszystkie jedenascie skrotow zachowuja oryginalne kolory nazw ET, przywracaja kolor czatu i resetuja nieaktualne odwolania po rozlaczeniu lub ponownym uzyciu slotu.
- Molotow ma teraz oryginalny materialowy knot i owijke, animowany plomien 1,75 razy wiekszy od plomienia zapalnika bomby inzyniera oraz subtelny dym w widoku pierwszej osoby, trzeciej osoby i w locie.
- Normalne animacje smierci odtwarzaja sie w calosci, a nastepnie zatrzymuja na pasujacej pozycji koncowej; zwloki kontynuuja przerwana animacje bez naglowego przechylenia lub obrotu.
- Zaktualizowani klienci PRZAC raportuja skroty SHA-256 i doradczy status Windows Authenticode. Zaufanie zgloszone przez klienta nigdy nie omija regul blokujacych ani zezwalajacych serwera.

## 3.4.0 Kandydat rozwojowy (niepublikowany)

Kandydat 3.4.0 przywraca dokladnie oryginalne menu, czcionki, kolory, tla, tekstury, uklad i branding PARAZIT-Clan z PARAZIT-Mod 3.2.6 Stable (ze zrodel i PK3 3.2.6); nowe ekrany i motyw UI 3.4.0 zostaly usuniete. Wszystkie ulepszenia backendu 3.4.0 pozostaja: stabilnosc serwera, transport NCS/RPCS/XCS i dzielenie `tinfo2` z fallbackiem legacy, ochrona przed przekroczeniem polecen reliable, poprawki hitbox/antylag, stabilnosc Omni-Bot, optymalizacje SQLite, backend trwalego Profilu 2.0 (bronie, historia meczow, rekordy, asysty, osiagniecia, prestiz, prywatnosc), ulepszenia bezpieczenstwa PRZAC i raporty CSV, przelaczniki powiadomien oraz optymalizacje wydajnosci. To nie jest opublikowane wydanie Stable; szczegoly walidacji i pozostale testy runtime znajduja sie w raportach rozwojowych.
