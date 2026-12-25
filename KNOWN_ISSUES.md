# Known issues / release blockers — PARAZIT-Mod 4.0.0 local integration candidate

Updated: 2026-12-24
Verdict: **4.0.0 LOCAL INTEGRATION RELEASE CANDIDATE — NOT STABLE**

## Blockers to Stable publication

1. **Cross-platform builds/CI**: Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android and WASM were not built locally (no toolchains; WSL has no distro; no authorized remote CI/push). Linux `crash_supervisor_test.py` cannot run on Windows (`systemd-analyze` missing).
2. **Performance profiling depth**: real server CPU/RAM/status comparison at 16/32/48/63 bots and new process RSS/CPU sampler PASS; client FPS/frame time, server per-frame profiler, loopback network byte-rate, snapshot/bot-internal/reliable-command timing and heap leak profiling remain NOT TESTED. No leak-free claim is made.
3. **Hitbox runtime gaps**: moving-target hit registration, lean-hit registration and live server `g_antilag 0` toggle remain NOT TESTED (visual overlays/stances, standing/crouch/prone hits and client opt-out PASS).
4. **Campaign**: full 3-map objective-driven campaign cycle NOT TESTED (one timelimit campaign transition + repeated map changes/restarts PASS).
5. **ET 2.60b capability-less variant**: connect/auth/join/limbo + 8 bots + map_restart PASS; in-game spawn in that exact variant NOT TESTED (modern ET260 spawn/HUD PASS).
6. **Real 3.2.6 Stable client interop**: 3.2.6 cgame/UI disconnects itself via explicit Version Mismatch guard against 4.0.0/3.4.0 servers (FAIL by design); capability-less fallback harness validated with test-only cgame.
7. **New 3.5.0–3.7.0 features — real-client runtime coverage**: server/RCON smoke and automated tests PASS, but full in-game client validation across maps/resolutions for hitmarker scaling/headshot label, weather particles, spectator overlay, destructible props, LMS events and player commands (`rate`, `season`, `elo`, `clan`, `mastery`, `career`, `claim`) is NOT TESTED. No real external Discord webhook call was made (intentional); local mock endpoints PASS. Web Admin production deployment/TLS/soak NOT TESTED.
8. **Misc runtime**: PRZAC screenshot/evidence retention, malicious-client fuzz testing, packet loss/reorder injection and full upgrade/rollback matrix from 3.2.6/3.4.0 remain NOT TESTED.
9. **Engine capacity**: 64th pure server-only Omni-Bot refused `No free slots!`; accepted capacity 63 bots + 1 client; configuration validation accepts `sv_maxclients` up to 64 where supported; no engine slot limit changes.
10. **Maintainer approval**: no push, remote tag or publication; 4.0.0 NOT declared Stable.

## Explicitly waived

- Exhaustive menu navigation, full click-through and 4:3/16:9/ultrawide/fullscreen resolution matrix: **WAIVED BY PROJECT OWNER** (basic UI loading smoke and unchanged 3.2.6 UI hash tests PASS; not counted as exhaustive PASS).

## Notes

- Original 3.2.6 Stable menus/assets (`pak/ui/*`, `src/ui/ui_main.cpp`) remain unchanged and verified by `ui_redesign_test.py`.
- All new gameplay/competitive/service switches default off and classic gameplay is preserved when disabled.
- See `docs/ROADMAP_FEATURES.md`, `docs/SERVER_MANAGEMENT.md`, `PARAZIT-4.0.0-Development-Reports/IMPLEMENTATION_REPORT.md` and `RESUME_STATE.json`.
