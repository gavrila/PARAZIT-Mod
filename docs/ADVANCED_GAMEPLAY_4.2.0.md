# PARAZIT-Mod 4.2.0 - Advanced Gameplay & Competitive Experience

This guide documents the 4.2.0 server/client systems, configuration, commands,
compatibility and the exact scope of every implemented or partial feature.
Nothing in this document is a substitute for actual test evidence; see the
release test report and `development/4.2.0-status.md` for performed and
unperformed checks.

## Design principles

- All feature switches compile off or neutral by default so existing 2.x/3.x/4.x
  configurations, 4.1.1 AI/FunnyBot/AIHuman/Omni-Bot/PRZAC/Profile 2.0 behavior
  and production servers remain compatible.
- Rewards are cosmetic only: no pay-to-win, no gambling, no weapon stat changes,
  no aim assistance and no permanent power advantage.
- Progression values are server-authoritative, bounded and persisted additively
  in SQLite schema v4. Upgrading an existing database never rewrites existing
  rows or identities.
- Client features are local CVAR preferences unless a server flag explicitly
  enables server-authoritative data. PRZAC never forces player preferences.

## Feature scope and honest status

| Feature | Implemented in 4.2.0 | Explicit limitation / partial scope |
| --- | --- | --- |
| Play of the Game | Deterministic highlight scoring and bounded ring, server-recorded highlight origins/yaw/weapon/reason, intermission `parazitPotg` descriptor, full-screen client cinematic replay (orbit-to-shoulder camera, letterbox, player/class/weapon/reason card, progress bar, skip via `parazit_potg_skip`/ESC) | Replay uses recorded event metadata applied to the client's current authorized snapshot (ET protocol does not expose historical server snapshots/demo injection); it is a real cinematic client camera replay, not a server-recorded video file |
| Kill Cam 3.0 | `xdeath` carries mod/headshot/mode/distance/HP; client supports mode 1 inset attacker view, mode 2 extended inset with metadata and breathing zoom, mode 3 full-screen cinematic attacker view with focus zoom, letterbox, weapon/hit/distance/HP overlay, slow-motion progress, progress bar and `parazit_killcam_skip`/skip flag; overload fallback rules | Renders only from the authorized current snapshot/killer entity (safe protocol limits); no historical rewind or demo-seek injection |
| Weapon Mastery | Per-weapon kills/deaths/shots/hits/headshots/longshots/usage, weighted points, six levels, configurable thresholds, anti-farm, DB persistence, `!mastery` | Weapon skill/gameplay values are never changed |
| Class Mastery | All five classes, affinity weighting, per-minute caps, DB persistence, `!classmastery` | No new class abilities; tracks existing legitimate actions |
| Prestige 2.0 | Prestige state/text/badge tiers, max level clamp, `!prestige` display; claim continues through existing `parazit_profile_prestige` | Cosmetic badge/title only; does not reset or rewrite existing profile rows |
| Player Titles | Nine earned-only catalog titles, unlock/selection/clear via `!titles`, protected staff/system names rejected, bounded display sanitizer | No free-text custom titles |
| Daily Login Rewards | UTC day, min active-play requirement, streak, 7-day cosmetic cycle, duplicate/rollback/transaction guards, `!daily` | Cosmetic badge text only; no items, XP multiplier or paid currency |
| Advanced Crash Protection | Per-phase `[PARAZIT-CRASH]` BeginIntermission diagnostics (statistics, roadmap, state transition, intermission point, client move, scoreboard, binoc war, last kill, spree finalize, FunnyBot, competitive round end, map vote), maxclient bounds guards, null-client guards, sorted-client guard for binoc war | Historical production signal 11 / exit 139 not present in the available journal summary (no stack trace); forced intermission/map-transition stress is executed on staging and documented honestly |
| Network Optimization 2.0 | Reliable reply rate limit (20/s), non-essential effect budget, gated weather/battlefield broadcasts, server-side policy tests | ET engine snapshot rate/netcode is not modified; no packet compression or engine protocol changes |
| Advanced Suppression | Existing visual suppression retained; smooth bounded curve rules, accessibility scale 25-150% wired into rendering, no gameplay penalty, optional server status flag | No new suppression audio or aim/hit penalty was added |
| Advanced Medic | `!medic` request routing with 5-second cooldown, nearby same-team medic notification, severity/distance indicators, team/alive/visibility rules and anti-spam bounded range | Notification is private server text; no new 3D world icon renderer |
| Cinematic Spectator | Server-side auto-follow rotation among alive players at configurable interval, safe target selection, team/tournament lock rules, spectator toggle, private following notice | Does not force third-person or replace the player HUD; auto-follow rotates manual spectator targets while enabled |
| Match Timeline | Bounded ring (256 events), chronological ordering, event types for kills/multikills/revenge/streak/objectives/support/last-minute/finish/POTG, `!timeline` | In-memory per match; not persisted across map changes |
| Damage Direction Indicator | Existing client damage indicator extended with 4/8-direction option, scale 0.25-2.0, opacity and configurable fade | No directional hit sounds |
| Advanced Scoreboard | Graphical client scoreboard pages (`cg_parazitAdvancedScoreboard`) with tab strip, Standard/Combat/Accuracy/Teamwork/Progression columns, server-sent `parazitScoreExtra` stats (accuracy, headshots, objectives, revives, support, prestige), `scoreboardPage` command, plus server-side `!scoreboard` chat pages | Extended pages activate when the client opt-in cvar is enabled; standard page keeps the preserved stock layout |
| Weapon Statistics HUD | Server-authoritative weapon mastery HUD line sent to authenticated players; real client overlay with X/Y percent positioning, scale, opacity and background, integrated with HUD editor grid snapping | Requires authentication + persistent statistics; server cvar and client cvar both enabled |
| Personal Match Report | DB storage (latest 20 per user), round-end private report and `!report` fallback live summary | Fields limited to data available in ET session/DB; assists/revives/heals may be zero when not tracked |
| Server Performance Monitor | Bounded 120-sample ring, frame p95, CPU avg, RSS max, snapshot bytes, players/bots/entities, reliable queue, warning thresholds, KLog summary | Server log-based; no built-in web dashboard |
| Live Web Statistics 2.0 | Escaped `parazit-webstats.html` and `parazit-webstats.json` written every 15s with live map/state/scores/players, lifetime rankings and session match history; webadmin public read-only `/stats` (auto-refresh) and `/stats.json` routes, 2 MB cap, no-store and strict CSP | Polling snapshot refreshed every 15s, not a WebSocket push feed; validated by automated local HTTP test and live staging check |
| Dynamic Battlefield | Deterministic battlefield plan broadcast; client applies rain/snow density and quality to the atmospheric particles, dynamic global fog via `trap_R_SetGlobalFog`, drifting 3D smoke puffs and haze, lightning screen flashes with distant thunder sound, low-volume distant ambient battle sound, and light-mood/flash transitions | Uses existing ET particle/audio/fog facilities only (no new asset/renderer/protocol); map-owned static fog/smoke remain when plan values are zero |
| Interactive HUD Editor | Interactive in-game editor (`parazit_hudedit` console command or bind key) with 5% grid, drag-and-drop mouse movement, Tab selection, R reset, arrow nudge and ESC close for 8 configurable elements: kill feed, objectives, center print, game notifications, chat, announcements, personal kill feed and weapon stats HUD; writes live HUD layout CVARs | Legacy fixed health/ammo/compass widgets remain stock and are not dragged; editable set is the existing configurable HUD pipeline |
| Advanced Crosshair Editor | Interactive in-game editor (`parazit_crosshairedit` console command or bind key) with 4 crosshair styles (cross, lines, ring, dot), 11-color palette, live size/gap/thickness/opacity sliders, outline/dot/pulse toggles, live preview panel, reset/close buttons, keyboard access and immediate CVAR persistence; procedural crosshair renderer with safe bounds and no aim assistance | Available from PARAZIT Display menu or console command while connected; preferences are local client CVARs only |
| Navigation/Wiki sync | `build-tools/sync_wiki.py` maps `Advanced-Gameplay-4.2.0` to this document | Wiki publication requires the existing release workflow token |

## Server CVARs

All values are printed with defaults and descriptions in `parazit.cfg` sections
90-93 and in `SERVER_CVARS.md`. The most important switches:

| CVAR | Default | Range / behavior |
| --- | --- | --- |
| `g_parazitPlayOfTheGame` | `0` | 0 off, 1 highlight scoring and intermission summary |
| `g_parazitReplayDuration` | `10` | clamped 8-12 seconds |
| `g_parazitKillCamMode` | `1` | 0 disables 4.2.0 kill cam gate; 1-3 enabled modes, 3 falls back under overload |
| `g_parazitWeaponMastery` | `0` | 0/1 tracking and commands |
| `g_parazitClassMastery` | `0` | 0/1 tracking and commands |
| `g_parazitMasteryBotProgress` | `0` | 0 excludes bot-involved kills; 1 allows with anti-farm |
| `g_parazitMasteryThresholds` | `250,1000,3000,8000,18000,40000` | six ascending positive integers |
| `g_parazitPrestige` | `0` | 0/1 status and command gate |
| `g_parazitPrestigeMaxLevel` | `99` | clamped 1-99 |
| `g_parazitPlayerTitles` | `0` | 0/1 earned title catalog and selection |
| `g_parazitDailyLoginRewards` | `0` | 0/1 UTC cosmetic claim |
| `g_parazitDailyMinPlaySeconds` | `300` | clamped 0-86400 |
| `g_parazitAdvancedMedic` | `0` | 0/1 `!medic` request routing |
| `g_parazitMedicIndicatorRange` | `1500` | clamped 200-5000 world units |
| `g_parazitCinematicSpectator` | `0` | 0/1 server auto-follow rotation |
| `g_parazitCinematicInterval` | `12` | clamped 5-60 seconds |
| `g_parazitCinematicObjectiveFocus` | `1` | 0/1 rotation bias |
| `g_parazitMatchTimeline` | `0` | 0/1 bounded timeline and `!timeline` |
| `g_parazitMatchReport` | `0` | 0/1 DB report storage and end-of-round report |
| `g_parazitCrashProtection` | `1` | 0/1 intermission diagnostics and guard |
| `g_parazitNetworkOptimization` | `0` | 0/1 reliable/effect budget gating |
| `g_parazitNetworkEffectBudget` | `40` | clamped 1-200 non-essential effects/sec |
| `g_parazitPerformanceMonitor` | `0` | 0/1 bounded server samples and log summary |
| `g_parazitPerformanceIntervalMs` | `5000` | clamped 1000-60000 |
| `g_parazitPerformanceRetention` | `120` | clamped 30-120 |
| `g_parazitPerformanceWarnFrameUs` | `50000` | warning threshold for frame p95 |
| `g_parazitPerformanceWarnRssKb` | `900000` | warning threshold for RSS |
| `g_parazitWebStatsAdvanced` | `0` | 0/1 static escaped snapshot |
| `g_parazitDynamicBattlefield` | `0` | 0/1 battlefield plan broadcast |
| `g_parazitWeatherIntensity` | `50` | clamped 0-100 |
| `g_parazitBattlefieldFog` / `Smoke` / `Thunder` | `0` | clamped 0-100 plan values |
| `g_parazitBattlefieldAmbientSounds` / `LightTransitions` | `0` | 0/1 plan flags |
| `g_parazitAdvancedScoreboard` | `0` | 0/1 `!scoreboard` |
| `g_parazitWeaponStatsHUD` | `0` | 0/1 server HUD data send |
| `g_parazitHudEditor` / `g_parazitCrosshairEditor` | `0` | server availability/documentation flags; client CVAR still controls local UI |
| `g_parazitDamageDirection` | `0` | server-side availability flag; client damage indicator CVARs control local rendering |

## Client CVARs

| CVAR | Default | Purpose |
| --- | --- | --- |
| `cg_parazitKillCamExtended` | `1` | Extended Kill Cam 3.0 metadata (weapon, hit location, distance, HP) |
| `cg_parazitKillCamCinematic` | `1` | Allow full-screen cinematic Kill Cam mode 3 |
| `cg_parazitPotgCinematic` | `1` | Play Play of the Game cinematic replay at intermission |
| `cg_parazitPotgSkip` | `0` | One-shot skip flag consumed by the replay/skip command |
| `cg_parazitKillCamSlowMo` | `1` | Slow-motion progress in Kill Cam |
| `cg_parazitKillCamSkip` | `0` | One-shot skip flag set by `parazit_killcam_skip` |
| `cg_parazitDamageDirectionStyle` | `1` | 2 off, 0 four-direction, 1 eight-direction |
| `cg_parazitDamageDirectionScale` | `1.0` | clamped 0.25-2.0 |
| `cg_parazitDamageDirectionFade` | `300` | clamped 0-2000 ms |
| `cg_parazitSuppressionScale` | `100` | visual suppression scale 25-150% (clamped) |
| `cg_parazitWeaponStatsHUD` | `0` | enable weapon HUD overlay |
| `cg_parazitWeaponStatsHUDX` / `Y` | `4` / `62` | position in percent of 640x480 HUD canvas |
| `cg_parazitWeaponStatsHUDScale` | `1.0` | clamped 0.5-2.0 |
| `cg_parazitWeaponStatsHUDOpacity` | `85` | 0-100 |
| `cg_parazitHudEditor` | `0` | grid/preview and 5% snap mode |
| `cg_parazitCrosshairEditor` | `0` | procedural crosshair mode |
| `cg_parazitCrosshairOutline` / `Dot` | `0` | outline / center dot |
| `cg_parazitCrosshairGap` | `0` | 0-40 |
| `cg_parazitCrosshairStyle` | `0` | 0 cross, 1 lines, 2 ring, 3 dot |
| `cg_parazitAdvancedScoreboard` | `0` | Enable graphical Advanced Scoreboard pages |
| `cg_parazitCrosshairThickness` | `100` | percent multiplier, clamped 1-8 px |
| `cg_parazitDynamicBattlefieldQuality` | `1` | 0 low (0.5x), 1 medium (0.75x), 2 high (1.0x) particle density |

## Commands

All new player commands are private chat commands consumed before broadcast
and before the AI assistant, work while the AI is disabled, require an
authenticated player where persistent data is needed, and answer with bounded
sanitized text:

- `!mastery [weapon]` / `!weaponmastery [weapon]`
- `!classmastery`
- `!prestige`
- `!titles [set <key>|clear]`
- `!daily` / `!dailyreward`
- `!medic`
- `!timeline` / `!matchtimeline`
- `!report` / `!matchreport`
- `!scoreboard` / `!sb [standard|combat|accuracy|teamwork|progression]`
- `!hudedit` / `!hud`, `!crosshair` (private guidance)
- Client console: `parazit_hudedit` (toggle interactive HUD editor), `parazit_crosshairedit` (toggle interactive crosshair editor), `scoreboardPage` (cycle advanced scoreboard page), `parazit_potg_skip`, `parazit_killcam_skip`

## Database migration

`parazit_database.cpp` upgrades `PRAGMA user_version` from 3 to 4 and adds only
new tables (`weapon_mastery`, `class_mastery`, `daily_login`, `player_titles`,
`personal_match_reports`) plus indexes and a delete trigger that cascades these
tables when the existing `users` row is deleted. Existing tables and rows are
not altered. Daily claims run inside `BEGIN IMMEDIATE`/`COMMIT` and roll back on
error. Personal reports are pruned to the latest 20 per user.

## Configuration examples

The shipped `parazit.cfg` contains four comment-only 4.2.0 example blocks
(Standard Competitive, Full Experience, Low Resource, Competitive Scrim). Choose
values deliberately; compiled defaults keep every new gameplay feature off
except `g_parazitCrashProtection "1"`.

## Security and permissions

- New chat commands are rate-limited by the existing chat no-spam gate and by
  per-feature cooldowns (daily UTC day, medic 5s, timeline/scoreboard output
  bounded to 8-10 lines, weapon HUD periodic).
- Strings are sanitized for ET command quoting; HTML/JSON snapshot output is
  escaped through deterministic rules tests (no script/SQL/JSON injection).
- Titles reject protected staff/system names; daily rewards reject duplicate
  claims and clock rollback; mastery rejects self/team/warmup/spectator events,
  bot progression unless enabled, and repeated-pair farming.
- Webadmin `/stats` is public read-only, requires the existing GET rate limit,
  serves only the configured snapshot file (<= 2 MB), and sends nosniff/frame
  deny/CSP headers.
- No credentials, tokens or production service configuration are embedded.
