# PARAZIT-Mod 4.2.0 - PAUSED STATE / EXACT RESUME POINT

## Latest pause - 2026-12-30 (~09:05, after Baseball Bat hand/TP visual fixes)

Paused again at the maintainer's request. No GitHub push, release, tag, Wiki edit or
production-server action was performed. The server section below is historical for the
first pause; current state is this section.

### Current files / build state

- Active worktree: `C:\Users\Gavrila\PARAZIT-Mod-420-Interactions` (all changes uncommitted).
- `src/game/g_cmds.cpp`: fixed `G_IsPrimaryWeapon` compile error (`return qboolean(...)`).
- `src/cgame/parazit_420_client.inc`: restored the missing `}` closing the anonymous namespace.
- x86 build (`C:\Users\Gavrila\AppData\Local\Temp\opencode\parazit420-interactions\msvc-x86`):
  `game`, `cgame`, `ui` all compiled AFTER native Limbo/loadout and 39-frame timing changes.
  x64 build is STALE (not rebuilt since these changes).
- Throw pickup fix implemented in `src/game/parazit_420_server.inc`:
  - new `BatPickupSlot420(slot, ent)` shared helper (pickup.wav, charge++, weapon bit, log);
  - automatic pickup in `G_420Frame` when an alive eligible player is within 72 units of a
    settled thrown bat;
  - `G_420BatTryPickupNear` refactored to use the helper (Activate range 112 units);
  - live log evidence in the earlier session: `bat throw pickup slot=0 ... charges=2` and
    `slot=1 ... charges=3` (both bats on the ground were recovered and removed).
- Refined 39-frame/60fps viewmodels exported with Blender 4.3.2 and copied to
  `pak/models/parazit/baseball/`:
  - source: `build-tools/baseball_bat_source/rig_and_export.py` (+ `export_metrics.json`,
    `rig_metrics.json`), working build dir
    `C:\Users\Gavrila\AppData\Local\Temp\opencode\parazit-bat-animfix-build\`;
  - current MD3s are 3,332,900 bytes, 39 frames, 5 surfaces (bat, grip, skin hands only),
    `max_grip_error 1.17e-5`, `contact_ms 200`;
  - current FP look = bare skin hands (no brown gloves, no sleeves), global scale 0.50
    so the whole bat now fits on screen (verified in ET Legacy screenshot
    `evidence\210-noglove-idle.png`);
  - `parazit_bat.weap` `flashSound` changed to `swing_heavy.wav`; old
    `swing/hit/wall/object.wav` removed; new 7 WAVs present.

### OPEN visual issues (user feedback, must fix first on resume)

1. FP arms: removing sleeves/gauntlets made the hands float ("nu se mai vede deloc bratul").
   Need SHORT bare-skin forearm stubs from the bottom/off-screen edge to each hand so the
   arms are visible without gloves and without the old bulky sleeves. Suggested approach:
   add a tapered closed skin-texture forearm stub per hand in `rig_and_export.py`
   (anchored at wrist/cuff toward elbow/shoulder, fully attached to `.hand` bone so no
   gaps, length enough to exit screen bottom at scale 0.50), remove/clean the odd original
   "glove cuff" chunks, re-export both MD3s and re-test FP idle + swing frames.
2. TP batter stance: currently the character holds the bat horizontally at waist like an
   MP40 because the anim script maps Baseball Bat into `two_handed_weapons`/`machineguns`
   (`stand_machinegun`) and `CG_420BatPoseTP` aligns the bat strictly between
   `tag_weapon`→`tag_weapon2`. User requires the bat raised up in a baseball batter stance
   (as if about to hit), visible on another player facing the viewer.
   Experiments done (not final):
   - `stand_rifle` and `stand_panzer` still produced a low horizontal bat;
   - `stand_grenade` override was written/built last and copied to the validation PK3,
     but its look was NOT yet visually verified.
   Candidate approach: pick an anim-script idle pose with a raised arm (e.g.
   `stand_grenade`) and rework `CG_420BatPoseTP` so the bat is positioned at the raised
   hand and angled up/back over the shoulder instead of along the hand-to-hand line;
   `stand_grenade` is currently inserted as a test in
   `pak/animations/scripts/human_base.script` (see warning below).

### CRITICAL cleanup needed before continuing

- `pak/animations/scripts/human_base.script` currently contains a TEMPORARY test override
  at the top of `STATE COMBAT > idle`:
  `weapons Baseball Bat { both stand_grenade }`.
  The clean pre-test copy is
  `C:\Users\Gavrila\AppData\Local\Temp\opencode\human_base.script.bak` (it contains the
  original `Baseball Bat` additions to the weapon lists only). Restore it, then implement
  the final TP mapping/pose deliberately.
- The validation PK3 (`...\parazit420-validation\parazit-4.2.0.pk3`, 27,092,566 bytes,
  09:00:35) was built with that temporary `stand_grenade` override. The project `pak/`
  itself has the same temporary script (same PK3 content apart from packaging time).
  Rebuild the PK3 after restoring/finalizing the script.
- Note: the project `pak/animations/scripts/human_base.script` line endings were set to
  LF by the Python edit; the backup is the reference.

### Validation environment state

- Local validation server `etlded` (pid 4508, started 09:00:35) is still running with
  `run-server-solo.bat` / `test420_solo.cfg` (map radar, sv_cheats 1, `parazit-4.2.0.pk3`
  + x86 DLLs). Two validation clients (`cli`, `cli2`) were stopped/closed; `cli`'s
  `etconsole.log` shows clean client shutdown. Clients tend to disappear between manual
  steps (user closes them or they exit), so tests must be short and self-contained.
- `test420_solo.cfg` still has old values: `g_parazitBaseballBatDamage "35"` and no
  `ThrowRange/ThrowDamage/ThrowCooldown/ThrowFriendlyFire/ThrowPickup/ThrowLifetime`
  entries (mod defaults apply where absent). Update before final validation.
- Helpers in `C:\Users\Gavrila\AppData\Local\Temp\opencode\`:
  `tp-test.ps1` (fresh server + both clients + joins + capture; Turn arg must use `+`
  separators, NOT `|`), `Send-ClientInput-420-fast.ps1`, `HoldKey-420.ps1`,
  `capture-window.ps1`, `LimboClick-420.ps1`.
- Deterministic third-person screenshot route discovered (not yet tested):
  `sv_cheats 1` is already set on the validation server; client console `viewpos` prints
  `(x y z) : yaw` (written to `cli\parazit\etconsole.log`), and server command
  `setviewpos x y z yaw` (g_cmds.cpp) teleports the player when cheats are enabled. Plan:
  read `viewpos` on cli2 (the bat holder), compute a point ~110 units in front of cli2
  along its yaw, send `setviewpos` to cli1 with yaw+180, capture cli1 window -> guaranteed
  front third-person view of cli2. (`cg_thirdPersonAngle` is cheat protected on client
  and could not be used.)
- Clients command lines identify them: `...validation\cli"` (cli1, 1296x759 at -23,4)
  and `...validation\cli2"` (cli2, 1296x759 at 152,59); use
  `Get-CimInstance Win32_Process -Filter "Name='etl.exe'"` and `.Contains('validation\cli2"')`
  / `.Contains('validation\cli"')`.

### Evidence collected after the first pause (in `parazit420-validation\evidence\`)

- `200-native-bat-spawn.png`, `201-new-anim-idle.png`, `202-native-after-restart.png`:
  native Limbo primary bat spawn, HUD `x3 Baseball Bat` + bat icon, 39-frame idle model.
- `204-handfix-bat-idle.png`, `205-swing-1..8.png`, `205-swing-sheet.png`: older
  gloves+gauntlets+short-sleeves variant at scale 0.68 (superseded visually, kept as
  history).
- `210-noglove-idle.png`: current bare-hands/no-sleeves smaller-bat FP look (whole bat
  visible; arms floating -> must fix).
- `211..212`, `220..227`, `233..234`: third-person tests showing horizontal
  MP40-like bat hold with `stand_machinegun`/`stand_rifle`/`stand_panzer` (all rejected
  visually; `stand_grenade` not yet seen).
- Earlier successful TP front view: `212-cli1-moved.png` (medic facing viewer, bat
  horizontal at waist).
- Auto-pickup evidence in server `etconsole.log`: pickup lines at 97350/97600 (previous
  server run) and throw windup/release/settle lines.

### Still pending after the visual fixes

- Rebuild x86 (if code changed) and x64; rebuild fresh PK3 and copy to `srv/cli/cli2`.
- Finish TP batter-stance implementation + verify FP short arms in idle and all swing
  frames; capture real screenshots/video.
- Full validation per mandate (all classes/teams, Limbo native primary list click/ESC/OK,
  disabled/FF/unlimited `ThrowMax` modes, 12 Omni-Bots 15 min + 2 map changes, etc.),
  docs/config generators (`parazit.cfg`, README, CHANGELOG, references,
  `TEST_REPORT_4.2.0.md`, `RELEASE_NOTES_4.2.0.md`), leave final local server/client
  running. Linux build remains BLOCKED locally (no WSL/MSYS2/g++/clang++/make).
  Do not publish to GitHub or touch production.

---

# Historical pause (first pause, before AnimationFix resume)

Paused on 2026-12-30 at the maintainer's request while awaiting the new
Baseball Bat package containing the corrected animations. No GitHub push,
release, tag, Wiki edit or production-server action was performed.

## Worktree

- Active worktree: `C:\Users\Gavrila\PARAZIT-Mod-420-Interactions`
- Base commit: `f1b3e25ad202196311c23f9d2a628b821ffb7747` (`v4.1.1`)
- All 4.2.0 changes are intentionally UNCOMMITTED in this worktree.
- Do not touch the old dirty `C:\Users\Gavrila\PARAZIT-Mod` worktree.

## Backups

- Pre-rework backup:
  `C:\Users\Gavrila\AppData\Local\Temp\opencode\backups\PARAZIT-Mod-420-Interactions-before-bat-rework-20261230.zip`
- Paused-state full backup:
  `C:\Users\Gavrila\AppData\Local\Temp\opencode\backups\PARAZIT-Mod-420-Interactions-paused-20261230.zip`
- Tracked-diff snapshot:
  `C:\Users\Gavrila\AppData\Local\Temp\opencode\backups\PARAZIT-Mod-420-Interactions-paused-20261230.diff`
- Approved package archive remains at:
  `C:\Users\Gavrila\Desktop\New folder (2)\PARAZIT-4.2.0-BaseballBat-Rework.zip`
- Blender 4.3.2 Windows x64 download (405,138,423 bytes, downloaded, NOT
  extracted/used yet):
  `C:\Users\Gavrila\AppData\Local\Temp\opencode\blender-4.3.2-windows-x64.zip`

## Status at pause (important: last edits are NOT compiled/tested yet)

### Done and previously built/run

- Approved BaseballBat-Rework package integrated into `pak/`:
  - `bat.md3`, `bat_view_allies.md3`, `bat_view_axis.md3` (32-frame, 50 fps viewmodel)
  - 7 original 1024x1024 textures, new transparent `bat_icon.tga`, new shaders
  - obsolete old models/textures/skin/card and old generator removed
- Independent weapon identity already in code:
  - `WP_PARAZIT_BAT = 36` (legacy lockpick wire slot, static asserts not knife), `WS_PARAZIT_BAT = 31`, `MOD_PARAZIT_BAT`
  - weapon bank 1 integration, independent stats/messages/AI hooks, knife independent
  - `pak/weapons/parazit_bat.weap` updated to new models; no old model fallback
- First-person dedicated bat renderer in `cg_weapons.cpp` / `parazit_420_client.inc`:
  - camera-local full two-hand team model, `RF_DEPTHHACK | RF_FIRST_PERSON | RF_MINLIGHT`
  - baked 32-frame swing timing via `CG_420BatAnim`; old procedural `CG_420BatPose` removed
  - framing offsets tuned; both gloved hands and sleeves visible in ET Legacy screenshot
- New throw system implemented in `src/game/parazit_420_server.inc`, `src/bgame/parazit_420_rules.h`:
  - server-authoritative windup/release, gravity, spin, wall/player/ground collision, damage,
    blood on confirmed damage, impact sounds, ground pickup via Activate, expiry, active-object cap,
    charges/auto-switch, HUD stat `STAT_PARAZIT_BAT_CHARGES`, throw sound `throw.wav`
  - client commands/events: `parazit_bat_throw`, `xprzbatthrowwind`, `xprzbatthrow`,
    `xprzbatthrowcancel`, `xprzbatswitch`
  - HUD counter/infinity icon (`bat_infinity.tga`), `xN` display; first throw/auto-switch/HUD
    decrement and projectile flight/landing were observed live in the solo validation server.
- Controls menu (`pak/ui/parazit_keys.menu`, `src/ui/ui_shared.cpp`) has binds for
  `parazit_bat` and `parazit_bat_throw`; bind cfg comments added.
- `parazit_bat`/`parazit_bat_throw` documented commands and throw CVAR registrations added in
  `g_main.cpp`; `g_parazitBaseballBatThrow*` and `...ThrowMax` exist.
- TP: `pak/animations/scripts/human_base.script` override maps `Baseball Bat` to the two-hand
  machinegun animation set; `CG_420BatPoseTP` dynamically aligns `bat.md3` between
  `tag_weapon`/`tag_weapon2`; two-hand hold was seen on a second live client (needs close-range
  recheck after latest rebuild).
- `pak/sound/parazit/baseball/throw.wav` and `pak/gfx/parazit/baseball/bat_infinity.tga` are
  original generated additions.

### Last edits made just before pause (UNCOMPILED / UNTESTED)

- Native Limbo Weapon Select integration (requested change removing the separate checkbox):
  - `cg_limbopanel.cpp`: removed `extraWeaponButton`/compact checkbox row and debug prints;
    restored weapon panel/lights positions; added `CG_LimboPanel_BatAllowed()` (reads server
    CVARs/class mask), appended `WP_PARAZIT_BAT` to `CG_LimboPanel_PrimaryWeapon` list for all
    allowed classes/teams, added bat card icon (`bat_icon`) in `GetWeaponCardIconData`, removed
    `parazit_bat` sync sends from Limbo setup/send, matching name added in
    `cg_players.cpp weaponTypes` as `BASEBALL BAT`.
  - `g_main.cpp`: `g_parazitBaseballBatDamage` default changed `35 -> 45`;
    `g_parazitBaseballBatClasses` now `CVAR_SERVERINFO`; `pak/weapons/parazit_bat.weap` damage 45.
  - `g_client.cpp`: `G_IsPrimaryWeapon` accepts bat when enabled/class mask allows; removed the
    old automatic extra bat grant from `SetWolfSpawnWeapons`; bat charges now set from primary
    bat ownership after class spawn.
  - `g_cmds.cpp`: `G_IsWeaponDisabled` validates bat cvar/class; `G_SetClientWeapons` syncs
    `parazitBatSelected` with primary bat; `Cmd_Team_f` compatibility keeps bat primary for
    legacy `/parazit_bat 1` followed by team command without weapon args.
  - `parazit_420_server.inc`: `parazit_bat 1/0` sets/clears primary loadout (`latchPlayerWeapon`
    / `playerWeapon`) and logs `primary=`.

### Known unfinished / unverified items

1. Last source edits listed above have NOT been compiled for x86 or x64, not packed into PK3,
   and not visually tested. Expect possible compile errors, especially around Limbo/weapon list
   and `G_IsWeaponDisabled`/team flow.
2. `g_parazitBaseballBatClasses` being `CVAR_SERVERINFO` needs runtime verification that client
   `CG_LimboPanel_BatAllowed()` receives the mask in serverinfo.
3. The native primary weapon list must be verified for all 5 classes and both teams, expanded
   list layout, card icon/name, mouse selection, OK persistence, respawn, ESC, and no overlap
   with SHOTS/HITS/ACC. Old `cg_parazitMeleeChoice` cvar/console compatibility remains.
4. Limbo synthetic mouse injection in the validation environment is still awkward:
   `Send-ClientInput` absolute `cclick` does not move cgame's relative cursor; relative
   `mouse_event` with `in_mouse 1`/`in_nograb 1` moves `cgDC.cursorx/cursor` (verified by debug
   log), but clean calibrated click/pickup tests still need a reliable runner. This is test
   automation, not yet proven as a product bug.
5. Throw pickup with Activate was implemented (radius 96) and logging added, but a successful
   live pickup was NOT yet captured. Verify pickup/charges/bit/HUD/hint.
6. Not yet live-tested after new code: `ThrowMax = 0` (disabled), `-1` (unlimited/infinity icon),
   values 1..5 and >5 clamp, friendly-fire on/off, lifetime expiry cleanup, object cap/spam,
   kill message/obituary, dedicated throw stats, blood on confirmed damage, hit/damage sync.
7. TP close-range two-hand viewmodel/attack/throw validation still pending; TP bat currently uses
   the approved `bat.md3` aligned between skeleton tags + procedural rotations. The new requested
   skeletal Blender animation rework is intentionally NOT started; awaiting new package.
8. Do NOT modify bat model/animations until the new package arrives. Current `bat_view_*.md3`
   are still the approved Rework package assets. Blender zip is only downloaded, untouched.
9. Linux/platform build still BLOCKED locally (no WSL/MSYS2/clang++/g++/make); do not touch
   Debian production. x64 has not been rebuilt since the earlier 4.2.0 baseline/rework start.
10. Tests and generated config/docs are stale relative to newest code:
    - `build-tools/generate_server_configs.py` / `parazit.cfg` / `pkg/` need new throw CVARs,
      updated damage 45, docs/configurator entries.
    - tests (`tests/configuration_release_test.py`, `tests/parazit_420_media_test.py`,
      `tests/parazit_420_rules_test.cpp`, `tests/ui_redesign_test.py`, keys hash tests,
      AI/docs tests) need updates for new menu hash, new binds/CVars/rules/throw/permac.
    - `README.md`, `CHANGELOG.md`, CVAR/COMMANDS references, `docs/*`, `RELEASE_NOTES_4.2.0.md`,
      `TEST_REPORT_4.2.0.md` need final rewrite; previous stability PASS report predates rework.
11. Local validation processes were stopped on pause. Temp validation root:
    `C:\Users\Gavrila\AppData\Local\Temp\opencode\parazit420-validation`
    (configs: `test420.cfg` with 12 Omni-Bots and `test420_solo.cfg`; two client homes `cli`,
    `cli2`; scripts in `C:\Users\Gavrila\AppData\Local\Temp\opencode`).
    Existing old maintainer ET client was not touched.

## Exact resume procedure

1. Do not resume until the maintainer supplies the new Baseball Bat package with corrected
   animations/command.
2. Extract the new package to a fresh temp directory, read its integration doc fully, create a
   fresh local backup of this worktree before overlaying assets.
3. Integrate only the approved new asset files/shaders/animations/icons per new doc; remove
   conflicting old files; keep all 4.2.0 source logic.
4. Implement/replace bat first-person and third-person animation integration per the new asset
   contract (no double procedural transforms; sync frames/damage/sounds with server timing).
5. Compile x86 first; fix any errors from the latest uncompiled native Weapon Select/loadout
   edits; then build x64; run CTests/Python tests; update tests/configs/docs.
6. Rebuild fresh `parazit-4.2.0.pk3` from `pak/` (exclude `pak.defs`, `pak.rules`, hidden files;
   remove stale old models), copy to validation `srv/parazit`, `cli/parazit`, `cli2/parazit`
   together with x86 DLLs; restart local ET Legacy validation server/client.
7. Re-run visual/functional validation with 12 Omni-Bots, 5 classes, Axis/Allies, 15 minutes and
   two map changes; capture real ET Legacy screenshots for FP two-hand model, TP model/animations,
   attack, throw, pickup, HUD counter/infinity, Limbo native Weapon Select, knife independent,
   controls, tactical icons, push/kick, AI/welcome/memory; validate disabled/FF/unlimited modes.
8. Finish docs/config regeneration and `TEST_REPORT_4.2.0.md`; never mark PASS untested; leave
   local server and ET Legacy client running for the maintainer. No push/publish/prod changes.
