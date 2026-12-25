# PARAZIT-Mod 3.5.0 – 4.0.0 implementation report

Date: 2026-12-25
Branch: `parazit-3.4.0-development` (local only)
Verdict: **4.0.0 LOCAL INTEGRATION RELEASE CANDIDATE - NOT STABLE**

## Implemented source

- 3.5.0: Advanced hitmarker scaling/headshot label, spectator info overlay, dynamic weather broadcast/client atmospheric effect, configurable assist XP, killstreak rewards, squad bonus, LMS survivor event/reward, destructible prop enable/repair, smart balance min-players/ELO weighting, rotation rating weight, map rating system, performance RSS/CPU/frame instrumentation and config validation.
- 3.6.0: SQLite schema v3 (`map_ratings`, `season_stats`, `player_elo`, `clan_stats`, `challenge_claims`), seasons/leaderboards, ELO/ranked, clans, weapon mastery, career/profile summary, idempotent daily/weekly reward claims, atomic migration preserving existing players.
- 3.7.0: native asynchronous Discord webhook queue + companion Discord channel service; Live Web Admin (stdlib HTTP, RCON, SQLite read models, RBAC, sessions, CSRF, XSS/SQLi guards, rate limits, backup/restore, audit); watchdog/health/rotation; structured event/audit/perf JSONL logs; WebAdmin RCON helper commands.
- 4.0.0: version 4.0.0 metadata, regenerated configs/references/history, companion services included in local release package, original 3.2.6 UI untouched.

## Automated validation performed

- CTest: 25/25 PASS on Windows x64 Release, x86 Release and x64 Debug (roadmap rules incl. event masks 0..127/Unicode/forum payload, database migration, native Discord mock/queue/rate/retry/actual Retry-After elapsed time/cancellation/concurrent reconfiguration, NCS 1021/1022/1023 boundaries, help rules, custom command rules).
- Discord native audit fixes (FIX-001..005): synchronized configuration snapshots, absolute backoff deadline, fixed WinHTTP header conversion, WinHTTP/libcurl active request cancellation with joined stop, checked libcurl init/header allocation, UTF-8-safe escaping/truncation, plus added Linux ThreadSanitizer CI step (not run locally on Windows). See `DISCORD_NETWORK_AUDIT.md`.
- Python unittest discovery: 70 tests, 69 pass, 1 known Windows error (`crash_supervisor_test.py`: `systemd-analyze` missing); `roadmap_services_test.py` all 14 tests PASS; `configuration_release_test.py` 5/5 PASS.
- Generators: 453 server CVARs (401 configurable; server.cfg 32, parazit.cfg 424, server-private.cfg 10); 534 client registrations (499 names), 87 PRZAC rules; 1564 history records through 4.0.0; configuration release tests PASS.
- Runtime smoke (isolated ET:Legacy, x86): 4.0.0 server boot on radar, legacy DB upgraded to user_version 3 and `PRAGMA quick_check=ok`, `parazit_configcheck` OK, `parazit_perf` output (bots parsing), match_start event log, destructibles init, WebAdmin mute/unmute via RCON, verified backup snapshot; test process stopped.
- Native Discord local mock endpoint test: HTTP 429 with `Retry-After` followed by HTTP 204 success, bounded queue 128 pending, rate-limit spacing, status-0 transport retry; payload validated; no external network call.
- **Authorized live Discord validation (Windows native WinHTTP, real forum-channel webhook)**: all 7 event types delivered; 10 total messages all HTTP 204 attempts=1; prefix `[PARAZIT 4.0.0 TEST]`; `allowed_mentions.parse=[]`; initial HTTP 400/220001 identified missing forum `thread_name` support, fixed with `g_parazitDiscordThreadName`/`g_parazitDiscordPrefix` and retested; duplicate prevention via `"nativeDiscord":true` skip contract; private runtime removed; detail in `DISCORD_LIVE_VALIDATION.md`.
- **Real-client 4.0.0 runtime validation** (`RUNTIME_VALIDATION.md`): LAST STAND direct in-game notification, rain/snow weather and live weather CVAR switches, destructible init (4 objects), map rating/audit (`maprate` alias), season/ELO/clan/mastery/career commands with matching SQLite v3 rows, full `radar->oasis->goldrush->radar` campaign rotation in gametype 4. Two-real-client human-vs-human follow-up validated daily/weekly reward claims (+10/+25 XP), idempotent repeat rejection and persisted `challenge_claims`/audit rows. Targeted checks not run are listed below.
- **Progressive Omni-Bot stress 4.0.0**: 8/16/32/48/60/63+real-client PASS (35 s stages; `map_restart` under 32 bots; 180 s final 63+1). Exact target populations observed, zero bad/overflow lines, one 883 ms map_restart hitch; final `clients=64 humans=1 bots=63`, server avg FPS 20.1/svs 20, RSS 124.9-157.8 MB, max server CPU 37.4%; `vid_restart`, client reconnect, backup snapshot `quick_check=ok`.
- WebAdmin local tests: login/logout session, CSRF rejection, RBAC, kick/mute RCON commands, ban/unban SQLite writes, safe config filtering/set validation, backup + restore verification with pre-restore safety backup, path traversal rejection, XSS escaping, SQLi input rejection, secret redaction, login rate limiting.
- Watchdog tests: crash restart with exponential backoff, max-restarts rate limit, health failure recovery, log/backup rotation.
- GitHub Actions PR #29 CI at code commit `bbfe398`: PASS for Windows x86/x64, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel/Apple Silicon universal + glibc load checks, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, quick Linux, unified multiplatform package, and Sphinx docs; run https://github.com/gavrila/PARAZIT-Mod/actions/runs/51779794985. Builds/loads only; runtime validation on non-Windows remains NOT TESTED.

## NOT TESTED / limited

- Full visual validation of hitmarker scaling/headshot label/spectator overlay; LMS announcement/reward in a real LMS match; actual destructible prop destruction; objective-capture-driven campaign playthrough.
- Moving-target/lean-hit registration timing; server `g_antilag` is `CVAR_ROM` (pre-start config, not live-toggle); full client FPS/frame-time, server per-frame profiler, loopback network byte-rate, snapshot sizes and heap leak profiling.
- Linux/macOS native libcurl Discord transport runtime (source/build defs only), Python companion real Discord delivery, production Web Admin deployment/TLS/soak.
- Backend restore specifically in the 4.0.0 runtime (automated tests and 3.4.0 runtime restore PASS); PRZAC evidence retention/fuzzing.
- Cross-platform runtime validation beyond CI build/load checks; ET 2.60b capability-less in-game spawn variant; real 3.2.6 client interop (explicit version guard); final Stable approval/publication.
