# PARAZIT-Mod Roadmap

Updated: 2026-12-24
Branch: `parazit-3.4.0-development` (local only; no push/publish without explicit approval)
Current status: **3.4.0 RELEASE CANDIDATE — NOT READY FOR PUBLIC STABLE PUBLICATION**

## Phase 1 — 3.4.0 stability audit and final blocker resolution (DONE for local candidate)

- [x] Server stability audit, NCS/RPCS/XCS/tinfo2/reliable guards, hitbox/antilag guards, Omni-Bot hardening, SQLite transactions/indexes, hot-path optimizations.
- [x] Original 3.2.6 Stable menus/assets restored exactly; exhaustive menu navigation/resolution testing WAIVED BY PROJECT OWNER; basic UI loading smoke PASS.
- [x] 1199 ms hitch investigated: synchronous `map_restart`/world load; zero steady gameplay hitches; stress validity preserved.
- [x] Full capacity accepted: 63 Omni-Bot bots + 1 real client (64th pure server-only bot refused by engine `No free slots!`).
- [x] Hitbox modes 4/5/6 visual overlays/stances + standing head/torso and crouch/prone hit registration + antilag client on/off validated; moving-target/lean-hit registration NOT TESTED.
- [x] Capability-less fallback harness validated for ET:Legacy (63+1, vid_restart/map_restart/reconnect, 0 overflow) and ET 2.60b (connect/join/limbo + 8 bots + map_restart); ET 2.60b capability-less spawn variant NOT TESTED; real 3.2.6 client FAIL by explicit Version Mismatch guard.
- [x] Campaign/transitions, XP/Profile persistence, DB backup/rotation/restore, PRZAC retention, CSV export, permission checks, restart persistence validated; cgame flood-queue fix added and revalidated.
- [x] Real 3.2.6 vs 3.4.0 server performance comparison at 16/32/48/63 bots (60 s each); client FPS/frame-time/network/snapshot/bot-internal/leak profiling NOT TESTED.
- [x] Final Windows x64/x86 Release + x64 Debug builds, CTest 20/20 all three, Python 51 tests/50 pass/1 known Windows error, final package 345 files + fresh SHA-256 + local RC tag.
- [ ] Remaining before public Stable: cross-platform builds/CI (Linux x86/x64/ARM64, macOS Intel/ARM64, Android, WASM), Linux crash supervisor, full client/frame/network profiling, moving-target/lean-hit hitbox validation, full campaign multi-map cycle, capability-less ET260 spawn recheck, maintainer approval.

## Phase 2 — 3.5.0 gameplay & performance (NOT IMPLEMENTED / NOT TESTED)

Planned: Advanced Hitmarker; Headshot indicators; Assist System with configurable XP; Killstreak System with configurable rewards; Squad Bonus System; Dynamic Weather on compatible maps; Last Man Standing events; Destructible Objects on compatible maps; Advanced Spectator System; Smart Team Balance; Automatic Map Rotation; Map Rating System; CPU/RAM/network/frame-time optimizations; memory leak detection; up to 64 occupied slots where supported. Each gameplay feature individually CVAR-configurable and classic behavior preserved when disabled. No 3.5.0 feature is implemented or marked complete in the current candidate.

## Phase 3 — 3.6.0 competitive & progression (NOT IMPLEMENTED / NOT TESTED)

Planned: Season System/configurable duration/seasonal leaderboards; Achievement System; Weapon Mastery and individual weapon progression; Personal Records; Match History; ELO/ranked/unranked; Clan Statistics; Advanced Player Statistics; persistent progression; Daily/Weekly Challenges improvements; Rank System/Profile backend improvements; SQLite migrations/rollback/integrity; XP farming/statistics abuse protection; separate bot/player competitive stats; preserve existing player data.

## Phase 4 — 3.7.0 server management & online services (NOT IMPLEMENTED / NOT TESTED)

Planned: Discord webhooks with notifications, channels, rate limiting/retry/backoff, secure credential handling, local mock endpoints; Live Web Admin (dashboard, players/profiles/flags/stats/history, perf/CPU/RAM/uptime/map, rotation/CVAR/config, kick/mute/ban/team management, bot count via existing commands only, live console/RCON, RBAC/auth/session/CSRF/XSS/SQLi/rate limiting, backup/restore controls, charts, no plaintext credential exposure, no production deployment/unauthorized Discord calls); Advanced PRZAC false-positive/configurable rules, crash recovery, automatic backup rotation, health monitoring/restart recovery, config validation, structured logging/audit logs.

## Phase 5 — 4.0.0 Major Stable (NOT STARTED)

Planned: integrate/stabilize 3.5-3.7; complete architecture/gameplay/compatibility/security/performance audit; obsolete/duplicate removal; CVAR validation; migrations/backward compatibility; original 3.2.6 UI verification; sync; camera verification (Kill Cam, Rifle Grenade, Mortar, Panzerfaust, Hand Grenade, Landmine?, Artillery, Objective); weapons/animations/Molotov/Panzerschreck/M1 Bazooka; XP/ranks/achievements/competitive stats/Profile/Daily-Weekly challenges; Discord/Web Admin/PRZAC/crash recovery/backups/security; clean install/upgrade from 3.2.6 & 3.4.0/rollback; full mandatory test matrix and packages/reports; only declare Stable when all mandatory tests pass for the exact commit and maintainer authorizes publication.

No future-phase feature is falsely claimed as implemented, built or tested.
