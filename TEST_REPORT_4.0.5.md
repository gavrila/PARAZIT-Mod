# PARAZIT-Mod 4.0.5 - Test Report

**Status:** FINAL - all mandatory local automated, regression, audio, functional, transition and 15-minute stability tests PASS; exact-commit CI verification is recorded below.

- Branch / PR: `parazit-4.0.5-development` / PR #31; validated code commit `6a1e5aa` with test/workflow cleanup `f50bff4`, followed by the final documentation/audit commit; exact-commit CI results are recorded in the CI table below.
- Author/committer identity: `gavrila <5654154+gavrila@users.noreply.github.com>`.
- Release target: **4.0.5 Stable**, tag `v4.0.5`, `project/info.db`: `versionPoint = 5`, `releaseChannel = stable`.
- Preserved untouched: 3.2.6 Stable, 4.0.0 Stable, 4.0.4 Experimental, production server, and external media packages (SHA-256 below).

## 1. Environment and artifacts

- Isolated local server/client: ET Legacy 2.86.2 win-x86 dedicated `etlded.exe` and real `etl.exe` client on loopback `127.0.0.1:27961`, isolated base/home directories, Omni-Bot 0.93 staging, exactly 12 bots (6 Axis / 6 Allies) with a real human client connected.
- Staging PK3 `parazit-4.0.5.pk3` (344 entries) built from `pak/` + current 4.0.5 x86 `qagame`/`cgame`/`ui` modules; client and server used the same latest build modules.
- External media packages kept separate, unchanged and not bundled: `z_prz_2027_sound.pk3` (1,185 entries / 517 WAV) SHA-256 `8460F28117B7FAD5C28CF490735DD36C9BDBF4CED99198E3C9E8AB9972546DCC`; `z_parazit_media.3.2.6.pk3` (1,524 entries / 0 WAV) SHA-256 `5940214E0F9A370261E84371D820F2AD58B55F7396C470890C84524CEF398E5B`.
- Production `commands.db` (hash `66C0F1775472F5FF6D8017F7B80B1704ED228238E5C8BA9A29A7B34A1040C707`, identical to `Desktop/commands.db`): 128 records, 6 built-in conflicts skipped, **122 eligible public commands** cached (`SOUNDS_PREPARED COUNT=122 ASSETS=122 DADA=1 LIMIT=256`).
- Client diagnostic `cg_parazitSoundDebug` is **default `0`** (opt-in). A normal client run with default `0` produced **0** `[PARAZIT-SOUND-DEBUG]` lines and played sounds normally; enabling `cg_parazitSoundDebug 1` produced the detailed diagnostics used below.

## 2. Automated and regression tests

| Suite | Result | Evidence |
| --- | --- | --- |
| MSVC x86 Release `parazit_funny_messages_test.exe` | **PASS** (exit 0) | 2400 unique ASCII messages (100 clean + 250 mild + 250 strong per language; 2000 obscene total), all category/tier/language counts, 400 scripts (100 per language; clean/mild/strong + 5 contexts × 9 scripts per tier), 832 scripted lines, contextual selection all 9 scripts/context, clean fallback, general pool 96 obscene scripts, emotion chance/category bias, shuffle-bag/no-repeat/small pools/cross-map serialization, 119 unique colored names |
| MSVC x86 Release `parazit_funny_bot_rules_test.exe` | **PASS** (exit 0) | Mode/chance/interval/debug/no-repeat clamps (max 2400), ordered public parser (up to 32 segments, colors `^A`/`^B`, apostrophe path, unsafe/admin/chaining rejections), 57 Gavrila IDs / 6 submenus / 19 per category / `n6` team mode, gestures/hops, revive, recap, timer wrap, 100k stress; individual memory/rivalries/emotions (`RivalMemory`, `RIVAL_KILL` data, nemesis, bounded rivals, reset semantics, `ClearAllMemory`) |
| MSVC x86 Release `parazit_custom_command_rules_test.exe` | **PASS** (exit 0) | All eleven shortcuts, color-preserving expansion, `[d]` conflict, `g_shortcuts 0`, console context, sanitization, limits |
| MSVC x86 Release `parazit_ncs_transport_test.exe` | **PASS** (exit 0) | NCS/XCS boundaries, quote/control/boundary rejects, request sequence, bounded ACK retries, and `ParazitNcsEpoch(0)==1`, `ParazitNcsEpoch(-5)==1`, positive epochs for all map start times |
| Production `commands.db` current-header verifier | **PASS** | `VERIFY total=128 conflicts=6 skippedLevels=0 loaded=122 eligible=122 failed=0` - all 122 eligible commands parsed, sound+chat instruction expansion with sample context, every ET color sequence preserved in order, every `[a]`..`[w]` shortcut expanded, non-zero sound+chat instruction counts |
| Python `parazit_funny_docs_test.py` | **PASS** (4/4) | Funny guide/CVAR/template/external media/names/release metadata guards |
| Python `parazit_funny_regression_test.py` | **PASS** (6/6) | Automatic full-command routing + sound-only fallback prohibition, single ordered sound+chat loop/preflight/per-instruction logs, unchanged per-client sound temp entity, NCS positive epoch + sync gate + opt-in `cg_parazitSoundDebug` default 0, contextual triggers, memory/rivalry/emotion wiring, 2400/2000/400 scope |
| Python `configuration_release_test.py` | **PASS** (5/5) | Regenerated server/client/CVAR-history references, configuration profile, staging/release checks |
| Python `combat_media_package_test.py` | **PASS** (15/15) | Media/package verification unchanged; external media packages remain separate |
| Sphinx strict documentation build | **PASS** | Sphinx `-n -W --keep-going` completed with 0 warnings |
| Exact final-commit GitHub Actions CI | **PASS** | PASS - final PR head: Build Documentation, Quick Build (Linux 64-bit only, push + pull_request), Quick Build (Mixed Platforms) and Build Multi-Platform all completed success (Windows x86/x64, Linux x86/x64/i386/ARM64/musl, macOS Intel/Apple Silicon universal, Android arm64/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks, release package assembly, sanitizer preflight) |

## 3. Audio regression: exact cause, fix and real client validation

- **Exact cause:** `ncsblock` used `level.startTime` as its epoch. On a fresh map `level.startTime == 0`; the client NCS parser requires `epoch > 0 && sequence > 0`, so it rejected `ncsblock 0 <seq>` and never sent `ncsack`. The server remained waiting for the ACK, stopped streaming the remaining NCS entries, and the client's `cgs.gameSounds[]` / NCS sound table stayed empty (`path=""`, `handle=0`). Chat still appeared because it does not depend on NCS, while the server still logged `SOUND_STATUS=TRIGGERED`. After `map_restart`/later maps `level.startTime` was non-zero, which made the failure look intermittent.
- **Fix:** `ParazitNcsEpoch(level.startTime)` (`startTime >= 0 ? startTime + 1 : 1`, `src/bgame/ncs_transport.h`) is used for every `ncsblock` send and for server `ncsack` validation. The existing `G_ProcessPendingCommands` bounded NCS/XCS streaming, `G_SoundIndex` registration, cached 224-asset sound table, `EV_GLOBAL_CLIENT_SOUND` per-target event and chat transport were kept unchanged. `FunnyClientNcsReady` gates bot sound execution during initial sync/reconnect/map-restart/map-change (`REASON=client_sync_pending`, `sync_pending` skip counter). Client diagnostics are opt-in through `cg_parazitSoundDebug 1` (default `0`).
- **Manual confirmation:** the maintainer confirmed in the real ET Legacy client that Funny Bot AI messages and sounds now both work.
- **Real client instrumented evidence (`cg_parazitSoundDebug 1`):**
  - Initial connect: positive epoch NCS blocks/ACKs (`NCSACK_SENT epoch=1 ...`), 157 NCS sounds registered with handles; all 122 command sound paths registered with non-zero handles.
  - Human `!prind`: chat `^A Da cand va prind va nenorocesc nobody^A`, client `event=GLOBAL_SOUND self=0 index=118 path="sound/parazitsound2/nenorocesc.wav" handle=837`; WASAPI loopback capture correlation peak for `nenorocesc.wav` at 0.774s (z=5.00).
  - Automatic bot `!cand` and `!prind` (temporary test `commands.db` containing only the exact production definitions of those two commands; production database restored afterwards):
    - `!cand`: server `COMMAND=!cand STATUS=EXECUTED INSTRUCTIONS=2 EXECUTED=2 SOUND=sound/parazitsound/panacand.wav SOUND_STATUS=TRIGGERED CHAT=1`; chat `^ADumnezoooo da pana cand MP40`; client `GLOBAL_CLIENT_SOUND self=0 target=0 index=29 path="sound/parazitsound/panacand.wav" handle=771`; loopback correlation peak at 0.94s (z=58.99).
    - `!prind`: server `COMMAND=!prind STATUS=EXECUTED INSTRUCTIONS=2 EXECUTED=2 SOUND=sound/parazitsound2/nenorocesc.wav SOUND_STATUS=TRIGGERED CHAT=1`; chat `^A Da cand va prind va nenorocesc ^3Engineer^7Oops^A`; client `GLOBAL_CLIENT_SOUND self=0 target=0 index=30 path="sound/parazitsound2/nenorocesc.wav" handle=837`; loopback correlation peak at 4.748s (z=78.72).
  - **WASAPI loopback capture** (not just event logs) confirms non-silent audio output containing the exact played WAV waveforms for human and bot executions; raw captures and analysis JSON are retained in the local evidence directory (`loopback-human-prind.raw`, `loopback-bot-cand-prind.raw`, analysis JSONs).

## 4. All 122 Funny Commands, shortcuts and ET colors

- Offline audit: 122/122 commands with sound+chat instructions; 122/122 unique sound paths exist in the unchanged `z_prz_2027_sound.pk3`, all pass RIFF/WAVE header checks; client NCS registration table has **122/122** command sound paths with handle != 0 (`sound-audit.json`).
- Runtime sweep: all **122** production command sound paths were sent with `playsound`; client received 124 `GLOBAL_SOUND` events and **122/122** unique command paths resolved with non-zero handles; missing=[] zero=[]; loopback capture for the sweep: 39.99s, RMS 0.467, peak 1.383, active 100ms windows 399/399.
- Human `!prind` and bot `!cand`/`!prind` show ET color codes preserved (`^A`, colored victim names) and shortcuts expanded (`[k]` -> victim name, `[w]` -> weapon/`nobody` as appropriate); offline verifier confirms all 11 shortcuts and all ET color pairs for all 122 commands.
- Chat/anti-spam behavior retained: atomic command preflight, one ordered sound+chat instruction loop, per-instruction logs, and skip diagnostics. No raw/admin/RCON command execution; public eligibility limited to level 0 definitions.

## 5. Gavrila Sounds #1, #2 and #3

- Unit/table checks: all **57** original voice-menu IDs across all three categories and both submenus of each (`wm_quickemt_alt` + `wm_quickemt2_alt`; `wm_quickm3_alt` + `wm_quicke4_alt`; `wm_quickm77_alt` + `wm_quicke1_alt`; 19 per category, `n6` team mode) wired through the real `G_Voice` path and validated against both unchanged `.voice` scripts.
- Stability runtime (`stability-final-server-stderr.log`): `EVENT=GAVRILA_VOICE ... STATUS=TRIGGERED` counts: **#1=6**, **#2=5**, **#3=3**; `voice_sounds` status counter and client original `.voice` chat/sound handling observed.
- **Media audit (2026-12-27):** all **22** unique local PK3/ZIP archives were scanned (`pak0`/`pak1`/`pak2`, `legacy_v2.86.2`, `parazit-4.0.0`/`4.0.4`/`4.0.5`, `z_prz_2027_sound`, `z_parazit_media.3.2.6`, `xmod-2.0.4`, xmod `z_prz_2027_media.b14`, map PK3s and staging PK3s). **36/57** referenced paths exist in the unchanged `z_prz_2027_sound.pk3` (`sound/emtcustom/` contains exactly those 36 WAVs). The **21 missing exact paths** are `sound/emtcustom/12.wav` (`g12`), `sound/emtcustom/way.wav` (`08-2`) and all 19 category #3 paths under `sound/extra/` and `sound/vo/...`; `z_prz_2027_sound.pk3` has no `sound/extra/` or custom `sound/vo/` entries and `z_parazit_media.3.2.6.pk3` has 0 WAV. Voice scripts are byte-identical in `z_parazit_media.3.2.6.pk3` and the xmod media PK3. Six missing basenames (`hs.wav`, `idiot.wav`, `fuckyou.wav`, `fyou.wav`, `shutup.wav`, `tk.wav`) exist only under unrelated paths (`sound/nit/`, `sound/parazitsound*/`); 15 basenames are absent from every archive. No media package was modified; no WAV was fabricated, remapped to an unrelated asset, or bundled. Their `.voice` chat text displays, audible playback for those 21 entries remains **NOT TESTED**, and all 57 IDs stay wired for when the original media supplies them.

## 6. Memory, rivalries, emotions, conversations, rotation and existing features

- Individual memory, rivalries and emotions: unit tests cover memory rings, hostility thresholds, RivalMemory, nemesis, `RIVAL_KILL`, emotion transitions/chance/category bias and reset semantics; stability runtime logged `FunnyBot memory: memory_updates=60 rivalries=16 rival_kills=17 emotion_shifts=96`, `PRIMARY_EVENT=RIVAL_KILL` x55, per-bot `emotion/nemesis/rivalries/memory_events` and 55 rival kills; detailed `MEMORY BOT=`/`EMOTION BOT=` lines require debug 2 and were verified in the focused debug-2 runs (`reason=voice_medic/voice_ammo`, hostile rivalries, emotion shifts).
- Conversations: **400** interactive scripts (100 per language; general + Medic/Ammo/Artillery/Death/Objective contexts); stability runtime context counts: {"GENERAL": 61, "MEDIC": 12, "AMMO": 0, "ARTILLERY": 3, "DEATH": 11, "OBJECTIVE": 0}; supplemental controlled context runs (local staging helper only) produced **OBJECTIVE** (`CONTEXT_TYPE=OBJECTIVE`, `EN_M131`/`EN_M132` and `EN_S143` 2-line exchanges with 700 ms delay) and **AMMO** (`EVENT=AMMO_REQUEST CONTEXT=voice_ammo` -> `CONTEXT_TYPE=AMMO`, `EN_S085` "Ammo crate, my old friend, come to me..." etc.) PASS; conversation starts=26, completed=22; same language/tier per conversation; alternate speakers; `CONVERSATION=START/END` logs verified.
- Rotation/anti-spam: shuffle-bag rotation with global history and cross-map persistence brought through `SELECTOR_STATE RESTORED` (state restores=2); stability skip counters `FunnyBot skips: disabled=0 chance=73 interval=49 cooldown=29 global_action=22 max_per_minute=3 busy=7 unsafe=18 no_human=3 no_target=0 missing_sound=0 stale=0 sync_pending=3 intermission=0 language=0 playdead=2`; minute cap/global interval/per-bot cooldown logic covered by unit and runtime diagnostics; 2400-message pool with 0-2400 no-repeat clamp.
- Play Dead: stability runtime `PLAYDEAD ... STATUS=ACTIVATED` x10, timeout exits x13; existing gesture/revive/objective/round hooks observed in server logs; unit tests cover gesture timing/revive/recap.
- Status command and debug levels retained; `parazit_funnybot_status` reports version 4.0.5, `messages=2400 obscene=2000 conversations=400`, `sounds_count=122`, bots 12/6/6, memory/rivalry/emotion/voice counters.

## 7. Connection transitions (initial connect, reconnect, map_restart, map changes)

- Initial connect verified with client debug: positive NCS epoch, full NCS sound sync, all 122 handles non-zero.
- Reconnect (client killed and relaunched against the running server): new client PID 9140, humans=1, bots 12/6/6, positive epochs (sample `1297001`), 132 NCS ACKs, command sound events good=2 bad=0, e.g. ` 1483450 [PARAZIT-SOUND-DEBUG] event=GLOBAL_CLIENT_SOUND self=0 target=0 index=21 path="sound/parazitsound/dada.wav" handle=740`; **PASS**.
- Map transitions (fresh radar base, camera/client kept connected, command reactions triggered on each map):

| Transition | Map | Bots / Humans | Sounds | NCS ACKs (reject) | Command sound events | Commands executed | Result |
| --- | --- | --- | --- | --- | --- | --- | --- |
| map_restart | radar | 12/6/6 / humans=1 | 122 | 57 (reject 0) | 3 good / 0 bad | 2 | **PASS** |
| map_change_1_oasis | oasis | 12/6/6 / humans=1 | 122 | 66 (reject 0) | 2 good / 0 bad | 1 | **PASS** |
| map_change_2_radar | radar | 12/6/6 / humans=1 | 122 | 59 (reject 0) | 5 good / 0 bad | 3 | **PASS** |

All transitions show positive NCS epochs, zero rejected blocks, valid non-empty command sound paths with non-zero handles, ET chat/colors and 12 bots 6/6 plus real client.

## 8. 15-minute stability test

**Result: PASS** - duration **911.1s** (~15.19 min), **44** samples every 20 s, start `2026-12-27T08:36:51.3753166-08:00`, end `2026-12-27T08:52:02.513176-08:00`, server PID 8392, client PID 8340.

- **Bots:** exactly 12 (6 Axis / 6 Allies) in every sample; real ET Legacy client connected (`FunnyBot clients: bots=12 axis_bots=6 allied_bots=6 playing_bots=12 alive_bots=11 humans=1`).
- **Forced map changes (minimum 2):** vstr d2 -> oasis at t=306.7s (before radar); vstr d3 -> radar at t=619.1s (before oasis); detected map change events: **2**; round ends: 1, exits: 0, selector state restores: 2.
- **CPU/RAM:** server RSS 67.98–107.08 MB (avg 99.67 MB); server private 238.06–239.33 MB; server CPU 4.219–57.484 CPU-s cumulative; client RSS 157.86–215.23 MB; client private 395.39–397.72 MB; client CPU 940.484 CPU-s cumulative max.
- **Errors/crashes:** new error/crash/overflow/ClientDisconnect-0 lines = **0**; error examples: [].
- **Cumulative whole-run log counts (all maps):** message lines=99, command chats=25, commands executed=25 (19 distinct names), command instructions=50 executed/0 skipped, Gavrila voices=14, conversations started/completed=26/22, Play Dead activated/timeout=10/13, rival kills=55, memory/emotion debug lines=0/0 (debug 1 stability), round ends=1, map starts/ends=3/1, selector restores=2, anti-spam minute-cap/global/cooldown/sync-pending blocks=3/0/0/0; language message counts={'EN': 25, 'RO': 22, 'HU': 30, 'PL': 22}; profanity counts={'CLEAN': 66, 'MILD': 12, 'STRONG': 21}; event codes={'AMMO_REQUEST': 1, 'BOT_TO_BOT_CONVERSATION': 61, 'COMMAND': 25, 'FROM_DOWNTOWN': 2, 'GAVRILA_VOICE': 14, 'HEADSHOT_KILL': 2, 'INTERMISSION': 1, 'INTERMISSION_RECAP': 1, 'KARMA_KILL': 1, 'MAP_END': 1, 'MAP_START': 3, 'MEDIC_REQUEST': 2, 'NORMAL_KILL': 1, 'OBJECTIVE_CAPTURE': 6, 'OBJECTIVE_PICKUP': 1, 'PLAY_DEAD': 1, 'REVENGE_KILL': 8, 'RIVAL_KILL': 6, 'VICTORY': 1}.
- **Final status lines (last map segment):** `FunnyBot actions: messages=32 sounds=11 voice_sounds=5 commands=6 playdeads=1 conversations=9 (last sample at 890.6s)`; `FunnyBot memory: memory_updates=60 rivalries=16 rival_kills=17 emotion_shifts=96`; `FunnyBot events: deaths=54 kills=45 revenge=4 streaks=6 headshots=3 knife=0 serial_victims=4 epic_fails=0 first_bloods=1 revives=6 grenade_panics=0`; `FunnyBot content: language=5/5 profanity=3/3 profanity_chance=50/100 rotation=1 no_repeat=50 messages=2400 obscene=2000 conversations=400 languages=4`.
- **Distribution (last map segment):** `FunnyBot distribution: lang_en=6 lang_ro=3 lang_hu=8 lang_pl=9 prof_clean=18 prof_mild=3 prof_strong=5`.
- **Verification artifacts:** `evidence-405/stability-final-metrics.jsonl`, `stability-final-summary.json`, `stability-final-server-stderr.log`, `stability-final-client-etconsole.log`, `stability-final-status.txt`, screenshots in `stability-final-shots/`.
- Stability client ran with **default `cg_parazitSoundDebug 0`** and produced **0** debug lines, confirming the diagnostic output is disabled by default.

## 9. Material limitations / NOT TESTED

- 21 Gavrila voice-menu referenced WAV paths absent from all 22 audited local archives (all 19 category #3 paths plus `g12`/`12.wav` and `08-2`/`way.wav`; audible for those entries NOT TESTED; text displays; all 57 IDs wired; no assets modified, fabricated or remapped).
- `goldrush-gals.bsp` unavailable locally; stability uses stock `radar` and `oasis` with valid Omni-Bot navigation.
- `BANANA_TRAP` and `GHOST_MODE` source audit: identifiers appear only in `src/game/parazit_funny_messages.h` (`FunnyEvent` enum, `CategoryOf` mapping to `Emote`, `EventName`); no call site exists in `g_parazit.cpp`, no prior branch history implements a mechanic (`git log --all -S` shows only commit `1413c5f`), and neither event occurred in runtime logs. Reserved identifiers only, never triggered; retired `PANZERSCHRECK`/`BAZOOKA` event mapping remains only if legacy MOD identifiers are emitted.
- Local runtime is Windows x86 ET Legacy/Omni-Bot 0.93; Linux/macOS/Android/WASM and sanitizer coverage are provided by the exact-commit GitHub Actions workflows (see CI table).

## 10. Exact-commit CI and publication

CI for the validated final PR head (code `6a1e5aa`, test/workflow cleanup `f50bff4`, followed by the final documentation/audit commit): PASS - final PR head: Build Documentation, Quick Build (Linux 64-bit only, push + pull_request), Quick Build (Mixed Platforms) and Build Multi-Platform all completed success (Windows x86/x64, Linux x86/x64/i386/ARM64/musl, macOS Intel/Apple Silicon universal, Android arm64/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks, release package assembly, sanitizer preflight). Tag `v4.0.5` points to the validated commit integrated into `main`; the Build and Release workflow publishes only after preflight, multi-platform build, documentation, Wiki sync, publish and download/checksum verification. Publication status, assets and checksums are recorded in `STATUS_4.0.5.md` and the GitHub release https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.5.

## 11. Evidence file index (local temp evidence directory)

`evidence-405/` contains: `stability-final-*`, `transition-results.json`, `reconnect-results.json`, `all122-sweep-results.json`, `loopback-all122-analysis.json`, `sound-audit.json`, `loopback-human-prind-analysis.json`, `loopback-bot-cand-prind-analysis.json`, `bot-command-audio-evidence.json`, `commands-db-verify.txt`, `new-features-results.json`, plus raw loopback captures and screenshots. Temporary test files (`funny_test.lua`, temporary `commands.db`, test PK3) are staging-only and never part of the official release.
