# PARAZIT-Mod 4.2.0 test report

Date: 2026-12-29. Branch: `parazit-4.2.0-development` (from published `v4.1.1`).
Code candidate: `4962ab5`; final docs/checklist commit is PR #35 HEAD, PR #35. Reference client: **ET Legacy
2.86.2** (official reference; physical ET 2.60b not re-tested). This report
records only checks actually executed; unperformed checks are marked NOT TESTED
or BLOCKED and are never claimed as PASS.

## Revised runtime gate

The maintainer superseded the earlier long-duration gates: the 100-map-transition
stress test and the old 60-minute load test are **removed** and are not gates.
The mandatory 4.2.0 runtime gate is **one isolated 15-minute load test with 30
bots**, plus normal map changes, intermission, restart, campaign, reconnect,
startup and shutdown, real ET Legacy 2.86.2 validation, all 22 features, DB
compatibility, spectator permissions, replay and live web-stat endpoints. An
equivalent 4.1.1 baseline is measured for CPU/RAM/network comparison.

## Local build and automated tests (exact candidate)

| Check | Result | Evidence |
| --- | --- | --- |
| MSVC x64 Release build | PASS | `BUILD64=0` after final `pct` fix; log `build-420-x64-final3.log` |
| MSVC x64 CTest | PASS | **41/41** passed, 15.85 s, including `parazit_420_rules`, schema v4 `profile_v2` / `parazit_roadmap_db`, UI manifest and AI tests |
| MSVC x86 Release build | PASS | `BUILD86=0` after final `pct` fix; log `build-420-x86-sound2.log` / final CTest x86 log |
| MSVC x86 CTest | PASS | **41/41** passed, 18.25 s |
| `parazit_420_rules_test` | PASS | POTG/wrap scan, Kill Cam 3.0, mastery/anti-farm, Prestige, titles, daily rewards, timeline, suppression, medic, spectator, network, performance, scoreboard sorting, HUD/crosshair, web escaping/SVG/JSON, `pct` label assertions |
| Profile 2.0 + schema v4 DB tests | PASS | additive tables, weapon/class accumulation, titles, daily claim/rollback/duplicate, personal report, `quick_check`, legacy migration |
| `tests/parazit_420_input_test.py` | PASS | Limbo ESC/catcher regression guards, editor input, HUD/crosshair controls and UI manifest |
| `tests/parazit_420_web_stats_test.py` | PASS | public `/stats` + `/stats.json`, headers, escaping and fail-closed behavior |
| Other Windows Python suites | PASS | `combat_media_package_test`, `configuration_release_test`, `debriefing_contract_test`, `hotpath_regression_test`, `omnibot_stability_test`, `parazit_ai_knowledge_source_test`, `parazit_ai_runtime_test`, `parazit_funny_docs_test`, `parazit_funny_regression_test`, `parazit_production_fixes_test`, `player_profile_menu_test`, `roadmap_services_test`, `stability_audit_test` (33 guards), `ui_redesign_test`, `visual_docs_test` |
| `generate_server_configs.py --check` | PASS | 652 unique registered server CVARs: 597 configurable, 55 read-only/state/development; 620 active `parazit.cfg` settings, no duplicates |
| `generate_client_reference.py --check` | PASS | 571 distinct client registrations (536 names), 87 unique PRZAC rules |
| `generate_cvar_history.py --check` | PASS | 1996 historical setting/policy records through 4.2.0 |
| `rebuild_configuration.py --check` | PASS | 652 server registrations, 620 active settings, 536 client registrations, 110 deprecated names, 0 errors |
| `generate_ai_knowledge.py --check` | PASS | generated AI knowledge catalog current |
| `check_generated_combat_media.py` | PASS | 20 combat assets verified |
| `check_shell_scripts.py` | PASS | 10 shell scripts LF-only and `bash -n` clean |
| `python -m py_compile services/parazit_services/webadmin.py` | PASS | exit 0 |

## Real ET Legacy 2.86.2 local captures

Captured against isolated local PARAZIT-Mod 4.2.0 server (`127.0.0.1:27964`,
1280x720, real ET Legacy v2.86.2 win-x86). Dynamic Battlefield client stability was additionally re-verified after fix `4962ab5` by changing the local isolated server to `fueldump` with rain/fog/smoke/thunder/ambient/light all active: client loaded `maps/fueldump.bsp`, stayed connected and wrote a screenshot; earlier failures were real ET Legacy client crashes (not server crashes). Published copies are in
`docs/images/4.2.0/real-420-*.png`; provenance is in `SOURCES.md`.

| Feature | Evidence | Result |
| --- | --- | --- |
| Limbo Menu ESC fix | First ESC closes Limbo to game view; second opens preserved Main Menu; third returns to gameplay; `l` toggle works; no team/class changes; editor ESC closes | PASS |
| Play of the Game | Real intermission full-screen cinematic frames and progress/skip controls | PASS |
| Kill Cam 3.0 | Real full-screen attacker view with weapon/HP/distance overlay; attacker/victim perspective CVAR and skip command | PASS |
| Advanced Scoreboard | Real client Standard, Teamwork (Assists/Objectives/Revives/Support) and Progression (Rank/Prestige/Title) pages; 64-player safe rendering | PASS |
| Interactive HUD Editor | Real UI with grid, live preview, selected element, scale/opacity/alignment/visibility/reset/close controls and mouse/keyboard update | PASS |
| Advanced Crosshair Editor | Real UI with styles, palette, sliders, toggles, preview, reset/close; ESC returns to gameplay | PASS |
| Advanced Medic indicators | Real team-only wounded/downed HUD rows at `y=210` (below kill feed) with HP/severity/distance; `!medic` chat flow | PASS |
| Weapon Statistics HUD | Real server-to-client `parazitWeaponHud` overlay rendered in client; uses a local test database fixture row (MP40 7 kills/120 shots/42 hits/3 HS) for the local test account; readable `pct` labels verified | PASS (local fixture stats, not production data) |
| Dynamic Battlefield | Real rain/precipitation capture on Oasis at 70 intensity | PASS |
| Menu/editor regression | Real ET Legacy client repeated Limbo/ESC and editor sessions did not capture input permanently | PASS |

`tests/crash_supervisor_test.py` is **BLOCKED locally** (POSIX helper
unavailable on this Windows host); it is not part of the release gate.

## Live isolated Linux staging validation

Staging environment: `/opt/parazit-staging-4.2.0`, loopback
`127.0.0.1:27962`, user `parazit-stage`, module `qagame.mp.x86_64.so` SHA-256
`18f596d87d3d1feacaca23c135bf25dbc46cdfd1d09197328a3fddcec453c481` built by CI for `4962ab5`. Production
`etserver.service` (PID 2337318, UDP 27960), `parazit-ai.service` and live
`parazit.ro` were verified active and untouched throughout.

| Check | Result | Evidence |
| --- | --- | --- |
| Real ET Legacy 2.86.2 connects through staging relay | PASS | real ET Legacy 2.86.2 connected via encrypted SSH-stdio UDP relay to 127.0.0.1:27962, authenticated/joined as `{PRZ}Gavrila`, server status slot 0 with 30 Omni-bots; retained across fueldump/radar/restart after fix |
| Limbo ESC on final staging | PASS | staging captures `limbo2-01-open.png` (Command Map/Limbo open), `limbo2-02-after-esc.png` (first ESC closes Limbo to in-game, not Main Menu), `limbo2-03-mainmenu.png` (second ESC opens preserved Main Menu), `limbo2-06-closed.png` (reopen + ESC closes); same sequence verified locally on final cgame; input sources unchanged by later audio/fog fixes |
| HUD/Crosshair editor ESC on final staging | PASS | staging captures `09-hud-editor.png`/`10-hud-closed.png` and `11-crosshair-editor.png`/`12-crosshair-closed.png` on 4de0eb1 staging (editors source unchanged by subsequent cgame audio/fog fixes; local captures also cover both editors) |
| Progression/commands (`!mastery`, `!classmastery`, `!prestige`, `!daily`, `!titles`, `!report`, `!timeline`, `!scoreboard`) | PASS | client log on final staging: `!mastery` `MP40 mastery: Bronze (0 pts, 0 pct to next) | K 0 D 0 HS 0 Acc 0 pct ...`; `!classmastery` all five classes with `pct`; `!prestige` `Prestige 0/99 (Recruit)`; `!titles` nine locked earned titles; `!daily` `already claimed today (UTC). Streak 1`; `!report` `MATCH REPORT [radar] ...`; `!timeline` 8 bounded events; `!scoreboard` and `!scoreboard teamwork` sorted pages with `pct` labels |
| `!medic` request and team-only indicators | PASS | staging client log `Medic request sent (light), 1 nearby medic(s) notified.`; real client HUD shows team-only wounded/REVIVE indicators during normal play; local capture `real-420-medic-indicators.png` shows HP/severity/distance rows below kill feed at y=210 |
| POTG/Kill Cam/replay metadata and skip paths | PASS | final staging server log `[PARAZIT-4.2] PLAY OF THE GAME: ... | 105 pts | replay 10s` and `[PARAZIT-CRASH] BeginIntermission complete` with 31 clients; real local POTG cinematic capture `real-420-play-of-the-game.png`; Kill Cam 3 capture `real-420-kill-cam-3.png` |
| Cinematic spectator (`!specauto`/`!cinematic`, spectator-only permission, manual override, objective focus, smoothing) | PASS | staging log: non-spectator `!specauto` -> `Cinematic spectator controls are for spectators only.`; `/team s 0` -> spectators; `!specauto` -> `Cinematic auto-follow resumed.`; server client messages `Cinematic spectator: following <player> (auto-rotate 8s)` for successive alive players; earlier manual follow logged `Cinematic auto-follow paused for 30s (manual selection)`; `g_parazitCinematicObjectiveFocus 1`, `g_parazitCinematicInterval 8`, `cg_parazitSpectatorSmoothing 1`; capture `13-spectator.png` |
| Map changes/intermission/campaign (`radar`, `oasis`, `fueldump`, `goldrush`, `railgun`, `radar`) | PASS | Final load test phase log + `InitGame`/`BeginIntermission complete` entries; real-client radar->fueldump->radar pass after dynamic battlefield fix, and `restart` shutdown/reinit pass |
| Startup/shutdown/restart/reconnect | PASS | final staging 4962ab5: map radar -> fueldump -> radar with real client connected and 30 bots (client survived); `restart` produced ShutdownGame/InitGame/reconnect with client alive and 30 bots; graceful SIGTERM logged PARAZIT Database closed, ShutdownGame, SQLite closed and Network shutdown; fresh startup logged Database initialized + Omni-bot 0.93 initialized and reached 30 bots |
| SQLite schema v4 compatibility | PASS | final staging SQLite `PRAGMA user_version=4`, `PRAGMA quick_check=ok`, 28 tables including all five v4 tables, 55 users preserved, daily_login rows=1, personal_match_reports rows=2 |
| Live web stats endpoints `/stats` and `/stats.json` | PASS | Staging snapshot (HTML 11,602 bytes, JSON 8,896 bytes at HTTP test time) served by `webadmin.py` over HTTP on 127.0.0.1:18791: `/stats` 200 HTML, `/stats.json` 200 JSON, `Cache-Control: no-store`, CSP `default-src 'none'; style-src 'unsafe-inline'; frame-ancestors 'none'` (HTML) / `default-src 'none'; frame-ancestors 'none'` (JSON); JSON keys `generated_at, version, server, map, state, clients, allies, axis, players, leaders, weapon_mastery, class_mastery, profiles, matches, history, performance`; refreshed final staging snapshot at last check was HTML 11,626 bytes / JSON 8,917 bytes with the same keys, clients=30, players=30, matches=10 |
| `[PARAZIT-CRASH]`/signal 11 review | PASS | `archived final validation log had 1 `BeginIntermission complete` and 0 `signal 11`/`SIGSEGV` lines; server `[PARAZIT-CRASH]` phases completed for intermission/campaign transition; client fueldump crash root-caused and fixed in 4962ab5, then real client remained connected on fueldump with full dynamic battlefield plan` |

## 15-minute 30-bot load test (4.2.0 server code)

The load test ran on the 4de0eb1 server module (`be3f15cd76a8...`). The two
subsequent commits (`e756364`, `4962ab5`) changed only client `cg_atmospheric.cpp`
for Dynamic Battlefield stability; server qagame source is unchanged. CI rebuilt
the final module (`18f596d8...` for `4962ab5`), which was deployed for the final
live staging validation below.

Single isolated run on staging, 30 Omni-bots (`MaxBots 30`, `MinBots 30`,
`sv_maxclients 32`), 900 seconds measured from 30-bot readiness. Method: server
`/proc/<pid>/stat` + `/proc/<pid>/status` sampled every 5 s; loopback IPv4 UDP
port 27962 packets counted by an AF_PACKET sniffer (both directions); one
zero-length warm-up sample discarded.

| Metric | Final 4.2.0 server code (4de0eb1, server module `be3f15cd...`) |
| --- | --- |
| Duration / samples | 900.31 s continuous, 179 valid 5 s samples (first zero-length warm-up sample discarded) |
| Bots at start / end | 30 / 30 |
| CPU average / median / p95 / max (process, `/proc`) | 16.82 pct / 15.59 pct / 26.98 pct / 59.90 pct |
| RSS start / average / peak / end | 155,892 KB (152.2 MB) / 166,399.6 KB / 167,224 KB (163.3 MB) / 167,224 KB |
| Loopback UDP bytes total / bytes per second | 551,258 bytes / 612.3 B/s (c2s 6,950, s2c 544,308) |
| Loopback packets / packets per second | 2,272 / 2.5 pkt/s |
| Normal transitions | radar -> oasis (map), automatic intermission/campaign oasis -> battery, fueldump, goldrush, railgun, radar (all 30 bots recovered; no crashes) |
| Crashes / `[PARAZIT-CRASH]` failure | 0 / none observed |

## 4.1.1 baseline comparison

Same method, same host, sequential isolated run on `/opt/parazit-staging-4.1.0`,
loopback `127.0.0.1:27961`, `sv_maxclients 32`, 30 Omni-bots, 900 s.

| Metric | 4.1.1 baseline | Final 4.2.0 | Difference |
| --- | --- | --- | --- |
| Duration / samples | 900.12 s, 179 samples | 900.31 s continuous, 179 valid 5 s samples (first zero-length warm-up sample discarded) | same method |
| CPU avg / median / p95 | 16.40 pct / 15.99 pct / 24.58 pct (max 79.86 pct) | 16.82 pct / 15.59 pct / 26.98 pct / 59.90 pct | avg +0.42 pp (+2.6 pct), median -0.40 pp, p95 +2.40 pp (+9.8 pct), max -19.96 pp |
| RSS start / avg / peak / end | 156,428 KB / 170,275.0 KB / 173,448 KB / 173,448 KB | 155,892 KB (152.2 MB) / 166,399.6 KB / 167,224 KB (163.3 MB) / 167,224 KB | avg -3,875.4 KB (-2.3 pct), peak -6,224 KB (-3.6 pct) |
| Loopback UDP bytes/sec / packets/sec | 589.6 B/s / 2.4 pkt/s (530,708 bytes, 2,126 packets) | 551,258 bytes / 612.3 B/s (c2s 6,950, s2c 544,308) | +22.7 B/s (+3.9 pct), +0.1 pkt/s |

## Honest limitations / NOT TESTED / BLOCKED

| Check | Status | Reason |
| --- | --- | --- |
| Historical `BeginIntermission` signal 11 / exit 139 root cause | NOT CONFIRMED | No stack trace/historical reproduction; diagnostics, guards and passing transition/load evidence do not prove root cause |
| Physical ET 2.60b runtime | NOT TESTED | ET Legacy 2.86.2 is the official reference client; compatibility code preserved |
| Full-server ASAN/TSAN Linux runtime | NOT TESTED | CI builds and glibc load checks run, but sanitizer gameplay soak not executed |
| `tests/crash_supervisor_test.py` | BLOCKED locally | POSIX helper unavailable on Windows host; not a release gate |
| Weapon Stats HUD with live human gameplay stats | NOT TESTED | Local capture used a documented test DB fixture row because the local test account had no recorded weapon-stats rows; server/client delivery and rendering path verified |
| Multi-client simultaneous 4.2.0 captures | NOT TESTED | Single real ET Legacy client used; server-side 30-bot load covers concurrency |
| Production server/live website modification | NOT PERFORMED | Prohibited; verified untouched |

## Production safety

No connection or configuration change was made to production
`etserver.service` (PID 2337318, UDP 27960), `parazit-ai.service` or live
`parazit.ro`. All runtime validation used isolated loopback staging ports
27962 (4.2.0) and 27961 (4.1.1). Production services were verified active before
and after.