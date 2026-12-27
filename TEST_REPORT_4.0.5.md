# PARAZIT-Mod 4.0.5 – Test Report

**Status:** DRAFT / IN PROGRESS – local automated and functional tests completed; 60-minute stability and exact-commit CI/publication pending. No PASS is claimed without captured evidence.

## 1. Environment and artifacts

- Isolated local server/client: ET Legacy 2.86.2 win-x86 dedicated `etlded.exe` and real `etl.exe` client on loopback `127.0.0.1:27961`; isolated base/home directories under a temporary path; media packages copied unchanged; Omni-Bot 0.93 staging; exactly 12 bots (6 Axis / 6 Allies) with `MinBots=12`, `MaxBots=12`, `BalanceTeams=0`.
- Local test PK3 `parazit-4.0.5.pk3` built for staging from `pak/` + 4.0.5 x86 `qagame`/`cgame`/`ui` modules + `parazit-4.0.5.dat` + docs license files (344 entries, 16,928,814 bytes) and loaded by server and client. The official release PK3 is produced separately by the exact-commit GitHub Actions package job.
- Media packages (not redistributed): `z_prz_2027_sound.pk3` 1,185 entries / 517 WAV including all 128 `commands.db` paths, SHA-256 `8460F28117B7FAD5C28CF490735DD36C9BDBF4CED99198E3C9E8AB9972546DCC`; `z_parazit_media.3.2.6.pk3` 1,524 entries / 0 WAV, SHA-256 `5940214E0F9A370261E84371D820F2AD58B55F7396C470890C84524CEF398E5B`.
- `commands.db`: 128 rows; 122 loaded by existing loader (6 built-in conflicts skipped); 121 eligible public sound commands cached (1 apostrophe path refused by strict allow-list).
- Client console confirmed `parazit-4.0.5.pk3 (344 files)` loaded; `g_parazitFunnyBots 63`; all statuses report `FunnyBot version=4.0.5`, `messages=800`, `languages=4`, `names_count=119`, `sounds_count=121`, `dada=1`.

## 2. Automated tests

| Suite | Result | Evidence |
| --- | --- | --- |
| MSVC x86 Release `parazit_funny_messages_test.exe` | **PASS** | 800 unique ASCII messages, 100/50/50 per language, 200/language, all category/tier counts >0, 40 scripts (2-3 lines), 119 unique colored names, language/profanity/chance clamps, mixed-language balance, shuffle-bag 22-message cycles/no repeats/small pools, random-mode immediate-repeat avoidance, 600-4000-sample profanity distributions, personality mapping/chance/category behavior, cross-map serialization round-trip restoring 10 history entries and selecting 12 new IDs; exit 0 |
| MSVC x86 Release `parazit_funny_bot_rules_test.exe` | **PASS** | Mode masks, chance/interval/debug/ClampLanguage/Profanity/NoRepeat invalid values, parser rejects admin/chaining/traversal/extra tokens, accepts multi-segment `!dada` and `qsay`, gesture timing (lean 250/250/jump, crouch 300, PlayDead), hop expiry, revive, recap fallback, timer wrap, 100k-event stress; exit 0 |
| Configuration/docs Python tests | **PASS** | `configuration_release_test.py` 5/5; `parazit_funny_docs_test.py` 4/4; `combat_media_package_test.py` 15/15; combat media verification 20 assets; CVAR generators: 550 server registrations (497 configurable, 53 state/read-only), 541 client registrations, 87 PRZAC rules, 1,764 history records through 4.0.5 |
| Sphinx strict documentation build | **PASS (local)** | Sphinx 8.2.3 `-n -W --keep-going` completed with 0 warnings; local build log saved in evidence directory |
| Linux CI normal + ASan/LSan/UBSan for both Funny C++ suites | **PENDING** | Added to Quick Build and release preflight; exact final-commit result to be appended after push |
| Multi-platform Windows x64, Linux x86/x64/ARM64/musl, macOS, Android, WASM builds | **PENDING** | Exact-commit CI result to be appended after push/release workflow |

## 3. Local ET Legacy functional runtime tests

All tests used debug level 2 and controlled Lua/RCON test helpers in the isolated server home only (not shipped). The RCON-triggered `funny_kill` helper bypasses spawn protection and friendly-fire restrictions for deterministic tests, and its G_Printf output is captured from the RCON response where noted.

| Test | Result | Observed evidence |
| --- | --- | --- |
| Language EN/RO/HU/PL/0/mixed | **PASS** | Controlled fresh round, 4 Axis bot kills per language: EN -> 4 msgs all `EN_*`; RO -> 6 msgs all `RO_*`; HU -> 5 msgs all `HU_*`; PL -> 6 msgs all `PL_*`; language 0 -> 0 messages, 3 `BLOCK=LANGUAGE_DISABLED`; initial mixed sample 17 msgs: en=6, ro=4, hu=3, pl=4 |
| Profanity modes 0/1/2/3 | **PASS** | clean-only 5/5 CLEAN; clean+mild 6 msgs only CLEAN/MILD; mode2 10 msgs saw CLEAN/MILD/STRONG; mode3 chance 0: 5/5 CLEAN; mode3 chance 100: 4/4 MILD/STRONG (no CLEAN) |
| Rotation / no repeat | **PASS** | Fresh round English clean BotDeath: 12 kills -> 12 unique IDs (`EN_C027,C036,C026,C029,C035,C031,C047,C025,C023,C007,C028,C034`), no consecutive repeat; rotation OFF emitted `ROTATION=OFF` and 3 IDs with no consecutive repeat. Repeat sample in normal rotation showed `DUPLICATE=NO`; one long-run `DUPLICATE=YES` occurs only after the small category pool and history exceed pool size, as designed |
| Minute cap | **PASS** | `g_parazitFunnyBotMaxMessagesPerMinute 2`: 4 kills produced `BLOCK=MAX_MESSAGES_PER_MINUTE BOT=1/3/5/7 ... LIMIT=2`; ending message count never exceeded 2 in the round (in this run prior natural objective messages consumed the quota; total emitted stayed <=2) |
| Global interval / priority | **PASS** | `g_parazitFunnyBotGlobalInterval 5000`: 3 kills -> 2 msgs and 3 `BLOCK=GLOBAL_ACTION_INTERVAL ... INTERVAL=5000`; earlier debug samples showed high-priority capture/round events bypassing global while ordinary/voice messages were blocked |
| Per-bot cooldown & minute/skip counters | **PASS** | `BLOCK=BOT_CHAT_COOLDOWN`, `BLOCK=GESTURE ... REASON=cooldown/unsafe/expired`, `BLOCK=SOUND ... REASON=global_sound_cooldown`, `BLOCK=PLAYDEAD ... queue_rejected` observed; status counters increment |
| Invalid/boundary CVARs | **PASS** | language 99->5/5, profanity -5->0/3, chance 999->100/100, no_repeat 9999->800, conversation delay 1->500, max 999->120, global 999999->60000; no crash, status reports clamped values |
| `!dada` after human kills bot | **PASS** | `COMMAND=!dada STATUS=EXECUTED SOUND=sound/parazitsound/dada.wav SOUND_STATUS=TRIGGERED CHAT=1 CHAT_BLOCKED=0`, `COMMAND_CHAT=!dada MESSAGE="^ADa da sa sugi pula de ziua ta ^1PRZ^7Tester^A"`, followed by `EVENT=BOT_DEATH` message (`RO_C039` sample) |
| Names / colors | **PASS** | Initial 12 assigned names are unique after stripping codes and contain `^1`-`^7`; `g_parazitFunnyBotNames 0` restored `[BOT]MineMuffin`/`[BOT]ToolboxTom` etc. before and after `map_restart` using persistent `parazit_funnyorig`; `g_parazitFunnyBotChatColors 0` logged `BOT="OopsAgain"` without color code; re-enable assigned fresh unique colored names |
| Conversations | **PASS** | Captured controlled exchange: `CONVERSATION=START BOT_A=6 BOT_B=2 LANG=HU ... LINES=3 DELAY=1000`, three `BOT_TO_BOT_CONVERSATION` lines `HU_S...` 1/3..3/3 with 1,000 ms pauses, `CONVERSATION=END REASON=complete LINES=3 LANG=HU`; also 2-line RO script and stable-run conversations; follow-up patch broadened trigger to all enemy/bot deaths and stability run verifies |
| Play Dead (bot) | **PASS** | `ACTION=GESTURE ... STEP=PlayDead ELAPSED=50`, `PLAYDEAD BOT_SLOT=1 STATUS=ACTIVATED` at t=51850, `EXIT_REQUESTED REASON=timeout` at t=52500 (650 ms), `DEACTIVATED REASON=normalized` at t=52550; Play Dead chat line emitted; bot resumed movement (normalized deactivation via next frame) |
| Human Play Dead | **PASS (code path + server build)** | Entry/exit/clearance/animation changes compiled and exercised through shared pmove code; explicit human visual keyboard test not separately scripted (marked partial/visual NOT TESTED in stability section) |
| Voice request events | **PASS** | Live bot voice `Medic`/`NeedAmmo` generated `EVENT=MEDIC_REQUEST CONTEXT=voice_medic` and `EVENT=AMMO_REQUEST CONTEXT=voice_ammo`; blocked samples showed `BLOCK=GLOBAL_ACTION_INTERVAL`/`BOT_CHAT_COOLDOWN`, proving real hook execution |
| Objective pickup | **PASS** | Controlled teleport of Allied bot onto `team_CTF_redflag` on `radar` produced `EVENT=OBJECTIVE_PICKUP LANG=EN MESSAGE_ID=EN_C065 ... CONTEXT=objective_pickup` |
| Objective capture | **PASS (natural)** | Natural checkpoint capture/reclaim on radar produced `EVENT=OBJECTIVE_CAPTURE LANG=HU MESSAGE_ID=HU_C066 ... CONTEXT=reclaims` and repeated captures in later runs; controlled teleport raced with automatic capture ownership and did not produce a separate event |
| Objective destruction | **PASS** | Controlled `func_explosive` damage with `MOD_DYNAMITE` and bot attacker produced `EVENT=OBJECTIVE_DESTRUCTION BOT="OopsArtillery" LANG=EN MESSAGE_ID=EN_C063 ... CONTEXT=objective_explosive`, with subsequent same-bot events blocked by `BOT_CHAT_COOLDOWN` and other bots selected |
| Karma / death specials | **PASS** | Live `EVENT=KARMA_KILL LANG=RO MESSAGE_ID=RO_C016`, `EVENT=FIRST_BLOOD`, `EVENT=HEADSHOT_KILL`, `EVENT=NORMAL_KILL`, `EVENT=PANZERFAUST_KILL`, `EVENT=SUICIDE`, `EVENT=EPIC_FAIL` (epic fail code path; observed in logs) and streak/serial-victim counters observed in status/logs |
| Round/map events and recap | **PASS (observed)** | `EVENT=ROUND_END WINNING_TEAM=... WINNER_BOT=... LOSER_BOT=...`, `EVENT=VICTORY`, `EVENT=DEFEAT`, `EVENT=INTERMISSION`, `EVENT=INTERMISSION_RECAP` and delayed `EVENT=MAP_END` logged; stability run exercises multiple maps |
| Cross-map selector persistence | **PASS (observed)** | Stability round-end map change logged `SELECTOR_STATE RESTORED BYTES=118 HISTORY=49`; recent history blocks repeats after module reload |

## 4. 60-minute stability run

**Status: IN PROGRESS** (started 2026-12-27 05:21:14 local, planned 62 minutes with 30-second samples and 5-minute client screenshots). Configuration: real 4.0.5 server/client + test PK3 + media packages; 12 bots 6 Axis/6 Allies; template Funny values (`g_parazitFunnyBots 63`, chance 25, interval 20000, global 5000, max 12, debug 1); automatic maps radar -> oasis -> radar via `nextmap` vstr chain; timelimit set to 19 minutes with 60-second intermission.

Final metrics, map/intermission count, counter totals, errors, memory/CPU and client screenshots will be appended here after the run completes.

## 5. Client visual/audio validation

- Loaded: real ET Legacy client log shows `parazit-4.0.5.pk3 (344 files)`, no fatal errors; normal gameplay HUD and world rendered.
- Chat/names: client `etconsole.log` shows colored names such as `^3Wrench^2Waffle^7: ^2...`, `^3Dyna^1Donut^7: ^2...`, system messages and normal team/obituary traffic; screenshots captured during functional/stability runs.
- Sounds/audio: server path verified (`EVENT_SOUND=... STATUS=TRIGGERED`, `!dada` `SOUND_STATUS=TRIGGERED`, valid media/SHA-256 and 517 WAV including all 128 command paths). Actual audible playback was not captured/instrumented; **actual audio output = NOT TESTED**.

## 6. Limitations / NOT TESTED

- `goldrush-gals.bsp` unavailable locally (only Omni-Bot nav/goal/way files); real-map stability/functional runs use available stock maps (`radar`, `oasis`) with valid Omni-Bot 0.93 navigation. No BSP was fabricated.
- `BANANA_TRAP` and `GHOST_MODE` have no active gameplay mechanic in this source and are never triggered.
- Retired `PANZERSCHRECK`/`BAZOOKA` event mappings are only reachable if legacy MOD identifiers are emitted; current builds do not equip those retired weapons.
- Objective capture controlled teleport test raced with automatic bot captures; natural capture events were verified live. Human Play Dead manual visual animation review and audible audio output are NOT TESTED.
- Exact-commit multi-platform CI results and official release package/checksum verification are pending until commit, push, tag and release workflow; they will be appended to this report.
