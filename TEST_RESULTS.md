# PARAZIT-Mod test results summary

Updated: 2026-12-25
Current local candidate: **4.0.0 integration release candidate - NOT Stable**
Full evidence/reports: `DISCORD_LIVE_VALIDATION.md`, `PARAZIT-3.4.0-Development-Reports/`, `PARAZIT-4.0.0-Development-Reports/` (including `RUNTIME_VALIDATION.md`), `build/runtime-mandatory-340/`, `build/runtime-mandatory-340-fix/`, `build/runtime-mandatory-400-final/`.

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
| Windows x64 Release, x86 Release, x64 Debug builds | PASS (version 4.0.0, 6 modules; rebuilt after Discord/NCS audit fixes) |
| CTest | PASS 26/26 on x64 Release (includes parazit_przac_fuzz); x86 Release and x64 Debug retain 25/25 prior PASS and the new parazit_przac_fuzz test passes individually |
| Python unittest discovery | 72 tests, 71 pass, 1 known Windows error (`crash_supervisor_test.py`: missing `systemd-analyze`); `configuration_release_test.py` 5/5 PASS |
| Focused services tests (`roadmap_services_test.py`) | PASS 16/16: RCON UDP/injection, config validation, Discord URL/payload/Unicode/mention/retry/backoff/retry-limit/bounded-queue/stop/loopback HTTP mock/event tailer native duplicate skip, watchdog crash/health/rotation, WebAdmin auth/CSRF/RBAC/actions/ban/config/backup/restore/XSS/SQLi/rate-limit/secret redaction |
| Python UI/config/stability suites | PASS (ui 7/7, configuration release 5/5, production fixes 5/5, profile menu, stability 33 guards, omnibot, hotpath, combat media, debriefing) |
| Generators | PASS: 453 server CVARs (401 configurable, 52 read-only/state/development; server.cfg 32, parazit.cfg 424, server-private.cfg 10); 534 client registrations / 499 names; 87 PRZAC rules; 1564 history records through 4.0.0 |
| Isolated ET:Legacy 4.0.0 x86 runtime smoke | PASS boot on radar; legacy DB upgraded user_version 2->3 with `quick_check=ok`; `parazit_configcheck` OK; `parazit_perf` output/RSS/CPU; match_start event; destructibles init (4 objects); `parazit_backup` verified snapshot; WebAdmin mute/unmute RCON helper commands; process stopped |
| Native Discord local mock endpoint | PASS HTTP 429 Retry-After -> 204 success, bounded queue (128 pending), rate-limit interval, status-0 transport retry, payload/channel/mention checks, no external network call |
| Discord live native validation (authorized) | PASS Windows WinHTTP real forum-channel webhook: all 7 event kinds delivered, 10 messages total, all HTTP 204 attempts=1, prefix `[PARAZIT 4.0.0 TEST]`, mentions disabled (`allowed_mentions.parse=[]`), rate spacing honored, no duplicated events; initial HTTP 400/220001 fixed via forum `thread_name` + prefix CVARs; private config removed and secret scans clean; `DISCORD_LIVE_VALIDATION.md` |
| Discord duplicate prevention (native + Python) | PASS automated: native marks JSONL lines `"nativeDiscord":true`; Python `EventTailer` skips by default; explicit opt-in env for duplicate tests; live native-only run exactly one delivery per event |
| WebAdmin/RCON/Watchdog automated tests | PASS local: RBAC/CSRF/session/XSS/SQLi/rate-limit/backup/restore plus TLS/HTTPS self-signed login+Secure cookies+plaintext rejection+config validation and bounded concurrent soak (120 `/healthz` + 25 `/api/overview`); production deployment/long-duration soak NOT TESTED |
| LAST STAND direct notification | PASS real client with Omni-Bot MP40 fire: in-game `LAST STAND - Get to cover!` displayed without literal `\n` (`client-laststand-alive-2.png`); source guard PASS |
| Weather broadcast + live CVAR change | PASS rain (`g_parazitWeather 1`) and live-switched snow (`2`) visibly rendered on real client; returned to `0`; screenshots `client-restart.png`, `client-snow400.png` |
| Destructible objects | PASS server init (4 objects enabled on `radar`); individual prop destruction NOT TESTED |
| Map rating + audit | PASS `/maprate 5` -> `Rated radar 5/5. Average 5.00 (1 votes)`; SQLite `map_ratings` row + `admin_audit_log` `player map_rate radar rating=5`; `maprating` view PASS; `rate` client-cvar collision resolved by `maprate` console alias |
| Competitive commands via real client | PASS `/season`, `/elo`, `/clan PRZ`, `/mastery`, `/career` real responses and matching SQLite v3 writes (season win/XP 300, ELO 1000->984->940 across matches, clan `[PRZ]` stats, THOMPSON/MP40 mastery, career totals); bot-victim `claim daily/weekly` returned honest `0 / 1`; two-real-client human-vs-human follow-up PASS claims: weekly +25 XP, daily +10 XP, repeat `Reward already claimed for this period.`, `challenge_claims`/audit rows persisted (`client-claims400.png`) |
| Full three-map campaign rotation | PASS isolated `radar -> oasis -> goldrush -> radar` in `GT_WOLF_CAMPAIGN` (gametype 4), `g_currentCampaignMap 0->1->2->0`, match_start/end events and client reconnect on each map; timelimit-driven endings (objective-capture playthrough NOT TESTED) |
| Progressive Omni-Bot stress 4.0.0 | PASS 8/16/32/48/60/63+real-client (35 s stages; 32 s stage with `map_restart`; 180 s final 63+1): observed exact target populations, 0 bad/overflow lines, one 883 ms `map_restart` hitch, final `clients=64 humans=1 bots=63 entities=581 server_fps=20`, RSS 124.9-157.8 MB, max server CPU 37.4%, min avg game FPS 20.1; `RUNTIME_VALIDATION.md` |
| Lifecycle: vid_restart / reconnect / map_restart | PASS real client `vid_restart` while 63 bots connected (game reload returned to view), client reconnect (`ClientDisconnect/Connect/Begin`), `map_restart` under 32 bots with population restored; no bad/overflow lines |
| SQLite integrity / backup | PASS `PRAGMA quick_check=ok` runtime and snapshot; `parazit_backup` verified `backup-1798194811494-0a9ff781f` with `COMPLETE` and `players.sqlite quick_check=ok`; separate 4.0.0 restore PASS: snapshot restored into fresh isolated home `restore4`, server booted on `radar`, restored DB `quick_check=ok` with 66 users, `[PRZ]Tester`, `player_stats=1`, `match_history=4` and `map_rate` audit row preserved |
| Hitmarker size/thickness, headshot label, spectator overlay visuals | NOT TESTED visually in this run (client accepted CVARs and ran; rules/registration tests PASS) |
| LMS announcement/reward runtime | PASS isolated `GT_WOLF_LMS` (`g_gametype 5`) on `radar` with two real clients on opposing teams: kill event + `lms_last_man [PRZ]Tester reward=5` audit row; winner client displayed `LAST MAN STANDING: [PRZ]Tester (+5 XP)` (`client-lms3-kill.png`) |
| Destructible prop destruction | PASS engine-damage runtime follow-up with real client connected: 4 `radar` objects `props_chair_hiback` (entities 274/275/299/300) health 10 -> 0, s.eType 4 -> 0 after Lua `G_Damage(100)`; no Lua/server errors (`client-destruct4-destroyed.png`); manual player weapon-fire destruction not separately tested |
| Daily/weekly claim success runtime | PASS with two real clients on opposite teams (human-vs-human kill recorded progress daily=1/weekly=1; weekly +25 XP and daily +10 XP claimed; repeats rejected; DB/audit persisted) |
| PRZAC JPEG structural fuzz | PASS `parazit_przac_fuzz` deterministic 5000 malformed streams, full truncation sweep 0..631, oversized >2MiB, bad markers/segments and valid baseline JPEG fixture; x64 Release/x86 Release/x64 Debug |
| ASan/LSan/UBSan | PASS Linux CI at `8800fec` (Quick Build PR `51823693197`, push `51823685265`): native rules, Discord and PRZAC fuzz compiled/run with address, leak and undefined sanitizers; local Windows sanitizer runtime NOT TESTED |
| Native Discord Linux/macOS libcurl transport | IMPLEMENTED with cancellation/progress callback and init failure handling; NOT RUNTIME TESTED (no Linux/macOS toolchain/runtime locally); Windows native PASS |
| Discord audit fixes (FIX-001..005) | PASS automated Windows native tests: synchronized configuration, actual Retry-After elapsed time plus malformed/missing/fractional/oversized headers, retry limits, concurrent reconfiguration, slow endpoint timeout/cancellation, repeated stop/join, UTF-8-safe JSON/truncation. Linux TSan CI step added to `build-quick-test.yml`; TSan native Discord test PASSED in Linux CI on commit `06e543e` (Quick Linux runs 51820734625/51820741204: `PASS: native discord webhook queue, reconfiguration, cancellation and local mock`); TSan NOT run locally on Windows |
| NCS/XCS reliable command boundaries | PASS explicit 1021/1022/1023 command tests and control-byte/DEL rejection; no protocol change |
| 4.0.0 package | PASS local clean rebuild `build/release-4.0.0-rc2` (source `a8c4c71`, pre-hardening; must be rebuilt for final release from final head): PK3 345 files size 16,097,400 SHA-256 `428ba24e2f754b7e60b81936371186ecac1a23d0388395b6d2957e5bc3a54f98`; ZIP 107 entries size 22,004,285 SHA-256 `e25a321cf1b0e610c843a7c08ade3765045eeeb13975cf1f7d496bd7084b019e`; original 3.2.6 UI 46/46 exact; 6 modules; 7 service files; blank private template; no real webhook pattern/private/runtime entries |
| 3.4.0 production-fix package (`build/release-3.4.0-fix`, branch `parazit-3.4.0-fix`, commit `f705196`, tag `v3.4.0-rc2`) | PASS local build: PK3 345 files SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`; ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`; CTest 22/22 x64/x86 Release; Python 54 tests/53 pass/1 known Windows error; original UI 46/46 exact |
| commands.db shortcut fix | PASS runtime isolated ET:Legacy 2.86.2 + real client + Omni-Bot 0.93: all 11 shortcuts combined/individual, alive/dead, with/without playsound, normal chat vs custom command matched values and color restoration; `[d]` conflict/RCON/injection/non-recursion unit tests PASS; `SHORTCUT_VALIDATION.md` |
| LAST STAND newline fix | PASS real screenshot and source / runtime guards (`parazit_production_fixes_test.py`) |
| `!help` redesign | PASS runtime 229 custom commands/322 total at admin level, level 0/1/2 permission visibility, filters, detail, live `!dbload` new entry, 4-page bounded output, screenshots `help-output-page1..4.png`; `HELP_REDESIGN_VALIDATION.md` |
| Cross-platform CI builds | PASS on PR #29: `e2154db` 25/25 checks green after attempt-2 reruns of the five cancelled workflows (Build Documentation, Multi-Platform, Quick Mixed, Quick Linux PR/push; Multi-Platform run https://github.com/gavrila/PARAZIT-Mod/actions/runs/51783243750 includes Windows x86/x64 MSVC + cgame/ui, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel/Apple Silicon universal + glibc load checks, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, unified release package); earlier `bbfe398` run 51779794985 PASS; Sphinx docs PASS. Hardening + runtime/docs commit `06e543e` (includes `35708d1`): PR #29 25/25 checks green (Multi-Platform run 51820741257, Quick Mixed 51820741147, Sphinx 51820741303, Quick Linux 51820741204 + push 51820734625 with TSan PASS); documentation-only destructible-evidence follow-up commit final CI pending |
| Cross-platform runtime validation | NOT TESTED (build/load only; Linux/macOS libcurl native Discord runtime, cross-platform gameplay/client runtime and Linux crash supervisor remain untested) |
| Remaining runtime/profiling items | NOT TESTED (moving/lean hitbox registration, ET260 capability-less spawn variant, objective-capture campaign, full client/frame/network/snapshot/heap profiling, PRZAC evidence retention/fuzz, production WebAdmin/TLS/soak) |
| GitHub prerelease publication | PASS verified: https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0-rc2 (prerelease=true, draft=false, tag `v4.0.0-rc2` -> commit `a8c4c71`); 12 assets uploaded with GitHub-reported SHA-256 digests matching local/CI artifacts (Windows rc2 ZIP/PK3, multiplatform Full/Windows/Linux/macOS/Android/WASM/Server-Configs/Documentation bundles, two checksum manifests); draft PR #29 CI 25/25 PASS on `e2154db`; rc2 assets/source tag `a8c4c71` predate hardening commit `35708d1` (NOT Stable; final release artifacts must be rebuilt from final validated head) |
| 4.0.0 Stable verdict | **NOT STABLE** - prerelease only; `main` and 3.2.6 Stable untouched |
