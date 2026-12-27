# PARAZIT-Mod 4.1.0 — Advanced Human-Like AI

**Development checkpoint, not a release.** The active branch is
`parazit-4.1.0-development`, based on immutable v4.0.5. Mod version metadata
remains 4.0.5 until the opt-in game integration is ready for an experimental
candidate. Do not deploy the work on a live server. **Model chat is not
connected to gameplay, commands or CVARs; the game still runs only the
existing deterministic 4.0.5 Funny Bot systems.**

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
  integration and 20 features are not implemented.

No release is approved by this checkpoint.
