# Roadmap features 3.5.0 – 4.0.0 (local integration)

Status: **implemented in local source and automated tests; 4.0.0 NOT declared Stable.** Runtime validation now includes isolated real-client checks for the hitmarker size/thickness/headshot label, spectator overlay, weather particles, destructible prop weapon-fire destruction, objective-driven campaign loop, moving/lean hit registration and ET 2.60b capability-less spawn; see `PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md` and `build/runtime-*` local evidence. Non-Windows gameplay runtime, external Python Discord webhook delivery, production Web Admin soak and packet-fault injection remain NOT TESTED.

## 3.5.0 Gameplay and performance

All features remain disabled by default unless noted; classic behaviour is preserved when the setting is 0.

| Feature | Implementation | Controls / commands |
| --- | --- | --- |
| Advanced Hitmarker | `cg_draw.cpp` size/thickness scaling; palette/elimination from 3.4.0 | `cg_hitmarkerSize`, `cg_hitmarkerThickness`, `cg_hitmarkerPalette`, `cg_hitmarkerElimination`, `cg_hitmarkerEliminationSound` |
| Headshot indicators | Existing hitmarker head shape/sound + optional text label | `cg_hitmarker`, `cg_parazitHeadshotSound`, `cg_parazitHeadshotLabel` |
| Assist system | Damage-based assist tracking; fixed XP override | `g_killAssistances`, `g_parazitAssistXP` (0 legacy +1/+2, 1-50 fixed), `g_parazitNotifyAssist` |
| Killstreak rewards | Bonus Battle Sense XP at configured streak interval with notification | `g_parazitKillstreakEvery`, `g_parazitKillstreakXP` |
| Squad bonus | Living teammates within radius receive XP on enemy kill | `g_parazitSquadBonus`, `g_parazitSquadRadius`, `g_parazitSquadXP` |
| Dynamic weather | Server broadcasts `parazitWeather`; client reuses existing atmospheric rain/snow particles/tracemap | `g_parazitWeather` (0 off, 1 rain, 2 snow) |
| Last Man Standing events | Survivor announcement and optional XP in `GT_WOLF_LMS` | `g_parazitLMSAnnounce`, `g_parazitLMSRewardXP` |
| Destructible objects | Enables/repairs health and damage on compatible `props_*`/`prop_*` map objects | `g_parazitDestructibles` |
| Advanced spectator | Followed-player name/team/HP overlay using existing clientinfo/snapshot only | `cg_parazitSpectatorInfo`; existing `/follownext`, `/followprev`, multiview |
| Smart team balance | Minimum human count gate and optional ELO-weighted warmup skill balance | `g_parazitBalanceMinPlayers`, `g_parazitBalanceUseElo` (+ existing balance settings) |
| Automatic map rotation | Existing population/weight/hours rotation extended with map rating weight | `g_parazitRotationUseRating` (+ existing rotation settings) |
| Map rating | Per-user 1-5 map ratings in SQLite; average/top list; optional rotation weighting | `maprate <1-5> [map]` (console/bind alias; `rate` collides with the ET client network cvar), `maprating [map]`, `g_parazitMapRating` |
| Performance/leak instrumentation | Process RSS/CPU sampling, periodic JSONL samples, RCON/console report | `g_parazitPerfStats`, `perf`, `parazit_perf` |
| Slot capacity | Config validation accepts `sv_maxclients` up to 64; engine remains authoritative (accepted 63 Omni-Bot + 1 client from 3.4.0 validation) | `sv_maxclients` 1-64 |

## 3.6.0 Competitive and progression

Additive SQLite schema version 3 (existing users, stats, profiles, achievements, match history, bans and reports remain intact; migration and `quick_check` covered by tests).

| Feature | Implementation | Controls / commands |
| --- | --- | --- |
| Seasons / seasonal leaderboard | `season_stats` table, deterministic season ID from epoch/days, privacy-aware leaderboard | `g_parazitSeasonDays` (1-3650), `season`, `seasonlb` |
| Achievements | Existing unlock/storage extended and preserved | `g_parazitAch*` |
| Weapon mastery | Per-weapon stats mapped to 0-7 mastery tiers/titles | `mastery` |
| Personal records / match history | Existing record/history tables exposed in career summary | `career` |
| ELO / ranked | `player_elo` table, K-factor update for authenticated humans on completed matches, rank tiers | `g_parazitRanked`, `g_parazitEloK` (1-128), `elo`, `ranked` |
| Clan statistics | Leading `[TAG]`/`{TAG}`/`(TAG)` extraction with stats per match | `g_parazitClans`, `clan [tag]` |
| Advanced player statistics | `career` combines totals, records, assists, achievements, prestige, daily/weekly, ELO and season | `g_parazitPersistentStats` (existing opt-in) |
| Daily/weekly challenges | Existing daily/weekly progress plus one-time periodic reward claims; progress counts authenticated human opponent kills only (bots excluded) | `g_parazitDailyReward`, `g_parazitWeeklyReward`, `claim daily|weekly` |
| XP abuse protection | Existing per-victim daily/cooldown pair limits, bot exclusion, authenticated-only persistent writes; schema operations parameterized | Existing progression guards |
| Separate bot/player stats | Persistent/competitive writes require authenticated human sessions; bots are excluded | n/a |

## 3.7.0 Server management and online services

See [SERVER_MANAGEMENT.md](SERVER_MANAGEMENT.md) for full details and environment variables.

- Interactive Discord webhook delivery: kill/join/leave/match start/end/chat/audit bits, channel routing in companion service, bounded queue, URL allowlist, mention suppression, rate limit, retries/backoff, `Retry-After`, private URL storage.
- Live Web Admin: dashboard, players/profiles/flags/stats/history/leaderboards, performance/RAM/CPU/bot count from existing `parazit_perf`, rotation/configuration validation and safe set, kick/mute/unmute/team/say, ban/unban, map/restart, console commands via RCON, backup/restore, RBAC, sessions, CSRF, XSS escaping, SQLi-safe parameterized access, rate limiting, audit log, charts.
- PRZAC/config validation: shared range/private-template validation commands; existing PRZAC scanning/rules/retention preserved.
- Crash recovery/backup rotation/health monitoring: Python watchdog + existing systemd unit; structured JSONL logs.
- Event/audit structured logging: `parazit-events.jsonl`, `parazit-audit.jsonl`, `parazit-perf.jsonl`, `webadmin-audit.jsonl`.

## 4.0.0 Integration

- Version metadata, config templates, generated references and documentation advanced to 4.0.0.
- Original 3.2.6 `pak/ui` assets and `ui_main.cpp` remain byte-for-byte untouched (verified by `ui_redesign_test.py`).
- Windows x64/x86 Release and x64 Debug builds pass; CTest 23/23 on all three; Python discovery includes new service/C++/database tests.
- 4.0.0 package built locally as a release candidate/integration build only. **Not Stable:** remaining 3.4.0 blockers (cross-platform CI/builds, full client/frame/network/heap profiling, moving/lean hitbox registration, full campaign cycle, ET 2.60b capability-less spawn variant, maintainer approval/push) and in-game client validation of new optional features remain NOT TESTED/BLOCKED.
