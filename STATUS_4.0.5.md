# PARAZIT-Mod 4.0.5 – Advanced Multilingual Funny Bot AI

**Status:** IN PROGRESS – final validation gates pending (60-minute stability run, exact-commit multi-platform CI and Stable publication). Last local update: 2026-12-27.

- Repository branch: `parazit-4.0.5-development`
- Target release: **4.0.5 Stable**, tag `v4.0.5`, `project/info.db`: `versionPoint = 5`, `releaseChannel = stable`
- Author/committer: `gavrila`
- Preserved baselines: 3.2.6 Stable, 4.0.0 Stable, 4.0.4 Experimental assets/releases; production server untouched
- Live development issue: https://github.com/gavrila/PARAZIT-Mod/issues/30
- Canonical feature/configuration guide: [docs/FUNNY_BOT.md](docs/FUNNY_BOT.md)
- Detailed checkpoint: [docs/development/4.0.5-status.md](docs/development/4.0.5-status.md)
- Test evidence: [TEST_REPORT_4.0.5.md](TEST_REPORT_4.0.5.md)

## Delivered scope

| Area | State |
| --- | --- |
| 800 distinct messages EN/RO/HU/PL (100 clean + 50 mild + 50 strong each), ASCII-safe, 40 conversations, 119 colored names | Implemented; unit tests PASS |
| 16 personalities, shuffle-bag rotation/history, cross-map state persistence | Implemented; unit + local runtime PASS |
| 25 Funny Bot CVARs, template opt-in `g_parazitFunnyBots 63`, generated docs/configs/history | Implemented; generators + configuration/docs tests PASS |
| All live event hooks, voice requests, objectives, Map End, Karma, Play Dead, conversations | Implemented; local runtime PASS for observed/controlled triggers |
| Safe `commands.db` `!dada` and all 122 public commands, ordered multi-instruction execution, ET colors/all shortcuts, per-instruction diagnostics, automatic bot-kill-bot full command execution, Gavrila Sounds #1/#2/#3 (57 voice IDs), external media packages unchanged | Implemented; runtime real-player `!roll`/`!dada`, bot `!dada`, bot-kill-human `!bere`, automatic bot-kill-bot `!rahat` HUD display, 4-instruction all-shortcut command, atomic anti-spam block and Gavrila #1/#2/#3 voice sends PASS; missing external audio paths documented |
| Anti-spam, status command, debug levels, eight examples, wiki source mapping | Implemented; local runtime diagnostics PASS |
| Local 60-minute 12-bot stability with real client and 2+ map changes/intermissions | IN PROGRESS |
| Exact-commit Linux/Windows/macOS/Android/WASM CI and Stable publication | Pending commit/push/CI/release workflow |

## Known limitations (not silent failures)

- `BANANA_TRAP` and `GHOST_MODE` are reserved message categories only: no active gameplay mechanic exists in this source, so they are never triggered.
- `PANZERSCHRECK_KILL` / `BAZOOKA_KILL` event mappings remain for legacy MOD identifiers only; those weapons are retired in current gameplay.
- `goldrush-gals.bsp` was not available locally (Omni-Bot 0.93 nav/goal files exist); isolated stability uses stock `radar`/`oasis` with valid Omni-Bot navigation.
- Client audio output was not instrumented; server send path, client log/PK3 and media package checksums were verified; actual audible playback is **NOT TESTED**.
- Full formal multi-platform runtime gameplay is not available locally; CI validates builds/load/sanitizers, local runtime is Windows x86 ET Legacy/Omni-Bot 0.93 staging only.

Release publication is permitted only after the stability report, unit/API checks, exact-commit platform builds, documentation, package checks and SHA-256 verification all pass.
