# Server stability audit - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Source: `parazit-3.4.0-development` at `6f96b9e`

## Implemented and source-validated fixes

- Entity budget/reclaim: expired event entity reclaim, `G_AvailableEntitySlots`/`G_ReserveEntitySlots`/`G_TryTempEntity`, guarded flame chunks, impacts, MG42/M97/rail trails.
- Queued disconnect delivery (`parazit_dropack` opt-in) with ACK token, fallback timeout and ClientBegin quarantine.
- Max-Lives GUID storage (41 bytes) and NAT-safe GUID-only enforcement.
- Campaign parser/buffer/index guards, bounded campaign map XP history/chunks/cvars, mover duration guards.
- Strict client index bounds (`< MAX_CLIENTS`) in stats/intermission/crosshair paths.
- Atomic SQLite schema/migrations/profile writes with rollback; quick_check preserved.
- Omni-Bot lifecycle hardening (see `OMNIBOT_STABILITY_REPORT.md`).
- 64-slot `tinfo` reliable command overflow fixed with bounded legacy prefix + `tinfo2` chunks (`parazit_tinfo=1`), Omni-Bot HUD broadcast skipped.

Full finding table: `stability-performance-audit.md`. Source guards: `tests/stability_audit_test.py` (33 PASS), `tests/omnibot_stability_test.py` (6 PASS), `tests/hotpath_regression_test.py` (5 PASS), `parazit_tinfo_rules` CTest PASS.

## Runtime validation performed

| Scenario | Result | Evidence |
| --- | --- | --- |
| ET:Legacy dedicated server startup/shutdown | PASS | `RUNTIME_VALIDATION.md`, `evidence/server-etlegacy-*.log` |
| Multi-stage Omni-Bot population (8..64 bots) | See `OMNIBOT_STRESS_TEST.md` | `evidence/omnibot_stress_*`, per-stage console outputs |
| `map_restart` under bot load | PASS in stages 8, 16, 32 (and continuing) | `evidence/omnibot_stress_run.log`; bots/clients present after restart |
| Map changes (`radar`/`oasis`/`goldrush`) under load | PASS | stage 16/32 events; client remained connected |
| Repeat client `vid_restart` under 32-bot load | PASS (client alive/connected, cgame reloaded) | `evidence/vidrestart-under-load*.png`, client/server logs |
| ET 2.60b dedicated server startup + `map_restart` | PASS | `ET260B_COMPATIBILITY.md`, `evidence/server-et260-*.log` |
| SQLite integrity/persistence | PASS (`user_version=2`, `quick_check=ok`, 32 bot users persisted, existing RuntimeClient/ET260Client users) | `evidence/sqlite_runtime_check.json` |
| Reliable command overflow (`length exceeds 1022`) | 0 occurrences after tinfo2 fix in stress logs | `evidence/omnibot_stress_run.log`, server log scan |
| Invalid client/entity indexes, memory leak growth detection | Covered by unit/source guards; no dedicated fault-injection runtime test | NOT TESTED runtime |
| Nextmap/campaign transitions | NOT TESTED runtime | Nextmap builtin is client command; campaign run not performed; see `RUNTIME_VALIDATION.md` |

## Known limits

- Full 64-player human gameplay and long-duration memory growth profiling remain NOT TESTED.
- Runtime crash recovery/backup restore drill was NOT performed.
- Platform builds outside Windows MSVC x86/x64 are BLOCKED locally (see `PLATFORM_BUILD_MATRIX.md`).
