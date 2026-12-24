# PARAZIT-Mod 3.4.0 persistent task checklist

Last updated: 2026-12-24
Branch: `parazit-3.4.0-development`
Baseline: `a0bf517`; stability/performance audit commit: `6d4f9f5`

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
- Regression guard: `tests/omnibot_stability_test.py` (6 tests) wired into three CI workflows; Windows x64/x86 Release builds succeed, CTest 19/19 both, Python guard suite passes.
- Runtime limit: live Omni-Bot DLL (`omnibot_et`) is not present in this environment; runtime bot spawn/shutdown tests are NOT TESTED offline (source + build guard only).

### Priority 5 - Performance optimization and benchmarks

- [ ] Reproduce and extend SQLite benchmark (`build-tools/benchmark_sqlite.py`), confirm current numbers on this tree.
- [ ] Audit and optimize hot server paths (per-frame loops over MAX_CLIENTS/MAX_GENTITIES, repeated lookups, string/formatting work) without protocol changes.
- [ ] Audit and optimize hot client/HUD paths where safely measurable.
- [ ] Add repeatable benchmarks for additional performance axes: server/client CPU loops where testable offline, SQLite write-path/profile queries, memory/entity budget behavior.
- [ ] Record before/after benchmark evidence in development reports; mark axes that cannot be measured in this environment as NOT TESTED with reason.

### Full regression testing

- [ ] Run full Python test suite and record known environment-only error if still present.
- [ ] Run full CTest on Windows x64 and x86 Release after all changes.
- [ ] Re-verify generated server configs, client reference, CVAR history, package/media tests.
- [ ] Audit remaining `TODO`/known issues docs and add missing regression coverage for touched systems.

### 64-player server stress testing

- [ ] Validate MAX_CLIENTS=64 array/bounds assumptions across game/cgame/UI/server paths.
- [ ] Test available server stress scenario(s) in an isolated loopback environment (or document environment blocker).
- [ ] Check map_restart / reconnect behavior under 64-slot load; fix confirmed issues.

### Runtime map_restart and vid_restart testing

- [ ] Discover installed ET:Legacy/ET 2.60b binaries safely; create isolated loopback test area without touching production files.
- [ ] Run isolated dedicated server map_restart / nextmap / warmup sequence if engine is available; otherwise document blocker.
- [ ] Run client connect + map_restart + vid_restart/reconnect synchronization test if graphical runtime available; otherwise document blocker.
- [ ] Capture sanitized logs/evidence for any runtime tests performed.

### In-game hitbox validation

- [ ] Validate hit modes 4-6 mirrored lean hitboxes in-game if graphical test runtime is available.
- [ ] Validate advanced right torso zone and antilag opt-out/exact-frame behavior; otherwise document blocker.
- [ ] Record source-only vs runtime evidence explicitly.

### Remaining platform builds

- [ ] Windows x86/x64 MSVC Release builds (repeat after final changes).
- [ ] Linux x86_64/x86/ARM64 builds if local cross toolchain is available; otherwise document blocked toolchain and ensure CI workflow coverage.
- [ ] macOS Intel/ARM64 builds if toolchain/CI available; otherwise document blocker.
- [ ] Android and WASM builds if NDK/emsdk available; otherwise document blocker.
- [ ] Verify CI workflow files include new tests and remain syntactically valid.

### Packages and checksums

- [ ] Rebuild local Windows x86/x64 modules and release package `parazit-3.4.0.pk3` / `.zip` from final source.
- [ ] Verify package contents/integrity and record new SHA-256 checksums in reports.
- [ ] Confirm package has no unrelated local/untracked or private files.

### Documentation and final reports

- [ ] Update `CHANGELOG.md` for Priority 4/5 and regression/runtime findings.
- [ ] Update `DEVELOPMENT_PROGRESS.md` checkpoints with each completed task.
- [ ] Update `PARAZIT-3.4.0-Development-Reports/` feature status, validation results, performance summary, and audit report.
- [ ] Update localized docs/wiki summary if required and supported by existing generators/tests.
- [ ] Final commit and concise summary with explicit remaining blockers; do not publish release without approval.

## Persistent checkpoint log

- 2026-12-24: created checklist; continuing from local commit `6d4f9f5`.
