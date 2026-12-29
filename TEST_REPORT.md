# PARAZIT-Mod test report (current)

Last updated: 2026-12-27. This is the persistent summary; detailed records are
in `TEST_REPORT_4.1.0.md`, `docs/development/4.1.0-windows-validation.md` and
`docs/development/4.1.0-benchmark.md`.

## Current 4.1.0 candidate (unreleased) results

- **Windows MSVC x86 and x64 Release builds:** `qagame`, `cgame`, `ui` build
  PASS; exports/imports/DLL load audited.
- **CTest:** 39/39 PASS on x86 and 39/39 PASS on x64, including assistant
  rules/cache, generated knowledge, source-grounding test, human-like AI,
  async queue, WinHTTP/Ollama mock, runtime mock and existing Funny Bot/NCS/
  PRZAC/gameplay suites.
- **Final 15-minute ET 2.60b runtime:** 904.4 s, built x86 modules, 12
  Omni-Bot bots (6 Axis / 6 Allies), real ET 2.60b client, primary llama.cpp;
  41/45 strict steady-state samples (4 transient map-load/intermission parser
  samples, server/client alive); 0 fatal/error lines; two real map transitions
  (`radar -> oasis` natural, `oasis -> radar` forced manually after one test
  harness RCON map command was dropped). Resources: server WS 103.6-112.0 MB
  (private 156.8-161.7 MB), client WS 226.0-251.3 MB, llama WS 1.10-1.11 GB.
- **20 human-like systems:** runtime `AIHuman mask=1048575 enabled=20/20` at
  start/end; 80 AIHUMAN lines observed across 8 emitting systems; 12 profiles
  with bounded evolution/adaptation and challenge/story progress. Toggle probe
  reduced enabled systems to 6/20 (0 lines over 12 s), restored 20/20 (6 lines
  over 12 s); `parazit_ai_reset` cleared counters and preserved the mask.
- **Assistant/Ollama:** primary llama.cpp class selection answered Medic and,
  after stop/restart, Engineer on radar; HUD card screenshots verified ONLINE
  and HELP states at 800x600. Warm repeated Ollama `qwen3.5:4b` probe returned
  `B` in 0.85-1.38 s and all offline mock cases pass; a fresh 4B prompt
  exceeded the 15 s deadline and failed closed to the deterministic unknown
  answer, keeping the server healthy.
- **Python suites:** all Windows-runnable suites PASS (combat media, config
  release, debriefing, hotpath, omnibot stability, AI knowledge source/runtime,
  funny docs/regression, production fixes, player profile menu, roadmap,
  stability audit, UI redesign, visual docs); POSIX-only
  `crash_supervisor_test.py` is N/A on Windows.
- **Docs/generators:** configuration/CVAR/knowledge generator `--check` PASS;
  Sphinx `-n -W --keep-going` PASS after final documentation updates.
- **CI:** exact-candidate GitHub Actions at `6ff617b` passed **25/25** PR #32
  checks (Multi-Platform run `52191671969` including Create Release Package,
  Quick runs `52191671691`/`52191671716`/`52191664538`, Docs run
  `52191671830`). The CI `parazit-multiplatform-release` artifact
  (221,924,822-byte zip) was downloaded and all **20/20** `SHA256SUMS.txt`
  entries matched locally. A docs-only follow-up commit repeats CI before any
  further promotion.

## Open release blockers (not PASS)

- Audible audio playback and full 16:9/ultrawide real-client visual review.
- Approved distressed PARAZIT AI wordmark texture (tricolor text fallback is
  shipped).
- Physical i7-3770 / Debian 13 game-runtime staging (only Debian Xeon executor
  standalone inference baseline exists).
- ET Legacy 2.86.2 starts with exit code 11 on the validation host; ET 2.60b
  was used for runtime tests.
- Release package/checksum/tag/GitHub Release not produced because mandatory
  gates are incomplete. `project/info.db` is `4.1.0` / `experimental` and
  CHANGELOG is `4.1.0 (Development; unreleased)`.
