# PARAZIT-Mod changelog

## 4.2.2 (development)

### Added

- Redesign the ESC dossier with original stitched olive canvas, parchment, brass corners, PARAZIT Clan dog tags, original pictograms and green active navigation; retain native settings and render a separate optional clan dock only when its media template is installed.
- Replace active match/rule, map/campaign, player/referee, question, warning and public/private/admin chat menus with native PARAZIT session sheets.

- Rebuild the player service record, ranks, challenges, medals, customization, leaderboard, welcome, report and moderator evidence pages in the original dossier style. Preserve existing authentication, report confirmation, evidence expiry, and community links; retain upstream credits.

- Replace active legacy display and client-tweak pages with original dossier sheets for all existing effect, HUD, indicator, movement, network, download, memory and message settings. Keep the seven-category message editor's preview, apply and reset actions, and include the remaining alternate-fire and private-message binds.

- Rebuild camera, sound and three PARAZIT key-binding pages using the dossier artwork, with all existing preferences, 39 bindable actions and native conflict confirmation.
- Add the original dossier ESC, vote and unified settings navigation, with a mod-owned menu registry and backwards-compatible native menu routes. Preserve the existing advanced controls during the staged migration.
- Retire the obsolete Jaymod credits menu and logo from the package while retaining historical attribution.
- Introduce the WW2 dossier Limbo presentation and independent primary/secondary weapon cards, using real map, class, XP and objective data. Classic layout remains an emergency client fallback.
- Add textured weapon model cards, a layered-map selector, scrolling objective briefing, and the loading-screen levelshot fallback.

### Fixed

- Read the connected game type for the vote map list, preserve archived Host Game preferences and use the actual campaign count while enumerating campaign entries. Guard empty player lists.

- Restore upward weapon-card selection in the dossier Limbo: click or hold either slot and select an alternative above it, without arrow cycling. Preserve the native weapon atlas proportions, original Akimbo, and server weapon restrictions.

- Keep the dossier objective scroll position between frames and input events; register its preview and class art at initialization rather than during layout.
- Align command-map spawn hit-testing and static markers with the current rendered map rectangle; bound mission page counts and preserve the 4:3 objective camera on wide displays.


## 4.2.1 (development)

### Fixed

- Count Linux Omni-Bot bridge and service/SQLite fixtures as explicit unittest cases, use the active Python interpreter for levelshot validation, and reconcile public CVAR counts in the generated audit. Record the pinned Xmod interface lineage without clearing unresolved third-party license rights.

- Localize the extended Funny Bot level-opener emphasis so a non-English bot
  never receives an English `seriously.`/`again!` injected after its selected
  profanity; Romanian, Hungarian, Polish, German, French, Italian and Spanish
  suffixes are now used. Covered by a regression test in
  `tests/parazit_420_rules_test.cpp`.

- Emit long Funny Bot, AI and performance status records as individual
  console-safe lines so remote (RCON) diagnostic commands are not truncated by
  the engine's per-call output limit.

- Keep Romanian HEAVY/EXTREME bot chatter explicit in both dialogue lines; replace EXTREME boilerplate with 240 contextual event replies and 50 paired dialogues, rotate 24 strong interjections and remove English filler; keep the legacy mild tier available.

- Rotate existing multilingual bot replies, conversations and welcome templates through unseen or least-recent variants instead of repeating an arbitrary fallback when the catalog is exhausted.

- Add read-only campaign BSP diagnostics (mounted server filesystem and offline local PK3 inventory); expose process RSS availability and OS-reported lifetime peak RSS in existing performance reports without increasing sampling frequency.

- Guard Omni-Bot stale goal handles, team changes, owner and fireteam indices, and bounded name cleanup; reject invalid bot slots and terminate fixed-size external names before use.

- Stream release checksums with bounded memory; verify binary archive CRCs, complete gzip streams, and exact packaged license/source notices.

- Restore full original Wolf ET copyright and license notices in six inherited game, client and UI source files; record source blob identities.

- Optimize match-history retention with a composite chronological index and delete only excess rows; preserve timestamp tie ordering and prevent zero-death K/D integer overflow.

- Log campaign completion explicitly when no `nextcampaign` rotation chain is
  defined, instead of silently restarting the campaign at its first playable
  map. This makes the Goldrush/GALS restart loop diagnosable: with the other
  Campaign I BSPs missing and `nextcampaign` empty, stock campaign looping
  returns to `goldrush-gals` after every completion; defining the prz1-10
  `nextcampaign` chain (see SERVER_SETUP) advances to the next campaign.
- Reuse Omni-Bot goal string slots, reject incomplete external callback tables, reset reused goal properties, and avoid pending entity scans when no notification is queued.
- Verify release asset inventories and SHA256 checksums; include the bundled SQLite notice and document unresolved Omni-Bot interface provenance.
- Normalize CRLF before hashing `ET-COPYING.txt` so the mechanical license gate passes on a Windows checkout with `core.autocrlf` enabled.

- Fully initialize parsed animation condition words and commands on both 32-bit and 64-bit targets.

- Bound engine client/snapshot callback indices before array access, guard Funny Bot input slots, and keep greeting expansion within the server command length limit while preserving ET color codes.

- Harden local GeoIP country lookup against malformed addresses and database nodes, preserve IPv6 endpoints, and honor country-flag disablement.

- Clarified GPLv3 combined-code licensing and preserved historical Apache grants; added upstream attribution, license package checks and exact source archive metadata.

- Campaign next-map votes advance within the current campaign and skip missing
  BSPs; automatic intermission transitions share a per-map one-shot guard.
- Campaign parsing rejects malformed/oversized definitions without corrupting
  indexes, loads other campaign files alongside the preferred definition, and
  resolves stale map indexes only when unambiguous. Starting campaigns skips
  missing BSPs. Startup attempts checkpoint recovery before Objective fallback.
- Intermission entry is idempotent and logs major phases for crash diagnosis.
  Integer CVAR updates avoid stream allocation; initialization checks callbacks.
  This hardens a path seen in historical crash traces, not a proven root fix.
- Loading, voting and map debriefing prefer the dedicated
  `gfx/parazit/levelshots/<lowercase-map>.jpg` namespace, avoiding collisions
  with stock TGA and shader names. Original-map JPEG/TGA fallback precedes a neutral missing-preview image;
  command maps are unchanged.
- Mission briefing displays concise map-specific intel for 116 arenas,
  objective summaries for 115, and early local objective data for missing
  summaries. ET colour codes, line markers and redundant whitespace are
  removed from the displayed text without altering original arena credits.
- Optional levelshot artwork bundle: 116 JPEG thumbnails for all 100 campaign
  maps and 16 extra maps, distributed as a separate PK3 in the full package.
- Tactical markers clear fulfilled low-ammo and on-fire states and suppress
  unresolved HUD overlap.
- PRZAC heartbeat processing prioritizes overdue client heartbeats and allows
  a bounded 15-second grace period before reporting a missing response.

### Added

- Original PARAZIT mission-dossier loading screen for individual maps and
  campaign rotations, with current map art, available arena intel, class guide,
  campaign position, server information and real loading progress. A distressed
  dossier frame and sepia class cards replace the earlier flat layout; legacy
  loading panels, MOTD and filter overlays are not drawn. The larger footer
  uses the compiled mod title and version.
- Alternating campaign checkpoints with optional, one-shot startup restoration.

### Modified

- Public profile grouped by earliest observed release family with no comments;
  616 settings preserved. Reduced bot chat frequency and selected the maximum
  Extreme profanity catalog with 100% chance in the public profile.
- Updated original WW2 dossier art and set development build metadata to 4.2.1.

- Tactical marker position-only refreshes use 500 ms instead of 250 ms;
  membership changes and clear packets still use the regular evaluation cycle.
- AI memory writes are limited to one deferred write per frame, failed writes
  remain dirty, and the AI prompt requests complete words and one language.
  Scheduled welcomes respect disable switches at send time, and memory retention
  pruning is throttled to hourly successful runs (or a changed retention policy).

### Xmod-inspired stability and usability checkpoint

- Preserve signed 32-bit XP in the snapshot with a format marker and legacy
  client fallback; keep existing stat indexes intact.
- Harden warmup scheduling and exact private-chat routing, prevent public
  leakage of private commands, and coalesce scoreboard requests.
- Distinguish stale snapshots and stalled command acknowledgements in the
  connection warning. Allocate animation, sound-script, voice and polygon
  storage on demand instead of reserving large fixed buffers.
- Add an optional HTTP download FPS boost (client `cg_downloadBoost`: 0 off,
  1 up to 250, 2 up to 500; server `g_parazitDownloadFpsCap`: 0–500).
  Restore the previous cap without overriding user changes.
- Limit friendly-fire warnings to the shooter, no more than once every two
  seconds, and protect the entity budget; preserve chat colours at word wraps.
- Invalidate module precompiled headers when shared/local headers change.
  Keep the existing rules, weapons and server policy unchanged.

- Add an optional message HUD editor in the existing Display menu for seven
  message categories, with visual placement preview, Apply and per-category
  reset. Preserve server-enforced policy and default HUD.
- Harden cgame callback lifecycle and bounds, recover weapon animation timelines
  after slow frames, and replace unbounded weather-particle wrapping with
  constant-time arithmetic. Weather and impact distance checks use the active
  render view, including spectator cameras.
- Regenerate the compiled defaults, public CVAR references, version ordering,
  audit report and AI knowledge include for exact-candidate CI.

## 4.2.0 (Stable; live validation waived by maintainer)

### Added

- **Tactical Icons 4.2.0:** 28 original alpha TGA icons and shaders, bounded
  server-authoritative markers (`xprzicon`, max 4 per viewer, 250 ms refresh),
  class/team/wall filtering, per-sender/icon rate limiting, fulfilment clearing,
  duplicate/overlap stacking, respawn/reconnect/role-change invalidation, and
  real ET voice macro mapping. `EnemyWeak`/`EnemyDisguised` feed
  `enemy_spotted`; `RepairVehicle` feeds `repair_needed`; `FTFallBack`,
  `FTAttack` and `DefendObjective` replace non-existent candidate aliases.
- **Advanced Player Shove and Player Kick:** `parazit_playershove` (existing
  `g_shove` teammate push) and `parazit_playerkick` (first-person and
  third-person boot animation, kick sound, configurable enemy damage and
  cooldown, no teammate damage by default). Optional menu bind entries in
  PARAZIT Options > Key Bindings do not replace any default key.
- **AI 4.2.0 content engine (EXTREME):** deterministic 8-language catalog
  (EN/RO/HU/PL/DE/FR/IT/ES): 12,800 distinct replies, 2,000 varied bot
  conversations, 1,600 welcome templates (200 per language), 5 vulgarity
  levels (0 CLEAN, 1 MILD, 2 VULGAR, 3 HEAVY, 4 EXTREME), full words with no
  censored abbreviations or asterisks, per-bot personality adaptation and local
  anti-repetition/history. Legacy 4.1.1 FunnyMessage catalog (2,400 messages,
  400 conversations) remains available.
- **Persistent AI Player Memory (SQLite):** verified-GUID `ai_player_memory`
  table remembering name, last seen/map, preferred weapon/class, kills, deaths,
  headshots, killstreaks, objectives, teamkills, kick kills, rival
  bot/count, language memory/preference, bounded recent events and welcome
  opt-outs. Never stores raw IP. Configurable retention/event limit; batched
  writes, cached reads, no per-frame SQLite queries; `parazit_aimemory status`
  and `parazit_aimemory clear`.
- **Smart Multilingual Player Welcome:** fast template greetings (no LLM wait)
  for new, known, returning, long-absence, rival, experienced player, admin and clan
  members; language priority explicit personal choice > remembered language >
  recently detected chat > existing local GeoIP country estimate > configured
  fallback. Safe ET nickname color preservation/reset, injection rejection,
  reconnect cooldown, one welcome per connection, personal opt-outs.
- **New combat AI reactions:** normal kill/death/headshot, kick, shove, friendly
  fire, revenge, spree, multikill, Panzerfaust, grenade, dynamite, landmine,
  revive, teamkill, objective capture, victory, defeat and intermission, with
  real-event hooks only (no invented events).
- **New commands:** `parazit_lang <auto|en|ro|hu|pl|de|fr|it|es>`,
  `parazit_aiwelcome [0|1] | vulgar <0|1> | memory <0|1>`,
  `parazit_aimemory status | clear` and optional `parazit_playershove` /
  `parazit_playerkick`.
- **New CVARs:** `g_parazitTacticalIcons`, `g_parazitTacticalIconRange`,
  `g_parazitTacticalIconWall`, `g_parazitTacticalAutoStatus`,
  `g_parazitPlayerKick`, `g_parazitPlayerKickTeam`, `g_parazitPlayerKickEnemy`,
  `g_parazitPlayerKickDamage`, `g_parazitPlayerKickCooldown`,
  `g_parazitPlayerKickForce`, `g_parazitAIProfanityLevel`,
  `g_parazitAIFullWords`, `g_parazitAIAntiRepeat`,
  `g_parazitAIAntiRepeatHistory`, `g_parazitAIPlayerMemory`,
  `g_parazitAIPlayerMemoryDays`, `g_parazitAIPlayerMemoryEvents`,
  `g_parazitAIRivalryMemory`, `g_parazitAIWelcome`,
  `g_parazitAIWelcomeNewPlayer`, `g_parazitAIWelcomeReturningPlayer`,
  `g_parazitAIWelcomeProfanity`, `g_parazitAIWelcomeUseMemory`,
  `g_parazitAIWelcomeColoredName`, `g_parazitAIWelcomeAutoLanguage`,
  `g_parazitAIWelcomeGeoIP`, `g_parazitAIWelcomeLanguageFallback`,
  `g_parazitAIWelcomeCooldown`, `g_parazitAIWelcomeDelay`.
  Legacy `g_parazitAIProfanityMode` keeps its 0-3 meaning; the new explicit
  5-level selector is `g_parazitAIProfanityLevel` (`-1` inherits legacy).
- Client CVARs: `cg_parazitTacticalIcons`, `cg_parazitTacticalIconSize`,
  and ESC closes Limbo. Regenerated `parazit.cfg`,
  `parazit-bind.cfg`, CVAR reference/history, AI knowledge base and templates.

### Modified

- Restore the 4.1.1 weapon identities and ordinary loadouts; preserve standard akimbo.
- Welcome/AI content is template-cached and never blocks the game thread with
  LLM inference; existing Qwen3-1.7B Q4_K_M / llama.cpp thread count unchanged.

## 4.1.1 (Stable)

### Added

- **Automatic AI language detection** (EN/RO/HU/PL/DE/FR/IT/ES) for `!ai`, `!ask`, `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch` and `!aiabout`: lightweight local heuristics, Romanian without diacritics, Hungarian without accents, per-player remembered language, natural switching, ambiguous/math fallback to memory or `g_parazitAILanguageFallback`, optional explicit prefixes preserved. No extra LLM request or external service; language is part of cache keys. New CVARs: `g_parazitAILanguageDetection` (default 1), `g_parazitAILanguageFallback` (default 2 = Romanian), `g_parazitAILanguageMemory` (default 1).
- **Full Profanity AI system**: unified `g_parazitAIProfanityMode` (0 clean, 1 mild, 2 strong, 3 mixed), `g_parazitAIProfanityChance` (0-100) and `g_parazitAIProfanityScope` (bitmask 1 classic Funny Bot, 2 AI bot conversations, 4 AI Commentator, 8 AI Assistant/player questions, 16 kill/death/revenge/emotional reactions, 32 tactical/objective commentary, 64 end-game/intermission; 127 all) with deterministic localized enforcement, factual/CVAR/command/URL preservation, no identity slurs or threats, and no extra LLM request. Backward compatible: compiled default mode 0 leaves legacy `g_parazitFunnyBotProfanity` behavior untouched for existing configurations.
- **AI personalities and emotional systems**: ten configurable conversational personalities (Friendly, Aggressive, Sarcastic, Funny, Tactical, Nervous, Arrogant, Calm, Competitive, Raging) influencing chat style, profanity bias, reactions, conversations and existing Gavrila voice category selection; per-bot deterministic/randomized assignment; sarcasm/rage/friendly flavor chances. New CVARs: `g_parazitAIPersonalities`, `g_parazitAIPersonalityRandomizer`, `g_parazitAIEmotionalVoice`, `g_parazitAISarcasm`, `g_parazitAIRageMode`, `g_parazitAIFriendlyMode`.
- **Funny AI events**: AI Revenge Talk, Camper Hunter, Noob Detector, Lucky Kill, Betrayal/Friendly Fire, Rage Quit Simulation (text only, never disconnects/removes bots), Celebration and Sound Reaction, driven by real gameplay events with individual switches (`g_parazitAIEventRevenge`, `g_parazitAIEventCamperHunter`, `g_parazitAIEventNoobDetector`, `g_parazitAIEventLuckyKill`, `g_parazitAIEventBetrayal`, `g_parazitAIEventRageQuit`, `g_parazitAIEventCelebration`, `g_parazitAIEventSoundReaction`), `g_parazitAIEventChance` and `g_parazitAIEventCooldown`.
- **AI Commentator Advanced**: live commentary for First Blood, multikills, revenge, kill streaks, objective captures, dynamite planting/defusing/failed objectives, friendly fire, funny deaths, comebacks, last-minute swings and match result; intermission Player of the Match and funny match summary based strictly on actual server statistics. New CVARs: `g_parazitAICommentatorLive`, `g_parazitAICommentatorHype`, `g_parazitAICommentatorFails`, `g_parazitAICommentatorComeback`, `g_parazitAICommentatorPotm`, `g_parazitAICommentatorSummary`, `g_parazitAICommentatorCooldown`.
- **Advanced AI Game Assistant**: `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout` (instant localized deterministic answers using real session/match facts), response styles `g_parazitAIStyle` (0 Normal, 1 Friendly, 2 Funny, 3 Sarcastic, 4 Tactical, 5 Aggressive), `g_parazitAIInstantAnswers` (default 1), adaptive load protection `g_parazitAILoadProtection` (ambient AI skipped while the inference worker is busy).
- Dedicated `parazit.cfg` AI sections (AI Core, Language Detection, Profanity, AI Personalities, Emotional Reactions, Funny Bot, Funny AI Events, AI Commentator, AI Game Assistant, AI Performance, AI Anti-Spam, AI Sound System, Memory and Rivalries, AI Response Styles) with per-CVAR descriptions/defaults/ranges/dependencies/performance notes and six example configurations (Clean AI, Romanian Funny AI, Romanian FULL PROFANITY, Multilingual AI, Low Resource AI, Full Features AI).
- New README 4.1.1 homepage with PARAZIT-Clan branding, promotional images and in-game AI screenshot gallery in `docs/images/4.1.1/` (generated illustrations/mockups are explicitly labeled).
- New unit test suite `parazit_ai_411_test` covering detection, no-diacritics RO/HU, language switching/isolation, profanity modes/chances/scopes, personalities, events, commentator, all commands, cache keys, fallback and adaptive queue protection.

### Fixed

- Fixed the confirmed Funny Bot AI ambient language indexing bug: `g_parazitFunnyBotLanguage` now maps 1=English, 2=Romanian, 3=Hungarian, 4=Polish, 5=mixed for both deterministic Funny Bot messages and AI-generated ambient bot chat; 0 disables language output. All AIHuman systems (tactical commander, commentator, emotional reactions, rivalries/arguments, natural chat, intermission) honor the configured language.
- Language detection no longer depends on the model: deterministic calculator, role facts, memory recall, fallback and all new instant commands reply in the detected/remembered language.

### Modified

- Compact model prompts include style and profanity directives while keeping the 420-character limit; Smart Response Cache keys now include language, style, mode, chance and scope. Ambient AI requests are skipped under inference load; deterministic event logic is used instead of sending game events to the LLM.
- HUD behavior preserved and verified: top-right, approved reduced 0.70 scale, 60-second lifetime from real match start with configurable fade and map-restart reset.

## 4.1.0 (Stable)

### 4.1.0 final validation

- Final AI model recommendation: **Qwen3-1.7B Q4_K_M** (live 1.69-3.83 s, RSS ~1.34 GiB, -50% RAM, 2 threads, thinking disabled) with **Qwen3-4B Q4_K_M** preserved as configurable quality alternative; both never loaded simultaneously by the shipped configuration and unmodified production service.
- Token-capped model replies (`finish_reason = length`) are accepted and truncated cleanly at a word boundary to the 120-character display limit instead of falling back (fixes truncated/empty multilingual answers).
- Ambient FunnyBot AI replies are delivered reliably (correct bot tag mask; shorter ambient prompt, 16-token cap, 10 s TTL, 15 s player-activity cooldown, skipped while a human question is pending). Live staging `[PARAZIT-FUNNY] AI_CHAT` replies verified.
- Remote SSH-stdio UDP relay survives transient ICMP/ECONNREFUSED during staging restarts.
- Revised release criteria: **ET Legacy 2.86.2 is the official reference client for live validation**; original ET 2.60b compatibility code is preserved, but physical ET 2.60b validation is **not claimed** (documented as not physically tested in this version). 21 Gavrila WAV paths remain a documented external-media limitation (no fabricated replacements).
- Final staging module `qagame.mp.x86_64.so` SHA-256 `b5b18452ab03e3981c9656dc191924b184194e1e191a8cb685e7d60ce2822beb`; rebuilt staging bundle 157,712,982 bytes SHA-256 `24b19cf207e2be1a575fe26f6c0f27e294ef2d8264e4e7cda4207f4a6c192143`.
- Production `etserver.service` (UDP 27960) and `parazit-ai.service` (127.0.0.1:11434) were never modified or restarted by this work; staging ran isolated on 127.0.0.1:27961 and was stopped cleanly, temporary staging model files removed.

### Added

- Hybrid AI now supports configurable llama.cpp OpenAI-compatible endpoint port (`g_parazitAILlamaPort`, compiled 8089, shipped 11434 for physical `parazit.ro`), automatic Ollama/llama.cpp API-shape detection and fallback, and `CleanModelText` sanitization removing reasoning tags, Markdown, JSON braces/brackets and backticks before strict chat validation. Operator-reported physical service: llama.cpp 13760, Qwen3-4B-Q4_K_M, 5.80-6.22 tok/s, RSS ~2.7 GiB, 127.0.0.1:11434 loopback. Independent SSH validation from this host remains blocked by authentication on port 5525.
- Added optional `g_parazitFunnyBotAIChat` ambient AI Funny Bot chat: lower-priority single-worker requests, 18 s interval, existing spam/minute quotas and ignore lists, sanitized non-command chat, rotating context reactions, deterministic Funny Bot/Gavrila fallback preserved. Live bot runtime pending.
- Added the complete free-form Hybrid AI Free Edition layer: `g_parazitAIChat` enables natural local answers for general questions, general knowledge, translation, programming, jokes and stories while curated game facts and math calculator remain deterministic. Per-player 4-exchange conversation memory, context follow-ups, automatic EN/RO/HU/PL language detection, bounded sanitized output, single-worker request queue and timeout/cancellation are preserved. Hybrid loopback routing uses Ollama (`qwen2.5:1.5b` default) first for free-form chat and llama.cpp as the local alternative; selection stays llama.cpp-first with Ollama fallback. No paid API, key or cloud dependency. Real local AI benchmark (2026-12-28): `qwen2.5:1.5b` 3.06 s cold / 0.16 s warm versus `qwen3.5:4b` 48.68 s / 1.40 s and `parazit-coder:latest` 39.98 s / 1.41 s; `qwen2.5:1.5b` selected for i7-3770-class CPU. Live ET Legacy chat tested joke, context follow-up and deterministic `calculate 12*12-6` = 138. See `docs/AI_HYBRID.md`.
- PARAZIT AI HUD now anchors top-right (4 HUD units top/right) with synchronized `g_parazitAIHudScale` default 0.70 (range 0.50-1.50, 30% reduction), `g_parazitAIHudDuration` default 60 s (0 permanent), `g_parazitAIHudFadeTime` default 1000 ms (0 instant). It starts at real match start, auto-hides after expiry with fade, stays hidden for late joiners, resets on `map_restart`, and is synchronized via `parazit_aiHud` serverinfo. Real ET Legacy captures cover 4:3, 16:9, ultrawide, ONLINE/HELP, fallback, expiry, late join and map_restart.
- Advanced Human-Like AI extension layer (`src/game/parazit_ai_human.h`, integrated in `src/game/g_parazit.cpp`) with 20 independently configurable systems: individual personalities/traits, bounded human-like gameplay variation, dynamic emotions, memory and rivalries, tactical commander, natural conversation prompts, session-local player recognition, arguments/drama, allowlisted dynamic sound selection, verified Game Assistant, match commentator, intermission show, human reactions, local learning/adaptation, dynamic challenges without invented rewards, human playing habits, bounded personality evolution, local AI player profile, read-only admin status/reset controls and event-grounded match story. All 16 new AIHuman switches compile off; the four systems extending existing Funny Bot CVARs follow their 4.0.5 defaults, and the public template enables Funny Bots plus all systems. See `docs/HUMAN_AI.md`.
- Private read-only Game Assistant routes `!ai`/`!ask`, `!aihelp`, `!aicvar`, `!aibind`, `!aiconfig`, `!aiobjective`, `!aimap`, `!aifunny` in EN/RO/HU/PL. Role and public setting answers use verified facts; `!aiobjective` uses real own-team `CS_MULTI_OBJECTIVE` state plus map-script summary; questions are never broadcast or logged publicly. Exact command collisions disable the assistant instead of overriding them. See `docs/AI_ASSISTANT.md`.
- Source-generated knowledge catalog (`build-tools/generate_ai_knowledge.py`, `src/game/parazit_ai_knowledge_generated.inc`): over 1,100 entries derived from public client/server CVAR references produced from source registrations, shipped `parazit.cfg` values, bind templates, public `commands.db.sample`, map-script objective comments/announcements, README/CHANGELOG/docs/Wiki navigation validation and project version. Curated class/weapon/map/feature/guide facts cover objectives, maps, classes, weapons, medic/revive, ammo, HUD, audio, network, optimization, Funny Bot, Gavrila voices, Ollama and version. Sensitive names are rejected and tests verify the catalog is current, ASCII-safe and source-grounded.
- Optional loopback-only Ollama fallback for constrained class-ID selection (A-F) after llama.cpp failure: `g_parazitAIOllama` (0/1), `g_parazitAIOllamaModel` (default `qwen2.5:1.5b`), strict single-letter response validation, thinking disabled for tiny token budgets, 15 s deadline, no proxy/redirect, retry/reconnect after 30 s and automatic degradation to verified help. See `docs/AI_OLLAMA.md` and `docs/HUMAN_AI.md`.
- Assistant HUD (`cg_parazitAIAssistantHUD`, Display > Combat HUD checkbox, server-gated `parazit_aiAssistant` state) and private `messagemodeai` input binding in Key Bindings (unassigned by default); tricolor text fallback title, hidden in menus/scoreboard/camera/limbo/insufficient-space layouts.
- New server CVARs: `g_parazitAIAssistant`, `g_parazitAIOllama`, `g_parazitAIOllamaModel`, `g_parazitAIHumanGameplay`, `g_parazitAITacticalCommander`, `g_parazitAINaturalChat`, `g_parazitAIRecognition`, `g_parazitAIArguments`, `g_parazitAIDynamicSound`, `g_parazitAICommentator`, `g_parazitAIIntermission`, `g_parazitAIHumanReactions`, `g_parazitAILearning`, `g_parazitAIChallenges`, `g_parazitAIHabits`, `g_parazitAIPersonalityEvolution`, `g_parazitAIProfile`, `g_parazitAIAdmin`, `g_parazitAIStory`. New console commands `parazit_ai_status` and `parazit_ai_reset`; `parazit_funnybot_status` appends AIHuman enabled counters and per-bot profiles.
- Assistant bounded selection cache (16 entries, 5-minute TTL) and deterministic localized unknown/fallback answers; strict loopback HTTP validation extended for `/api/generate` with a single A-F response.
- 4.1.0 documentation: `docs/AI_RUNTIME.md`, `docs/AI_ASSISTANT.md`, `docs/AI_OLLAMA.md`, `docs/HUMAN_AI.md`, `docs/development/4.1.0-windows-validation.md`, `docs/development/4.1.0-assistant-integration.md`, `docs/development/4.1.0-status.md`, `docs/development/4.1.0-benchmark.md`; README, CHANGELOG, server/client CVAR references, CVAR history, Wiki sync mapping and permanent development/test/build/release status files refreshed for 4.1.0. Version metadata is 4.1.0 (`project/info.db`) with `releaseChannel = experimental` because mandatory audio/visual, wordmark texture and physical Debian/i7-3770 game-runtime gates remain open.

### Modified

- The pinned local runtime remains CPU-only AVX (no AVX2/AVX512/FMA/F16C/BMI2 requirement) with 2-thread default, 2048 context, one slot, zero GPU layers and loopback `127.0.0.1:8089`; `--threads` accepts 1-8 for measurement. `docs/AI_RUNTIME.md` documents Visual Studio 2022/2026 generator detection, `--timeout 60` for slow/cold CPUs and ASCII-safe JSON output.
- Game assistant/human AI are opt-in; `parazit/parazit.cfg` and `pkg/parazit.cfg.m4` opt in with `g_parazitAIAssistant 1` and all new AIHuman switches `1`, while compiled defaults remain `0` for backwards-compatible configs. Existing 4.0.5 Funny Bot, sound/chat transport, NCS epoch fix, media packages and stable gameplay features are preserved.
- Historical removals remain respected: Panzerschreck, retired launcher assets, Bullet Whizz, Landmine/Bangalore cameras, Gun Game, Zombie Mode; `BANANA_TRAP`/`GHOST_MODE` remain reserved identifiers only and are not reported as implemented features.

### Fixed

- Fixed permanent CRLF compatibility defect in Linux shell/staging scripts: normalized all tracked `*.sh` to LF, added `.gitattributes` rule `*.sh text eol=lf`, added `build-tools/check_shell_scripts.py` (CR byte detection + `bash -n` syntax validation) to CI (`build-quick-test.yml`, `build-docs.yml`), and regenerated the staging archive/manifests with LF-only scripts (`cd095c6b...`). Physical Debian syntax error near `$\'{\r\'` is eliminated.
- Corrected physical server staging/deployment scripts: explicit engine executable allowlist (`etlded.x86_64`, `etlded`, `etded.x86`, variants), explicit clean-asset/library copy (never whole production directory or private configs/logs/DBs), preflight 4.1.0 release/SHA validation, staging user `/opt/parazit-staging-4.1.0`, loopback 127.0.0.1:27961 bound before startup, no hardcoded qwen2.5:1.5b, native llama.cpp `/v1/models` ID detection, Qwen3 thinking disabled, 5-minute general reply cache, ET color-code preservation with Markdown/JSON/reasoning stripping, synchronized AI OFF/ON benchmark and p95/p99 report tooling, documented SSH-tunnel remote client testing. Operator confirmed physical llama.cpp/Qwen3-4B inference without AVX2.
- Local runtime Windows compatibility: auto-detect Visual Studio 17 2022 or 18 2026 through `vswhere` instead of requiring VS 2022; ASCII-escape benchmark JSON for legacy Windows console code pages; accept 1-8 threads for scaling measurements.
- Assistant duplicate/fallback behavior: generated knowledge deduplicates case-insensitive CVAR registrations; curated FPS aliases resolve to the public CVAR fact before generic guide keys; Romanian/Hungarian/Polish role synonyms resolve deterministically in help-only mode.
- Human support voice requests now reach deterministic bot reaction pools without changing existing bot voice behavior; Play Dead/timeout, command atomic sound+chat and NCS synchronization remain unchanged.

### Validation

- Physical server validation for `parazit.ro` (Debian 13, i7-3770, AVX2-free) could not be executed from this host: no SSH config/agent and TCP 22 timed out; production was not touched. Exact read-only audit, isolated staging deployment (loopback UDP 27961), backup/rollback and sequential benchmark scripts are provided in `deploy/physical-validation/` with reports `PHYSICAL_SERVER_VALIDATION.md`, `AI_BENCHMARK_REPORT.md`, `LINUX_VALIDATION_REPORT.md`, `FINAL_RELEASE_CHECKLIST.md`. 4.1.0 remains experimental/unreleased.
- 4.1.0 HUD/config validation (2026-12-28): Windows MSVC x86/x64 builds and CTest 39/39; live ET Legacy 2.86.2 + Ollama qwen2.5:1.5b ONLINE capture at 1280x720; 800x600/1920x1080/2560x1080 layouts; fallback capture; hidden after 60 s, late join and map restart evidence. `parazit/parazit.cfg` rebuilt into 80 sections with `g_parazitAIHud*`; `build-tools/rebuild_configuration.py --check` reports 577 server registrations, 545 active settings, 0 missing/duplicate/unknown/errors and runs in CI. General free-form Hybrid AI, Qwen3 4B benchmark and physical i7-3770 Debian validation remain open; 4.1.0 stays experimental/unreleased.
- Windows 10 x64 (i7-2700K, AVX-only) real runtime: llama.cpp b6000 / Qwen2.5-1.5B Q4_K_M exact hash, CPU-only loopback server, 8/8 free + 6/6 selection completions at 1/2/4 threads, WinHTTP mock/real probe, timeout/cancellation/offline/restart recovery, and a final candidate 904.4 s ET 2.60b run with 12 bots (6/6), real client, two real map transitions (radar->oasis natural, oasis->radar forced), 0 fatal/error lines, AIHuman 20/20 with 80 log lines and 12 profiles, primary model stop/restart recovery, 800x600 HUD ONLINE/HELP screenshots, and runtime AI toggle (6/20, 0 lines/12 s -> 20/20, 6 lines/12 s) plus reset verification. Warm repeated Ollama qwen3.5:4b selection returned B in 0.85-1.38 s; a fresh 4B prompt exceeded 15 s and failed closed to the deterministic unknown answer while the server stayed healthy. Free-form multilingual model chat remains intentionally disabled due to failed naturalness/factual quality; curated facts and constrained selection are the shipped design.
- Build/test: Windows MSVC x86 and x64 `qagame`/`cgame`/`ui` Release builds, DLL export/import/load checks, CTest 39/39 on both architectures (including `parazit_ai_assistant_rules`, `parazit_ai_human`, `parazit_ai_knowledge`, `parazit_ai_http_mock`, runtime mock and knowledge source tests), Windows-runnable Python suites, Sphinx `-n -W --keep-going` docs build, configuration generators and release configuration tests. Historical 4.0.5 validation remains prior evidence, not re-reported as new 4.1.0 runtime proof. Physical i7-3770 Debian staging measurement and full real-client audio/visual review of the 4.1.0 candidate remain documented limitations.

## 4.0.5 (Stable)

### Added

- Advanced Multilingual Funny Bot AI: 2400 original distinct ASCII-safe messages (600 per language for English, Romanian, Hungarian and Polish: 100 clean + 250 mild + 250 strong each; 2000 obscene total), balanced across combat, death, explosive, support, objective, emote and round categories plus 400 interactive two/three-line conversation scripts (832 scripted lines) with Medic/Ammo/Artillery/Death/Objective contextual pools. ASCII transliteration keeps every line compatible with stock ET/ET Legacy fonts. See `docs/FUNNY_BOT.md`.
- New Funny Bot CVARs: `g_parazitFunnyBotLanguage` (0 disabled, 1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 balanced mixed), `g_parazitFunnyBotProfanity` (0 clean, 1 clean+mild, 2 clean+mild+strong, 3 mixed chance), `g_parazitFunnyBotProfanityChance`, `g_parazitFunnyBotRotation`, `g_parazitFunnyBotNoRepeat`, `g_parazitFunnyBotPersonality`, `g_parazitFunnyBotMemory`, `g_parazitFunnyBotEmotions`, `g_parazitFunnyBotConversation`, `g_parazitFunnyBotConversationChance`, `g_parazitFunnyBotConversationDelay`, `g_parazitFunnyBotNames`, `g_parazitFunnyBotChatColors`, `g_parazitFunnyBotCommands`, `g_parazitFunnyBotCommandChance`, `g_parazitFunnyBotCommandInterval`, `g_parazitFunnyBotSounds`, `g_parazitFunnyBotSoundChance`, `g_parazitFunnyBotSoundInterval`, `g_parazitFunnyBotPlayDead`, `g_parazitFunnyBotPlayDeadChance`, `g_parazitFunnyBotGlobalInterval`, `g_parazitFunnyBotMaxMessagesPerMinute` and `g_parazitFunnyBotDebug` (0/1/2). `g_parazitFunnyBotState` is a read-only internal state cvar.
- Sixteen nickname-based personalities (Rage, Drunk, Noob, Troll, Toxic, Coward, Crazy Medic, Sarcastic, Camper, Panzer Maniac, Grenade Idiot, Silent Killer, Angry Engineer, Drama Queen, Revenge Maniac, Random Clown) with bounded chat-chance and category preferences; global language/profanity remain authoritative and combat/navigation AI is unchanged.
- Shuffle-bag rotation with global recent-message history (0-2400), small-pool handling, no immediate repeat after reshuffle and compact cross-map history/last/PRNG continuation through the read-only state cvar. No reset on respawn; conversation scripts rotate per language/profanity/context tier and never mix languages.
- Individual per-bot memory (4 recent victims + 4 recent killers), rivalries with grudge hostility/encounters, nemesis selection and `RIVAL_KILL`; six emotions (`Neutral`/`Angry`/`Happy`/`Sad`/`Scared`/`Cocky`) driven by kills, deaths, revives, grenade panic, medic/ammo requests and objectives, scaling reaction chance and biasing eligible message categories. Disabled/cleared with `g_parazitFunnyBotMemory 0` / `g_parazitFunnyBotEmotions 0`; reflected in status and debug diagnostics.
- 119 original ET-colored Funny Bot names (`^1`-`^7`, unique after stripping colors, maximum 19 bytes with codes), unique assignment, original-name restore with a persistent `parazit_funnyorig` userinfo key, and optional color stripping for chat display.
- Event-based reactions with real triggers for kills, bot deaths, headshots, knife, suicide, team kill, revenge, rival kill, first blood, bounty, multikill, spree, serial victim, epic fail, karma death, long-distance kill, Panzerfaust/legacy launcher/Mortar/rifle-grenade/hand-grenade/landmine/dynamite/Molotov/artillery/airstrike events, medic revive, medic/ammo voice requests, objective pickup/capture/destruction, Play Dead, dance, map start/end, victory/defeat/intermission and bot-to-bot conversations. `BANANA_TRAP` and `GHOST_MODE` remain reserved message categories with no active mechanic and no invented trigger.
- Safe `commands.db` integration: all 122 eligible public commands from 122 loaded commands (128 source rows; 6 existing built-in name conflicts skipped) are cached selectable, including the apostrophe-safe `roll` sound path. Every authorized `commands.db` instruction executes in definition order (multiple `playsound`/`chat`/`qsay` segments), preserves ET color codes including `^A`, expands all eleven shortcuts with the executing bot's live context through the shared player expansion path, and is preflighted so a command's sound and message execute as one atomic logical reaction. Automatic reactions never use sound-only fallback for `commands.db` commands while commands are enabled. No raw command execution, admin levels, RCON or console chaining is possible.
- Gavrila (Sounds) #1, #2 and #3 voice-menu integration: all 57 original voice-chat IDs across the six submenus (`wm_quickemt_alt`, `wm_quickemt2_alt`, `wm_quickm3_alt`, `wm_quicke4_alt`, `wm_quickm77_alt`, `wm_quicke1_alt`) are usable by bots through the real `G_Voice` path with category round-robin selection, original global/team modes, sound cooldown/chance/interval gating and `EVENT=GAVRILA_VOICE` diagnostics; `voice_sounds` is reported by status.
- Server console/RCON status command `parazit_funnybot_status` and structured debug output covering bot, personality, event, language, message ID, profanity, message, commands, sounds, cooldowns, block reasons, Play Dead and conversation lifecycle; eight server configuration examples in `docs/FUNNY_BOT.md`; 119-name reference in `docs/development/4.0.5-funny-bot-names.md`.

### Modified

- Public `parazit.cfg` template opts in with `g_parazitFunnyBots 63` and all 4.0.5 Funny Bot settings (compiled defaults remain disabled/off). Generated CVAR references, history, packaged configs and wiki synchronization now include the Funny Bot guide and `g_parazitFunnyBotState`.
- `g_parazitFunnyBotInterval` is the per-bot live-chat cooldown (minimum 1000 ms); `g_parazitFunnyBotGlobalInterval` controls the global ordinary-message interval with priority bypass. Conversations and follow-up gesture events share the minute cap.
- README, server setup, upgrade/configuration guides, multilingual entry points and release preflight now document the 4.0.5 Funny Bot guide, external media packages and new tests. External media packages `z_prz_2027_sound.pk3` (128 command WAVs, 517 WAV total) and `z_parazit_media.3.2.6.pk3` (0 WAV) remain separate, unchanged dependencies and are never bundled in the official PK3.
- Build/CI preflight now validates both native Funny Bot C++ test suites plus sanitizer runs; Windows/Linux/macOS/Android/WASM platform builds are verified by the standard multi-platform workflows.

### Fixed

- Restored complete ordered multi-segment public `commands.db` parsing for `!dada` and future commands (`playsound ...; chat ...; playsound ...; chat ...`), preserving ET colors such as `^A` and expanding all eleven bot-context shortcuts through the shared `ExpandCustomCommand` path. Each instruction has execution/skip diagnostics, commands preflight atomically so paired sound and message are never split by anti-spam, and automatic bot-kill-bot/bot-kill-human/human-kill-bot reactions execute the full command instead of a sound-only event fallback; bot-kill-human reactions now include the command chat message.
- Resolved the silent Funny command sound regression on initial map load: `ncsblock` sent `level.startTime` as the epoch, which is `0` on a fresh map; the client parser requires a positive epoch, so it rejected the block, never sent `ncsack`, NCS sound configstrings never synced (`path=""`, `handle=0`) while chat still worked. All `ncsblock` sends and `ncsack` validation now use `ParazitNcsEpoch(startTime)` (1-based, always positive), with a preflight `FunnyClientNcsReady` gate so bot sound commands wait for NCS sync instead of emitting silent events on connect/reconnect/map restart/map change. Sound transport and chat paths were otherwise preserved; `cg_parazitSoundDebug` (default `0`) enables opt-in client sound diagnostics; regression tests cover the epoch, sync gate and debug default. Manual ET Legacy validation confirmed audible sounds and HUD messages.
- Bot Play Dead now enters a real held death pose, holds up to 650 ms with Omni-Bot input suppressed, exits normally on timeout/damage/disable/death/respawn, and human `/playdead` exits on movement/attack/use/weapon selection with clearance validation and get-up animation; client-server state remains server-authoritative.
- Human bot kills now emit the Bot Death category and trigger `!dada`/sound safely; bot-vs-bot and support/objective events now reach eligible human recipients without entering admin command or Omni-Bot chat parsing. Added `karma`, delayed Map End, all-checkpoint/flag objective notifications, voice request hooks and relaxed conversation triggering.
- Name toggling now restores original Omni-Bot names reliably even after map reloads; cross-map message rotation keeps recent history so the next map does not immediately repeat recent lines.

### Validation

- Native MSVC x86 Release CTest/unit targets: `parazit_funny_messages_test` (2400 messages / 2000 obscene, unique ASCII/length, category/tier/language counts, 400 scripts with 5 contextual pools, contextual selection/rotation, emotion category bias, language/profanity/rotation/cross-map state/personality/119 names) and `parazit_funny_bot_rules_test` (mode/chance/interval/debug/no-repeat clamps, ordered parser safety, 57 Gavrila voices, gestures/hops, revive, recap, timers, individual memory, rivalries, nemesis, emotions and reset semantics) pass. Linux GitHub Actions preflight adds normal and ASan/LSan/UBSan runs for both suites.
- Isolated ET Legacy 2.86.2 local runtime evidence (12 Omni-Bot 0.93 bots, exactly 6 Axis/6 Allies, real client): 4-language mixed distribution, all profanity modes, clean/mild/strong selection, 12 unique Bot Death messages before any repeat, one-minute message cap enforcement, global interval blocks, invalid-value clamping, names/colors toggles, Play Dead activation with 650 ms timeout exit, bot conversations (all 5 contexts including controlled AMMO/OBJECTIVE), live Medic/Ammo voice requests, controlled objective pickup/destruction and natural capture, round-end Victory/Defeat/Intermission/recap/Map End and map change. Real-client audio/connection gates PASS: positive NCS epoch and ACK sync on initial connect/reconnect/`map_restart`/forced radar->oasis->radar transitions, all 122 command sound handles non-zero, 122/122 `playsound` sweep, human `!prind` and automatic bot `!cand`/`!prind` HUD chat/colors/shortcuts confirmed with WASAPI loopback waveform correlation, Gavrila #1/#2/#3 runtime counts 6/5/3, anti-spam blocks, individual memory/rivalries/emotions. 15-minute stability PASS: 911.1 s, 44 samples, exactly 12 bots (6/6) + real client every sample, two forced map changes, 0 errors/crashes/overflow, default `cg_parazitSoundDebug 0` produced 0 debug lines. See `TEST_REPORT_4.0.5.md` and `STATUS_4.0.5.md` for exact evidence.
- Known material limits: all 22 local PK3/ZIP archives were audited for the 57 Gavrila voice-menu paths; 36/57 exist in unchanged `z_prz_2027_sound.pk3` (`sound/emtcustom/`) and 21 exact paths are absent everywhere (`g12`/`sound/emtcustom/12.wav`, `08-2`/`sound/emtcustom/way.wav`, and all 19 category #3 paths under `sound/extra/` and `sound/vo/...`). Those 21 keep text display and all 57 IDs stay wired; audible coverage is **NOT TESTED**; no media package was modified and no audio was fabricated, remapped or bundled. `BANANA_TRAP` and `GHOST_MODE` source/history audit found only enum/category/name entries in `parazit_funny_messages.h` with no trigger call site or mechanic, so they are reserved identifiers only and never emitted. `goldrush-gals` BSP was unavailable locally so the real-map stability run uses stock `radar`/`oasis` with valid Omni-Bot navigation; retired launcher events depend on legacy MOD identifiers. No production server or 3.2.6/4.0.4 assets were modified.

## 4.0.4 (Experimental)

### Added
- Expand Funny Bot AI with eight stable nickname-based personalities, context-sensitive rage/surrender/panic messages, bounded idle dance and crouch-salute gestures, and opt-in native play-dead emotes when the server already allows play-dead. Never replace an active combat/navigation command or gain an AI combat advantage.
- Optional public custom-command WAV effects: prefer !dada on a human killing a bot; choose other approved sounds on bot victories. Validate level zero, single literal playsound syntax, asset existence and bounded registration at map load; use only the selected sound effect for the involved human, without executing command strings or admin actions.
- Funny Bot AI now reacts to successful teammate revives (medic and thank-you messages), with live support chat sent only to the involved human teammate and the existing shared chat budget.
- Optional event-driven Funny Bot AI: contextual bot reactions to knife kills, headshots, revenge, streaks and environmental mishaps; one round recap, bounded live chat and an optional single idle celebration hop. Disabled by default, with no new assets or changes to bot combat decisions, XP, database or protocol.

### Modified
- Keep the 4.0.4 feature disabled by default; opt in with `g_parazitFunnyBots 63` before a map change. Private third-party Omni-Bot archives are not redistributed. The source includes an optional list of 90 original colored bot nicknames.
- Add Funny Bot AI regression tests to CTest and the experimental release preflight. Full platform builds, runtime module checks and documentation are required before publication. Interactive gameplay, live Omni-Bot 0.93, the server's actual !dada definition and WAN performance remain unverified.

### Fixed
- Preserve a valid end-of-map bot moment if the leading bot disconnects or becomes ineligible. Clear disabled modes' pending state without resetting cooldowns, and keep streak reactions working after more than 100 consecutive kills/deaths.

## 4.0.3 (Experimental)

### Fixed
- Keep `career` and `mastery` consistent with Player Profile while hourly statistics are pending; merge persisted and uncommitted counters without an early disk flush. Share a two-second read guard across chat statistics and leaderboard commands.
- Bound AntiWarp input to the existing 512-command capacity, limit catch-up work per invocation, count inertial movement and guard zero-speed splits. Discard stale input on eligibility transitions and avoid a queue pointer surviving a client reset.
- Skip scoreboard generation and periodic spectator score requests for Omni-Bot slots, retaining all bot scoreboard rows for real clients.
- Avoid full client prediction when only the AntiWarp display delay changed (ET: Legacy behavior).
- Batch persistent player totals, weapon counters and assists hourly during play instead of every ten seconds; retain round-end/shutdown/manual-backup flushes and retry failed transactions after one minute. Profiles display pending counters without forcing a global write.
- Rate-limit repeated read-only profile requests to one every two seconds and avoid redundant achievement writes; keep explicit profile edits and prestige actions on their existing guard.
- Remove scheduled game-thread database backups, including for old configurations with a positive interval. Retain manual verified backups and recovery operations.
- Keep PARAZIT-only CVAR metadata out of game, client and UI registration syscalls to avoid collisions with stock engine flags while preserving local callbacks and synchronization.
- Schedule PRZAC heartbeat sends from local elapsed time before TCP, screenshot and scanner work; incoming status no longer postpones an unsent heartbeat.
- Keep routine Authenticode verification, unsigned/unavailable module diagnostics and successful non-evidence screenshots out of the PRZAC security log. Preserve suspicious invalid-signature diagnostics, independent deny rules, violations, sanctions and evidence.

### Added
- Optional mod/engine command and configstring payload counters in `parazit_netdiag`, including peak bytes between game frames. No payload text, engine fan-out estimate or packet-loss claims.

### Modified
- Queue ordinary JSON event log writes on a bounded native worker using the existing advisory-log writer. Preserve event order, complete-record rotation, explicit failure reporting and shutdown drain. Audit and performance files remain synchronous.
- Actual combat/WAN performance and interruption resolution remain subject to staging measurement.

## 4.0.2 (Experimental)

### Fixed
- Preserve the standard C++ byte type when including profiler headers under the engine legacy byte macro (GCC 11 compatibility).
- Linux process CPU sampling uses the kernel clock tick frequency and process start time; interval sampling uses CPU and monotonic wall-time deltas. Windows uptime uses the process creation time.

### Added
- Bounded server frame and subsystem timing, including frame gaps, recent maximums, Omni-Bot, statistics, backup, event logs and optional client-command/snapshot callback diagnostics. RCON commands: `parazit_profiler`, `parazit_netdiag`.
- Add PRZAC-specific server and client timing stages for module discovery, hashing, trust verification, memory scans, CVAR replies, TCP, screenshot capture/saves and logging without changing scan cadence or enforcement.
- With the existing lagometer enabled, live clients log recent phase timings when the normal Connection Interrupted indicator fires. The indicator and gameplay remain unchanged.

### Modified
- Move advisory PRZAC module trust log appends to a bounded native worker; verdicts and evidence still write synchronously. Preserve ordering, drain on map shutdown and explicitly report disk failures.
- Enforce elapsed-time budget also on module open failures and empty files.
- Save pending player totals, weapon statistics and assists in one atomic SQLite transaction to reduce synchronous commit overhead and preserve pending data on rollback.
- Precache the fixed debris/breakage sounds on map load, compute the smoke billboard basis once per view rather than once per sprite, and avoid redundant CVAR syscalls in roadmap event/frame processing.
- Combat-stall root cause and production/WAN behavior are not yet verified.

## 4.0.1 (Experimental — development)

### Fixed
- Camera 2.0 first pass: prioritize one combat inset (private death, artillery, projectile, support), retain the regular snapshot authorization, replay packet models instead of reprocessing the same packet entities, reject solid camera origins, and select the newest eligible projectile deterministically.
- Print the entire authorized `!help` list using the existing bounded reliable text transport; other commands retain `!page`.

### Added
- Optional server-controlled HUD message positioning for obituary, objective, center print, game notifications, chat, announcements and personal kill notices, with nine anchors plus custom coordinates, scaling, opacity, lifetime, row count/spacing, alignment and visibility. Defaults preserve the legacy renderer. Local packed preferences remain independent from server policy.

Windows/macOS tests and interactive visual testing waived by the maintainer (NOT TESTED); package production and verification remain pending. See `docs/development/4.0.1-status.md`.

## 4.0.0 (Stable)

PARAZIT-Mod 4.0.0 Stable release, integrating the 3.5.0, 3.6.0 and 3.7.0 roadmap on top of the 3.4.0 candidate. Original 3.2.6 Stable menus/UI/assets remain preserved and untouched. Project-owner-authorized validation waivers are recorded in `KNOWN_ISSUES.md` as WAIVED BY PROJECT OWNER / NOT TESTED (never marked as PASS). See `ROADMAP.md`, `KNOWN_ISSUES.md`, `TEST_RESULTS.md`, `docs/ROADMAP_FEATURES.md`, `docs/SERVER_MANAGEMENT.md` and `PARAZIT-4.0.0-Development-Reports/IMPLEMENTATION_REPORT.md`.

### Added

- 4.0.0 public documentation redesign: new `README.md` sections (`What's New`, `Performance & Stability`, `Network Optimization`, `Server Memory Stability`, `Security & PRZAC Protection`, `Gameplay Features`, `Player Progression & Competitive Systems`, `Discord Integration`, `Live Web Admin`, `In-game Screenshot Gallery`, `Multi-Platform Compatibility`, `Downloads & Documentation`), version/build/platform/license/download badges, two-column image galleries and explicit PASS vs incomplete validation status; original PARAZIT-Clan logo and 3.2.6 Stable UI identity preserved.
- Real 4.0.0 benchmark chart suite generated from measured data (`build-tools/generate_40_benchmark_charts.py`, `docs/images/4.0.0/benchmarks/source_data.json`): FPS/frame timing, progressive Omni-Bot stress CPU/RSS, loopback network traffic, server memory stability across map restarts, server capacity, and 3.2.6-vs-3.4.0 baseline CPU/private-memory comparisons with exact test conditions.
- Curated documentation screenshots under `docs/images/4.0.0/screenshots/` (23 authentic runtime captures/evidence panels plus `SOURCES.md` provenance) covering performance HUD, weather, hitmarker, spectator overlay, moving/lean hitboxes, LAST STAND, LMS, preserved menus/Limbo, Player Profile, competitive commands, help redesign, objective-driven campaign maps, ET 2.60b compatibility, 64-slot stress, PRZAC evidence and Live Web Admin; Web Admin dashboard/login and Discord companion evidence captured in isolated local runs. No private IPs, credentials, tokens or personal desktop content included.
- Public 4.0.0 release notes (`docs/RELEASE_NOTES_4_0_0.md`) and wiki-oriented visual overview (`docs/VISUAL_OVERVIEW_4_0_0.md`); Wiki sync now maps the new pages and rewrites relative Markdown/HTML images to exact-commit raw GitHub URLs; `tests/visual_docs_test.py` guards required sections, badges, local links, benchmark conditions, provenance and wiki rendering.
- 3.5.0 gameplay/performance: hitmarker size/thickness and optional headshot label; spectator info overlay; configurable assist XP; killstreak bonus XP; squad proximity bonus; server-broadcast dynamic rain/snow weather reusing the existing atmospheric renderer; Last Man Standing survivor announcement/reward; destructible prop enable/repair; smart balance minimum-player and optional ELO weighting; rotation rating weight; per-player map ratings (`rate`/`maprating`); process RSS/CPU/frame instrumentation and `parazit_perf`; `parazit_configcheck`.
- 3.6.0 competitive/progression (SQLite schema v3 additive): map ratings; seasonal stats/leaderboard (`season`/`seasonlb`); ELO/ranked with K-factor and ranks (`elo`/`ranked`); clan statistics (`clan`); weapon mastery (`mastery`); career profile summary (`career`); idempotent daily/weekly reward claims (`claim daily|weekly`); structured admin audit. Existing users/stats/profiles/achievements/history/bans/reports preserved; legacy v2 migration verified.
- 3.7.0 management/online services: native asynchronous Discord webhook queue with event bitmask, strict URL allowlist, mention suppression, rate limit, retries/backoff and `Retry-After`; private webhook template setting; structured JSONL event/audit/perf logs; RCON helpers (`parazit_web_kick`, `parazit_web_mute`, `parazit_web_unmute`, `parazit_web_team`, `parazit_web_say`); Python stdlib companion services for Live Web Admin (RBAC, sessions, CSRF, XSS/SQLi/rate-limit protections, players/profiles/stats/history/bans/audit, performance, safe config, actions, backups/restore, charts), Discord channel routing/tailing, RCON, watchdog crash/health recovery and shared config validation.
- Discord notification formatting controls: `g_parazitDiscordPrefix` (optional test/context prefix) and `g_parazitDiscordThreadName` (forum-channel `thread_name` support; Python companion `PARAZIT_DISCORD_THREAD_NAME`).

### Modified

- Version metadata and generated package references advanced to 4.0.0; server template now has 453 registered CVARs (401 configurable), client reference 534 registrations/499 names, 87 PRZAC rules, 1564 CVAR history records.
- Local release packager includes companion services and new management documentation.
- New optional gameplay commands report status in the existing chat/console interface; no 3.2.6 menu or UI asset was modified.
- Native Discord transport now also has a libcurl path in the Linux/macOS game build definitions; Windows continues to use WinHTTP. Python `EventTailer` skips events already marked `"nativeDiscord":true` to prevent native+companion duplicate posts.
- Discord native transport hardening: all worker reads of retry limit, timeout and rate interval now take locked snapshots; retry backoff uses an absolute deadline so submit notifications or spurious wakeups cannot shorten it; Windows WinHTTP response headers are converted with explicit length and return-value checks; native requests are cancelled on `stop()` (WinHTTP request handle cancellation, libcurl progress callback); `curl_global_init` result and header-list allocation failures are checked; JSON escaping and message/prefix/thread truncation are UTF-8 safe.
- NCS/XCS reliable-value validation now rejects all control bytes and DEL in addition to quotes/newlines, with explicit 1021/1022/1023-byte command boundary regression tests.

- Live Web Admin optional HTTPS/TLS support via `PARAZIT_WEBADMIN_TLS_CERT`/`PARAZIT_WEBADMIN_TLS_KEY` or `--tls-cert`/`--tls-key` (TLS 1.2+, Secure cookies, certificate validation), plus expanded automated TLS, extended 60 s staging soak (2,402 requests, 0 errors, backup integrity and restart persistence) and bounded soak tests.
- PRZAC JPEG structural validator deterministic fuzz/malformed-input regression test; PRZAC runtime evidence retention and malformed TCP network fuzz validation (150 malformed/random/oversized payloads + 30 concurrent malformed connections, server remained healthy).
- ASan/LSan/UBSan CI sanitizer step added alongside Linux ThreadSanitizer verification; POSIX loopback libcurl Discord tests (429 Retry-After, timeout, cancellation) added to `tests/parazit_discord_native_test.cpp` and native Unix workflow.
- Runtime validation of moving-target and lean hit registration for hit modes 4/5/6, manual player weapon-fire destructible prop destruction, ET 2.60b capability-less in-game spawn with test-only cgame variant (not shipped), objective-driven `radar -> oasis -> goldrush -> radar` campaign loop, hitmarker size/thickness/headshot-label and spectator overlay visuals, and client/server/network profiling samples.
- Fixed Python Discord companion CLI dropping queued events on `--once`/shutdown by making `wait_idle()` track in-flight delivery and draining before stop; added regression test.

### Fixed / validation
- **PARAZIT-Mod 4.0.0 Stable release (2026-12-26, project-owner authorized):** release metadata finalized to `releaseChannel = stable`; version 4.0.0; Windows MSVC AddressSanitizer instrumented x86 game modules validated in an isolated ET:Legacy runtime. The pre-fix run identified a heap-use-after-free during static destruction (`cmd::registry` destroyed before `customCommandDB` in `CustomCommandDB::~CustomCommandDB()`); fixed by defining `customCommandDB` after `cmd::registry` in `src/game/static.cpp` and removing the out-of-order definition from `src/game/CustomCommandDB.cpp`. The post-fix isolated runtime exercised a real client connection, 8 Omni-Bots, combat, `map_restart`, `oasis`/`goldrush` map changes, client reconnect, clean RCON shutdown and restart with existing SQLite databases and produced 0 AddressSanitizer findings in captured server/client logs (`build/runtime-asan-runtime-400/evidence/result.json`; harness module-enumeration/log-marker evidence checks were incomplete and are not reported as PASS). Project owner waived all remaining external/manual validation gates: Linux/macOS gameplay runtime, external Python Discord webhook delivery, dedicated heap profiler, manual human campaign playthrough, production/WAN soak and any remaining incomplete runtime/sanitizer coverage; these are recorded as WAIVED BY PROJECT OWNER / NOT TESTED. Sanitizer-instrumented binaries are not distributed in production packages.

- Extended runtime validation (`PARAZIT-4.0.0-Development-Reports/EXTENDED_VALIDATION.md`): clean 480 s client-server/packet-fault soak (30 Omni-Bots + 1 real client, 3% loss + 5% reorder/40 ms for final 360 s, round end + map reload under faults, 0 bad lines, stable private memory); supplementary 600 s soak; 600 s Live Web Admin HTTPS soak (23,929/23,929 HTTP 200, 0 errors, RSS 27,452->29,616 KB, backup/config/audit/restart persistence, static assets, config redaction); upgrade/rollback/DB integrity matrix (official 3.2.6 v0->v3, v2->v3 preserving 69 users and stats/profile/history, rollback 3.2.6 on original and v3 DB, 4.0.0 backup restore; all `quick_check=ok`); PRZAC protocol-aware authenticated fuzz (client GUID handshake, 10 scenarios + 30 concurrent malformed connections, server/client alive, 0 bad lines); Discord invalid-URL external HTTPS probe (HTTP 404, no retry, URL redacted). Local Sphinx `-n -W` PASS (0 warnings) with `docs/images` copied to HTML output; `stage_server_files.py` stages visual overview/release notes/images and `package_ci.py` includes image/json assets in Documentation.zip (validated in CI at `42a9360`). Final Stable acceptance and remaining external/manual gates were subsequently waived by the project owner; see the Stable release entry above and `KNOWN_ISSUES.md`.
- Final extended runtime validation (2026-12-25, isolated loopback only): campaign XP/statistics/restart PASS (`build/runtime-campaign-xp-400`: `xp_total 0->20->35->65`, CRC-valid `users.xp_skills` `[20,15,0,0,30,0,0]`, `match_history` 3 rows xp 2000/3500/6500, `player_stats` wins 1/2/3, `season_stats S693` xp 12000, `player_elo 1016->1031->1046`, `clan_stats PRZ` wins 3; full server+client restart re-authenticated existing user and restored `xp_total=65.0`); loopback network impairment PASS (`build/runtime-network-impairment-400`: 270 s, 16 bots + 1 real client, 2% loss + 5% reorder/extra 40 ms + 80 ms base latency +/-30 ms jitter, 18 samples alive, 0 bad lines, 419/94 drops, 973/214 reorders, latency min 50.02/avg 82.00/max 149.96 ms); extended 63 Omni-Bots + 1 real client stress PASS (`build/runtime-stress63-extended-400`: 390 s, 26 samples, exactly 64 clients throughout, 0 bad lines, 130 kills, automatic radar round-end/map reload at t=241.9 s with client and 63 bots retained, FPS 19.96/20.06/21.51 min/avg/max, frame time avg 49.86 ms max 50.10 ms, server private 274.68->273.37 MB, client private 538.04->537.55 MB, UDP proxy c2s 124.08 pkt/s / 3.81 KiB/s and s2c 20.22 pkt/s / 2.32 KiB/s, only startup 3,227 ms and round-reload 1,186 ms hitches); Python Discord companion HTTPS loopback PASS (`build/runtime-discord-https-400`: local CA, 8 events -> 9 HTTPS POSTs incl. 429 retry, mentions disabled, forum `thread_name`, secret redacted). Dedicated heap profiling was unavailable (`wpr -start Heap` Access denied; umdh/gflags/procdump/drstrace/heaptrack/valgrind unavailable); non-Windows gameplay runtime, external Python Discord credential, manual human campaign playthrough, production/WAN soak and full formal Windows sanitizer coverage are recorded as WAIVED BY PROJECT OWNER / NOT TESTED in `KNOWN_ISSUES.md` (not PASS).
- Public visual documentation and benchmark CI validation: PR #29 25/25 checks PASS at head `92b7942` including Sphinx documentation build with warnings-as-errors, Quick Linux TSan + ASan/LSan/UBSan + native POSIX libcurl loopback tests, Quick Mixed Platforms, and Multi-Platform Windows/Linux/i386/ARM64/musl/macOS/Android/WASM builds plus release package; the macOS Apple Silicon artifact-upload `ENOTFOUND` was a transient infrastructure failure that passed on rerun. Historical pre-release CI evidence preserved; superseded by the final Stable release.
- Fixed unsynchronized Discord transport configuration reads, Windows `WideCharToMultiByte` header buffer sizing/null handling, unbounded shutdown of active native HTTP requests, ignored `curl_global_init` result and UTF-8 truncation splitting multibyte characters. Added regression coverage for concurrent reconfiguration, HTTP 429 actual elapsed retry times (fractional/missing/malformed/oversized `Retry-After`), retry limits, slow endpoints, bounded cancellation, repeated `stop()` and in-flight worker joining; added a Linux ThreadSanitizer CI step (`build-quick-test.yml`). Local MSVC x64 Release/x86 Release/x64 Debug CTest 25/25 PASS; TSan execution pending CI.
- Fixed `commands.db` custom command shortcut expansion: custom commands now use the shared player-chat expansion (`ExpandCustomCommand` + `G_FillChatShortcutValues`) with the invoking player's live context, supporting all eleven shortcuts (`[a]`, `[d]`, `[h]`, `[k]`, `[l]`, `[n]`, `[p]`, `[r]`, `[s]`, `[t]`, `[w]`), ET color preservation/restoration, existing `[n]`/`[d]`/`[1]`..`[9]` placeholders, `[d]` target-vs-last-killer conflict handling, RCON context safety, sanitized non-recursive bounded expansion, and preserved semicolon/playsound commands. Runtime verified alive/dead against normal chat; evidence in `SHORTCUT_VALIDATION.md`.
- Fixed the LAST STAND notification displaying a literal `\n`: `src/game/Client.cpp` now sends an actual newline escape in the `cp` command.
- Redesigned `!help`: grouped authorized commands into `^1PA^3RAZ^4IT^2 Server Commands`, `Admin Commands` and `Funny Commands` (dynamic `commands.db` custom commands), white five-column auto-width alphabetical layout, category counts, separators/blank lines, total count, hidden empty categories, `!help server|admin|funny|commandname`, unauthorized detail denial, and paged bounded output via `Page::report`; verified with 229 custom commands (322 total at admin level) on real ET:Legacy client with screenshots; evidence in `HELP_REDESIGN_VALIDATION.md`.
- Isolated ET:Legacy 4.0.0 server smoke verified boot, legacy DB v2->v3 migration with `quick_check=ok`, config validation, perf output, destructible init, event/audit export, verified backup and WebAdmin mute/unmute; test process stopped afterwards.
- Authorized live Discord validation: native Windows queue delivered all seven event kinds (kill, join, leave, match start/end, chat, audit) to a real forum-channel webhook; 10 messages, all HTTP 204 attempts=1, prefix `[PARAZIT 4.0.0 TEST]`, mention parsing disabled, credentials kept only in isolated private config and runtime removed. The first live attempt exposed missing forum `thread_name` support (HTTP 400/220001), fixed and retested; details in `DISCORD_LIVE_VALIDATION.md`.
- Fixed roadmap console/chat output showing literal `\n` (`parazit_roadmap.cpp` competitive/status prints and LMS center print); added `maprate` console alias because `rate` is shadowed by the ET client network cvar.
- Windows x64/x86 Release and x64 Debug builds PASS; CTest 25/25 on all three; Python discovery 68 tests / 67 pass / 1 known Windows `crash_supervisor_test` error (`systemd-analyze` missing); local mock Discord 429->204 native transport PASS; WebAdmin/Discord/Watchdog/RCON tests PASS.
- Isolated real-client runtime validation: LAST STAND notification, dynamic rain and live snow weather, destructible init, `maprate` rating/audit, season/ELO/clan/career/mastery commands, bot-excluded claim failure path plus two-real-client human-vs-human daily/weekly reward claims (+10/+25 XP) and idempotent repeat rejection, full `radar -> oasis -> goldrush -> radar` campaign cycle in gametype 4, progressive Omni-Bot stress (8/16/32/48/60/63+client) and SQLite integrity evidence recorded under `build/runtime-mandatory-400-final/evidence/` and the 4.0.0 reports.
- Cross-platform CI builds PASS on pull request #29: Windows x86/x64 MSVC and cgame/ui, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel and Apple Silicon universal modules with glibc load checks, Android arm64-v8a/armeabi-v7a/x86/x86_64 modules, WebAssembly cgame/ui/game, quick Linux builds, release package assembly, and Sphinx docs. Runtime compatibility on those platforms remains to be validated separately.
- Historical development checkpoint: cross-platform gameplay runtime (Linux/macOS), external Python Discord webhook delivery, production/long-duration Web Admin soak, packet loss/reorder injection, full upgrade/rollback matrix, dedicated heap-profiler coverage and Windows sanitizer runtime were listed as remaining pending at that time. The final Stable release records these as WAIVED BY PROJECT OWNER / NOT TESTED (not PASS); see `KNOWN_ISSUES.md` and the Stable release entry above.

## 3.4.0 (Development candidate)

Development candidate built on the 3.2.6 Stable baseline. Not published as Stable; see `PARAZIT-3.4.0-Development-Reports` for validation status.

### Added

- Original PARAZIT-Mod 3.2.6 Stable menus and visual interface are retained/restored exactly: main menu, in-game menu, Limbo, vote, controls/bind menu, general options, graphics settings, HUD options, fonts, colors, backgrounds, textures, layout and PARAZIT-Clan branding from the 3.2.6 source/PK3 assets. The 3.4.0 UI redesign theme, unified hub, HUD editor widgets, crosshair selector, client CVAR configurator and graphics profile presets were removed.
- Player Profile 2.0 SQLite backend (`PRAGMA user_version 2`): per-weapon lifetime statistics, match history with configurable retention, personal records, kill assists, prestige claims, achievement unlocks with configurable thresholds, server-enforced leaderboard/history privacy mask and `quick_check` integrity validation. The original 3.2.6 Player Profile menu remains in use; the extended data backend stays compatible with the legacy profile protocol.
- Configurable notification switches: `g_parazitNotifyAssist`, `g_parazitNotifyMultikill`, `g_parazitNotifyStreak`, `g_parazitNotifyFirstBlood` retain XP/statistics while allowing servers to silence announcements.
- Structured PRZAC log retention via `przac_logRetentionDays` (default 30 days; unparseable lines preserved).
- Read-only server-authoritative `securitypanel` and `adminpanel` commands with client response handlers; security details require `evidenceReview`, administration details require an authenticated admin level, and credentials/private configuration/raw logs are never sent to clients. Original 3.2.6 menus remain in use for UI operations.
- Bounded private CSV report export (`reportexport`) for authorized report reviewers, writing sanitized 90-day report history to `przac/reports/reports-<epoch>.csv` with formula-injection protection and rate limiting.
- SQLite leaderboard/profile indexes (`idx_player_stats_leaders`, `idx_player_stats_xp`, match/weapon/achievement indexes) and a reproducible SQLite microbenchmark script (read queries and write transactions). On the synthetic benchmark dataset the leaderboard query median improves by an order of magnitude and the 64-player totals flush transaction is about 73x faster than per-row autocommit.
- Opt-in acknowledged NCS/XCS transport (`parazit_syncAck` serverinfo, `ncsproto` client userinfo, `ncsblock`/`ncsack`, bounded request IDs on `xmod_request`, `parazit_sync_started`). Compatible clients exchange at most four data commands plus a marker per window; clients without `ncsproto=1` keep the legacy paced path and older servers remain compatible.
- Opt-in queued disconnect delivery (`parazit_dropack` client userinfo, `xmod_drop`/`xmod_dropack`) for map-restart rejections and other in-game drops; clients without the capability keep the immediate engine drop path.

### Modified

- Version metadata updated to 3.4.0 with experimental release channel for the unpublished development candidate.
- Existing `parazit.cfg`, `parazit-bind.cfg`, PRZAC rule templates and generated server/client CVAR references were regenerated from source; no new ForceCvar rules were added for personal HUD/UI preferences.
- Profile requests keep the existing 18-field legacy protocol and add separate `parazitprofilemeta`, `parazitweapon` and `parazitmatch` commands so older clients/servers remain compatible.
- NCS resources reject quote/control characters and values exceeding the 1022-byte reliable command limit before replacing the last usable entry; XCS commands are length/quoting validated and multi-command endgame phases count every sent command against the per-client budget.

### Fixed

- Preserve existing player statistics, progression, privileges, reports and PRZAC rule precedence while migrating existing databases in place; duplicate columns are handled silently and new profile tables are created idempotently.
- Keep the 3.2.6 Panzerfaust, PANZER CAM, Molotov, corpse, sandbag, weapon, SQLite and PRZAC behavior unchanged; no external media package is required or referenced by the official PK3.
- Server stability audit against Xmod `dev-265`: reclaim expired event entities and bound flame/impact effect creation under entity pressure; close campaign parser buffer/field/index bugs and guard invalid campaign state; bound campaign map XP history and legacy XP cvars to complete maps that fit; validate scripted mover durations; fix off-by-one client index bounds in match stats, intermission weapon stats and crosshair entity classification.
- SQLite schema creation/migration and profile save operations now run atomically as transactions, preserving existing player data and verified backups on failure.
- Max-Lives enforcement stores full 40-character authenticated GUIDs, checks fresh authenticated identities, and no longer bans shared NAT IP addresses or applies IP bans from ClientBegin.
- Hitbox accuracy audit: advanced hit mode 5 reports the right torso as `ZONE_TORSO_RIGHT`; mirrored lean rotation guards for hit modes 4-6 are retained and regression-tested; `cg_delag 0` opts out of rewind, missing `cg_delag` stays enabled, `g_antilag 0` disables rewind, and exact-frame snapshots avoid unnecessary ghost interpolation.
- Omni-Bot lifecycle hardening: managed fill bots are dropped and `omnibot_playing` resets to `0` when Omni-Bot is disabled or its library fails to load; carried bots are rejected on map restart after disabling; deferred map-goal overflow no longer triggers a fatal error; entity/client handles, console arguments, MG42 name copies and null entity-event paths are bounded and guarded; init/shutdown reset smoke-grenade, MG42 and deferred-goal caches and avoid double initialization.
- Server hot-path optimizations: landmine/tripmine counters use one entity pass per frame instead of four; friendly artillery hints gather pending shells once per frame instead of scanning entities per client; airstrike configstring updates build one bounded string instead of repeated info-key updates; NCS value validation measures and validates in one pass without formatting a temporary prefix. Added repeatable offline hot-path and SQLite write-transaction benchmarks.
- 64-slot team-info reliability: `tinfo` no longer exceeds the engine's 1022-byte reliable-command limit when a team holds ~40+ players. Legacy clients receive a bounded prefix, clients advertising `parazit_tinfo=1` receive ordered `tinfo2` chunks, and Omni-Bot clients are skipped for this HUD-only update. Verified on an isolated ET:Legacy server with 60 Omni-Bot clients across `map_restart` and a map change with zero reliable-overflow warnings.
- Restored the exact 3.2.6 Stable `pak/ui` menus/assets and `src/ui/ui_main.cpp` implementation; removed 3.4.0-only `prz340` theme assets/shader, `parazit_hub.menu`, graphics profile preset cfgs, theme generator and HUD editor widgets/cvars. Backend protocol, SQLite, PRZAC, Omni-Bot, hitbox/antilag, transport and stability/performance improvements remain intact.
- Fixed reliable client-command delivery for cgame admin/report actions (`reportexport`, `securitypanel`, `adminpanel`, `parazitServerConsole`, `parazitAdminCmd`, multiview/follow) under ET:Legacy `sv_floodProtect 1`: commands now wait for the 1 s quiet window instead of being silently ignored during PRZAC module scan traffic. Live `/reportexport` revalidated with default flood protection.
- Final blocker validation: 1199 ms hitch traced to synchronous `map_restart`/world load (zero steady gameplay hitches); in-game hitbox modes 4/5/6 visual overlays/stances and standing/crouch/prone hit traces verified (moving/lean hits not tested); capability-less ET:Legacy/ET 2.60b fallback harness verified (63 bots+1 client vid_restart/map_restart/reconnect; ET260 connect/join/limbo+map_restart); campaign single transition, repeated map transitions, XP/Profile persistence, SQLite backup/rotation/restore, PRZAC retention, live CSV export and permission checks verified; real 3.2.6-vs-3.4.0 server CPU/RAM/status comparison at 16/32/48/63 Omni-Bots recorded without overall gain claims. Exhaustive menu navigation/resolution testing explicitly waived by project owner; 3.4.0 remains a local release candidate pending cross-platform CI and remaining profiling/test items (see `RELEASE_READINESS.md`).
- Runtime validation (isolated loopback, final local package): real ET:Legacy 2.86.2 and ET 2.60b graphical clients connected with `fs_game parazit`, loaded the 3.4.0 PK3/modules, selected a team, spawned and rendered HUD/gameplay; Player Profile 2.0 profile data and original menus rendered; `vid_restart` and `map_restart` passed; progressive Omni-Bot 0.93 stress populated balanced teams and all classes with combat, voice, respawns and objective events while monitoring CPU, RAM, frame hitches and reliable-command overflows (including 63 bots + 1 real client for 30.1 minutes; server-only 64-bot target capped at 63 bots by engine `No free slots!`). ET 2.60b requires `com_hunkMegs 256`/`com_zoneMegs 64` for 3.4.0 assets; non-fatal legacy HUD shader image warnings are recorded in the compatibility report. See `PARAZIT-3.4.0-Development-Reports/RUNTIME_VALIDATION.md` and `OMNIBOT_STRESS_TEST.md`.

### Added

- Enable chat text shortcuts by default (`g_shortcuts 1`; `0` disables). Support all eleven shortcuts (`[a]`, `[d]`, `[h]`, `[k]`, `[l]`, `[n]`, `[p]`, `[r]`, `[s]`, `[t]`, `[w]`), preserve original ET nickname color codes, restore the surrounding chat color after expanded names, and keep expansion bounded, non-recursive and safe. Stale player references reset after disconnect or slot reuse; `[p]` remains team-only.
- Add advisory Windows Authenticode validation with WinVerifyTrust, publisher certificate extraction and SHA-256 module digests alongside the historical MD5/SHA-1 reports. Legacy clients and servers remain compatible; client trust never overrides server deny rules, and diagnostics are bounded and sanitized.

### Modified

- Put Key Bindings first in PARAZIT Options and split the controls into Combat, Score & Stats and Spectator pages. Existing keys, personal settings and the optional profile remain compatible.
- Show a two-digit player slot on each MultiView feed and right-align incomplete rows. Cache name clipping and skip scene capture while scores or other blocking screens are visible.
- Parse ForceCvar range limits when the policy changes. Continue checking client values on each update.
- Replace the Molotov bottle cap with an original procedural cloth wick/wrap and add an animated flame 1.75 times the Engineer Bomb fuse flame plus subtle smoke at the bottle mouth, covering first-person, third-person and thrown projectile views without gameplay changes.
- Cross-build macOS ARM64 on an Intel runner and verify Universal binary architectures during packaging.

### Fixed

- Speed up Linux CI dependency installation by replacing the slow Azure Ubuntu mirror with the official Ubuntu archive, bounding APT timeouts and retries, and installing only the required POSIX MinGW toolchains for Windows x86/x64 client builds.
- Build game/cgame on Linux GCC without `q_shared.h` `min`/`max` macros conflicting with C++ standard library headers in the corpse animation rules included by `g_client.cpp` and `cg_players.cpp`.
- Bind the PRZAC TCP listener to loopback when the server explicitly sets net_ip to 127.0.0.1.
- Preserve the full normal death animation on bounded server and client prediction paths, then freeze the matching final pose; continue an unfinished animation on the corpse instead of jumping to its final frame, and reset stale corpse lean/yaw transitions.

## 3.2.5 (Stable)

### Added

- Configure 36 shortcuts in PARAZIT Options > Key Bindings. Choose the spectator slot and reinforcement period, confirm conflicts, read assignments on a darker panel and restore the profile with a second click.
- Show a burning fuse on the held and thrown Engineer Bomb. Add lifetime rank insignia to player profiles, Medals and Leaders.

### Fixed

- Draw a gold Recruit stripe in profiles, Medals and Leaders. Stock ET only ships rank textures 2 through 11.
- Refresh the SQLite display name at sign-in and on accepted player renames. Keep the same account, rank progress and statistics.
- Keep team colors under spectator rows, show scoreboard pagination and add in-game feedback for records, hit regions, SMG rankings, report history and mod information.
- Retain the death animation tracks during the grounded wait before limbo to avoid switching to a generic pose.

### Modified

- Rotate spectator views on jump and every ten seconds in automatic mode. Prioritize eligible humans before filling remaining windows with bots.

- Ship the PARAZIT-Clan server settings and PRZAC rules in new builds. Include the optional 36-key player profile as a loose configuration file.

## 3.2.4 (Stable)

### Modified

- Ship a new procedural Bomb model with a weathered HD PARAZIT crest for both teams, including held, thrown and pickup views. Weapon rules and team animations are unchanged.
- Reshape the seven Engineer sandbags with offset seams, compressed corners and muddy woven cloth. Keep the existing collision and placement rules.

## 3.2.3 (Beta 2)

### Fixed

- Preserve the recorded death animation when creating a corpse. Fall back to the stock pose if the animation is unavailable.
- Separate spectators under a neutral heading during play and account for the heading when paging through large rosters.
- Keep player name colors in lifetime leaderboard rows and PRZAC status reports. Reset the color before totals and status fields.

### Modified

- Stagger the Engineer sandbag courses and add woven seams and rounded ends within the original model bounds.

## 3.2.3 (Experimental)

### Fixed

- Reset score requests and award data between rounds, validate selected client indices and clear awards for connected players in sparse slots.
- Run integration and native Linux checks on the 3.2.3 development branch.

## 3.2.2 (Development candidate)

### Fixed

- Stop PRZAC from permanently banning players running Avast, AVG or Norton security software: the legitimate `aswhook.dll`/`aswhookx.dll` AV hook modules were flagged by the broad `hook.dll` cheat signature. Module-name matching now compares whole basenames with `*` as the only wildcard, cheat databases support trusted `allow` rules that win over enforcement rules in any order, and the known AV hook basenames are exempt from name-based signatures (the MD5 denylist still applies to their content). Servers must remove existing `aswhook.dll` false-positive bans from the admin database.

### Modified

- Synchronize experimental build and package version metadata, current source-derived CVAR history, integration checks and recovery documentation. Run the existing full platform matrix and documentation workflow without creating tags or publishing a Stable release.

## 3.2.1 (Development)

### Added

- Optional external Linux systemd supervisor example with bounded failure restarts, clean-stop semantics, and existing identity-based database persistence. Includes an offline unit/SQLite fixture and operator checklist; no client-slot or live match restoration.

## 3.2.0 (Development)

### Added

- Optional team-only Tactical Ping through the existing voice chat route, using server-traced static map surfaces, voice mute/ignore/spam rules and a temporary client HUD marker. Default server setting off.

## 3.1.10 (Development)

### Added

- Optional original HD tracer gradient without changing tracer selection or geometry, no new audio. Default off.

### Fixed

- Validate tracer geometry and movement lifetime, and recalculate trajectory after muzzle-tag adjustment to avoid overshooting the existing impact.

## 3.1.9 (Development)

### Added

- Optional temporary destructible Engineer sandbags, original generated cloth barricade art, protected placement, per-player/team/global caps and automatic cleanup. Default off.

## 3.1.8 (Development)

### Added

- Optional damped helmet tumble and impact settling with existing models; `cg_parazitHelmetPhysics 0` by default.

### Fixed

- Guard missing helmet client/character/tag data and use a pose-based placement fallback.

## 3.1.7 (Development)

### Added

- Local `inspect` command for a procedural first-person firearm pose that cancels on combat, weapon or view changes. No change to firing, ammunition or protocol.

## 3.1.6 (Development)

### Added

- Optional Last Stand, default off: a qualifying lethal firearm body hit leaves 1 HP once per spawn, with temporary half movement speed and no invulnerability.

## 3.1.5 (Development)

### Fixed

- Clear cosmetic suppression when normal HUD rendering is bypassed.

## 3.1.4 (Development)

### Modified

- Replace AC scoreboard letters with an amber shield representing only authorized, current PRZAC heartbeat status, not verified integrity.

## 3.1.3 (Development)

### Modified

- Balance manual/automatic MultiView feeds between teams and show colored player names, class and team icons and approximate remote first-person held weapons.

## 3.1.2 (Development)

### Fixed

- Guard hit-model ghost cleanup/pruning, restore correct manual MultiView team transition, split display controls across accessible menus, guard Player Profile navigation and decouple forced CVAR delivery from PRZAC scan enablement. Runtime validation remains required.

## 3.1.1 (Beta 4)

### Added

- Add server-controlled persistent spectator MultiView: set `g_parazitMultiView "1"` and `g_parazitMultiViewAuto "1"` in `parazit.cfg` to automatically maintain up to four simultaneous private camera insets for authorized human free spectators. Prefer both teams, refill disconnected or ineligible player slots approximately once per second, and select fresh targets after map changes. Existing 32-slot wire mask, 32 global portal limit, entity reserve and both-team spectator permissions remain unchanged. Set auto to 0 for manual control; manual removal refills while auto is enabled. No client scripts, forcecvars or B4 package required.

### Modified

- Set version metadata to 3.1.1 experimental for the Beta 4 prerelease. This is not a Stable release; Windows interactive gameplay and visual checks are pending unless independently documented.

## 3.1.0 (Stable)

### Added

- Ship the six-language operator help center, complete registered server and client CVAR inventories, PRZAC policy reference, and public CVAR history across released milestones from 2.3.5.

- Add optional client-only muzzle-flash lighting (`cg_parazitMuzzleFlash 0` by default), using each weapon's existing flash color and tag origin without changing stock flash models, sounds, gameplay, protocol, or media.
- Add optional client-only bullet-impact detail (`cg_parazitImpactEffects 0` by default), adding a bounded second dust/debris burst with existing impact materials while preserving stock impact marks, sounds, gameplay and protocol.
- Add optional client-only smoke detail (`cg_parazitSmokeDetail 0` by default), modestly increasing grenade smoke density within the existing bounded sprite pool and preserving stock smoke physics and media.
- Add an original generated PARAZIT round-ready announcer cue (`cg_parazitAnnouncer 0` by default), layered only when the existing announcer setting is enabled; stock countdown and fight sounds remain unchanged when disabled.
- Add optional animated PARAZIT logo presentation (`ui_parazitAnimatedLogo 0` by default) using the existing original logo texture and a restrained shader pulse; the stock static logo remains unchanged by default.
- Add optional dynamic PARAZIT menu background (`ui_parazitDynamicBackground 0` by default) using a restrained shader luminance pulse on the existing original panel art; the stock static background remains unchanged by default.

- Add optional native private Evidence Review dashboard (`g_parazitEvidenceDashboard 0`), combining current PRZAC status, authorized aggregate cheating-allegation counts and map-local SMG review samples for a selected authenticated player. Explicit request, separate permissions, transient 30-second snapshot and no automated enforcement.

- Add optional private match-local SMG review statistics (`g_parazitSuspiciousStats 0`), collecting only direct positive human enemy hits from authoritative MP40, Thompson and Sten shots, with per-weapon sample minimums and conservative ratios. Authorized reviewers can inspect raw counts using `/reviewstats SLOT`; no automatic verdicts, enforcement, public leaderboard or database changes.

- Add optional authenticated Player Report System (`g_parazitPlayerReports 0`), private SQLite history, target confirmation, bounded descriptions, persistent duplicate/cooldown/daily limits, and authorized reviewer status changes. Reports are evidence for manual review only; no automatic punishments.

- Add an original PARAZIT Welcome guide accessible from PARAZIT Options, displaying the connected server and class/fair-play guidance, with native shortcuts to server info, Player Profile, Cameras, Website and community. Optional one-time display on the next in-game menu opening is off by default; Continue and Do not show again preserve the user's choice.

- Add optional Objective Progress HUD (`cg_parazitObjectiveProgress 0`), displaying the local team's confirmed completed/total and numbered open, complete, failed or unknown map-script objectives below the existing round timer. No new server data, guessed objective classifications or duplicate construction/dynamite indicators.

- Add optional Best Kill of the Match (`g_parazitBestKill 0`), using original direct firearm kill events and configurable distance/headshot scoring, with spawn and repeat-pair exclusions. The existing Roll of Honor performance page shows the captured winner, weapon, distance, headshot and match time. No XP, persistent statistics, new wire fields or replay.

- Add opt-in spectator MultiView (`g_parazitMultiView 0`). Reuse native private snapshot portals and the existing 32-slot mask with up to four inset views per authorized free spectator, strict ID and permission checks, immediate lifecycle cleanup and a global portal cap. The legacy snapshot-mutating window UI remains disabled; no private ammo/health packing, new protocol fields or live-player access.

- Add optional cinematic styling for the existing private kill-camera inset (`cg_parazitCinematicDeathCam 0`): bounded inward zoom and lifetime bar. Restrict its lifetime to the local player's actual death transition, clear stale state across respawn/map changes, and suppress spectator, Limbo, demo and unrelated camera views. No new snapshot or recorded replay.

- Add optional Sniper Breath Control (`g_parazitSniperBreath 0`): hold the existing Sprint control while stationary with a ready classic scoped weapon to spend existing stamina for faster stock aim-spread recovery. Server and client share the movement rule; normal sway formulas, minimum sway and recoil remain unchanged.

- Add optional Weapon Melee (`g_parazitWeaponMelee 0`) with an unbound `weaponmelee` control, server-validated close-range enemy-only contact, per-life cooldown and a local first-person swing. Classic handheld primary weapons only; reuse the knife damage/stat/obituary category and existing media, with no new weapon identity or dedicated third-person animation.

- Add optional own disguise status label (`cg_parazitDisguiseStatus 0`), extending the existing uniform icon with active/lost feedback from local snapshots only. No additional enemy disguise detection.

- Add optional high-contrast friendly artillery warning banner (`cg_parazitArtilleryAlert 0`); use the existing private friendly-zone signal with immediate entry, periodic refresh and timeout/exit cleanup. Stock hint remains the default.

- Add optional visual suppression (`cg_parazitSuppression 0`): bounded, fading screen-edge darkening from nearby visible enemy wall impacts, including manned MG42 impacts with a known hostile shooter. Disabled by default; no Bullet Whizz audio, aim/movement changes, statistics or network fields.

- Add optional animated kill feed (`cg_parazitKillFeedAnim 0` by default), with bounded eased entrance, synchronized icon/text motion, existing fade timing and independent speed in Display. Existing obituary filtering, chat, other popups and kill notifications remain unchanged; guard zero-duration fades.

- Add opt-in context-aware death animations (`g_parazitDynamicDeaths 0` by default): server-side selection among existing stock death animations for prone, headshot, explosive, melee and default deaths, preserving the stock death script, sound and fallback when disabled or when a model lacks a named animation; no new state, protocol or assets.
- Add opt-in advanced wound effects (`cg_parazitWoundEffects 0` by default): client-only region-aware extra blood streaks and flesh mist on existing bullet/missile flesh impacts, with configurable intensity and throttle, using existing generated media and no server or protocol changes.
- Add opt-in advanced weapon recoil (`cg_parazitWeaponRecoil 0` by default): client-only scaling and bounded accumulation of existing view kick with configurable recovery speed and maximum kick angle, leaving stock recoil, hit registration and server state untouched when disabled.
- Add opt-in shell shock (`g_parazitShellShock 0` by default) from qualifying enemy explosion damage: a private self-only, bounded severity/duration state with configurable intensity plus optional client screen, camera-sway and audio effects (`cg_shellShockEffects 7`, each bit independently removable, including an Off setting).
- Add opt-in explosion mobility penalty (`g_parazitExplosionSlowdown 0` by default): bounded per-life severity and duration from qualifying enemy explosion damage, scaling server movement speed, cleared on expiry, death, respawn and disconnect.
- Add opt-in arm and leg injuries from direct enemy hit volumes, with bounded severity and duration, configurable spread/speed penalties, Medic-pack treatment, and server-validated Medic injury detail in the existing health HUD.
- Add opt-in server-authoritative bleeding (`g_parazitBleeding 0` by default), bounded bleed rate/duration controls, Medic-pack treatment, and a private self-only HUD cue controlled by `cg_bleedingIndicator 0`.
- Add optional `cg_advancedHealthIndicator` for own current/capacity HP and color thresholds, plus Medic teammate HP, distance and current injury severity in existing crosshair/support readouts.
- Add optional `cg_constructionProgress` for the current construction stage percentage and progress bar on the Engineer cursor hint. Both options default to off and are available in Display.

- Add an optional original hitmarker (`cg_hitmarker 0` by default) for existing enemy hit notices, with distinct body/head shapes, two palettes and bounded duration. Existing hitsound settings remain independent.

- Add optional directional incoming-damage HUD (`cg_damageIndicator 0` by default) with eight source sectors, neutral world-damage feedback, adjustable colors, opacity, duration and intensity. Reuse existing local playerstate damage events.

- Complete optional hitmarker feedback with a distinct confirmed enemy elimination cue (`cg_hitmarkerElimination 0`) and independent general hitsound (`cg_hitmarkerEliminationSound 0`) from the existing private `xkill` command.

- Complete optional Engineer construction HUD with separate emplaced-gun repair progress and the exact objective name/stage on compatible servers; private opt-in `xbuild` metadata with expiry and legacy fallback.

### Modified

- Clarify source and asset licensing, preserve existing grants, include the full Apache 2.0 text, and require written authorization for rights-verified future reserved material and unauthorized official-identity use.
- Replace the two optional unarmed dynamite appearances with original brown and weathered red-brown bundle media; stock mode 0, armed charges and archived variant values remain unchanged.
- Replace both existing Bomb weapons' small projectile, held body, pickup and HUD artwork with original riveted, weathered-metal spherical media. The projectile is visually larger without changing its damage, collision, ammunition, sounds or throw timing.

### Fixed

- Fix overlapping text on the Player Profile sub-pages (Ranks, Challenges, Achievements & Medals) and on the PARAZIT Display page: half-width toggle pairs no longer print their values over the neighbouring label, large header rows no longer collide with the captions beneath them, and long value labels are shortened to fit their items. Verified live in ET:Legacy at 800x600.
- Restore the maintainer-supplied original PARAZIT logo at `watermark/parazit.tga`, register it for the default and legacy watermark names, preserve fade/opacity, and make both the logo and shader mandatory package media.
- Defer and retry the client authentication reply to `guid_request` until the engine client-command flood interval elapses. Replies sent immediately during the warmup-to-round restart burst could be dropped silently, leaving already-connected players unauthenticated (blocked chat and profile/statistics) until reconnect.
- Ship PARAZIT-only sprite shader definitions in `scripts/` so the engine loads them; `sprites/medic_revive2` previously fell back to the default shader with a registration warning, and the other command-map/objective sprites lost their blend settings to implicit texture fallback. Add the missing original `objective_blue`, `objective_red` and `undercover` sprite textures referenced by existing registrations.
- Keep staged relative paths in the documentation release archive; basename-only entries collided across the six language guides and root-level document copies, failing the multi-platform release packaging.
- Bound team-info row count and client indices before updating client HUD data.

### Release validation

- The earlier interactive-test waiver has been withdrawn; real gameplay and visual validation are mandatory and remain pending until supported by evidence. Compilation, automated regression, strict Sphinx, actual Wiki synchronization and verified package checks remain mandatory before publication.

## 3.0.0 (2026-12-16)

### Added

- Add optional level-four secondary choices without XP changes (g_weapons bit 8388608).
- Update hit history on clock resets and use a small collision volume for player mortar projectiles.
- Reject ambiguous client package paths across platforms.
- Add server-approved vote presets via `/callvote custom NAME` and `g_customVotes`.
- Add `/hitregions`, optional Lua `et.GetHitRegions(slot)`, and `/smgranks` for current session statistics.
- Add graphical death popups with `cg_obituaryLocation 2` and correct standalone Limbo card cropping.
- Add `cg_liveStats 1` for kills, deaths and score from the latest scoreboard update.
- Add `/scorePage` to cycle overflow rows on the scoreboard, including spectators.
- Add an optional short weapon bank overlay with `cg_compactSelector 1` and fireteam health bars with `cg_drawFireteamOverlay 2`.
- Match all six speedometer settings to their units and optional peak speed. Expose live statistics, quick slots, fireteam health bars and graphical obituaries under Display.
- Reset the speed display on round restart and bound its refresh interval to 0-1000 ms.
- Add a manual HUD countdown. Use `/reinfTimer 30` to repeat every 30 seconds, `/reinfTimer` to resynchronize and `/reinfTimer 0` to stop. The timer resets on round restart.
- Display the configured public server website during loading.
- Add an optional global heat override to `g_weapons` (4194304), including mounted guns.
- Add six original custom crosshair options (K-P) with primary and alternate layers.
- Add optional per-player cooldowns for airstrike markers and artillery calls.
- Add a server setting for dropped health and ammo pack lifetime, including packs dropped on death.
- Add optional Medic CPR with a full class charge cost and feedback when the charge is insufficient.


### Fixed

- Fix the retired asset importer documentation link to the repository-level third-party notice.

- Expose existing CPR and scoreboard paging commands in Misc controls.
- Include successful CPR in revive awards and standard Medic_Revive logs without syringe statistics or XP.
- Reset speedometer samples on player changes and clock rewinds; align the menu refresh range with 0–1000 ms.
- Reject invalid crosshair sizes and missing primary shaders.
- Add regression checks for speedometer choices and unique control bindings.

- Keep Player Profile pages registered with older menu lists and reduce text sizes across the gold profile panels.
- Restore stock map alarm entities and sirens.

### Modified

- Support per-weapon projectile flight, impact, distant-impact and water-impact sounds in client weapon scripts.
- Apply combat-media verification and include attribution notices in local as well as CI packages.

### Removed

- Retire M1 Bazooka, BAR, StG44, MP34 and PPSh; permanently remove their loadouts, dedicated media, settings and commands, while keeping former network IDs and historical statistics reserved.
- Remove the custom Panzerfaust replacement media and use the standard ET model, textures, sounds and Limbo card. Preserve the Panzerfaust missile camera, guidance, and shared gameplay enhancements.

- Retire Panzerschreck while reserving its network identifier and statistics slot.
- Remove Engineer Alarm Trap and Bullet Whizz.

## 2.6.0 (unreleased)

### Added

- Add an optional hand-grenade throwback command using the existing kick speed and cooldown. Redirected grenades keep their original fuse and damage attribution.
- Add optional one-use Engineer alarm traps that confirm arming for the Engineer, show a larger bell with an ALARM label and red exclamation mark when aiming at a friendly hand-cranked siren supported by solid ground, and emit a local sound when an enemy enters their line of sight.
- Add an optional magazine drop for compatible teammates. Each player can leave one pack at a time, funded by their reserve.
- Add canvas and waxed-paper appearances for unarmed dynamite, with the original model used for armed charges.
- Add optional close-range explosion smoke, debris, an original audio tail, and brief scene lighting with distance and time limits.
- Add M1 Bazooka and Panzerschreck loadouts for Allied and Axis Soldiers respectively to Weapon Select on servers with `g_parazitLaunchers 1`. Each weapon has original world and first-person MD3 models, textures, icons, animation and synthesized sounds.
- Add distinct M1 Bazooka and Panzerschreck projectiles, impact attribution and inset camera labels.
- Track shots, hits, kills and deaths by launcher variant with `/arsenalstats` in opted-in test clients. Use variant identity for equipped HUD icons, dropped models and ammunition compatibility.

### Fixed

- Show separate shot and hit counts for M1 Bazooka and Panzerschreck in Limbo.

- Fit Player Profile statistics and leaderboard rows within their panels, including long player names.

- Match launcher card colors and labels to the standard Limbo weapon cards and render both launchers with original gloves, sleeves and flash effects. Refine wood and steel textures.
- Exclude retired arsenal slots from multiplayer inventory and media registration while preserving wire IDs.
- Fit Weapon Select labels inside the Limbo cards and give WWII arsenal entries short, readable names.
- Place projectile and death camera insets on the right below the mission HUD and keep their pitch aimed toward the terrain. Preserve the last heading during vertical flight.
- Keep the overhead artillery camera on the target from the fire mission request through the final impact.
- Reject out-of-range weapon bank commands, stop backward cycling when a bank is empty, and keep weapon order in the shared bank table.
- Color connection announcements while preserving player name colors and IPv4 masking.
- Block secondary player pushes when solid geometry obstructs the target.
- Refine the Engineer siren with worn olive paint, blued steel, and a wooden crank grip.
- Precache the Engineer siren and suppress placeholder axes while a general entity model is unavailable.
- Prevent slow loading-screen draws from forcing another redraw for each registered asset.
- Restrict dragging of wounded players to nearby teammates and prevent pulls through intervening geometry.
- Preserve primary reserve rounds and rifle grenades when weapons are dropped. Block manual drops while using deployed or mounted weapons.

### Modified

- Keep only active settings in the generated `parazit.cfg`. Document defaults, descriptions, configuration ownership and engine-managed CVARs in the server CVAR reference.

## 2.5.3 (2026-12-11)

### Added

- Show a directional marker and distance for Medic, Need Ammo, and Need Engineer voice requests to teammates in the matching class, with an optional two-second inset for visible teammates. Engineers also receive the requesting teammate's marker for primary, secondary, and fireteam objective demolition calls.
- Add configurable Panzerfaust rocket speed, aim guidance, and line-of-sight homing. Default rocket behavior stays the same.
- Let players share one full magazine from their own reserves with a nearby teammate and let Field Ops see the primary-weapon ammo status of the teammate under their crosshair.

### Fixed

- Deliver native connection announcements to the joining player and existing clients after the player enters the game.
- Align country names with legacy GeoIP IDs and preserve IPv4 masking when the country is unavailable.

## 2.5.2 (2026-12-10)

### Removed

- Remove Landmine Cam and reserve its former mask bit for compatibility.
- Remove the unreleased Gun Game and Zombie Mode prototypes and their settings.

### Added

- Add a combat page to the Roll of Honor with ten weapon awards, Revenge King, and Best Multikill. Existing round awards remain available.
- Add a performance page for survival, kill distance, deaths, selfkills, team support, medic contribution, and Match MVP.

- Implement all nine requested native random events: Knife Party, Sniper War, Panzer Madness, Low Gravity, Speed Madness, Unlimited Ammo, Headshot Only, Random Weapon, and Double XP; restore overridden server settings when events end or stop.
- Add nine configurable random events for knife, sniper, panzer, movement, ammo, headshot, weapon, and XP gameplay; random events remain disabled by default and restore temporary settings.
- Add three original Bullet Whizz sound variants, near-miss playback, and an archived client sound preference.
- Add automated coverage for mode progression helpers and a manual 2.5.0–2.5.2 graphical/gameplay checklist covering profile progression, combat notifications, camera privacy, alternative modes, and transitions.
- Document game-mode settings, configuration, defaults, valid ranges, installation, and runtime checks in English.

### Modified

- Replace the clan submenu with PARAZIT-Mod Credits, including project attribution, the official website, and GitHub.

- Enable the five server-authorized projectile camera feeds and private kill camera in the native defaults and distributed `parazit.cfg`; administrators can still disable each category.
- Add separate server authorization and a client preference for the native Limbo objective camera; it is enabled by default and restricted to dead players or spectators.
- Separate optional Windows process-memory fingerprint scanning from loaded-module reporting; memory scanning now defaults to disabled and requires `przac_memoryScan 1`.
- Keep Objective gameplay unchanged by default and reuse the engine's existing Last Man Standing implementation.
- Generate the new server settings from native cvar registrations.
- Generate English-only comments in server configuration templates.

### Fixed

- Show a numeric HUD countdown for the engineer who arms dynamite on an objective while the charge is in their snapshot.
- Restart the client PRZAC module scan when the server restarts the map, so completion totals exclude reports sent to the previous round. Delimit new scans so late reports from the previous round do not affect their totals.


- Show an explicit message when a Roll of Honor page has no eligible awards.



- Show legacy intermission awards if the extended awards message cannot be parsed.

- Add configurable revenge XP and an optional revenge notification sound.
- Preserve hand grenade ownership and fuse when kicked and add a per-grenade kick cooldown.
- Clear stale revenge targets on disconnect and team changes, and grant revenge only for live kills between human opponents.


- Declare the replicated PRZAC memory-scan flag in the shared client cvar interface so cgame builds compile.
- Update the authentication/map-change regression test to include the renamed PARAZIT helper header so Windows builds remain valid.
- Pin the mixed-platform quick build to Ubuntu 24.04 after the rolling Ubuntu image could not install its declared build dependencies.
- Pin Android, WebAssembly, and release-packaging jobs to Ubuntu 24.04 so the multi-platform build does not inherit incompatible package changes from `ubuntu-latest`.
- Avoid intermittent Ubuntu CI failures by disabling only the unused Microsoft APT feed before `apt-get update` in affected workflows while preserving Ubuntu repositories, signature verification and existing dependencies.
- Ignore the descriptive `configname` header in PRZAC forced-cvar files instead of logging it as an invalid rule.
- Load bounded numeric PRZAC CVAR rules from `przac_cvarFile` and retain built-in protections when the optional file is empty or unavailable.

## 2.5.1 (unreleased)

### Added

- Add optional human-only bounty, nemesis, and match MVP announcements and rewards.
- Add a PARAZIT-styled Camera Options menu for the existing missile camera and optional private kill camera.
- Add a graphical lifetime kill leaderboard to the authenticated Player Profile.
- Add server cvars to configure combat reward thresholds and skill points.
- Add an independent first-blood announcement toggle while preserving the legacy kill-spree behavior.
- Add an optional private post-death camera that uses only the attacker's entity when it is present in the victim's normal snapshot.
- Extend server-authorized missile cameras to hand grenades, deployed landmines, and artillery, with client feed selection and the existing Limbo objective camera.
- Reuse the native attacker-health, oxygen HUD, missile-camera, intermission award, and round-award systems rather than duplicating engine features.
- Add native regression coverage for bounty, nemesis, MVP selection, reward setting bounds, and armed-dynamite protection.

### Fixed

- Replace the outdated main-menu title with the color-styled PARAZIT name.
- Allow the existing canister-kick feature to move loose unarmed dynamite while leaving armed objectives fixed, and reject invalid touch entities safely.
- Keep the optional kill camera unavailable to spectators and followed players, and maintain compatibility with older `xdeath` server commands.

## 2.5.0 (unreleased)

### Modified

- Rename authentication, hashing, server-command and privilege-helper files and namespaces to PARAZIT while retaining legacy GUID filenames and protocol values for compatibility.

- Restored original PARAZIT panel, header, button, and logo art in the in-game main and options menus.
- Restored the PARAZIT Clan menu with links to the current website, Discord and credits menus.
- Packaged the original Limbo background and frame art with the client.
- Built matching public, private and administrator message panels with the original PARAZIT Clan frame, header, accent and button artwork.
- Removed the PARAZIT Clan logo from compact chat dialogs while retaining the original frame, accents and controls.
- Retained the existing message entry, recipient, cancel and send actions in the restyled chat menus.
- Updated in-game credits to PARAZIT Clan and the requested maintainer name while retaining the original upstream credits page.

### Added

- Added the original wide button and red accent assets and shaders used by the chat panels.
- Added an in-game Player Profile with authenticated lifetime statistics, permanent rank and daily and weekly challenge progress.
- Added SQLite progression for eligible enemy kills, with repeat-opponent limits that survive reconnects.
- Added a profile customization menu for persistent titles and selectable avatars, an optional country flag, and a graphical rank progress bar.
- Added graphical rank, daily and weekly challenge, achievement, and lifetime medal pages to Player Profile.
- Added five permanent progression medals derived from anti-farming eligible kills against authenticated human opponents.

## 2.4.5

### Added

- Add scheduled and console-triggered private server snapshots with SQLite verification and retention.
- Add map schedules, weighted rotation, and persisted MapVote popularity.
- Add per-map bot targets, Omni-Bot difficulty, and automatic class selection.
- Add configurable population and warmup skill balancing thresholds.
- Restore same-round XP on eligible reconnects when XP Save is disabled.
- Document offline restoration for player data and server configuration.

### Modified

- Apply PARAZIT and PRZAC branding throughout the source, client menus, HUD, sound paths, and documentation.
- Migrate the local client identity file without changing existing player GUID values.
- Generate versioned Full, client PK3, server configuration, and platform archives with SHA-256 checksums.
- Use the same multiplatform package pipeline for validation and release builds.

### Fixed

- Count previously played maps in rotation age and ignore duplicate entries in weighted selection.
- Label local connections correctly and omit country text when GeoIP cannot resolve an address.
- Persist temporary mute expiration across reconnects and support per-command mute durations.
- Verify the version inside packaged macOS modules and assemble universal bundles with both native slices.

## 2.4.4 (unreleased)

### Added

- Add client options for headshot sounds and headshot, streak, and multikill details in kill notifications.
- Add optional scoreboard ranks and referee and shoutcaster labels.
- Show a PRZAC heartbeat indicator to authenticated viewers with the PRZAC status permission.
- Link the official Wiki from the README.

## 2.4.3 (unreleased)

### Added

- Save authenticated human match statistics and a lifetime kill leaderboard in SQLite.
- Preserve existing team-switch cooldowns across eligible reconnects.
- Add contribution, security reporting, and support guides with GitHub issue and pull request templates.

### Fixed

- Require a new connection before a client can authenticate as a different player.

## 2.4.2 (unreleased)

### Added

- Report received and client-reported module counts for the last completed PRZAC scan.
- Show recent command permission decisions with `!adminaudit` without exposing arguments or player identifiers.

### Fixed

- Give PRZAC heartbeats and paced cvar replies reliable command slots during module scans.
- Exclude the auto-role key and engine passwords from PRZAC cvar replies.

## 2.4.1 (unreleased)

### Added

- Fill objective teams with managed Omni-Bot players while reserving slots for humans.
- Optionally balance human teams during warmup or when an eligible player is in limbo.

### Fixed

- Prevent bots using the loopback address from receiving local referee privileges.

## 2.4.0 (unreleased)

### Added

- Configure inclusive human-player limits per map for objective rotation.
- Optionally filter objective vote candidates by the current population and rotation pool.

## 2.3.8 (unreleased)

### Added

- Native Auto Shoutcaster and Auto Referee grant roles after PARAZIT GUID authentication and a private key challenge. Both roles are disabled by default.
- Display the remaining fuse seconds on the dynamite crosshair and keep the countdown tied to the fuse set when the charge was armed.

### Fixed

- Auto-role verification waits for the connection command burst to clear and retries if the engine throttles the response.
- Space out background PRZAC status and module reports so the engine's flood protection can deliver them to the server.

### Modified

- Standardize PARAZIT identity and authentication names. Migrate the default SQLite database to `parazit.db` with a backup and preserve existing GUIDs and authentication protocol.
- Standardize the PRZAC name, import existing configurations and screenshots, and retain compatibility aliases.

## 2.3.7 — Advanced Map Rotation (unreleased)

V1 adds opt-in objective-mode population-aware fallback rotation: count connected human Axis/Allies players at match exit, choose the small or large administrator map list, select the next valid map in list order (wrap to first), exclude current map and configured voting exclusions, validate BSPs, preserve a valid map-vote winner and fall back to original nextmap if no eligible map exists. Build and runtime validation pending.
## 2.3.7 — Native connection announcements (unreleased)

- Resolve GeoIP country after session initialization and restoration.
- Include country and masked IPv4 in the native human connection announcement; hide other address formats.
- Preserve existing country flag configuration and skip announcements on map changes.


## 2.3.6 — Advanced Map Voting (validated; release publication pending)

- Objective-mode, opt-in map voting with administrator allowlist, exclusions, BSP validation and duplicate/current-map filtering.
- Recent-map history across map changes, minimum map age and oldest-map tie breaking.
- Human Axis/Allies ballots, replaceable votes, rate limiting, and original rotation fallback.
- Graphical intermission menu with map previews, mouse and 1–9 keyboard voting, countdown and live counts.
- V4: green winner highlight, vote percentages, voter total, frozen final counts, voting lock and configurable result display.
- V5: optional randomized candidate sampling across the full eligible allowlist, without duplicates.
- V6: optional disk-backed recent-map history (up to 13 distinct maps), restored after restart; incomplete writes are ignored.
- Generated configuration includes result time, random selection and persistent history; voting remains opt-in.
- Maintainer branding updated to `{PRZ}Gavrila`; upstream copyright and credits retained.

Map Voting V1–V6 is merged into main (018f632). Multi-Platform #41 passed all 27 jobs on retry; Quick Linux and Mixed #37 passed. Documentation #9 passed on the feature branch. The maintainer confirmed V6 server testing. GitHub release publication is pending.

## 2.3.5


- Rebranded public configuration and multiplatform packaging; added client PK3 generation.

Updated: 2026-10-09 · Unreleased

- **Fixed:**
  - Fixed macOS architecture checks and Universal packaging in GitHub Actions; added missing Alpine Linux headers.
  - Fixed configuration documentation lookup on case-sensitive filesystems to unblock Linux documentation builds.
  - Removed a duplicate cvar reference that broke Read the Docs builds on Linux.
  - Store relative admin and PRZAC logs in the mod directory; default PRZAC logs use `PRZAC/PRZAC.log`.
  - Prevented duplicate archive members when rebuilding WASM libraries.
  - Moved VPN API checks off the game thread; cancelled stale decisions after disconnects and map changes.
  - Isolated Unix VPN socket signals and kept DNS resolver code loaded across map changes; preserved musl crash logs.
  - Preserved pointer-sized native engine arguments, including macOS ARM64; corrected musl bot compilation.
  - Prevented repeated Daybreak countdown completion and separated bomb and secret-room counters.
  - Protected `level.db` against overwrites after load errors; atomic saves with a backup.
  - Corrected bomb models, textures and weapon icons.
  - Fixed loading issues caused by oversized MD3 surfaces.
  - Both bombs can be thrown on either team after `/give all`.
  - Fixed Limbo and intermission panels drifting after map changes.
  - Fireteam data is correctly reset and reloaded after `vid_restart`.
  - Corrected the PPSH graphic in the Limbo menu.
  - Applied custom weapon settings consistently on the server and client, including zero values and disabled flags.
  - Reapplied forced cvars continuously and restored them after client restarts.
  - Preserved chat text and special characters; limited PRZAC bulk traffic and adapted UDP screenshot chunks to engine limits.
  - Fixed false PRZAC heartbeat timeouts after connecting, map changes and client restarts; cleared stale client state.
  - Persisted timed and permanent `!nospam` restrictions, sharing one cooldown across text and voice channels.

- **Modified:**
  - Separate host, mod and private settings across three configs without duplicate assignments.
  - Ship editable Antirush rules beside the server modules, outside the PK3.
  - Updated mod version, build metadata and PK3/release names to 2.0.4.
  - Separate Axis and Allies bombs with dedicated models and weapon scripts.
  - Nitmod-style intermission with twelve awards, icons and result values.
  - The game world remains visible behind the intermission menu.
  - Logged objective names for planting, defusing, dropping, returning, capturing and destruction.
  - `g_logOptions`: flag 1 adds local date/time, flag 4 stays unused; flag 32 enables objective logs.

- **Added:**
  - Complete `server.cfg`, `parazit.cfg` and a blank `server-private.cfg` template in release archives.
  - Sphinx documentation and Read the Docs configuration with searchable command and cvar references.
  - Built-in Antirush and VPN admin commands with permissions, help and audit logs.
  - Persistent VPN IP/range lists and authenticated PARAZIT GUID exemptions, compatible with the old Java database.
  - Native Antirush with 30 map presets, objective/trickplant protection, bot holds, class charge drain and an authenticated GUID editor.
  - Integrated PR #192 VPN providers with bundled JsonCpp and native Windows, Linux and macOS support.
  - Extended VPN release builds to Linux x86/x64/ARM64, macOS Intel/Apple Silicon and separate Alpine/musl modules.
  - `weaponcard03.tga` for the PPSH in the Limbo menu.
  - Round counters for sprees, healing, revives and class achievements.
  - Local Linux 32/64-bit builds on Windows without WSL.
  - Updated Windows, Linux 32/64-bit and WASM32 builds.
  - Gitignore rules for the test environment, local tests, screenshots and logs.
  - `/records`, `!records` and `!stats`, with SQLite map records controlled by `g_mapRecords` (default: 1).

- **Removed:**
  - Obsolete bomb models replaced by the new models.

- Physical i7-3770 staging validation (2026-12-29): audit PASS Debian 13.8/AVX/no-AVX2/15.9GB; isolated `/opt/parazit-staging-4.1.0` loopback 27961 with pure-server PK3 modules (17,221,664 bytes), explicit engine/assets/Omni-bot allowlist, production untouched; benchmark A AI OFF CPU avg 7.26%/RSS 127MB, B AI ON idle CPU avg 6.96%/RSS 137MB; direct llama.cpp endpoint 6/6 multilingual/math/translation 4.48-9.59s; 60-minute stability PASS (359 samples, CPU avg 9.40%, RSS max 151.2MB, load max 1.45, 0 ERROR/FATAL/crash, 1132 kills, repeated map changes/HUD_START). Staging stopped cleanly; production AI/game services active. Live human client C-E over WireGuard and raw frame histogram p95/p99 remain pending; Stable not published.

- 4b356ad: added real per-frame gameplay p50/p95/p99/max histogram (1 ms buckets, excludes warmup/map-load/intermission), emitted in `parazit-perf.jsonl`; physical A/B/load frame-time validation and 60-minute stability evidence recorded; production restart journal audited read-only (Restart=always/RestartSec=5; 25 clean exits + 7 status-139; no OOM). Physical staging bundle SHA-256 `3eb1240cc66e0baf61156188ddd3678eccbd5f9c9522ff4ea2811567c687bda1`; CI release artifact `PARAZIT-4.1.0-RELEASE-4b356ad` 20/20 OK.

- 4b5d3c5: assistant model output sanitization keeps supported accented letters (RO/HU/PL) and drops unsupported UTF-8 symbols (emoji, smart punctuation, stray bytes) instead of rejecting the reply; native llama.cpp HTTP transfer cap raised to 25 s (matches deadline); staging SSH-stdio UDP relay tolerates ICMP/WSAECONNRESET; unit tests added. Staging bundle rebuilt (157,711,524 bytes, SHA-256 `41e49e3ca9e7541fb09b185b98aaeec23400decbd83048fb938c19d0e26b9ad8`, qagame SHA-256 `95a0a033...`). Live ET Legacy 2.86.2 connected over encrypted SSH-stdio UDP relay on physical staging; post-fix live model chat/memory/FunnyBotAIChat evidence and ET 2.60b client validation remain pending; 4.1.0 stays experimental, PR #32 Draft.

- dee3995/999fdc2: AI latency optimization - compact system/user prompts (general prompt cap 420 chars, history 180), 32-token reply cap (20-30 words), immediate colored `PARAZIT AI: Thinking...`, `[PARAZIT-AI-PERF]` latency log, Smart Response Cache (32 entries, 15 min, normalized keys), Fast Response Engine memory recall without LLM for EN/RO/HU/PL, ambient bot AI TTL 3 s + 15 s player-activity cooldown and delivery of ambient replies, human questions always ahead of bot chat. Single-model i7-3770 staging benchmark: Qwen3-4B 4.3-9.1 s (old prompt 11.8-16.5 s), RSS 2.69 GiB; Qwen3-1.7B 1.6-4.6 s, RSS 1.34 GiB (recommended for latency); live staging answer 1.69 s. Thinking mode disable verified (0 reasoning chars with `enable_thinking=false`). Staging bundle rebuilt (157,711,821 bytes, SHA-256 `56f585fda1e1c116b62511a76bdb2c057df801654a3f695549ebeff546d6be05`, qagame `4be628a8...`). Production unchanged; 4.1.0 remains experimental, PR #32 Draft until remaining mandatory gates pass.
