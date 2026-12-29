# PARAZIT-Mod 4.1.1 - Advanced AI & Funny Experience

This guide documents the 4.1.1 additions on top of the 4.1.0 local AI runtime
(Qwen3-1.7B Q4_K_M recommended CPU-only llama.cpp, optional Qwen3-4B or
loopback Ollama fallback). No new model, cloud API, paid service or CPU thread
increase is required. The production server configuration and AI service are
never modified by these features.

## 1. Language detection and Fake Bot language mapping

`g_parazitFunnyBotLanguage`: `0` disabled, `1` English, `2` Romanian,
`3` Hungarian, `4` Polish, `5` mixed languages. The 4.1.0 ambient AI prompt
indexed the array one position off (English was selected for value 2 and
Romanian for value 1); 4.1.1 fixes the mapping for deterministic Funny Bot
messages, AI ambient chat, AIHuman conversations, commentator, emotional
reactions, rivalries/arguments, tactical and intermission systems.

The assistant detects the language of every conversational route locally
(`!ai`, `!ask`, `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`,
`!aistory`, `!aibot`, `!aimatch`, `!aiabout`) with lightweight heuristics and
no extra LLM request:

- Supported: English, Romanian, Hungarian, Polish, German, French, Italian, Spanish.
- Romanian and Hungarian work without diacritics (for example `multumesc`,
  `care este cea mai buna clasa`, `szia mit mondtam`).
- Each player has an isolated per-slot language memory cleared on disconnect;
  confident detection switches naturally, ambiguous/math questions reuse the
  remembered language, then `g_parazitAILanguageFallback` (default `2` Romanian).
- Explicit optional prefixes remain backward compatible: `!ai ro ...`,
  `!ai en ...`, `!ai hu ...`, `!ai pl ...`, `!ai de ...`, `!ai fr ...`,
  `!ai it ...`, `!ai es ...`.
- Cache keys include language, style and profanity settings.

| CVAR | Default | Values / range | Notes |
| --- | --- | --- | --- |
| `g_parazitAILanguageDetection` | `1` | `0` off, `1` on | Local heuristics only; no network/LLM call |
| `g_parazitAILanguageFallback` | `2` | `1` EN, `2` RO, `3` HU, `4` PL, `5` DE, `6` FR, `7` IT, `8` ES | Invalid values use English |
| `g_parazitAILanguageMemory` | `1` | `0` off, `1` on | Per-player bounded memory, cleared on disconnect |

## 2. Full Profanity AI system

Unified profanity extends every supported conversational system while keeping
the legacy `g_parazitFunnyBotProfanity`, `g_parazitFunnyBotProfanityChance` and
`g_parazitFunnyBotLanguage` behavior intact.

Precedence: when `g_parazitAIProfanityMode` is `0` (compiled and shipped
default) legacy Funny Bot profanity behavior is unchanged and no new profanity
is enabled automatically. When set to `1`-`3`, the matching
`g_parazitAIProfanityScope` bits select systems, and
`g_parazitAIProfanityChance` controls the percentage of eligible replies.
At `100` every eligible reflected reply contains at least one appropriate
localized swear word, enforced deterministically without a second LLM request.
Swear words are curated non-slur interjections appended as a clause; literal
commands, CVAR names, URLs and factual values are preserved. No identity-based
slurs or real-world threats are generated.

| CVAR | Default | Values / range | Notes |
| --- | --- | --- | --- |
| `g_parazitAIProfanityMode` | `0` | `0` clean, `1` mild, `2` strong, `3` mixed | Opt in with `1`-`3`; example FULL PROFANITY uses `3` |
| `g_parazitAIProfanityChance` | `100` | `0`-`100` percent | At `100` every eligible scoped reply is profane |
| `g_parazitAIProfanityScope` | `127` | bitmask `0`-`127` | `1` classic Funny Bot, `2` bot conversations, `4` Commentator, `8` AI Assistant/player questions, `16` kill/death/revenge/emotional reactions, `32` tactical/objective, `64` end-game/intermission |

## 3. AI personalities and emotional systems

Ten conversational personalities (Friendly, Aggressive, Sarcastic, Funny,
Tactical, Nervous, Arrogant, Calm, Competitive, Raging) decorate AIHuman bot
lines and influence profanity bias within configured limits, emotional outlet
and (with `g_parazitAIEmotionalVoice`) existing Gavrila sound category choice.
The existing 16 Funny Bot nickname personalities remain unchanged.

| CVAR | Default | Values / range | Dependencies |
| --- | --- | --- | --- |
| `g_parazitAIPersonalities` | `0` | `0` off, `1` on | Requires an AIHuman/Funny Bot system |
| `g_parazitAIPersonalityRandomizer` | `0` | `0` stable slot persona, `1` per-round seed | `g_parazitAIPersonalities` |
| `g_parazitAIEmotionalVoice` | `0` | `0` off, `1` bias category | Existing Gavrila voices/commands.db; no invented IDs |
| `g_parazitAISarcasm` | `0` | `0`-`100` percent | `g_parazitAIPersonalities` |
| `g_parazitAIRageMode` | `0` | `0`-`100` percent | Style flavor only; never disconnects players/removes bots |
| `g_parazitAIFriendlyMode` | `0` | `0`-`100` percent | `g_parazitAIPersonalities` |

## 4. Funny AI events

Deterministic, chance/cooldown-limited reactions driven by real gameplay events:
Revenge Talk, Camper Hunter (Camper personality), Noob Detector (Noob
personality), Lucky Kill (headshot), Betrayal (friendly fire), Rage Quit
Simulation (text only, never removes a bot or disconnects a player),
Celebration (objective / kill streak) and Sound Reaction (uses existing
registered public Funny/Gavrila sounds only, never invents sound IDs).
Every event has its own switch and all default to `0`.

`g_parazitAIEventRevenge`, `g_parazitAIEventCamperHunter`,
`g_parazitAIEventNoobDetector`, `g_parazitAIEventLuckyKill`,
`g_parazitAIEventBetrayal`, `g_parazitAIEventRageQuit`,
`g_parazitAIEventCelebration`, `g_parazitAIEventSoundReaction` (`0`/`1`,
default `0`), `g_parazitAIEventChance` (`0`-`100`, default `25`),
`g_parazitAIEventCooldown` (`1000`-`300000` ms, default `15000`).

## 5. AI Commentator Advanced

Together with the existing master switches `g_parazitAICommentator` and
`g_parazitAICommentatorLive`, the commentator reacts to actual events: First
Blood, multikills, revenge, kill streaks, objective captures, dynamite planting
and defusing, failed objectives, friendly fire, funny deaths, comebacks,
close matches, last-minute swings and match result. During the 60-second
intermission it announces the Player of the Match and a funny match summary
computed from real kills/objectives/scores. Chat lines are spaced by cooldown
and never interrupt existing awards or replay cameras. No event or statistic
is invented.

`g_parazitAICommentatorLive` (`0`/`1`, default `0`), `g_parazitAICommentatorHype`,
`g_parazitAICommentatorFails`, `g_parazitAICommentatorComeback`,
`g_parazitAICommentatorPotm`, `g_parazitAICommentatorSummary` (`0`/`1`,
default `1`), `g_parazitAICommentatorCooldown` (`2000`-`60000` ms, default `8000`).

## 6. Advanced AI Game Assistant commands

| Command | Purpose |
| --- | --- |
| `!ai` / `!ask` | General/factual/tactical question with automatic language detection |
| `!aihelp` | Help with every supported command |
| `!aicvar`, `!aibind`, `!aiconfig` | Public CVAR, bind and config help |
| `!aiobjective`, `!aimap`, `!aifunny` | Live team objectives, map objectives, Funny help |
| `!aijoke` | Localized joke |
| `!airoast` | Funny roast using the requesting player's real session stats |
| `!aistats` | Player kills/deaths/score from the real scoreboard state |
| `!airank` | Current rank number and skill points |
| `!aitactic` | Team/objective tactical advice |
| `!aistory` | Funny story about the current match (real map and score) |
| `!aibot` | Explains a bot personality |
| `!aimatch` | Current match analysis (map, score, time, objectives, players) |
| `!aiabout` | PARAZIT AI 4.1.1 information |

`g_parazitAIStyle`: `0` Normal (default), `1` Friendly, `2` Funny, `3` Sarcastic,
`4` Tactical, `5` Aggressive. `g_parazitAIInstantAnswers` (`0`/`1`, default `1`)
uses local deterministic answers before the model. Existing rate limits
(2 s per player, 160 ms global) apply to every route; no player-supplied
command is executed and no private server data, passwords, RCON or admin data
is exposed.

## 7. Performance and resource protection

- `g_parazitAILoadProtection` (default `1`) skips ambient AI bot chat while the
  single inference worker is busy or a player question is pending. Bounded
  queues reserve slots for human questions; ambient requests use a 16-token
  cap, 10 s TTL, human-activity cooldown and minute quota.
- Compact prompts include style/profanity directives within the 420-character
  limit; deterministic events/annotations never call the LLM.
- `g_parazitAIInstantAnswers`, the Smart Response Cache (32 entries / 15 min),
  the instant memory-recall fast path and the flat-fallback engine answer local
  questions without inference. Cache keys include language, style, profanity
  mode, chance and scope; dynamic stats/match answers are never cached.
- No new CPU threads, model files, cloud services or extra AI daemons are
  required; the game thread never blocks on HTTP.

## 8. HUD (preserved)

The approved PARAZIT AI HUD remains top-right at scale `0.70`, starts at real
match start, disappears 60 seconds later (configurable `g_parazitAIHudDuration`,
`g_parazitAIHudFadeTime`), resets on `map_restart` and is compatible with
4:3, 16:9 and ultrawide layouts.

## 9. Known limitations

- The configured game languages for deterministic Funny Bot/AIHuman line banks
  are still EN/RO/HU/PL; assistant detection additionally supports DE/FR/IT/ES,
  whose local rule-based answers use those languages while curated model facts
  fall back to English where no translation exists.
- AI generated answers remain bounded to 25 words / 120 chat characters.
- 21 Gavrila WAV paths remain absent from all audited media archives; text
  still displays and no replacement audio is fabricated.
- Original ET 2.60b compatibility code is preserved, but ET Legacy 2.86.2 is the
  official live validation client; physical ET 2.60b validation is not claimed.
