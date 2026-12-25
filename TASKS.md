# PARAZIT-Mod 4.0.0 persistent task checklist (local integration candidate)

Last updated: 2026-12-25
Branch: `parazit-3.4.0-development` (local only; no push/publish)

## Production fixes requested for 3.4.0 development (2026-12-24/25)

- [x] **commands.db shortcut expansion fix:** shared `parazit::ExpandCustomCommand` / `G_FillChatShortcutValues` in `src/bgame/parazit_chat_shortcuts.h`, `src/game/g_parazit.cpp/.h`, `src/game/cmd/CustomCommand.cpp`; all 11 shortcuts + legacy `[n]`/`[d]`/`[1..9]`; `[d]` target-vs-last-killer conflict resolved; player context, color restore, RCON safety, injection sanitization, non-recursion, bounded output; semicolon/playsound preserved; existing commands.db compatible. Runtime PASS on isolated ET:Legacy 2.86.2 + real client + Omni-Bot 0.93 with 229 commands alive/dead, combined + individual + sound; unit tests `parazit_custom_command_rules_test`; report `SHORTCUT_VALIDATION.md`.
- [x] **LAST STAND newline fix:** `src/game/Client.cpp` cp command uses actual newline escape; source guard `tests/parazit_production_fixes_test.py`.
- [x] **!help redesign:** categories Server/Admin/Funny with exact ET titles, white 5-column auto-width alphabetical layout, counts, separators/blank lines, total, hidden empty categories, `!help server|admin|funny|commandname`, permission-safe detail, paged/bounded output via `Page::report`; verified level 0/1/2, 229 custom commands (322 total), live `!dbload` new command, screenshots `help-output-page1..4.png`; tests `parazit_help_rules_test`; report `HELP_REDESIGN_VALIDATION.md`.
- [x] Original 3.2.6 menus/UI unchanged; production server and 3.2.6 Stable untouched.
- [x] 3.4.0 fix package regenerated locally: branch `parazit-3.4.0-fix` commit `f705196`, local tag `v3.4.0-rc2`, output `build/release-3.4.0-fix`; PK3 SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`, ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`; CTest 22/22 x64/x86, Python 54/53/1 known Windows error; UI 46/46 exact. 4.0.0 package also rebuilt with fixes (`PACKAGE_CHECKSUMS.md`). No push/publication; production and 3.2.6 Stable untouched.

## Roadmap 3.5.0-4.0.0 execution state

- [x] 3.5.0 gameplay/performance sources, CVARs, tests (rules + DB), server runtime smoke (configcheck/perf/destructibles/weather event/logs), build.
- [x] 3.6.0 schema v3 migration and competitive methods/commands, unit tests (legacy migration/privacy/ELO/seasons/clans/claims), runtime migration smoke.
- [x] 3.7.0 native Discord queue + loopback mock test; JSONL events/audit/perf; WebAdmin RCON helpers runtime smoke; Python WebAdmin/Discord/RCON/Watchdog/config validation + 14 tests.
- [x] 4.0.0 integration: version/config/reference regeneration, x64/x86 Release + x64 Debug builds, CTest 23/23 all three, Python 64/65 (1 known Windows error), UI unchanged, local package `build/release-4.0.0-rc1` + checksums.

## 4.0.0 final validation progress (2026-12-25)

- [x] **Discord Phase 1 automated**: event mask 0..127 exhaustive tests, all 7 event hooks, Unicode/ET color/mention/JSON escaping, forum `thread_name` payload, bounded queue 128 pending + overflow reject, rate-limit spacing, status-0 retry/recovery, Linux/macOS libcurl source path, Python tailer `nativeDiscord` skip / opt-in duplicate flag, expanded 14 service tests.
- [x] **Discord live native delivery (authorized)**: real forum-channel webhook on isolated ET:Legacy server; all 7 event types (match_start, join, audit, chat, kill, match_end, leave) delivered; 10 messages total, all HTTP 204 attempts=1; prefix `[PARAZIT 4.0.0 TEST]`; mention parsing disabled; first attempt found/fixed HTTP 400/220001 missing forum `thread_name` by adding `g_parazitDiscordThreadName`/`g_parazitDiscordPrefix`; notifications disabled and isolated runtime removed; `DISCORD_LIVE_VALIDATION.md`; no credentials in Git/reports/logs/packages.
- [x] **Runtime Phase 2 real client**: LAST STAND direct `cp` notification screenshot with no literal `\n`; rain + live snow CVAR switch visuals; destructibles init (4 objects); maprate rating/audit; `/season`, `/elo`, `/clan`, `/mastery`, `/career` real responses + SQLite v3 rows; bot-only claim failure path `0/1` (bots excluded) plus **two-real-client human-vs-human daily/weekly claim success** (+10/+25 XP), repeat idempotency rejection, `challenge_claims`/audit rows; roadmap Print/LMS double-escaped newline bug fixed; `maprate` console alias added for `rate` client-cvar collision.
- [x] **Campaign cycle**: full isolated `radar -> oasis -> goldrush -> radar` rotation in gametype 4 with match events and client reconnects; timelimit-driven (objective-capture playthrough NOT TESTED).
- [x] **Progressive stress 4.0.0**: 8/16/32/48/60/63+real-client (35s stages; 32-bot `map_restart`; 180s final 63+1) PASS: exact populations, 0 bad/overflow, one 883 ms map_restart hitch, final 64 connected (63 bots + 1 human), RSS 124.9-157.8MB, max server CPU 37.4%, min avg game FPS 20.1; `RUNTIME_VALIDATION.md` + `stress400_summary.json`.
- [x] **Lifecycle/integrity**: real-client `vid_restart` under 63 bots PASS, reconnect PASS, backup verified snapshot + snapshot `quick_check=ok`, runtime DB `quick_check=ok`, PRZAC/Omni-Bot init PASS, processes stopped.
- [x] Final automated gates: generators (453 CVARs/401 configurable; 534 client registrations/499 names; 87 PRZAC rules; 1564 history records), CTest 25/25 x64 Release/x86 Release/x64 Debug, Python discovery 70 tests/69 pass/1 known Windows `crash_supervisor_test` error, configuration release 5/5, builds PASS.
- [x] Cross-platform CI builds on PR #29 at code commit `bbfe398`: Windows x86/x64, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel/Apple Silicon universal + glibc load checks, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, quick Linux, unified release package, Sphinx docs PASS; run https://github.com/gavrila/PARAZIT-Mod/actions/runs/51779794985.
- [x] **Prerelease publication**: branch pushed to `origin/parazit-3.4.0-development`, draft PR #29 opened, CI green on code commit `bbfe398`; annotated tag `v4.0.0-rc2` (commit `a8c4c71`) pushed and GitHub prerelease published at https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0-rc2 with 12 verified assets (Windows rc2 ZIP/PK3, multiplatform Full/Windows/Linux/macOS/Android/WASM/Server-Configs/Docs, manifests); clearly labeled **NOT Stable**; `main`/3.2.6 untouched.
- [ ] Stable gates remaining: cross-platform runtime validation (incl. Linux/macOS native Discord curl runtime), full profiling/client FPS/network/snapshot/heap, moving/lean hitbox registration, objective-driven campaign, ET260 capability-less spawn, LMS runtime, full hitmarker/headshot/spectator visual matrix, production Web Admin/TLS/soak, PRZAC evidence/fuzz, final Stable approval/publication decision. **4.0.0 NOT Stable.**

---

# PARAZIT-Mod 3.4.0 persistent task checklist (historical)

Last updated: 2026-12-24
Branch: `parazit-3.4.0-development`
Baseline: `a0bf517`; stability/performance audit commit: `6d4f9f5`; Omni-Bot hardening commit: `e3de3cb`
Local only: nothing pushed or published.

## Completed in the preceding stability & performance audit

- [x] Priority 1 server stability audit (entity budget, queued disconnects, Max-Lives GUID/NAT, campaign/mover guards, client index bounds, SQLite transactions)
- [x] Priority 2 NCS/RPCS/XCS compatibility audit (bounded transport, value validation, request IDs, retries, atomic client rebuild)
- [x] Priority 3 hitbox accuracy audit for modes 4-6 (mirrored lean right vector, advanced right torso zone, antilag opt-out/exact frame)
- [x] Initial regression tests from that audit (CTest 19/19 x86/x64, stability source guards)
- [x] Initial audit report (`PARAZIT-3.4.0-Development-Reports/stability-performance-audit.md`)

## Unfinished requirements to track

### Priority 4 - Omni-Bot stability

- [x] Audit Omni-Bot load/unload, missing DLL, init/shutdown, map_restart and warmup lifecycle paths for crashes and stale entity/client handles.
- [x] Audit bot connect/begin/spawn/disconnect/respawn paths, bot entity deletion, bot slot release and bot count reset when Omni-Bot is disabled.
- [x] Audit `Bot_Interface_AddManagedBot` / fill roster logic for invalid slot handling, roster continuity after warmup/map_restart and failure paths.
- [x] Audit all `Bot_Event_*` and `Bot_Util_SendTrigger` call sites for null checks and events emitted before load / after shutdown.
- [x] Fix confirmed Omni-Bot stability issues and add focused regression tests/source guards.
- [x] Document Omni-Bot audit evidence and runtime test limits.

Priority 4 evidence (2026-12-24):
- `src/omnibot/et/g_etbot_interface.cpp`: bounded entity-handle/client index validation (`ValidEntityIndex`, `ValidBotClient`, `EntityFromHandle`, `HandleFromEntity`); `AddDeferredGoal` no longer fatal-errors on overflow and ignores non-MG42/null entities; `SendDeferredGoals`/`UpdateGoalEntity`/`DeleteMapGoal` require `IsOmnibotLoaded()`; `Bot_Interface_Init` is idempotent, deletes the ET interface on failed DLL load and resets `omnibot_playing=0` when disabled; `Bot_Interface_Shutdown`/`InitHandles` reset deferred goals, smoke cache and MG42 cache; `Bot_Event_EntityCreated` null-checks before smoke-cache access and validates entity index; `Bot_Event_EntityDeleted`/`Bot_Queue_EntityCreated` validate indices; `Bot_Util_CheckForSuicide` guards zero reinforcement timers; `Bot_Event_ConsoleCommand` bounds `Arguments::MaxArgs`; `Bot_Interface_AddManagedBot` validates name; `Bot_Interface_Update` clamps `g_maxclients`; all bot event target checks use valid bot clients; bounded MG42 name copies (`Q_strncpyz`, cache cap 64).
- `src/game/g_client.cpp`: `ClientConnect` rejects carried bots for `isBot && !firstTime` when Omni-Bot is disabled or the library is not loaded.
- `src/game/g_main.cpp`: `PRZRosterFrame` drops tracked fill bots and resets roster difficulty when Omni-Bot is disabled/unloaded.
- `src/omnibot/et/g_etbot_interface.h`: exposes `IsOmnibotLoaded()` to the game module.
- Regression guard: `tests/omnibot_stability_test.py` (6 tests) wired into three CI workflows; Windows x64/x86 Release builds succeed, CTest 20/20 both, Python guard suite passes.
- Runtime evidence (isolated ET:Legacy 2.86.2 + installed Omni-Bot 0.93 copied to isolated mod dir): managed fill bots added, `map_restart` with bots PASS, disable + restart drops fill bots and sets `omnibot_playing=0` PASS, re-enable PASS; see `PARAZIT-3.4.0-Development-Reports/validation/runtime-omni-bot-stress.md`.

### Priority 5 - Performance optimization and benchmarks

- [x] Reproduce and extend SQLite benchmark (`build-tools/benchmark_sqlite.py`), confirm current numbers on this tree.
- [x] Audit and optimize hot server paths (per-frame loops over MAX_CLIENTS/MAX_GENTITIES, repeated lookups, string/formatting work) without protocol changes.
- [x] Audit and optimize hot client/HUD paths where safely measurable.
- [x] Add repeatable benchmarks for additional performance axes: server/client CPU loops where testable offline, SQLite write-path/profile queries, memory/entity budget behavior.
- [x] Record before/after benchmark evidence in development reports; mark axes that cannot be measured in this environment as NOT TESTED with reason.

Priority 5 evidence (2026-12-24):
- SQLite (`performance/sqlite_benchmark.json`, `performance/performance-summary.md`): leaderboard 2.70 ms -> 0.19 ms (13.87x); match history 1.62 -> 0.17 ms; save_player_totals 64-user batch 623.77 ms -> 8.52 ms (73.21x) vs autocommit; record_match 1.63x, record_progress_kill 1.93x, set_player_profile 1.99x.
- Server hot paths: `G_CountTeamExplosives` single pass per frame replaces four entity scans; `G_RefreshArtilleryThreats` + pure `ArtilleryThreatNear` replaces per-client entity scans; `G_Update_CS_Airstrikes` single bounded formatting; `ParazitNcsValueFits` single-pass control/length check.
- Hot-path benchmark (`tests/parazit_hotpath_benchmark.cpp`, `performance/hotpath_benchmark.json`): explosive counters 6.70 -> 1.80 us/frame (3.72x); artillery hint 14.20 -> 2.30 us/frame (6.17x, 11 pending shells); NCS validation ~203.6 -> 55.6 ns/call (~3.7x); results cross-checked against legacy implementations.
- Client/HUD audit: reviewed `CG_DrawActiveFrame` frame hooks, cvar update/forced cvar paths, compass voice loop, scoreboard/fireteam loops, MultiView capture; no behavior-preserving change with measurable offline evidence identified. Rendering/HUD timing, memory, network, download and profiler full-frame axes are NOT TESTED with reasons in `performance-summary.md`.
- Regression guard: `tests/hotpath_regression_test.py` (5 tests) wired into CI workflows.

### Full regression testing

- [x] Run full Python test suite and record known environment-only error if still present.
- [x] Run full CTest on Windows x64 and x86 Release after all changes.
- [x] Re-verify generated server configs, client reference, CVAR history, package/media tests.
- [x] Audit remaining `TODO`/known issues docs and add missing regression coverage for touched systems.

Evidence: CTest 20/20 x64 and 20/20 x86 (includes `parazit_tinfo_rules`, `parazit_ncs_transport`, `parazit_stability_rules`); Python discovery 53 tests / 52 pass / 1 known environment error (`crash_supervisor_test.py`, `systemd-analyze` missing on Windows); focused suites pass (stability 33 guards, Omni-Bot 6, hot-path 5, configuration 5, combat media 15, debriefing 5, profile menu 6, UI 9). Generators verified 424 server cvars, 564 client registrations/529 names, 1,538 historical records.

### 64-player server stress testing

- [x] Validate MAX_CLIENTS=64 array/bounds assumptions across game/cgame/UI/server paths.
- [x] Test available server stress scenario(s) in an isolated loopback environment (or document environment blocker).
- [x] Check map_restart / reconnect behavior under 64-slot load; fix confirmed issues.

Evidence: Isolated ET:Legacy 2.86.2 `sv_maxclients 64` with 60 Omni-Bot clients: map_restart under load PASS, 60 bots present after restart, map change to `radar` PASS, exit 0, no error lines. Stress exposed `tinfo` reliable command >1022 bytes for a 60-player team; fixed via bounded legacy prefix + `parazit_tinfo=1` `tinfo2` chunking (`src/bgame/parazit_tinfo_rules.h`, `g_team.cpp`, `cg_servercmds.cpp`, `cg_main.cpp`); CTest `parazit_tinfo_rules` PASS; final runtime `RELIABLE_OVERFLOW_LINES=0`. Human 64-client gameplay remains NOT TESTED.

### Runtime map_restart and vid_restart testing

- [x] Discover installed ET:Legacy/ET 2.60b binaries safely; create isolated loopback test area without touching production files.
- [x] Run isolated dedicated server map_restart / nextmap / warmup sequence if engine is available; otherwise document blocker.
- [x] Run client connect + map_restart + vid_restart/reconnect synchronization test if graphical runtime available; otherwise document blocker.
- [x] Capture sanitized logs/evidence for any runtime tests performed.

Evidence: Installed ET:Legacy 2.86.2 (`etlded.exe`, `etl.exe`) and ET 2.60b discovered; isolated test areas under `build/runtime-3.4.0-*`; dedicated server sequence (warmup, `map_restart`, disable/enable, stress restart, `map radar`, quit) PASS; sanitized excerpt in `validation/runtime-omni-bot-stress-excerpt.log` and report `validation/runtime-omni-bot-stress.md`. BLOCKER: ET:Legacy graphical client launched with renderer/UI module load and no menu/module errors, but unattended `+connect` stalled at server-address resolution; `vid_restart`/reconnect/live `tinfo2` client reception and interactive client testing remain NOT TESTED.

### In-game hitbox validation

- [x] Validate hit modes 4-6 mirrored lean hitboxes in-game if graphical test runtime is available.
- [x] Validate advanced right torso zone and antilag opt-out/exact-frame behavior; otherwise document blocker.
- [x] Record source-only vs runtime evidence explicitly.

Evidence: Source/unit evidence only: mirrored lean right-vector negation confirmed for modes 4-6, Advanced right torso uses `ZONE_TORSO_RIGHT`, antilag opt-out/exact-frame tests pass. BLOCKER: in-game visual hitbox validation NOT TESTED because unattended graphical client testing is blocked in this environment (no interactive desktop/UI automation).

### Remaining platform builds

- [x] Windows x86/x64 MSVC Release builds (repeat after final changes).
- [x] Linux x86_64/x86/ARM64 builds if local cross toolchain is available; otherwise document blocked toolchain and ensure CI workflow coverage.
- [x] macOS Intel/ARM64 builds if toolchain/CI available; otherwise document blocker.
- [x] Android and WASM builds if NDK/emsdk available; otherwise document blocker.
- [x] Verify CI workflow files include new tests and remain syntactically valid.

Evidence: Windows MSVC x64/x86 Release builds PASS after final changes. BLOCKED locally: no `g++`, `make`, `bash`, `clang++`, `cmake`/`ctest` on PATH (CMake/CTest only in Visual Studio path), no `C:\msys64`, `emsdk`, Android NDK, Java/dotnet; only Windows MSVC toolchains available. CI workflow YAML parsed OK; new tests (`omnibot_stability_test.py`, `hotpath_regression_test.py`) and CTest target are wired.

### Packages and checksums

- [x] Rebuild local Windows x86/x64 modules and release package `parazit-3.4.0.pk3` / `.zip` from final source.
- [x] Verify package contents/integrity and record new SHA-256 checksums in reports.
- [x] Confirm package has no unrelated local/untracked or private files.

Evidence: `build/release-3.4.0-final/parazit-3.4.0`: PK3 16,506,175 bytes SHA-256 `4ca9beb3d3299ff447f110f3bbd546a5344daea9fb9ec40ef101e9c3f0cca1dd` (363 files, `testzip() = None`, dat marker/theme/profile present, no private/runtime entries); ZIP 22,250,722 bytes SHA-256 `408305723678674ac89e152961c5ad513b00db6a12a768d756723d2c7de0edd1`; module SHA-256 recorded in `validation/build-and-test-results.md`.

### Documentation and final reports

- [x] Update `CHANGELOG.md` for Priority 4/5 and regression/runtime findings.
- [x] Update `DEVELOPMENT_PROGRESS.md` checkpoints with each completed task.
- [x] Update `PARAZIT-3.4.0-Development-Reports/` feature status, validation results, performance summary, and audit report.
- [x] Update localized docs/wiki summary if required and supported by existing generators/tests.
- [x] Final commit and concise summary with explicit remaining blockers; do not publish release without approval.

## Mandatory real runtime validation (in progress, 2026-12-24)

- Isolated root: `build/runtime-mandatory-340/` (local ignored).
- **Phase 1 PASS (ET:Legacy dedicated server)**: installed `C:\Program Files (x86)\ETLegacy\etlded.exe` v2.86.2, isolated basepath (`etlegacy-base\etmain`: copied stock pak0-2 + configs only, no `parazit` stable folder), `fs_homepath build/runtime-mandatory-340/server-home`, `fs_game parazit`, loopback UDP `127.0.0.1:27962` (27960 occupied by unrelated local etlded PID 6560, left untouched). Final package modules/PK3 staged (hashes verified); search path loaded only `parazit-3.4.0.pk3` (363 files) and `qagame_mp_x86.dll` from isolated `server-home\parazit`; zero `3.2.6` log matches. `getstatus` reports `gamename=PARAZIT-Mod`, `mod_version=3.4.0`, `sv_maxclients=64`, `mapname=radar`, `protocol=84`, `parazit_syncAck=1`, `omnibot_enable=1`; server log confirms PRZAC/SQLite init and `Omni-bot 0.93 initialized`; detailed `etconsole.log` active.
- **Phase 2/3 real ET:Legacy client PASS (connection/gameplay baseline)**: installed `C:\Program Files (x86)\ETLegacy\etl.exe` v2.86.2 launched isolated `client-legacy-home`, `fs_game parazit`, client `net_port 27963`, connect `127.0.0.1:27962`. Root cause of previous address-resolution stall found: unrelated local `etlded` PID 6560 bound to `127.0.0.1:27960` caused client replies (default client source port 27960) to route to the wrong process; using client `net_port 27963` fixed it. Not a PARAZIT compatibility issue. Evidence: `evidence/client-legacy-10s.png` (spectator on radar, HUD), `client-legacy-allied.png` (spawned Allied soldier in-game HUD), server log `ClientConnect 0`/auth/SQLite user created, userinfo `cg_xmod_title PARAZIT-Mod 3.4.0`, `parazit_tinfo=1`, `parazit_dropack=1`, `ncsproto=1`, PRZAC Authenticode/digest diagnostics logged. Console `/team b` joined Allies; `/vid_restart` recreated cgame/renderer and restored HUD with server re-sync userinfo (PASS).
- **ET 2.60b compatibility IN PROGRESS**: isolated basepath `et260-base\etmain` (copied stock pak0-2 + cycle cfgs; no old parazit folder), ET 2.60b `etded.exe` dedicated server on `127.0.0.1:27964` (`sv_maxclients 64`, `com_hunkMegs 256`, `com_zoneMegs 64`) loaded final package/module, PRZAC/SQLite, Omni-bot 0.93; getstatus reports `PARAZIT-Mod 3.4.0`, protocol 84. ET 2.60b `et.exe` client on `net_port 27965` connected, loaded PK3 + new cgame/UI, `/team b` joined Allies and spawned in-game with HUD (`evidence/client-et260-ingame2.png`); client log shows shader image warnings for old cgame HUD icons (`gfx/limbo/cm_ic_*`) and unknown cmds `vdr`/`userinfo` (non-fatal). Further ET260 gameplay/fallback checks pending.
- **Omni-Bot progressive stress RUNNING**: `Run-OmniBotStress.ps1` started Stage 8 (8 balanced bots, all 5 classes; 5 min; map_restart at 120s, kickall/repopulate at 240s). Early log: bots fighting (`Kill:` with MOD_THOMPSON/MOD_PANZERFAUST), voice events, `bad=0`, `reliable_overflows=0`, CPU ~0.3%, RAM ~138MB. Metrics: `evidence/omnibot_stress_metrics.jsonl`, summary `evidence/omnibot_stress_summary.json`, run log `evidence/omnibot_stress_run.log`.
- Remaining runtime tasks: stages 16/32/48/60/64 + final 63 bots + 1 real ETLegacy client 30 min; ET260 gameplay/menu/legacy fallback checks; UI/Profile/PRZAC/sqlite/vid_restart/map_restart/nextmap/campaign tests; hitbox modes 4-6 runtime validation; performance sampling under load; final reports/screenshots/commit.

## PAUSE CHECKPOINT — 2026-12-24 09:30 local (auto-resume at next 00:00)

- OpenCode session ID: `ses_d5771f83cffeuPZFLI4hHh8IGI`
- Model: DeepSeek V4.1 Flash 1214 (`opencode-go/deepseek-v4.1-flash`)
- Project directory: `C:\Users\Gavrila\Documents\GitHub\PARAZIT-Mod`
- Branch: `parazit-3.4.0-development`; last source commit `6f96b9e`; runtime checkpoint files in `build/runtime-mandatory-340/` (RESUME_STATE.json, Resume-OpenCodeSession.ps1).
- Scheduled task: `PARAZIT-340-AutoResume` VERIFIED (`State=Ready`, one enabled trigger at `2026-12-25T00:00:00-08:00`, next run `2026-12-25 00:00:00 -08:00`, `LogonType=InteractiveToken`, `MultipleInstancesPolicy=IgnoreNew`, action `powershell.exe ... Resume-OpenCodeSession.ps1`, working dir project root; task XML saved in `evidence/PARAZIT-340-AutoResume.xml`). Wrapper uses a global mutex, lock file and duplicate-session process check, then runs `opencode run --session ses_d5771f83cffeuPZFLI4hHh8IGI --model opencode-go/deepseek-v4.1-flash --auto`; resume script syntax validated.
- Completed runtime evidence preserved in `build/runtime-mandatory-340/evidence/`: Phase 1 ET:Legacy dedicated server readiness PASS (isolated basepath/homepath, fs_game parazit, port 27962, radar, sv_maxclients 64, getstatus `gamename=PARAZIT-Mod`/`mod_version=3.4.0`/`protocol=84`, only final PK3 loaded, zero 3.2.6 matches). Real graphical ET:Legacy client PASS baseline: connected via client net_port 27963 (root cause of prior stall: local port 27960 reply routing conflict with unrelated PID 6560), loaded PK3/cgame/UI, spectator, `/team b` spawned Allies in-game with HUD (`client-legacy-allied.png`), `/vid_restart` recreated cgame and restored HUD (`client-legacy-vidrestart.png`); menu/team class screenshots saved. Omni-Bot progressive stage 8 COMPLETED (300 s, 8 balanced bots all 5 classes, map_restart at 129 s, kickall/repopulate at 240 s; 34 bot kills, 12 voice events, 0 bad/overflow lines, max hitch 768 ms at startup, CPU ~0.3%, RAM ~138 MB; `omnibot_stress_summary.json`, `omnibot_stress_metrics.jsonl`, `omnibot_stress_run.log`). ET 2.60b dedicated server (port 27964, isolated `et260-server-home/parazit`, `com_hunkMegs 256`, `com_zoneMegs 64`) loaded final package/module/PRZAC/SQLite/Omni-bot 0.93 and reports PARAZIT-Mod 3.4.0; ET 2.60b `et.exe` client (port 27965) connected, loaded new cgame/UI, `/team b` joined Allies and spawned with HUD (`client-et260-ingame2.png`); non-fatal old-HUD shader image warnings (`gfx/limbo/cm_ic_soldier/medic/engineer/fieldops/covertops`) noted for ET 2.60b/stock-asset compatibility follow-up.
- Current operation safely paused: isolated test processes started for validation were stopped; only unrelated processes untouched. All logs/screenshots/stress data preserved under `build/runtime-mandatory-340/evidence/` and server/client home dirs. Restart instructions in `build/runtime-mandatory-340/RESUME_STATE.json`.
- Remaining on auto-resume: continue Omni-Bot stages 16, 32, 48, 60, 64 (server-only), final 63 bots + 1 real client 30 min (each stage >=5 min), with map_restart/nextmap/map changes/repopulation and CPU/RAM/frame/hitch/network/overflow monitoring; ET:Legacy client UI/Player Profile/PRZAC/SQLite/XP/menus (relaunch with `+set in_mouse 2`, not `0`, to allow menu mouse input; verify click/menu navigation); ET 2.60b further gameplay/menu/legacy fallback checks; campaign transitions, SQLite persistence/XP save, nextmap, reconnect/disconnect tests; hitbox modes 4/5/6 actual in-game validation; performance benchmarks against 3.2.6 where reproducible; Phase 15 reports (`RUNTIME_VALIDATION.md`, `ETLEGACY_COMPATIBILITY.md`, `ET260B_COMPATIBILITY.md`, `OMNIBOT_STRESS_TEST.md`, `HITBOX_RUNTIME_TEST`, etc.) and final package/checksum refresh; do not publish release.

## RESUME PROGRESS - 2026-12-24 10:43 local (scheduled auto-resume)

- Server re-verified on loopback 27962 (`fs_game parazit`, `radar`, final package, `getstatus` PARAZIT-Mod/3.4.0/64 slots) and real ET:Legacy client reconnected with `net_port 27963 +set in_mouse 2`.
- ET:Legacy client runtime PASS additions: in-game allied spawn/HUD; keyboard menu navigation (Down/Tab/Enter after fixing extended key flags); Settings page rendered; Player Profile 2.0 page rendered with authenticated lifetime stats (`Recruit | Level 1`, playtime `0h 29m`, Daily/Weekly); CUSTOM profile page rendered; PRZAC Security panel rendered live (`PRZAC protection: ENABLED | connected humans 1 | reporting 1`, `Your client status: MONITORED`); scoreboard rendered (`PARAZIT-Mod v3.4.0 Runtime Test`, `PLAYERS: 1/64`, radar); `vid_restart` repeated under 32-bot load (client alive/connected, cgame reloaded; client killed by bot artillery `MOD_ARTY` proving live combat). Screen evidence in `build/runtime-mandatory-340/evidence/resume-*.png`, `profile-*.png`, `video*`.
- ET 2.60b runtime PASS additions: isolated server restarted final 3.4.0 package on 27964 (`com_hunkMegs 256`, `com_zoneMegs 64`); real ET 2.60b client connected and `Legacy260` joined/spawned; ET 2.60b server `map_restart 0` kept client re-authenticated as existing SQLite user ID 2 and connected on radar. Stock ET 2.60b UI-only client fails parsing 3.4.0 menus (`fitText`/`tooltip`); mod UI/cgame required and works. ET260 isolated server/client stopped after tests; logs preserved in `evidence/server-et260-resume-complete.log`, `client-et260-legacy-resume.log`.
- Omni-Bot stress chain resumed: Stage 8 and 16 COMPLETE; Stage 32 COMPLETE (224 bot kills, max hitch 1354 ms, 0 bad/overflow); Stage 48 COMPLETE (final bots 48, 343 bot kills, 75 voice, 1 hitch 1185 ms, 0 bad/overflow); Stage 60 started 10:43:18; Stage 64 + final 63+1 chain prepared in `Run-Stage64AndFinal.ps1`. SQLite snapshot check: `evidence/sqlite_runtime_check.json` (`user_version=2`, `quick_check=ok`, 32 bot users persisted, indexes present).
- Reports created in `PARAZIT-3.4.0-Development-Reports/`: `ETLEGACY_COMPATIBILITY.md`, `ET260B_COMPATIBILITY.md`, `HITBOX_RUNTIME_TEST.md`, `HITBOX_VALIDATION_REPORT.md`, `RUNTIME_VALIDATION.md`, `PLATFORM_BUILD_MATRIX.md`, `SERVER_STABILITY_AUDIT.md`, `NETWORK_OPTIMIZATION_REPORT.md`, `OMNIBOT_STABILITY_REPORT.md`, `XMOD_UPSTREAM_COMPARISON.md`, `PERFORMANCE_BENCHMARKS.md`, `REGRESSION_TEST_RESULTS.md`. Pending: final stress stage data -> `OMNIBOT_STRESS_TEST.md`; final package rebuild after CHANGELOG runtime bullet -> `PACKAGE_CHECKSUMS.md`, `RELEASE_READINESS.md`; final CTest/Python rerun and local commit.

## RESUME COMPLETION + 3.2.6 UI RESTORE - 2026-12-24 ~11:35 local

- Omni-Bot stress complete: Stage 8, 16, 32, 48, 60 and final63 (63 bots + 1 real ET:Legacy client, 1808 s/30.1 min, 3066 bot kills, 959 voice, 0 bad/overflow, max hitch 1199 ms, RAM 126.9 MB) PASS. Server-only 64-bot target capped at 63 bots: 64th bot rejected `Could not add bot! No free slots!` on ET:Legacy 2.86.2 `sv_maxclients 64`; documented in `OMNIBOT_STRESS_TEST.md` and `RELEASE_READINESS.md`.
- Real client/backend checks: ET:Legacy `/vid_restart` under 32-bot load PASS; ET 2.60b server/client connect/spawn/HUD + `map_restart` re-auth PASS; SQLite runtime check `user_version=2`, `quick_check=ok`, bot/client users persisted; zero `length exceeds 1022` overflows across stress logs.
- **3.2.6 Stable UI restoration DONE** per maintainer directive (after stress stage finished): `git checkout v3.2.6 -- pak/ui src/ui/ui_main.cpp` exact restore; removed `pak/ui/prz340/*`, `pak/ui/parazit_hub.menu`, `pak/scripts/parazit_theme.shader`, `pak/parazit_profile_{low,balanced,high,ultra}.cfg`, `build-tools/generate_parazit_theme.py`, 3.4.0 HUD editor widgets/cvars from cgame and config quick reference. All backend improvements preserved (stability, NCS/RPCS/XCS/tinfo2, hitbox/antilag, Omni-Bot, SQLite, Profile 2.0 backend, PRZAC security/CSV, performance).
- Tests/docs updated: `tests/ui_redesign_test.py` now exact-hash verifies all 46 v3.2.6 `pak/ui` files + `src/ui/ui_main.cpp` and absence of redesign files/HUD widgets while asserting preserved backend markers; docs/README/CHANGELOG/localized indexes updated to restored UI + backend preservation. Generators regenerated: 530 client registrations/495 names, 1,504 CVAR history records. Builds x64/x86 PASS; CTest 20/20 both; Python discovery 51 tests / 50 pass / 1 known `crash_supervisor_test` error. Final package rebuilt (`build/release-3.4.0-final`, PK3 345 files SHA-256 `1a70fb59647776b08b814fa270a4ed22e51124b5f4824a0a0fec63dac1084bbd`, ZIP `f5586ab4bd0fc8158c6862d8aa0b57d507447014fd444fffbd90b08e30014fbd`). Final-package ET:Legacy client rendered original 3.2.6 MAIN MENU (`evidence/restored-legacy-ingame-menu.png`) and Limbo (`evidence/restored-legacy-limbo.png`).
- Reports created/updated in `PARAZIT-3.4.0-Development-Reports/`: `RUNTIME_VALIDATION.md`, `ETLEGACY_COMPATIBILITY.md`, `ET260B_COMPATIBILITY.md`, `OMNIBOT_STRESS_TEST.md`, `OMNIBOT_STABILITY_REPORT.md`, `HITBOX_RUNTIME_TEST.md`, `HITBOX_VALIDATION_REPORT.md`, `SERVER_STABILITY_AUDIT.md`, `NETWORK_OPTIMIZATION_REPORT.md`, `PERFORMANCE_BENCHMARKS.md`, `XMOD_UPSTREAM_COMPARISON.md`, `REGRESSION_TEST_RESULTS.md`, `PLATFORM_BUILD_MATRIX.md`, `PACKAGE_CHECKSUMS.md`, `RELEASE_READINESS.md`; `README.md`, `feature-status.md`, `validation/build-and-test-results.md` updated. Release verdict **NOT READY FOR PUBLICATION**; blockers documented (hitbox visual, full restored-UI walkthrough, live legacy client fallback, 64 pure-bot engine cap, non-Windows platforms, campaign/nextmap/backup/CSV runtime, 3.2.6-vs-3.4.0 live perf). No push/tag/release; 3.2.6 Stable untouched.

## FINAL BLOCKER RESOLUTION - COMPLETE (2026-12-24)

Source base: local commit `7a35a41` (restored exact 3.2.6 Stable UI; 3.4.0 backend preserved). Branch `parazit-3.4.0-development`; nothing pushed/published; 3.2.6 Stable untouched; `TASK.txt` and `prz_logo.webp` preserved.

- [x] **1. Menus final decision:** keep exact 3.2.6 Stable UI; exhaustive menu navigation and resolution matrix **WAIVED BY PROJECT OWNER** (not PASS). Basic UI loading smoke already passed on final package (`evidence/restored-legacy-ingame-menu.png`, `restored-legacy-limbo.png`). Remove full UI walkthrough from release blockers in `RELEASE_READINESS.md` (pending final doc rewrite).
- [x] **2. Server stability / 1199 ms hitch investigation:** all 9 hitch warnings in final63 server log correlate 1:1 with synchronous map load/`map_restart` (+ startup); the 1199 ms hitch occurred at `3256950` immediately (100 ms) after rcon `map_restart` at `3256850`; zero hitches during steady gameplay across 30.1 min. Cause: engine synchronous world load/`SV_SpawnServer` with game InitGame (SQLite open, PRZAC init, Omni-Bot 0.93/map goals load), not steady-state SQLite/entity/network/filesystem defect. No source change; 30-min stress remains valid. Accepted full capacity = 63 Omni-Bot bots + 1 real client (64th server-only bot refused `No free slots!`); 64-pure-bot target removed from mandatory blockers.
- [x] **3. Hitbox runtime validation (modes 4/5/6):** real ET:Legacy client + Omni-Bot testbot with `g_hitmodeDebug` overlays; captured standing/crouch/prone/lean-left/lean-right screenshots for all 3 modes (`evidence/hitbox-mode{4,5,6}-{stand,crouch,prone,leanleft,leanright}.png`); hit traces sent to attacker client log confirm `ALIGNED_CUBOID` / `ORIENTED_CUBOID` zones `HEAD`+`TORSO` for mode 4, `HEAD`+`TORSO_LEFT`+`HAND_LEFT`/`ARM_LEFT` for mode 5, `HEAD`+`TORSO`+`ARM_LEFT`/`LEG_LEFT`/`LEG_RIGHT`/`HAND_RIGHT` for mode 6; hit volume yellow flash screenshots (`hitbox-mode4-headshot.png`, `hitbox-mode4-bodyshot.png`, `hitbox-mode5-torsoshot.png`, `hitbox-mode6-torso10.png`, `hitbox-mode5-prone-hit.png`, `hitbox-mode5-crouch-headhit.png`); antilag `snap.lerp` with nonzero delta shown; client opt-out `cg_delag 0` showed `trx.time == level.time` delta 0 and no rewind (`evidence/hitbox-delag-off-hit3.png`). Logs: `evidence/client-legacy-hitbox.log`, `evidence/server-etlegacy-hitbox.log`, `evidence/hitbox_trace_excerpt.log`. Moving-target hit attempt missed (world) after round timer expired; moving-target hit registration remains NOT TESTED until fresh short pass (visual overlays validated). No weapon damage/balance modified.
- [x] **4. Client-server compatibility:**
  - Capability-less ET:Legacy test client (test-only cgame built from same source with `ncsproto/parazit_tinfo/parazit_dropack` defaults set to `0`; read-only local DLL prevents PK3 extraction overwrite; NOT shipped) connected to final 3.4.0 server; server log shows `parazit_tinfo=0`, `parazit_dropack=0`, `ncsproto=0`; client in-game HUD. With 63 Omni-Bots + 1 human: `/vid_restart` PASS (`CL_InitCGame 5.71s`), `map_restart` PASS (63 bots + client preserved, client re-authenticated), `/reconnect` PASS (existing SQLite user ID=1, capability-less userinfo preserved), 0 bad lines/0 reliable-command overflows/0 `length exceeds 1022`; evidence `evidence/compat-nocap-*`.
  - ET:Legacy modern client (`parazit_*`/`ncsproto=1`) connected and joined team PASS (`compat-modern-*`, server userinfo capability keys 1); earlier full modern client stress/vid_restart/map_restart/reconnect PASS remains historical evidence.
  - ET 2.60b capability-less test client (same variant cgame + 3.4.0 UI) connected/authenticated/joined Allies/limbo rendered (`compat-260-nocap-*`), 8 bots + `map_restart` PASS re-auth existing SQLite user ID=65, 0 bad/overflow; in-game spawn in this capability-less ET260 pass NOT TESTED (earlier 3.4.0-module ET260 spawn/HUD PASS historical).
  - ET 2.60b modern client connected/authenticated with capability keys 1 (`compat-260-modern-*`).
  - Real 3.2.6 Stable cgame/UI client test: connects/auths to 3.4.0 server but its own `CG_Error` version check (`PARAZIT_title` 3.2.6 vs server jver 3.4.0) immediately disconnects it (`ClientDisconnect` 50 ms after begin). Recorded as FAIL by design/version guard; live capability-less fallback validated with variant harness instead.
- [x] **5. Campaign/server transitions:** **PASS** campaign mode `g_gametype 4` oasis + timelimit transition oasis->battery (single transition; full 3-map objective cycle NOT TESTED); **PASS** repeated `map radar` -> `map goldrush` -> `campaign cmpgn_northafrica` -> `map_restart 0` x2 with 8 Omni-Bot bots preserved/repopulated and no stale duplicates; client re-authenticated after transitions; 0 errors/overflows. XP set/save/restore at reconnect (`Your XP has been restored`, `users.xp_skills`); Profile live save (`ui_parazitProfileAction=save`) wrote `player_cosmetics (avatar 1, DpTitle)`/`player_meta privacy 2` and persisted across restart/restore; SQLite `quick_check=ok`. Evidence `evidence/transition-*`; report `DATABASE_PRZAC_VALIDATION.md`.
- [x] **6. DB/PRZAC:** **PASS** live `parazit_backup` verified snapshot + rotation (retention 2 -> 2 backups), restore from backup `players.sqlite` + `level.db` + restart + client reauth/XP/profile/report data, SQLite `quick_check=ok`/`user_version=2`; PRZAC log retention kept recent+untimestamped and removed old entry; live CSV export (`reports-1798148790.csv`) and level-0 permission denial (`Report review permission required for export.`); persistence across restarts. **Discovered/fixed defect:** ET:Legacy `sv_floodProtect 1` dropped cgame admin/report client commands during PRZAC scan; fixed in `src/cgame/cg_consolecmds.cpp` by queuing until 1 s quiet window; rebuilt x64/x86 cgame; revalidated `/reportexport` live with default `sv_floodProtect 1` (`reports-1798150400.csv`). Evidence `evidence/dbprzac-*`; report `DATABASE_PRZAC_VALIDATION.md`.
- [x] **7. Real performance comparison 3.2.6 vs 3.4.0:** completed real server runs 16/32/48/63 Omni-Bots, 60 s each, same host (8 logical CPUs)/map radar/settings/Omni-Bot files. Results: 3.4.0 system CPU 0.195/0.621/1.375/2.801% vs 3.2.6 0.153/0.738/1.525/3.031% (lower at 32/48/63 by 15.8/9.8/7.6%; +0.04 pp noise at 16); private RAM equal (~257/263/269/274 MB); status response similar; 0 hitches/bad/overflows both. Microbenchmarks preserved; no overall gain claim. Client FPS/frame time/network/snapshot/bot-internal/leak profiling NOT TESTED. Evidence `evidence/perf_compare_*.json|log`; reports `PERFORMANCE_COMPARISON_326_340.md`, `PERFORMANCE_BENCHMARKS.md`.
- [x] **8. Cross-platform builds:** **BLOCKED/NOT TESTED** - Windows x64/x86 Release + x64 Debug builds PASS; CTest 20/20 x64 Release, x86 Release, x64 Debug. No local Linux/macOS/Android/WASM toolchains (no gcc/clang/make; WSL has no distro; no NDK/emsdk/Java/dotnet); no authorized remote CI (no push); Linux `crash_supervisor_test` BLOCKED on Windows (`systemd-analyze` missing). Documented in `PLATFORM_BUILD_MATRIX.md`; no untested platform marked PASS.
- [x] **9. Final regression:** **PASS** after cgame fix and rebuild: CTest 20/20 x64 Release/x86 Release/x64 Debug; Python discovery 51 tests/50 pass/1 known Windows `crash_supervisor_test` error; all focused suites PASS (UI 7, profile 6, config 5, stability 33 guards, Omni-Bot 6, hotpath 5, combat/media 15, debriefing 5); generators 424 server CVARs/530 client registrations/1,504 history records; package integrity/UI checks PASS. See `REGRESSION_TEST_RESULTS.md`, `validation/build-and-test-results.md`.
- [x] **10. Final packaging:** rebuilt `build/release-3.4.0-final` from final source after fix: PK3 **345 files** SHA-256 `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402`; ZIP 96 entries SHA-256 `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb`; zip integrity OK; original 3.2.6 UI 46/46 verified vs tag; removed redesign files/private/runtime entries absent; 6 modules with hashes in `PACKAGE_CHECKSUMS.md`.
- [x] **11. Documentation:** updated `TASKS.md`, `DEVELOPMENT_PROGRESS.md`, `CHANGELOG.md`, `RELEASE_READINESS.md`, `PERFORMANCE_BENCHMARKS.md`, `HITBOX_VALIDATION_REPORT.md`/`HITBOX_RUNTIME_TEST.md`, `NETWORK_OPTIMIZATION_REPORT.md`, `OMNIBOT_STABILITY_REPORT.md`, `PLATFORM_BUILD_MATRIX.md`, `PACKAGE_CHECKSUMS.md`, `RUNTIME_VALIDATION.md`, `ETLEGACY_COMPATIBILITY.md`, `ET260B_COMPATIBILITY.md`, `feature-status.md`, `README.md`, `REGRESSION_TEST_RESULTS.md`, `validation/build-and-test-results.md`; added `SERVER_HITCH_INVESTIGATION.md`, `COMPATIBILITY_FALLBACK_TEST.md`, `DATABASE_PRZAC_VALIDATION.md`, `PERFORMANCE_COMPARISON_326_340.md`; added root roadmap/state docs. Verdict **RELEASE CANDIDATE - NOT READY FOR PUBLIC STABLE PUBLICATION**.
- [x] **12. Commit locally as `gavrila`; no push/publish:** final local commit + local annotated RC tag `v3.4.0-rc1` (no remote push/tag/release); 3.2.6 Stable untouched; `TASK.txt` and `prz_logo.webp` preserved.
## Persistent checkpoint log

- 2026-12-24: created checklist; continuing from local commit `6d4f9f5`.
- 2026-12-24: Priority 4 Omni-Bot fixes committed as `e3de3cb`; x64/x86 builds + CTest 19/19 + Python guards passed at that checkpoint.
- 2026-12-24: Priority 5 benchmarks and hot-path optimizations implemented; 64-slot runtime stress found and fixed `tinfo` >1022 byte overflow; final CTest 20/20 x64/x86, Python 52/53, final package built, reports/docs refreshed, committed as `dccdeea` (not pushed, not published).

