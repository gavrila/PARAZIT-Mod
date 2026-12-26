# PARAZIT-Mod Development Progress

## Checkpoint 12 — 3.5.0/3.6.0/3.7.0 implemented and 4.0.0 integrated locally (2026-12-24)

- Implemented 3.5.0 features in `parazit_roadmap.cpp/.h` + `parazit_roadmap_rules.h`, cgame hitmarker/spectator/weather hooks; all optional disabled by default.
- Implemented 3.6.0 competitive progression in SQLite schema v3 (`parazit_database.cpp/.h`) and commands; legacy v2 DB migration verified in unit test and isolated runtime copy.
- Implemented 3.7.0 native Discord queue (`parazit_discord.cpp/.h` + rules), JSONL event/audit/perf logs, WebAdmin RCON helper commands, Python services in `services/parazit_services/` (webadmin, discord, rcon, watchdog, config_validation) and tests.
- Added docs `docs/SERVER_MANAGEMENT.md`, `docs/ROADMAP_FEATURES.md`, `PARAZIT-4.0.0-Development-Reports/IMPLEMENTATION_REPORT.md` and `PACKAGE_CHECKSUMS.md`.
- Version 4.0.0 metadata; generators PASS (451 server CVARs, 534 client registrations, 87 PRZAC rules, 1560 history records). Original 3.2.6 `pak/ui` and `ui_main.cpp` untouched.
- Builds: Windows x64 Release, x86 Release, x64 Debug PASS; CTest 23/23 all three; Python discovery 65 tests / 64 pass / 1 known Windows `crash_supervisor_test` error.
- Runtime smoke (`build/runtime-mandatory-400`, ET:Legacy x86 x86 4.0.0 modules): boot on radar, DB migrated user_version 3 + quick_check ok, configcheck OK, perf output, match_start event log, destructibles enabled 4 objects, backup verified, WebAdmin mute/unmute commands; process stopped; no production/unrelated process touched.
- Local package `build/release-4.0.0-rc1`: PK3 345 files SHA-256 `8f93d488c127455a8d5dc099398799aa3fb212ec761ff0986dfa57bd73314651`; ZIP SHA-256 `a62f8ba96f9636f3c82e08efe61aafcb797dc20962d67b07d6fdf892498e56dc`; 6 modules; 7 service files in ZIP; original UI unchanged.
- Verdict: **4.0.0 STABLE RELEASE** (project-owner authorized 2026-12-26; previous checkpoint evidence preserved; remaining external/manual items are WAIVED BY PROJECT OWNER / NOT TESTED in `KNOWN_ISSUES.md`).

---

# PARAZIT-Mod 3.4.0 Development Progress (historical checkpoints)

## Active branch and baseline

- Development branch: `parazit-3.4.0-development` (created from `dd8e259`, the 3.2.6 development/Stable baseline).
- Validated source commits: `c98dac385a44c50a2ecad439a1f73caf79a8a3ce` (native UI, Profile 2.0, PRZAC retention/admin panels, notification switches, docs/configs/tests), `4f16480f145b963106dff02a5c22c9e1c7c44886` (admin panel reports/actions routed through the existing chat admin parser) and `2cd1757c0f25b735eb2943ff61a29c72cc8688ec` (bounded private CSV report export with review permission, CSV rules and tests).
- Reports commit: see `git log` after `2cd1757` (adds/updates `PARAZIT-3.4.0-Development-Reports/` and this progress record).
- Backup branch: `backup/pre-340-dd8e259` at `dd8e259`.
- Published `main` and tag `v3.2.6` were not modified. No release was published and nothing was pushed.
- Untracked local inputs `TASK.txt` and `prz_logo.webp` were preserved untouched and are not committed.

## Completed checkpoints

### Checkpoint 1 - Repository audit

- Audited existing 3.2.6 systems: 24 menu files, custom ownerdraw UI, Profile/SQLite tables, reports/evidence dashboard, PRZAC server/module checks, server administration commands, existing combat effects, assists, hitmarkers, damage indicators, team balancing, backups and reconnect logic.
- Avoided duplicate implementation of existing systems: additive schema migration and additive command protocol fields are used instead of replacing existing tables/commands.

### Checkpoint 2 - Profile 2.0 (`3.3.1`) and SQLite performance (`3.4.0`)

- Added additive SQLite schema (`PRAGMA user_version = 2`): `player_meta`, `player_records`, `player_weapon_stats`, `match_history`, `player_achievements`, `admin_audit_log` and indexes.
- Added per-weapon deltas, match history rows, assists, records, prestige claims, achievement unlocks and privacy mask enforcement in the leaderboard query.
- Added `parazit_profile_prestige`, optional fourth privacy argument for `parazit_profile_save`, and additive server/client commands (`parazitprofilemeta`, `parazitweapon`, `parazitmatch`) while keeping the legacy `parazitprofile` protocol intact.
- Added Profile 2.0 pages: service record, match history, stats/achievements/privacy/prestige controls.
- Added `tests/profile_v2_test.cpp` (CTest) and `build-tools/benchmark_sqlite.py`.
- Measured SQLite leaderboard query median: 2.98 ms without new index vs 0.12 ms with index on synthetic 5,000-user/20,000-match data (~25x).

### Checkpoint 3 - Native UI redesign (`3.3.0`)

- Added original generated theme in `pak/ui/prz340/` and shaders in `pak/scripts/parazit_theme.shader`; original `przclean/logo.tga` reused unchanged.
- Rebuilt `ingame_main`, `parazit_main`, `parazit_options` with `^1PA^3RAZ^4IT^2-Clan` branding and working navigation.
- Added `pak/ui/parazit_hub.menu`: Security, Administration, Server Information, Config Profiles, HUD Editor, Crosshair Selector, Client CVAR Configurator and Weapon Information pages.
- Added native ownerdraws `UI_PARAZIT_CROSSHAIR_PREVIEW` and `UI_PARAZIT_CVAR_LIST`; added cgame HUD widgets (`cg_parazitHudClock`, `cg_parazitHudStats`, `cg_parazitHudPerf` with X/Y/Scale/Opacity).
- Added four graphics profile cfg files with only registered client CVARs; added UI handlers for HUD save/load/reset, config save/load/backup/restore, CVAR filtering/cycling/reset, server info refresh and admin actions.

### Checkpoint 4 - PRZAC 2.0 (`3.3.2`), panels and notifications (`3.3.3` / `3.3.4`)

- Added `przac_logRetentionDays` retention pruning at PRZAC init (timestamped lines only; malformed lines retained).
- Added server-authoritative `securitypanel` and `adminpanel` handlers with rate limits, role checks (`evidenceReview` / admin level) and no credentials or raw log disclosure.
- Added cgame handlers for `xsecuritypanel`/`xadminpanel`, UI security/admin refresh, private player reporting/evidence links and whitelisted admin action forwarding (`parazitAdminCmd`).
- Added `g_parazitNotifyAssist`, `g_parazitNotifyMultikill`, `g_parazitNotifyStreak`, `g_parazitNotifyFirstBlood`; tracking, XP and records remain unchanged.
- Preserved existing PRZAC protections and permanent removals; no old withdrawn arsenal or external media package is referenced.

### Checkpoint 6 - Private CSV report export (`3.3.2` continuation)

- Added `reportexport` server client-command handler in `src/game/parazit_main_ext.cpp`: requires authenticated `reportReview`, 5-second per-slot rate limit, bounded to 1000 sanitized rows from the last 90 days, writes `przac/reports/reports-<epoch>.csv` under the server mod folder, returns only the relative filename, never broadcasts.
- Added `ReadPlayerReportsForExport` in `src/game/parazit_report_store.h` and `Database::readReportsForExport`.
- Added `src/bgame/parazit_csv_rules.h` with uniformly quoted, length-bounded ASCII fields and spreadsheet formula-injection neutralization; added CTest `parazit_csv_rules`.
- Added Evidence Review button `EXPORT REPORTS CSV (REVIEW)`, UI script `parazitReportExport`, cgame `reportexport` command registration and server-error feedback display.
- Validation after this checkpoint: Windows x64/x86 builds succeed; CTest 17/17 passed; UI/config/profile/menu Python tests passed; package rebuilt and SHA-256 updated in reports. Live file-write export runtime test NOT TESTED.
- Added 14 files/changes in commit `2cd1757c0f25b735eb2943ff61a29c72cc8688ec`.

### Checkpoint 5 - Configuration, documentation and version metadata

- Updated version metadata to 3.4.0 (`releaseChannel = experimental`).
- Regenerated `parazit/parazit.cfg`, `pkg/parazit.cfg.m4`, `pkg/parazit-bind.cfg`, server/client CVAR references and CVAR history.
- Added descriptions for new server/client settings and documented 3.4.0 behavior in `README.md`, `CHANGELOG.md`, configuration/PRZAC/server setup/manual test docs and all six localized index files (EN/RO/DE/HU/PL/FR).

### Checkpoint 7 - Stability and performance audit (`3.4.0`, 2026-12-24)

- Compared the complete local source tree against upstream Xmod `dev-265` (`6331efe35b666c8d24bcd3e6452b21f3d7186e1b`). Full findings and compatibility limits are in `PARAZIT-3.4.0-Development-Reports/stability-performance-audit.md`.
- Server stability: entity budget and expired-event reclaim; bounded flame/impact/rail temp entities; opt-in queued disconnect ACK transport; full 40-character Max-Lives GUID storage and NAT-safe GUID-only enforcement; campaign parser and invalid-campaign guards; bounded campaign XP history/cvars/chunks; mover duration validation; strict client index bounds in match stats, intermission stats and crosshair classification; atomic SQLite schema migration and profile save transactions.
- Client-server communication: NCS/XCS value/command validation; opt-in acknowledged `ncsproto` transport with bounded four-command windows, `ncsblock`/`ncsack`, marker/ACK retry limits and legacy 100 ms fallback; wrap-safe request IDs and `parazit_sync_started`; atomic client NCS rebuild; `vid_restart` request/ACK retry state.
- Hitbox accuracy: advanced mode 5 right torso zone corrected to `ZONE_TORSO_RIGHT`; confirmed mirrored lean right-vector fix in modes 4-6 (already present and now guarded); restored `cg_delag` opt-out/default, `g_antilag` gate and exact-frame antilag snapshot handling.
- Added `tests/parazit_ncs_transport_test.cpp`, `tests/parazit_stability_rules_test.cpp` and `tests/stability_audit_test.py`; regenerated server/client/CVAR references.
- Validation: Windows x64 and x86 Release builds succeeded; CTest 19/19 passed on both architectures; Python stability audit (33 guards), debriefing (5), profile menu (6), combat media (15) and configuration release (5) passed; full Python discovery ran 42 tests with only the known Windows `crash_supervisor_test`/`systemd-analyze` environment error.
- Runtime in-game validation (64-player/map_restart/vid_restart/reconnect/hitbox visuals) NOT TESTED in this session; Linux/macOS/Android/WASM CI pending. No release or push performed.

### Checkpoint 8 - Priority 4 Omni-Bot, Priority 5 performance, regression, 64-slot runtime and package (`3.4.0`, 2026-12-24)

- Omni-Bot stability (`src/omnibot/et/g_etbot_interface.cpp`, `src/game/g_client.cpp`, `src/game/g_main.cpp`): bounded entity/client handles; deferred goal overflow no longer fatal and requires loaded library; idempotent init, interface cleanup on failed load, `omnibot_playing=0` when disabled; init/shutdown/cache resets; null-safe entity events; bounded console args and MG42 names; carried/managed fill bots dropped or rejected when Omni-Bot is disabled/unloaded. Added `tests/omnibot_stability_test.py` (6 tests) wired into CI workflows.
- Performance: extended `build-tools/benchmark_sqlite.py` with write transactions; added `tests/parazit_hotpath_benchmark.cpp` target; single-pass team explosive counters (`G_CountTeamExplosives`), once-per-frame artillery threat cache (`G_RefreshArtilleryThreats`, pure `ArtilleryThreatNear`), single-format airstrike configstring and single-pass `ParazitNcsValueFits`. Added `tests/hotpath_regression_test.py` (5 tests) and updated `performance/performance-summary.md` with fresh read/write and hot-path measurements; unmeasured axes marked NOT TESTED.
- 64-slot runtime stress (isolated ET:Legacy 2.86.2 + installed Omni-Bot 0.93 copied to isolated mod dir): Omni-Bot load, managed fill bots, `map_restart` with bots, disable + restart (no fill bots, `omnibot_playing=0`), re-enable, 60 bots in `sv_maxclients 64`, stress `map_restart`, map change to `radar`, clean `quit` exit 0. Stress exposed `tinfo` exceeding the 1022-byte reliable limit for a 60-player team; fixed with bounded legacy prefix plus `parazit_tinfo=1` `tinfo2` chunking (`src/bgame/parazit_tinfo_rules.h`, `g_team.cpp`, `cg_servercmds.cpp`, `cg_main.cpp`); added CTest `parazit_tinfo_rules`. Final stress run: `RELIABLE_OVERFLOW_LINES=0`, no crash/error lines.
- Validation: Windows x64/x86 Release rebuilt (modules + tests); CTest 20/20 on both; Python discovery 53 tests, 52 pass, only known Windows `crash_supervisor_test`/`systemd-analyze` error; generators regenerated (564 client registrations/529 names, 1,538 historical records including `parazit_tinfo`).
- Packaging: final local package in `build/release-3.4.0-final`; PK3 363 files zip-verified, no private/runtime files; new SHA-256 in `PARAZIT-3.4.0-Development-Reports/validation/build-and-test-results.md`.
- Graphical client unattended `+connect` still did not complete past server-address resolution; live `tinfo2` client reception, `vid_restart`, reconnect sync, interactive menus, screenshots and in-game hitbox visuals remain NOT TESTED/BLOCKED. Other platform toolchains remain unavailable locally. No publish/push performed. Local checkpoint commit: `dccdeea`.

## Validation evidence

- Windows x64 Release modules: build succeeded (`build/msvc-x64`).
- Windows x86 Release modules: build succeeded (`build/msvc-x86`).
- CTest x64/x86 Release: 20/20 passed on both, including `profile_v2`, `parazit_csv_rules`, `parazit_ncs_transport`, `parazit_stability_rules` and `parazit_tinfo_rules`.
- Python tests: 53 discovered, 52 passed; `crash_supervisor_test` cannot run on Windows because `systemd-analyze` is unavailable (environment blocker for that Linux-only check). Focused guards: stability 33, Omni-Bot 6, hot-path 5, configuration 5, combat media 15, debriefing 5, profile menu 6, UI 9.
- Generators: `generate_server_configs.py`, `generate_client_reference.py`, `generate_cvar_history.py` all passed.
- Benchmarks: `sqlite_benchmark.json` and `hotpath_benchmark.json` regenerated; summary in `performance/performance-summary.md`.
- Packaging: `package_release.py --platforms windows-x86 windows-x64 --output build/release-3.4.0-final` verified package contents and integrity; SHA-256 recorded in reports.
- Runtime (isolated loopback, custom `fs_game`, no external media): ET:Legacy 2.86.2 loaded the final package/modules, initialized PRZAC and SQLite (`user_version 2`, `quick_check = ok`); Omni-Bot 0.93 lifecycle, `map_restart`, disable cleanup, 60-bot 64-slot stress and map change to `radar` passed with zero reliable-overflow warnings and exit code 0.
- Graphical client/menu walkthrough, screenshots, `vid_restart`, live `tinfo2` reception and in-game hitbox visuals: NOT COMPLETED/BLOCKED in this session; no pass claimed.

## Remaining work / resume instructions

1. Run an interactive or UI-automation runtime pass on a desktop session covering every new menu, HUD editor, crosshair preview, CVAR configurator, profile pages, security/admin panels, graphics profiles, save/load/reset, ESC/BACK, 4:3/16:9/ultrawide, and capture real in-game screenshots; also verify live `tinfo2` chunk reception, client `vid_restart`, reconnect and hitbox visuals.
2. Run CI matrix for Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android and WASM; fix any platform compiler issues. Only Windows x86/x64 were locally built here.
3. Run Linux `crash_supervisor_test` where `systemd-analyze` is available.
4. Complete a full two-client human gameplay regression smoke (PRZAC ForceCvar with PRZAC off, tactical ping privacy, reconnect, map end/READY, existing features) before any publication decision.
5. Do not publish the 3.4.0 candidate or update Stable tags/releases without explicit maintainer authorization and all required gates passing for the exact commit.

### Checkpoint 9 - Mandatory real runtime validation and scheduled pause (`3.4.0`, 2026-12-24)

- Paused at 09:30 local on `parazit-3.4.0-development` (source HEAD `6f96b9e`, checkpoint commit `928c947`), with automatic continuation scheduled and VERIFIED for 2026-12-25 00:00 local (`NextRunTime=2026-12-25 00:00:00 -08:00`) via Windows Task Scheduler task `PARAZIT-340-AutoResume` (single enabled trigger, InteractiveToken, MultipleInstancesPolicy=IgnoreNew, runner `Resume-OpenCodeSession.ps1` with mutex/lock/duplicate-session guard) using `opencode run --session ses_d5771f83cffeuPZFLI4hHh8IGI --model opencode-go/deepseek-v4.1-flash --auto`.
- OpenCode session: `ses_d5771f83cffeuPZFLI4hHh8IGI`; model DeepSeek V4.1 Flash 1214; project directory `C:\Users\Gavrila\Documents\GitHub\PARAZIT-Mod`.
- Created isolated runtime root `build/runtime-mandatory-340/` with `RESUME_STATE.json`, `Resume-OpenCodeSession.ps1`, staged final package modules/PK3/PRZAC/Omni-bot, isolated basepaths (`etlegacy-base`, `et260-base` with stock pak0-2 copied, no stable `parazit` folder), server/client home dirs and `evidence/` screenshots/logs.
- Phase 1 PASS: ET:Legacy 2.86.2 dedicated server on loopback UDP 27962 with fs_game parazit, radar, `sv_maxclients 64`, `logfile 2`; getstatus reports `PARAZIT-Mod` / `3.4.0` / protocol 84; only final `parazit-3.4.0.pk3` and `qagame_mp_x86.dll` loaded, zero 3.2.6 references; SQLite/PRZAC/Omni-bot 0.93 initialized. (Port 27960 was occupied by unrelated local etlded PID 6560, left untouched.)
- Real ET:Legacy 2.86.2 client connected successfully. Previous address-resolution stall diagnosed as local client source port 27960 collision with the unrelated server; launching client with `+set net_port 27963` fixed reply routing. Client loaded final PK3/UI/cgame, entered spectator, `/team b` joined Allies and spawned in-game with HUD; `/vid_restart` recreated renderer/cgame and restored HUD; menu screenshots and logs captured. Menu mouse clicking requires `+set in_mouse 2` (ET:Legacy `in_mouse 0` disables the mouse; raw mode 1 ignores injected mouse events).
- Omni-Bot progressive stress script `Run-OmniBotStress.ps1` completed Stage 8 (300 s, 8 balanced bots across all 5 classes, map_restart and kickall/repopulate checkpoints, 34 bot kills, 12 voice events, 0 bad/reliable-overflow lines, CPU ~0.3%, RAM ~138 MB; summary/metrics/run log in `evidence/`). Stages 16/32/48/60/64 and final 63+1 30-minute stress remain.
- ET 2.60b dedicated server (etded.exe, port 27964, `com_hunkMegs 256`, `com_zoneMegs 64`) loaded the final 3.4.0 package and reported `PARAZIT-Mod 3.4.0`/protocol 84; ET 2.60b graphical client (port 27965) connected, loaded new cgame/UI, joined Allies and spawned in-game with HUD (screenshots `client-et260-ingame2.png`). Non-fatal legacy missing shader image warnings for `gfx/limbo/cm_ic_*` observed and recorded.
- All isolated test processes started during this validation were stopped safely for the pause; logs, screenshots, metrics and checkpoint state preserved. Remaining runtime, stress, hitbox, performance comparison, reports and final packaging tasks are listed in `TASKS.md` and `RESUME_STATE.json`; no release or push performed.

### Checkpoint 10 - Runtime validation completion + restored 3.2.6 Stable menus (`3.4.0`, 2026-12-24)

- Finished the running Omni-Bot stress stage before UI changes: progressive 8/16/32/48/60-bot stages and final 63 bots + 1 real ET:Legacy client (1808 s / 30.1 min; 3066 bot kills, 959 voice, 0 bad/error/overflow lines, max hitch 1199 ms, RAM end 126.9 MB). Server-only 64-bot attempt reached 63 bots; ET:Legacy 2.86.2 returned `No free slots!` for the 64th bot on `sv_maxclients 64` (documented limitation).
- Real client/network validation: ET:Legacy `vid_restart` under 32-bot load, map changes/reconnect, ET 2.60b connect/spawn/HUD + server `map_restart` re-auth; SQLite `user_version=2`, `quick_check=ok`, bot/client users persisted; zero reliable-command overflows.
- **Restored original PARAZIT-Mod 3.2.6 Stable UI exactly** per maintainer directive: `pak/ui` (46 files) and `src/ui/ui_main.cpp` restored from v3.2.6 tag (which matches installed `parazit-3.2.6.pk3` UI entries), removing 3.4.0 `prz340` theme, `parazit_hub.menu`, theme shader/generator, graphics profile preset cfgs and HUD editor widgets/cvars. All 3.4.0 backend improvements preserved (server stability, NCS/RPCS/XCS + `tinfo2`/legacy fallback, reliable overflow guards, hitbox/antilag, Omni-Bot, SQLite, Profile 2.0 backend, PRZAC security/CSV, performance).
- Updated `tests/ui_redesign_test.py` to exact v3.2.6 hashes + removal/preservation assertions; updated docs/README/CHANGELOG/localized indexes and generated client/CVAR references (530 registrations/495 names; 1,504 history records). Rebuilt Windows x64/x86: PASS; CTest 20/20 both; Python discovery 51 tests / 50 pass / only known Windows `crash_supervisor_test` error.
- Rebuilt final local package `build/release-3.4.0-final`: PK3 345 files SHA-256 `1a70fb59647776b08b814fa270a4ed22e51124b5f4824a0a0fec63dac1084bbd`, ZIP `f5586ab4bd0fc8158c6862d8aa0b57d507447014fd444fffbd90b08e30014fbd`. Final-package ET:Legacy client rendered original 3.2.6 MAIN MENU (`evidence/restored-legacy-ingame-menu.png`) and original Limbo (`evidence/restored-legacy-limbo.png`).
- Reports created: RUNTIME_VALIDATION, ETLEGACY_COMPATIBILITY, ET260B_COMPATIBILITY, OMNIBOT_STRESS_TEST, OMNIBOT_STABILITY_REPORT, HITBOX_RUNTIME_TEST, HITBOX_VALIDATION_REPORT, SERVER_STABILITY_AUDIT, NETWORK_OPTIMIZATION_REPORT, PERFORMANCE_BENCHMARKS, XMOD_UPSTREAM_COMPARISON, REGRESSION_TEST_RESULTS, PLATFORM_BUILD_MATRIX, PACKAGE_CHECKSUMS, RELEASE_READINESS. Verdict: NOT READY FOR PUBLICATION; blockers explicitly listed. No push/tag/release; 3.2.6 Stable unchanged.

### Checkpoint 11 - Final blocker resolution complete (`3.4.0` RC, 2026-12-24)

- Final blocker resolution from local commit `7a35a41` completed on `parazit-3.4.0-development`; original 3.2.6 Stable menus/UI kept exactly; exhaustive menu/resolution matrix **WAIVED BY PROJECT OWNER**.
- Server stability: investigated reported 1199 ms hitch -> occurred 100 ms after `map_restart`; all 9 final63 hitches correlate with startup/map/map_restart synchronous engine world load/InitGame (SQLite open, PRZAC, Omni-Bot init); zero steady gameplay hitches. Accepted full capacity 63 Omni-Bot + 1 real client; 64th server-only bot refused `No free slots!`; 64-pure-bot target removed from mandatory blockers. No source change from hitch investigation.
- Hitbox runtime validation: real ET:Legacy client + Omni-Bot testbot; visual hitbox overlays PASS for modes 4/5/6 in standing/crouch/prone/lean-left/lean-right (15 screenshots); real shot traces confirmed standing `HEAD`+`TORSO` (+limbs) each mode with yellow hit flashes; crouch/prone hits mode 5; antilag `snap.lerp` vs client `cg_delag 0` delta 0/no rewind PASS; moving-target hit and lean-hit registration NOT TESTED; no weapon damage/balance modified.
- Compatibility: capability-less ET:Legacy test client (test-only cgame defaults 0, not shipped) with 63 bots + 1 human PASS for vid_restart, map_restart, reconnect, 0 overflow; ET 2.60b capability-less connect/auth/join/limbo + 8 bots + map_restart PASS (in-game spawn variant NOT TESTED; modern ET260 spawn/HUD PASS earlier); modern clients capability keys 1; real 3.2.6 Stable client FAIL by explicit Version Mismatch guard.
- Campaign/transitions/DB/PRZAC: campaign mode start + timelimit transition oasis->battery PASS (single transition; full 3-map cycle NOT TESTED); repeated map changes + 2x map_restart with 8 bots preserved and client reauth PASS; XP/Profile save+restore PASS; live backup verified + rotation + restore drill PASS; SQLite quick_check ok; PRZAC retention PASS; live CSV export + level-0 permission denial PASS.
- Discovered/fixed defect: ET:Legacy `sv_floodProtect 1` silently dropped cgame admin/report client commands while PRZAC scan active; added `CG_QueueParazitClientCommand` quiet-window queue in `src/cgame/cg_consolecmds.cpp`; rebuilt x64/x86 cgame; live `/reportexport` revalidated with `sv_floodProtect 1`.
- Real performance comparison: 3.2.6 vs 3.4.0 server with 16/32/48/63 Omni-Bots (60 s each, same host/map/settings): 3.4.0 CPU lower at 32/48/63 (-15.8/-9.8/-7.6%) and noise at 16 (+0.04 pp); private RAM equal; status response similar; 0 hitches/bad/overflows both; client FPS/frame-time/network/snapshot/bot-internal/leak profiling NOT TESTED; no overall gain claim from microbenchmarks.
- Final builds/tests: Windows x64/x86 Release + x64 Debug PASS; CTest 20/20 all three; Python 51 tests/50 pass/1 known Windows `crash_supervisor_test` error; focused suites and generators PASS. Package rebuilt: PK3 345 files SHA-256 `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402`; ZIP SHA-256 `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb`; original 3.2.6 UI 46/46 verified; no redesign/private entries.
- Reports added/updated: `SERVER_HITCH_INVESTIGATION.md`, `COMPATIBILITY_FALLBACK_TEST.md`, `DATABASE_PRZAC_VALIDATION.md`, `PERFORMANCE_COMPARISON_326_340.md`, `RELEASE_READINESS.md`, `HITBOX_RUNTIME_TEST.md`, `HITBOX_VALIDATION_REPORT.md`, `NETWORK_OPTIMIZATION_REPORT.md`, `OMNIBOT_STABILITY_REPORT.md`, `PERFORMANCE_BENCHMARKS.md`, `PLATFORM_BUILD_MATRIX.md`, `PACKAGE_CHECKSUMS.md`, `RUNTIME_VALIDATION.md`, `ETLEGACY_COMPATIBILITY.md`, `ET260B_COMPATIBILITY.md`, `feature-status.md`, `REGRESSION_TEST_RESULTS.md`, `validation/build-and-test-results.md`, `README.md`. Added root `ROADMAP.md`, `PROGRESS.md`, `TEST_RESULTS.md`, `KNOWN_ISSUES.md`, `PERFORMANCE_REPORT.md`, `SECURITY_AUDIT.md`, `RESUME_STATE.json`.
- Verdict: **RELEASE CANDIDATE — NOT READY FOR PUBLIC STABLE PUBLICATION**. Blockers: cross-platform builds/CI, full client/frame/network profiling, moving/lean hitbox registration, full campaign cycle, capability-less ET260 spawn variant, maintainer approval. Local final commit + local annotated RC tag `v3.4.0-rc1`; no push/remote tag/publish; 3.2.6 Stable untouched; `TASK.txt`/`prz_logo.webp` preserved.
- Phase 2 (3.5.0) and subsequent roadmap phases are not implemented/validated yet; tracked in `ROADMAP.md`/`PROGRESS.md`.

## Key files

- Profile/DB: `src/game/parazit_database.*`, `src/game/parazit_globals.*`, `src/cgame/cg_servercmds.cpp`, `pak/ui/parazit_playerprofile.menu`, `tests/profile_v2_test.cpp`.
- UI: restored exact v3.2.6 `pak/ui/*` (46 files) and `src/ui/ui_main.cpp`; `src/cgame/cg_draw.cpp`, `src/cgame/cg_main.cpp`.
- Panels/PRZAC/admin: `src/game/parazit_main_ext.cpp`, `src/game/przac/przac_server.cpp`, `src/cgame/cg_consolecmds.cpp`.
- Reports: `PARAZIT-3.4.0-Development-Reports/`; root roadmap/status docs `ROADMAP.md`, `PROGRESS.md`, `TEST_RESULTS.md`, `KNOWN_ISSUES.md`, `PERFORMANCE_REPORT.md`, `SECURITY_AUDIT.md`, `RESUME_STATE.json`.
