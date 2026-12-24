# Release readiness verdict - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Branch: `parazit-3.4.0-development` (local only; not pushed, tagged or published)
Package: `build/release-3.4.0-final` (PK3 SHA-256 `1a70fb59647776b08b814fa270a4ed22e51124b5f4824a0a0fec63dac1084bbd`, ZIP SHA-256 `f5586ab4bd0fc8158c6862d8aa0b57d507447014fd444fffbd90b08e30014fbd`)

## Verdict: **NOT READY FOR PUBLICATION**

The executable local validation is complete for the tasks performed, but mandatory release gates remain unresolved. Do not publish, tag or merge 3.4.0 without explicit maintainer authorization and remaining validation.

## Verified for this candidate

- Windows MSVC x64/x86 Release builds PASS; CTest 20/20 both; Python discovery 51 tests / 50 pass / only known Windows `crash_supervisor_test` error (`systemd-analyze` missing).
- Final PK3 built from final source/PK3 assets: 345 files, zip integrity OK, no private/runtime files, original 3.2.6 menus/assets restored exactly (46 UI files + `src/ui/ui_main.cpp` hash-verified), no 3.4.0 redesign theme/hub/HUD editor/profile presets.
- Isolated ET:Legacy 2.86.2 dedicated server and ET 2.60b dedicated server loaded final package/modules, PRZAC, SQLite (`user_version 2`, `quick_check=ok`) and Omni-Bot 0.93; `getstatus` reports `PARAZIT-Mod` `3.4.0`, protocol 84, 64 slots.
- Real ET:Legacy 2.86.2 client connected, joined/spawned, rendered HUD and original restored 3.2.6 MAIN MENU/Limbo; `/vid_restart` (also under 32-bot load), map changes and reconnect passed. ET 2.60b client connected/spawned/HUD and survived server `map_restart`.
- Omni-Bot progressive stress: 8/16/32/48/60 bots (5 min each), server-only 64-bot target (effective max 63 bots; 64th refused `No free slots!`), final 63 bots + 1 real graphical client for 30.1 min: 3066 bot kills, 959 voice events, 1 hitch (1199 ms), 0 bad/error lines, 0 reliable-command overflows; SQLite persisted bot/client users.
- 64-slot `tinfo` >1022-byte reliable command bug found and fixed (`tinfo2` chunking + bounded legacy prefix); `parazit_tinfo_rules` CTest passes; zero overflow lines in final stress.
- Microbenchmarks: SQLite reads/writes improved (13.87x leaderboard, 73.21x totals flush vs autocommit); hot-path loops 3.7x/6.2x; NCS validation ~3.7x faster.

## Remaining release blockers / NOT TESTED

1. **In-game hitbox modes 4/5/6 visual validation** (standing/crouching/prone, leans, zones, antilag on/off/moving targets): NOT TESTED; source/unit evidence only, no visual PASS claimed (`HITBOX_RUNTIME_TEST.md`).
2. **Full interactive UI walkthrough after restoration**: main menu/Limbo rendered and exact 3.2.6 files verified, but full click-through of all restored menus (Player Profile/Ranks/Challenges/Achievements/Customize, Options, Controls/Binds, Display/Graphics, Vote, Evidence/Reports, Welcome, Credits), save/load flows and 4:3/16:9/ultrawide/fullscreen matrix NOT TESTED.
3. **Server-only 64 bots**: target 64 reached only 63 bots; ET engine/Omni-Bot returned `No free slots!` for 64th bot; final full-capacity test was 63 bots + 1 real client. If 64 pure bots is mandatory, engine/Omni-Bot capacity behavior must be investigated/approved.
4. **Legacy protocol fallback live**: pre-3.4.0 client without `ncsproto`/`parazit_tinfo`/`parazit_dropack` could not be produced locally (3.4.0 PK3 menus require shipped mod UI/cgame; stock ET 2.60b UI errors on 3.4.0 menus); fallback covered by unit/source tests only. Live 3.2.6 Stable client/server interop NOT TESTED.
5. **Cross-platform builds**: Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android and WASM NOT TESTED locally (no toolchains); CI workflows not executed; Linux `crash_supervisor_test` BLOCKED on Windows (`systemd-analyze`).
6. **Runtime campaign transitions, `nextmap`, backup/restore drill, CSV live file export, PRZAC log retention pruning, per-bot XP progression, fault-injection invalid indexes** NOT TESTED at runtime.
7. **Performance comparison 3.2.6 vs 3.4.0 live server/client FPS/frame time/network throughput/memory profiling** NOT TESTED; only synthetic microbenchmarks and stress resource sampling available.
8. **Maintainer approval**: no public release/tag/push authorized; 3.2.6 Stable remains unchanged.
