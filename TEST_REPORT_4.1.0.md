# PARAZIT-Mod 4.1.0 test report — development only

> **Current state:** The top sections are the historical Debian/Codex baseline
> (`1c50f67`, 37 CTest cases). The current implementation extension validation
> (39 CTest cases on x86/x64, Windows ET 2.60b assistant/AIHuman/Ollama runtime)
> is recorded at the end of this file and in `TEST_REPORT.md`.

## Executed on Debian 13 x86-64 (Codex checkpoint `1c50f67`)

- PASS: verified llama.cpp source pin and Qwen GGUF hash/size.
- PASS: real llama-server CPU-only build and health check; eight real
  multilingual HTTP completions, plus four prompt retry completions.
- PARTIAL: multilingual language quality, notably Romanian, remains
  unacceptable for unrestricted public chat. See
  [benchmark](docs/development/4.1.0-benchmark.md).
- PASS: Python runtime mock suite (5 tests), configuration release suite
  (5 tests), all three config/reference generators.
- PASS: existing 4.0.5 Funny Bot rules, message database, NCS/XCS transport,
  Funny Bot documentation (4 tests) and regression script (6 tests).
- PASS: native asynchronous queue, bounded and prioritized requests, deadline,
  stop/cancel, UTF-8 to ASCII guarded display, and delivery identity checks.
- PASS: native queue ASan + UBSan with leak detection disabled. LeakSanitizer
  itself cannot run in this ptrace-based executor; full leak validation is
  pending CI, not a PASS.
- PASS: deterministic multilingual help catalog and source-key coverage (21
  entries, 84 fixed answers).
- PASS: native libcurl mock cases, real GGUF completion and offline failure.
- PASS: full Debian 13 Linux x64 qagame Release build (5.4 MiB ELF shared
  object), ldd -r found no missing or undefined symbols. Android/WASM guarded
  transport stubs compile locally with -fno-exceptions; these are not actual
  platform builds.
- PASS: constrained reply-ID proof of concept, 6/6 correct, median 1.1135 s.
  This does not establish free-chat quality.

## Executed on Windows 10 Pro x64 (i7-2700K) — 2026-12-27

Full host, commands, metrics and fault evidence:
[docs/development/4.1.0-windows-validation.md](docs/development/4.1.0-windows-validation.md).
The tested worktree was synced to `1c50f67` first (fast-forward from
`650eb1b`, no local changes lost); runtime remediations are committed on
`parazit-4.1.0-development`.

- PASS: official CMake 4.5.2 installed (was missing); VS 2026 Community /
  MSVC 14.52 x64+x86 and Windows SDK 10.0.26100.0 detected; AVX-only CPU
  verified (i7-2700K: AVX=1, AVX2/FMA/F16C/BMI2/AVX512=0).
- PASS: llama.cpp b6000 (`4762ad73...`) Release build with AVX-only profile;
  model exact size 1,117,320,736 bytes and SHA-256
  `6a1a2eb6...e9407e`; server only on `127.0.0.1:8089`.
- REMEDIATED/PASS: runtime build now auto-detects VS 17/18 generator;
  benchmark JSON is ASCII-escaped for legacy Windows consoles; `--threads`
  accepts 1-8 (default 2). New generator test added (runtime suite 6/6).
- PASS: real model 1/2/4-thread benchmarks, 8/8 free completions each
  (warm, `--timeout 60`; default 15 s timed out once on cold/contended host,
  warm default later passed 8/8 in 40.55 s); 6/6 English selections each.
  **Quality FAIL/PARTIAL**: EN correct, RO/HU wrong, PL partial; free-chat
  game/config answers invented classes, items, commands and CVAR values.
  21-prompt Q&A plus 11-prompt supplement recorded; dictionary/selection safe,
  unconstrained chat not safe.
- PASS: deterministic knowledge tests extended for 4-language unknown fallback
  and every curated entry; source test 1/1.
- PASS: native WinHTTP loopback transport mock and real model (`Medic needed.`
  x64 4.276 s, x86 pass); offline fails closed; timeout/cancellation/queue
  overflow/invalid response/unsafe output/identity checks PASS in CTest.
- PASS: kill model during request -> client abort 1.602 s; timeout 1 s ->
  fail closed then recovery OK; server unavailable -> status/benchmark/probe
  exit 1; restart 6.3-8.5 s while ET stayed alive.
- PASS: x86 and x64 scripts build `qagame`, `cgame`, `ui` DLLs; expected
  `dllEntry`/`vmMain` exports, machine types and system-only imports; no
  libcurl dependency; `windows_module_load` PASS.
- PASS: CTest x86 **37/37**, CTest x64 **37/37**; 15 Windows-runnable Python
  test files PASS. POSIX-only `crash_supervisor_test.py` is SKIPPED/N/A on
  Windows (`pass_fds`).
- PASS: isolated ET 2.60b `etded.exe` server with built 4.1.0 x86 qagame,
  exactly 12 Omni-Bot 0.93 bots (6/6) and a real ET 2.60b client on
  `127.0.0.1:27961`; **600.7 s / 30 samples**, server+client+llama alive,
  0 log errors, 2 forced map changes (`radar -> oasis -> radar`), combined
  ~1.38 GiB RSS and avg 1.86 of 8 logical CPUs under AI load. Server log:
  91 multilingual Funny Bot messages (EN 24/RO 22/HU 19/PL 26), 29
  conversations (26 completed), 18 commands with 18 sound + 18 chat
  instructions, 15 Gavrila voices (#1=6/#2=5/#3=4), 7 Play Dead activations,
  180 deaths, 23 revives, 14 objective-capture messages; 127/127 commands.db
  sound refs and 17/17 used sounds exist in unchanged external media.
- NOT VERIFIED / LIMITATIONS: no audible/visual listening check in this run
  (log evidence only; 4.0.5 WASAPI/screenshot evidence remains historical);
  no direct human medic/ammo voice-menu request in the 10-minute window;
  ET Legacy 2.86.2 failed with exit code 11 during startup on this host and
  was replaced by native ET 2.60b; physical i7-3770 Debian server not accessed;
  free-chat model quality fails; game AI integration and 20 features remain
  unimplemented; no release published.

## Required remaining gates

- Game lifecycle and CVAR/command integration, deterministic in-game
  fallback/quotas/cache, command routes and key-bind menu entries.
- All 20 feature extensions wired to Omni-Bot/Funny systems and independently
  configurable; regenerate public config templates/generated references when
  CVARs are added.
- Physical i7-3770 Debian server performance/load measurement and constrained
  language quality improvement (or permanent deterministic-only design).
- Real-client audio/visual verification of the final candidate, 12-bot 6/6
  with real client and at least 15 minutes/two map changes per roadmap,
  reconnect/fallback/regressions, platform CI and release packaging.
- Maintainer approval for a 4.1.0 release.

No release is approved by this report. Prior 4.0.5 evidence remains historical
and is not represented as a new 4.1.0 runtime PASS.


## 4.1.0 implementation extension validation (2026-12-27)

Executed on the Windows validation host and in the current worktree; detailed
logs/metrics remain local or in `docs/development/4.1.0-windows-validation.md`.

- PASS: MSVC x86/x64 Release builds of `qagame`, `cgame`, `ui`; CTest
  **39/39 on x86 and 39/39 on x64**, including `parazit_ai_assistant_rules`,
  `parazit_ai_human`, `parazit_ai_knowledge`, `parazit_ai_knowledge_source`,
  `parazit_ai_http_mock` (WinHTTP + Ollama `/api/generate`), `parazit_ai_queue`
  and `parazit_ai_runtime_mock`.
- PASS: generated knowledge catalog current (`generate_ai_knowledge.py --check`
  equivalent), >1,100 entries 4 languages, public keys checked against docs/bind
  templates/commands sample/map scripts, no sensitive names/unsafe bytes.
- PASS: live Ollama `qwen3.5:4b` `/api/generate` constrained probe returned an
  accepted letter in 0.85 s warm; closed port 65530 failed closed in 2.05 s;
  mock tests cover valid, newline, multi-char/unsafe, `done:false`, 503 and
  timeout; cold 4B load ~30 s exceeds the 15 s socket cap (documented limit).
- PASS: ET 2.60b isolated runtime with built x86 qagame and real client:
  `FunnyBot version=4.1.0`, `AIHuman version=4.1.0 mask=1048575 enabled=20/20`,
  profiles/challenges/tactical commander/commentator/reaction/personality
  evolution lines observed; assistant route answers logged for `!aihelp`,
  `!aicvar cg_fov`, `!aibind playdead`, `!aiconfig backup`, `!aimap radar`,
  `!aifunny beer`, `!ai version`, Romanian role question, `!ask ro
  cg_drawFPS`, HUD guide and deterministic unknown fallback; no server errors.
- PASS: configuration generators + 5 release configuration tests; extended
  `parazit_funny_docs_test` 4/4 and `visual_docs_test` 6/6; Sphinx `-n -W
  --keep-going` PASS.
- PENDING/NOT TESTED: final 15-minute candidate stability, exact-candidate CI,
  full audio/visual review, distressed wordmark texture, physical i7-3770
  Debian staging. Not represented as PASS.


## Final candidate 15-minute validation (2026-12-27)

- **PASS (runtime stability):** 904.4 s Windows ET 2.60b isolated server +
  real ET 2.60b client + 12 Omni-Bot bots (6 Axis / 6 Allies) with the built
  x86 4.1.0 modules and llama.cpp primary. 41/45 samples met the strict
  steady-state predicate; the 4 remaining samples were two map-load
  transitions and two intermission status text-parse anomalies (server/client
  alive, 6/6 bots + human visible on scoreboard). 0 fatal/error lines; server
  alive at end; two real map transitions observed (`radar -> oasis` natural,
  `oasis -> radar` forced manually after the test harness's UDP RCON `map`
  command was dropped).
- **PASS (resources):** server working set 103.6-112.0 MB (private
  156.8-161.7 MB), client 226.0-251.3 MB, primary llama.cpp 1.10-1.11 GB;
  no crash, hang, or unbounded growth.
- **PASS (AIHuman):** `mask=1048575 enabled=20/20` at start/end; 80 AIHUMAN
  log lines across tactical_commander (18), human_reactions (22), commentator
  (17), challenges (11), natural_conversation (7), intermission_show (2),
  match_story (2), arguments_drama (1); 12 bot profiles with bounded evolution
  and challenge/story progress. Runtime toggle probe reduced the mask to
  `enabled=6/20` with 0 AIHUMAN lines over 12 s, restored `enabled=20/20` with
  6 lines over 12 s; `parazit_ai_reset` cleared profile counters and preserved
  `mask=1048575`.
- **PASS (assistant primary/recovery):** `!ai ce clasa sa aleg?` answered
  Medic through primary llama.cpp; after llama.cpp stop/restart,
  `!ai ce clasa imi recomanzi?` and `!ai melyik osztaly nekem valo?` answered
  Engineer on `radar`. Client HUD screenshots verified `ONLINE` and `HELP`
  card states and no overlap at 800x600.
- **FAIL CLOSED (Ollama fresh prompt):** while primary was stopped, the fresh
  Romanian class question on warm Ollama `qwen3.5:4b` exceeded the 15 s
  deadline (fresh prompt reprocessing ~30 s) and returned the deterministic
  unknown answer; no crash/block. Repeated-warm direct probe returned `B` in
  0.85-1.38 s; mock HTTP scenarios all pass.
- **NOT TESTED / BLOCKERS:** audible sound playback, 16:9/ultrawide visual
  review, approved distressed wordmark texture, physical i7-3770/Debian 13
  game-runtime staging. Release package/checksum/tag/GitHub Release not
  produced; `project/info.db` remains `releaseChannel = experimental` and
  CHANGELOG is `4.1.0 (Development; unreleased)`. Stable publication is
  withheld until these gates are completed.


## Exact-candidate CI at `6ff617b` (2026-12-27)

- GitHub Actions PR #32 checks: **25/25 PASS**. Multi-Platform run
  `52191671969` (success; includes Create Release Package), Quick Builds
  `52191671691` / `52191671716` / `52191664538` (success), Build Documentation
  `52191671830` (success).
- Downloaded CI artifact `parazit-multiplatform-release` (221,924,822-byte
  zip) and verified **20/20** entries in `SHA256SUMS.txt` locally; all
  match, including `parazit-4.1.0.pk3`, Full, platform zips and Server-Configs.
- No GitHub Release, tag or main merge was produced; Stable publication
  remains withheld on the documented open gates.
