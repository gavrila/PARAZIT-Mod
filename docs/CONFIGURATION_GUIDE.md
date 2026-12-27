# Configuration guide — PARAZIT-Clan

## Player controls in 3.2.6

Choose Combat for field actions and equipment, Score & Stats for profiles, statistics and the timer, or Spectator for MultiView and following players. The two-digit number in a camera header is the player slot. RESET applies to all three pages. New actions must appear in the menu, binding table, reset defaults and optional profile together.

## Server upgrades

Back up the active configuration and SQLite database. Stop the game service before replacing the native module and PK3. Move older mod packages out of the active directory, synchronize Fast Download and start the service. On systems using etserver.service, use `systemctl stop etserver.service` and `systemctl start etserver.service`. A map restart can retain the old library. Compare the server and client versions with Mod info. Keep personal controls out of ForceCvar.

For the 4.0.5 Funny Bot AI, also preserve the separate external media packages `z_prz_2027_sound.pk3` (128 public command `playsound` WAV files, 517 WAV total) and `z_parazit_media.3.2.6.pk3` (0 audio) unchanged in server and client `parazit` directories, keep `commands.db` server-side, and update `parazit.cfg` from the generated template. Do not merge the media packages into the official PK3. The 4.0.5 `g_parazitFunnyBotInterval` is the per-bot chat cooldown; `g_parazitFunnyBotGlobalInterval` is the global message interval. See [FUNNY_BOT.md](FUNNY_BOT.md) for installation, limitations and eight examples.

## Funny Bot AI (4.0.5)

The optional Funny Bot AI adds 2400 original ASCII-safe messages (100 clean + 250 mild + 250 strong per language for English, Romanian, Hungarian and Polish; 2000 obscene), 16 nickname personalities, individual memory/rivalries/emotions, 400 interactive contextual conversations, 119 colored names, safe public commands/sounds, Gavrila Sounds #1/#2/#3 voice menus and a repaired native Play Dead. Enable with `g_parazitFunnyBots 63`; compiled defaults keep the feature off. Language/profanity always take precedence over personality. Event coverage, material limitations (BananaTrap/GhostMode have no active mechanic and are never triggered), anti-spam limits, external media dependencies, diagnostics (`parazit_funnybot_status`) and eight ready-to-use configurations are documented in [FUNNY_BOT.md](FUNNY_BOT.md).

## Assigning keys

Open PARAZIT Options > Key Bindings. Select an action and press a key. Press DEL to clear it or ESC to cancel. A second press confirms replacement of an occupied key. RESET requires two clicks within four seconds. The optional local `/exec parazit-bind.cfg` applies all defaults immediately. Older bindings with explicit numbers still use those numbers. Rebind the actions in the new menu or load the updated file to use the configurable slot and timer.

The client stores `ui_parazitTargetSlot` (0–31, default 3) and `ui_parazitTimerSeconds` (1–120, default 15). Keep these personal settings out of ForceCvar. Hold the scoreboard key while pressing Next Page. A single page shows 1/1.

In free spectator MultiView, press Jump (Space by default) to cycle the cameras. Automatic mode rotates every ten seconds and fills eligible humans first. With more than four eligible humans the selection cycles. With one available player there is no alternate view. Permissions and the existing 32-slot network mask still apply.

## Choose the correct file

- `parazit.cfg`: server settings (`set`). The public source is `parazit/parazit.cfg`. Review Omni-bot and campaign paths before installation.
- `przac/przac_forcecvar.cfg`: enforced client values (`forcecvar NAME VALUE`) and range restrictions (`sv_cvar NAME IN MIN MAX`). These are administrator policy, not client defaults.
- Client `autoexec.cfg`: personal preferences (`seta`), subject to server enforcement.

Back up existing configurations before upgrading. Keep passwords and API keys private. Reload PRZAC rules with `!przac_reload` as an authorized administrator. Server-side feature switches must also be enabled for dependent client features. Runtime enforcement of the new rules, especially UI variables, remains unverified.

### ForceCvar without PRZAC scanning (v3.1.2 development)

`przac_enable 0` disables PRZAC scanning, not the configured client policy. Set
`przac_forceCvarFile "przac/przac_forcecvar.cfg"` to apply the policy with
either PRZAC setting. To remove the enforced policy deliberately, set
`przac_forceCvarFile ""` and run `!przac_reload`. A missing/unreadable file
retains the previous rules; it is not equivalent to disabling them.
Run `!przac_status` without a player argument to see the loaded file,
rule count and last load result. These are server policy diagnostics,
not proof that a particular client has applied every rule.

## Server weapon flags

`set g_weapons "13754367"` combines 1171455, 4194304 (global heat override), and 8388608 (level-four secondary choices). Preserve unrelated flags when customizing.

## Automatic spectator MultiView

Add the following to the server's existing `parazit.cfg` (replace the values, do not duplicate them):

```text
set g_parazitMultiView "1"
set g_parazitMultiViewAuto "1"
```

Authorized human free spectators automatically receive up to four live camera insets. Both teams must be viewable; the automatic selection prioritizes people, alternates teams within each group and fills empty slots once per second. It respects the existing 32 global portal limit, player slots 0–31, and the entity reserve. Follow mode, gameplay, Limbo and intermission are excluded. With Auto 1, removing a camera automatically refills it; Auto 0 restores manual control, and the master switch 0 disables all MultiView. No client forcecvar or B4 is required.

## Enforced client profile

The table shows selected rules. See the [complete policy](CLIENT_CVARS.md). Administrators may remove individual force rules to restore player choice. Visual effects can affect accessibility and performance.

| CVAR | Forced value | Description |
| --- | --- | --- |
| `cg_liveStats` | 1 | Live kills, deaths and score. |
| `cg_compactSelector` | 1 | Compact weapon bank overlay. |
| `cg_advancedHealthIndicator` | 1 | Own HP/capacity and Medic teammate health/distance/injury detail. |
| `cg_constructionProgress` | 1 | Engineer construction/repair progress. |
| `cg_parazitObjectiveProgress` | 1 | Own-team objective progress HUD. |
| `cg_bleedingIndicator` | 1 | Private bleeding HUD; requires server bleeding. |
| `cg_hitmarker` | 0 | Hitmarker body/head feedback. |
| `cg_hitmarkerDuration` | 300 | Hitmarker duration in ms. |
| `cg_hitmarkerPalette` | 1 | Hitmarker palette (0 or 1). |
| `cg_hitmarkerElimination` | 0 | Confirmed elimination marker. |
| `cg_hitmarkerEliminationSound` | 0 | Independent elimination sound. |
| `cg_damageIndicator` | 1 | Eight-sector damage indicator. |
| `cg_damageIndicatorPalette` | 0 | Damage indicator color palette. |
| `cg_damageIndicatorOpacity` | 80 | Damage indicator opacity percent. |
| `cg_damageIndicatorDuration` | 650 | Damage indicator duration in ms. |
| `cg_damageIndicatorIntensity` | 100 | Damage indicator intensity percent. |
| `cg_shellShockEffects` | 7 | Mask: 1 screen, 2 camera, 4 audio; 0 off. |
| `cg_parazitSuppression` | 1 | Visual suppression from nearby hostile impacts. |
| `cg_parazitDisguiseStatus` | 1 | Own disguise active/lost label. |
| `cg_parazitWeaponRecoil` | 1 | Enhanced local view recoil. |
| `cg_parazitRecoilScale` | 100 | Recoil scale 0-200 percent. |
| `cg_parazitRecoilRecovery` | 100 | Recovery 25-200 percent. |
| `cg_parazitRecoilMaxAngle` | 12 | Maximum recoil 4-25 degrees. |
| `cg_parazitWoundEffects` | 1 | Enhanced wound visuals; requires cg_showblood. |
| `cg_parazitWoundIntensity` | 100 | Wound intensity 25-200 percent. |
| `cg_parazitWoundMinInterval` | 80 | Wound throttle 40-500 ms. |
| `cg_parazitMuzzleFlash` | 1 | Extra muzzle lighting. |
| `cg_parazitImpactEffects` | 1 | Extra bullet impact detail. |
| `cg_parazitSmokeDetail` | 1 | Extra smoke density. |
| `cg_parazitAnnouncer` | 1 | Original round-ready announcer; requires announcer enabled. |
| `cg_parazitKillFeedAnim` | 1 | Animated kill feed. |
| `cg_parazitKillFeedAnimTime` | 200 | Kill feed animation duration in ms. |
| `cg_parazitMissileCamTypes` | 47 | Projectile camera mask; server authorization required. |
| `cg_parazitKillCam` | 1 | Private death camera; server authorization required. |
| `cg_parazitCinematicDeathCam` | 1 | Cinematic death camera styling. |
| `cg_parazitSupportCam` | 1 | Support request inset. |
| `cg_parazitObjectiveCam` | 1 | Limbo objective camera; server authorization required. |
| `cg_parazitDynamiteVariant` | 0 | 0 stock, 1 brown bundle, 2 red-brown bundle; unarmed only. |
| `cg_parazitExplosionDetail` | 1 | Extra explosion detail. |
| `cg_parazitKillDetails` | 1 | Kill details display. |
| `cg_parazitHeadshotSound` | 1 | Headshot sound preference. |
| `cg_parazitScoreboardRoles` | 1 | Scoreboard role display. |
| `cg_parazitScoreboardIntegrity` | 1 | Scoreboard integrity display. |
| `cg_parazitScoreboardRank` | 1 | Scoreboard rank display. |
| `cg_parazitArtilleryAlert` | 1 | Friendly artillery warning banner. |
| `ui_parazitWelcomeAuto` | 1 | Optional automatic welcome guide. |
| `ui_parazitAnimatedLogo` | 1 | Animated menu logo. |
| `ui_parazitDynamicBackground` | 1 | Animated menu background. |
| `cg_drawFireteamOverlay` | 2 | Fireteam health bars |
| `cg_obituaryLocation` | 2 | Graphical death notifications |
| `cg_atmosphericEffects` | 1 | Atmospheric effects |
| `cg_wolfparticles` | 1 | Particle effects |
| `r_fastsky` | 0 | Sky rendering |

## Commands are not CVARs

`/reinfTimer 15` starts a local countdown. `/weaponmelee` and `/cpr` are player commands and require server support; bind locally if desired. Do not put these commands or `g_weapons` in the force file. Do not force the welcome seen-state.

## Further reading

- [Server CVAR reference](SERVER_CVARS.md)
- [Server installation](SERVER_SETUP.md)
- [PRZAC administration](PRZAC.md)
- [Development roadmap and validation status](development/post-3.0-roadmap.md)

The [client registration and full PRZAC policy inventory](CLIENT_CVARS.md) lists all 80 shipped rules, and the [historical CVAR reference](CVAR_HISTORY.md) compares public settings at every release milestone from 2.3.5.

## Optional development features (3.1.6–3.1.8)

- `set g_parazitLastStand "1"` — one eligible lethal firearm body hit leaves 1 HP per spawn, with a temporary 50% movement penalty and no immunity. Default 0. `g_parazitLastStandDuration "4000"` is bounded to 1000–10000 ms.
- Client: `/bind i inspect` (example key) or `/inspect` starts or cancels the 1.5-second cosmetic firearm pose. Firing/reload cancels it.
- Client: `/seta cg_parazitHelmetPhysics 1` — enhanced cosmetic lost-helmet physics, default 0. The clan profile enforces 1.

These features are development candidates; visual gameplay validation has not yet been completed.

### Chat shortcuts (3.2.6)

`g_shortcuts` defaults to `1` in the public profile and compiled default. Set
`set g_shortcuts "0"` to disable all expansions. Supported bracketed shortcuts
(case-insensitive) are: `[a]` last ammo giver, `[d]` last killer, `[h]` last
health giver, `[k]` last victim, `[l]` current location, `[n]` own nickname,
`[p]` live same-team player under the cursor, `[r]` last reviver, `[s]` current
health, `[t]` current weapon ammunition total and `[w]` current weapon name.
Player-name expansions preserve original ET nickname color codes (for example
`^1`, `^7`, `^N`) and restore the surrounding chat color after the name so
following literal text is not recolored. Expansion is bounded, sanitizes
control characters in inserted values without altering literal text, never
resplits color pairs or UTF-8 characters and never recursively expands text
introduced by a shortcut. Stored player references are connection-scoped and
reset to `nobody` after disconnect or slot reuse; `[p]` never discloses enemy
or spectator names. Disable with `set g_shortcuts "0"` if a server prefers
pure literal chat. The same shared expansion is used inside `commands.db` custom
commands invoked by a player while `g_shortcuts 1`, including `[n]` color
restoration and the legacy `[1]`..`[9]` argument placeholders. A valid
first-argument player keeps the legacy `[d]` target semantics; otherwise `[d]`
is the "last killer" chat shortcut. RCON/server-console invocation has no player
context and leaves chat-only shortcuts literal.

### Engineer sandbags (3.1.9)

`set g_parazitSandbags "1"` on a private test server enables `/sandbags` for living engineers on clear world ground. Defaults to 0; one per connection, two per team, four globally; 30 seconds, 180 HP. No class-charge cost or bot navigation changes. Verify map safety and client collision/visibility before using on a live server.

### HD tracers (3.1.10)

Client: `/seta cg_parazitTracerHD 1` for the optional original gradient on existing bullet tracer effects. The compiled default is 0. The clan profile enforces 1.

### Tactical Ping (3.2.0)

Enable `set g_parazitTacticalPing "1"` on the test server. Players can use `/vsay_team TacticalPing` or `/tacticalping`, or bind a preferred key to `vsay_team TacticalPing`. This is a fixed map-surface ping, not a player tracking marker. The sender and live teammates receive one five-second marker and a team chat notice; ignored senders, spectators and enemies receive nothing. Client `cg_parazitTacticalPing 1` controls presentation. No new voice audio.

## 3.4.0 Development candidate - restored 3.2.6 interface, Profile 2.0 backend and operations

The 3.4.0 candidate keeps the 3.2.6 gameplay baseline and the original 3.2.6 Stable menus and visual interface. It is not published as Stable; see `PARAZIT-3.4.0-Development-Reports/README.md` for what was compiled, tested and left for runtime validation.

### Interface and menus

- The main menu, in-game menu, Limbo menu, vote menu, key bindings, graphics/display settings, HUD options, general options, controls, fonts, colors, backgrounds, textures, layout and PARAZIT-Clan branding are restored directly from PARAZIT-Mod 3.2.6 Stable (`pak/ui` and `src/ui/ui_main.cpp` match the 3.2.6 Stable source/PK3 assets exactly).
- The 3.4.0 redesign theme (`ui/prz340/`), unified hub (`parazit_hub.menu`), HUD editor widgets, crosshair selector, client CVAR configurator and graphics profile presets were removed; 3.4.0 keeps the original 3.2.6 menus unchanged.
- All 3.4.0 server/client backend improvements remain: stability fixes, NCS/XCS/RPCS transport and `tinfo2` chunking/legacy fallback, reliable command overflow protection, hitbox and antilag improvements, Omni-Bot lifecycle fixes, SQLite optimizations, Profile 2.0 data backend and PRZAC security/CSV reports.

### Player Profile 2.0 backend

- Existing `parazit.db` data is preserved; additive tables are created with `PRAGMA user_version = 2`: `player_meta`, `player_records`, `player_weapon_stats`, `match_history` and `player_achievements`.
- Eligible persisted matches record per-weapon kills/headshots/hits/shots, newest-first match history (default 200 rows per account, `g_parazitMatchHistoryLimit` clamped 10-2000), personal records and assists. Lifetime totals and progression logic remain in the existing tables and are saved in transactions.
- Achievements unlock with configurable thresholds: `g_parazitAchKills1` (100), `g_parazitAchKills2` (500), `g_parazitAchKills3` (1000), `g_parazitAchHeadshots` (50), `g_parazitAchAssists` (25), `g_parazitAchWins` (25), `g_parazitAchKillstreak` (5), `g_parazitAchPlaytimeHours` (10), `g_parazitAchPrestige` (1). Achievement unlocks are idempotent.
- The Player Profile customize/settings page exposes the original 3.2.6 profile controls. The 3.4.0 backend additionally supports `parazit_profile_prestige`: each prestige requires one completed 12-rank cycle (`g_parazitRankStep * 12` eligible kills); the server validates the claim and prestige is permanent without resetting lifetime statistics.
- Privacy is stored in `player_meta.privacy_mask`: 0 public, 1 hide from leaderboards, 2 reserved for history privacy, 3 both. The leaderboard query excludes mask bit 0; profile save accepts the optional fourth privacy argument while older three-argument clients keep their existing value.
- Database integrity is checked with `PRAGMA quick_check` on open; scheduled/verified backups remain unchanged. To migrate, back up `parazit.db`, install the 3.4.0 modules/PK3 and start the server once (the schema is additive). Rollback: stop, restore the backed-up 3.2.6 database/modules/PK3; the added tables can be left in the backup copy, and no existing columns are dropped by this migration.

### PRZAC 2.0 backend and operations

- `przac_logRetentionDays` (default 30; 0 disables pruning; positive values clamped 1-3650) prunes timestamped lines from the configured PRZAC log at PRZAC initialization. Lines without a valid `[YYYY-MM-DD HH:MM:SS]` timestamp are preserved. ForceCvar behavior is independent of PRZAC scanning.
- The server-authoritative `securitypanel` command (and its client-side response handler) remains implemented: regular players see only their own protection state and retention; evidence/review permission is required for aggregate flagged-client counts, recorded events and loaded MD5 rule count. No server credentials, raw logs or private report data are returned. The original 3.2.6 evidence/report menus remain in use.
- Authorized report reviewers can use client command `reportexport` to write a bounded, sanitized 90-day CSV history to `przac/reports/reports-<epoch>.csv`. CSV fields strip quotes/control/color codes, are uniformly quoted, and formula-leading characters are prefixed with an apostrophe. The command is rate-limited (5 seconds per slot) and reports only the relative file path.
- The server-authoritative `adminpanel` command and client handler remain implemented (requires authenticated admin level) and expose read-only player/map/database/backup summary plus existing role-validated actions (mute/unmute/kick/spectate/putteam/slap) by player slot. Server commands retain all existing permission checks and audit logging; the original 3.2.6 administration/chat menus are used for UI access.

### Gameplay notification switches

`g_parazitNotifyAssist`, `g_parazitNotifyMultikill`, `g_parazitNotifyStreak` and `g_parazitNotifyFirstBlood` (all default 1) allow the server to silence the corresponding announcements while keeping XP, streaks, records and first-blood state. Existing kill assists, assisted XP, hitmarkers, directional damage indicators, team balancing and reconnect behavior are unchanged.

### Performance notes

The additive indexes for leaderboard, XP ordering, match history, weapon stats, achievements and admin audit improve query plans. The SQLite benchmark script `build-tools/benchmark_sqlite.py` measured the leaderboard top-10 query improving from about 2.98 ms median without the new index to 0.12 ms with it on a synthetic 5000-user/20000-match dataset. This is a database microbenchmark, not a full-frame gameplay benchmark.


## 4.1.0 AI configuration

The public `parazit/parazit.cfg` template opts into the optional AI features:

- `g_parazitAIAssistant "1"`: verified private assistant help (mode `2` adds
  constrained local model selection; latched, restart map after change).
- `g_parazitAIOllama "1"` and `g_parazitAIOllamaModel "qwen2.5:1.5b"`: optional
  loopback Ollama fallback when llama.cpp on `127.0.0.1:8089` is unavailable.
- `g_parazitAIHumanGameplay`, `g_parazitAITacticalCommander`,
  `g_parazitAINaturalChat`, `g_parazitAIRecognition`, `g_parazitAIArguments`,
  `g_parazitAIDynamicSound`, `g_parazitAICommentator`, `g_parazitAIIntermission`,
  `g_parazitAIHumanReactions`, `g_parazitAILearning`, `g_parazitAIChallenges`,
  `g_parazitAIHabits`, `g_parazitAIPersonalityEvolution`, `g_parazitAIProfile`,
  `g_parazitAIAdmin`, `g_parazitAIStory`: independent 0/1 switches for the 20
  human-like extensions; compiled defaults are `0`.
- Existing `g_parazitFunnyBotPersonality`, `g_parazitFunnyBotEmotions`,
  `g_parazitFunnyBotMemory`, `g_parazitFunnyBotConversation`,
  `g_parazitFunnyBotCommands`, `g_parazitFunnyBotSounds`, `g_parazitFunnyBotPlayDead`
  remain authoritative for their 4.0.5 subsystems.
- Client preference `cg_parazitAIAssistantHUD 1/0` controls only the local HUD
  card; it is not forced through PRZAC. Bind an unused key to `messagemodeai`
  in `PARAZIT Options > Key Bindings` for private assistant input.
- No model or Ollama process runs inside the game; never expose ports `8089`
  or `11434` to LAN/internet. See `docs/AI_ASSISTANT.md`, `docs/AI_OLLAMA.md`,
  `docs/HUMAN_AI.md` and `docs/AI_RUNTIME.md`.
