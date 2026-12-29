# PARAZIT-Mod 4.1.0 — Advanced Human-Like AI

**Development candidate, not a published release.** The active branch is
`parazit-4.1.0-development`, based on immutable v4.0.5; version metadata is
now 4.1.0 with `releaseChannel = experimental` (unreleased). The optional Game Assistant, loopback Ollama fallback, generated
knowledge catalog and 20 independently switchable deterministic human-like
AI systems are implemented and tested; unrestricted model chat remains
intentionally disabled. Published Stable remains 4.0.5 until the release
gates in `RELEASE_CHECKLIST.md` are evidenced. Do not deploy the work on the
live production server without the separate administrator step.

- [Current development checkpoint](docs/development/4.1.0-status.md)
- [Complete 20-feature roadmap](docs/development/4.1.0-roadmap.md)
- [Baseline audit](docs/development/4.1.0-audit.md)
- [Install and test runtime](docs/AI_RUNTIME.md)
- [Actual Debian 13 benchmark](docs/development/4.1.0-benchmark.md)
- [Windows validation (2026-12-27)](docs/development/4.1.0-windows-validation.md)
- [Approved assistant HUD design](docs/development/4.1.0-assistant-hud.md)
- [Test results and release gates](TEST_REPORT_4.1.0.md)

Resume from the newest local commit, not the earlier 4.0.5 base. No production
server modifications; external media and official tags remain unchanged.

## Windows validation checkpoint (2026-12-27)

Tested host: Windows 10 Pro 22H2 x64, Intel Core i7-2700K (4C/8T, AVX only,
no AVX2/FMA/F16C/BMI2), 13.96 GB RAM, no Visual Studio 2022 (Visual Studio
2026 18.13.2, MSVC 14.52 x86/x64 installed), official CMake 4.5.2 added.

- **PASS** — llama.cpp b6000 commit `4762ad73...` and Qwen2.5-1.5B Q4_K_M
  (1,117,320,736 bytes, SHA-256 `6a1a2eb6...e9407e`) build/check/start on
  Windows; only loopback `127.0.0.1:8089`; CPU-only AVX profile; runtime
  memory ~1.05 GiB working set / ~433 MiB private.
- **PASS** — real model 8/8 free-generation and 6/6 constrained-selection
  requests for 1, 2 and 4 threads; 10-minute combined stability run: 600.7 s,
  30 samples, server + client + model alive, 0 log errors, 2 map changes,
  60/60 AI requests OK, 30/30 selections correct.
- **PASS** — Windows native WinHTTP probe (x86/x64 real model `Medic needed.`),
  queue/overflow/timeout/cancel/identity/fallback tests, CTest 37/37 on x86 and
  37/37 on x64, six module DLLs built and audited (`dllEntry`, `vmMain`).
- **PASS** — isolated ET 2.60b server with the built 4.1.0 x86 qagame and 12
  Omni-Bot bots (6/6) + real ET 2.60b client: 91 multilingual Funny Bot
  messages, 18 commands (18 sound + 18 chat), 15 Gavrila voice triggers (#1=6,
  #2=5, #3=4), 29 conversations, 7 Play Dead activations, 23 revives, 14
  objective-capture messages, media/commands.db static coverage 127/127.
- **FAIL (quality gate)** — unrestricted free-chat language quality on Windows:
  English correct, Romanian/Hungarian wrong or ungrammatical, Polish only
  partial; game/config answers hallucinated classes, items, CVARs and commands
  (`Engineer` revive, `saveconfig`, `medic target1`, boolean
  `g_parazitFunnyBots`, zombie `g_playDead`). Multilingual scenario-to-ID
  selection was only 8/12; canonical English scenarios were 6/6.
- **REMEDIATED on Windows** — runtime build generator detection (VS 2022/2026),
  ASCII-escaped benchmark JSON for legacy console code pages, `--threads`
  1-8 measurement range (default remains 2). Details in
  [Windows validation](docs/development/4.1.0-windows-validation.md).
- **NOT TESTED / BLOCKED** — physical i7-3770 Debian server performance;
  real audio/visual listening check for the 4.1.0 run (server-log evidence
  only; 4.0.5 WASAPI evidence remains historical); ET Legacy 2.86.2 start-up
  on this host exited code 11 and ET 2.60b was used instead; game AI
  integration and the 20 features were not implemented yet at this baseline
  checkpoint (implemented in the extension recorded below).

No release is approved by this checkpoint.


## 4.1.0 implementation status (development candidate, unreleased)

- **Implemented and tested:** Game Assistant private routes and HUD gating;
  generated source-verified knowledge catalog (>1,100 entries; CVAR
  registrations, shipped config, binds, commands sample, map scripts,
  README/CHANGELOG/docs/Wiki validation, version); optional loopback Ollama
  fallback with timeout/retry/cache/fail-closed; 20 independently switchable
  human-like AI extensions; new server CVARs, generated configs/docs/tests.
- **Final 15-minute candidate run:** 904.4 s ET 2.60b isolated server + real
  client + 12 bots (6/6), built x86 modules, 0 fatal/error lines, two real map
  transitions (`radar -> oasis` natural, `oasis -> radar` forced manually
  after one harness RCON map command was dropped). 41/45 strict steady-state
  samples; 4 transient map-load/intermission parser samples with server and
  client alive. Server WS 103.6-112.0 MB (private 156.8-161.7 MB), client WS
  226.0-251.3 MB, primary llama.cpp 1.10-1.11 GB.
- **AIHuman/assistant evidence:** initial/final `AIHuman enabled=20/20`
  (mask 1048575); 80 AIHUMAN lines across 8 emitting systems; 12 profiles with
  bounded evolution/adaptation and challenge/story progress. Toggle probe
  6/20 -> 20/20 with 0 -> 6 lines in 12 s; `parazit_ai_reset` cleared counts.
  Primary llama.cpp class selection answered Medic, then Engineer after
  stop/restart on radar; HUD screenshots verified ONLINE and HELP card states
  at 800x600. Warm repeated Ollama `qwen3.5:4b` probe returned B in
  0.85-1.38 s; a fresh 4B prompt exceeded 15 s and failed closed to the
  deterministic unknown answer, keeping the server healthy.
- **Build/tests:** CTest 39/39 x86 and 39/39 x64; configuration/CVAR/knowledge
  generators current; Sphinx `-n -W --keep-going` PASS; all Windows-runnable
  Python suites PASS (POSIX-only crash supervisor N/A).
- **CI/package:** GitHub Actions at `6ff617b`: 25/25 PR #32 checks PASS
  (Multi-Platform `52191671969` incl. Create Release Package, Quick runs
  `52191671691`/`52191671716`/`52191664538`, Docs `52191671830`); downloaded
  CI release package artifact 221,924,822 bytes with 20/20 `SHA256SUMS.txt`
  entries verified locally. Docs-only follow-up repeats CI.
- **Not verified / release blockers:** audible audio and full 16:9/ultrawide
  visual review; approved distressed wordmark texture (tricolor text fallback
  shipped); physical i7-3770 / Debian 13 game-runtime staging; ET Legacy
  2.86.2 startup exit code 11 on this host (ET 2.60b used).
- **Version/publication:** `project/info.db` = 4.1.0 / `releaseChannel =
  experimental`; CHANGELOG `4.1.0 (Development; unreleased)`. No 4.1.0 tag,
  Stable release or main merge was created because mandatory gates remain
  open. 4.0.5 Stable remains the published baseline. See
  `RELEASE_CHECKLIST.md`, `IMPLEMENTATION_CHECKLIST.md`, `TEST_REPORT.md`,
  `BUILD_REPORT.md`, `docs/AI_ASSISTANT.md`, `docs/AI_OLLAMA.md`,
  `docs/HUMAN_AI.md` and `docs/development/4.1.0-windows-validation.md`.
