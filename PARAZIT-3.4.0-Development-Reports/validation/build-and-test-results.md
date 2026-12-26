# Build and test results

Validated source: `parazit-3.4.0-development` local tree on base `7a35a41` + final blocker-resolution changes: restored 3.2.6 Stable UI unchanged, cgame reliable-command quiet-queue fix, docs/reports/tests. Not pushed/published; 3.2.6 Stable untouched.
Date: 2026-12-24
Host: Windows, Visual Studio 18 2026 MSVC toolchain, 8 logical processors.

## Builds

| Target | Result |
| --- | --- |
| Windows x64 Release (`build/msvc-x64`) | **PASS** (exit 0), game/cgame/ui modules and all test targets |
| Windows x86 Release (`build/msvc-x86`) | **PASS** (exit 0), game/cgame/ui modules and all test targets |
| Windows x64 Debug (`build/msvc-x64`) | **PASS** (exit 0), game/cgame/ui modules and all test targets |

## CTest

- x64 Release: **20/20 PASS** (4.44 s)
- x86 Release: **20/20 PASS** (37.54 s)
- x64 Debug: **20/20 PASS** (7.44 s)
- Includes `profile_v2`, `parazit_csv_rules`, `parazit_ncs_transport`, `parazit_stability_rules`, `parazit_tinfo_rules`, `auth_mapchange`, `parazit_bleeding_rules`, `windows_module_load`.

## Python tests

`python -m unittest discover -s tests -p "*_test.py"`: **51 tests ran, 50 passed, 1 error** (`crash_supervisor_test.py` on Windows requires `systemd-analyze`, unavailable).

Focused suites PASS:
- `tests/ui_redesign_test.py`: 7 tests - exact SHA-256 of all 46 v3.2.6 `pak/ui` files and `src/ui/ui_main.cpp`, removal of 3.4.0 redesign theme/hub/HUD editor/presets, preserved 3.4.0 backend markers.
- `tests/player_profile_menu_test.py`: 6 tests.
- `tests/configuration_release_test.py`: 5 tests (plus generators 424 server CVARs, 530 client registrations/495 names, 1,504 CVAR history).
- `tests/stability_audit_test.py`: 33 guards.
- `tests/omnibot_stability_test.py`: 6 tests.
- `tests/hotpath_regression_test.py`: 5 tests.
- `tests/combat_media_package_test.py`: 15 tests.
- `tests/debriefing_contract_test.py`: 5 tests.

## Runtime validation summary (isolated loopback)

- **Server**: ET:Legacy 2.86.2 dedicated final package, port 27962, radar, `sv_maxclients 64`, PRZAC/SQLite/Omni-Bot 0.93 initialized; `getstatus` `PARAZIT-Mod` `3.4.0`, protocol 84.
- **Modern clients**: ET:Legacy and ET 2.60b connected/authenticated with `ncsproto=1`, `parazit_tinfo=1`, `parazit_dropack=1`; ET:Legacy spawned HUD/restored 3.2.6 menus/Limbo; `/vid_restart`, map changes/reconnect PASS. ET 2.60b spawn/HUD + map_restart PASS (historical + final compatibility checks).
- **Capability-less test clients** (test-only cgame defaults 0, not shipped): ET:Legacy with 63 bots + 1 client: `vid_restart`, `map_restart`, `/reconnect` PASS, 0 bad/overflow; ET 2.60b: connect/auth/join/limbo + 8 bots + `map_restart` PASS, 0 bad/overflow (capability-less in-game spawn NOT TESTED; earlier modern ET260 spawn PASS). Real 3.2.6 client disconnects itself via explicit Version Mismatch guard (FAIL by design).
- **Omni-Bot stress**: 8/16/32/48/60 bots (5 min each) PASS; server-only 64-bot target capped at **63 bots** (`No free slots!` for 64th); final **63 bots + 1 real client 1808 s (30.1 min)** PASS: 3066 bot kills, 959 voice, 1 hitch 1199 ms at map_restart, 0 bad/overflow, RAM end 126.9 MB. See `../OMNIBOT_STRESS_TEST.md`, `../SERVER_HITCH_INVESTIGATION.md`.
- **Hitbox**: real ET:Legacy client + Omni-Bot testbot: visual hitboxes modes 4/5/6 standing/crouch/prone/lean-left/lean-right (15 screenshots); trace-confirmed standing HEAD/TORSO (+limbs) each mode, crouch ARM_LEFT (mode 5), prone TORSO_LEFT (mode 5), yellow hit flashes; antilag rewind (`snap.lerp`, nonzero delta) vs `cg_delag 0` delta 0/no rewind. Moving-target and lean hits NOT TESTED. `../HITBOX_RUNTIME_TEST.md`.
- **Campaign/transitions**: campaign mode `g_gametype 4` oasis, timelimit transition oasis->battery PASS; repeated map radar/goldrush/campaign/2x map_restart PASS; 8 bots preserved; client reauth; 0 errors/overflows.
- **DB/PRZAC**: SQLite `quick_check=ok`, backup/rotation/restore + restart PASS, PRZAC log retention PASS, live CSV export + level-0 permission denial PASS, XP/Profile save/restore PASS; cgame flood queue fix revalidated live with `sv_floodProtect 1`. `../DATABASE_PRZAC_VALIDATION.md`.
- **Performance comparison**: 3.2.6 vs 3.4.0 server 16/32/48/63 bots (60 s each, same host/map/settings/Omni-Bot): 3.4.0 CPU lower at 32/48/63 (-15.8%/-9.8%/-7.6%) and noise at 16 (+0.04 pp), private RAM equal, 0 hitches/bad/overflow both. `../PERFORMANCE_COMPARISON_326_340.md`, `../PERFORMANCE_BENCHMARKS.md`.

## Package artifacts (local, not published)

Built from final source with `python build-tools/package_release.py --platforms windows-x86 windows-x64 --output build/release-3.4.0-final`.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16096492 | `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402` |
| `parazit-3.4.0.zip` | 21852147 | `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb` |

PK3 verified: zip integrity OK, **345 files**, `parazit-3.4.0.dat` present, original 3.2.6 UI **46/46 files match tag**, no `prz340` theme/hub/theme shader/profile preset files, no private/runtime entries.

Module SHA-256 (final package):
- `qagame_mp_x86.dll`: `fbafefe923f2146f41c6ba2aaf0809dfbc55858002a9727556e2dd3eebbf3a20`
- `cgame_mp_x86.dll`: `4a228de430b75a881501428d98e123eb82bbda9e74d85a5b285988fe03881ef2`
- `ui_mp_x86.dll`: `1be04f0a015b251eb646876054d042e04d6ba1548a7a9a8f9e0c23843df7853c`
- `qagame_mp_x64.dll`: `6e7ba183183762e7e7dfaf8844bbe7243b4d0f5becc42f98019d15aefd512c2e`
- `cgame_mp_x64.dll`: `d57633150f3b73de825fb653a050137d14b26e18d3e998f289abac836e328034`
- `ui_mp_x64.dll`: `6b2da8a00fcb7591f25f8176929867476eed5196c5ea91927376ea2259f65269`

## Not performed / blocked

- Exhaustive menu navigation/resolution matrix: **WAIVED BY PROJECT OWNER** (basic UI load smoke PASS).
- Hitbox moving-target/lean-hit/server antilag-off live toggle, full campaign cycle, per-bot XP progression, CSV >1k rows, PRZAC evidence retention, invalid-index fault injection: NOT TESTED.
- Cross-platform Linux/macOS/Android/WASM builds/CI and Linux `crash_supervisor_test`: BLOCKED/NOT TESTED locally.
- Client FPS/frame time, server per-frame profiling, network byte-rate, snapshot/bot-internal timing, heap leak profiling: NOT TESTED. See `../RELEASE_READINESS.md`.
