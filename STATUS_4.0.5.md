# PARAZIT-Mod 4.0.5 - Advanced Multilingual Funny Bot AI

**Status:** FINAL - local automated, regression, audio, transition and 15-minute 12-bot stability tests PASS; exact-commit CI result: PASS - final PR head: Build Documentation, Quick Build (Linux 64-bit only, push + pull_request), Quick Build (Mixed Platforms) and Build Multi-Platform all completed success (Windows x86/x64, Linux x86/x64/i386/ARM64/musl, macOS Intel/Apple Silicon universal, Android arm64/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks, release package assembly, sanitizer preflight). Last local update: 2026-12-27.

- Repository branch: `parazit-4.0.5-development` (PR #31); validated code commit `6a1e5aa`, test/workflow cleanup `f50bff4`, final documentation/audit commit
- Target release: **4.0.5 Stable**, tag [`v4.0.5`](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.5), `project/info.db`: `versionPoint = 5`, `releaseChannel = stable`
- Author/committer: `gavrila <5654154+gavrila@users.noreply.github.com>`
- Preserved baselines: 3.2.6 Stable, 4.0.0 Stable, 4.0.4 Experimental assets/releases; production server untouched
- Live development issue: https://github.com/gavrila/PARAZIT-Mod/issues/30
- Canonical feature/configuration guide: [docs/FUNNY_BOT.md](docs/FUNNY_BOT.md)
- Detailed checkpoint: [docs/development/4.0.5-status.md](docs/development/4.0.5-status.md)
- Test evidence: [TEST_REPORT_4.0.5.md](TEST_REPORT_4.0.5.md)

## Delivered scope

| Area | State |
| --- | --- |
| 2400 distinct messages EN/RO/HU/PL (100 clean + 250 mild + 250 strong each; 2000 obscene), ASCII-safe, 400 interactive contextual conversations, 119 colored names | Implemented; unit + runtime PASS |
| 16 personalities, individual memory/rivalries/emotions (`RIVAL_KILL`, `g_parazitFunnyBotMemory`, `g_parazitFunnyBotEmotions`), shuffle-bag rotation/history, cross-map state persistence | Implemented; unit + runtime PASS |
| 27 Funny Bot CVARs (25 previous + memory/emotions), template opt-in `g_parazitFunnyBots 63`, generated docs/configs/history; opt-in client `cg_parazitSoundDebug` default 0 | Implemented; generators + configuration/docs tests PASS |
| All live event hooks, voice requests, objectives, Map End, Karma, Play Dead, contextual conversations | Implemented; local runtime PASS for observed/controlled triggers |
| Safe `commands.db` 122 public commands, ordered multi-instruction execution, ET colors/all shortcuts, per-instruction diagnostics, automatic bot-kill-bot full command execution, Gavrila Sounds #1/#2/#3 (57 voice IDs), external media packages unchanged | Implemented; all 122 sound paths audited + client handles non-zero + runtime sweep; human `!prind` and bot `!cand`/`!prind` HUD chat + actual WASAPI loopback audio PASS; 15-min runtime Gavrila #1/#2/#3 PASS; missing external 21 WAV paths documented |
| Audio regression NCS epoch fix and opt-in client diagnostics (`cg_parazitSoundDebug 0`) | Fixed and verified: positive epoch, NCS ACK/sync, sync-pending gate, all 122 handles non-zero, real client loopback waveform correlation for human and bot commands; regression tests PASS |
| Initial connect, reconnect, map_restart, two forced map changes + 15-minute 12-bot 6/6 stability with real client | Implemented; **PASS** - 911.1s, 44 samples, 2 map changes, 0 new errors, server RSS 67.98–107.08 MB (avg 99.67 MB) |
| Exact-commit Linux/Windows/macOS/Android/WASM CI and Stable publication | PASS - final PR head: Build Documentation, Quick Build (Linux 64-bit only, push + pull_request), Quick Build (Mixed Platforms) and Build Multi-Platform all completed success (Windows x86/x64, Linux x86/x64/i386/ARM64/musl, macOS Intel/Apple Silicon universal, Android arm64/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks, release package assembly, sanitizer preflight); tag `v4.0.5` and Build and Release (`publish=true`) run on the validated commit after all mandatory gates pass |

## Known limitations (not silent failures)

- 21 Gavrila voice-menu referenced WAV paths are absent from all 22 audited local archives (all 19 category #3 audio entries plus `g12`/`sound/emtcustom/12.wav` and `08-2`/`sound/emtcustom/way.wav`); 36/57 paths exist in unchanged `z_prz_2027_sound.pk3`; text displays and all 57 IDs are wired, audible coverage for those 21 entries is **NOT TESTED**, and no assets were modified, fabricated or remapped.
- `BANANA_TRAP` and `GHOST_MODE` are reserved identifiers mapped to the `Emote` category in `parazit_funny_messages.h`; source/history audit finds no trigger call site or gameplay mechanic, so they are never emitted.
- `PANZERSCHRECK_KILL` / `BAZOOKA_KILL` event mappings remain for legacy MOD identifiers only; those weapons are retired in current gameplay.
- `goldrush-gals.bsp` was unavailable locally; stability uses stock `radar`/`oasis` with valid Omni-Bot navigation.
- Local runtime validation is Windows x86 ET Legacy/Omni-Bot 0.93 staging only; multi-platform builds/sanitizers are validated by GitHub Actions on the exact final commit.

Release publication is performed only after all mandatory stability, unit/API, documentation, exact-commit platform CI, package and SHA-256 verification gates pass for tag `v4.0.5`.
