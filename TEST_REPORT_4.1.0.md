# PARAZIT-Mod 4.1.0 test report — development only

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
