# PARAZIT-Mod 3.4.0 Development Reports

Date: 2026-12-24
Branch: `parazit-3.4.0-development` (local development only; not pushed, not published)
Source commit: `6f96b9e` plus runtime/docs checkpoint commits

## Summary

- **Builds/tests**: Windows x64/x86 MSVC Release PASS; CTest 20/20 both; Python discovery 53 tests / 52 pass (only known Windows `crash_supervisor_test`/`systemd-analyze` blocker). Other platforms NOT TESTED locally (no toolchains).
- **Dedicated server**: ET:Legacy 2.86.2 and ET 2.60b isolated loopback servers (`fs_game parazit`, radar, `sv_maxclients 64`, final 3.4.0 package) loaded only final PK3/modules and reported `PARAZIT-Mod 3.4.0`; SQLite schema v2 `quick_check=ok`, PRZAC and Omni-Bot 0.93 initialized.
- **Real clients**: ET:Legacy 2.86.2 connected/spawned/played with HUD, limbo, scoreboard, `/vid_restart`, map changes/reconnect; pre-restoration Player Profile 2.0/Settings/PRZAC Security panel screenshots are historical. Previous address-resolution stall root cause was local UDP port 27960 collision with an unrelated process; client `net_port 27963` fixed it. ET 2.60b connected/spawned/HUD and survived server `map_restart`; requires `com_hunkMegs 256`/`com_zoneMegs 64`.
- **UI restoration**: original PARAZIT-Mod 3.2.6 Stable menus and visual interface restored exactly from v3.2.6 source/PK3 assets (`pak/ui` 46 files + `src/ui/ui_main.cpp` hash-verified); 3.4.0 redesign theme/hub/HUD editor/crosshair/CVAR configurator/graphics presets removed. Final package ET:Legacy client rendered original 3.2.6 MAIN MENU and Limbo (`evidence/restored-legacy-ingame-menu.png`, `restored-legacy-limbo.png`). All 3.4.0 backend features preserved.
- **Omni-Bot stress**: progressive 8/16/32/48/60-bot stages and final 63 bots + 1 real client for 30.1 minutes completed (3066 bot kills, 959 voice events, 0 bad/overflow lines); server-only 64-bot target capped at 63 bots by engine `No free slots!`; recorded in `OMNIBOT_STRESS_TEST.md`. 64-slot `tinfo` 1022-byte overflow found and fixed (`tinfo2` chunking + bounded legacy prefix).
- **Performance**: SQLite leaderboard 2.70 ms -> 0.19 ms (13.87x); 64-user totals flush 623.77 ms -> 8.52 ms (73.21x vs autocommit); hot-path microbenchmarks 3.7x/6.2x/~3.7x. Full game/client FPS profiling and 3.2.6 vs 3.4.0 live comparison NOT TESTED.
- **Hitboxes**: in-game visual validation of modes 4/5/6 NOT TESTED (no reliable automated bone-level targeting/instrumentation); source/unit evidence only, no visual PASS claimed.
- **Package**: local final package regenerated after final changes; see `PACKAGE_CHECKSUMS.md`. No release publication, tag or push performed; 3.2.6 Stable untouched.

## Reports

- [RUNTIME_VALIDATION.md](RUNTIME_VALIDATION.md) - consolidated runtime phase results and evidence index
- [ETLEGACY_COMPATIBILITY.md](ETLEGACY_COMPATIBILITY.md) - real ET:Legacy 2.86.2 client/server compatibility
- [ET260B_COMPATIBILITY.md](ET260B_COMPATIBILITY.md) - original ET 2.60b compatibility and limits
- [OMNIBOT_STRESS_TEST.md](OMNIBOT_STRESS_TEST.md) - progressive Omni-Bot population tests and metrics
- [OMNIBOT_STABILITY_REPORT.md](OMNIBOT_STABILITY_REPORT.md) - Omni-Bot lifecycle/handle/goal hardening
- [HITBOX_RUNTIME_TEST.md](HITBOX_RUNTIME_TEST.md) / [HITBOX_VALIDATION_REPORT.md](HITBOX_VALIDATION_REPORT.md) - hitbox status (runtime NOT TESTED, unit/source PASS)
- [SERVER_STABILITY_AUDIT.md](SERVER_STABILITY_AUDIT.md) - stability audit summary and runtime subset
- [NETWORK_OPTIMIZATION_REPORT.md](NETWORK_OPTIMIZATION_REPORT.md) - NCS/XCS/tinfo2/reliable-command work
- [PERFORMANCE_BENCHMARKS.md](PERFORMANCE_BENCHMARKS.md) - microbenchmark and stress resource results
- [REGRESSION_TEST_RESULTS.md](REGRESSION_TEST_RESULTS.md) - CTest/Python/generator/benchmark results
- [PLATFORM_BUILD_MATRIX.md](PLATFORM_BUILD_MATRIX.md) - platform build status and local blockers
- [PACKAGE_CHECKSUMS.md](PACKAGE_CHECKSUMS.md) - final local package/module SHA-256
- [RELEASE_READINESS.md](RELEASE_READINESS.md) - readiness verdict and remaining blockers
- [XMOD_UPSTREAM_COMPARISON.md](XMOD_UPSTREAM_COMPARISON.md) - upstream `dev-265` comparison
- [stability-performance-audit.md](stability-performance-audit.md) - detailed audit tables
- [feature-status.md](feature-status.md) - requirement status register
- [validation/build-and-test-results.md](validation/build-and-test-results.md) - build/test/package validation
- [validation/runtime-omni-bot-stress.md](validation/runtime-omni-bot-stress.md) - earlier isolated Omni-Bot run and tinfo fix evidence
- [validation/runtime-omni-bot-stress-excerpt.log](validation/runtime-omni-bot-stress-excerpt.log) - sanitized server excerpt
- [performance/performance-summary.md](performance/performance-summary.md), [performance/sqlite_benchmark.json](performance/sqlite_benchmark.json), [performance/hotpath_benchmark.json](performance/hotpath_benchmark.json) - benchmark data
- Local runtime evidence directory: `build/runtime-mandatory-340/evidence/` (screenshots, logs, stress metrics, SQLite snapshot check, auto-resume task XML).

## Blockers / limitations

1. In-game hitbox visual validation (modes 4/5/6, lean/pose/zone/antilag) NOT TESTED.
2. Full interactive UI/menu walkthrough (Vote/Admin/Config Profiles/HUD editor/Crosshair/CVAR configurator/save-load/resolution matrix) NOT TESTED beyond captured subset.
3. Live capability-less pre-3.4.0 client protocol fallback NOT TESTED (unit/source coverage only; stock ET 2.60b UI cannot parse 3.4.0 menus without mod UI/cgame).
4. Other platforms (Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android, WASM) NOT TESTED locally due missing toolchains; `crash_supervisor_test` blocked on Windows (`systemd-analyze`).
5. Campaign transitions, `nextmap`, backup/restore drill, CSV file export and per-bot XP progression not asserted at runtime.
6. Explicit maintainer approval is required before publishing/tagging/pushing 3.4.0; release readiness verdict is NOT READY FOR PUBLICATION.

## Final blocker-resolution status (2026-12-24)

- Final local package rebuilt from final source: `parazit-3.4.0.pk3` SHA-256 `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402`, `parazit-3.4.0.zip` SHA-256 `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb` (345 files; original 3.2.6 UI 46/46 exact; no redesign theme/hub/HUD editor/profile presets).
- New reports: `SERVER_HITCH_INVESTIGATION.md`, `HITBOX_RUNTIME_TEST.md`/`HITBOX_VALIDATION_REPORT.md`, `COMPATIBILITY_FALLBACK_TEST.md`, `DATABASE_PRZAC_VALIDATION.md`, `PERFORMANCE_COMPARISON_326_340.md`; updated `RELEASE_READINESS.md`, `PERFORMANCE_BENCHMARKS.md`, `NETWORK_OPTIMIZATION_REPORT.md`, `OMNIBOT_STABILITY_REPORT.md`, `PLATFORM_BUILD_MATRIX.md`, `REGRESSION_TEST_RESULTS.md`, `PACKAGE_CHECKSUMS.md`, `validation/build-and-test-results.md`.
- Verdict: **RELEASE CANDIDATE - NOT READY FOR PUBLIC STABLE PUBLICATION**; remaining blockers are cross-platform builds/CI, full client/frame/network profiling, moving-target/lean-hit hitbox registration, full multi-map campaign cycle, capability-less ET260 spawn variant check and maintainer approval. Exhaustive menu navigation/resolution matrix is WAIVED BY PROJECT OWNER. No push/publish; 3.2.6 Stable untouched.
- Discovered/fixed: cgame admin/report client commands now queue until ET:Legacy's 1 s reliable quiet window (`src/cgame/cg_consolecmds.cpp`); live CSV export revalidated with default `sv_floodProtect 1`.
