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
| 4.0.0 package (includes production fixes) | PASS local build: PK3 345 files SHA-256 `e402410965d6d1fa13514b5a335da2a928b6c77d0ea2b4680e2fc98314a0c1b0`; ZIP SHA-256 `739d254f2f6263e97cb1254bbe3630486fadef65f75c682f95dd84f3896b40`; original 3.2.6 UI 46/46 exact (working tree); 6 modules; 7 service files in ZIP; no removed redesign/private/runtime entries |
| 3.4.0 production-fix package (`build/release-3.4.0-fix`, branch `parazit-3.4.0-fix`, commit `f705196`, tag `v3.4.0-rc2`) | PASS local build: PK3 345 files SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`; ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`; CTest 22/22 x64/x86 Release; Python 54 tests/53 pass/1 known Windows error; original UI 46/46 exact |
| commands.db shortcut fix | PASS runtime isolated ET:Legacy 2.86.2 + real client + Omni-Bot 0.93: all 11 shortcuts combined/individual, alive/dead, with/without playsound, normal chat vs custom command matched values and color restoration; `[d]` conflict/RCON/injection/non-recursion unit tests PASS; `SHORTCUT_VALIDATION.md` |
| LAST STAND newline fix | PASS source/runtime guard (`parazit_production_fixes_test.py`); client cp command uses real newline escape |
| `!help` redesign | PASS runtime 229 custom commands/322 total at admin level, level 0/1/2 permission visibility, filters, detail, live `!dbload` new entry, 4-page bounded output, screenshots `help-output-page1..4.png`; `HELP_REDESIGN_VALIDATION.md` |
| Cross-platform builds/CI | BLOCKED/NOT TESTED locally (no Linux/macOS/Android/WASM toolchains; WSL no distro; no authorized remote CI) |
| Remaining 3.4.0 runtime/profiling items | NOT TESTED (moving/lean hitbox, full campaign cycle, ET260 capability-less spawn variant, full client/frame/network/heap profiling) |
| 4.0.0 Stable verdict | **NOT STABLE** — local integration RC only |
