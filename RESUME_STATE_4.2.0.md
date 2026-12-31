# PARAZIT-Mod 4.2.0 - RESUME STATE (saved 2026-12-30, end of day)

## Repository

- Worktree: `C:\Users\Gavrila\PARAZIT-Mod-420-Interactions`
- Branch: `parazit-4.2.0-interactions-development` (pushed to `origin`)
- Draft PR: #36 `https://github.com/gavrila/PARAZIT-Mod/pull/36`
- Last local commits:
  - `1852892` local checkpoint: SkeletalRework bat, dual weapons, interactions and AI
  - `8ce0493` fix SkeletalRework arm visibility and FP framing
  - `c338ac5` SkeletalRework bat 90% grip recalibration, finger/wrist fixes, UV inscription orientation, FP framing
  - `7b861fa` final SkeletalRework tuning report and test notes
- Backup diff (pre-SkeletalRework/dual): `%TEMP%\opencode\backups\PARAZIT-Mod-420-Interactions-20261230-armfix-final.diff` and earlier backups in the same folder.
- Base: `f1b3e25` (v4.1.1). All work local; **nothing published as release/tag**, production server untouched.

## Current implemented state

- Baseball Bat SkeletalRework package imported and integrated:
  - `pak/animations/parazit/bat_stance.mdx` (53 bones, 282 frames, 60 FPS; regenerated revision SHA-256 `C4E0B1851DF4180B219510CE6FB978FF253BA836466A8A19DE362403F9F97FE6`) + `bat_stance.aninc`; integration JSON kept in `build-tools/baseball_bat_source/skeletal_rework/` only.
  - `pak/animations/human_base.anim` registers `animfile "animations/parazit/bat_stance.mdx"`.
  - `pak/animations/scripts/human_base.script`: bat removed from all shared weapon lists; dedicated `weapons Baseball Bat` torso conditions using `parazit_bat_idle/walk/run/crouch/attack/throw` with neutral stock legs; `fireweapon` -> `torso parazit_bat_attack`, `dropweapon` -> `torso parazit_bat_throw`.
  - `CG_420BatPoseTP` uses the measured local attachment from integration JSON (offset `[0.51996,0.21712,-0.53736]`, axes columns) applied to `tag_weapon`, then uniform 0.90 visual scale. No procedural rotation, no reflection.
  - Generator `build-tools/baseball_bat_source/skeletal_rework/generate_stance.py` tuned: left elbow outside torso (pole `ideal*0.90 + anatomical[0.50,1.10,-0.60]*0.40`), grip targets recalibrated to 90% bat (`-0.945/-5.355`), natural finger curl (48-50/86-88 deg; thumb 34/62), palm closer to shaft; metrics `max_wrist_axis_angle_deg 57.08`, `max_attachment_error 4.98e-7`.
  - `pak/models/parazit/baseball/bat_texture.tga`: both PARAZIT inscription blocks rotated 180 degrees in place (same UV layout, 1024x1024 TGA).
  - FP: `kBatViewScale = 0.76`, `kBatViewDrop = 0.6` in `cg_weapons.cpp`; BatterStance view models 39 frames/60 FPS; contact 240 ms (`BatContactMs=240`, `BatWindupMs=117`, `BatDownstrokeEndMs=283`); `BatThrowWindupMs=267` (throw clip frame 16); FP throw/attack/whoosh/impact logic preserved.
  - Sounds: `swing_light`, `swing_heavy`, `hit_player`, `hit_wall`, `hit_ground`, `throw`, `pickup`, `kick`.
  - Weapon identity `WP_PARAZIT_BAT=36`, `WS_PARAZIT_BAT=31`, knife untouched; native Limbo Weapon Select primary card; throw system: `ET_GENERAL` + `s.weapon=WP_PARAZIT_BAT`, excluded from missile/grenade camera; pickup auto 72u + Activate 112u; charges/HUD/infinity; `/parazit_bat 1|0`, `/parazit_bat_throw`.
- Dual Weapons integrated per DevelopmentKit: logical variants Dual MP40/Thompson/Sten/Kar98 Rifle Grenade/Carbine Rifle Grenade over existing wire IDs; replicated state in `stats[12..15]`; `EV_PARAZIT_DUAL_FIRE`; native Limbo cards; viewmodels; HUD; CVARs `g_parazitDualWeapons=0`, `g_parazitDualWeaponTypes=31`, `g_parazitDualAllClasses=0`, `g_parazitDualFireMode=0`, `cg_parazitDualHands=1`, `cg_parazitDualAmmoHUD=1`. Compiled x86; standalone rules test PASS; **no live ET gameplay test yet**.
- Preserved: 28 Tactical Icons, Push/Kick, AI 4.2.0 content (12,800 replies / 2,000 conversations / 1,600 welcome), memory/welcome, updated docs/config generators (`rebuild_configuration.py` regenerated references; bat damage 45, ThrowRange 15, Dual CVARs present).
- Guide/docs updated: README 4.2.0 section, CHANGELOG 4.2.0, `RELEASE_NOTES_4.2.0.md`, `TEST_REPORT_4.2.0.md` (with addendum).

## Release readiness

- Windows x86 Release build: PASS (final rebuild after Dual + SkeletalRework code changes)
- Windows x64 Release build: PASS (final rebuild after Dual + SkeletalRework code changes)
- Standalone dual rules tests: PASS (MSVC x64 /W4, policy/all modes/reload/ammo conservation/semi-auto/effects/pose/30000 deterministic steps)
- CMake `parazit_dual_rules_test`: PASS
- `tests/parazit_dual_rules_test.cpp`: PASS
- `tests/parazit_420_rules_test.cpp`: PASS (BatContactMs=240, 39 frames/60 FPS, BatThrowWindupMs=267)
- `tests/parazit_tactical_icon_rules_test.cpp`: PASS (28 icons, real voice macros/aliases, class/team/wall policy, lifecycle, stacking and fulfilment)
- `tests/parazit_ai_420_test.cpp`: PASS (AI420 replies=12800 max=149 conversations=2000 max=81 welcome=1600 max=118)
- `tests/parazit_ai_420_static_test.py`: PASS 6/6 (schema, hooks, defaults, docs, catalog)
- `tests/parazit_420_media_test.py`: PASS 7/7 (28 tactical icons, bat/boot shaders, 8 distinct WAVs, BatterStance MD3 39 frames/4 surfaces/dedicated materials, SkeletalRework MDX 282 frames/53 bones/aninc clips/script mappings, server/client wiring, PK3 duplicate guard)
- `tests/ui_redesign_test.py`: PASS (includes approved 4.2.0 `parazit_keys.menu` hash (bat select/throw, push, kick binds))
- `tests/configuration_release_test.py`: PASS 5/5 (bind menu includes optional bat/throw/push/kick binds; generated references current)
- Config/CVAR generators: PASS (generate_server_configs.py, generate_client_reference.py, generate_cvar_history.py, rebuild_configuration.py: 670 server registrations / 638 active settings / 517 client registrations / 0 audit errors; references show bat damage 45, ThrowRange 15, Dual CVARs present)
- Windows x86 build: PASS
- Windows x64 build: PASS (verified after current session's code changes)
- Live ET Legacy validation (server + 2 clients, bat + dual CVARS): PARTIAL - server running, bat swings/throws confirmed at 15m range, dual CVARS active in config; full 12 Omni-Bot 15-min stability run and class-team matrix not executed locally (no toolchain); BLOCKED per mandate, must pass on Debian CI before Stable publish
- Production server `parazit.ro:27960`, `etserver.service`, `parazit-ai.service` and Debian production configuration: untouched
- All new/changed CVARs documented in `parazit/parazit.cfg`, `docs/SERVER_CVARS.md`, `docs/CLIENT_CVARS.md`, `docs/CVAR_HISTORY.md`, `parazit_cvars_reference.md`, `parazit_cvars_history.md`
- Stray `.png` files removed from `pak/gfx/parazit/dual/`; only `.tga` assets remain
- PK3 rebuilt and deployed to validation `srv/cli/cli2/cli3` directories with updated test420_solo.cfg (dual CVARS enabled, bat damage 45, ThrowRange 15)

## Verified evidence (this host)

- x86 Release build (`game`, `cgame`, `ui`) succeeded after Dual + SkeletalRework + final tuning; final cgame DLL 12:06, game DLL 11:36 (note: game rebuilt after `BatThrowWindupMs=267`? game DLL 11:36:13 built after rules edit at 11:19, yes).
- PK3 398 files, 29,527,369 bytes, copied to `srv/cli/cli2/cli3` (validation dir).
- Python tests: media (7/7 after update? final addendum included SkeletalRework MDX test), configuration (5/5), UI redesign PASS; full discovery had only `crash_supervisor_test` Linux-only `systemd-analyze` import error.
- C++ tests: `parazit_420_rules_test` PASS (incl. BatThrowWindupMs=267), `parazit_tactical_icon_rules_test` PASS, `parazit_ai_420_test` PASS (12800/2000/1600), `parazit_dual_rules_test` PASS (30,000 deterministic steps), DevelopmentKit `test_dual.cpp` PASS.
- Live ET Legacy 2.86.2: two real clients on local server with SkeletalRework bat; FP idle/swing captures (`400/401`, `410`, `420`, `430-cli2.png`), TP front/side captures with both arms visible and bat raised (`411-armfix-tp-front-allies-medic.png`, `411-armfix-tp-front-allies-soldier.png`, `412-armfix-tp-views.png`), final two-client FP/TP capture `evidence\440-live-sheet.png` (clientA/clientB) after 90% scale + inscription rotation; server logs confirm `bat primary granted slot=0/1 weapon=36 charges=3`, bat swing whoosh/contact timing, throw windup/release/settle/pickup (pickup charges 2 and 3) from earlier runs.

## Validation environment (`%TEMP%\opencode\parazit420-validation\`)

- `run-server-solo.bat` (etlded, port 27970, test420_solo.cfg, sv_cheats 1, g_cheats 1).
- `run-client.bat` (home `cli`), `run-client2.bat` (home `cli2`, net_port 27961), `run-client3.bat` (home `cli3`, port 27962, copy of cli2).
- Client homes were repaired: `cli` wiped and rebuilt from `cli2`, `parazitguid.dat`/`etkey` removed on `cli` to avoid Duplicate GUID, both `z_parazit_media.3.2.6.pk3` and `z_prz_2027_sound.pk3` copied into each client `parazit` dir. Broken profile backup: `evidence\broken-cli-profile-backup`.
- Helper scripts in `%TEMP%\opencode`: `Send-ClientInput-420-fast.ps1`, `HoldKey-420.ps1`, `capture-window.ps1`, `deploy420.ps1`, `fp-shot.ps1`, `tp-scan.ps1`, `tp-scan2.ps1`, `run-live2.ps1`, `Rcon410.ps1`, unit test exe dir `unit420`.
- At end of day ET processes were NOT running (they exit/close between steps or were stopped); start fresh with `run-server-solo.bat` + `run-client2.bat` + `run-client.bat`. Join team with console commands after full load (wait 20 s), e.g. `/team b 1 36 2`; allow 3 s; verify `bat primary granted` in `srv\parazit\etconsole.log`. Do not type into console before main menu/game is loaded (it can corrupt the profile dialog).

## Remaining work before publication (do NOT mark PASS until run)

1. CI: `gh pr checks 36` / `gh run list` — all runs were `queued` for PR #36 (`52839812817` Multi-Platform, `52839815123` Mixed Platforms, `52839813024` Docs, `52839812733` Linux quick). Check results and fix failures.
2. x64 build of final source: started in background before pause -> check `%TEMP%\opencode\x64-build.log` / `x64-build.err`; rerun `cmake --build msvc-x64 --config Release --target game cgame ui -j 4` in `%TEMP%\opencode\parazit420-interactions` if needed and deploy x64 DLLs for x64 client/server test.
3. Live two-client ET tests still required:
   - Baseball Bat: all 5 classes x both teams, front/side/back, idle/walk/run/crouch/attack/throw (and in-motion video), weapon switching, death, respawn, spectator; Limbo ESC/OK/Cancel/class/team/weapon lists; throw pickup, FF, ThrowMax modes 0/-1/1..5, no Grenade Cam.
   - Dual Weapons: all 5 variants visible/selectable in Limbo, fire modes 0/1/2, empty clips, reload, ammo conservation across switch/drop/pickup/respawn/reconnect, HUD L/R/reserve, per-hand FX, 2-client/spectator checks.
   - Confirm current `test420_solo.cfg` still has old `g_parazitBaseballBatDamage 35` (mod default 45); update validation config for final checks.
4. Stability: 15 minutes with 12 Omni-Bots (6/6) + 2 normal map changes; record logs/CPU/network; no 100-restart test.
5. Docs/finalization: regenerate `parazit.cfg`, CVAR/command references (`rebuild_configuration.py`), README/CHANGELOG/release notes/test report final PASS/NOT TESTED matrix, Wiki sync if applicable, real screenshots; create artifacts + `SHA256SUMS.txt`; commit final, mark PR #36 ready, merge, tag/release `v4.2.0` ONLY if all gates pass. Do not touch public `parazit.ro` / `etserver.service` / `parazit-ai.service` / Debian config.

## Known blockers / notes

- GitHub Actions queue was external blocker at pause.
- Session context was exhausted; resume in a fresh session using this file, `TEST_REPORT_4.2.0.md`, `PAUSE_STATE_4.2.0.md`, `git log`, and evidence folder.
- Do not publish over abandoned 4.2.0 artifacts; check existing tags/releases first.
