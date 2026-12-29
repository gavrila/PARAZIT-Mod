# PARAZIT-Mod 4.1.0 release checklist

Status: **NOT PUBLISHED — 4.1.0 remains `4.1.0 (Development; unreleased)` with
`releaseChannel = experimental`.** Local implementation and validation gates
below passed; mandatory release gates remain open. Never publish an incomplete
build. 4.0.5 Stable remains the published baseline.

## Implementation

- [x] AI runtime and assistant routes integrated (`docs/AI_ASSISTANT.md`)
- [x] Optional Ollama fallback integrated and tested offline/live fail-closed
- [x] 20 independently configurable human-like AI systems integrated
- [x] Assistant HUD state/checkbox/private input (tricolor text fallback title)
- [ ] Approved distressed wordmark texture packaged (optional visual gate)

## Build and automated tests

- [x] Windows x86 and x64 qagame/cgame/ui Release builds
- [x] CTest 39/39 x86 and 39/39 x64
- [x] Windows-runnable Python suites (POSIX-only crash supervisor N/A)
- [x] Sphinx documentation build with warnings as errors
- [x] Configuration generators and release configuration tests
- [x] GitHub Actions exact-candidate matrix all green at `6ff617b`: 25/25
      PR #32 checks PASS (runs `52191671969` Multi-Platform + package,
      `52191671691`/`52191671716`/`52191664538` Quick/Docs); docs-only follow-up
      commit repeats the checks
- [x] CI release package artifact `parazit-multiplatform-release` (run
      `52191671969`, 221,924,822 bytes) downloaded and verified locally:
      20/20 `SHA256SUMS.txt` entries match (including `parazit-4.1.0.pk3`, Full,
      Windows/Linux/macOS/Android/WASM and Server-Configs zips);
      install-from-package smoke not performed; no GitHub Release published

## Runtime validation

- [x] Real llama.cpp/Qwen model health/benchmark/selection/fault probes
- [x] Ollama live repeated-warm probe; fresh 4B prompt and offline/closed-port
      fail closed safely; in-game fallback fail-closed observed
- [x] Final candidate 15-minute run in isolated ET 2.60b with built x86
      qagame, 12 Omni-Bot (6/6), real client: 904.4 s, 45 samples, 41 strict
      steady-state, 0 fatal/error lines, two real map transitions
      (`radar -> oasis` natural, `oasis -> radar` forced manually after one
      harness UDP RCON map command was dropped), assistant primary/recovery
      answers, AIHuman 20/20, toggle 6/20 -> 20/20 and reset, HUD screenshots
- [x] CPU/RAM stability check during the run: server WS 103.6-112.0 MB
      (private 156.8-161.7 MB), client 226.0-251.3 MB, llama 1.10-1.11 GB;
      no crash or unbounded growth
- [ ] Full real-client audio/visual review (audible audio and 16:9/ultrawide
      aspect-ratio review not performed; 800x600 screenshots only)
- [ ] Physical i7-3770 / Debian 13 game-runtime staging measurement (only
      Debian Xeon executor standalone inference baseline exists)
- [ ] ET Legacy 2.86.2 runtime on this host (startup exit code 11; ET 2.60b
      used instead)

## Git and publication

- [x] Authorized identity `gavrila` for commits
- [x] Version metadata 4.1.0 and docs/changelog refreshed; channel kept
      `experimental` / `(Development; unreleased)` because gates remain open
- [x] Commit, push and verify remote branch sync (`4a2c4da`, `49a2c92`, `6ff617b`
      on `parazit-4.1.0-development`, PR #32)
- [x] Exact-candidate CI verified after push (6ff617b, 25/25 checks PASS; CI
      package artifact 20/20 checksums verified locally)
- [ ] Merge to main, tag `v4.1.0` and publish via authorized release workflow
      only after every mandatory gate above has real evidence
- [ ] Stable publication remains WITHHELD (`releaseChannel = experimental`,
      CHANGELOG `4.1.0 (Development; unreleased)`)
- [ ] Verify published release assets and download links
- [x] No force-push; no production server, main, 4.0.5 tag or 3.2.6 baseline
      modifications made by this candidate work

## Exact blockers to Stable publication

1. Audible audio and complete 16:9/ultrawide visual review of the 4.1.0
   candidate were not performed (only 800x600 screenshots/log-side evidence).
2. Approved distressed PARAZIT AI wordmark texture is not packaged; the
   tricolor text fallback is shipped.
3. Physical i7-3770 / Debian 13 game-runtime staging and server frame-time
   comparison (AI off/on) are unavailable on this Windows validation host; the
   Debian benchmark is on a Xeon executor and is not a substitute.
4. ET Legacy 2.86.2 start-up exited code 11 on the validation host; runtime
   regression used native ET 2.60b.

Promotion path: close the four gates above, flip `project/info.db` to
`releaseChannel = stable` and CHANGELOG to `4.1.0 (Stable)`, update tests,
merge via PR #32 to `main`, push tag `v4.1.0`, run the authorized Build and
Release workflow on the tag, then verify assets/checksums.
