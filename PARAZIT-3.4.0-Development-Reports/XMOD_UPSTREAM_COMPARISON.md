# Xmod upstream comparison - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Upstream reference: `jay1110/xmod` tag `dev-265`, commit `6331efe35b666c8d24bcd3e6452b21f3d7186e1b` (2026-12-21)
Local tree: `parazit-3.4.0-development`

## Method

The upstream `dev-265` tree was compared with the local tree. Only compatible stability/performance/accuracy fixes with verified local failure or clear safety value were ported; PARAZIT-specific features, protocol compatibility and permanent removals were preserved. No Xmod-only HUD editor/Studio/UI redesign/gameplay balance changes were merged.

## Ported / aligned

| Area | Upstream reference | Local result |
| --- | --- | --- |
| Mirrored lean hitboxes | Upstream commit `e75bd58` right vector negation | Retained in local modes 4-6 and guarded |
| Advanced mode 5 right torso | Upstream `ace2dda` `_torsoRightBox` `ZONE_TORSO_RIGHT` | Applied and guarded |
| Antilag opt-out/timing | Upstream-compatible `cg_delag`/`g_antilag`/exact-frame handling | Restored and tested |
| Entity/effect budget guards | Upstream-style reclaim/reserve behavior | Adapted locally; guarded |
| Campaign parser/mover safety | Upstream parser/duration guards | Applied; bounded local XP history retained |
| Bot disabled cleanup | Upstream `ClientConnect` reject carried bots + `omnibot_playing=0` | Applied plus additional local lifecycle/handle hardening |
| Reliable command/tinfo 64-slot behavior | Local stress finding (not a blind upstream port) | Bounded legacy prefix + `parazit_tinfo=1` `tinfo2` chunking |

## Local-only differences preserved

- PARAZIT native UI/theme, Profile 2.0 SQLite schema, PRZAC 2.0/server panels, CSV report export, Antirush, VPN blocker, MultiView, parazit-specific commands/CVARs and permanent remocations remain.
- NCS/XCS acknowledgement transport and `parazit_tinfo`/`parazit_dropack` capabilities are opt-in so legacy clients keep legacy behavior.
- 3.4.0 candidate remains unpublished with no push to main; 3.2.6 Stable baseline untouched.

Full technical comparison: `stability-performance-audit.md`.
