# PARAZIT-Mod 4.0.0 - Runtime validation report

Date: 2026-12-25
Candidate: 4.0.0 local integration RC (`parazit-3.4.0-development`, local only)
Environment: Windows host, ET:Legacy 2.86.2 x86 dedicated server + real ET:Legacy graphical client + Omni-Bot 0.93, loopback isolated homes.
Evidence root: `build/runtime-mandatory-400-final/evidence/` (not committed; local runtime proof).

## Direct real-client gameplay and command checks

| Item | Result | Evidence / notes |
| --- | --- | --- |
| Server boot / SQLite schema v3 / PRZAC / Omni-Bot | PASS | ET:Legacy 2.86.2 boot on `radar`; SQLite opened, schema tables present, `PRAGMA quick_check=ok`; PRZAC initialized 87 forced CVARs / 31 scanned CVARs / 21 signatures / 306 MD5 hashes; Omni-Bot 0.93 initialized; `parazit_configcheck` OK. |
| LAST STAND direct in-game notification | PASS | Omni-Bot fired a real MP40 burst at the real client; client displayed `LAST STAND - Get to cover!` via `cp` with no literal `\n` (`client-laststand-alive-2.png`; server `Kill: 1 0 9` after the 1-HP window). |
| Dynamic weather broadcast + live CVAR change | PASS | `g_parazitWeather 1` produced visible rain in client (`client-restart.png`); live RCON change to `2` produced visible snow (`client-snow400.png`); returned to `0`. |
| Destructible objects init + destruction | PASS | Server log: `PARAZIT Destructibles: enabled damage for 4 map objects` on `radar`. Isolated follow-up with a real client connected and `g_parazitDestructibles 1`: Lua engine-damage probe listed entities 274/275/299/300 as `props_chair_hiback` (eType 4, health 10); after `G_Damage(..., 100, ...)` all four reported health 10 -> 0 and s.eType 4 -> 0, with no Lua/server errors (`destruct4/server-home/parazit/etconsole.log`; `evidence/client-destruct4-destroyed.png`). Scope: destruction ran through the game's real G_Damage path via script; manual player weapon-fire destruction was not separately exercised. |
| Map rating (`/maprate 5`) | PASS | Console/bind command returned `Rated radar 5/5. Average 5.00 (1 votes)`; SQLite `map_ratings` row recorded; audit `player map_rate radar rating=5`; `maprating` view returned pre-vote state. `rate` is shadowed by the ET client network cvar, so `maprate` is the console/bind alias. |
| Season command + seasonal stats | PASS | `/season` returned `Season S693 (last 30 days)`/zeroed stats before completion; match completion wrote `season_stats` row (win, kills, XP 300); `career` and `season` read the persisted values. |
| ELO / ranked | PASS | `/elo` returned `ELO 1000 Rank: Private (tier 2) Matches: 0` before matches; after match completion `ELO 984 ... Matches: 1` and later `ELO 940 ... Matches: 4`; `player_elo` rows persisted. |
| Clan statistics | PASS | `/clan PRZ` returned `No statistics recorded...` before data; after `[PRZ]Tester` completed matches it returned `Clan [PRZ] Wins 0 Losses 4 Kills 1 Deaths 0`, matching `clan_stats`. |
| Weapon mastery | PASS | `/mastery` returned `Weapon mastery`, `THOMPSON Kills 1 HS 4 Mastery Recruit (0)` and `MP40 Kills 1 HS 0 Mastery Recruit (0)`. |
| Career profile | PASS | `/career` returned kills/deaths/headshots/assists/objectives, streak, best match, achievements, prestige, daily/weekly, ELO and season; values matched SQLite and later stress-session counts. |
| Daily/weekly claim commands | PASS | Bot-victim run returned honest `Challenge not complete yet: 0 / 1` (bots excluded). A two-real-client human-vs-human follow-up recorded `progression_pairs` and `player_progress` (daily=1, weekly=1); after match completion client1 received `Weekly challenge reward claimed: +25 XP` and `Daily challenge reward claimed: +10 XP`; repeat claims returned `Reward already claimed for this period.` SQLite `challenge_claims` stored `W2973/weekly` and `D20812/daily`; `admin_audit_log` recorded `player claim_challenge` entries; `quick_check=ok`. Screenshot `client-claims400.png`; logs `*-session5-claims.log`. |
| Hitmarker size/thickness, headshot label, spectator overlay | NOT TESTED visually | Client accepted `cg_hitmarker*`, `cg_parazitHeadshotLabel=1`, `cg_parazitSpectatorInfo=1` and loaded without error; actual hitmarker/headshot/overlay rendering was not captured or verified in this run (rules/registration tests PASS). |
| LMS announcement/reward runtime | PASS | Isolated `GT_WOLF_LMS` (`g_gametype 5`) on `radar` with ET:Legacy 2.86.2 server + two real graphical clients on opposing teams (`[PRZ]Tester` Allies, `[PRZ]Victim` Axis; `g_parazitLMSAnnounce 1`, `g_parazitLMSRewardXP 5`). RCON test kill produced server event `kill` (`[PRZ]Tester` -> `[PRZ]Victim (9)`) and event/audit row `lms_last_man [PRZ]Tester reward=5`; `parazit-audit.jsonl` recorded `action=lms_last_man target=[PRZ]Tester detail=reward=5`; winning client displayed centerprint `LAST MAN STANDING: [PRZ]Tester (+5 XP)` (`evidence/client-lms3-kill.png`; `lms3/server-home/parazit/parazit-events.jsonl`). Bot-only/spectator setup attempts were invalid and discarded. |
| Antilag live toggle | NOT APPLICABLE as live CVAR | `g_antilag` is registered `CVAR_ROM | CVAR_SERVERINFO` (read-only at runtime, configured before start); RCON `set` left it at 1 by design. Client antilag opt-out tests remain from 3.4.0; moving/lean hit registration timing remains NOT TESTED. |

## Full three-map campaign cycle

A temporary isolated campaign definition `scripts/parazit_validation.campaign` (`maps "radar;oasis;goldrush"`, `type "wolfmp"`) was loaded via `g_campaignFile`. RCON `campaign parazit_validation` started gametype 4 (`GT_WOLF_CAMPAIGN`).

| Step | Map | `g_currentCampaignMap` | Result |
| --- | --- | --- | --- |
| Start | `radar` | `0` | `match_start`/`join` event, gametype 4 |
| End + advance | `oasis` | `1` | `match_end` then `match_start` on `oasis` |
| End + advance | `goldrush` | `2` | `match_end` then `match_start` on `goldrush` |
| End + wrap | `radar` | `0` | `match_end` then `match_start` on `radar`; cycle returned to first map |

Result: **PASS for the complete 3-map campaign transition/rotation cycle** using timelimit-driven map endings. An objective-capture-driven campaign playthrough (plant/destroy objectives on every map) was not run and remains NOT TESTED. Client stayed connected across all transitions; server log showed `Server: radar -> oasis -> goldrush -> radar`.

## Progressive Omni-Bot stress (4.0.0 modules, real client present)

Script: `build/runtime-mandatory-400-final/Run-Stress400.ps1`; raw samples in `evidence/stress400_metrics.jsonl`; per-stage JSON in `stress400_summary.json`; logs in `stress400_run.log` and `server-session4-stress.log`.

| Stage | Target bots | Samples | Observed bots (min/max) | Max RSS MB | Max server CPU % | Min avg game FPS | Kills (bot-involved) | Hitches | Overflow/bad |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 8 | 8 | 5 | 8 / 8 | 136.81 | 4.9 | 20.5 | 12 | 0 | 0 |
| 16 | 16 | 5 | 16 / 16 | 140.39 | 7.5 | 20.3 | 25 | 0 | 0 |
| 32 | 32 (+ `map_restart`) | 3 | 32 / 32 | 150.01 | 13.4 | 20.7 | 42 | 1 (883 ms at `map_restart`) | 0 |
| 48 | 48 | 2 | 48 / 48 | 157.79 | 34.3 | 20.4 | 58 | 0 | 0 |
| 60 | 60 | 2 | 60 / 60 | 147.32 | 37.4 | 20.2 | 64 | 0 | 0 |
| 63 + real client (180 s) | 63 | 28 | 63 / 63 | 124.90 | 34.1 | 20.1 | 183 | 0 | 0 |

Notes:
- `status` confirmed 64 connected clients = 1 real human `[PRZ]Tester` + 63 Omni-Bot `OB-Stress-00..62` during the final stage; `parazit_perf` reported `clients=64 humans=1 bots=63 entities=581`, `server_fps=20`, `sv_maxclients=64`.
- RSS values are per-stage maxima from the process sampler; they are not monotonic because Windows working-set trimming/reclaiming and map/player lifecycle vary between stages. No leak-free claim is made; no heap profiler was run.
- Every stage had zero reliable-command overflows, zero configstring errors and zero bad/error lines. The only hitch recorded in the stress stages was `883 ms` during the deliberate `map_restart` under 32 bots; all other stages had no hitch warnings. An initial server startup/map-load hitch (`2036 ms`) occurred at process startup, outside the stress stage windows.
- Stage 32 included a deliberate `map_restart 0` while 32 bots were active; the client reconnected, the population was restored and no errors occurred.
- Client-side FPS/frame-time, snapshot size, loopback byte-rate and heap profiling remain NOT TESTED (client FPS overlay was not captured because the isolated client window capture was clipped; server-side `avg_game_fps`/`server_fps` are reported above).

## Lifecycle, backup and integrity checks

| Check | Result | Evidence |
| --- | --- | --- |
| `vid_restart` with 63 bots + client | PASS | Client performed video reload (`CL_InitCGame: 5.29 seconds`) and returned to the server view (`client-vidrestart400.png`); no server errors. |
| Client reconnect | PASS | Server log `ClientDisconnect: 0`, then `ClientConnect: 0` at 610800 and `ClientBegin: 0` at 617800; client reconnected (`client-reconnect400.png`). |
| `map_restart` under load | PASS | Stage 32 stress (`32` bots) and campaign transitions; no bad/overflow lines. |
| `parazit_backup` verified snapshot | PASS | `PARAZIT Backup: verified snapshot backup-1798194811494-0a9ff781f saved.`; `.parazit-backups/parazit/backup-.../players.sqlite` `quick_check=ok`, `COMPLETE` marker present, and the runtime's `server-private.cfg`/`commands.db` copies were present (`server.cfg`/`parazit.cfg`/`level.db` did not exist in the minimal isolated home). |
| Separate 4.0.0 backup restore | PASS | Restored snapshot `players.sqlite` to `parazit.db` and `commands.db` in fresh isolated home `restore4/server-home/parazit/`; ET:Legacy 2.86.2 booted on `radar` (`SQLite database opened`, `PARAZIT Database initialized successfully`, Omni-Bot 0.93 initialized, `parazit_perf` responded). Restored DB `PRAGMA quick_check=ok`, 66 users, `[PRZ]Tester`, `player_stats=1`, `match_history=4` and the recorded `map_rate radar rating=5` audit row preserved. |
| SQLite `quick_check` | PASS | `ok` during runtime and after stopping; backup snapshot `ok`. |
| PRZAC module scan / initialization | PASS | PRZAC loaded 87 forced CVARs, 31 cheat CVARs, 21 signatures, 306 MD5 hashes; no PRZAC violation logged during validation/stress. |
| Server process cleanup | PASS | All isolated `etlded`/`etl` processes stopped after evidence capture. |

## Remaining runtime gaps

- Objective-driven 3-map campaign playthrough (timelimit-driven rotation PASS above).
- Moving-target and lean-hit registration timing; server antilag live toggle is not applicable because `g_antilag` is `CVAR_ROM`.
- Snow/rain particle rendering, LMS survivor announcement/reward runtime and scripted engine-damage destruction of the four `radar` destructible props were verified; full HUD/hitmarker/headshot-label/spectator-overlay visual matrix and manual weapon-fire prop destruction are not exhausted.
- Full client FPS/frame-time/network/snapshot/heap profiling; production Web Admin/TLS/soak; PRZAC evidence retention/fuzzing; cross-platform builds/runtime.
