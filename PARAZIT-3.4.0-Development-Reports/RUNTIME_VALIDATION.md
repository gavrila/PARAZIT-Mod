# Runtime validation report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Branch: `parazit-3.4.0-development`
Source commit: `6f96b9e` (runtime validation began after commits `928c947` and `86f9057`)
Isolated root: `C:\Users\Gavrila\Documents\GitHub\PARAZIT-Mod\build\runtime-mandatory-340`

## Scope and isolation

- Installed engines located: ET:Legacy 2.86.2 (`C:\Program Files (x86)\ETLegacy\etlded.exe`, `etl.exe`) and original ET 2.60b (`C:\Program Files (x86)\Wolfenstein - Enemy Territory\etded.exe`, `et.exe`).
- Final local package staged from `build/release-3.4.0-final\parazit-3.4.0`: `parazit-3.4.0.pk3` (SHA-256 `4ca9beb3...`), `qagame_mp_x86.dll` (`712d8356...`), `cgame_mp_x86.dll` (`04889148...`), `ui_mp_x86.dll` (`bf15bf16...`), public PRZAC rules, mapscripts, antirush configs, and Omni-Bot 0.93 runtime copied read-only from installed ET:Legacy `legacy/omni-bot` into isolated mod directories.
- Basepaths isolated: `etlegacy-base\etmain` and `et260-base\etmain` contain copied stock pak0/1/2 and config files only; no installed `parazit` folder is on the search path. Server/client homepaths are fresh under `build/runtime-mandatory-340`.
- Ports: ET:Legacy dedicated server `127.0.0.1:27962`; ET:Legacy client source port `27963`; ET 2.60b dedicated server `127.0.0.1:27964`; ET 2.60b clients source ports `27965`/`27966`. Port 27960 was occupied by an unrelated local process (PID 6560) and was not touched.
- All isolated test processes were stopped at pause/resume boundaries; unrelated processes, production files, stable 3.2.6 installs and private data were never modified.

## Phase results

| Phase | Result | Notes |
| --- | --- | --- |
| 1. Dedicated server startup and readiness | **PASS** | ET:Legacy: process stayed alive, UDP 27962 bound, `getstatus` answered, search path loaded only final PK3/module, PRZAC/SQLite/Omni-bot initialized, server reports `PARAZIT-Mod` `3.4.0`. ET 2.60b: same final package via `com_hunkMegs 256`/`com_zoneMegs 64`, port 27964, `getstatus` reports `PARAZIT-Mod` `3.4.0`/protocol 84. |
| 2. Real ET:Legacy client | **PASS (baseline)** | Connected isolated client with `net_port 27963` (fixed previous address-resolution stall caused by local port 27960 collision); loaded PK3/cgame/UI; spectator, limbo, `/team b` Allied spawn, HUD, scoreboard, Player Profile 2.0, Settings, PRZAC Security panel, `/vid_restart` (also under bot load), map changes and reconnects. See `ETLEGACY_COMPATIBILITY.md`. |
| 3. ET 2.60b client | **PASS (baseline)** | Connected with mod UI/cgame, joined Allies, spawned with HUD; server `map_restart` kept client reconnected as existing SQLite user. Stock-UI-only client parse limitation documented. See `ET260B_COMPATIBILITY.md`. |
| 4. Omni-Bot progressive stress | **PASS (stages 8/16/32/48/60 and final 63+1); 64-bot target capped at 63 by engine** | All stages completed: 8/16/32/48/60 bots (300-310 s each), server-only 64-bot attempt reached 63 bots (`No free slots!` for 64th), and final 63 bots + 1 real ET:Legacy client ran 1808 s (30.1 min) with 3066 bot kills, 959 voice events, 1 hitch (1199 ms), 0 bad/error/overflow lines, RAM ending 126.9 MB. See `OMNIBOT_STRESS_TEST.md`. |
| 5. Network / stability | **PASS (executed subset)** | `map_restart`, map changes (`radar`/`oasis`/`goldrush`), `vid_restart`, client reconnect/restart, `tinfo2` negotiation (`parazit_tinfo=1` in client userinfo), zero reliable-command overflow warnings during stress, SQLite user persistence across restarts, ET 2.60b `map_restart` re-auth. Detailed per-check results below. |
| 6. Hitbox modes 4-6 | **NOT TESTED (runtime visual)** | Automated bone-level aiming/verification not available; source/unit evidence only. See `HITBOX_RUNTIME_TEST.md`. |
| 7. Performance | **PARTIAL** | Existing microbenchmark scripts rerun before pause; full comparative 3.2.6 vs 3.4.0 server/client FPS/frame-time profiling under stress NOT TESTED. See `PERFORMANCE_BENCHMARKS.md`. |
| 8. UI/HUD | **PASS (restored 3.2.6 UI verification) / NOT TESTED (remaining)** | Final UI restored exactly from PARAZIT-Mod 3.2.6 Stable (`pak/ui` + `src/ui/ui_main.cpp`, hash-verified; 3.4.0 redesign theme/screens/HUD editor/profile presets removed). Live final-package ET:Legacy client rendered original 3.2.6 MAIN MENU (`restored-legacy-ingame-menu.png`) and original Limbo (`restored-legacy-limbo.png`). Pre-restoration 3.4.0 redesign screenshots retained as historical only. Full click-through/resolution matrix, Profile page after restoration and remaining submenus NOT TESTED. |
| 9. PRZAC / SQLite | **PASS (baseline) / PARTIAL** | PRZAC init, client Authenticode/digest diagnostics, PRZAC Security panel snapshot, SQLite schema/auth/persistence across restart; backup/restore drill, CSV export live file write and report retention pruning NOT TESTED at runtime. |
| 10. Cross-platform builds | **BLOCKED locally** | Only Windows MSVC x86/x64 built; no Linux/macOS/Android/WASM toolchains installed. See `PLATFORM_BUILD_MATRIX.md`. |
| 11. Automated tests | **PASS** | CTest 20/20 on x64 and x86; Python discovery 53 tests / 52 pass / 1 known Windows `crash_supervisor_test` error. |
| 12. Final packaging | **PASS (local, unpublished)** | Package integrity verified; hashes in `PACKAGE_CHECKSUMS.md`. |

## Detailed runtime checks

- **Dedicated server readiness**: verified process alive, `netstat -ano -p UDP` bound `127.0.0.1:27962`, parsed `getstatus` response fields (`gamename=PARAZIT-Mod`, `mod_version=3.4.0`, `sv_maxclients=64`, `mapname=radar`, `protocol=84`, `parazit_syncAck=1`, `omnibot_enable=1`), log search path had only final `parazit-3.4.0.pk3` and zero `3.2.6` matches.
- **Client handshake/auth**: server log `ClientConnect: 0`, userinfo included `ncsproto=1`, `parazit_tinfo=1`, `parazit_dropack=1`, `cg_xmod_title\PARAZIT-Mod 3.4.0`; `[PARAZIT Authentication] ... authenticated successfully`; SQLite new/existing user creation.
- **Client gameplay**: `/team b` -> `ClientUserinfoChanged ... t\2`, `entered the game`, `ClientBegin`, Allied spawn, weapon fire, HUD, objective progress changed while bots played; bot artillery killed the client (`OB-Stress-28 killed RuntimeClient by MOD_ARTY`) demonstrating active combat.
- **`vid_restart`**: client cgame reinitialized (`CL_InitCGame`), HUD restored, userinfo resynced to server; repeated with 32 bots active while client stayed alive/connected.
- **`map_restart`**: ET:Legacy server maintained bots/clients across repeated restarts in stages 8/16 (and ongoing), zero crash/error/overflow lines; ET 2.60b server restart kept `Legacy260` re-authenticated and connected.
- **Map changes**: ET:Legacy server moved `radar` -> `oasis` (stage 16) -> `goldrush`/`radar` (stage 32/48) with client remaining connected; earlier `radar` map change with 60 bots passed.
- **`nextmap` / campaign transitions**: dedicated campaign/nextmap transition runtime tests are **NOT TESTED** (the `nextmap` builtin is a client/chat command, not an RCON server command; campaign runtime requires a separate controlled run and was not reached before pause/final report).
- **SQLite / XP persistence**: user `RuntimeClient` existing GUID `72b28c98...` was authenticated as existing user after client/server restart; Bot accounts created in stage 8 persisted. Final DB counts/integrity recorded in `REGRESSION_TEST_RESULTS.md`.
- **PRZAC security panel**: server snapshot `PRZAC protection: ENABLED | connected humans 1 | reporting 1`, `Your client status: MONITORED`, retention/privacy text; server logged module Authenticode verification and digest diagnostics.
- **Legacy protocol fallback**: `parazit_ncs_transport` CTest covers 1022-byte boundaries, malformed values, request sequence and ACK retry limits; source guards cover bounded legacy `tinfo`. Live client without capability keys was not available because the shipped mod UI/cgame is required by the 3.4.0 PK3 menus; stock ET 2.60b UI fails to parse `fitText`/`tooltip` menus. Marked **PARTIAL/NOT TESTED**.

## Evidence locations

- `build/runtime-mandatory-340/evidence/` - screenshots (PNG), server/client logs, stress metrics (`omnibot_stress_metrics.jsonl`, `omnibot_stress_summary.json`, `omnibot_stress_run.log`, per-stage console outputs).
- `build/runtime-mandatory-340/RESUME_STATE.json` - persistent checkpoint state and restart commands.
- Live server/client logs under `server-home/parazit/`, `client-legacy-home/parazit/`, `et260-server-home/parazit/`, `client-et260-home/parazit/`, `client-et260-legacy-home/parazit/`.

## Final blocker resolution update (2026-12-24)

| Area | Final status | Evidence |
| --- | --- | --- |
| Original 3.2.6 menus/UI | **PASS (restored)**; exhaustive navigation/resolution **WAIVED BY PROJECT OWNER** | Exact 46 UI files + ui_main.cpp hash tests; final-package MAIN MENU/Limbo screenshots `evidence/restored-legacy-ingame-menu.png`, `restored-legacy-limbo.png`. |
| 1199 ms hitch | **Investigated: map_restart synchronous load** | All 9 final63 hitches coincide with startup/map/map_restart; 1199 ms at 3256950 occurred 100 ms after rcon map_restart at 3256850; zero steady gameplay hitches; see `SERVER_HITCH_INVESTIGATION.md`. |
| Full capacity | **63 bots + 1 real client accepted**; 64th server-only bot refused `No free slots!` | `OMNIBOT_STRESS_TEST.md`; final63 1808 s, 3066 kills, 0 bad/overflow. |
| Hitboxes modes 4/5/6 | **PASS visual standing/crouch/prone/lean overlays; PASS standing head/torso + crouch/prone hit registrations; antilag client on/off PASS; moving-target and lean-hit registration NOT TESTED** | `HITBOX_RUNTIME_TEST.md`, `HITBOX_VALIDATION_REPORT.md`, `evidence/hitbox-*`, `hitbox_trace_excerpt.log`. |
| Capability-less fallback | **PASS ET:Legacy (63 bots + 1, vid_restart/map_restart/reconnect, 0 overflow); PASS ET 2.60b connect/auth/join/limbo + 8 bots + map_restart (in-game spawn variant NOT TESTED); real 3.2.6 client FAIL by explicit version guard** | `COMPATIBILITY_FALLBACK_TEST.md`, `evidence/compat-*`. |
| Campaign/transitions | **PASS campaign oasis->battery timelimit transition (single); PASS repeated map changes/2x map_restart; 8 bots preserved; client reauth; 0 errors/overflows** | `DATABASE_PRZAC_VALIDATION.md`, `evidence/transition-*`. |
| DB/PRZAC | **PASS backup, rotation, restore+restart, integrity, retention, CSV export, permission denial, XP/Profile save/restore** | `DATABASE_PRZAC_VALIDATION.md`, `evidence/dbprzac-*`, `dbprzac-export-success.csv`. |
| Real 3.2.6 vs 3.4.0 server perf | **PASS server comparison 16/32/48/63 bots (60 s each); client FPS/frame time/network/snapshot/bot-internal/leak profiling NOT TESTED** | `PERFORMANCE_COMPARISON_326_340.md`, `PERFORMANCE_BENCHMARKS.md`, `evidence/perf_compare_*.json`. |
| Cross-platform builds | **BLOCKED/NOT TESTED locally** (no Linux/macOS/Android/WASM toolchains; WSL not installed; no remote CI run) | `PLATFORM_BUILD_MATRIX.md`. |
| Client command flood delivery | **Fixed and revalidated live with sv_floodProtect 1** | cgame queue in `src/cgame/cg_consolecmds.cpp`; `DATABASE_PRZAC_VALIDATION.md`. |
