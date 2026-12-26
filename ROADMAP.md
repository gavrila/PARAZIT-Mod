# PARAZIT-Mod Roadmap

Updated: 2026-12-24
Branch: `parazit-3.4.0-development` (local only; no push/publish without explicit approval)
Current status: **4.0.0 STABLE RELEASED** (project-owner authorized 2026-12-26; remaining external/manual items WAIVED BY PROJECT OWNER / NOT TESTED)

## Phase 1 — 3.4.0 stability audit and final blocker resolution (DONE for local candidate)

- [x] Server stability audit, NCS/RPCS/XCS/tinfo2/reliable guards, hitbox/antilag guards, Omni-Bot hardening, SQLite transactions/indexes, hot-path optimizations.
- [x] Original 3.2.6 Stable menus/assets restored exactly; exhaustive menu navigation/resolution testing WAIVED BY PROJECT OWNER; basic UI loading smoke PASS; unchanged in 4.0.0 (UI hash test PASS).
- [x] 1199 ms hitch investigated: synchronous `map_restart`/world load; zero steady gameplay hitches; stress validity preserved.
- [x] Full capacity accepted: 63 Omni-Bot bots + 1 real client (64th pure server-only bot refused by engine `No free slots!`).
- [x] Hitbox modes 4/5/6 visual overlays/stances + standing head/torso and crouch/prone hit registration + antilag client on/off validated; moving-target/lean-hit registration NOT TESTED.
- [x] Capability-less fallback harness validated for ET:Legacy (63+1, vid_restart/map_restart/reconnect, 0 overflow) and ET 2.60b (connect/join/limbo + 8 bots + map_restart); ET 2.60b capability-less spawn variant NOT TESTED; real 3.2.6 client FAIL by explicit Version Mismatch guard.
- [x] Campaign/transitions, XP/Profile persistence, DB backup/rotation/restore, PRZAC retention, CSV export, permission checks, restart persistence validated; cgame flood-queue fix added and revalidated.
- [x] Real 3.2.6 vs 3.4.0 server performance comparison at 16/32/48/63 bots (60 s each); client FPS/frame-time/network/snapshot/bot-internal/leak profiling NOT TESTED.
- [x] Final Windows x64/x86 Release + x64 Debug builds, CTest 20/20 all three (3.4.0), Python validation, final 3.4.0 package + local RC tag `v3.4.0-rc1`.
- [ ] Remaining before public Stable: cross-platform builds/CI (Linux x86/x64/ARM64, macOS Intel/ARM64, Android, WASM), Linux crash supervisor on Linux, full client/frame/network/heap profiling, moving-target/lean-hit hitbox validation, full campaign multi-map cycle, capability-less ET260 spawn recheck, in-game validation of new 3.5-3.7 optional features, maintainer approval.

## Phase 2 — 3.5.0 gameplay & performance (IMPLEMENTED LOCALLY / AUTOMATED TESTS PASS / IN-GAME FULL VALIDATION NOT TESTED)

- [x] Advanced Hitmarker (`cg_hitmarkerSize`, `cg_hitmarkerThickness`) and headshot indicator label (`cg_parazitHeadshotLabel`); hitmarker/headshot sound preserved.
- [x] Assist System configurable XP (`g_parazitAssistXP`) with legacy 1/2 default.
- [x] Killstreak configurable rewards (`g_parazitKillstreakXP`, `g_parazitKillstreakEvery`).
- [x] Squad Bonus System (`g_parazitSquadBonus`, `g_parazitSquadRadius`, `g_parazitSquadXP`).
- [x] Dynamic Weather on compatible maps (`g_parazitWeather`, server command `parazitWeather`, existing atmospheric rain/snow).
- [x] Last Man Standing events (`g_parazitLMSAnnounce`, `g_parazitLMSRewardXP`).
- [x] Destructible Objects on compatible maps (`g_parazitDestructibles`, enables/repairs map props; runtime radar smoke logged 4 enabled objects).
- [x] Advanced Spectator overlay (`cg_parazitSpectatorInfo`); existing follow/multiview retained.
- [x] Smart Team Balance (`g_parazitBalanceMinPlayers`, `g_parazitBalanceUseElo` plus existing balance settings).
- [x] Automatic Map Rotation extended with map ratings (`g_parazitRotationUseRating`, existing rotation/mapvote retained).
- [x] Map Rating System (`g_parazitMapRating`, SQLite `map_ratings`, commands `rate`/`maprating`).
- [x] CPU/RAM/frame instrumentation (`g_parazitPerfStats`, `perf`/`parazit_perf`, `parazit_sysinfo.cpp`, JSONL samples); no false leak-free claim (heap profiler NOT TESTED).
- [x] Up to 64 slots where supported: validation accepts `sv_maxclients` 1-64; engine remains authoritative (accepted 63+1 capacity documented).
- [x] Each feature individually CVAR-configurable and disabled by default; classic behaviour preserved when off.

## Phase 3 — 3.6.0 competitive & progression (IMPLEMENTED LOCALLY / AUTOMATED TESTS PASS / IN-GAME CLIENT COMMANDS NOT TESTED LIVE)

- [x] Season system/configurable duration (`g_parazitSeasonDays`) and privacy-aware seasonal leaderboards (`season`, `seasonlb`).
- [x] Achievement system preserved/extended backend (`player_achievements`, existing `g_parazitAch*`).
- [x] Weapon Mastery and individual weapon progression (`mastery` command, mastery tiers derived from per-weapon stats).
- [x] Personal Records and Match History preserved and exposed in `career`.
- [x] ELO/ranked/unranked (`g_parazitRanked`, `g_parazitEloK`, `player_elo`, `elo`, `ranked`, rank tiers).
- [x] Clan Statistics (`g_parazitClans`, leading tag extraction, `clan [tag]`).
- [x] Advanced Player Statistics (`career` aggregates totals, records, assists, achievements, prestige, daily/weekly, ELO, season).
- [x] Persistent progression preserved; additive SQLite schema version 3 migration verified on legacy v2 DB (including real runtime DB copy).
- [x] Daily/Weekly Challenges reward claims (`g_parazitDailyReward`, `g_parazitWeeklyReward`, `claim daily|weekly`, idempotent per period).
- [x] Rank/Profile backend improvements; existing Profile 2.0 tables/commands preserved.
- [x] SQLite migrations atomic with rollback on failure; integrity `quick_check` tested before/after migration.
- [x] XP farming/statistics abuse protection: existing pair/daily/cooldown limits, bot exclusion, authenticated-only persistent writes preserved.
- [x] Separate bot/player competitive stats: persistent/seasonal/ELO/clan writes require authenticated humans; bots excluded.
- [x] Existing player data preserved in unit tests and runtime migration smoke.

## Phase 4 — 3.7.0 server management & online services (IMPLEMENTED LOCALLY / TESTS & SERVER SMOKE PASS / NO PRODUCTION DEPLOYMENT OR EXTERNAL DISCORD CALLS)

- [x] Native asynchronous Discord webhook queue in game module (`parazit_discord.cpp`): event bitmask, bounded queue, URL allowlist, mention suppression, rate limit, retry/backoff, `Retry-After`; native WinHTTP loopback mock test PASS.
- [x] Private webhook credential handling in `server-private.cfg` / `PRIVATE_CVARS`; never logged or exposed; public template blank.
- [x] Python Discord companion with channel routing, JSONL event tailer, duplicate local HTTP mock endpoint test PASS.
- [x] Live Web Admin stdlib server (`services/parazit_services/webadmin.py`): dashboard, players/profiles/stats/history/bans/audit/leaderboards, perf/CPU/RAM/uptime/map/bot count from existing `parazit_perf`, config validation/safe set, rotation/CVAR view, kick/mute/unmute/team/say, ban/unban, map/restart, console via RCON, backup/restore controls, RBAC, sessions, CSRF, XSS escaping, SQLi-safe parameterized SQL, rate limit, charts, no plaintext credential exposure; tests PASS.
- [x] Game-side WebAdmin RCON helper console commands (`parazit_perf`, `parazit_configcheck`, `parazit_web_kick`, `parazit_web_mute`, `parazit_web_unmute`, `parazit_web_team`, `parazit_web_say`) validated in isolated ET:Legacy server smoke.
- [x] Advanced PRZAC/configurable rules preserved; shared config validation command/script added; structured event/audit/perf logs added.
- [x] Crash recovery/watchdog and backup rotation (`watchdog.py`, existing Linux systemd/crash docs) tested with fake process/health scenarios.
- [x] Structured logging/audit logs: `parazit-events.jsonl`, `parazit-audit.jsonl`, `parazit-perf.jsonl`, `webadmin-audit.jsonl`, SQLite `admin_audit_log`.
- [ ] Production deployment, real external Discord calls, production matrix/soak, malicious client fuzz and PRZAC screenshot/evidence retention: NOT TESTED / out of scope for local candidate.

## Phase 5 - 4.0.0 Major Stable (RELEASED)

- [x] Integrated 3.5.0–3.7.0 code, version metadata 4.0.0, generated configs/CVAR references/history.
- [x] Windows x64 Release, x86 Release, x64 Debug builds PASS; CTest 23/23 all three; Python discovery passes except known Windows `crash_supervisor_test` (`systemd-analyze` missing).
- [x] Original 3.2.6 UI unchanged (UI hash test PASS).
- [x] Clean local 4.0.0 RC package built with checksums; local only; not pushed/published.
- [ ] Mandatory before Stable: all remaining 3.4.0 blockers, cross-platform CI/builds, full camera/weapon/animation/network runtime matrix on real clients, full in-game validation of new optional features, upgrade/rollback full matrix, maintainer authorization. 4.0.0 is **NOT declared Stable**.

No future-phase feature is falsely claimed as Stable, fully runtime-tested on real clients, or published.
