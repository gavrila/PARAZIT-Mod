# PARAZIT-Mod 3.5.0 – 4.0.0 implementation report

Date: 2026-12-24
Branch: `parazit-3.4.0-development` (local only)
Verdict: **4.0.0 LOCAL INTEGRATION RELEASE CANDIDATE — NOT STABLE**

## Implemented source

- 3.5.0: Advanced hitmarker scaling/headshot label, spectator info overlay, dynamic weather broadcast/client atmospheric effect, configurable assist XP, killstreak rewards, squad bonus, LMS survivor event/reward, destructible prop enable/repair, smart balance min-players/ELO weighting, rotation rating weight, map rating system, performance RSS/CPU/frame instrumentation and config validation.
- 3.6.0: SQLite schema v3 (`map_ratings`, `season_stats`, `player_elo`, `clan_stats`, `challenge_claims`), seasons/leaderboards, ELO/ranked, clans, weapon mastery, career/profile summary, idempotent daily/weekly reward claims, atomic migration preserving existing players.
- 3.7.0: native asynchronous Discord webhook queue + companion Discord channel service; Live Web Admin (stdlib HTTP, RCON, SQLite read models, RBAC, sessions, CSRF, XSS/SQLi guards, rate limits, backup/restore, audit); watchdog/health/rotation; structured event/audit/perf JSONL logs; WebAdmin RCON helper commands.
- 4.0.0: version 4.0.0 metadata, regenerated configs/references/history, companion services included in local release package, original 3.2.6 UI untouched.

## Automated validation performed

- CTest: 23/23 PASS on Windows x64 Release, x86 Release and x64 Debug (includes new roadmap rules, database migration, native Discord loopback test).
- Python unittest discovery: 65 tests, 64 pass, 1 known Windows error (`crash_supervisor_test.py`: `systemd-analyze` missing); new `roadmap_services_test.py` all 14 tests PASS.
- Generators: 451 server CVARs; 534 client registrations (499 names), 87 PRZAC rules; 1560 history records through 4.0.0; configuration release tests PASS.
- Runtime smoke (isolated ET:Legacy, x86): 4.0.0 server boot on radar, legacy DB upgraded to user_version 3 and `PRAGMA quick_check=ok`, `parazit_configcheck` OK, `parazit_perf` output (bots parsing), match_start event log, destructibles init, WebAdmin mute/unmute via RCON, verified backup snapshot; test process stopped.
- Native Discord local mock endpoint test: HTTP 429 with `Retry-After` followed by HTTP 204 success; payload validated; no external network call.
- WebAdmin local tests: login/logout session, CSRF rejection, RBAC, kick/mute RCON commands, ban/unban SQLite writes, safe config filtering/set validation, backup + restore verification with pre-restore safety backup, path traversal rejection, XSS escaping, SQLi input rejection, secret redaction, login rate limiting.
- Watchdog tests: crash restart with exponential backoff, max-restarts rate limit, health failure recovery, log/backup rotation.

## NOT TESTED / limited

- Full real-client gameplay validation of new optional 3.5.0 features (hitmarker scaling/headshot label, weather particles, spectator overlay, destructible props) across maps/resolutions.
- Live in-game player commands (`rate`, `maprating`, `season`, `seasonlb`, `elo`, `ranked`, `clan`, `mastery`, `career`, `claim`) through a real client session; database/rules logic is unit-tested and server hooks compiled/smoke-booted.
- Real external Discord webhook (deliberately not called); local mock endpoint validated.
- Production Web Admin deployment/TLS reverse proxy/long-running soak; local HTTP tests validated.
- Native Discord transport on non-Windows (returns unsupported; use Python companion service).
- All previously documented 3.4.0 blockers: cross-platform builds/CI, full client/frame/network/heap profiling, moving/lean hitbox registration, full campaign cycle, ET 2.60b capability-less spawn variant, maintainer approval/publication.
