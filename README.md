<p align="center">
  <img src="docs/images/4.0.0/parazit-logo.png" width="210" alt="Original PARAZIT-Clan emblem logo">
</p>

<p align="center">
  <img src="docs/images/4.2.0/promo-banner.png" alt="PARAZIT-Mod 4.2.0 - Advanced Gameplay &amp; Competitive Experience">
</p>

<h1 align="center">PARAZIT-MOD 4.2.0</h1>
<h3 align="center">ADVANCED GAMEPLAY &amp; COMPETITIVE EXPERIENCE</h3>
<p align="center"><strong>PARAZIT-CLAN &bull; COMPETITIVE PROGRESSION &bull; WOLFENSTEIN: ENEMY TERRITORY</strong></p>

<p align="center">
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/latest"><img src="https://img.shields.io/github/v/release/gavrila/PARAZIT-Mod?label=stable&color=ffc857" alt="Latest stable release"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/actions/workflows/build-multiplatform.yml"><img src="https://img.shields.io/github/actions/workflow/status/gavrila/PARAZIT-Mod/build-multiplatform.yml?branch=main&label=cross-platform%20build&color=57d68d" alt="Cross-platform build status"></a>
  <img src="https://img.shields.io/badge/PARAZIT--Mod-4.2.0-red" alt="Version 4.2.0">
  <img src="https://img.shields.io/badge/competitive-gameplay%20%26%20progression-f2b134" alt="Competitive gameplay and progression">
  <img src="https://img.shields.io/badge/download-latest%20stable%20release-orange" alt="Download latest stable release">
  <img src="https://img.shields.io/badge/license-Apache%202.0%20%2F%20CC%20BY%204.0-blue" alt="License">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-Windows%20x86%20%7C%20x64-0078d4" alt="Windows x86 and x64">
  <img src="https://img.shields.io/badge/platform-Linux%20x86%20%7C%20x64%20%7C%20ARM64-f6c343" alt="Linux x86, x64 and ARM64">
  <img src="https://img.shields.io/badge/platform-macOS%20Intel%20%7C%20Apple%20Silicon-lightgrey" alt="macOS Intel and Apple Silicon">
  <img src="https://img.shields.io/badge/platform-Android%20arm64%20%7C%20x86%20%7C%20x64-3ddc84" alt="Android">
  <img src="https://img.shields.io/badge/platform-WebAssembly%20cgame%20%7C%20ui%20%7C%20game-654ff0" alt="WebAssembly">
</p>

> **Current release:** **PARAZIT-Mod 4.2.0 Stable - Advanced Gameplay & Competitive Experience**.
> Builds on published 4.1.1 Stable without modifying production `etserver.service`,
> `parazit-ai.service` or the live `parazit.ro` web deployment. All 4.2.0 server
> features default off except `g_parazitCrashProtection "1"`; rewards are
> cosmetic only and no aim assistance is added. Real ET Legacy 2.86.2 captures and
> the full validation record are in [TEST_REPORT_4.2.0.md](TEST_REPORT_4.2.0.md).

<p align="center">
  <a href="#whats-new-in-420"><b>What's New</b></a> &bull;
  <a href="#real-420-in-game-screenshots"><b>Real Screenshots</b></a> &bull;
  <a href="#limbo-menu-esc-fix"><b>ESC Fix</b></a> &bull;
  <a href="#competitive-progression-and-gameplay"><b>Progression</b></a> &bull;
  <a href="#match-experience-and-client-hud"><b>Match Experience</b></a> &bull;
  <a href="#operations-performance-and-web-statistics"><b>Operations</b></a> &bull;
  <a href="#whats-new-in-411"><b>4.1.1 AI</b></a> &bull;
  <a href="#installation-and-configuration"><b>Install</b></a> &bull;
  <a href="#documentation-and-wiki"><b>Docs &amp; Wiki</b></a>
</p>

---

## Download latest stable release

| Package | Purpose |
| --- | --- |
| [Latest GitHub Release](https://github.com/gavrila/PARAZIT-Mod/releases/latest) | Official Windows/Linux/macOS/Android/WebAssembly builds, server configs, documentation, PK3 and `SHA256SUMS.txt` |
| [docs/ADVANCED_GAMEPLAY_4.2.0.md](docs/ADVANCED_GAMEPLAY_4.2.0.md) | Complete 4.2.0 feature, CVAR, command, input-fix, security and honest-limitations guide |
| [docs/RELEASE_NOTES_4.2.0.md](docs/RELEASE_NOTES_4.2.0.md) | 4.2.0 release notes and validation summary |
| [docs/development/4.2.0-status.md](docs/development/4.2.0-status.md) | 4.2.0 development status and explicitly unclaimed checks |
| [docs/FUNNY_BOT.md](docs/FUNNY_BOT.md) | Preserved 4.1.1 Funny Bot, language, profanity, personalities, events |
| [docs/AI_411_FEATURES.md](docs/AI_411_FEATURES.md) | Preserved 4.1.1 AI features, CVARs and commands |

---

## What's New in 4.2.0

**PARAZIT-Mod 4.2.0 - Advanced Gameplay & Competitive Experience** adds 22
server/client feature areas on top of 4.1.1. Every gameplay feature is opt-in
and backward compatible with 2.x/3.x/4.x configurations, profiles, XP, ranks,
campaign, Omni-Bot and PRZAC.

| Area | 4.2.0 implementation |
| --- | --- |
| **Play of the Game** | Deterministic highlight scoring and bounded history; real full-screen client cinematic replay at intermission with orbit-to-shoulder camera, letterbox, player/class/weapon/reason card, progress bar and skip. Replay uses recorded metadata on the current authorized snapshot, not a rendered video file. |
| **Kill Cam 3.0** | Extended `xdeath` metadata (weapon, hit location, distance, HP), slow-motion progress, skip, mode 1 inset, mode 2 extended inset and mode 3 full-screen cinematic attacker view; attacker/victim perspective selection with `cg_parazitKillCamPerspective` and `parazit_killcam_view`. |
| **Weapon Mastery** | Per-weapon kills/headshots/longshots/accuracy/usage, six levels, configurable thresholds, anti-farm and SQLite persistence; `!mastery`. |
| **Class Mastery** | Five classes with role affinity, per-minute anti-farm caps, SQLite persistence and `!classmastery`. |
| **Prestige 2.0** | Cosmetic prestige status, badge tiers and `!prestige`; claim uses existing `parazit_profile_prestige` without rewriting profiles. |
| **Player Titles** | Nine earned-only catalog titles, `!titles [set <key>|clear]`, protected staff/system name rejection and display sanitization. |
| **Daily Login Rewards** | UTC-day claim, active-play requirement, streak, 7-day cosmetic cycle, duplicate/rollback guards; `!daily`. |
| **Advanced Medic** | `!medic` request routing with cooldown/severity/distance, team-only private wounded/downed HUD indicators with HP/severity/distance, and real revive/pack support statistics independent of FunnyBots. |
| **Advanced Suppression** | Existing visual suppression plus smooth bounded rules and 25-150% accessibility scale; no gameplay penalty. |
| **Cinematic Spectator** | Server auto-follow rotation among alive players with objective-action prioritization, manual-follow pause, `!specauto`/`!cinematic` resume, team/tournament lock and client fade smoothing. |
| **Match Timeline** | Bounded 256-event chronological ring and `!timeline` for kills, multikills, revenge, streaks, objectives, support, last-minute actions and finish. |
| **Damage Direction Indicator** | 4/8-direction style, scale, opacity and configurable fade on the existing damage indicator. |
| **Advanced Scoreboard** | Graphical 5-page client scoreboard (`cg_parazitAdvancedScoreboard`) with tab strip and 64-player-safe 10-field `parazitScoreExtra`: Standard, Combat, Accuracy, Teamwork (Assists/Objectives/Revives/Support) and Progression (Rank/Prestige/Title); `scoreboardPage` plus `!scoreboard [page]`. |
| **Weapon Statistics HUD** | Server-authoritative weapon mastery HUD overlay with X/Y percent positioning, alignment, scale, opacity and background, integrated with HUD editor snapping. |
| **Personal Match Report** | Bounded DB report storage (latest 20), richer round-end/`!report` summary with progression fields. |
| **Server Performance Monitor** | Frame p50/p95/p99, CPU, RSS, entities, players/bots, reliable queue samples and threshold warnings in bounded logs and web stats. |
| **Live Web Statistics 2.0** | Escaped 15-second HTML + JSON snapshots with server cards, live players (assists/objectives/revives/support/prestige/title), rankings, weapon/class mastery leaders, profiles, recent DB match reports, session history and performance; public `/stats` and `/stats.json` routes. |
| **Dynamic Battlefield** | Bounded weather/effect plan and client rain/snow density/quality, fog/haze overlay, drifting smoke/haze, lightning flashes, local 2D thunder/ambient sound and light-mood transitions using existing ET facilities (no engine global-fog call). |
| **Interactive HUD Editor** | Interactive in-game 5% grid editor with live preview, drag-and-drop, Tab selection, reset element/reset all, scale/opacity/alignment/visibility controls and keyboard shortcuts for 8 HUD elements; ESC closes and restores input. |
| **Advanced Crosshair Editor** | Interactive in-game editor with 4 styles, 11-color palette, size/gap/thickness/opacity sliders, outline/dot/pulse toggles, live preview, reset/close and immediate local CVAR persistence; no aim assistance. |
| **Network Optimization 2.0** | Reliable reply rate limit and bounded non-essential effect budget; engine snapshot rate/netcode untouched. |
| **Advanced Crash Protection** | Per-phase `[PARAZIT-CRASH]` intermission diagnostics, guarded transition ordering and maxclient/null/sorted-client hardening. Historical production signal 11/exit 139 root cause remains unconfirmed. |

---

## Real 4.2.0 in-game screenshots

All images below are **REAL SCREENSHOTS** captured with the official reference
client **ET Legacy 2.86.2** (1280x720) against an isolated PARAZIT-Mod 4.2.0
server. Provenance and capture notes are in
[docs/images/4.2.0/SOURCES.md](docs/images/4.2.0/SOURCES.md). The older
`docs/images/4.2.0/01-*.svg` ... `06-*.svg` files are archived programmatic
concept illustrations explicitly labeled MOCKUP and are not presented as
gameplay evidence.

| 1. Play of the Game cinematic | 2. Kill Cam 3.0 attacker view |
| --- | --- |
| ![REAL SCREENSHOT: Play of the Game cinematic](docs/images/4.2.0/real-420-play-of-the-game.png) | ![REAL SCREENSHOT: Kill Cam 3.0 cinematic](docs/images/4.2.0/real-420-kill-cam-3.png) |
| **3. Standard scoreboard (preserved 3.2.6 layout)** | **4. Advanced Scoreboard - Teamwork page** |
| ![REAL SCREENSHOT: Standard scoreboard](docs/images/4.2.0/real-420-scoreboard-standard.png) | ![REAL SCREENSHOT: Advanced scoreboard Teamwork page](docs/images/4.2.0/real-420-scoreboard-teamwork.png) |
| **5. Advanced Scoreboard - Progression page** | **6. Interactive HUD Editor** |
| ![REAL SCREENSHOT: Advanced scoreboard Progression page](docs/images/4.2.0/real-420-scoreboard-progression.png) | ![REAL SCREENSHOT: Interactive HUD Editor](docs/images/4.2.0/real-420-hud-editor.png) |
| **7. Advanced Crosshair Editor** | **8. Team-only Advanced Medic indicators** |
| ![REAL SCREENSHOT: Advanced Crosshair Editor](docs/images/4.2.0/real-420-crosshair-editor.png) | ![REAL SCREENSHOT: Advanced Medic wounded indicators](docs/images/4.2.0/real-420-medic-indicators.png) |
| **9. Dynamic Battlefield rain on Oasis** | **10. Weapon Statistics HUD overlay** |
| ![REAL SCREENSHOT: Dynamic Battlefield rain](docs/images/4.2.0/real-420-dynamic-battlefield.png) | ![REAL SCREENSHOT: Weapon Statistics HUD](docs/images/4.2.0/real-420-weapon-stats-hud.png) |
| **11. Limbo ESC fix - first ESC closes Limbo** | **12. Limbo ESC fix - second ESC opens Main Menu** |
| ![REAL SCREENSHOT: Limbo closed by first ESC](docs/images/4.2.0/real-420-limbo-esc-closed.png) | ![REAL SCREENSHOT: preserved Main Menu after second ESC](docs/images/4.2.0/real-420-limbo-main-menu.png) |

---

## Limbo Menu ESC fix

The mandatory 4.2.0 input regression is fixed without changing the Limbo design
or globally intercepting ESC:

- **Root cause:** a 4.2.0 per-frame block in `src/cgame/cg_view.cpp` cleared
  `KEYCATCH_CGAME` for every non-editor cgame event, so the Limbo Menu
  (`CGAME_EVENT_GAMEVIEW`) never received mouse/keyboard events.
- **Fix:** catcher maintenance now applies only while the HUD or Crosshair
  editor is active, and `CG_LimboPanel_KeyHandling()` in
  `src/cgame/cg_limbopanel.cpp` explicitly closes Limbo on `K_ESCAPE && down` by
  switching cgame to `CGAME_EVENT_NONE`.
- **Verified with ET Legacy 2.86.2:** first ESC closes Limbo to the game view,
  second ESC opens the preserved Main Menu, third ESC returns to gameplay;
  repeated ESC is safe, the `l` toggle still works, no team/class changes occur,
  and editor ESC closes restore input. Original 3.2.6 menu/Limbo/main-menu assets
  remain protected by the 46-file UI manifest test.

---

## Competitive progression and gameplay

- `!mastery [weapon]`, `!mastery`, `!classmastery`, `!prestige`, `!titles [set <key>|clear]` and `!daily` are private controls that work even when AI is disabled; `!specauto`/`!cinematic` resume cinematic spectator auto-follow for spectators.
- Progression is stored additively in SQLite schema v4 (`weapon_mastery`, `class_mastery`, `daily_login`, `player_titles`, `personal_match_reports`) with automatic migration from schema v3; existing users, XP, ranks and stats are preserved.
- Anti-farm rejects self-kills, warmup/spectator events, same-team kills, bot-involved kills unless `g_parazitMasteryBotProgress 1`, repeated victim pairs and artificial class-utility repetition. Daily rewards are cosmetic and never paid, random or gambling-based.
- Titles are earned only; protected names such as admin/rcon/owner/server are rejected; display sanitization strips control characters and ET color codes.

## Match experience and client HUD

- Full-screen Play of the Game cinematic replay (skip with `parazit_potg_skip`/ESC) and Kill Cam 3.0 modes 1-3 with attacker/victim perspective (`cg_parazitKillCamPerspective`, `parazit_killcam_view`, skip via `parazit_killcam_skip`/ESC).
- Match timeline events and `!timeline`; `!report` live/stored personal report; `!scoreboard [standard|combat|accuracy|teamwork|progression]`.
- Graphical Advanced Scoreboard pages via `cg_parazitAdvancedScoreboard 1` and `scoreboardPage`; the standard page keeps the preserved stock layout and all pages are 64-player safe.
- Client overlay/editor CVARs: `cg_parazitWeaponStatsHUD`, `cg_parazitWeaponStatsHUDX/Y/Scale/Opacity/Align`, `cg_parazitHudEditor` (`parazit_hudedit`), `cg_parazitCrosshairEditor` (`parazit_crosshairedit`), `cg_parazitCrosshairOutline/Dot/Gap/Thickness/Style`, `cg_parazitDamageDirectionStyle/Scale/Fade`, `cg_parazitSuppressionScale`, `cg_parazitMedicIndicators`, `cg_parazitKillCamExtended/SlowMo/Skip/Perspective/Cinematic`, `cg_parazitPotgCinematic/Skip`, `cg_parazitSpectatorSmoothing`.
- Weapon HUD data is sent only when both `g_parazitWeaponStatsHUD 1` and `cg_parazitWeaponStatsHUD 1` are enabled and the player is authenticated with recorded stats. Client-visible percentage text uses `pct` labels because ET Legacy sanitizes `%` in server-to-client command text.

## Operations, performance and web statistics

- `g_parazitCrashProtection 1` (default) logs `[PARAZIT-CRASH]` BeginIntermission enter/exit phase lines and guards transition ordering; it does not claim a confirmed historical signal 11/139 root-cause fix.
- `g_parazitPerformanceMonitor 1` logs bounded `[PARAZIT-PERF]` summaries and threshold warnings; `g_parazitWebStatsAdvanced 1` writes escaped `parazit-webstats.html` and `.json` every 15 seconds.
- `webadmin.py` serves the snapshots publicly read-only at `/stats` and `/stats.json` with a 2 MB cap, `Cache-Control: no-store` and strict CSP/nosniff/frame-deny headers; the JSON includes server, players, leaders, weapon_mastery, class_mastery, profiles, matches, history and performance data.
- `g_parazitNetworkOptimization 1` applies a 20/s reliable reply cap and configurable non-essential effect budget without altering ET engine snapshots.
- Dynamic battlefield sends `parazitBattlefield` plans; rain/snow density and quality, fog/haze overlay, drifting smoke/haze, lightning, local 2D thunder/ambient sound and light transitions apply through existing ET facilities. Engine `trap_R_SetGlobalFog` is intentionally not called because it crashed ET Legacy on map transitions; map-owned fog remains intact.

---

## What's New in 4.1.1

**PARAZIT-Mod 4.1.1 - Advanced AI & Funny Experience** extends the 4.1.0 local
AI infrastructure and Funny Bot without changing gameplay balance, bot aim,
navigation, weapons, XP, rewards or existing server security.

| Area | 4.1.1 highlights |
| --- | --- |
| **Language fix** | Corrected Funny Bot AI language indexing (`0` off, `1` EN, `2` RO, `3` HU, `4` PL, `5` mixed) across deterministic Funny Bot, ambient AI chat, conversations, AI Commentator, emotional reactions, rivalries/arguments, tactical and intermission output. |
| **Automatic language detection** | Local heuristics for EN/RO/HU/PL/DE/FR/IT/ES on every conversational command (`!ai`, `!ask`, `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout`). Romanian and Hungarian work without diacritics; per-player remembered language; optional explicit prefixes preserved; no extra LLM call. |
| **Full Profanity AI** | Unified `g_parazitAIProfanityMode` (0 clean, 1 mild, 2 strong, 3 mixed), `g_parazitAIProfanityChance` (0-100) and `g_parazitAIProfanityScope` (127 all: classic Funny Bot, bot conversations, commentator, assistant, reactions, tactical, intermission). Deterministic enforcement at 100%, factual data/CVAR/commands preserved, legacy CVAR behavior unchanged unless opted in. |
| **Personalities & emotions** | Ten conversational personalities (Friendly, Aggressive, Sarcastic, Funny, Tactical, Nervous, Arrogant, Calm, Competitive, Raging), per-bot randomizer, emotional Gavrila voice bias, sarcasm/rage/friendly modes. |
| **Funny AI events** | Revenge Talk, Camper Hunter, Noob Detector, Lucky Kill, Betrayal, Rage Quit Simulation (text only), Celebration and Sound Reaction with individual switches, chance and cooldown. |
| **Commentator Advanced** | First Blood, multikills, revenge, kill streaks, objective captures, dynamite plant/defuse, failed objectives, friendly fire, funny deaths, comebacks, last-minute wins, Player of the Match and funny match summary based on real server stats during the 60-second intermission. |
| **Assistant commands** | `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout`, response styles 0-5, instant local answers and adaptive CPU/load protection. |
| **Configuration** | `parazit.cfg` rebuilt with dedicated AI sections, per-CVAR descriptions/defaults/ranges/dependencies/performance notes and six example configurations (Clean AI, Romanian Funny AI, Romanian FULL PROFANITY, Multilingual AI, Low Resource AI, Full Features AI). |
| **HUD** | Approved PARAZIT AI banner preserved: top-right, reduced 0.70 scale, hides 60 seconds after map start, configurable duration/fade, resets on map restart, 4:3/16:9/ultrawide compatible. |
| **Documentation** | README redesign, Wiki sync, CHANGELOG, CVAR and command references, AI/Funny Bot guides and validation evidence. |

---

## Advanced AI feature presentation

> **Image labeling:** the presentation images in `docs/images/4.1.1/` are
> **original programmatic promotional illustrations / mockups** created for this release.
> They are clearly labeled as artwork and are **not** presented as test evidence. Real in-game captures (when available) are labeled
> **REAL SCREENSHOT** in the [in-game screenshot gallery](#in-game-screenshot-gallery).

| 1. PARAZIT AI Game Assistant | 2. Automatic multilingual AI |
| --- | --- |
| ![Illustration: PARAZIT AI Game Assistant](docs/images/4.1.1/01-ai-assistant.png) | ![Illustration: automatic language detection](docs/images/4.1.1/02-language-detection.png) |
| **3. FULL PROFANITY AI** | **4. Funny Bot AI** |
| ![Illustration: FULL PROFANITY AI](docs/images/4.1.1/03-full-profanity-ai.png) | ![Illustration: Funny Bot AI](docs/images/4.1.1/04-funny-bot-ai.png) |
| **5. AI personalities and emotions** | **6. Dynamic rivalries and revenge** |
| ![Illustration: AI personalities and emotions](docs/images/4.1.1/05-personalities-emotions.png) | ![Illustration: rivalries and revenge](docs/images/4.1.1/06-rivalries-revenge.png) |
| **7. AI Live Match Commentator** | **8. Tactical AI Commander** |
| ![Illustration: live match commentator](docs/images/4.1.1/07-live-commentator.png) | ![Illustration: tactical AI commander](docs/images/4.1.1/08-tactical-commander.png) |
| **9. AI Player Statistics** | **10. Funny Intermission and Match Awards** |
| ![Illustration: player statistics](docs/images/4.1.1/09-player-statistics.png) | ![Illustration: intermission and awards](docs/images/4.1.1/10-intermission-awards.png) |
| **11. Local Hybrid AI architecture** | **12. AI Performance and CPU optimization** |
| ![Illustration: local hybrid AI architecture](docs/images/4.1.1/11-local-hybrid-architecture.png) | ![Illustration: AI performance and CPU optimization](docs/images/4.1.1/12-ai-performance.png) |

---

## Automatic Language Detection

- **Supported languages:** Romanian, Hungarian, English, Polish, German, French, Italian, Spanish.
- **Local heuristics, no extra LLM request, no external service.**
- **No diacritics required:** `care este cea mai buna clasa` (RO), `szia mit mondtam` (HU), `jaki jest najlepszy dowcip` (PL).
- **Remembered player language:** confident detection updates that player's isolated slot language; short/ambiguous/mathematical questions reuse it; disconnect clears it.
- **Natural switching:** ask in another language and the reply follows it.
- **Fallback:** `g_parazitAILanguageFallback` (`2` = Romanian by default).
- **Backward compatible explicit prefixes:** `!ai ro ...`, `!ai en ...`, `!ai hu ...`, `!ai pl ...`, `!ai de ...`, `!ai fr ...`, `!ai it ...`, `!ai es ...`.
- **Cache and fallback aware:** language is part of every cache key; deterministic calculator, role, memory, fallback and instant command answers match the detected language.
- **Technical data unchanged:** CVAR names, commands, URLs and literal values are never translated or altered.

## FULL PROFANITY AI

```cfg
set g_parazitAIProfanityMode "3"      // 0 clean, 1 mild, 2 strong, 3 mixed
set g_parazitAIProfanityChance "100"  // every eligible reply, 0-100
set g_parazitAIProfanityScope "127"   // all systems
```

Scope bitmask: `1` classic Funny Bot, `2` AI-generated bot conversations,
`4` AI Commentator, `8` AI Assistant/player questions, `16` kill/death/revenge/
emotional reactions, `32` tactical/objective commentary, `64` end-game and
intermission commentary; `127` = all.

- Deterministic lightweight enforcement: at 100% every eligible conversational
  reply contains at least one appropriate localized swear word, with no second
  LLM request.
- Examples: `Cat face 2+2?` -> `Patru, in pula mea!`; tactical/class advice,
  jokes, statistics, commentary and bot conversations keep the factual answer
  correct and add a natural localized interjection.
- Safety: no identity-based slurs, no real-world threats; literal commands,
  code, CVAR names, URLs and technical information are preserved.
- **Backward compatibility:** compiled default `g_parazitAIProfanityMode "0"`
  means existing configurations keep the legacy `g_parazitFunnyBotProfanity`
  and `g_parazitFunnyBotProfanityChance` behavior and nothing new is enabled
  automatically. The "Romanian FULL PROFANITY" example opts in explicitly.

## Funny Bot, personalities and emotions

- **Fix:** Funny Bot AI ambient language indexing now matches the documented
  CVAR (`0` off, `1` English, `2` Romanian, `3` Hungarian, `4` Polish, `5` mixed).
- **Ten AI personalities** (Friendly, Aggressive, Sarcastic, Funny, Tactical,
  Nervous, Arrogant, Calm, Competitive, Raging) available with
  `g_parazitAIPersonalities`, optionally randomized per round
  (`g_parazitAIPersonalityRandomizer`), with sarcasm
  (`g_parazitAISarcasm`), rage (`g_parazitAIRageMode`), friendly
  (`g_parazitAIFriendlyMode`) and emotional existing Gavrila voice bias
  (`g_parazitAIEmotionalVoice`). They influence chat style, profanity intensity
  within configured limits, reactions, rivalries, conversations and sound
  selection. No sound ID is invented; only existing `commands.db`/Gavrila packs.
- **Funny AI events:** Revenge Talk, Camper Hunter, Noob Detector, Lucky Kill,
  Betrayal/Friendly Fire, Rage Quit Simulation (chat only, never disconnects or
  removes bots), Celebration and Sound Reaction - driven by real gameplay
  events, individually configurable (`g_parazitAIEvent*`), chance-limited
  (`g_parazitAIEventChance`) and cooldown-limited (`g_parazitAIEventCooldown`).
- All 4.0.5 Funny Bot features remain: 2400 original messages, 16 nickname
  personalities, memory/rivalries, emotions, 400 contextual conversations,
  119 colored names, Play Dead, Gavrila voices and safe public commands.

## AI Commentator Advanced

Enabled by `g_parazitAICommentator` plus `g_parazitAICommentatorLive`. Reacts to
real events only: First Blood, multikills, revenge, kill streaks, objective
captures, dynamite planting/defusing, failed objectives, friendly fire, funny
deaths, comebacks, close matches, last-minute victories and match results.
During the 60-second intermission it announces the **Player of the Match** and
a **funny match summary** grounded in actual kills/objectives/scores, spaced by
`g_parazitAICommentatorCooldown`, without overlapping or breaking existing
awards or replay cameras. Individual toggles: `g_parazitAICommentatorHype`,
`g_parazitAICommentatorFails`, `g_parazitAICommentatorComeback`,
`g_parazitAICommentatorPotm`, `g_parazitAICommentatorSummary`.

## AI Game Assistant commands

| Command | Function |
| --- | --- |
| `!ai` / `!ask` | General, factual, mathematical and tactical questions (automatic language detection) |
| `!aihelp` | Complete command and topic help |
| `!aicvar`, `!aibind`, `!aiconfig` | Public CVAR, key bind and configuration guidance |
| `!aiobjective`, `!aimap`, `!aifunny` | Live own-team objectives, map objectives, Funny Bot help |
| `!aijoke` | Localized joke |
| `!airoast` | Funny roast using the player's real session stats |
| `!aistats` | Kills, deaths, K/D and score analysis |
| `!airank` | Current rank number and skill points explanation |
| `!aitactic` | Tactical recommendations for the current map/team |
| `!aistory` | Funny story about the current match using real map/score |
| `!aibot` | Explains a bot's personality |
| `!aimatch` | Current match analysis (map, score, time, objectives, players) |
| `!aiabout` | PARAZIT AI 4.1.1 information |

Response styles: `g_parazitAIStyle` `0` Normal, `1` Friendly, `2` Funny,
`3` Sarcastic, `4` Tactical, `5` Aggressive. Profanity is configured
independently. Replies are private (`tchat`), rate limited, never execute
player commands and never expose passwords, RCON, private keys or restricted
admin data.

## Local AI performance benchmarks

Same hardware (Debian 13, Intel i7-3770, 2 CPU threads, Qwen3 llama.cpp
CPU-only, thinking disabled, same request set) measured against the published
4.1.0 baseline:

| Metric | 4.1.0 baseline | 4.1.1 |
| --- | --- | --- |
| Local model recommendation | Qwen3-1.7B Q4_K_M (live 1.69-3.83 s EN; RSS ~1.34 GiB) | Qwen3-1.7B Q4_K_M unchanged; Qwen3-4B optional |
| Deterministic instant answers (`!aijoke`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout`, math, memory, facts) | no local LLM | < 1 ms local game-thread CPU, zero model load |
| Language detection | keyword heuristic EN/RO/HU/PL | local EN/RO/HU/PL/DE/FR/IT/ES heuristics, no LLM request |
| Ambient AI while worker busy | queued | skipped under load (`g_parazitAILoadProtection`) |
| Additional CPU threads / services / models | 0 | 0 |
| Model RAM (Qwen3-1.7B Q4_K_M) | ~1.34 GiB RSS | unchanged |
| AI extras RAM (rules, caches, language memory) | bounded | bounded fixed-size arrays (few KB) |

Full 4.1.0/4.1.1 staging benchmark JSONL and server telemetry are stored in
the validation evidence and summarized in
[docs/AI_411_FEATURES.md](docs/AI_411_FEATURES.md) and
[TEST_REPORT_4.1.1.md](TEST_REPORT_4.1.1.md). Measured numbers are updated only
from real runs; unperformed measurements are marked NOT TESTED.

## In-game Screenshot Gallery

### 4.1.1 real in-game captures (ET Legacy 2.86.2)

Real screenshots captured during validation are added here with the
**REAL SCREENSHOT** label. If a capture was not possible on the validation
host it is not fabricated and the gap is documented in
[TEST_REPORT_4.1.1.md](TEST_REPORT_4.1.1.md).

**REAL SCREENSHOT - ET Legacy 2.86.2 on physical Debian 13 staging (1280x720):**
clean top-right PARAZIT AI HUD panel after map change (`GAME ASSISTANT - HELP`,
wordmark, no overlap with the PRZ crest watermark or round timer):

![REAL SCREENSHOT: PARAZIT AI HUD top-right on staging](docs/images/4.1.1/real-411-hud.jpg)

**REAL SCREENSHOT - intermission on staging:** AIHuman intermission profile,
match story and Funny Bot recap/chat lines from the live session:

![REAL SCREENSHOT: intermission intermission profile and match story](docs/images/4.1.1/real-411-intermission.jpg)

Additional staging evidence captured in
`C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-VALIDATION-EVIDENCE\staging-411-etconsole.log`:
live masked-profane assistant answers (Romanian `!aiabout`, math `10*10`,
Italian joke), AIHuman style/profanity lines, FunnyBot ambient `AI_CHAT`
(English language CVAR fix), `AI_EVENT` reactions (camper_hunter, betrayal,
lucky_kill, sound_reaction, celebration) and `AI_COMMENTARY` lines (dynamite,
friendly fire, multikill, revenge). Items not captured live are recorded as
NOT TESTED in [TEST_REPORT_4.1.1.md](TEST_REPORT_4.1.1.md).

### Preserved 4.0.0 in-game captures

Existing valid screenshots are preserved in
[`docs/images/4.0.0/screenshots`](docs/images/4.0.0/screenshots):
performance FPS overlay, dynamic weather (snow/rain), HD hitmarker, spectator
overlay, moving lean hitboxes, Last Stand, Last Man Standing, classic menus,
player profile, competitive commands, redesigned help, campaign objectives
(Radar/Oasis/Goldrush), ET 2.60b compatibility, 64-slot stress and web admin
dashboard screenshots.

## Complete gameplay features (preserved from 2.x, 3.x and 4.x)

- **Core:** original 3.2.6 menus/interface, Objective/Campaign gameplay,
  64-player support, Omni-Bot integration, XP save, player profiles, ranks,
  medals, challenges, clans, ranked/ELO, map voting and population rotation.
- **Gameplay extensions:** Parazit bleeding/revive/CPR, body drag, ammo drop,
  grenade kick, Play Dead, live uniform stealing, helmet restoration,
  underwater syringe/pliers, landmine timeout, fixed physics, weapon scripts,
  dynamic weather, ghost/banana/dance modes, karma kill, epic fail, serial
  victim, first blood, bounty, revenge, killstreak/squad XP, antirush, shock,
  destructibles, LMS and advanced HUD configuration.
- **Funny Bot:** 2400 localized messages, 16 nickname personalities, memory,
  rivalries, emotions, conversations, Gavrila voices, Play Dead, custom public
  commands and sounds from separate external media packages.
- **AI:** local CPU llama.cpp Qwen3 assistant, optional Qwen3-4B/Ollama
  fallback, automatic language detection, scoped profanity, 20 AIHuman systems,
  advanced commentator, AI events, HUD, 4.1.1 assistant commands.
- **Security/admin:** PRZAC anti-cheat, protection modules, VPN blocker,
  SQLite audit/statistics, Discord export, live web admin, crash supervisor,
  backup/restore and permission-checked administration.
- **Historical removals preserved:** Panzerschreck and retired launcher assets,
  Bullet Whizz, Landmine/Bangalore cameras, Gun Game, Zombie Mode; reserved
  identifiers are never re-enabled.

## Platform compatibility

| Platform | Artifacts |
| --- | --- |
| Windows | 32-bit x86 and 64-bit x64 MSVC builds, ET Legacy and original ET 2.60b compatibility code |
| Linux | x86, x86_64, ARM64 native server modules and packages (glibc/musl) |
| macOS | Intel and Apple Silicon universal package |
| Android | arm64, x86, x64 |
| WebAssembly | cgame, ui and game modules |

Original ET 2.60b compatibility code is preserved; live validation in 4.1.1
uses ET Legacy 2.86.2 and ET 2.60b is documented as not physically re-tested.
The 21 missing Gavrila WAV paths remain a documented external-media limitation
(text displays; no fabricated or remapped audio).

## Installation and configuration

1. Download the latest release package for your platform and verify
   `SHA256SUMS.txt`.
2. Install the official PARAZIT PK3/mod files; keep external media packages
   `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` separate and unchanged.
3. Copy `parazit.cfg` into the server `parazit` directory, review the dedicated
   AI sections and choose one of the six 4.1.1 AI examples or one of the four
   4.2.0 example blocks (Standard Competitive, Full Experience, Low Resource,
   Competitive Scrim) at the bottom of the file.
4. For local AI chat install the CPU-only llama.cpp runtime and Qwen3-1.7B
   Q4_K_M model as described in [docs/AI_RUNTIME.md](docs/AI_RUNTIME.md); keep
   the endpoint on `127.0.0.1`.
5. Restart the server for latched AI CVARs (`g_parazitAIAssistant`,
   `g_parazitAIChat`, `g_parazitAILlamaPort`). Never expose the AI endpoint
   publicly.

Quick examples:

```cfg
// Clean AI
set g_parazitAIProfanityMode "0"
set g_parazitAIStyle "0"

// Romanian FULL PROFANITY
set g_parazitFunnyBotLanguage "2"
set g_parazitAIProfanityMode "3"
set g_parazitAIProfanityChance "100"
set g_parazitAIProfanityScope "127"
```

Full CVAR metadata: [docs/AI_411_FEATURES.md](docs/AI_411_FEATURES.md),
[docs/SERVER_CVARS.md](docs/SERVER_CVARS.md), [parazit.cfg](parazit/parazit.cfg).

## What's New in PARAZIT-Mod 4.0.0

The complete 4.0.0 release history (advanced gameplay, 64-slot stability,
PRZAC, admin, web and Discord systems) is preserved in the repository docs and
[4.0.0 Visual Overview](docs/VISUAL_OVERVIEW_4_0_0.md). PARAZIT-Mod 4.1.1 keeps
every gameplay feature and screenshot from 2.x, 3.x and 4.x unless explicitly
listed as a historical removal.

## Performance & Stability

Server frame performance, AI zero-blocking async design, bounded queues,
compact prompts, response caching, memory stability and crash supervision are
documented in [PERFORMANCE_REPORT.md](PERFORMANCE_REPORT.md) and
[docs/AI_RUNTIME.md](docs/AI_RUNTIME.md). 4.1.1 adds no CPU thread and no
new service; deterministic answers avoid model inference entirely.

## Network Optimization

PARAZIT antiwarp, reconnect window, rate/lag controls, VPN blocker and the
HTTP transport safety (loopback only, no redirects, no proxy) remain active.
Local AI never opens a public port.

## Server Memory Stability

Bounded fixed-size AI state, existing SQLite persistence and LevelDB stability
controls remain unchanged. The recommended Qwen3-1.7B Q4_K_M model uses about
1.34 GiB RSS versus ~2.69 GiB for Qwen3-4B; only one model is loaded at a time.

## Security & PRZAC Protection

PRZAC anti-cheat, forced CVAR rules, module/memory scans, screenshot
verification, permission-checked admin, private config separation and
fail-closed AI output validation are preserved. See [docs/PRZAC.md](docs/PRZAC.md)
and [SECURITY.md](SECURITY.md).

## Gameplay Features

All 2.x/3.x/4.x gameplay systems remain available: Objective/Campaign modes,
weapon and class balance, bleeding/revive, CPR, Play Dead, ammo drop, body
drag, grenade kick, dynamic weather, karma/epic fail/serial victim/first
blood/bounty/revenge, killstreak/squad XP, antirush, LMS, MapVote rotation and
the full Funny Bot chat/audio/command system.

## Player Progression & Competitive Systems

XP save, profiles, rank, medals, awards, daily/weekly challenges, ELO,
seasons, clans and persistent statistics remain intact and are documented in
[docs/CONFIGURATION_GUIDE.md](docs/CONFIGURATION_GUIDE.md).

## Discord Integration

Optional Discord webhook event export remains opt-in and configured in
`server-private.cfg`; no credentials are shipped in the public template.

## Live Web Admin

The existing authenticated web admin panel and dashboard are preserved; no
new web admin or model-issued admin action was added in 4.1.1.

## Multi-Platform Compatibility

Windows x86/x64, Linux x86/x64/ARM64 (glibc/musl), macOS Intel/Apple Silicon,
Android and WebAssembly builds continue through the existing CI matrix.

## Downloads & Documentation

Release packages, `SHA256SUMS.txt`, documentation archives and server
configuration examples are published with the GitHub Release. Full guides are
indexed in [Documentation and Wiki](#documentation-and-wiki).

## Documentation and Wiki

- [AI 4.1.1 Features & CVAR guide](docs/AI_411_FEATURES.md)
- [AI Assistant](docs/AI_ASSISTANT.md) &bull; [AI Runtime](docs/AI_RUNTIME.md) &bull; [AI Hybrid](docs/AI_HYBRID.md) &bull; [AI Ollama](docs/AI_OLLAMA.md) &bull; [Human AI](docs/HUMAN_AI.md)
- [Funny Bot](docs/FUNNY_BOT.md) &bull; [Server CVARs](docs/SERVER_CVARS.md) &bull; [Client CVARs](docs/CLIENT_CVARS.md) &bull; [CVAR History](docs/CVAR_HISTORY.md) &bull; [Command Reference](parazit_commands_reference.md)
- [Configuration Guide](docs/CONFIGURATION_GUIDE.md) &bull; [Server Setup](docs/SERVER_SETUP.md) &bull; [Game Modes](docs/GAME_MODES.md) &bull; [PRZAC](docs/PRZAC.md)
- [Changelog](CHANGELOG.md) &bull; [4.1.1 Test Report](TEST_REPORT_4.1.1.md) &bull; [Release Notes 4.1.1](docs/RELEASE_NOTES_4.1.1.md)
- [Wiki](https://github.com/gavrila/PARAZIT-Mod/wiki) (synced from the same canonical docs)
- Previous versions: [4.1.0 validation](docs/development/4.1.0-status.md), [4.0.5 Funny Bot](docs/FUNNY_BOT.md), [4.0.4 checkpoint](docs/development/4.0.4-status.md), [4.0.0 visual overview](docs/VISUAL_OVERVIEW_4_0_0.md), [3.2.6 preserved history](docs/DEVELOPMENT_ARCHIVE.md)

## Credits

- Original PARAZIT-Clan identity, logo and branding preserved: **{PRZ}Gavrila** / PARAZIT-Clan.
- Wolfenstein: Enemy Territory and ET Legacy communities, Omni-Bot, NoQuarter, Jaymod, Xmod, N!tmod and upstream open-source projects acknowledged in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
- Local AI runtime: llama.cpp (MIT), Qwen3 model family (Apache-2.0), optional loopback Ollama fallback.
- All gameplay licenses and external media notices remain documented in the repository; no bundled third-party media was added in 4.1.1.
