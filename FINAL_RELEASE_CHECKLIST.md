# Final release checklist - PARAZIT-Mod 4.2.0

Code candidate commit: `4962ab5`; final docs/checklist commit is PR #35 HEAD (SHA in final report).
Superseded gates: 100-map-transition stress and 60-minute load test are removed;
the mandatory 4.2.0 runtime gate is one isolated 15-minute 30-bot load test
plus normal transitions and real ET Legacy 2.86.2 validation.

| Gate | Status | Evidence / blocker |
| --- | --- | --- |
| Source committed/pushed on `parazit-4.2.0-development` | PASS | `4962ab5` code + final docs/checklist commit; PR #35 |
| Local MSVC x64/x86 Release builds | PASS | `BUILD64=0`, `BUILD86=0` on final source |
| Local CTest x64/x86 | PASS | 41/41 on both; includes `parazit_420_rules`, schema v4 DB, UI manifest and input guards |
| Python suites + generators + audits | PASS | Windows-runnable suites PASS; 652 server registrations / 620 active / 536 client registrations / 110 deprecated / 0 errors; AI knowledge, 20 combat assets, 10 shell scripts PASS |
| Exact-candidate CI matrix | PASS | code commit 4de0eb1 PR #35 runs 52632711029 (Multi-Platform/package), 52632711112 (Quick Linux), 52632710974 (Quick Mixed), 52632710960 (Docs), plus cgame-only fixes 4962ab5 runs 52646324269 / 52646324171 / 52646324068 / 52646324093 (final docs commit run IDs in final report) |
| Release package + SHA256SUMS | PASS - 20/20 SHA-256 entries verified locally for the 4de0eb1 CI package artifact; final docs commit CI and release workflow regenerate/re-verify packages | CI package artifact; see test report |
| Limbo ESC fix real client | PASS | ET Legacy 2.86.2: first ESC closes Limbo, second opens preserved Main Menu, third returns to gameplay; repeated ESC and `l` safe |
| HUD/Crosshair editors real client | PASS | Interactive layout, live preview, controls and ESC close verified; captures in `docs/images/4.2.0/` |
| Real 4.2.0 captures | PASS | POTG, Kill Cam 3, scoreboard pages, HUD/Crosshair editors, medic indicators, Weapon Stats HUD, Dynamic Battlefield, Limbo ESC; provenance in `SOURCES.md` |
| Interactive HUD editor | PASS | 8 elements, 5% grid, drag/drop, scale/opacity/alignment/visibility/reset, ESC close counter/input restore |
| Weapon Stats HUD / percentages | PASS | Server-to-client HUD overlay rendered from local fixture stats; `pct` labels verified after ET Legacy percent sanitization fix |
| 15-minute 30-bot load test (final 4.2.0) | PASS | 900 s continuous measurement (900.31 s, 179 valid 5 s samples), 30/30 Omni-bots, CPU avg 16.82 pct / median 15.59 pct / p95 26.98 pct / max 59.90 pct, RSS start 155,892 KB avg 166,399.6 KB peak 167,224 KB end 167,224 KB, loopback UDP 551,258 bytes (612.3 B/s, 2,272 packets, 2.5 pkt/s), 0 crashes/signal 11; transitions: map oasis, automatic intermission/campaign oasis->battery, map fueldump, goldrush, railgun, radar |
| 15-minute 30-bot baseline (4.1.1) | PASS | 900 s continuous measurement (900.12 s, 179 valid 5 s samples), 30/30 Omni-bots, CPU avg 16.40 pct / median 15.99 pct / p95 24.58 pct / max 79.86 pct, RSS start 156,428 KB avg 170,275.0 KB peak 173,448 KB end 173,448 KB, loopback UDP 530,708 bytes (589.6 B/s, 2,126 packets, 2.4 pkt/s), 0 crashes; same map schedule (radar, oasis, fueldump, goldrush, railgun, radar) |
| Map changes / intermission / campaign | PASS | radar -> oasis, fueldump, goldrush, railgun, radar; automatic intermission/campaign transition logged with `[PARAZIT-CRASH]` phases; client disconnect reproduced and fixed: caused by ET Legacy client crash in dynamic battlefield engine global-fog/positional rain audio; fixed in 4962ab5 (overlay fog + local 2D sounds); verified connected on fueldump then radar |
| Startup / shutdown / restart / reconnect | PASS | Final staging startup, map restart/rejoin and clean shutdown exercised; real ET Legacy reconnected after restart |
| SQLite schema v4 compatibility | PASS | v3 -> v4 additive migration and existing rows preserved; transaction/rollback tests PASS |
| Spectator permissions | PASS | `!specauto`/`!cinematic` spectator-only; non-spectator rejected; manual follow/override/lms lock rules; authorized camera |
| Replay/POTG | PASS | Intermission `parazitPotg`/POTG log and real client cinematic capture; skip path tested |
| Live web stats endpoints | PASS | `/stats` 200 HTML + `/stats.json` 200 JSON with no-store/CSP; 15 s snapshots generated on staging; JSON includes server/players/leaders/weapon_mastery/class_mastery/profiles/matches/history/performance |
| Crash log review | PASS | No `[PARAZIT-CRASH]` failure/signal 11 during final load/staging; phase diagnostics present |
| Production safety | PASS | `etserver.service` PID 2337318 UDP 27960 and `parazit-ai.service` active/untouched; live `parazit.ro` untouched; staging loopback 27962/27961 only |
| Documentation | PASS | README real gallery/banner, CHANGELOG, release notes, advanced guide, status, test report, checklists, commands reference, image sources |
| Historical `BeginIntermission` signal 11/139 root cause | NOT CONFIRMED | No stack trace reproduced; diagnostics/guards added, no confirmed root-cause fix claimed |
| Physical ET 2.60b runtime | NOT TESTED | Compatibility code preserved; ET Legacy 2.86.2 official reference |
| `tests/crash_supervisor_test.py` | BLOCKED locally | POSIX helper unavailable on Windows host; not a release gate |

## Publication procedure (executed after all gates pass)

1. Merge PR #35 to `main` without rewriting history.
2. Tag exact release commit `v4.2.0` and push the tag.
3. Dispatch `Build and Release` workflow on the tag with `publish=true`.
4. Verify release title `PARAZIT-Mod 4.2.0 - Advanced Gameplay & Competitive Experience`, all platform assets and `SHA256SUMS.txt`.
5. Record commit SHA, PR URL and release URL in the final Romanian report.

**Decision:** all mandatory implementation, build, CI, runtime/load,
documentation and production-safety gates are tracked in this table with real
evidence above; publication is the final step after the exact candidate passes.