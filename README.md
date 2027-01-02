## 4.2.1 development preview

**Development candidate — not published Stable.** The
[4.2.1 development candidate](https://github.com/gavrila/PARAZIT-Mod/pull/38)
(checkpoint `b28f28e`) includes the original WW2 mission dossier, 116
illustrative map previews, cleaned objectives and a chronological,
comment-free server configuration (617 active settings, no duplicates).
The public profile uses Extreme AI language (level 4, mode 2, scope 127,
chance 100) with reduced conversation frequency and preserves the configured
profile values. The candidate also includes a seven-category message HUD
editor, HTTP download FPS boost, expanded snapshot XP, campaign diagnostics
(`parazit_campaigncheck`) and animation/particle/stability fixes.

Final isolated Windows validation on ET:Legacy 2.86.2 with 12 Omni-Bot 0.93
bots (6/6) and a connected real client passed a 16-minute stability run,
`radar -> goldrush-gals -> oasis`, `map_restart`, full server restart, SQLite
`quick_check=ok`, PRZAC initialization, the required performance/network/AI
diagnostic commands and the documented Funny Bot behavior. Windows x86 and
x64 Release builds completed with zero warnings; all 27 PR #38 GitHub Actions
checks at `b28f28e` passed. See the [validation report](TEST_REPORT_4.2.1.md),
[known issues](KNOWN_ISSUES.md) and
[configuration version order](docs/PARAZIT_CFG_VERSION_ORDER.md).

Stable publication is withheld: the source provenance audit remains
`REVIEW REQUIRED` for the exact Omni-Bot interface imports and 4.2.1 has no
maintainer Stable approval. The latest Stable release remains 4.2.0, separate
from this development preview. The artwork below is a design asset, not a
live game screenshot.

<img src="pak/gfx/parazit/briefing/dossier.jpg" alt="PARAZIT WW2 mission dossier artwork">

The latest stable release remains separate.

<p align="center">
  <img src="docs/images/4.0.0/parazit-logo.png" width="210" alt="Original PARAZIT-Clan emblem logo">
</p>

<p align="center">
  <img src="docs/images/4.2.0/promo-banner.jpg" alt="PARAZIT-MOD 4.2.0 - Tactical Interactions &amp; Extreme AI (promotional artwork)">
</p>

<h1 align="center">PARAZIT-MOD 4.2.0</h1>
<h3 align="center">TACTICAL INTERACTIONS &amp; EXTREME AI</h3>
<p align="center"><strong>LOCAL AI &bull; HUMAN-LIKE BOTS &bull; WOLFENSTEIN: ENEMY TERRITORY</strong></p>

<p align="center">
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/latest"><img src="https://img.shields.io/github/v/release/gavrila/PARAZIT-Mod?label=stable&color=ffc857" alt="Latest stable release"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/actions/workflows/build-multiplatform.yml"><img src="https://img.shields.io/github/actions/workflow/status/gavrila/PARAZIT-Mod/build-multiplatform.yml?branch=main&label=cross-platform%20build&color=57d68d" alt="Cross-platform build status"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/latest"><img src="https://img.shields.io/badge/download-latest%20stable%20release-orange" alt="Download latest stable release"></a>
  <img src="https://img.shields.io/badge/PARAZIT--Mod-4.2.0-red" alt="Version 4.2.0">
  <img src="https://img.shields.io/badge/AI-local%20CPU%20only-2f81f7" alt="Local CPU-only AI">
  <img src="https://img.shields.io/badge/license-GPLv3%20%2F%20CC%20BY%204.0-blue" alt="License">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-Windows%20x86%20%7C%20x64-0078d4" alt="Windows x86 and x64">
  <img src="https://img.shields.io/badge/platform-Linux%20x86%20%7C%20x64%20%7C%20ARM64-f6c343" alt="Linux x86, x64 and ARM64">
  <img src="https://img.shields.io/badge/platform-macOS%20Intel%20%7C%20Apple%20Silicon-lightgrey" alt="macOS Intel and Apple Silicon">
  <img src="https://img.shields.io/badge/platform-Android%20arm64%20%7C%20x86%20%7C%20x64-3ddc84" alt="Android">
  <img src="https://img.shields.io/badge/platform-WebAssembly%20cgame%20%7C%20ui%20%7C%20game-654ff0" alt="WebAssembly">
</p>

> **4.2.0 release candidate:** **PARAZIT-Mod 4.2.0 - Tactical Interactions & Extreme AI**. Live testing waived by the maintainer; automated build results are recorded in [TEST_REPORT_4.2.0.md](TEST_REPORT_4.2.0.md).
> Recommended local model: **Qwen3-1.7B Q4_K_M** on the CPU-only llama.cpp runtime
> (Qwen3-4B Q4_K_M remains a configurable quality alternative; never loaded
> simultaneously). Official live validation client: **ET Legacy 2.86.2**.
> Original ET 2.60b compatibility code is preserved but ET 2.60b was not
> physically re-tested in this version (no PASS claimed).

> **Local, free and private:** no cloud API, no API keys, no paid subscription
> and no new AI service are required. The assistant and Funny Bot run on the
> existing game server with the existing CPU thread configuration.

<p align="center">
  <a href="#whats-new-in-420"><b>What's New</b></a> &bull;
  <a href="#advanced-ai-feature-presentation"><b>AI Features</b></a> &bull;
  <a href="#automatic-language-detection"><b>Language Detection</b></a> &bull;
  <a href="#full-profanity-ai"><b>Profanity AI</b></a> &bull;
  <a href="#funny-bot-personalities-and-emotions"><b>Funny Bot</b></a> &bull;
  <a href="#ai-commentator-advanced"><b>Commentator</b></a> &bull;
  <a href="#ai-game-assistant-commands"><b>Commands</b></a> &bull;
  <a href="#local-ai-performance-benchmarks"><b>Benchmarks</b></a> &bull;
  <a href="#in-game-screenshot-gallery"><b>Screenshots</b></a> &bull;
  <a href="#installation-and-configuration"><b>Install</b></a> &bull;
  <a href="#documentation-and-wiki"><b>Docs &amp; Wiki</b></a>
</p>

---
## What's New in 4.2.0

Built on 4.1.1 Stable: 28 tactical icons with role-based visibility, Advanced Player Shove and Player Kick, eight-language Extreme AI, persistent SQLite player memory, multilingual welcome and combat reactions. Standard weapons, knife, existing akimbo and class loadouts are preserved.

The banner is original promotional artwork, not a gameplay screenshot. See [release notes](RELEASE_NOTES_4.2.0.md) and [validation status](TEST_REPORT_4.2.0.md).

## Download latest stable release

| Package | Purpose |
| --- | --- |
| [Latest GitHub Release](https://github.com/gavrila/PARAZIT-Mod/releases/latest) | Official Windows/Linux/macOS/Android/WebAssembly builds, server configs, documentation, PK3 and `SHA256SUMS.txt` |
| `PARAZIT-Mod-Shipped-Configuration` | Ready `parazit.cfg` with all 4.1.1 AI sections and examples |
| [docs/AI_411_FEATURES.md](docs/AI_411_FEATURES.md) | Complete 4.1.1 AI feature, CVAR and command guide |
| [docs/FUNNY_BOT.md](docs/FUNNY_BOT.md) | Funny Bot, language mapping, profanity, personalities, events |
| [docs/AI_ASSISTANT.md](docs/AI_ASSISTANT.md) | Assistant commands, language detection, security and HUD |
| [docs/AI_RUNTIME.md](docs/AI_RUNTIME.md) | Local Qwen3 llama.cpp runtime installation and benchmarks |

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
   AI sections and choose one of the six example configurations at the bottom
   of the file.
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

## Licensing and upstream attribution

PARAZIT-Mod is an independent modification, incorporating code and adaptations
from [ET: Legacy](https://github.com/etlegacy/etlegacy) and the original
Xmod/Parazit projects. It is not an official ET: Legacy release.
The combined game code is distributed under GPLv3 with applicable Wolf ET
terms; earlier Apache 2.0 grants and independent media licenses are preserved.
See [LICENSE](LICENSE), [full GPLv3 and Wolf ET terms](LICENSES/ET-COPYING.txt),
[AUTHORS](AUTHORS), [third-party notices](THIRD_PARTY_NOTICES.md) and
[licensing and source downloads](docs/LICENSING.md).

## Credits

- Original PARAZIT-Clan identity, logo and branding preserved: **{PRZ}Gavrila** / PARAZIT-Clan.
- Wolfenstein: Enemy Territory and ET Legacy communities, Omni-Bot, NoQuarter, Jaymod, Xmod, N!tmod and upstream open-source projects acknowledged in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
- Local AI runtime: llama.cpp (MIT), Qwen3 model family (Apache-2.0), optional loopback Ollama fallback.
- All gameplay licenses and external media notices remain documented in the repository; no bundled third-party media was added in 4.1.1.
