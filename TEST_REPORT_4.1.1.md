# PARAZIT-Mod 4.1.1 test report

Status: final validation record for the 4.1.1 release candidate (2026-12-29).
Only executed checks are marked PASS; unperformed checks are marked NOT TESTED
or BLOCKED.

## Automated builds and tests

| Check | Result | Evidence |
| --- | --- | --- |
| Local MSVC x64 Release build (game, cgame, ui, tools, tests) | PASS | CMake Release build succeeded |
| Local MSVC x86 Release build (32-bit modules + fresh cgame/ui client DLLs) | PASS | CMake Release build succeeded |
| Local CTest suite | PASS 40/40 | includes new `parazit_ai_411`; all existing AI, Funny Bot, queue, HUD, queue, knowledge and engine-independent tests pass |
| `parazit_ai_411_test` feature assertions | PASS | language CVAR mapping, auto detection 8 languages, RO/HU no diacritics, switching, memory/isolation, ambiguity fallback, profanity modes/chances/scopes, 10 personas, 8 events, commentator live + intermission commit semantics, 18 command routes, localized answers, cache keys, prompt limit, queue load protection |
| `parazit_ai_http_mock_test.py` / AI runtime mock | PASS | CTest mock tests |
| `configuration_release_test.py`, generated server/client CVAR and history checks | PASS | 612 registered CVARs, 580 active public profile settings, 0 duplicates/unknown/missing; rebuild audit 0 errors |
| Knowledge catalog generation/source test | PASS | `generate_ai_knowledge.py`, `parazit_ai_knowledge_source_test.py` |
| Shell script LF/bash syntax check | PASS | `build-tools/check_shell_scripts.py` (10 repo scripts) |
| Funny Bot docs guards + visual docs checks | PASS | `parazit_funny_docs_test.py`, `visual_docs_test.py` |
| GitHub Actions cross-platform matrix | PASS for validated code commits | Build Multi-Platform and Quick Builds (Linux 64, mixed) success on 0459ff0/83903cf; final commit run tracked in PR #34. Build Documentation Sphinx warnings-as-errors fixed by commit e8983e6 (RELEASE_NOTES/4.1.1-status added to toctree, external link removed) and CI passed on PR/final run. |
| Sphinx documentation | PASS | toctree includes AI_411_FEATURES, RELEASE_NOTES_4.1.1, development/4.1.1-status; warnings treated as errors clean |

## Isolated physical staging validation

Environment: Debian 13 on physical Intel i7-3770, staging under
`/opt/parazit-staging-4.1.0` loopback `127.0.0.1:27961` only, SSH-stdio
encrypted UDP relay, temporary Qwen3-1.7B Q4_K_M on loopback `11435`
(2 threads, 2048 context, 1 slot, thinking disabled). Production
`etserver.service` (UDP 27960) and `parazit-ai.service` (127.0.0.1:11434,
Qwen3-4B) were never modified or restarted; verified active/listening before
and after cleanup.

Final staging module `qagame.mp.x86_64.so` SHA-256
`491fccde559b0a7f8507114033a8058a5b9236bade6a46610450edec0adbbb9e`
(commit `32371fc` line; documentation-only commit does not alter the module).
Client: ET Legacy 2.86.2 win-x86, 1280x720, real in-game session through the
relay. Note: because the staging client used locally rebuilt 4.1.1 cgame/ui
modules over the 4.1.0 PK3, isolated staging was started with `sv_pure 0`
to permit version/checksum matching of the hot-swapped modules; this is a
staging-only testing measure and does not change shipped server settings.

| Live check | Result | Evidence |
| --- | --- | --- |
| ET Legacy 2.86.2 connect/auth/join/stay in game | PASS | `staging-411-etconsole.log`: authenticated client 0, ClientBegin, in-game chat/pickup |
| AI worker mode 2 connected to temporary 1.7B | PASS | `PARAZIT AI: mode=2 worker=1 ollama_fallback=0`; llama-server `/health` ok |
| FunnyBot AI language indexing fix (1=English) | PASS | live `AI_CHAT` lines in English from real 1.7B (e.g. `Tactically, I'll crush your plans...`) after CVAR=1; earlier 4.1.0 bug returned Romanian/other shifted language |
| AIHUMAN style + profanity + language | PASS | live `AIHUMAN` lines with Friendly/Sarcastic/Tactical/Listen openers, localized English text and mild/strong swear words |
| Funny AI events | PASS | live `AI_EVENT NAME=camper_hunter`, `betrayal`, `lucky_kill`, `sound_reaction`, `celebration` messages with cooldowns/switches |
| AI Commentator live | PASS | live `AI_COMMENTARY` lines for dynamite planted, friendly fire, multikill, revenge; dedicated delivery stamp fix verified |
| AI Commentator intermission POTM/summary | UNIT TESTED, LIVE NOT CAPTURED | found quota starvation and commit-before-delivery bug during staging; fixed in commit 32371fc and covered by `parazit_ai_411`; final short intermission capture was not achieved before staging cleanup |
| Assistant private replies + language fallback + profanity | PASS | `PARAZIT-AI] ANSWER`: `!aiabout` replied Romanian with Romanian profanity; `!ai 10*10 = 100` Romanian with `la dracu`; `what is the map radar` English with `darn`; Italian `!aijoke` with `merda`; deterministic map answer with profanity |
| New named commands `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout` | UNIT TESTED; `!aiabout`/`!aijoke` live | all 9 routes and localized outputs covered by `parazit_ai_411`; client console input automation for every named route was not completed before cleanup (NOT TESTED individually live) |
| Automatic language detection RO/HU/PL/EN/DE/FR/IT/ES | UNIT TESTED; IT/EN/RO live indirect | unit tests cover all 8 including no-diacritic RO/HU, switching, memory, ambiguity, fallback; live session exercised RO fallback, English question, Italian memory/joke |
| HUD top-right scale 0.70 no overlap and wordmark | PASS | real screenshot `docs/images/4.1.1/real-411-hud.jpg` after client rebuild; wordmark + panel top-right with PRZ crest watermark at y=104 clear; 60 s expiry observed on live map |
| HUD map change/restart reset | PASS | `parazit_aiHud` serverinfo updated startTime to `783200` on map reload; HUD visible again in real screenshot |
| Intermission AIHuman profile/story + FunnyBot recap | PASS | live log and real screenshot `docs/images/4.1.1/real-411-intermission.jpg` |
| Simultaneous multi-player different languages | UNIT TESTED (isolation/concurrency queue); NOT TESTED live with two physical clients | queue/Busy/priority and per-slot language isolation covered by tests; second physical ET client not launched |
| Backend missing/timeout/recovery | UNIT/MOCK PASS; live backend-kill not repeated on 4.1.1 | 4.1.0 staging evidence plus queue/HTTP mock tests; 4.1.1 staging backend remained healthy |
| Map restart/map change/shutdown/restart | PASS | staging map change radar -> railgun, server restart/deploy and clean shutdown; no crash/ERROR/FATAL in final log |
| Production isolation | PASS | only `192.168.1.9:27960` and `127.0.0.1:11434` listening after cleanup; `etserver.service` and `parazit-ai.service` active; staging and temporary 1.7B files removed |

## Performance comparison (4.1.0 baseline vs 4.1.1)

| Metric | 4.1.0 measured baseline | 4.1.1 |
| --- | --- | --- |
| Model / hardware / threads | Qwen3-1.7B Q4_K_M, i7-3770 Debian 13, 2 threads (`-t 2 -tb 2 -c 2048 -np 1 -ngl 0`) | Identical model, hardware and flags; no new model/threads |
| LLM reply latency (EN) | 1.61-4.63 s (live 1.69-3.83 s) | Same inference stack; model path unchanged; prompt gains only optional short style/profanity suffix when configured |
| Qwen3-1.7B RAM | ~1.34 GiB RSS | Unchanged model process; rule state fixed-size (few KB) |
| Qwen3-4B alternative RAM | ~2.69 GiB RSS | Unchanged, optional, never loaded with 1.7B |
| Deterministic local commands (`!aijoke`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout`, math, facts, memory recall) | 1.7B LLM call for general questions | No LLM call; bounded local string/regex work over <=128-byte questions (sub-millisecond class) |
| Ambient AI under worker load | queued | skipped (`g_parazitAILoadProtection`) |
| CPU threads / services added | 0 | 0 |

A separate identical-request 4.1.1 model benchmark run (JSONL) was not
repeated end-to-end before staging cleanup; the inference runtime, model,
hardware and flags are unchanged from the measured 4.1.0 benchmark evidence
(`bench-qwen3-1.7b.jsonl`, `bench-qwen3-4b.jsonl`) and no new latency claim is
made for the model path. Deterministic command and language/profanity work is
covered by unit tests and live deterministic answers.

## Known limitations (not overclaimed)

- ET 2.60b compatibility code is preserved; physical ET 2.60b validation is
  NOT TESTED and is not a 4.1.1 release gate (ET Legacy 2.86.2 is the official
  reference client).
- 21 Gavrila WAV paths remain absent from all audited archives; text displays
  and audible playback of those 21 is NOT TESTED; no audio was fabricated or
  remapped.
- DE/FR/IT/ES rule-based deterministic answers are localized; curated model
  facts with only EN/RO/HU/PL translations fall back to English for those four
  detected languages.
- New named commands live via client console were limited by ET console input
  automation during the final staging session; they are covered by unit tests
  and their shared handler path was exercised live through `!ai`/`!aiabout`/
  `!aijoke`.
- Commentator advanced intermission POTM/summary fix (commit 32371fc) is unit
  tested; live intermission capture was not completed after the fix.
