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

## 2026-12-25 hardening runtime evidence (isolated ET:Legacy 2.86.2 / ET 2.60b)

All tests used isolated homes under `build/`, loopback networking only, local clients/bots, no production server and no private credentials.

| Gate | Result | Evidence |
| --- | --- | --- |
| PRZAC log retention | PASS | `build/runtime-przac-400/evidence/result.json`: old 2020 row removed, recent + manual rows retained, log reported `kept 2 entries and removed 1 older than 30 days`. |
| PRZAC network fuzz | PASS | Same result: 150 malformed/random/empty/oversized/partial TCP payloads + 30 concurrent malformed connections; server alive and `getstatus` reported `PARAZIT-Mod` / `4.0.0`; no crashes. |
| PRZAC evidence screenshot retention | PASS | `build/runtime-przac-evidence-400/evidence/result.json`: real ET:Legacy client admin `!ss 0 85`; server saved valid JPEG (112,828 bytes, SOI/EOI, embedded metadata) under `przac/screenshots/`; file and metadata persisted across server restart (`20261225_100700_aa550cfb.jpg`). |
| Web Admin TLS + extended staging soak | PASS | `build/runtime-webadmin-400/evidence/result.json`: HTTPS self-signed, Secure cookie, plaintext connection reset; 60 s staging soak against isolated SQLite + live RCON game server: 1,824 health + 289 auth API + 289 dashboard = 2,402 HTTP 200s, 0 errors, RSS 26,856 -> 28,408 KB; backup `quick_check=ok` (68 users); live cvar set `g_parazitSeasonDays=31` verified via RCON; audit/backup/config persisted across webadmin restart. Production long-duration soak NOT TESTED. |
| Discord Python companion CLI delivery | PASS | `build/runtime-discord-python-400/evidence/result.json`: real CLI subprocess delivered 7 event kinds to loopback mock; first request `429 Retry-After` retried then `204`; 8 HTTP requests, `thread_name`, `allowed_mentions.parse=[]`, `nativeDiscord` skipped, secret path not logged. Fixed `--once`/shutdown queue drain race and added regression test. |
| Hitbox moving + lean registration (modes 4, 5, 6) | PASS | `build/runtime-hitbox-400/evidence/result.json`: real client + Omni-Bot; moving target velocity ~120 u/s and lean `leanf=±23.3`; hits registered in all 3 modes (e.g. mode4 moving 12 TORSO, mode5 moving 10 ARM/TORSO/HAND, mode6 moving 5 ARM/HAND/TORSO; lean right/left hits in all modes) with `ALIGNED_CUBOID`/`ORIENTED_CUBOID` and antilag `snap.lerp` deltas. Screenshots `hitbox-mode{4,5,6}-{static,moving,leanright,leanleft}.png`. |
| Destructible prop manual weapon fire | PASS | `build/runtime-destructible-weapon-400/evidence/result.json`: prop 274 `props_chair_hiback` moved in front of spawned client; 20 real client `lclick` weapon shots destroyed it (`inuse=false`, `health=nil`, `eType=nil`); no Lua `G_Damage` used in weapon test; server logged destructible init 4 objects. |
| ET 2.60b capability-less spawned | PASS | `build/runtime-et260-nocap-spawn-400/evidence/result.json`: ET 2.60b server + ET 2.60b client with test-only 4.0.0 capability-less cgame variant; userinfo `parazit_tinfo=0`, `parazit_dropack=0`, `ncsproto=0`; server Lua status `connected=true origin=2620,3936,1524.1 health=100 team=2 weapon=8 pm_flags=0`; `et260-nocap-spawned.png` shows in-game Allied HUD; `map_restart` re-authenticated existing SQLite user and spawned again at `2556,2884,1524.1`; test harness variant is NOT shipped. |
| Objective-driven campaign loop | PASS | `build/runtime-campaign-objective-400/evidence/result.json`: `map_sequence` `radar -> oasis -> goldrush -> radar-loop`, campaign `parazit_validation` `cmap=0 -> 1 -> 2 -> 0`; map script objectives driven without timelimit (radar doors use + 2 flag deliveries to `truck_exitpoint`; oasis `pak75_clip_1/2` destroyed; goldrush 2 gold deliveries to `goldbar_holder` + truck escape path); `Exit: Wolf EndRound.` logged for each map; no `Timelimit hit`. |
| Visual matrix | PASS | `build/runtime-visual-400/evidence/result.json`: `hitmarker-head.png` enlarged pink corner hitmarker + `HEADSHOT` label; `hitmarker-body.png` enlarged cyan corner hitmarker without label; `spectator-overlay.png` shows `testbot Axis 3000 HP /follownext /followprev` and `Following Schutze testbot [Soldier]`; client FPS 121-125. Note: isolated test used empty `przac_forceCvarFile` because shipped policy pins `cg_hitmarker 0`; operators must relax that policy for optional player hitmarker. |
| Client/server/network profiling | PASS (measured axes) | `build/runtime-perf-400/evidence/result.json`: 7 Omni-Bot + real client; client FPS 121-125 (`perf-client-mid.png`); server Lua frame callback 439 samples over 20 s avg 50.00 ms/min 30/p50 48/p95 56/p99 60/max 75 ms at `sv_fps=20`, `avg_game_fps=21.0-21.5`; UDP proxy `c2s 2.90 KB/s, 125 pkt/s`, `s2c 1.14 KB/s, 20 pkt/s`, avg 57.0 B/max 303 B; server private memory 242.3 -> 242.1 MB and 242.23/242.45/242.46 MB across three `map_restart` cycles; client private 542.8 -> 542.7 MB. Dedicated heap profiler unavailable locally; no leak-free claim. |
| Loopback packet-fault injection | PASS | `build/runtime-packet-faults-400/evidence/result.json`: isolated real client through UDP fault proxy for 25 s with 3% loss + 5% reorder (40 ms delay) per direction; 2,564 c2s / 1,094 s2c packets observed, 40 c2s + 15 s2c dropped, 69 c2s + 15 s2c reordered; server and client stayed alive, `[PRZ]Tester` remained connected, `parazit_perf` map `radar`/1 human, 0 bad/error lines. WAN/long-duration fault testing NOT TESTED. |
| Public documentation visual evidence | PASS | `tests/visual_docs_test.py` 5/5 PASS (required README sections/badges, local link/image checks, 7 chart SVGs + `source_data.json` conditions, 23 screenshot assets + provenance, Wiki render rewrites relative Markdown/HTML images to raw commit URLs and maps new pages). Authentic Live Web Admin dashboard/login captured from isolated staging via headless Edge (`build/runtime-webadmin-screenshot-400`); Discord evidence panel rendered from real loopback result (`build/runtime-discord-python-400`) and sanitized. Sphinx docs build with warnings-as-errors PASS locally (0 warnings, -n -W -b html with pinned docs requirements) and in CI at head `92b7942`. |

## Extended validation (2026-12-25) - see `EXTENDED_VALIDATION.md`

- **Clean 480 s client-server/fault soak PASS** (`build/runtime-soak-faults-clean-400/evidence/result.json`): isolated stock-only basepath, 32 Omni-Bots added (Omni-Bot `CountSpectators 0` removed one on human join -> 30 bots + 1 real client), 120 s normal + 360 s at 3% loss + 5% reorder/40 ms both directions; round end at 262.35 s and map reload at 322.5 s under active faults; client/server alive across all 31 samples, `[PRZ]Tester` present all samples, 0 bad lines; server private 264.15 -> 262.66 MB, client private 536.00 -> 535.80 MB, 705 c2s/227 s2c drops, 1,190 c2s/373 s2c reorders, avg FPS 20.1-23.0; startup hitch 4,805 ms and map-reload hitch 905 ms only. Supplementary 600 s run (`build/runtime-soak-faults-400`) PASS with 23 bots + human and round end/map reload under faults.
- **Web Admin 600 s HTTPS soak PASS** (`build/runtime-webadmin-soak600-400/evidence/result.json`): 23,929/23,929 HTTP 200 (18,169 healthz + 2,880 auth API + 2,880 dashboard), 0 errors, RSS 27,452 -> 29,616 KB; static assets 200, `/api/config`/`/api/overview` redacted, backup quick_check ok (68 users), live `g_parazitSeasonDays=31`, audit/backup/config persisted after restart.
- **Upgrade/rollback/DB integrity PASS** (`build/runtime-upgrade-rollback-400/evidence/result.json`): official 3.2.6 server/client seed v0 DB; v0->v3 upgrade (12->23 tables, user preserved, quick_check ok, verified backup COMPLETE + snapshot v3 quick_check ok); v2 (69 users) -> v3 preserves all IDs and byte-equal `player_stats`/`player_cosmetics`/`match_history` (only reconnecting client's name/lastSeen updated); rollback 3.2.6 on original v0 DB and on migrated v3 DB boots; 4.0.0 backup snapshot restored to fresh home boots v3 with quick_check ok.
- **PRZAC protocol-aware authenticated fuzz PASS** (`build/runtime-przac-protocol-fuzz-400/evidence/result.json`): real client GUID handshake, 10 protocol scenarios (valid ACK, invalid magic, truncated/fragmented/concatenated frames, unknown types, screenshot frames without pending request, max 16-bit length truncation/body, 30 concurrent authenticated malformed connections); server/client alive, human connected, getstatus PARAZIT-Mod 4.0.0, 0 bad lines.
- **Discord external path probe PASS** (`build/runtime-discord-python-400/evidence/external-probe.json`): non-secret invalid Discord webhook URL returned HTTP 404 (attempts=1, no retry on 404) with URL absent from logs; successful external Python delivery remains credential-gated, native Windows live delivery PASS (`DISCORD_LIVE_VALIDATION.md`).
- Docs packaging readiness: `docs/_ext/parazit_reference.py` copies `docs/images` to Sphinx output `images/`; `stage_server_files.py` stages visual overview/release notes/images; `package_ci.py` Documentation.zip includes `.md/.txt/.svg/.png/.jpg/.json`. Local Sphinx `-n -W` PASS (0 warnings), `configuration_release_test`/`visual_docs_test` 5/5 PASS. Docs packaging changes are CI-validated at `42a9360`.

## Remaining runtime gaps

- Non-Windows gameplay runtime remains NOT TESTED (Linux/macOS CI build/load/sanitizer/POSIX libcurl loopback PASS at `42a9360`; no local Linux/macOS/WSL/VM).
- Production Web Admin/TLS long-duration soak in production, successful external Python Discord webhook delivery (loopback + native live + invalid-URL HTTPS probe PASS) and external WAN fault testing remain NOT TESTED. Isolated 600 s Web Admin HTTPS soak, 480 s packet-fault soak, upgrade/rollback matrix and PRZAC protocol-aware authenticated fuzzing PASS locally (`EXTENDED_VALIDATION.md`).
- Dedicated heap profiler and snapshot-vs-command/bot-internal fine-grained timing are not instrumented; memory/byte-rate measurements above are bounded runtime samples.
- Full manual human objective playthrough on every campaign map is replaced by the isolated Lua/map-script objective harness; timelimit-driven rotation PASS is preserved.
- Stable publication remains withheld until all mandatory gates and final exact-commit CI are complete.
