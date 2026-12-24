# Regression test results - PARAZIT-Mod 3.4.0

Date: 2026-12-24 (final regression after client-command flood-queue fix)
Source: `parazit-3.4.0-development` local working tree on base commit `7a35a41` + final blocker resolution changes (restored 3.2.6 UI untouched; cgame command queue fix; docs/reports/tests). 3.2.6 Stable untouched.
Host: Windows, Visual Studio 18 2026 MSVC.

## Automated builds/tests

| Check | Result | Notes |
| --- | --- | --- |
| Windows x64 Release full build | **PASS** | game/cgame/ui + all CTest targets, exit 0 |
| Windows x86 Release full build | **PASS** | game/cgame/ui + all CTest targets, exit 0 |
| Windows x64 Debug full build | **PASS** | game/cgame/ui + all CTest targets, exit 0 |
| CTest x64 Release | **PASS 20/20** | 4.44 s |
| CTest x86 Release | **PASS 20/20** | 37.54 s |
| CTest x64 Debug | **PASS 20/20** | 7.44 s |
| Python discovery (`unittest discover -s tests -p "*_test.py"`) | **51 tests, 50 pass, 1 known error** | `crash_supervisor_test.py` fails on Windows only because `systemd-analyze` is unavailable; not a PARAZIT regression |
| `tests/ui_redesign_test.py` | **PASS 7/7** | exact SHA-256 of 46 v3.2.6 `pak/ui` files + `src/ui/ui_main.cpp`; removal of redesign files/cvars; preserved backend markers |
| `tests/player_profile_menu_test.py` | **PASS 6/6** | |
| `tests/configuration_release_test.py` | **PASS 5/5** | packaged server configs/reference history |
| `tests/stability_audit_test.py` | **PASS 33 guards** | |
| `tests/omnibot_stability_test.py` | **PASS 6/6** | |
| `tests/hotpath_regression_test.py` | **PASS 5/5** | |
| `tests/combat_media_package_test.py` | **PASS 15/15** | |
| `tests/debriefing_contract_test.py` | **PASS 5/5** | |
| Generators | **PASS** | 424 server CVARs (372 configurable, 52 read-only/state/dev); 530 distinct client registrations/495 names; 87 PRZAC rules; 1,504 CVAR history records; no active duplicates |
| Package integrity | **PASS** | PK3 345 files, zip testzip OK, original 3.2.6 UI 46/46 verified vs tag, removed redesign files absent, no private/runtime entries; 6 modules; SHA-256 in `PACKAGE_CHECKSUMS.md` |

## Runtime regression evidence

- Final package ET:Legacy dedicated server 2.86.2 `SV_Maxclients 64`, PRZAC/SQLite/Omni-Bot 0.93 initialized; real ET:Legacy client connected, restored 3.2.6 MAIN MENU/Limbo and HUD; `/vid_restart`, `map_restart`, reconnect PASS. ET 2.60b client connect/spawn/HUD/map_restart PASS (earlier + final compatibility checks).
- Capability-less fallback tests: ET:Legacy 63 bots + 1 human with vid_restart/map_restart/reconnect 0 bad/overflow; ET 2.60b capability-less connect/join/limbo/map_restart 0 bad/overflow; modern clients capability keys 1. See `COMPATIBILITY_FALLBACK_TEST.md`.
- Omni-Bot stress: final 63 bots + 1 client 30.1 min PASS (3066 kills, 959 voice, 1 map_restart hitch 1199 ms, 0 bad/overflow); progressive stages PASS. `OMNIBOT_STRESS_TEST.md`, `SERVER_HITCH_INVESTIGATION.md`.
- Campaign/transitions: campaign start/timelimit transition oasis->battery PASS; repeated map radar/goldrush/campaign/map_restart 8 bots preserved; client re-auth; 0 errors/overflows. `DATABASE_PRZAC_VALIDATION.md`.
- DB/PRZAC: backup verified PASS; rotation PASS; restore + restart PASS; integrity `quick_check=ok`; retention PASS; live CSV export PASS; level-0 permission denial PASS; XP/Profile save+restore PASS.
- Client-command flood fix live revalidated with default `sv_floodProtect 1`: `/reportexport` exported CSV successfully; no silent drop.
- Performance comparison 3.2.6 vs 3.4.0 (16/32/48/63 bots, 60 s each) completed; 0 hitches/bad/overflow. `PERFORMANCE_COMPARISON_326_340.md`.

## Excluded / waived / not tested

- Exhaustive menu navigation, full click-through and resolution matrix: **WAIVED BY PROJECT OWNER** (basic UI loading smoke PASS; not counted as exhaustive PASS).
- Hitbox moving-target hit, lean-hit registration, server `g_antilag 0` live toggle: NOT TESTED; visual overlays/stances + standing/crouch/prone hits + client opt-out antilag PASS.
- Full campaign multi-map objective cycle, per-bot XP progression, CSV >1000 rows, PRZAC evidence/screenshot retention, fault-injection invalid indexes: NOT TESTED.
- Cross-platform builds/CI, Linux crash supervisor: BLOCKED/NOT TESTED locally (`PLATFORM_BUILD_MATRIX.md`).
- Full client FPS/frame-time/network/snapshot/bot-internal/leak profiling: NOT TESTED (`PERFORMANCE_BENCHMARKS.md`).
