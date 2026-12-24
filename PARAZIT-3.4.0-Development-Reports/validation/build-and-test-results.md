# Build and test results

Validated source: `parazit-3.4.0-development` at `6f96b9e` plus runtime-validation and UI-restoration commits (final `pak/ui` 46 files and `src/ui/ui_main.cpp` match v3.2.6 Stable; all 3.4.0 backend changes preserved)
Date: 2026-12-24
Host: Windows, Visual Studio 18 2026 MSVC toolchain

## Builds

| Target | Result |
| --- | --- |
| Windows x64 Release (`build/msvc-x64`) | PASS (exit 0), game/cgame/ui modules and all test targets |
| Windows x86 Release (`build/msvc-x86`) | PASS (exit 0), game/cgame/ui modules and all test targets |

## CTest (Release)

- x64: **20/20 PASS** (3.47 s).
- x86: **20/20 PASS** (37.86 s).
- Includes `profile_v2`, `parazit_csv_rules`, `parazit_ncs_transport`, `parazit_stability_rules`, `parazit_tinfo_rules`, `auth_mapchange`, `parazit_bleeding_rules`, `windows_module_load`.

## Python tests

`python -m unittest discover -s tests -p "*_test.py"`: **51 tests ran, 50 passed, 1 error** (`crash_supervisor_test.py` on Windows requires `systemd-analyze`, unavailable).

Focused suites PASS:
- `tests/ui_redesign_test.py` (restored-UI suite): 7 tests - exact SHA-256 of all 46 v3.2.6 `pak/ui` files and `src/ui/ui_main.cpp`, removal of 3.4.0 redesign theme/hub/HUD editor/presets, preserved 3.4.0 backend markers.
- `tests/player_profile_menu_test.py`: 6 tests.
- `tests/configuration_release_test.py`: 5 tests.
- `tests/stability_audit_test.py`: 33 guards.
- `tests/omnibot_stability_test.py`: 6 tests.
- `tests/hotpath_regression_test.py`: 5 tests.
- `tests/combat_media_package_test.py`: 15 tests.
- `tests/debriefing_contract_test.py`: 5 tests.

## Generators

- `generate_server_configs.py`: PASS - 424 unique registered server cvars (372 configurable, 52 read-only/state/development).
- `generate_client_reference.py`: PASS - 530 distinct client registrations/495 names, 87 PRZAC rules (after removal of 3.4.0 HUD editor/UI redesign cvars).
- `generate_cvar_history.py`: PASS - 1,504 historical records through 3.4.0.

## Runtime validation (isolated loopback, local package)

- ET:Legacy 2.86.2 dedicated server, `fs_game parazit`, port 27962, radar, `sv_maxclients 64`: loaded only final `parazit-3.4.0.pk3` and modules, no 3.2.6 references, PRZAC/SQLite/Omni-bot initialized; `getstatus` reports `PARAZIT-Mod` `3.4.0`, protocol 84.
- Real ET:Legacy client: connected with `net_port 27963` (fixed local source-port 27960 collision with unrelated process; previous stall root cause), loaded final package, spawned/played with HUD, `/vid_restart` passed (also under 32-bot load), map changes/reconnect passed. Final restored UI screenshot shows original 3.2.6 MAIN MENU and Limbo.
- ET 2.60b server (port 27964, `com_hunkMegs 256`, `com_zoneMegs 64`) and client (port 27965): connected/spawned/HUD, server `map_restart` re-authenticated existing SQLite user and stayed connected; stock UI-only client parse limitation documented.
- Omni-Bot stress: 8/16/32/48/60 bots stages (5 min each) PASS; server-only 64-bot target capped at **63 bots** (`No free slots!` for 64th); final **63 bots + 1 real client for 1808 s (30.1 min)** PASS: 3066 bot kills, 959 voice events, 1 hitch 1199 ms, 0 bad/error lines, 0 reliable overflows, RAM ending 126.9 MB, CPU total 389.77 s. See `../OMNIBOT_STRESS_TEST.md`.
- SQLite check: `user_version=2`, `quick_check=ok`, expected tables/indexes, RuntimeClient/ET260Client and bot users persisted (`evidence/sqlite_runtime_check.json`).

## Package artifacts (local, not published)

Built from final source with `python build-tools/package_release.py --platforms windows-x86 windows-x64 --output build/release-3.4.0-final`.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16095743 | `1a70fb59647776b08b814fa270a4ed22e51124b5f4824a0a0fec63dac1084bbd` |
| `parazit-3.4.0.zip` | 21850737 | `f5586ab4bd0fc8158c6862d8aa0b57d507447014fd444fffbd90b08e30014fbd` |

PK3 verified: zip integrity OK, **345 files**, `parazit-3.4.0.dat` present, original 3.2.6 `przclean` UI assets present, no `prz340` theme/hub/profile preset files, no private/runtime entries.

Module SHA-256 (final package):
- `qagame_mp_x86.dll`: `fbafefe923f2146f41c6ba2aaf0809dfbc55858002a9727556e2dd3eebbf3a20`
- `cgame_mp_x86.dll`: `b8c96d4c62a9105a5ee2f8453bc5976267cf61d8c20364974d5148f92dcbcefd`
- `ui_mp_x86.dll`: `1be04f0a015b251eb646876054d042e04d6ba1548a7a9a8f9e0c23843df7853c`
- `qagame_mp_x64.dll`: `6e7ba183183762e7e7dfaf8844bbe7243b4d0f5becc42f98019d15aefd512c2e`
- `cgame_mp_x64.dll`: `3f901fc4cd4c8a3b8bd4ce7b0625e12339a893591925df1ab3649ebd9ca6eefa`
- `ui_mp_x64.dll`: `6b2da8a00fcb7591f25f8176929867476eed5196c5ea91927376ea2259f65269`

## Not performed / blocked

- In-game hitbox modes 4/5/6 visual validation: NOT TESTED.
- Full restored-UI click-through/resolutions; campaign/nextmap/backup restore/CSV live file/PRZAC retention runtime; 3.2.6-vs-3.4.0 live FPS/memory/network comparison; Linux/macOS/Android/WASM builds; Linux `crash_supervisor_test`: NOT TESTED/BLOCKED as detailed in `../RELEASE_READINESS.md`.
