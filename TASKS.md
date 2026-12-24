# PARAZIT-Mod 3.4.0 persistent task checklist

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

## Persistent checkpoint log

- 2026-12-24: created checklist; continuing from local commit `6d4f9f5`.
- 2026-12-24: Priority 4 Omni-Bot fixes committed as `e3de3cb`; x64/x86 builds + CTest 19/19 + Python guards passed at that checkpoint.
- 2026-12-24: Priority 5 benchmarks and hot-path optimizations implemented; 64-slot runtime stress found and fixed `tinfo` >1022 byte overflow; final CTest 20/20 x64/x86, Python 52/53, final package built, reports/docs refreshed, local commit finalized (not pushed, not published).
