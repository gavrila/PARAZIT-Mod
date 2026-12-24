# Security / PRZAC audit summary - PARAZIT-Mod 3.4.0 RC

Date: 2026-12-24

## Verified / preserved

- SQLite schema creation/migration transactions and backup verification (`quick_check=ok`, `user_version=2`); verified backup snapshot + rotation + restore drill PASS in isolated test DB.
- Private backup directory ACL handling retained; backup files excluded from release packages.
- PRZAC log retention validated: old timestamped lines pruned, recent and unparseable lines retained; `przac_logRetentionDays` default 30.
- Private CSV report export limited to authenticated reviewer (level > 0 + `reportReview` privilege); level-0 live request denied (`Report review permission required for export.`); exported CSV uses sanitized fields with CSV escaping; file written under server mod `przac/reports/`, not sent to clients.
- Client-command flood fix (`src/cgame/cg_consolecmds.cpp`) queues admin/report client commands until the 1 s reliable quiet window, preventing silent drops under ET:Legacy `sv_floodProtect 1` while PRZAC scans are active; verified live export with default `sv_floodProtect 1`.
- Release package verification: no production databases, credentials, server-private configs, runtime logs/screenshots or removed redesign files in PK3; ZIP includes only blank `server-private.cfg` template; 3.2.6 UI exact; private files excluded.
- No production server, unrelated process or 3.2.6 Stable installation was modified.

## Limits / remaining

- PRZAC screenshot/evidence retention beyond log retention, fault-injection invalid DB indexes, wire packet loss/reorder injection and malicious client fuzz testing were NOT TESTED in this session.
- 3.4.0 is a local release candidate; no push, remote tag or publication. Security sign-off for production publication remains with maintainer after remaining blockers.
