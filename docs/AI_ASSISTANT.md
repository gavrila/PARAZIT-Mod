# PARAZIT AI Game Assistant

The optional Game Assistant answers verified, source-grounded questions in
private chat and renders a small server-gated status card in the HUD. It is
never an admin console: it cannot execute commands, change CVARs, select
sounds, access RCON, or reveal hidden enemy information. The existing 4.0.5
Funny Bot chat, audio, commands and media are independent and unchanged when
the assistant is disabled.

## Commands

All routes are typed in chat or through the optional private assistant input
(`messagemodeai`, bind an unused key in `PARAZIT Options > Key Bindings`):

| Route | Purpose |
| --- | --- |
| `!ai [en/ro/hu/pl] question` / `!ask ...` | Verified help on objectives, maps, classes, weapons, public CVARs, configs, binds, HUD, audio, network, Funny Bot and version |
| `!aihelp` | Usage and topic list in the selected language |
| `!aicvar <name>` | Show a curated or generated public CVAR entry and safe syntax |
| `!aibind <action>` | Show the optional template key and menu hint for a bind action |
| `!aiconfig <topic>` | Show config save/backup help |
| `!aiobjective` | Own-team objective progress from real `CS_MULTI_OBJECTIVE` state plus map-script objective summary |
| `!aimap [map]` | Current map or a named stock map's objective summary |
| `!aifunny [command]` | Funny Bot feature/command help from the public catalog |

Language can be forced with `en`, `ro`, `hu` or `pl`; otherwise a small
keyword heuristic selects the language. Replies are sent only to the
requesting human through the existing private `tchat` channel; the question
is not broadcast or written to public chat/admin logs. Existing mute,
no-spam, cooldown and collision checks apply. Exact collisions with existing
custom commands disable the assistant instead of overriding them.

## CVARs and HUD

| Setting | Default (compiled / template) | Behavior |
| --- | --- | --- |
| `g_parazitAIAssistant` | `0` / `1` | `0` off, `1` verified private help, `2` optional local constrained class selection; latched, map restart required |
| `g_parazitAIOllama` | `0` / `1` | `1` enables loopback Ollama fallback for constrained selection when llama.cpp on `127.0.0.1:8089` fails; latched |
| `g_parazitAIOllamaModel` | `qwen2.5:1.5b` / `qwen2.5:1.5b` | Installed Ollama model name; set it to a model available on your server; latched |
| `cg_parazitAIAssistantHUD` | `1` / client preference | Show the top-right assistant card when the server advertises a verified state and the server HUD timer is active |
| `g_parazitAIChat` | `0` compiled / `1` shipped | Enable free-form local conversational answers (Ollama primary, llama.cpp alternative) |
| `g_parazitAIHud` | `0` compiled / `1` shipped | Enable automatic server-controlled HUD visibility |
| `g_parazitAIHudDuration` | `60` seconds (0 permanent) | Display duration from match start, including fade-out |
| `g_parazitAIHudFadeTime` | `1000` ms (0 instant) | Fade-out during the final milliseconds |
| `g_parazitAIHudScale` | `0.70` (0.50-1.50) | Proportional panel/wordmark/font scale; 4 HUD-unit top-right margin |
| `parazit_aiHud` | read-only serverinfo | Synchronizes enabled/duration/fade/start/scale |
| Server info `parazit_aiAssistant` | read-only | `0` off, `1` help-only, `2` verified model online; updated only on real state changes |

The HUD card shows `PARAZIT AI`, `GAME ASSISTANT - ONLINE` or
`GAME ASSISTANT - HELP`, `Ask in chat: !aihelp` and supported topics. It hides
in menus, scoreboard, spectator/follow/camera modes, death/limbo and when the
safe right-stack space is insufficient. The approved tricolor wordmark is
currently rendered as tricolor text; the separate distressed texture is not
packaged yet.

## Verified knowledge base

`build-tools/generate_ai_knowledge.py` builds
`src/game/parazit_ai_knowledge_generated.inc` from public repository sources:
`docs/CLIENT_CVARS.md` and `docs/SERVER_CVARS.md` (generated from source
registrations), `parazit/parazit.cfg` shipped values, `parazit/parazit-bind.cfg`,
`pkg/commands.db.sample`, `pkg/mapscripts/*.script` objective comments/announcements,
`project/info.db` version and curated class/weapon/feature guides checked
against README/CHANGELOG/docs/Wiki navigation. Secrets, passwords, RCON,
authentication, webhook, GUID/database and private keys are filtered out.
The generated catalog currently contains over 1,100 entries with 4 ASCII
answers each; `tests/parazit_ai_knowledge_source_test.py` verifies it is
current and public, and the native test validates exact key lookup and
four-language fallback. Run the generator after changing CVAR docs, binds,
commands sample, map scripts, guides or version metadata.

## Optional local model selection

Mode `2` uses the existing bounded asynchronous queue and loopback transport
for one narrow task: selecting a verified role answer ID (`A`-`F`) for a class
question. It never generates free-form chat. Requests are asynchronous, one
pending per client, rate-limited, 15-second deadline, map/connection epoch
checked, cached for 5 minutes (16-entry bounded cache), and fail back to the
deterministic catalog answer on timeout, malformed response or offline
backend. Availability advertises `2` only after a recent successful bounded
selection and degrades to `1` (verified help) on failure, retrying after 30 s.

The pinned `llama.cpp` b6000 / Qwen2.5-1.5B Q4_K_M runtime remains the primary
CPU-only backend (`docs/AI_RUNTIME.md`). Ollama is an optional loopback fallback
(`docs/AI_OLLAMA.md`). No external API, API key or paid service is used.

## Security and privacy

- Loopback only (`127.0.0.1:8089` and optional `127.0.0.1:11434`); no LAN or
  public listener, no proxy, no redirects and no arbitrary URL.
- Question text is limited to 128 bytes and rejects control bytes, quotes,
  backslashes, semicolons, caret color codes and backticks.
- Model output must be a single `A`-`F` for constrained selection; no raw
  model text reaches chat and no model output can issue a server command.
- Questions are not logged; only answered text is recorded at server console
  for operator diagnostics. Secrets are never included in the catalog.
- Existing mute, ignore, no-spam and command-collision protections remain in
  force; the assistant has no admin permission path.

## Validation

Unit and mock tests: `parazit_ai_assistant_rules`, `parazit_ai_knowledge`,
`parazit_ai_queue`, `parazit_ai_http_mock`, `parazit_ai_runtime_mock` and
`parazit_ai_knowledge_source`. Windows ET 2.60b runtime validated the private
chat routes and HUD states, including a final 904.4 s candidate run where
primary llama.cpp class selection answered (Medic at start, Engineer after
stop/restart on radar), HUD screenshots showed ONLINE and HELP cards, and a
fresh 4B Ollama fallback prompt failed closed to the deterministic unknown
answer within the 15 s deadline; see `docs/development/4.1.0-windows-validation.md`
section 12. Free-form model chat remains disabled because its unrestricted
language quality is not acceptable. Open release blockers (audio/full visual
review, distressed wordmark texture, physical Debian/i7-3770 game runtime)
are tracked in `RELEASE_CHECKLIST.md`; 4.1.0 remains experimental/unreleased.

## 4.1.1 advanced assistant

- Automatic local language detection (EN/RO/HU/PL/DE/FR/IT/ES) with no extra
  model call: `g_parazitAILanguageDetection`, `g_parazitAILanguageFallback`,
  `g_parazitAILanguageMemory`. Romanian and Hungarian are detected without
  diacritics; each player has isolated remembered language; explicit
  `en/ro/hu/pl/de/fr/it/es` prefixes still override.
- New commands: `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`,
  `!aistory`, `!aibot`, `!aimatch`, `!aiabout` (all included in `!aihelp`).
  They use actual session/match data and are instant local answers; dynamic
  player/match statistics are never cached.
- Response style `g_parazitAIStyle` (0 Normal, 1 Friendly, 2 Funny,
  3 Sarcastic, 4 Tactical, 5 Aggressive) is included in prompts and cache keys.
- Unified profanity `g_parazitAIProfanityMode`/`Chance`/`Scope` applies to
  conversational assistant replies when explicitly enabled (scope bit 8);
  literal CVARs, commands and URLs are preserved. Default mode 0 keeps
  existing configurations clean.
- `g_parazitAIInstantAnswers` gives instant localized answers for greetings,
  jokes, statistics, rank, tactics, story, bot, match, about, math, verified
  facts and memory recall; `g_parazitAILoadProtection` skips ambient bot AI
  while the inference worker is busy. See [AI_411_FEATURES.md](AI_411_FEATURES.md).
