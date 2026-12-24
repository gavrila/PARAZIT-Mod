# PARAZIT-Mod 3.4.0 test results summary

Date: 2026-12-24
Full evidence/reports: `PARAZIT-3.4.0-Development-Reports/` and `build/runtime-mandatory-340/evidence/`.

| Area | Result |
| --- | --- |
| Windows x64/x86 Release builds | PASS |
| Windows x64 Debug build | PASS |
| CTest x64 Release / x86 Release / x64 Debug | PASS 20/20 each |
| Python discovery | 51 tests, 50 pass, 1 known Windows error (`crash_supervisor_test.py`: missing `systemd-analyze`) |
| UI restoration tests | PASS 7/7 (46 v3.2.6 UI files + ui_main.cpp exact hashes; removed redesign; backend markers) |
| Profile/config/stability/Omni-Bot/hotpath/combat-media/debriefing suites | PASS (6/5/33 guards/6/5/15/5) |
| Generators | PASS (424 server CVARs; 530 client registrations/495 names; 1,504 history) |
| Dedicated server readiness ET:Legacy 2.86.2 | PASS (final package, radar, protocol 84, PRZAC/SQLite/Omni-Bot 0.93) |
| Modern ET:Legacy + ET 2.60b clients | PASS (capability keys 1; HUD/restored menus; ET260 spawn/map_restart PASS) |
| Capability-less fallback ET:Legacy | PASS (63 bots+1, vid_restart, map_restart, reconnect, 0 bad/overflow) |
| Capability-less fallback ET 2.60b | PASS connect/auth/join/limbo + 8 bots + map_restart, 0 bad/overflow; in-game spawn variant NOT TESTED |
| Real 3.2.6 Stable client | FAIL by explicit Version Mismatch guard (3.2.6 vs 3.4.0) |
| Omni-Bot progressive stress 8/16/32/48/60 | PASS (5 min each, 0 bad/overflow) |
| Server-only 64 bots | 63 max; 64th refused `No free slots!`; target removed from mandatory blockers; accepted capacity 63+1 |
| Final 63 bots + 1 real client | PASS 1808 s/30.1 min: 3066 kills, 959 voice, 1 hitch 1199 ms at map_restart, 0 bad/overflow, RAM 126.9 MB |
| 1199 ms hitch | Investigated: synchronous map_restart/world load; zero steady gameplay hitches |
| Hitbox modes 4/5/6 visual overlays | PASS standing/crouch/prone/lean left/right (15 screenshots) |
| Hitbox hit registration | PASS standing HEAD/TORSO modes 4/5/6 (+limbs); crouch/prone hits mode 5; moving-target and lean-hit NOT TESTED |
| Antilag | PASS client on (`snap.lerp` nonzero delta) vs opt-out `cg_delag 0` (delta 0, no rewind); server live toggle not possible (synced) |
| Campaign/transitions | PASS one campaign oasis->battery timelimit transition; repeated map changes/2x map_restart with 8 bots preserved; full multi-map objective cycle NOT TESTED |
| XP/Profile persistence | PASS (`users.xp_skills`, restored message; live profile save DpTitle/avatar1/privacy2 persisted) |
| DB backup/rotation/restore/integrity | PASS (`quick_check=ok`, verified snapshot, restore+restart) |
| PRZAC retention / CSV / permissions | PASS (old removed/recent+manual kept; CSV export; level-0 denial; live revalidation with sv_floodProtect 1 after fix) |
| Real 3.2.6 vs 3.4.0 server perf (16/32/48/63 bots, 60 s) | PASS server metrics; 3.4.0 CPU lower at 32/48/63, noise at 16, private RAM equal, 0 hitches/bad/overflows; client FPS/frame-time/network/snapshot/bot-internal/leak profiling NOT TESTED |
| Cross-platform builds/CI | BLOCKED/NOT TESTED locally (no Linux/macOS/Android/WASM toolchains; WSL no distro; no remote CI); Linux crash supervisor BLOCKED on Windows |
| Final package | PASS: PK3 345 files SHA-256 `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402`; ZIP `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb`; UI 46/46 exact; no private/removed entries |
| Exhaustive menus navigation/resolution | WAIVED BY PROJECT OWNER (not PASS) |
