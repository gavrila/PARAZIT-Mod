# Hitbox runtime validation - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Status: **PASS for visual overlays, stances, standing head/torso registration and antilag on/off; NOT TESTED for moving-target hit, lean hit registration and full 3-map mode coverage**
Host: isolated ET:Legacy 2.86.2 dedicated server (final 3.4.0 package/PK3/modules; port 27962) + real ET:Legacy graphical client (restored 3.2.6 UI; port 27963) + Omni-Bot 0.93 `testbot` target controlled with `bot script_run` / `HoldButton` (`BTN.CROUCH`, `BTN.PRONE`, `BTN.LEAN_L`, `BTN.LEAN_R`).

Evidence: `build/runtime-mandatory-340/evidence/hitbox-*.png`, `client-legacy-hitbox.log`, `server-etlegacy-hitbox.log`, `hitbox_trace_excerpt.log`; screenshots referenced below are in `evidence/`.

## What was actually executed

Server debug cvars: `g_hitmode 4/5/6` (Standard/Advanced/Oriented); `g_hitmodeDebug 1` for hit-volume overlay; `257`/`289` (`DEBUG_HDRAW|DEBUG_TRAY|DEBUG_SNAPSHOT`) for attack trace output; `g_antilag 1`; client `cg_delag 1` or `0`. Testbot `dontshoot true`; friendly fire off for later shots (no weapon damage or balance files were modified). `bot script_run` called `b.HoldButton(...)` on the Omni-Bot testbot; client aimed with real mouse input and fired with real LMB clicks. Server/client attack traces (`AbstractHitModel::tracePlayerBegin` / `tracePlayer`) are sent to the attacker client console by existing `Client::xprint` and recorded in `client-legacy-hitbox.log`.

## Visual hitbox overlay validation (screenshots, all modes)

| Mode | Stand | Crouch | Prone | Lean left | Lean right | Evidence |
| --- | --- | --- | --- | --- | --- | --- |
| 4 Standard (`ALIGNED_CUBOID`) | PASS | PASS | PASS | PASS | PASS | `hitbox-mode4-{stand,crouch,prone,leanleft,leanright}.png` |
| 5 Advanced (`ALIGNED_CUBOID` multi-zone) | PASS | PASS | PASS | PASS | PASS | `hitbox-mode5-{stand,crouch,prone,leanleft,leanright}.png` |
| 6 Oriented (`ORIENTED_CUBOID` rotated limb boxes) | PASS | PASS | PASS | PASS | PASS | `hitbox-mode6-{stand,crouch,prone,leanleft,leanright}.png` |

Observed: mode 4 shows head/torso/legs volumes; mode 5 shows separate head/arms/hands/torso-left/right/feet boxes; mode 6 shows oriented boxes following the visible limbs. Crouch lowers the boxes, prone lays them on the floor, and left/right lean rotates/offsets the upper-body volumes with the visual model. When hit, the touched volume flashed yellow/orange (`hitbox-mode4-headshot.png`, `hitbox-mode4-bodyshot.png`, `hitbox-mode5-torsoshot.png`, `hitbox-mode6-torso10.png`, `hitbox-mode5-crouch-headhit.png`, `hitbox-mode5-prone-hit.png`).

## Hit registration (real client shots, trace zones from client log)

| Mode | Target state | Trace `hv.type` | `hv.zone` | Result / screenshot |
| --- | --- | --- | --- | --- |
| 4 | standing head | `ALIGNED_CUBOID` | `HEAD` | PASS (`hitbox-mode4-headshot.png`; health bar dropped, testbot `Hurt by RuntimeClient`) |
| 4 | standing torso | `ALIGNED_CUBOID` | `TORSO` | PASS (`hitbox-mode4-bodyshot.png`) |
| 5 | standing head | `ALIGNED_CUBOID` | `HEAD` | PASS (`hitbox-mode5-headshot.png`) |
| 5 | standing torso/limbs | `ALIGNED_CUBOID` | `TORSO_LEFT`, `HAND_LEFT`, `ARM_LEFT` | PASS (`hitbox-mode5-torso3.png`, `hitbox-mode5-torsoshot.png`, `hitbox-mode5-torso2.png`) |
| 5 | crouching | `ALIGNED_CUBOID` | `ARM_LEFT` | PASS (`hitbox-mode5-crouch-headhit.png`; yellow flash) |
| 5 | prone | `ALIGNED_CUBOID` | `TORSO_LEFT` | PASS (`hitbox-mode5-prone-hit.png`; yellow flash) |
| 6 | standing head | `ORIENTED_CUBOID` | `HEAD` | PASS (`hitbox-mode6-headshot.png`) |
| 6 | standing torso | `ORIENTED_CUBOID` | `TORSO` | PASS (`hitbox-mode6-torso10.png`) |
| 6 | standing limbs | `ORIENTED_CUBOID` | `ARM_LEFT`, `HAND_RIGHT`, `LEG_LEFT`, `LEG_RIGHT` | PASS (`hitbox-mode6-torso2.png`, `hitbox-mode6-torso6.png`, `hitbox-mode6-torso7.png`) |
| 5/6 | leaning hit | — | — | **NOT TESTED** (lean overlays visually validated; aimed hit attempt fell after client self-death/round reset) |
| any | moving target hit | — | — | **NOT TESTED** (testbot moved off crosshair; shot hit world `entityNum 1022`; later round timer expired; no moving-target hit claimed) |

## Antilag synchronization

- With `g_antilag 1` and client `cg_delag 1`, every trace logged `AbstractHitModel::tracePlayerBegin` with `trx.time` earlier than `level.time` (e.g. `trx.time 483834` vs `level.time 483850`, 16 ms delta; `snap.lerp 483800 --> 483850`; later 200 ms / 30-34 ms deltas) and a hit result, proving snapshot rewind/interpolation + hit detection path was active.
- With client opt-out `/cg_delag 0` (server userinfo confirmed `cg_delag\0`), trace logged `trx.time == level.time` (delta 0) with no `snap.*` rewind lines, and still hit `TORSO_LEFT` (`hitbox-delag-off-hit3.png`, client log 1129500). Restoring `/cg_delag 1` restored `snap.lerp` rewinds.
- Server `g_antilag` is read-only/synced and could not be changed live (`g_antilag is read only`); server-off antilag path is covered by source/unit guards, not live toggled.

## Remaining not tested / limits

- Moving target hit registration and lean hit registration: NOT TESTED (visual boxes for those states were validated).
- Full `g_antilag 0` server toggle cannot be changed live in this build (synced read-only); client opt-out live validated; source/unit guards cover server gate.
- All modes validated in standing + crouch/prone/lean visuals; hit zones were sampled across modes/states rather than every zone in every stance/mode combination. No bone-level automated per-shot instrumentation beyond existing trace output was available.
- No weapon damage or balance values were changed.
