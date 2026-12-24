# Hitbox validation report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Full detail/evidence: `HITBOX_RUNTIME_TEST.md`.

- **Visual hitbox modes 4, 5, 6 (Standard/Advanced/Oriented): PASS** in real in-game ET:Legacy client + Omni-Bot testbot for standing, crouching, prone, leaning left and leaning right (15 screenshots `evidence/hitbox-mode{4,5,6}-{stand,crouch,prone,leanleft,leanright}.png`).
- **Head/body hit registration: PASS** (real client shots with `g_hitmodeDebug` trace output): mode 4 `HEAD` + `TORSO`; mode 5 `HEAD`, `TORSO_LEFT`, `ARM_LEFT`, `HAND_LEFT`; mode 6 `HEAD`, `TORSO`, `ARM_LEFT`, `HAND_RIGHT`, `LEG_LEFT`, `LEG_RIGHT`; crouch hit `ARM_LEFT` (mode 5), prone hit `TORSO_LEFT` (mode 5). Yellow hit-volume flash screenshots captured.
- **Antilag synchronization: PASS (client on/opt-out)** - `snap.lerp` rewind with nonzero delta while active; `cg_delag 0` produced `trx.time == level.time` delta 0 and no rewind, still hitting; restoring `cg_delag 1` restored rewind. Server `g_antilag 0` live toggle not possible (synced read-only); source/unit guards cover server gate.
- **Moving target hit registration: NOT TESTED** (visual tested; hit shot missed world; no PASS claimed). **Lean hit registration: NOT TESTED** (visual lean overlays PASS; hit attempt not completed). One subtlety: testbot occasionally wandered/suicided due Omni-Bot goal changes and round timer expired during the session; evidence is representative, not an exhaustive zone matrix.
- **Source/unit validation: PASS** - mirrored lean right-vector negation, Advanced `_torsoRightBox` zone, antilag opt-out/exact-frame guards; CTest 20/20 x64/x86/Debug including `parazit_bleeding_rules`, `parazit_stability_rules`; `tests/stability_audit_test.py` 33 guards.
- No weapon damage or balance changes were made.
