# Known issues / release blockers - PARAZIT-Mod 3.4.0 RC

Updated: 2026-12-24
Verdict: **RELEASE CANDIDATE — NOT READY FOR PUBLIC STABLE PUBLICATION**

## Open release blockers / NOT TESTED

1. **Cross-platform builds/CI**: Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android, WASM not built locally (no toolchains; WSL no distro); no authorized remote CI; Linux `crash_supervisor_test.py` blocked on Windows (`systemd-analyze` missing).
2. **Performance profiling**: client FPS/frame time, server per-frame processing beyond hitch/status response, loopback network byte-rate, snapshot/bot-internal/reliable-command per-frame timing, heap memory-leak profiler not measured. Real 3.2.6-vs-3.4.0 server CPU/RAM/status comparison was completed at 16/32/48/63 bots; no overall frame-rate claim.
3. **Hitbox**: moving-target hit registration, lean-hit registration and live server `g_antilag 0` toggle not tested (visual overlays/stances + standing/crouch/prone hits + client `cg_delag 0` PASS).
4. **Campaign**: full 3-map objective-driven campaign cycle not tested; one timelimit campaign transition (oasis->battery) PASS; repeated direct map changes/map_restart PASS.
5. **ET 2.60b capability-less variant**: connect/auth/join/limbo + 8 bots + map_restart PASS; in-game spawn in that variant not tested (modern ET260 spawn/HUD PASS; stock ET260 UI cannot parse mod menus without UI package).
6. **Real 3.2.6 Stable client interop**: 3.2.6 cgame/UI disconnects itself via explicit Version Mismatch guard against 3.4.0 server (FAIL by design); capability-less fallback validated with a test-only cgame harness.
7. **Misc runtime**: per-bot XP progression, CSV export >1000 rows, PRZAC screenshot/evidence retention path, fault-injection invalid DB indexes, live packet loss/reorder injection not tested.
8. **Engine capacity**: 64th pure server-only Omni-Bot refused `No free slots!`; accepted capacity 63 bots + 1 real client; no engine slot limit modifications.
9. **Maintainer approval**: no push, remote tag or publication; 3.4.0 Stable not declared.

## Explicitly waived

- Exhaustive menu navigation, full click-through and 4:3/16:9/ultrawide/fullscreen resolution matrix: **WAIVED BY PROJECT OWNER** (basic UI loading smoke PASS; not counted as exhaustive PASS).

## Follow-on roadmap

- 3.5.0, 3.6.0, 3.7.0 and 4.0.0 features are **not implemented or validated** in this candidate; see `ROADMAP.md`.
