# Hitbox runtime validation - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Status: **NOT TESTED (in-game visual validation) / PARTIAL (source + unit evidence only)**

## Honest conclusion

Actual in-game hitbox validation for hit modes 4 (Standard), 5 (Advanced) and 6 (Oriented) was **NOT completed** in this session. No visual PASS is claimed. Controlled standing/crouching/prone, left/right lean, head/body/limb registration, advanced right torso zone, moving targets and antilag on/off behavior were not measured with the graphical client and bots.

Reason/blocker: unattended graphical test automation can connect, spawn and render the game (see `ETLEGACY_COMPATIBILITY.md`), but reliable aiming/shooting at controlled bot bones while capturing hit zones/visual overlays requires interactive camera/mouse control and bone-level instrumentation that was not available. Server logs kill events with weapons but do not expose per-shot hitbox zone or antilag rewind choice; claiming PASS from those logs or from source inspection would be fabricated validation.

## Executable evidence that was obtained

| Area | Evidence | Result |
| --- | --- | --- |
| Mirrored lean rotation (modes 4-6) | Source audit against upstream Xmod `dev-265` plus `tests/stability_audit_test.py` guards; Standard/Advanced/Oriented `axis[1]` negation retained | PASS (source/unit only) |
| Advanced mode 5 right torso box | `_torsoRightBox` uses `ZONE_TORSO_RIGHT`; guarded by `stability_audit_test.py` | PASS (source/unit only) |
| Antilag opt-out/timing | `cg_delag` missing-key default/opt-out, `g_antilag` gate, exact-frame `hmUpper = hmLower` handling; source guards and unit tests pass | PASS (source/unit only) |
| Hitbox/bleeding/antilag rule tests | CTest `parazit_bleeding_rules`, `parazit_stability_rules`, `parazit_ncs_transport` pass on x64/x86; CTest 20/20 both | PASS (unit) |
| Live combat under Omni-Bot | Server logs bot vs bot and bot vs client kills with multiple weapons (Thompson, MP40, Panzerfaust, Garand, Sten, flamethrower) during stress stages; demonstrates hit detection/gameplay is functioning but does not isolate modes 4/5/6 or zones | PASS for general combat; NOT a hitbox-mode validation |
| Live client rendering/gameplay | ET:Legacy and ET 2.60b clients connected, spawned and rendered HUD/weapons; screenshots in `evidence/` | PASS for baseline client gameplay; hitbox visuals NOT TESTED |

## Recommended controlled runtime procedure for a future interactive pass

1. Start isolated server with `g_hitmode 4`, `g_antilag 1`, `sv_cheats 1`, spawn a stationary Omni-Bot target in an open area and a controlled client shooter.
2. Capture shots at head/torso/left/right torso/arms/legs/feet in standing, crouching and prone positions, with left and right lean, for each of `g_hitmode 4`, `5`, `6`; record server/client hit-region counters or scripted debug output.
3. Repeat with `g_antilag 0` and `cg_delag 0`, and with a moving target, comparing exact-frame and rewound traces.
4. Compare mode 4/5/6 results against expected zone masks in `AbstractHitModel.cpp`; fix only confirmed mismatches without changing weapon damage/balance.

No weapon damage or weapon balance was modified in this session.
