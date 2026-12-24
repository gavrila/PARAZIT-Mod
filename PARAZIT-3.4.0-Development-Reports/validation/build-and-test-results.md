# Build and test results

Validated source: baseline `2cd1757c0f25b735eb2943ff61a29c72cc8688ec` plus the 3.4.0 stability/performance/Omni-Bot change set on `a0bf517` (see `git log`, `../stability-performance-audit.md` and `runtime-omni-bot-stress.md`)
Date: 2026-12-24
Host: Windows, Visual Studio 18 2026 MSVC toolchain

## Builds

| Target | Command | Result |
| --- | --- | --- |
| Windows x64 Release | `cmake --build build/msvc-x64 --config Release` | PASS (exit 0), game/cgame/ui modules and all test targets |
| Windows x86 Release | `cmake --build build/msvc-x86 --config Release` | PASS (exit 0), game/cgame/ui modules and all test targets |

## CTest (Release)

- x64: `ctest --test-dir build/msvc-x64 -C Release --output-on-failure`: **20/20 passed** (10.71 s).
- x86: `ctest --test-dir build/msvc-x86 -C Release --output-on-failure`: **20/20 passed** (51.31 s).
- Includes `profile_v2`, `parazit_csv_rules`, `parazit_ncs_transport`, `parazit_stability_rules` and the new `parazit_tinfo_rules` test.

## Generator checks

- `python build-tools/generate_server_configs.py` - PASS (424 unique registered cvars: 372 configurable, 52 read-only/state/development; no duplicates).
- `python build-tools/generate_client_reference.py` - PASS (564 distinct client registrations, 529 names, 87 PRZAC rules).
- `python build-tools/generate_cvar_history.py` - PASS (1,538 historical records through 3.4.0).

## Python tests

`python -m unittest discover -s tests -p "*_test.py"`: **53 tests ran, 52 passed**, 1 error from `crash_supervisor_test.py` because `systemd-analyze` is not available on Windows (environment blocker, unchanged).

Focused suites:

- `tests/stability_audit_test.py`: 33 source guards PASS.
- `tests/omnibot_stability_test.py`: 6 tests PASS.
- `tests/hotpath_regression_test.py`: 5 tests PASS.
- `tests/configuration_release_test.py`: 5 tests PASS.
- `tests/combat_media_package_test.py`: 15 tests PASS.
- `tests/debriefing_contract_test.py`: 5 tests PASS.
- `tests/player_profile_menu_test.py`: 6 tests PASS.
- `tests/ui_redesign_test.py`: 9 tests PASS.

## Benchmarks (offline microbenchmarks)

- `python build-tools/benchmark_sqlite.py --output PARAZIT-3.4.0-Development-Reports/performance/sqlite_benchmark.json` - PASS. Leaderboard read 2.70 ms -> 0.19 ms (13.87x); 64-player totals flush 623.77 ms -> 8.52 ms (73.21x) versus autocommit.
- `build/msvc-x64/Release/parazit_hotpath_benchmark.exe --json PARAZIT-3.4.0-Development-Reports/performance/hotpath_benchmark.json` - PASS. Explosive counter scan 6.70 us -> 1.80 us (3.72x); artillery hint scan 14.20 us -> 2.30 us (6.17x); NCS validation ~203.6 ns -> 55.6 ns (~3.7x).
- Details and NOT TESTED axes: `../performance/performance-summary.md`.

## Runtime validation (isolated, local)

- Dedicated server startup + SQLite schema migration: PASS (see `runtime-server-startup.md`, earlier commit; re-verified in the new isolated run with final package).
- Omni-Bot 0.93 lifecycle, `map_restart`, disable/enable cleanup, 60-bot 64-slot stress and map change to `radar`: PASS. `RELIABLE_OVERFLOW_LINES=0`, no crash/error lines, clean `quit` exit 0. See `runtime-omni-bot-stress.md`.
- Stress testing exposed and fixed a real 64-slot bug: `tinfo` exceeded the 1022-byte reliable command limit for large single-team rosters; fixed with bounded legacy prefix + `tinfo2` chunking for capable clients.

## Package artifacts (local, not published)

Built from the final source with `python build-tools/package_release.py --platforms windows-x86 windows-x64 --output build/release-3.4.0-final`.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16506175 | `4ca9beb3d3299ff447f110f3bbd546a5344daea9fb9ec40ef101e9c3f0cca1dd` |
| `parazit-3.4.0.zip` | 22250722 | `408305723678674ac89e152961c5ad513b00db6a12a768d756723d2c7de0edd1` |

PK3 verified: zip integrity OK, 363 files, `parazit-3.4.0.dat` marker present, theme/profile assets present, no server-private files, databases, logs, reports, `server.cfg` or `parazit.cfg` entries.

Module SHA-256 (final package):

- `qagame_mp_x86.dll`: `712d835644907680d8ac8ccd11ee6f5423dfff5427e77803f6fa69899db88d89`
- `cgame_mp_x86.dll`: `0488914838dee6bb4003390ce53f1fefaacbf33508d5d5ff791dcebea14f0f0c`
- `ui_mp_x86.dll`: `bf15bf1690bc946d402e44fcfaee64c3510deda9741f01ba2a659c21148bc18a`
- `qagame_mp_x64.dll`: `8ff693a21ba18a62e3781d6f368c29c97cc5ce14c42042c2043bd6a56cd5679c`
- `cgame_mp_x64.dll`: `3798427173958cd615c92ef581717f1467b100cc26eebd9ba8576681c944bc9d`
- `ui_mp_x64.dll`: `d2bead993097d6560d8d3f08b0dcb8ef38c4170554b04d90ae268728a5d68939`

## Not performed / blocked

- Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android and WASM builds: NOT TESTED locally (no toolchains installed; CI workflows cover these platforms when executed).
- Graphical client interactive menu walkthrough, live `tinfo2` chunk reception, client `vid_restart`/reconnect synchronization and in-game hitbox visual validation: NOT TESTED/BLOCKED in this environment (client launched to renderer/UI load but unattended `+connect` did not complete).
- Full two-client human gameplay regression smoke: NOT TESTED.
- Linux `crash_supervisor_test`: BLOCKED on Windows (`systemd-analyze` absent).
