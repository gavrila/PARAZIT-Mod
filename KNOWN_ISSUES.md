# Known issues / validation status — PARAZIT-Mod 4.2.1 (development)

4.2.1 is an unreleased development branch (`parazit-4.2.1-stability-development`,
`releaseChannel = experimental`, `buildRelease = disable`). Do not publish Stable.

- **Release source provenance is REVIEW REQUIRED**, not CLEARED: the upstream
  Omni-Bot `License.txt` is heading-only. A collaborator redistribution
  statement (issue #33) and the ET:Legacy GPLv3 interface lineage are recorded
  in `docs/LICENSING.md`, but the exact PARAZIT import revision and the
  source-modification pull-request condition remain unresolved. Stable
  publication is blocked until the maintainer decides on this gate.
- **Live CPU/RSS and network profiling for 4.2.1 are NOT measured.** No
  performance-modifying change was made; optimisation claims remain unverified.
- **Funny Bot AI chat** stays intentionally limited to the verified catalog
  facts plus constrained role selection (see the 4.1.0 notes below); free-form
  LLM chat is not enabled.
- The optional levelshot/briefing artwork is shipped as a separate PK3; the
  local development `parazit-4.2.0.pk3` name is legacy packaging and the
  running modules report `mod_version 4.2.1`.

## Completed validation for 4.2.1 (evidence in `TEST_REPORT_4.2.1.md`)

- Windows x86 release build of `qagame`/`cgame`/`ui` after the last hardening
  commits: PASS. Windows x64 and all other platforms: green Multi-Platform CI.
- Isolated 12-bot Omni-Bot 0.93 stability run (real ET:Legacy 2.86.2 server +
  client, loopback): 16 min 26 s, radar -> oasis -> goldrush, a `map_restart`
  and a full server restart; `omnibot_playing` stayed 12, no crash/fatal error,
  SQLite `quick_check=ok` preserved. Bot revive/construct/objective/capture
  activity observed in the games log.
- License gate CRLF portability fix; `--release` still blocks on provenance.

---

# Known issues — PARAZIT-Mod 4.1.0 (historical)

- **Free-form AI chat is not safe** and remains intentionally disabled.
  Windows/Debian tests found Romanian/Hungarian grammar failures, partial
  Polish and invented game/command facts; assistant uses verified generated
  catalog facts plus constrained A-F role selection only.
- **Ollama 4B model capacity on the validation host:** a repeated warm prompt
  returned a valid letter in 0.85-1.38 s, but cold loading (~30-69 s) and a
  fresh uncached prompt (~30 s prompt reprocessing) exceeded the 15-second
  deadline. In-game fallback failed closed to the deterministic unknown answer
  without affecting the server; mock tests and the primary llama.cpp restart
  path pass. Use a small/warm model or the primary runtime on slower CPUs.
- **Assisted HUD wordmark texture** remains the approved tricolor text fallback;
  the distressed texture is not packaged yet. Real-client aspect-ratio visual
  review is still a release gate.
- **ET Legacy 2.86.2** start-up exited code 11 on the validation host (also
  with empty directories/old staging); ET 2.60b native was used for 12-bot
  runtime validation. Historical 4.0.5 ET Legacy evidence remains historical.
- **Windows-runnable tests:** `crash_supervisor_test.py` is POSIX-only and not
  applicable on Windows. Camera/audio/manual gameplay checks require evidence
  not yet produced for the 4.1.0 candidate; do not mark them PASS.
- **Release gates:** the final 15-minute/two-map-change 12-bot run and local
  automated/local runtime checks passed (904.4 s, 41/45 strict steady-state
  samples, 0 fatal errors, two real map transitions). Exact-candidate CI,
  audible audio/full aspect-ratio visual review, approved distressed wordmark
  texture, physical i7-3770/Debian 13 game-runtime staging and release
  packaging remain open, so 4.1.0 stays experimental/unreleased.

---

# Known issues / validation status - PARAZIT-Mod 4.0.0 Stable

Updated: 2026-12-26
Verdict: **4.0.0 STABLE RELEASE** (project-owner authorized)

## Release status

PARAZIT-Mod **4.0.0 Stable** is the authorized stable release (`project/info.db`: `versionMajor = 4`, `versionMinor = 0`, `versionPoint = 0`, `releaseChannel = stable`, `buildRelease = enable`). The original **3.2.6 Stable** release, original 3.2.6 menus/UI/assets, PARAZIT-Clan branding and the production server remain preserved and were not modified. The historical **v4.0.0-rc2** prerelease and its documentation remain preserved in GitHub Releases.

The official `Build and Release` workflow builds the exact `v4.0.0` tag for all supported platforms, verifies `SHA256SUMS.txt`, publishes 4.0.0 Stable as **Latest** with **Draft=false** and **Prerelease=false**, verifies the published assets, and synchronizes the GitHub Wiki.

## Completed validation evidence (PASS)

- **CI build matrix**: pull request #29 CI at `f0879e3` passed 25/25 reported checks / 33/33 jobs across all five workflows: Sphinx documentation with warnings-as-errors, Quick Linux x64 with ThreadSanitizer + ASan/LSan/UBSan + native POSIX libcurl loopback, Quick Mixed Platforms, Multi-Platform Windows x86/x64, Linux x86/x64/i386/ARM64, Alpine musl x64, macOS Intel/Apple Silicon universal, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks and release package assembly.
- **Local automated suites**: Windows MSVC x64 Release CTest 26/26; Python discovery 78 pass / 1 known Windows environment error (79 total; `crash_supervisor_test.py` requires `systemd-analyze` which is unavailable on Windows); configuration generators 453 server CVARs (401 configurable), 534 client registrations (499 names), 87 PRZAC rules and 1564 CVAR history records; original 3.2.6 UI verification 7/7 (46/46 UI files and exact `ui_main.cpp`).
- **Isolated runtime validation (loopback only)**: client 121-125 FPS; server frame timing avg 50.00 ms / p95 56 ms / p99 60 ms; progressive Omni-Bot stress through 64 connected clients (63 Omni-Bots + 1 real client); UDP traffic profile; memory stability across three `map_restart` cycles; clean 480 s packet-fault soak (30 Omni-Bots + 1 real client, 3% loss + 5% reorder / 40 ms, round end and map reload under faults, 0 bad lines); moving-target and lean hit registration modes 4/5/6; manual weapon-fire destructible prop; ET 2.60b capability-less spawn; objective-driven campaign `radar -> oasis -> goldrush -> radar`; hitmarker/headshot/spectator visuals; PRZAC log/evidence retention, malformed-network fuzz and protocol-aware authenticated fuzz; Live Web Admin 600 s HTTPS soak (23,929/23,929 HTTP 200, 0 errors); Discord Python companion loopback HTTP/HTTPS delivery (including `Retry-After` retry, mention suppression, native-event skip and secret redaction) and invalid-URL external HTTPS probe (HTTP 404, no retry, URL redacted); upgrade/rollback/DB integrity matrix preserving existing users/stats/profiles/history with `quick_check=ok`; campaign XP/statistics/restart persistence (`xp_total 0->20->35->65`); 270 s latency+jitter+loss+reorder impairment; 390 s 63 Omni-Bots + 1 real client stress including round-end and map reload.
- **Windows MSVC AddressSanitizer runtime validation (post-fix run 0 findings; formal gate waived)**: instrumented x86 `qagame`/`cgame`/`ui` modules (MSVC 19.52.37025, `/fsanitize=address`, dynamic ASan runtime) were run in isolated ET:Legacy. The pre-fix run found a genuine **heap-use-after-free** in `CustomCommandDB::~CustomCommandDB()` (`src/game/CustomCommandDB.cpp`): static destruction destroyed `cmd::registry` before `customCommandDB` accessed it. Fixed by defining `customCommandDB` after `cmd::registry` in `src/game/static.cpp` and removing the out-of-order definition from `CustomCommandDB.cpp`. The post-fix isolated runtime exercised a real client connection, 8 Omni-Bots, combat, `map_restart`, `oasis`/`goldrush` map changes, client reconnect, clean RCON shutdown and restart with existing SQLite databases; captured server/client stderr logs contained **0 AddressSanitizer findings** (`build/runtime-asan-runtime-400/evidence/result.json`). The harness aggregate still reported missing module-enumeration output and log-marker evidence checks; therefore full formal sanitizer evidence completion is recorded as waived and never as a complete PASS. Sanitizer-instrumented binaries and PDBs are excluded from production packages.

## Waived by project owner / NOT TESTED (not PASS)

The project owner explicitly authorized the 4.0.0 Stable release and waived all remaining external/manual validation requirements. These items are **WAIVED BY PROJECT OWNER / NOT TESTED** and are not release blockers:

1. **Linux/macOS gameplay runtime**: no local Linux/macOS/WSL/VM/Docker/QEMU environment is available; CI validates cross-builds, load checks, sanitizers and POSIX libcurl loopback tests, not ET gameplay.
2. **Successful external Python Discord webhook delivery**: loopback HTTP/HTTPS delivery, native Windows live delivery and invalid-URL HTTPS reachability probe passed; a valid external Python webhook credential is unavailable.
3. **Dedicated heap profiler / leak-free proof**: Windows Performance Toolkit `wpr -start Heap` returned `Access is denied` (privileged trace session); `umdh`, `gflags`, `procdump`, `drstrace`, `heaptrack` and `valgrind` are unavailable. ASan/LSan CI and process memory stability remain the available evidence with no leak-free claim.
4. **Manual human campaign playthrough on every map**: automated objective-driven real-client/Lua harness validation passed; no human playthrough was performed.
5. **Production deployment / long production soak**: isolated 600 s Web Admin HTTPS soak and local soaks passed; production server was not modified or soak-tested.
6. **External WAN fault testing**: loopback fault, latency, jitter, loss and reorder tests passed; real internet/WAN testing was not performed.
7. **Full formal Windows sanitizer coverage and any remaining incomplete runtime tests**: pre-fix defect fixed and post-fix ASan run captured 0 findings; complete harness instrumentation/evidence matrix and any other incomplete runtime tests are waived by the project owner.
8. **Windows sanitizer runtime binaries**: never distributed in production packages; they are isolated test artifacts only.

## Notes / command usage

- Original 3.2.6 Stable menus/assets (`pak/ui/*`, `src/ui/ui_main.cpp`) remain unchanged and are protected by the UI regression test.
- Roadmap status/competitive commands are client console/keybind commands handled server-side by `parazit_roadmap.cpp`; use a leading `/` in the ET console or a key bind. `maprate` is the console-safe rating alias because `rate` collides with the ET client network cvar.
- All new gameplay/competitive/service switches default off and classic gameplay is preserved when disabled.
- See `DISCORD_LIVE_VALIDATION.md`, `PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md`, `PARAZIT-4.0.0-Development-Reports/EXTENDED_VALIDATION.md`, `docs/ROADMAP_FEATURES.md`, `docs/SERVER_MANAGEMENT.md` and `PARAZIT-4.0.0-Development-Reports/IMPLEMENTATION_REPORT.md`.
- Public 4.0.0 documentation visuals are in `docs/images/4.0.0/{benchmarks,screenshots}/` with measured source data in `docs/images/4.0.0/benchmarks/source_data.json` and capture provenance in `docs/images/4.0.0/screenshots/SOURCES.md`; 7 charts and 23 authentic screenshots are preserved.
