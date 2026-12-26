# PARAZIT-Mod development progress

Updated: 2026-12-24
Current version: **4.0.0 Stable released**
Current task: Roadmap phases 3.5.0, 3.6.0, 3.7.0 and 4.0.0 integration implemented, built, tested, packaged locally.
Branch: `parazit-3.4.0-development` (local only; no push/publish).

## Completed in this session

### 3.4.0 final RC (preserved)
- 1199 ms hitch investigated (synchronous map_restart/world load; zero steady gameplay hitches).
- Hitbox visual/stances/hit traces/antilag; capability-less ET:Legacy/ET 2.60b fallback; campaign transition; DB/PRZAC backup/restore/retention/CSV; cgame command flood queue fix; real 3.2.6-vs-3.4.0 server comparison; final 3.4.0 package and local tag `v3.4.0-rc1`.

### 3.5.0 gameplay & performance (new code)
- `src/game/parazit_roadmap_rules.h`, `src/game/parazit_roadmap.cpp/.h`, `src/game/parazit_sysinfo.cpp/.h`: hitmarker scaling/headshot label, configurable assist XP, killstreak rewards, squad bonus, dynamic weather broadcast, LMS events, destructible prop enable/repair, spectator overlay, smart balance min players/ELO, rotation rating weight, map rating, perf report/sampling/config validation; new console/RCON commands.
- New server CVARs registered and shipped in generated `parazit.cfg`; new client CVARs in `cg_main.cpp` and client reference; all disabled by default.
- `src/cgame/cg_draw.cpp`, `cg_main.cpp`, `cg_local.h`, `cg_servercmds.cpp`, `cg_atmospheric.cpp`: hitmarker size/thickness/headshot label, spectator info overlay, `parazitWeather` handler reusing atmospheric rain/snow.

### 3.6.0 competitive & progression (new code + schema v3)
- SQLite schema version 3 additive tables: `map_ratings`, `season_stats`, `player_elo`, `clan_stats`, `challenge_claims`, indexes/triggers; atomic migration with existing data preserved.
- Database methods for map ratings, seasons, ELO updates/leaderboard, clan stats, idempotent challenge claims, structured admin audit, schema version.
- Server commands: `rate`, `maprating`, `season`, `seasonlb`, `elo`, `ranked`, `clan`, `mastery`, `career`, `claim daily|weekly`; match finish records season/ELO/clan for authenticated humans.
- Tests: `tests/parazit_roadmap_rules_test.cpp`, `tests/parazit_roadmap_db_test.cpp` (legacy v2 migration, privacy, ELO, seasons, clans, claims).

### 3.7.0 server management & online services (new code)
- Native Discord queue `src/game/parazit_discord.cpp/.h` + rules `parazit_discord_rules.h`: URL allowlist, private template credential, event bits, rate limit, retry/backoff/Retry-After, mention suppression; native WinHTTP loopback mock test PASS (`tests/parazit_discord_native_test.cpp`).
- JSONL structured event/audit/perf export; audit also stored in SQLite.
- WebAdmin server/console helper commands added in `g_svcmds.cpp`; validated in isolated ET:Legacy server smoke (`build/runtime-mandatory-400`).
- Python companion services in `services/parazit_services/`: `webadmin.py`, `discord.py`, `rcon.py`, `watchdog.py`, `config_validation.py`; stdlib only.
- Tests `tests/roadmap_services_test.py` cover RCON UDP, Discord retry/backoff/channel routing/loopback HTTP mock/event tailer, watchdog crash/health/rotation, WebAdmin auth/CSRF/RBAC/actions/ban/config/backup/restore/XSS/SQLi/rate limit/secret redaction.
- Docs `docs/SERVER_MANAGEMENT.md`, `docs/ROADMAP_FEATURES.md`.

### 4.0.0 integration
- `project/info.db` version 4.0.0; generators updated: 451 server CVARs (399 configurable, 52 read-only/state/development; `server.cfg=32`, `parazit.cfg=422`, `server-private.cfg=10`); 534 client registrations (499 names), 87 PRZAC rules; 1560 history records through 4.0.0.
- Builds: Windows x64 Release, x86 Release, x64 Debug PASS. CTest 23/23 all three. Python discovery: 65 tests, 64 pass, 1 known Windows error (`crash_supervisor_test.py`: missing `systemd-analyze`).
- Isolated ET:Legacy runtime smoke on 4.0.0 x86 modules: boot, legacy DB migration to user_version 3 + `quick_check=ok`, configcheck OK, perf report, weather/LMS/destructibles init, event/audit/backup files, WebAdmin mute/unmute commands; process stopped afterwards.
- Package rebuilt locally under `build/release-4.0.0-rc1` (including companion services); checksums recorded in `PARAZIT-4.0.0-Development-Reports/PACKAGE_CHECKSUMS.md`.

## Running / known state

- All isolated test server/client processes were stopped; no production server, 3.2.6 Stable installation or unrelated process touched.
- 4.0.0 Stable is the authorized release; remaining external/manual validation items are recorded as WAIVED BY PROJECT OWNER / NOT TESTED in `KNOWN_ISSUES.md` (not PASS). Original 3.2.6 Stable remains untouched.
- `TASK.txt` and `prz_logo.webp` remain untracked/untouched.
