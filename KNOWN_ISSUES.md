# Known issues / release blockers - PARAZIT-Mod 4.0.0 local integration candidate

Updated: 2026-12-25
Verdict: **4.0.0 LOCAL INTEGRATION RELEASE CANDIDATE - NOT STABLE**

## Blockers to Stable publication

1. **Cross-platform runtime validation**: CI build matrix on PR #29 PASS at code commit `bbfe398` (Windows x86/x64, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel/Apple Silicon universal, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks, release package assembly, Sphinx docs). Runtime behaviour on those platforms is NOT TESTED; Linux `crash_supervisor_test.py` still cannot run on Windows (`systemd-analyze` missing); Linux/macOS libcurl native Discord delivery is build-validated only. See PR #29 and `PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md`.
2. **Performance profiling depth**: 4.0.0 progressive Omni-Bot stage validation PASS at 8/16/32/48/60/63+real-client (35 s stages, 32-bot `map_restart`, 180 s final 63+1; zero bad/overflow lines; one 883 ms `map_restart` hitch). Client FPS/frame time, server per-frame profiler, loopback network byte-rate, snapshot/bot-internal/reliable-command timing and heap leak profiling remain NOT TESTED. No leak-free claim is made.
3. **Hitbox runtime gaps**: moving-target hit registration, lean-hit registration and hit-timing under antilag remain NOT TESTED (visual overlays/stances, standing/crouch/prone hits and client opt-out PASS in 3.4.0). `g_antilag` is `CVAR_ROM`, so it is configured before start rather than live-toggled; verified RCON `set` leaves it at its configured value.
4. **Campaign**: complete `radar -> oasis -> goldrush -> radar` three-map rotation PASS in 4.0.0 gametype 4 using timelimit-driven endings; an objective-capture-driven campaign playthrough on every map is NOT TESTED.
5. **ET 2.60b capability-less variant**: connect/auth/join/limbo + 8 bots + map_restart PASS; in-game spawn in that exact variant NOT TESTED (modern ET260 spawn/HUD PASS).
6. **Real 3.2.6 Stable client interop**: 3.2.6 cgame/UI disconnects itself via explicit Version Mismatch guard against 4.0.0/3.4.0 servers (FAIL by design); capability-less fallback harness validated with test-only cgame.
7. **New 3.5.0-3.7.0 features - runtime coverage**:
   - Real native Discord delivery on Windows PASS for all seven event types (10 live messages, HTTP 204, prefix `[PARAZIT 4.0.0 TEST]`, mentions disabled, forum `thread_name` fix); credentials removed after test. Linux/macOS libcurl transport and real Python-companion delivery are NOT TESTED. Details: `DISCORD_LIVE_VALIDATION.md`.
   - Real-client PASS: LAST STAND direct notification, rain/snow weather and live weather CVAR change, destructible init (4 objects), `maprate`/`maprating` rating + audit, `/season`, `/elo`, `/clan`, `/mastery`, `/career`; bot-only claim failure path returns honest `0 / 1`, and a two-real-client human-vs-human follow-up claimed weekly (+25 XP) and daily (+10 XP), stored both `challenge_claims` rows/audit entries and rejected repeat claims with `Reward already claimed for this period.`
   - NOT exhaustively runtime-tested: hitmarker size/thickness/headshot-label visuals, spectator overlay, LMS announcement/reward in a real LMS match, actual destructible prop destruction, objective-driven campaign. Snow and rain particles were visually confirmed.
   - Web Admin production deployment/TLS/soak remains NOT TESTED (local automated security tests PASS).
8. **Misc runtime**: PRZAC screenshot/evidence retention, malicious-client fuzz testing, packet loss/reorder injection, full upgrade/rollback matrix from 3.2.6/3.4.0 and a separate 4.0.0 backup restore remain NOT TESTED (4.0.0 backup snapshot `quick_check=ok`; restore covered by automated tests and 3.4.0 runtime evidence). Daily/weekly reward claim success + idempotency is now PASS in a two-real-client match (see `RUNTIME_VALIDATION.md`).
9. **Engine capacity**: 64th pure server-only Omni-Bot refused `No free slots!`; accepted capacity is 63 bots + 1 client. 4.0.0 final stress confirmed 64 connected clients = 63 bots + 1 human; no engine slot limit changes.
10. **Stable publication status**: remaining runtime/profiling/hitbox gaps keep 4.0.0 as **NOT Stable**. Source branch `parazit-3.4.0-development` and draft PR #29 are published to GitHub; prerelease `v4.0.0-rc2` (NOT Stable) is at https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0-rc2 with verified assets. No `v4.0.0` Stable tag or Stable release exists; `main` and 3.2.6 Stable were not modified.

## Notes / command usage

- Original 3.2.6 Stable menus/assets (`pak/ui/*`, `src/ui/ui_main.cpp`) remain unchanged and verified by `ui_redesign_test.py`.
- Roadmap status/competitive commands (`/season`, `/elo`, `/clan`, `/mastery`, `/career`, `/claim daily|weekly`, `/maprate 5 [map]`, `/maprating [map]`, `/perf`, `/configcheck`) are client console/keybind commands handled server-side by `parazit_roadmap.cpp`; use a leading `/` in the ET console or a key bind. `maprate` is the console-safe rating alias because `rate` collides with the ET client network cvar. In-game `!` chat routing is reserved for the approved builtin/custom command system.
- All new gameplay/competitive/service switches default off and classic gameplay is preserved when disabled.
- See `DISCORD_LIVE_VALIDATION.md`, `PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md`, `docs/ROADMAP_FEATURES.md`, `docs/SERVER_MANAGEMENT.md`, `PARAZIT-4.0.0-Development-Reports/IMPLEMENTATION_REPORT.md` and `RESUME_STATE.json`.
