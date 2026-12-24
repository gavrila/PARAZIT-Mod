# Hitbox validation report - PARAZIT-Mod 3.4.0

See `HITBOX_RUNTIME_TEST.md` for the full status.

- **In-game visual/runtime validation (modes 4, 5, 6): NOT TESTED / BLOCKED** (no reliable automated bone-level targeting/instrumentation in this environment; no PASS claimed).
- **Source/unit validation: PASS** - mirrored lean right-vector negation confirmed for modes 4-6; Advanced mode 5 `_torsoRightBox` fixed to `ZONE_TORSO_RIGHT`; antilag opt-out/default/exact-frame guards present; CTest 20/20 x64/x86 including `parazit_bleeding_rules` and `parazit_stability_rules`; `stability_audit_test.py` 33 guards pass.
- General live combat occurred during Omni-Bot stress (multiple weapons and hit detections logged) but is not treated as mode-specific visual evidence.
- No weapon damage or balance changes were made.
