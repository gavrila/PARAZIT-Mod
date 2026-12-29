# 4.1.0 human-like AI extensions (20 systems)

PARAZIT-Mod 4.1.0 extends the existing 4.0.5 Omni-Bot/Funny Bot systems with
bounded deterministic behavior in `src/game/parazit_ai_human.h` and the game
hooks in `src/game/g_parazit.cpp`. No model is required for these systems and
nothing here changes bot aim, navigation, target priority, weapons or rewards.
All 16 new AIHuman switches compile off (`0`) and all are enabled in the shipped
`parazit/parazit.cfg` template; the four systems that extend existing 4.0.5
subsystems (personalities, emotions, memory and conversation) follow their
existing Funny Bot CVAR defaults and are active when Funny Bots are enabled.
Each system can be switched independently without changing the others.

| # | System | CVAR | Implemented behavior |
| --- | --- | --- | --- |
| 1 | Individual personalities | `g_parazitFunnyBotPersonality` | Existing 16 nickname personalities plus per-bot bounded traits (aggression, sociability, caution, loyalty, humor, focus) derived deterministically from personality/seed |
| 2 | Human-like gameplay | `g_parazitAIHumanGameplay` | Traits adjust Funny Bot reaction chance within a bounded +/-8 range; no navigation/aim change |
| 3 | Dynamic emotions | `g_parazitFunnyBotEmotions` | Existing six emotions feed contextual reactions; AIHuman adds event-specific localized reaction lines |
| 4 | Memory and rivalries | `g_parazitFunnyBotMemory` | Existing per-bot memory/rivalry plus AIHuman rivalry/drama feedback and profile counters |
| 5 | Tactical commander | `g_parazitAITacticalCommander` | Team-aware objective guidance using real `CS_MULTI_OBJECTIVE` progress, emitted periodically and on objective events |
| 6 | Natural conversations | `g_parazitFunnyBotConversation` + `g_parazitAINaturalChat` | Existing 400 scripts plus short deterministic follow-up prompts after revives/support events |
| 7 | Player recognition | `g_parazitAIRecognition` | Session-local first-returning human greeting; no names/IPs or persistent personal data |
| 8 | Arguments and drama | `g_parazitAIArguments` | Rate-limited localized rival banter on rival kills |
| 9 | Dynamic sound selection | `g_parazitAIDynamicSound` | Deterministic bounded index bias for existing allowlisted public sounds/commands; atomic sound+chat semantics unchanged |
| 10 | Game assistant | `g_parazitAIAssistant` | Verified private help routes and optional constrained class selection (`docs/AI_ASSISTANT.md`) |
| 11 | Match commentator | `g_parazitAICommentator` | Concise localized kill/headshot/rival/round commentary, rate limited by per-system and global cooldowns |
| 12 | Intermission show | `g_parazitAIIntermission` | Local profile summary at round/map end |
| 13 | Human reactions | `g_parazitAIHumanReactions` | Reactions to kills/deaths/revives/medic/ammo/objective events from real game hooks |
| 14 | Learning and adaptation | `g_parazitAILearning` | Bounded local profile/trait updates from real events; no upload, no model training |
| 15 | Dynamic challenges | `g_parazitAIChallenges` | Local kill/revive/objective/support goal with progress and completion messages; no invented rewards |
| 16 | Human playing habits | `g_parazitAIHabits` | Deterministic per-bot habit phase adjusts reaction/selection within bounded limits |
| 17 | Personality evolution | `g_parazitAIPersonalityEvolution` | Bounded +/-1 trait drift per event, resettable by memory reset, clamped 0-100 |
| 18 | AI player profile | `g_parazitAIProfile` | Local-only per-bot kills/deaths/revives/objectives/support/chat/rounds in `parazit_ai_status` and intermission |
| 19 | AI admin controls | `g_parazitAIAdmin` | Read-only `parazit_ai_status` and profile reset `parazit_ai_reset` console commands plus CVARs; never model-issued admin commands |
| 20 | Match story | `g_parazitAIStory` | Brief event-grounded narrative built from actual kills/revives/objective counts, no fictional outcomes |

## Runtime behavior and limits

- Per-system cooldowns (8-40 s) and a shared 3-second global AIHuman chat stamp
  prevent bursts; the existing Funny Bot minute quota and human-presence gate
  also apply. AIHuman lines use the existing safe chat transport and are not
  fed to Omni-Bot or admin command parsing.
- `parazit_funnybot_status` now appends an `AIHuman version=4.1.0 ...` line,
  per-enabled-system emit counters and `AIHuman profile slot=...` lines for
  bots. Example on Windows ET 2.60b: `AIHuman version=4.1.0 mask=1048575
  enabled=20/20 kills=...` and live log lines such as
  `[PARAZIT-FUNNY] AIHUMAN SYSTEM=tactical_commander ...`.
- `parazit_ai_status` prints the same state on demand; `parazit_ai_reset`
  clears learned profiles/traits (admin/RCON console only).
- State is map-local except session-local human recognition; no external
  storage, network upload or new database table is created. Memory reset
  (`g_parazitFunnyBotMemory 0` change) clears AIHuman profiles/traits as well.
- Reserved/retired features (`BANANA_TRAP`, `GHOST_MODE`, legacy Panzerschreck/
  Bazooka mappings) are not reintroduced; they remain historical identifiers
  only as documented in the 4.0.5 notes.

## Tests

`tests/parazit_ai_human_test.cpp` (CTest `parazit_ai_human` on x86/x64 and
Linux quick CI) verifies 20 independent bits/CVAR names, trait bounds,
start-map persistence, kill/death/revive/objective/support/round outcomes,
challenge completion, cache/selection helpers, cooldown logic and ASCII/local
text bounds in all four languages. Windows ET 2.60b runtime verified all 20
systems enabled, profile updates, challenge start/completion, tactical
commander objective counts and localized log lines.

## 4.1.1 extensions

The 20 AIHuman systems are extended with language CVAR consistency
(1 EN, 2 RO, 3 HU, 4 PL, 5 mixed), ten conversational personalities
(`g_parazitAIPersonalities`), emotional voice selection
(`g_parazitAIEmotionalVoice`), scoped profanity, eight Funny AI events and
advanced live/intermission commentary (`g_parazitAICommentatorLive` and
related CVARs). Real gameplay hooks feed deterministic rules; no event is sent
to the LLM and no invented statistic, sound or reward is produced. Details are
in [AI_411_FEATURES.md](AI_411_FEATURES.md).
