# PARAZIT-Mod test results summary

Updated: 2026-12-24
Current local candidate: **4.0.0 integration release candidate — NOT Stable**
Full evidence/reports: `PARAZIT-3.4.0-Development-Reports/`, `PARAZIT-4.0.0-Development-Reports/`, `build/runtime-mandatory-340/`, `build/runtime-mandatory-400/`.

## 3.4.0 baseline results (preserved)

| Area | Result |
| --- | --- |
| Windows x64/x86 Release + x64 Debug builds (3.4.0) | PASS |
| CTest x86/x64 Release + x64 Debug (3.4.0) | PASS 20/20 each |
| UI restoration tests | PASS 7/7 (original 3.2.6 UI 46 files + ui_main.cpp exact; no redesign) |
| Dedicated server readiness ET:Legacy 2.86.2 | PASS (final package, radar, protocol 84, PRZAC/SQLite/Omni-Bot 0.93) |
| Modern ET:Legacy + ET 2.60b clients | PASS (capability keys 1; HUD/restored menus; ET260 spawn/map_restart PASS) |
| Capability-less fallback ET:Legacy | PASS (63 bots+1 client, vid_restart, map_restart, reconnect, 0 bad/overflow) |
| Capability-less fallback ET 2.60b | PASS connect/auth/join/limbo + 8 bots + map_restart; in-game spawn variant NOT TESTED |
| Real 3.2.6 Stable client | FAIL by explicit Version Mismatch guard (case 3.2.6 vs 3.4.0) |
| Omni-Bot progressive stress 8/16/32/48/60 | PASS (5 min each, 0 bad/overflow) |
| Server-only 64 bots | 63 max; 64th refused `No free slots!`; accepted 63+1 |
| Final 63 bots + 1 real client | PASS 1808 s; 1 hitch 1199 ms at map_restart; 0 bad/overflow |
| Hitbox modes 4/5/6 visual overlays + hit traces + antilag | PASS visual/stances/standing/crouch/prone + client antilag opt-out; moving/lean hit NOT TESTED |
| Campaign/transitions/XP/Profile/DB/PRZAC | PASS single campaign transition, repeated map changes, backup/rotation/restore, retention, CSV, permissions |
| Real 3.2.6 vs 3.4.0 server perf (16/32/48/63 bots) | PASS server metrics; client FPS/frame/network/snapshot/heap NOT TESTED |
| Exhaustive menus navigation/resolution | WAIVED BY PROJECT OWNER (not PASS) |

## 4.0.0 local integration results

| Area | Result |
| --- | --- |
| Windows x64 Release, x86 Release, x64 Debug builds | PASS (version 4.0.0, 6 modules) |
| CTest x64 Release / x86 Release / x64 Debug | PASS 23/23 each (new roadmap rules, roadmap DB migration/operations, native Discord mock test) |
| Python unittest discovery | 65 tests, 64 pass, 1 known Windows error (`crash_supervisor_test.py`: missing `systemd-analyze`) |
| Focused services tests (`roadmap_services_test.py`) | PASS 14/14: RCON UDP/injection, config validation, Discord URL/payload/retry/backoff/loopback HTTP mock/event tailer, watchdog crash/health/rotation, WebAdmin auth/CSRF/RBAC/actions/ban/config/backup/restore/XSS/SQLi/rate-limit/secret redaction |
| Python UI/config/stability suites | PASS (ui 7/7, configuration release 5/5, profile menu, stability 33 guards, omnibot, hotpath, combat media, debriefing) |
| Generators | PASS: 451 server CVARs (399 configurable, 52 read-only/state/development; server.cfg 32, parazit.cfg 422, server-private.cfg 10); 534 client registrations / 499 names; 87 PRZAC rules; 1560 history records through 4.0.0 |
| Isolated ET:Legacy 4.0.0 x86 runtime smoke | PASS boot on radar; legacy DB upgraded user_version 2->3 with `quick_check=ok`; `parazit_configcheck` OK; `parazit_perf` output/RSS/CPU; match_start event; destructibles init (4 objects); `parazit_backup` verified snapshot; WebAdmin mute/unmute RCON helper commands; process stopped |
| Native Discord local mock endpoint | PASS HTTP 429 Retry-After -> 204 success, payload/channel/mention checks, no external network call |
| WebAdmin/RCON/Watchdog automated tests | PASS local only; production deployment/TLS/soak NOT TESTED |
| In-game validation of new 3.5.0 optional gameplay features | NOT TESTED through real client (server smoke only; rules/unit tests PASS) |
| In-game validation of new 3.6.0 player commands | NOT TESTED through real client session (database/rule tests PASS) |
| Real external Discord webhook | NOT TESTED (deliberately no unauthorized call; local mock PASS) |
| 4.0.0 package | PASS local build: PK3 345 files SHA-256 `8f93d488c127455a8d5dc099398799aa3fb212ec761ff0986dfa57bd73314651`; ZIP SHA-256 `a62f8ba96f9636f3c82e08efe61aafcb797dc20962d67b07d6fdf892498e56dc`; original 3.2.6 UI 46/46 exact (working tree); 6 modules; 7 service files in ZIP; no removed redesign/private/runtime entries |
| Cross-platform builds/CI | BLOCKED/NOT TESTED locally (no Linux/macOS/Android/WASM toolchains; WSL no distro; no authorized remote CI) |
| Remaining 3.4.0 runtime/profiling items | NOT TESTED (moving/lean hitbox, full campaign cycle, ET260 capability-less spawn variant, full client/frame/network/heap profiling) |
| 4.0.0 Stable verdict | **NOT STABLE** — local integration RC only |
