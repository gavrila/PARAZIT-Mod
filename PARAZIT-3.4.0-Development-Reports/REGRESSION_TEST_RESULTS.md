# Regression test results - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Source: `parazit-3.4.0-development` at `6f96b9e` plus runtime validation and UI-restoration commits (final `pak/ui` and `src/ui/ui_main.cpp` match v3.2.6 Stable)
Host: Windows MSVC Visual Studio 18 2026, VS CMake path `C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin`

## Commands and results

### Windows builds

```
cmake --build build/msvc-x64 --config Release --parallel 8
cmake --build build/msvc-x86 --config Release --parallel 8
```

- x64 Release: **PASS** (game/cgame/ui modules and all test targets)
- x86 Release: **PASS** (game/cgame/ui modules and all test targets)

### CTest

```
ctest --test-dir build/msvc-x64 -C Release --output-on-failure
ctest --test-dir build/msvc-x86 -C Release --output-on-failure
```

- x64: **20/20 PASS** (includes `profile_v2`, `parazit_csv_rules`, `parazit_ncs_transport`, `parazit_stability_rules`, `parazit_tinfo_rules`, `auth_mapchange`, `parazit_bleeding_rules`, `parazit_combat_rewards`, `windows_module_load`).
- x86: **20/20 PASS**.

### Python test discovery

```
python -m unittest discover -s tests -p "*_test.py"
```

- **51 tests ran, 50 passed, 1 error**: `crash_supervisor_test.py` fails on Windows because `systemd-analyze` is unavailable (known environment blocker, not a PARAZIT regression). Count decreased after replacing removed 3.4.0 redesign tests with the 7-test 3.2.6 UI restoration suite.
- Focused suites PASS:
  - `tests/stability_audit_test.py`: 33 source guards PASS
  - `tests/omnibot_stability_test.py`: 6 tests PASS
  - `tests/hotpath_regression_test.py`: 5 tests PASS
  - `tests/configuration_release_test.py`: 5 tests PASS
  - `tests/combat_media_package_test.py`: 15 tests PASS
  - `tests/debriefing_contract_test.py`: 5 tests PASS
  - `tests/player_profile_menu_test.py`: 6 tests PASS
  - `tests/ui_redesign_test.py`: 7 tests PASS (exact 3.2.6 `pak/ui` + `ui_main.cpp` hashes, removal of 3.4.0 redesign files/cvars, preserved backend markers)

### Generators

```
python build-tools/generate_server_configs.py
python build-tools/generate_client_reference.py
python build-tools/generate_cvar_history.py
```

PASS: 424 unique registered cvars (372 configurable, 52 read-only/state/development); 530 distinct client registrations/495 names and 87 PRZAC rules; 1,504 historical setting/policy records through 3.4.0 (counts reduced after removing 3.4.0 redesign UI/HUD-editor registrations).

### Benchmarks

- `python build-tools/benchmark_sqlite.py --output PARAZIT-3.4.0-Development-Reports/performance/sqlite_benchmark.json`: PASS (read + write path data in `PERFORMANCE_BENCHMARKS.md`).
- `build/msvc-x64/Release/parazit_hotpath_benchmark.exe --json PARAZIT-3.4.0-Development-Reports/performance/hotpath_benchmark.json`: PASS (explosive counters, artillery cache, NCS validation).

### Runtime regression (isolated loopback)

- Dedicated server startup/readiness, getstatus version `PARAZIT-Mod` `3.4.0`, module load and no 3.2.6 references: PASS.
- ET:Legacy client connect, PK3/cgame/UI load, limbo, team/class spawn, HUD, scoreboard, Player Profile 2.0, Settings, PRZAC Security panel, `/vid_restart` (also under 32-bot load), map changes and reconnect: PASS (subset; see `ETLEGACY_COMPATIBILITY.md`).
- ET 2.60b server/client connect, spawn/HUD and server `map_restart` re-auth: PASS baseline (see `ET260B_COMPATIBILITY.md`).
- Omni-Bot progressive stress: see `OMNIBOT_STRESS_TEST.md` for completed stages/limits.
- SQLite runtime check: `user_version=2`, `quick_check=ok`, all expected tables/indexes present, existing RuntimeClient/ET260Client and bot users persisted (`evidence/sqlite_runtime_check.json`).

## Not tested / environment blockers

- `crash_supervisor_test.py` on Linux (systemd-analyze missing on Windows).
- Linux/macOS/Android/WASM builds and CI run (toolchains unavailable locally; see `PLATFORM_BUILD_MATRIX.md`).
- Player Profile/Settings/PRZAC panel interaction on ET 2.60b; live pre-3.4.0 client protocol fallback; hitbox modes 4-6 in-game visual validation; full two-human gameplay regression; campaign/nextmap runtime; backup restore drill; CSV live file export; full UI menu/resolution walkthrough.
