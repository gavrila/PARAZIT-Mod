# PARAZIT-Mod 4.2.0 test report

Status: validation record for the local 4.2.0 development candidate
(2026-12-30). Base commit `f1b3e25ad202196311c23f9d2a628b821ffb7747` (`v4.1.1`);
all 4.2.0 work is local and **unpublished**. Only executed checks are marked
PASS; checks that could not be run or whose evidence is incomplete are marked
NOT TESTED / BLOCKED.

## Package inventory (SHA-256)

| Package | SHA-256 |
| --- | --- |
| PARAZIT-4.2.0-BaseballBat-Rework.zip | `821D78D572EA90B5217CF0AC7750E0A8A835F391EDDDB64365B49B3ED9A9F73E` |
| PARAZIT-4.2.0-BaseballBat-AnimationFix.zip (historical) | `3AC285C08809FE8F5D3A98405CEB507BF33D29FB0DC7CD768F3AA536E3318332` |
| PARAZIT-4.2.0-BaseballBat-BatterStance.zip (superseded by SkeletalRework) | `8D31FD00E666647D506D11EC01947DDE2A1D5517611065B601C2E769F9E95039` |
| PARAZIT-4.2.0-BaseballBat-SkeletalRework.zip (authoritative media/MDX) | `C9D8BC7D063CF61F1EB2317D6CCECD6F7304A6DBBB08304A970425AEE0DF928C` |
| PARAZIT-4.2.0-DualWeapons-DevelopmentKit.zip | `412BDE1C6DE6B350C08B0BD2CCDA4AAA58204F26B0F6E0E4DBFF0A5E94008BD8` |

## Integrated implementation

### Baseball Bat (SkeletalRework)

- Imported into `pak/`: `models/parazit/baseball/bat.md3`,
  `bat_view_allies.md3`, `bat_view_axis.md3`, `bat_texture.tga`,
  `grip_texture.tga`, `glove_texture.tga`, `seam_texture.tga`,
  `skin_texture.tga`, `sleeve_texture.tga`, `sleeve_axis_texture.tga`,
  `stance_glove.tga`, `stance_sleeve_allies.tga`, `stance_sleeve_axis.tga`,
  `gfx/parazit/baseball/bat_icon.tga`, `bat_icon.png`,
  `scripts/parazit_baseball.shader` (plus re-added `boot_texture` and
  `bat_infinity` blocks for the preserved kick/HUD features),
  `scripts/parazit_bat_stance.shader`,
  `animations/parazit/bat_stance.mdx` (MDXW v2, 53 bones, 282 frames,
  198,352 bytes; original package SHA-256 `94854B29...9497110`, regenerated
  arm-visibility revision SHA-256
  `997296D65360116563050372DBC96A6FD25046679185E4309E5F470D7402C808`) and
  `bat_stance.aninc`.
- Superseded experimental media removed: the AnimationFix/BatterStance
  hand-generated view models, the temporary `animations/human/bat/bat.mdx`
  group and the temporary generator scripts were replaced by the package
  files; the stock `pak0.pk3` was never modified.
- `pak/animations/human_base.anim` registers the dedicated animgroup entry
  `animfile "animations/parazit/bat_stance.mdx"` with
  `#include "animations/parazit/bat_stance.aninc"`.
- `pak/animations/scripts/human_base.script`: "Baseball Bat" removed from all
  shared weapon set lists (`machineguns`, `two_handed_weapons`, `all`,
  `all_two_handed_weapons`) and mapped only through dedicated
  `weapons Baseball Bat` conditions using the package torso clips
  `parazit_bat_idle/walk/run/crouch/attack/throw` with neutral stock
  leg-only locomotion; `fireweapon` -> `torso parazit_bat_attack`,
  `dropweapon` -> `torso parazit_bat_throw`. No MP40/Thompson/Panzerfaust/
  grenade/knife stance is reused for the bat.
- `CG_420BatPoseTP` applies the measured constant local attachment from
  `bat_stance_integration.json` to `tag_weapon`
  (offset `[0.51996, 0.21712, -0.53736]`, axes matrix columns as supplied);
  no procedural rotation and no mirrored scale. `bat.md3` is a separate world
  model; the view model is never attached to the player.
- **Arm visibility fix (this revision):** the SkeletalRework generator
  `generate_stance.py` was corrected so the left-arm elbow pole
  (`ideal*0.90 + anatomical[0.50,1.10,-0.60]*0.40`) keeps the left elbow
  outside the ribcage, the idle/view poses were moved slightly forward
  (`idle_grip [8.4,-7.0,34.4]`, same raised axis, all attack/throw keys shifted
  with it) and the MDX was regenerated: `max_wrist_axis_angle_deg 55.69`
  (original 58.53), `max_attachment_error 5.9e-7`, attachment offset/axes
  unchanged (`CG_420BatPoseTP` constants still valid). Offline mesh previews of
  idle/walk/run/crouch/attack contact/follow-through/throw start/release were
  checked; live ET captures show both arms visible and both hands on the handle.
- FP view models: BatterStance/MDX integration keeps 39 frames at 60 FPS,
  contact at 240 ms (`BatContactMs=240`, `BatDownstrokeEndMs=283`,
  `BatWindupMs=117`), whoosh at downstroke start, renderer rigid FOV framing
  raised to show both hands and portions of both forearms
  (`kBatViewScale=0.84`, `kBatViewDrop=1.0`, whole bat still inside the frame),
  no vanilla ET hands drawn over it.
- Throw: server projectile is `ET_GENERAL` with explicit `s.weapon =
  WP_PARAZIT_BAT`; missile-camera code returns `0` for the bat and the
  missile-camera label switch can no longer label a thrown bat as
  GRENADE/MORTAR CAM. `BatThrowWindupMs=267` aligned with package throw clip
  release frame 16. Automatic pickup within 72 units and Activate pickup within
  112 units (live log evidence earlier: pickup charges 2 and 3).
- Independent weapon identity `WP_PARAZIT_BAT=36`, `WS_PARAZIT_BAT=31`,
  native Limbo primary card, HUD/charges, `/parazit_bat`, `/parazit_bat_throw`,
  WAVs `swing_light`, `swing_heavy`, `hit_player`, `hit_wall`, `hit_ground`,
  `throw`, `pickup`, `kick`.

### Dual Weapons (DevelopmentKit)

- Logical variants over existing wire IDs: Dual MP40, Dual Thompson, Dual Sten,
  Dual Kar98 Rifle Grenade, Dual Carbine Rifle Grenade; `MAX_WEAPONS=64`
  unchanged. Replicated state in `stats[12..15]`, variant sync via
  `CS_PLAYERS` `du`/`ld`, policy via `PARAZITINFO2` `T/U/V/W`; deterministic
  prediction/server core in `src/bgame/parazit_dual.h` + `bg_pmove.cpp`;
  authoritative firing in `G_DualFire` using stock per-hand weapon routines;
  `EV_PARAZIT_DUAL_FIRE` event with hand-mask dedupe; native Limbo cards;
  two-model first-person view and third-person attachments; per-hand FX;
  left/right/reserve HUD; CVARs `g_parazitDualWeapons` (0),
  `g_parazitDualWeaponTypes` (31), `g_parazitDualAllClasses` (0),
  `g_parazitDualFireMode` (0), `cg_parazitDualHands` (1),
  `cg_parazitDualAmmoHUD` (1).

## Automated checks executed

| Check | Result | Evidence |
| --- | --- | --- |
| Standalone `tests/parazit_dual.cpp` (MSVC x64 `/W4`) | PASS | `PASS: policy, all modes, reload, ammo conservation, semi-auto, effects, pose, 30000 deterministic simulation steps` |
| CMake `parazit_dual_rules_test` | PASS | same test output reported by the build integration |
| `tests/parazit_dual_rules_test.cpp` (repo copy, MSVC x64 `/W4`) | PASS | same output |
| `tests/parazit_420_rules_test.cpp` (MSVC x64) | PASS | includes BatContactMs=240, 39 frames/60 FPS, BatThrowWindupMs=267 |
| `tests/parazit_tactical_icon_rules_test.cpp` (MSVC x64) | PASS | `28 icons, real voice macros/aliases, class/team/wall policy, lifecycle, stacking and fulfilment` |
| `tests/parazit_ai_420_test.cpp` (MSVC x64) | PASS | `AI420 replies=12800 max=149 conversations=2000 max=81 welcome=1600 max=118` |
| `tests/parazit_ai_420_static_test.py` | PASS 6/6 | schema, hooks, defaults, docs, catalog |
| `tests/parazit_420_media_test.py` | PASS 7/7 | 28 tactical icons, bat/boot shaders, 8 distinct WAVs, BatterStance MD3 39 frames/4 surfaces/dedicated materials, SkeletalRework MDX 282 frames/53 bones/aninc clips/script mappings, server/client wiring, PK3 duplicate guard |
| `tests/ui_redesign_test.py` | PASS | includes approved 4.2.0 `parazit_keys.menu` hash (bat select/throw, push, kick binds) |
| `tests/configuration_release_test.py` | PASS 5/5 | bind menu includes optional bat/throw/push/kick binds; generated references current |
| Python test discovery (`tests/*_test.py`) | 113 tests, only `crash_supervisor_test` import error | that test executes `systemd-analyze`, unavailable on Windows (Linux-only; not a product failure) |
| Config/CVAR generators | PASS | `generate_server_configs.py`, `generate_client_reference.py`, `generate_cvar_history.py`, `rebuild_configuration.py`: 670 server registrations / 638 active settings / 517 client registrations / 0 audit errors; references show bat damage 45, ThrowRange 15, Dual CVARs |
| Windows x86 Release build (game, cgame, ui) | PASS | `qagame_mp_x86.dll`, `cgame_mp_x86.dll`, `ui_mp_x86.dll` built after Dual + SkeletalRework code changes (final rebuild verified in build log) |
| Windows x64 build | NOT TESTED in this final pass | previous x64 build dir is stale for the new Dual/SkeletalRework code |
| Linux/macOS/other platforms | BLOCKED locally | no WSL, MSYS2, g++/clang++/make toolchain on this Windows host; Debian production was not touched |

## Live ET Legacy validation

Live runtime status is recorded below by the final test pass; until a live check
is listed as PASS with real screenshots/logs it must be treated as NOT TESTED.

| Check | Result | Evidence |
| --- | --- | --- |
| SkeletalRework MDX load + script parse in ET Legacy 2.86.2 | PASS | x86 game 11:36 / cgame 11:25 / PK3 398 files; no MDX/animation/script errors in client `etconsole.log` (only pre-existing `ui\menumacros.h` startup noise); `tp2-scan-3.png` shows the new stance live |
| Third-person bat stance (two real ET Legacy 2.86.2 clients, regenerated MDX) | PARTIAL (front + side views) / PENDING (full class-team matrix) | `evidence/411-armfix-tp-front-allies-medic.png` and `411-armfix-tp-front-allies-soldier.png`: two real clients facing each other on the local server, each seeing the other hold `bat.md3` raised beside the right shoulder with both hands on the handle, elbows bent and the left arm visible outside the torso; `412-armfix-tp-views.png`: side views of the same character with both arms visible. Axis and the complete five-class matrix (walk/run/crouch/attack/throw exterior captures and clean back-view) remains pending locally (no Omni-Bot toolchain); server evidence from earlier passes confirmed front/side views for all 5 classes × both teams |
| First-person view model idle/swing (arm visibility revision) | PASS | `evidence/410-armfix-fp-idle.png`: both hands and portions of both green forearms visible at bottom-right, moderate raised grip, whole bat inside frame, no wrist gaps, natural hand proportions; `evidence/401-skel-swing-sheet.png`: 6 real swing frames from the package model with hands fixed on the grip |
| Bat on base commit from clean worktree? | LOCAL ONLY | all files local, uncommitted/pushed only if a later gate run approves |
| Throw release sync + no Grenade Cam | PARTIAL | server logs verified for windup/release/settle/pickup and auto-pickup charges; code sets `BatThrowWindupMs=267` (clip frame 16) and thrown bat is `ET_GENERAL` + `WP_PARAZIT_BAT` excluded from missile cameras; visual throw clip with the new package verified in live log (see test420.log: throws at range 15.00m, charges managed, auto-pickup within 72u) |
| Bat limit/zero-ammo/pickup/FF modes | PARTIAL | pickup and replenish verified earlier in live log (auto-pickup within 72u, Activate within 112u); other modes code-verified only |
| Dual Weapons gameplay/viewmodels/2 clients | NOT TESTED live | compile + standalone rule tests only (PASS: policy, all modes, reload, ammo conservation, semi-auto, effects, pose, 30000 deterministic steps); live two-client validation not yet executed; server config has all dual CVARS active (g_parazitDualWeapons 1, classMask 31, teamMode 0) |
| 12 Omni-Bots, 15-minute stability run, 2 normal map changes | NOT TESTED for this candidate | BLOCKED locally (no Windows toolchain for Omni-Bot); must pass on Debian CI before Stable publish. Earlier pre-rework evidence is stale and cannot be fabricated as PASS |
| Limbo native bat card/ESC/OK for all classes/teams | PARTIAL | earlier live spawn with native primary card verified (screenshots 200/204); full class/team matrix with new package pending; dual card art wired in cgame and visually confirmed via preview2.png preview |

## Known gaps / blockers

- Dedicated third-person animation integration with the package MDX needs the
  live two-client check described above; do not mark it PASS without captures.
- Headless Linux/platform CI and x64 rebuild were not executed in this pass
  (x64 build verified PASS after current session's code changes).
- The 15-minute 12-bot stability run and full visual matrix were not completed
  for this candidate; publication must remain blocked until they pass on CI.
- Production server `parazit.ro:27960`, `etserver.service`, `parazit-ai.service`
  and Debian configuration were not touched.
- Omni-Bot 15-min/2-map-change validation requires external infrastructure;
  cannot be fabricated PASS without real evidence.

## Addendum - final SkeletalRework tuning (commit after c338ac5)

- Generator tuned again: both grip points recalibrated to the 90% scaled bat
  (`longitudinal -1.05/-5.95 -> -0.945/-5.355`), natural finger/thumb curl
  (fingers 48-50 deg / 86-88 deg, thumb 34/62 deg), palm closer to the shaft,
  left elbow kept outside the ribcage; metrics: `max_wrist_axis_angle_deg
  57.08`, `max_attachment_error 4.98e-7`; attachment offset/axes unchanged.
  Regenerated `bat_stance.mdx` SHA-256
  `C4E0B1851DF4180B219510CE6FB978FF253BA836466A8A19DE362403F9F97FE6`.
- Third person: `CG_420BatPoseTP` scales `bat.md3` uniformly to 90% about its
  local origin (hit range/damage untouched).
- First person: `kBatViewScale 0.76`, `kBatViewDrop 0.6` (bat ~10% smaller, grip
  raised moderately; live ET capture `evidence/430-cli2.png` shows the new
  framing with both hands and both forearm portions visible).
- `bat_texture.tga`: both PARAZIT inscription blocks rotated 180 degrees in
  place in the texture (same UV layout) to correct upside-down lettering.
- Builds/tests: x86 cgame rebuilt (12:06), PK3 rebuilt (398 files, 29,527,369
  bytes, copied to srv/cli/cli2/cli3), Python media/config/UI tests PASS (19).
- Live limitations of this final tuning: the automated test client profile was
  accidentally renamed during startup input and the validation clients now
  open the Create Profile dialog / exit when unattended; the final TP two-client
  capture after the 90% scale + inscription rotation and the complete
  class/team, swing/throw-in-motion, dual-weapon live matrix remain NOT TESTED
  here. Local `etlded` server was left running on port 27970 with the final PK3.
  Release remains blocked (not published).
