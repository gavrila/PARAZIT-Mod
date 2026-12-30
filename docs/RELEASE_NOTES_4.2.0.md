# PARAZIT-Mod 4.2.0 - Advanced Gameplay & Competitive Experience

Release notes. Final validation evidence is recorded in `TEST_REPORT_4.2.0.md`
at the repository root; unperformed checks are listed there as NOT TESTED or
BLOCKED and are never claimed as PASS.

## Highlights

- **Play of the Game** real client cinematic replay with orbit-to-shoulder
  camera, letterbox, player/class/weapon/reason card, progress bar and skip
  (recorded metadata applied to the current authorized snapshot, not a rendered
  video file).
- **Kill Cam 3.0** modes 1-3 with attacker and victim perspectives
  (`cg_parazitKillCamPerspective`, `parazit_killcam_view`), slow motion, skip,
  extended `xdeath` metadata and overload fallback.
- **Weapon Mastery** (six levels, configurable thresholds, anti-farm, SQLite
  persistence) and **Class Mastery** (five classes, affinity weighting,
  per-minute caps).
- **Prestige 2.0** cosmetic status/badge tiers and **Player Titles** earned-only
  catalog with protected-name rejection.
- **Daily Login Rewards** (UTC day, active-play requirement, streak, 7-day
  cosmetic cycle, duplicate/rollback protection).
- **Advanced Medic** `!medic` request routing, team-only private wounded/downed
  HUD indicators (`cg_parazitMedicIndicators`) and real revive/pack support
  statistics independent of FunnyBots.
- **Advanced Suppression** accessibility scale (25-150 pct) and smooth bounded
  curve; **Cinematic Spectator** objective-action prioritization, manual-follow
  pause, `!specauto`/`!cinematic` resume, team/tournament lock and optional
  client fade smoothing.
- **Match Timeline**, **Personal Match Report**, **Damage Direction Indicator**
  (4/8 directions, scale, fade) and **Server Performance Monitor**.
- **Advanced Scoreboard** graphical 5-page client UI (Standard, Combat,
  Accuracy, Teamwork, Progression) with tab strip, 10-field `parazitScoreExtra`,
  64-player-safe rendering, `scoreboardPage` and `!scoreboard [page]`.
- **Weapon Statistics HUD** server-authoritative overlay with X/Y percentage
  position, alignment, scale, opacity and HUD-editor snapping.
- **Live Web Statistics 2.0**: escaped 15-second HTML and JSON snapshots with
  server cards, live players, rankings, weapon/class mastery leaders, profiles,
  recent DB match reports, session history and performance data; public
  read-only `/stats` and `/stats.json` routes on `webadmin.py`.
- **Dynamic Battlefield**: rain/snow density and quality, fog/haze overlay,
  drifting smoke/haze, lightning, local 2D thunder/ambient sound and light
  transitions using existing ET facilities (client map-transition crash fixed).
- **Interactive HUD Editor** (8 elements, 5% grid, drag/drop, live preview,
  scale/opacity/alignment/visibility, reset element/all, ESC close) and
  **Advanced Crosshair Editor** (4 styles, 11 colors, sliders, toggles, preview,
  reset/close) with no aim assistance.
- **Mandatory Limbo Menu ESC fix** without changing Limbo/menu assets or
  globally intercepting ESC; **readable percentage labels** (`pct`) because ET
  Legacy sanitizes `%` in server-to-client text.
- SQLite **schema v4** additive tables and trigger, backward compatible with
  existing profiles/stats/ranks and 4.1.1 AI/FunnyBot/AIHuman systems.
- Sectioned `parazit.cfg` sections 90-93 with descriptions and four 4.2.0
  example blocks; regenerated references, README homepage, real ET Legacy
  2.86.2 screenshots under `docs/images/4.2.0/` with `SOURCES.md`, and a
  generated promotional banner.
- **Advanced Crash Protection** diagnostics and defensive hardening; the
  historical production signal 11/exit 139 root cause remains unconfirmed.

## Validation summary

- Local MSVC x64/x86 builds and CTest 41/41 PASS; Python suites, config/CVAR
  audits, AI knowledge, combat media and shell checks PASS.
- Real ET Legacy 2.86.2 local captures cover POTG, Kill Cam 3, Advanced
  Scoreboard pages, HUD/Crosshair editors, Advanced Medic indicators, Weapon
  Stats HUD, Dynamic Battlefield and the Limbo ESC sequence.
- Isolated Linux staging 4.2.0 (127.0.0.1:27962, module `4962ab5`):
  900 s continuous measurement (900.31 s, 179 valid 5 s samples), 30/30 Omni-bots, CPU avg 16.82 pct / median 15.59 pct / p95 26.98 pct / max 59.90 pct, RSS start 155,892 KB avg 166,399.6 KB peak 167,224 KB end 167,224 KB, loopback UDP 551,258 bytes (612.3 B/s, 2,272 packets, 2.5 pkt/s), 0 crashes/signal 11; transitions: map oasis, automatic intermission/campaign oasis->battery, map fueldump, goldrush, railgun, radar, normal map changes/intermission/campaign/restart/reconnect/
  startup/shutdown, DB compatibility, spectator permissions, replay/POTG logs,
  public web stats HTTP endpoints and real ET Legacy 2.86.2 session PASS.
- Baseline 4.1.1 staging (127.0.0.1:27961) under the same 30-bot 15-minute test:
  900 s continuous measurement (900.12 s, 179 valid 5 s samples), 30/30 Omni-bots, CPU avg 16.40 pct / median 15.99 pct / p95 24.58 pct / max 79.86 pct, RSS start 156,428 KB avg 170,275.0 KB peak 173,448 KB end 173,448 KB, loopback UDP 530,708 bytes (589.6 B/s, 2,126 packets, 2.4 pkt/s), 0 crashes; same map schedule (radar, oasis, fueldump, goldrush, railgun, radar).
- Exact-candidate GitHub Actions PR #35 matrix PASS (Windows MSVC x64/x86, Linux
  x86_64/i386/ARM64, Alpine musl, macOS Intel/Apple Silicon/Universal, Android
  arm64/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks,
  Sphinx docs, release package). Production `etserver.service` (PID 2337318,
  UDP 27960) and `parazit-ai.service` were never modified or restarted.

## Upgrade notes

- Database upgrade from schema v3 to v4 is additive; existing users, XP, ranks,
  statistics and titles are preserved. Back up `parazit.db` before upgrading.
- New gameplay features default off except `g_parazitCrashProtection "1"`.
  Review `parazit.cfg` sections 90-93 and select one of the four examples or
  enable only the desired features.
- `cg_parazitAdvancedScoreboard` defaults to 0 (preserved stock scoreboard);
  `cg_parazitWeaponStatsHUD` defaults to 0; client preferences are local CVARs
  and never forced by PRZAC.

## Honest limitations

- Play of the Game and Kill Cam replay use current authorized snapshot entities
  (no historical server snapshot/demo injection or server-rendered video).
- Web statistics are 15-second polling snapshots, not a WebSocket push feed.
- Dynamic Battlefield uses existing ET particle/audio/overlay facilities; engine global fog is not used after a real ET Legacy map-transition crash was traced to it and fixed with the bounded overlay + local 2D audio.
- Medic indicators are HUD/text overlays, not new 3D world icons.
- Historical `BeginIntermission` signal 11 / exit 139 root cause was not
  confirmed; diagnostics/guards and passing transition/load evidence are not a
  confirmed root-cause fix.
- Physical ET 2.60b runtime was not re-tested; ET Legacy 2.86.2 is the official
  reference client and compatibility code is preserved.
- `tests/crash_supervisor_test.py` is blocked on this Windows host (POSIX helper
  unavailable) and is not part of the release gate.