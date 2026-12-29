# PARAZIT-Mod 4.2.0 test report

Date: 2026-12-29. Branch: `parazit-4.2.0-development` (from published `v4.1.1`).
This report records only checks actually executed in this environment. Any
check not executed is marked NOT TESTED or BLOCKED and is never claimed as PASS.

## Local build and automated tests

| Check | Result | Evidence |
| --- | --- | --- |
| MSVC x64 Release build (`C:\Users\Gavrila\AppData\Local\Temp\opencode\parazit410-clean-final\msvc-x64`) | PASS | `BUILD64=0`, final build log `build-420-x64.log` |
| MSVC x64 CTest | PASS | `41/41` tests passed, 18.97 s, including `parazit_420_rules` and schema v4 `profile_v2` / `parazit_roadmap_db` |
| MSVC x86 Release build | PASS | `BUILD86=0`, final build log `build-420-x86.log` |
| MSVC x86 CTest | PASS | `41/41` tests passed, 27.88 s |
| `parazit_420_rules_test` | PASS | covers Play of the Game/wrap rescan, Kill Cam 3.0, weapon/class mastery/anti-farm, Prestige 2.0, titles, daily rewards (UTC/duplicate/rollback/cycle), timeline bounds, suppression, medic, spectator restrictions, network budget, performance monitor, scoreboard sorting, HUD/crosshair/clamping, web escaping/SVG/JSON |
| Profile 2.0 + schema v4 DB tests | PASS | additive tables, weapon/class accumulation, titles, daily claim/rollback/duplicate, personal report, `quick_check`, legacy migration |
| `generate_server_configs.py --check` | PASS | 652 unique server CVARs, 597 configurable, 620 active settings; sections 90-93 present |
| `generate_client_reference.py --check` | PASS | 562 distinct client registrations (527 names), 87 PRZAC rules |
| `generate_cvar_history.py --check` | PASS | 1987 historical setting/policy records through 4.2.0 |
| `rebuild_configuration.py --check` | PASS | CVAR audit PASS, 0 errors |
| `generate_ai_knowledge.py --check` | PASS | generated knowledge catalog current |
| `check_generated_combat_media.py` | PASS | 20 combat assets verified |
| `check_shell_scripts.py` | PASS | 10 shell scripts LF-only and `bash -n` clean |
| `tests/configuration_release_test.py` | PASS | 5 tests OK |
| `tests/parazit_funny_docs_test.py` | PASS | 4 tests OK (updated for 4.2.0 metadata and README) |
| `tests/stability_audit_test.py` | PASS | 33 source guards |
| `tests/parazit_ai_knowledge_source_test.py` | PASS | 2 tests OK |
| Other Python tests | PASS | `combat_media_package_test`, `debriefing_contract_test`, `player_profile_menu_test`, `omnibot_stability_test`, `hotpath_regression_test`, `roadmap_services_test`, `parazit_production_fixes_test`, `parazit_funny_regression_test`, `visual_docs_test`, `ui_redesign_test` |
| `webadmin.py` syntax | PASS | `python -m py_compile services/parazit_services/webadmin.py` exit 0; public `/stats` route added but **NOT TESTED** over live HTTP |

## Environment limitations (not feature failures, not PASS)

| Check | Status | Reason |
| --- | --- | --- |
| Sphinx docs build (`-n -W`) | NOT TESTED locally | Sphinx not installed in local Python environment; CI workflow runs it |
| `tests/crash_supervisor_test.py` | BLOCKED locally | fails with `FileNotFoundError` when spawning a POSIX helper on this Windows host; not part of the release docs CI list |
| Live ET Legacy 2.86.2 staging gameplay for 4.2.0 | NOT TESTED / BLOCKED | no isolated 4.2.0 Linux module/client staging run was performed in this cycle; production services were not touched |
| 100+ map transitions | NOT TESTED / BLOCKED | long-duration isolated staging not executed |
| 60-minute, 30-bot load test | NOT TESTED / BLOCKED | long-duration isolated staging not executed |
| Physical multi-client captures of 4.2.0 features | NOT TESTED | no 4.2.0 client screenshot fabricated; `docs/images/4.2.0/*.svg` are explicitly labeled mockups |
| Physical ET 2.60b runtime | NOT TESTED | compatibility code preserved; ET Legacy 2.86.2 remains reference |
| Historical `BeginIntermission` signal 11 / exit 139 root cause | NOT CONFIRMED | production logs/backtrace not reproduced; diagnostics/guards added, no confirmed fix claimed |
| GitHub Actions PR #35 CI matrix (commit `238df43`) | PASS | all checks green: Windows MSVC x86/x64 build, Linux qagame 64-bit, Quick Test Build Linux 64-bit, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel + Apple Silicon + Universal package, glibc load tests (Debian 12, Fedora 44, Ubuntu 24.04), Android arm64/armeabi-v7a/x86/x86_64, WebAssembly cgame/game/ui, Sphinx docs (`-n -W`), and Create Release Package |

## Production safety

No connection was made to the production game server (`etserver.service`,
UDP 27960), production AI service (`parazit-ai.service`, 127.0.0.1:11434) or
the live `parazit.ro` web deployment during this local validation. Only local
repository files and local build directories were modified.

## Release recommendation

Implementation, generated configuration/docs audits and local automated tests
are green. Stable publication was **not** performed in this local session
because mandatory live staging/long-duration gates listed above are unperformed.
The branch can be pushed and validated through the existing CI matrix; stable
merge/tag/release requires those remaining gates to be executed and recorded.
