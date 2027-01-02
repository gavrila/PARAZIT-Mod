# Advanced Funny Bot AI (PARAZIT-Mod 4.0.5)

PARAZIT-Mod 4.0.5 extends the optional Omni-Bot Funny Bot AI with a multilingual event/chat engine, 2400 original messages (2000 obscene), 16 nickname personalities, individual memory/rivalries/emotions, 400 interactive contextual conversations, 119 colored bot names, public custom commands and sounds, Gavrila Sounds #1/#2/#3 voice menus and a repaired Play Dead emote. The feature is disabled by default in compiled defaults (`g_parazitFunnyBots 0`); the public `parazit.cfg` template opts in with `63` for staging and for servers that install the required media packages.

The feature never changes bot aim, navigation, target selection, weapon choice, XP or gameplay rewards. All state is map-local and fixed-size; no new network protocol or admin permission is granted to bots.

## Requirements and external media packages

The official PARAZIT-Mod PK3 contains source code and client/server modules only. The following files are **not redistributed in the PK3** and must remain separate, unchanged files in the server and client `parazit` mod directories:

| File | Role | SHA-256 (validated local copy) |
| --- | --- | --- |
| `z_prz_2027_sound.pk3` | Public Funny command sounds; 1,185 entries, 517 WAV files, including all 128 `commands.db` `playsound` paths such as `sound/parazitsound/dada.wav` | `8460F28117B7FAD5C28CF490735DD36C9BDBF4CED99198E3C9E8AB9972546DCC` |
| `z_parazit_media.3.2.6.pk3` | Original PARAZIT media package; 1,524 entries, 0 WAV audio files (no command sounds) | `5940214E0F9A370261E84371D820F2AD58B55F7396C470890C84524CEF398E5B` |

`z_parazit_media.3.2.6.pk3` has no command audio. `!dada` and all other public custom-command sounds require `z_prz_2027_sound.pk3` on the server **and** on every client that should hear them. Without it, chat, gestures, names, Play Dead and text messages still work; audio actions are safely blocked and logged.

**Media audit (2026-12-27):** all 22 unique PK3/ZIP archives available on the staging machine were scanned (`pak0`/`pak1`/`pak2`, `legacy_v2.86.2.pk3`, `parazit-4.0.0.pk3`, `parazit-4.0.4.pk3`, both 4.0.5 staging PK3s, `z_prz_2027_sound.pk3`, `z_parazit_media.3.2.6.pk3`, `xmod-2.0.4.pk3`, xmod `z_prz_2027_media.b14_limbo_refined.pk3`, nine map PK3s). Of the 57 Gavrila (Sounds) referenced WAV paths, **36** exist in the unchanged `z_prz_2027_sound.pk3` (`sound/emtcustom/`), and **21** exact paths are absent from every archive: `sound/emtcustom/12.wav` (`g12`), `sound/emtcustom/way.wav` (`08-2`) and all 19 category #3 paths under `sound/extra/` and `sound/vo/...`. `z_prz_2027_sound.pk3` has no `sound/extra/` or custom `sound/vo/` entries, and `z_parazit_media.3.2.6.pk3` has 0 WAV files. The `.voice` scripts themselves are byte-identical in `z_parazit_media.3.2.6.pk3` and the xmod media PK3. Six missing basenames (`hs.wav`, `idiot.wav`, `fuckyou.wav`, `fyou.wav`, `shutup.wav`, `tk.wav`) occur only under unrelated paths (`sound/nit/`, `sound/parazitsound*/`); the remaining 15 basenames are absent everywhere. Those unrelated clips are not remapped because they are different assets/content, and the original media packages were not modified.

Public commands also require the server-only `<fs_homepath>/<fs_game>/commands.db` file (sample format in `pkg/commands.db.sample`). The local validation database has 128 rows: 122 load through the existing custom-command loader (6 names conflict with built-in commands and are skipped by that loader), and all 122 public commands become eligible for bots, including the apostrophe-safe `roll` (`Rock'n_Roll_is_King.wav`) sound path. Bot commands are never required for the AI itself.

## Message database (2400 messages, 2000 obscene)

Every language has 100 clean, 250 mild and 250 strong messages (600 per language; 2400 total). Of these, 2000 are obscene (mild + strong) and 400 are clean. Each message has a unique code, a unique ASCII text and a profanity tier (`C`/`M`/`S`). Messages contain no ET color codes, quotes, backslashes or non-ASCII characters.

| Language | Code | Clean | Mild | Strong | Obscene | Total |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| English | `EN` | 100 | 250 | 250 | 500 | 600 |
| Romanian | `RO` | 100 | 250 | 250 | 500 | 600 |
| Hungarian | `HU` | 100 | 250 | 250 | 500 | 600 |
| Polish | `PL` | 100 | 250 | 250 | 500 | 600 |

Per language, the event-category distribution is:

| Category | Clean | Mild | Strong | Typical events |
| --- | ---: | ---: | ---: | --- |
| Combat | 22 | 28 | 28 | normal kill, kill streak, headshot, knife, first blood, bounty, multikill, revenge, rival kill, from downtown |
| Death | 14 | 25 | 25 | bot death, serial victim, suicide, team kill, epic fail |
| Explosive | 14 | 25 | 25 | Panzerfaust, mortar, rifle grenade, grenade, landmine, dynamite, Molotov, artillery, airstrike, karma |
| Support | 10 | 19 | 19 | revive, medic request, ammo request |
| Objective | 8 | 16 | 16 | objective pickup, capture, destruction |
| Emote | 8 | 12 | 12 | Play Dead, dance, other emote events |
| Round | 12 | 17 | 17 | map start/end, victory, defeat, intermission |
| Conversation | 12 | 108 | 108 | general and contextual medicine/ammo/artillery/death/objective exchanges |

### ASCII transliteration

Enemy Territory's stock bitmap font and the legacy chat parser are safest with single-byte ASCII. All 2400 texts are therefore original ASCII transliterations of Romanian, Hungarian and Polish humor (for example `si`, `tine`, `hagyj`, `ut`, `zostaw` instead of diacritics). This keeps every message displayable in ET Legacy and ET 2.60b clients without requiring UTF-8 patches, external fonts or new assets. Automated tests verify that every message is unique, 3-160 bytes, printable ASCII and free of `"` and `\`.

## CVAR reference

Compiled defaults apply when a server does not execute the template; the public `parazit.cfg` ships the staging/opt-in values shown in the second column.

| CVAR | Compiled default | Template value | Meaning |
| --- | ---: | ---: | --- |
| `g_parazitFunnyBots` | `0` | `63` | Bitmask: 1 intermission recap, 2 live chat/events, 4 idle hop, 8 nickname personalities, 16 gestures/grenade panic/Play Dead, 32 public commands and sounds. `63` enables all; `0` disables everything. |
| `g_parazitFunnyBotChance` | `25` | `25` | Base percent (0-100) for eligible chat, gestures, hop and event messages. Round recap ignores it; personality profiles adjust chat chance. |
| `g_parazitFunnyBotInterval` | `20000` | `20000` | Per-bot live-chat cooldown in ms (clamped 1000-120000). |
| `g_parazitFunnyBotLanguage` | `5` | `5` | 0 disabled, 1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 balanced mixed. |
| `g_parazitFunnyBotProfanity` | `3` | `3` | 0 clean only, 1 clean+mild, 2 clean+mild+strong, 3 clean vs obscene using the chance CVAR. |
| `g_parazitFunnyBotProfanityChance` | `50` | `50` | Percent of obscene messages (mild/strong) when profanity mode is 3; 0 = clean only, 100 = obscene only. |
| `g_parazitFunnyBotRotation` | `1` | `1` | 1 = shuffle-bag rotation without repeats until the eligible pool is exhausted; 0 = random selection (still avoids the immediately previous message). |
| `g_parazitFunnyBotNoRepeat` | `50` | `50` | Recent global message history size (0-2400) used for rotation/store-safe avoidance and cross-map state. |
| `g_parazitFunnyBotPersonality` | `1` | `1` | 1 = enable the 16 nickname personalities; requires bit 8 in `g_parazitFunnyBots`. |
| `g_parazitFunnyBotMemory` | `1` | `1` | 1 = enable individual bot memory and rivalries (recent victims/killers, grudge hostility, `RivalKill`); 0 clears/ignores memory. |
| `g_parazitFunnyBotEmotions` | `1` | `1` | 1 = enable bot emotions (`Neutral`/`Angry`/`Happy`/`Sad`/`Scared`/`Cocky`) that adjust reaction chance and occasional category; requires memory and live chat. |
| `g_parazitFunnyBotConversation` | `1` | `1` | 1 = enable 2-3 line general/contextual bot conversations. |
| `g_parazitFunnyBotConversationChance` | `15` | `15` | Conversation trigger percent (0-100). |
| `g_parazitFunnyBotConversationDelay` | `2500` | `2500` | Natural pause between lines in ms (clamped 500-30000). |
| `g_parazitFunnyBotNames` | `1` | `1` | 1 = assign unique colored Funny names; 0 = restore original Omni-Bot names. |
| `g_parazitFunnyBotChatColors` | `1` | `1` | 1 = keep ET color codes in bot names/chat; 0 = strip colors from displayed bot names and messages use white chat color. |
| `g_parazitFunnyBotCommands` | `1` | `1` | 1 = allow bots to use eligible public `commands.db` commands; admin/RCON commands are never executed. |
| `g_parazitFunnyBotCommandChance` | `25` | `25` | Command trigger percent (0-100). |
| `g_parazitFunnyBotCommandInterval` | `15000` | `15000` | Global command interval in ms (clamped 1000-120000). |
| `g_parazitFunnyBotSounds` | `1` | `1` | 1 = allow Funny sound playback when commands/media are available. |
| `g_parazitFunnyBotSoundChance` | `30` | `30` | Sound trigger percent (0-100). |
| `g_parazitFunnyBotSoundInterval` | `15000` | `15000` | Global sound interval in ms (clamped 1000-120000). |
| `g_parazitFunnyBotPlayDead` | `1` | `1` | 1 = allow bots to use native Play Dead when `g_playDead 1`. |
| `g_parazitFunnyBotPlayDeadChance` | `15` | `15` | Bot Play Dead trigger percent (0-100). |
| `g_parazitFunnyBotGlobalInterval` | `5000` | `5000` | Global minimum interval between ordinary Funny chat messages in ms (0 disables, maximum 60000). High-priority events (priority >= 8) and round events bypass it. |
| `g_parazitFunnyBotMaxMessagesPerMinute` | `12` | `12` | Sliding one-minute cap for all Funny chat lines (0 disables, maximum 120). Conversations and command chat also count. |
| `g_parazitFunnyBotDebug` | `0` | `0` | 0 off; 1 log events and executed actions; 2 also log block reasons, probabilities, timers and cooldowns. |
| `g_parazitFunnyBotState` | `""` | internal | Read-only engine/session state cvar used to carry recent history, last selections and PRNG state across map loads; never set manually. |

## Rotation, history and cross-map persistence

- **Shuffle bag** per language/category/profanity tier. A bag is shuffled when empty; no message is drawn twice until the eligible pool is exhausted. `g_parazitFunnyBotRotation 0` switches to random selection with no immediate repeat.
- **Global recent history** (`g_parazitFunnyBotNoRepeat`) spans bots, languages/events as a single global list. A fresh bag excludes messages that are currently in the recent history whenever non-history alternatives exist; very small pools (for example 4 objective messages) still work by falling back to the pool after a non-repeat swap.
- **No reset on respawn, disconnect or round change.** Slot state resets only the per-bot chat and gesture cooldowns where required for fair new-session behavior; shuffle bags/history continue.
- **Across map reloads**, the selector writes a compact history/last/PRNG state into `g_parazitFunnyBotState` on every selection and on `ShutdownGame`; `G_InitGame` restores it after cvar registration. Because ET Legacy reloads the game module on map changes, this is what keeps recent messages from repeating immediately on the next map. Bags restart from a fresh shuffle with restored history blocking recent entries. The serialization is capped to the most recent 100 history entries so it always fits the engine's 256-byte cvar value.
- **Bot names** store the true original name in the bot userinfo key `parazit_funnyorig`, allowing `g_parazitFunnyBotNames 0` to restore original Omni-Bot names even after map reloads.

## Personalities (16)

Personality is derived from a stable normalized hash/keyword match of the bot's current Funny name (colors and case ignored); it survives duplicate color changes and reconnects. Global language and profanity settings always take precedence over personality; personalities only adjust chat chance (±), a 25% chance to favor one message category on eligible events, gesture preference and command/sound chance through the same bounded chance helper. They never alter aim, navigation, weapon choice or target priority.

| Personality | Role / style | Name keywords |
| --- | --- | --- |
| Rage Bot (`RageBot`) | angry, short-tempered | rage, angry |
| Drunk Bot (`DrunkBot`) | chaotic bar humor | drunk, beer, vodka |
| Noob Bot (`NoobBot`) | confused beginner | noob, newbie, aimless, potato |
| Troll Bot (`TrollBot`) | playful troublemaker | troll, joker |
| Toxic Bot (`ToxicBot`) | trash talk | toxic, trash |
| Coward Bot (`CowardBot`) | panic and retreat jokes | chicken, coward, panic |
| Crazy Medic (`CrazyMedic`) | field-hospital chaos | medic, doctor, nurse, syringe, bandage, heal, drrespawn |
| Sarcastic Bot (`SarcasticBot`) | dry sarcasm | sarcastic, smug |
| Camper Bot (`CamperBot`) | cozy corner defender | camp, sniper |
| Panzer Maniac (`PanzerManiac`) | explosion enthusiast | panzer, faust, panz |
| Grenade Idiot (`GrenadeIdiot`) | accidental blast comedy | grenade, boom, mine, frag, clumsy, oops |
| Silent Killer (`SilentKiller`) | rare, quiet killer | silent, quiet, knife, ninja, ghost, sneak |
| Angry Engineer (`AngryEngineer`) | objective gadget grump | engineer, wrench, fix, toolbox, dyna, builder |
| Drama Queen (`DramaQueen`) | theatrical drama | drama, queen, diva |
| Revenge Maniac (`RevengeManiac`) | grudge keeper | revenge, nemesis, vengeance |
| Random Clown (`RandomClown`) | random jester | clown, random, crazy, toaster; hash fallback for other names |

## Individual memory, rivalries and emotions

Each bot slot keeps fixed-size, map-local memory (reset on map restart, slot reset/disconnect or `g_parazitFunnyBotMemory 0`):

- **Individual memory:** a 4-entry ring of recently killed victims and a 4-entry ring of killers who recently killed the bot, plus `memory_events` and `emotion_shifts` counters. Memory drives rivalries, emotions and status/diagnostics; it is never sent to bot clients and never changes aim, navigation or target selection.
- **Rivalries:** up to 4 rivals per bot with grudge `hostility`, `encounters` count and last encounter time. The first bot encounter records hostility 1; each repeat encounter adds 2 (threshold `>= 2` marks an active rivalry). A bot killing its active rival triggers the `RIVAL_KILL` event (priority 8, unless the kill already qualifies as `REVENGE_KILL`); `parazit_funnybot_status` reports `rivalries`, `rival_kills`, per-bot `nemesis`, active rival count and highest grudge. `g_parazitFunnyBotMemory 0` clears memory and returns to neutral behavior.
- **Emotions:** each bot has an emotion (`Neutral`, `Angry`, `Happy`, `Sad`, `Scared`, `Cocky`) updated by real events: kills (Happy/Cocky), being killed (Scared/Angry/Sad on serial victim and epic fail), revives (Happy), grenade panic (Scared), medic/ammo requests (Scared/Angry), objectives (Happy). With `g_parazitFunnyBotEmotions 1`, emotions scale reaction chance (`Angry` 120%, `Happy` 110%, `Sad` 85%, `Scared` 70%, `Cocky` 130%, `Neutral` 100%) and give a 25% category bias on eligible events (`Happy` -> Emote, `Sad` -> Death, `Scared` -> Support, otherwise Combat). Global language/profanity rules remain authoritative.
- **Diagnostics:** debug level 1 includes `EMOTION=... NEMESIS=...` in message lines; debug level 2 logs `MEMORY BOT=... EVENT=... OTHER=... EMOTION=... HOSTILITY=... ENCOUNTERS=...` and `EMOTION BOT=... FROM=... TO=... REASON=...`; status lists global `memory_updates`, `rivalries`, `rival_kills`, `emotion_shifts` and per-bot `emotion`, `nemesis`, `rivalries`, `memory_events`, `emotion_shifts`.

## Event coverage

High-priority events (priority >= 8: round events, objective capture, objective destruction, revenge, epic fail, serial victim, medic revive, Play Dead) bypass the global action interval but still respect per-bot cooldown (except gesture follow-up events), minute cap and probability rules. Round events ignore the random chance. The table lists every defined event and whether the running code has a real trigger.

| Event | Runtime trigger | Notes / limitation |
| --- | --- | --- |
| `NORMAL_KILL` | Bot killer kills an enemy with a standard weapon or any non-special path | Also used for bot killer normal kills. |
| `BOT_DEATH` | Bot victim killed by a human enemy (non-special) | Death category; replaces the old victory-line used when a human killed a bot. |
| `HEADSHOT_KILL` | Bot killer headshot on normal-kill path | Headshot flag from combat code. |
| `KNIFE_KILL` | Bot killer knife/throwable-knife kill | Enemy kills only. |
| `SUICIDE` | Non-explosive `MOD_SUICIDE` (or unattributed non-enemy death) | Explosive self-deaths use Karma. |
| `TEAM_KILL` | Bot victim killed by a same-team client | Explains friendly fire / reflected damage. |
| `REVENGE_KILL` | Bot killer kills its recorded last killer | Map-round tracked, cleared on slot reset. |
| `RIVAL_KILL` | Bot killer eliminates a bot/player with an active rivalry (hostility >= 2) | Requires `g_parazitFunnyBotMemory 1`; priority 8; `REVENGE_KILL` takes precedence when both apply. |
| `FIRST_BLOOD` | First bot-involved enemy kill on the map | Map-local tracking; if humans trade the very first kills before bots engage, the first bot-involved enemy kill is counted. |
| `BOUNTY_KILL` | Bot killer eliminates the active `g_parazitBounty` target on a normal kill | Uses existing bounty state; no duplicate bounty system. |
| `MULTIKILL` | Bot killer has `pers.multikills >= 2` on normal-kill path | Uses engine multikill counter. |
| `KILLING_SPREE` | Bot killer reaches every third consecutive kill | Does not saturate at 100. |
| `SERIAL_VICTIM` | Bot victim dies for the third time without a kill | Resets its counter. |
| `EPIC_FAIL` | Bot victim dies without enemy credit to fall, water, lava or slime | Also records the intermission recap candidate. |
| `KARMA_KILL` | Bot victim dies from an explosive/self-caused MOD without enemy credit (own grenade/dynamite/landmine/artillery/etc.) | Added in 4.0.5. |
| `FROM_DOWNTOWN` | Bot killer normal kill at distance >= 800 units | Uses world-distance `Distance()`. |
| `PANZERFAUST_KILL` | `MOD_PANZERFAUST` enemy kill | Active stock launcher. |
| `PANZERSCHRECK_KILL` | Legacy `MOD_PARAZIT_PANZERSCHRECK` enemy kill | Event mapping retained; the retired weapon is not equipped by current builds. |
| `BAZOOKA_KILL` | Legacy `MOD_PARAZIT_BAZOOKA` enemy kill | Same retired-weapon limitation. |
| `MORTAR_KILL` | `MOD_MORTAR` enemy kill | Existing mortar. |
| `RIFLE_GRENADE_KILL` | `MOD_GPG40` or `MOD_M7` enemy kill | Existing rifle grenades. |
| `HAND_GRENADE_KILL` | Grenade/launcher/pineapple enemy kill, and bot grenade-damage panic while alive | Panic path requires a bot victim, human enemy thrower, gesture/live-chat bits and surviving damage. |
| `LANDMINE_DEATH` | `MOD_LANDMINE` enemy kill | Enemy miner is credited normally. |
| `DYNAMITE_EXPLOSION` | `MOD_DYNAMITE` enemy kill | Plant/defuse destruction separately triggers Objective Destruction. |
| `MOLOTOV_KILL` | `MOD_MOLOTOV` enemy kill | Existing Molotov. |
| `ARTILLERY_KILL` | `MOD_ARTY` enemy kill | Existing artillery. |
| `AIRSTRIKE_KILL` | `MOD_AIRSTRIKE` enemy kill | Existing airstrike. |
| `MEDIC_REVIVE` | Successful same-team revive between a bot and a human | Private message to the human teammate; bot-bot revives do not chat. |
| `MEDIC_REQUEST` | Bot emits a real voice request `Medic`/`NeedMedic`/`SYS_NeedMedic` through `G_Voice` | Uses the real voice request after spam checks; never injects synthetic voice macros. Observed live. |
| `AMMO_REQUEST` | Bot emits `NeedAmmo`/`Ammo`/`SYS_NeedAmmo` through `G_Voice` | Observed live. |
| `OBJECTIVE_PICKUP` | `Team_TouchEnemyFlag` flag/document pickup | Tested live by moving an Allied bot onto a `team_CTF_redflag` entity on `radar`. |
| `OBJECTIVE_CAPTURE` | `team_WOLF_checkpoint` capture/reclaim/neutralize or hold capture | Tested live on `radar`. |
| `OBJECTIVE_DESTRUCTION` | `func_explosive` destroyed by `MOD_DYNAMITE`, or `func_constructible` destroyed by a player | Tested live with a bot attacker and real explosion events. |
| `PLAY_DEAD` | Bot native Play Dead actually activated | Follow-up gesture line; bypasses per-bot kill-chat cooldown but respects minute cap/chance. |
| `BANANA_TRAP` | **No trigger** | Source audit (2026-12-27): the identifier appears only in `src/game/parazit_funny_messages.h` (`FunnyEvent` enum, `CategoryOf` -> `Emote`, `EventName`); no call site exists in `g_parazit.cpp`, `git log --all -S` shows it was introduced only by commit `1413c5f`, and no banana-trap mechanic exists. Reserved identifier only; never emitted. |
| `GHOST_MODE` | **No trigger** | Same source/history audit: only enum, `Emote` category mapping and event-name entries in `parazit_funny_messages.h`; no trigger call site or ghost-mode gameplay mechanic exists. Reserved identifier only; never emitted. |
| `DANCE_MODE` | Completed bot dance gesture (lean-left, lean-right, jump) | Follow-up line with the same rules as Play Dead. |
| `MAP_START` | ~5 s after playing starts with >=2 bots and a human present | Once per map; uses normal global interval. |
| `MAP_END` | 4 s after round-end intermission begins when human/live chat available | Delayed tick after Victory/Defeat/Intermission, retried until a ready speaker or end of intermission. |
| `VICTORY` | Round end, winning-team bot | Bypasses global interval; chance ignored. |
| `DEFEAT` | Round end, losing-team bot | Same. |
| `INTERMISSION` | Round end, random additional bot | Same; recap follows separately. |
| `BOT_TO_BOT_CONVERSATION` | 2-3 line scripted exchange (`CONVERSATION_START`) | Same language and profanity tier for every line; natural pause; no mixed languages; context matched to medic/ammo/artillery/death/objective triggers. |

## Interactive and contextual conversations (400 scripts)

Conversations use 400 scripts (100 per language: 4 clean + 3 general mild + 45 contextual mild + 3 general strong + 45 contextual strong): 832 scripted lines total, with 2 or 3 alternating lines per script. Each script is selected only from the configured language (mixed rotates balanced languages) and profanity tier; lines are never mixed between languages.

- **Contexts:** `Medic`, `Ammo`, `Artillery`, `Death` and `Objective` contextual pools are triggered by real events: bot Medic/Ammo voice requests, artillery kills (or `MOD_ARTY`), deaths/kills, and objective pickup/capture/destruction. Each contextual context provides 9 two-line exchanges per profanity tier (mild/strong), per language; clean and unavailable tiers fall back to the general scripts (`General`) in the same language/tier. The old general two/three-line scripts remain available for any death/event trigger.
- **Interaction:** the first line is spoken by the triggering bot; the second bot alternates for lines 2/3 with natural pauses (`g_parazitFunnyBotConversationDelay`), using one script per conversation and rotation bags keyed by language/profanity/context so scripts do not repeat prematurely.
- **Safety:** lines are sent through the normal chat serializer to human recipients only, honor ignore/mute lists, and never enter admin/RCON command parsing or Omni-Bot chat hooks. Conversations pause for disabled/archive states, respect global action interval and the sliding minute cap, cancel cleanly if a speaker disconnects/spectates/dies or the mode/language changes, and log `CONVERSATION=START ... CONTEXT_TYPE=...` / `CONVERSATION=END`.

## Public Funny commands and sounds

Bots only consume validated sound paths and safely expanded chat text from `commands.db`; they never run raw command strings, admin segments, RCON commands or console chaining. Eligible segment syntax is strictly `playsound sound/...wav` and `chat`/`qsay` text, in any number of semicolon-separated segments (up to 32, validated atomically); only level-0 commands are accepted. Characters in sound paths are allow-listed (letters, digits, `_ - / . '`); `..`, `//`, extra tokens, missing files, oversized files (>2 MB), built-in command conflicts and non-WAV files are rejected. Up to 256 public command entries and 224 unique sound assets are cached at map init or cvar change, leaving configstring room; identical sound paths reuse one registered configstring index. All sound instructions in a command must load before the command becomes selectable. Pre-existing sound files are checked through the engine filesystem. Cached command names and first-sound paths are revalidated before every bot use.

- Every segment is expanded through the same `ExpandCustomCommand` context as real players (all eleven `[a]` `[d]` `[h]` `[k]` `[l]` `[n]` `[p]` `[r]` `[s]` `[t]` `[w]` shortcuts, ET color preservation including `^A`, argument placeholders and sanitization) using the executing bot's live context.
- The whole reaction is preflighted before any instruction runs: global command interval, per-bot 30 s command cooldown, chance, target visibility and the sliding one-minute message quota for all chat segments. Once authorized, every enabled instruction executes in exact definition order (chat and sound segments may be interleaved, repeated, or start with chat); sound and message are one logical reaction and chat anti-spam never blocks only the chat half. Disabled halves are logged with their skip reason (`sounds_disabled`, `live_chat_disabled`).
- On a human killing a bot, the bot victim tries `!dada` first (when available) with every public chat and sound instruction, then also emits its normal Bot Death line when quota/cooldown allows.
- On every automatic reaction (including bot-kill-bot, bot-kill-human and human-kill-bot), the selected public command runs through the complete ordered instruction path; when commands are enabled there is no sound-only fallback. If the complete public command does not execute (for example command chance/cooldown), the bot may use a Gavrila voice-menu sound instead; both keep their own chat text.
- Per-bot command cooldown is 30 s, global command interval uses `g_parazitFunnyBotCommandInterval`; executed command sounds update and respect the separate event-sound stamps while commands remain governed by their own command interval/cooldown/chance and message quota. A command is never partially blocked by minute quota: if not enough quota exists for all its chat segments, the whole command is blocked and logged.
- Each executed or skipped instruction is logged: `EVENT=COMMAND_INSTRUCTION COMMAND=!name INSTRUCTION=n TYPE=SOUND|CHAT STATUS=EXECUTED|SKIPPED [VALUE/MESSAGE/TARGET/REASON]`; the summary logs `INSTRUCTIONS=total EXECUTED=n SOUND_STATUS=... CHAT=...`.
- Live runtime verified `!dada` with `^ADa da sa sugi pula de ziua ta ^1PRZ^7Tester^A` displayed in the real client, bot-kill-human `!bere` chat+sound, automatic bot-kill-bot `!rahat` chat+sound in the HUD (including `[k]` victim and `^A` colors), a four-instruction `chat; playsound; chat; playsound` test command with all shortcuts/colors in order, and every one of the 122 production commands parsed/expanded offline without failure.

### Gavrila (Sounds) #1, #2 and #3 voice-menu integration

The three PARAZIT-CLAN voice-chat categories opened with V are available to bots through the same real `G_Voice` player mechanism when the client has the unchanged media package voice scripts and sounds:

| Menu category | Submenus | Original voice IDs |
| --- | --- | --- |
| Gavrila (Sounds) #1 | `wm_quickemt_alt` (9), `wm_quickemt2_alt` (10) | `g1`-`g19` |
| Gavrila (Sounds) #2 | `wm_quickm3_alt` (9), `wm_quicke4_alt` (10) | `53 51 59 96 64 68 93 67 69`, `85 08-2 08-1 29 20 27 26 84 01 15` |
| Gavrila (Sounds) #3 | `wm_quickm77_alt` (9), `wm_quicke1_alt` (10) | `n14 n6 99 06 89 17 02 35 14`, `97 03 13 05 n5 07 34 n4 33 22` |

- All 57 menu entries are registered and usable, including both submenus of every category (19 entries per category; `n6` keeps its original team-voice mode, the rest use global voice chat). Selection advances categories #1 -> #2 -> #3 and cycles all 19 entries in each, so every category and submenu is reachable; the executing bot is the speaker.
- Voice-menu reactions use `g_parazitFunnyBotSounds`, `g_parazitFunnyBotSoundChance` and `g_parazitFunnyBotSoundInterval` plus the shared 60 s per-bot sound cooldown and the server's `g_voiceChatsAllowed` setting. They are considered only after the complete public-command attempt when commands are enabled. `parazit_funnybot_status` reports the `voice_sounds` counter; each use logs `EVENT=GAVRILA_VOICE CATEGORY=#n SUBMENU=... VOICE_ID=... MODE=ALL|TEAM STATUS=TRIGGERED`.
- Runtime on ET Legacy 2.86.2 verified category #1 `g1` ("Big Gun"), category #2 `53` ("This Is My Church") and category #3 `n14` ("TNT") sent by bots through `voice:` and displayed in the client log/HUD (`[skipnotify]` voice line shows the original `.voice` chat text).
- External media limitation: in the supplied unchanged `z_prz_2027_sound.pk3` / `z_parazit_media.3.2.6.pk3`, 21 of the 57 referenced WAV paths are absent from every one of the 22 audited local archives (all 19 category #3 audio paths plus `g12` and `08-2`; 36/57 paths exist in `sound/emtcustom/`). Their `.voice` chat text still displays, but those 21 entries produce no audible clip. The mod does not fabricate, remap to unrelated clips, or bundle those assets; audible playback for those 21 entries remains **NOT TESTED** until the original media package supplies them. All 57 IDs stay wired.

## Sound registration and NCS synchronization (4.0.5 audio regression fix)

The automatic/player Funny command sound path relies on sound configstrings stored in the NCS private configstring transport (`NCS_SOUNDS`, `CS_SOUNDS`, `MAX_SOUNDS=256`) and streamed to connected clients in bounded `ncs` blocks confirmed by `ncsblock` -> `ncsack` (`ncsproto=1`).

- **Root cause of the silent-sound regression:** `ncsblock` carried `level.startTime` as its epoch. On an initial map load `level.startTime` is `0`; the client's parser requires a positive epoch (`epoch > 0 && sequence > 0`), so it rejected `ncsblock 0 <seq>` and never sent `ncsack`. The server waited indefinitely for the ACK, stopped sending the NCS sound table, and every `EV_GLOBAL_CLIENT_SOUND` arrived with an empty configstring (`path=""`, `cgs.gameSounds[index]==0`) and handle `0`. Chat still displayed because it does not depend on NCS, while bot commands logged `SOUND_STATUS=TRIGGERED` even though no sound was registered on the client. After `map_restart` or a later map change `level.startTime` was normally non-zero, which is why manual tests there could succeed and the failure looked intermittent.
- **Fix:** all `ncsblock` sends (initial block and retry marker) and the server `ncsack` validation now use `ParazitNcsEpoch(level.startTime) = startTime >= 0 ? startTime + 1 : 1` (`src/bgame/ncs_transport.h`), so the initial map epoch is `1` and never zero. `G_ProcessPendingCommands` still sends the complete bounded NCS/XCS window and waits for the client's ACK before the next block. The existing sound transport (`G_SoundIndex`/`G_FindConfigstringIndex`, cached 224-asset table, `EV_GLOBAL_CLIENT_SOUND` per-target event) and chat transport were kept unchanged.
- **Sync gate:** `FunnyClientNcsReady()` now prevents bot sound/command execution while a target human's NCS/XCS initial sync is still pending (for example immediately after connect, reconnect, `map_restart` or map change), logging `REASON=client_sync_pending` and the `sync_pending` skip counter instead of emitting a silent event. Clean/ignored/muted target and atomic quota checks are unchanged.
- **Diagnostics:** client sound diagnostics are opt-in via `cg_parazitSoundDebug 1` (default `0`, `src/cgame/cg_main.cpp`). When enabled, the client logs `[PARAZIT-SOUND-DEBUG]` lines for `NCS_SOUND` registration (`index`, `path`, `handle`), `NCSBLOCK`/`NCSACK_SENT`, `GLOBAL_SOUND` and `GLOBAL_CLIENT_SOUND` events, allowing verification of non-zero handles and resolved paths without changing audio behavior. The server keeps its existing `EVENT=COMMAND_INSTRUCTION` logs; `NCSBLOCK`/`NCSACK` protocol remains unchanged apart from the positive epoch.
- **Tests:** `parazit_ncs_transport_test` asserts positive epochs including `startTime=0`; `tests/parazit_funny_regression_test.py` guards the epoch, sync gate and opt-in client debug cvar. Local isolated ET Legacy validation (real client, 12 bots 6/6) confirmed sound + HUD chat for player and bot commands on initial connect, reconnect, `map_restart` and map changes.

## Play Dead (native emote)

- Works for both human players (`/playdead` or bound command) and bots. `g_playDead 1` is required; bots additionally need bit 16 + `g_parazitFunnyBotPlayDead 1`.
- Entry is a one-shot `PM_PLAYDEAD` request consumed by `PM_CheckPlayDead`; it validates standing/crouch clearance, health, weapon-ready, no ladder, no throwing knife, grounded, no carried flag, not mounted, not holding heavy weapon/tank, not poisoned/water/locked. The pose holds a real death animation via `BG_AnimScriptEvent(ANIM_ET_DEATH)` and clears prone/duck/timers so the body visibly lies flat.
- **Normal recovery:** any movement, jump, attack, use or weapon-selection input requests exit; `PM_CheckPlayDead` performs the clearance check (crouch/prone fallback), restores standing/duck state, plays the get-up animation, plays weapon-change sound/raise animation and applies the existing 500 ms lock, preventing combat exploits.
- **Bot operation:** bots may attempt Fake Death only on a landed, ready, non-hurt state after a kill; once activated, Omni-Bot movement input is suppressed for at most 650 ms so the emote is actually visible. On timeout, damage, damage-recent, disable/pause, death or respawn the pose exits (or is cleared by combat/respawn code) and normal Omni-Bot control resumes on the next frame. No movement/combat input is stored or replayed.
- **Compatibility:** `player_die` clears `EF_PLAYDEAD`; respawn/pause/game end cancel the bot gesture; weapons are blocked while the eFlag is active by existing pmove rules; revive/death paths remain server-authoritative; Omni-Bot receives no protocol change (it only sees normal usercmds/pmove state).
- Live validation on ET Legacy 2.86.2: activation at t=51850, timeout exit requested at t=52500 (650 ms), normalized deactivation at t=52550; status counters `playdeads` / `playdead_exits` and per-bot `playdead_cd` track usage.

## Anti-spam, rate limits and performance

- Per-bot chat cooldown (`g_parazitFunnyBotInterval`, 1-120 s), global ordinary-chat interval (`g_parazitFunnyBotGlobalInterval`, 0-60 s), sliding one-minute cap (`g_parazitFunnyBotMaxMessagesPerMinute`, 0-120, default 12).
- Per-bot gesture cooldown 30 s, command cooldown 30 s, sound cooldown 60 s; global command/sound intervals 1-120 s; conversation pauses use global interval and minute cap.
- High-priority events (priority >= 8) and round events bypass the global action interval. `PlayDead`/`DanceMode` follow-up lines bypass only the per-bot chat cooldown; every other gate still applies.
- Fixed-size arrays for per-slot state, 256-command/224-unique-sound cache, 57-entry Gavrila voice table and minute ring; no per-frame heap allocation in normal operation; logging only when `g_parazitFunnyBotDebug > 0`; no extra network messages to bots (sounds are sent to eligible humans only via one temp entity; voice macros use the existing voice-chat path).
- 15-minute stability validation with exactly 12 Omni-Bot players (6 Axis / 6 Allies), real ET Legacy client, at least two forced map changes/intermissions and default template values is recorded in `TEST_REPORT_4.0.5.md` (see repository root).

## Diagnostics and debug format

`parazit_funnybot_status` (server console/RCON) prints version `4.0.5`, flags/modes, clamped tuning (including `memory` and `emotions`), content counts (`messages=2400`, `obscene=2000`, `conversations=400`), audio counts, client distribution, event/action/skip counters (including `voice_sounds`, `memory_updates`, `rivalries`, `rival_kills`, `emotion_shifts`), round state and one line per bot (name, team, personality, `emotion`, `nemesis`, active `rivalries`, `memory_events`, `emotion_shifts`, kills/deaths, last killer, hop/gesture/feign state, chat/command/sound/Play Dead cooldowns).

With `g_parazitFunnyBotDebug 1` or `2`, `[PARAZIT-FUNNY]` lines use these consistent fields:

- Message: `BOT="name" PERSONALITY=... EMOTION=... NEMESIS=n EVENT=... LANG=... MESSAGE_ID=... PROFANITY=CLEAN|MILD|STRONG ROTATION=OK|OFF DUPLICATE=NO|YES CHANCE=n COOLDOWN=ms PLAYDEAD=0|1 CONVERSATION=0|1 COMMAND=- SOUND=- CONTEXT=... MESSAGE="..."`
- Command: `BOT="name" PERSONALITY=... EVENT=COMMAND COMMAND=!name STATUS=EXECUTED INSTRUCTIONS=total EXECUTED=n SOUND=path SOUND_STATUS=TRIGGERED|DISABLED CHAT=0|1 CHAT_BLOCKED=0 CHANCE=n TARGET=slot CONTEXT=...` plus one `EVENT=COMMAND_INSTRUCTION ... INSTRUCTION=n TYPE=SOUND|CHAT STATUS=EXECUTED|SKIPPED ...` line per instruction and `COMMAND_CHAT=!name MESSAGE="..."` for the first chat.
- Sound: `BOT="name" PERSONALITY=... EVENT=GAVRILA_VOICE CATEGORY=#1|#2|#3 SUBMENU=... VOICE_ID=... MODE=ALL|TEAM STATUS=TRIGGERED CHANCE=n TARGETS=n CONTEXT=...`; legacy sound-only fallback (commands disabled) logs `EVENT_SOUND=... STATUS=TRIGGERED`.
- Block: `BLOCK=<type> BOT/SLOT=... REASON=...` with cooldown/interval/limit values; debug level 2 includes chance, cooldown, busy, unsafe, stale, no-human/target, minute-quota and Play Dead detail.
- Play Dead: `PLAYDEAD BOT_SLOT=n STATUS=ACTIVATED|EXIT_REQUESTED|DEACTIVATED REASON=...`
- Conversation: `CONVERSATION=START BOT_A=... BOT_B=... LANG=... PROFANITY=... LINES=... DELAY=... ROTATION=... CONTEXT=... CONTEXT_TYPE=MEDIC|AMMO|ARTILLERY|DEATH|OBJECTIVE|GENERAL`, per-line `EVENT=BOT_TO_BOT_CONVERSATION ... CONTEXT_TYPE=... LINE=x/y`, and `CONVERSATION=END REASON=... LINES=... LANG=...`
- Memory/emotions: `MEMORY BOT=... EVENT=... OTHER=... EMOTION=... HOSTILITY=... ENCOUNTERS=...`, `EMOTION BOT=... FROM=... TO=... REASON=...`, `MEMORY_CLEARED REASON=memory_cvar_disabled`.
- Names/modes/state: `NAMES BOT_SLOT=... ACTION=ASSIGN|RESTORE ...`, `MODES_CHANGED ...`, `SOUNDS_PREPARED COUNT=... ASSETS=... DADA=1 LIMIT=256`, `SELECTOR_STATE RESTORED ...`.

## Eight configuration examples

Replace values in the existing section of `parazit.cfg`; do not duplicate CVARs.

**1. Balanced staging / default template (all features, mixed languages, mild language mix):**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotChance "25"
set g_parazitFunnyBotInterval "20000"
set g_parazitFunnyBotLanguage "5"
set g_parazitFunnyBotProfanity "3"
set g_parazitFunnyBotProfanityChance "50"
set g_parazitFunnyBotRotation "1"
set g_parazitFunnyBotNoRepeat "50"
set g_parazitFunnyBotMemory "1"
set g_parazitFunnyBotEmotions "1"
set g_parazitFunnyBotConversation "1"
set g_parazitFunnyBotConversationChance "15"
set g_parazitFunnyBotConversationDelay "2500"
set g_parazitFunnyBotGlobalInterval "5000"
set g_parazitFunnyBotMaxMessagesPerMinute "12"
```

**2. Family-friendly English server (clean text, no bots swearing):**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotLanguage "1"
set g_parazitFunnyBotProfanity "0"
set g_parazitFunnyBotProfanityChance "0"
set g_parazitFunnyBotChance "20"
set g_parazitFunnyBotConversationChance "10"
```

**3. Romanian community server (colorful clean/mild humor, low volume):**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotLanguage "2"
set g_parazitFunnyBotProfanity "1"
set g_parazitFunnyBotChance "25"
set g_parazitFunnyBotInterval "30000"
set g_parazitFunnyBotGlobalInterval "8000"
set g_parazitFunnyBotMaxMessagesPerMinute "8"
```

**4. Hungarian/Polish mixed Objective server:**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotLanguage "5"
set g_parazitFunnyBotProfanity "2"
set g_parazitFunnyBotChance "35"
set g_parazitFunnyBotRotation "1"
set g_parazitFunnyBotNoRepeat "80"
set g_parazitFunnyBotConversation "1"
set g_parazitFunnyBotConversationChance "20"
```

**5. Late-night adult server (strong language allowed, still capped):**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotLanguage "5"
set g_parazitFunnyBotProfanity "2"
set g_parazitFunnyBotChance "50"
set g_parazitFunnyBotInterval "15000"
set g_parazitFunnyBotGlobalInterval "3000"
set g_parazitFunnyBotMaxMessagesPerMinute "20"
```

**6. Stock Omni-Bot look (text reactions only, no rename, no colors, no gestures/Play Dead):**

```cfg
set g_parazitFunnyBots "3"
set g_parazitFunnyBotNames "0"
set g_parazitFunnyBotChatColors "0"
set g_parazitFunnyBotPlayDead "0"
set g_parazitFunnyBotLanguage "1"
set g_parazitFunnyBotProfanity "0"
set g_parazitFunnyBotPersonality "0"
```

**7. Commands and media showcase (needs `commands.db` + `z_prz_2027_sound.pk3` on server and clients):**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotCommands "1"
set g_parazitFunnyBotCommandChance "50"
set g_parazitFunnyBotCommandInterval "10000"
set g_parazitFunnyBotSounds "1"
set g_parazitFunnyBotSoundChance "50"
set g_parazitFunnyBotSoundInterval "10000"
set g_parazitFunnyBotPlayDead "1"
set g_parazitFunnyBotPlayDeadChance "25"
set g_playDead "1"
```

**8. Staging diagnostics / gesture & Play Dead soak:**

```cfg
set g_parazitFunnyBots "63"
set g_parazitFunnyBotDebug "2"
set g_parazitFunnyBotChance "100"
set g_parazitFunnyBotInterval "1000"
set g_parazitFunnyBotGlobalInterval "1000"
set g_parazitFunnyBotMaxMessagesPerMinute "120"
set g_parazitFunnyBotConversationChance "100"
set g_parazitFunnyBotConversationDelay "1000"
set g_parazitFunnyBotPlayDeadChance "100"
set g_playDead "1"
```

Diagnostics at these last values are intentionally verbose; use them only on an isolated staging server. `parazit_funnybot_status` always reports clamped effective values and block counters.

## Upgrade and installation notes

1. Back up `parazit.cfg`, `commands.db`, `parazit.db`/SQLite databases, `server-private.cfg` and the existing media PK3s.
2. Stop the server, replace the mod PK3 and platform qagame/cgame/UI modules with 4.0.5, keep or install `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` **unchanged and separate** in both server and client `parazit` directories. Do not rename or merge them into the official PK3.
3. Update `parazit.cfg` using the 4.0.5 Funny Bot section; `parazit.cfg` template sets `g_parazitFunnyBots 63`. If upgrading from 4.0.4, note that `g_parazitFunnyBotInterval` is now the per-bot cooldown and `g_parazitFunnyBotGlobalInterval` is the global message interval.
4. Restart the server and clients (a map restart is not enough to load new native modules on all setups). Verify `parazit_funnybot_status` reports `FunnyBot version=4.0.5`, `messages=2400`, `obscene=2000`, `conversations=400`, `languages=4`, `names_count=119` and `sounds_count=122` with a valid `commands.db`/sound PK3 (or a lower count without them).
5. Optional: keep `g_parazitFunnyBotDebug 1` for one map on staging, then return it to `0`.


## 4.1.0 AI extensions (optional)

PARAZIT-Mod 4.1.0 keeps the 4.0.5 Funny Bot message, command, audio and NCS
behavior unchanged while adding the optional verified Game Assistant
(`docs/AI_ASSISTANT.md`), optional loopback Ollama selection fallback
(`docs/AI_OLLAMA.md`) and 20 independently configurable deterministic
human-like extensions (`docs/HUMAN_AI.md`). The new server CVARs are listed in
`docs/SERVER_CVARS.md` and the public `parazit/parazit.cfg` template; compiled
defaults stay off/0 for existing configurations. `parazit_funnybot_status` now
includes `AIHuman version=4.1.0` counters and per-bot profile lines.

## 4.1.1 language, profanity, personalities and events

- **Language indexing fix:** `g_parazitFunnyBotLanguage` is consistently
  `0` disabled, `1` English, `2` Romanian, `3` Hungarian, `4` Polish,
  `5` mixed across deterministic messages, AI ambient bot chat, AIHuman
  commentator, emotional reactions, rivalries/arguments, tactical and
  intermission output. The 4.1.0 ambient prompt array was shifted by one
  index; this is fixed and covered by tests.
- **Unified profanity:** `g_parazitAIProfanityMode` (`0` clean default,
  `1` mild, `2` strong, `3` mixed), `g_parazitAIProfanityChance` (`0`-`100`)
  and `g_parazitAIProfanityScope` (`127` all: 1 classic, 2 conversations,
  4 commentator, 8 assistant/questions, 16 reactions, 32 tactical/objective,
  64 end-game/intermission). Legacy `g_parazitFunnyBotProfanity*` keeps
  working unchanged when the new mode is `0`; existing configs are not opted
  in automatically. Factual data, CVAR names and commands are preserved.
- **Ten AI personalities:** `g_parazitAIPersonalities`,
  `g_parazitAIPersonalityRandomizer`, `g_parazitAIEmotionalVoice`,
  `g_parazitAISarcasm`, `g_parazitAIRageMode`, `g_parazitAIFriendlyMode`.
- **Funny AI events:** `g_parazitAIEventRevenge`, `g_parazitAIEventCamperHunter`,
  `g_parazitAIEventNoobDetector`, `g_parazitAIEventLuckyKill`,
  `g_parazitAIEventBetrayal`, `g_parazitAIEventRageQuit`,
  `g_parazitAIEventCelebration`, `g_parazitAIEventSoundReaction`,
  `g_parazitAIEventChance`, `g_parazitAIEventCooldown`. All event switches
  default to `0`; Rage Quit only talks and Sound Reaction only uses existing
  registered sounds.
- **AI Commentator Advanced:** `g_parazitAICommentatorLive`,
  `g_parazitAICommentatorHype`, `g_parazitAICommentatorFails`,
  `g_parazitAICommentatorComeback`, `g_parazitAICommentatorPotm`,
  `g_parazitAICommentatorSummary`, `g_parazitAICommentatorCooldown` add
  First Blood, multikill, objective, dynamite, comeback, Player of the Match
  and funny match summary commentary from real events. See
  [AI_411_FEATURES.md](AI_411_FEATURES.md).


## 4.2.0 Extreme AI content, memory and welcome

The 4.1.1 FunnyMessage catalog (2400 messages, 400 conversation scripts, 119
names, 16 personalities) remains unchanged for existing configurations and
legacy tools. The 4.2.0 development layer adds a separate deterministic,
template-cached catalog for all AI paths:

- **Catalog size:** 12,800 reply slots (8 languages x 5 levels x 16
  personalities x 20 event contexts), 2,000 bot conversations and 1,600 welcome
  templates (200 per language, 5 levels x 8 categories x 5 variants).
- **Languages:** English, Romanian, Hungarian, Polish, German, French, Italian,
  Spanish. Legacy `g_parazitFunnyBotLanguage` values 1-4 select EN/RO/HU/PL;
  value 5 cycles all eight new languages.
- **Vulgarity levels (0-4):** `0 CLEAN`, `1 MILD`, `2 VULGAR`, `3 HEAVY`,
  `4 EXTREME`. New selector: `g_parazitAIProfanityLevel` (default `-1` inherits
  legacy `g_parazitAIProfanityMode`; shipped template uses `4`). The old mode
  0-3 is never silently reinterpreted.
  Romanian HEAVY/EXTREME uses explicit full-word interjections on both lines
  of each bot conversation; mild phrases remain available at lower levels.
  Romanian EXTREME rotates 240 original full event replies (12 per event),
  and 50 matched two-speaker conversations (100 lines). Other strong Romanian
  paths share a 64-variant interjection bank without English filler. These
  are original gaming phrases in colloquial Romanian, not copied dialogues.
  Every Romanian entry is ASCII (no diacritics) and spelled with full words
  (mother-directed, blasphemous and scatological curses); short contractions
  such as "ma-sa" are expanded to "mama lui"/"mamei lui".
- **Full words:** `g_parazitAIFullWords 1` selects the full-word catalog; no
  censored abbreviations or asterisks are emitted. Generated messages stay
  ASCII-safe for the ET font and preserve commands, CVARs and factual values.
- **Anti-repetition:** `g_parazitAIAntiRepeat 1` and
  `g_parazitAIAntiRepeatHistory 200` keep bounded per-bot/global/welcome
  histories in RAM; no per-frame SQLite or model calls.
- **Persistent memory:** `g_parazitAIPlayerMemory 1`,
  `g_parazitAIPlayerMemoryDays 30`, `g_parazitAIPlayerMemoryEvents 16` and
  `g_parazitAIRivalryMemory 1` use the additive `ai_player_memory` SQLite table
  keyed by verified GUID (never raw IP): name, last seen/map, preferred weapon
  and class, kills/deaths/headshots, killstreaks, objectives, teamkills, kick
  and rival bot/count, language memory/preference, bounded recent
  events and personal welcome opt-outs. Writes are batched/flushed on disconnect,
  round end and periodic ticks. Players can use `parazit_aimemory status` or
  `parazit_aimemory clear`.
- **Smart welcome:** `g_parazitAIWelcome 1`,
  `g_parazitAIWelcomeNewPlayer 1`, `g_parazitAIWelcomeReturningPlayer 1`,
  `g_parazitAIWelcomeProfanity 1`, `g_parazitAIWelcomeUseMemory 1`,
  `g_parazitAIWelcomeColoredName 1`, `g_parazitAIWelcomeAutoLanguage 1`,
  `g_parazitAIWelcomeGeoIP 1`,
  `g_parazitAIWelcomeLanguageFallback 1` (1 English ... 8 Spanish),
  `g_parazitAIWelcomeCooldown 120` seconds and
  `g_parazitAIWelcomeDelay 3000` ms. Greeting language priority is explicit
  `parazit_lang` preference, remembered language, recent detected chat, existing
  local GeoIP country estimate, configured fallback. Nicknames keep valid ET
  color codes and are reset with `^7`; quotes, semicolons, backslashes and
  control characters are rejected. Personal commands:
  `parazit_lang auto|en|ro|hu|pl|de|fr|it|es`,
  `parazit_aiwelcome 0|1`, `parazit_aiwelcome vulgar 0|1`,
  `parazit_aiwelcome memory 0|1`.
- **Combat reactions:** normal kill/death/headshot, kick, shove, friendly fire,
  revenge, spree, multikill, Panzerfaust, grenade, dynamite, landmine, revive,
  teamkill, objective, victory, defeat, intermission. Only real server events
  are used; no hidden event data or invented kills.
- **Performance policy:** existing Qwen3-1.7B Q4_K_M / llama.cpp runtime and
  thread count are unchanged; the catalog/welcome/memory features are local
  deterministic text/SQLite and never require cloud services.
