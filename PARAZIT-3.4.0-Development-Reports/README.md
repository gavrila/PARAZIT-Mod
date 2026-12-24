# PARAZIT-Mod 3.4.0 Development Reports

Date: 2026-12-24
Branch: `parazit-3.4.0-development` (local development only; not pushed, not published)
Baseline: `a0bf517` plus the stability/performance/Omni-Bot change set (see `git log`)

## Summary

- Windows x64 and x86 Release builds PASS; CTest **20/20** PASS on both architectures (includes `parazit_ncs_transport`, `parazit_stability_rules`, `parazit_tinfo_rules`).
- Python discovery: **53 tests, 52 pass**; the only error is the known Windows environment blocker in `crash_supervisor_test.py` (`systemd-analyze` missing). Focused guards pass: stability 33, Omni-Bot 6, hot-path 5, configuration 5, combat media 15, debriefing 5, profile menu 6, UI 9.
- Performance: SQLite leaderboard 2.70 ms -> 0.19 ms (13.87x); 64-player totals flush 623.77 ms -> 8.52 ms (73.21x) vs autocommit; server hot-path microbenchmarks 3.7x (explosive counters), 6.2x (artillery hint cache), ~3.7x (NCS validation). See `performance/performance-summary.md`.
- Isolated ET:Legacy dedicated server: Omni-Bot 0.93 loaded; managed fill bots, `map_restart`, disable cleanup (`omnibot_playing=0`, no fill bots), re-enable, **60 bots in 64 slots**, stress `map_restart`, map change to `radar`, clean quit exit 0; zero reliable-command overflow lines.
- Stress exposed a real 64-slot bug (`tinfo` > 1022 bytes for a 60-player team); fixed with bounded legacy prefix and `parazit_tinfo=1` `tinfo2` chunking.
- Local final package `build/release-3.4.0-final`: PK3 363 files, zip integrity OK, no private/runtime files; SHA-256 recorded in `validation/build-and-test-results.md`.
- No release or GitHub push was performed; publication remains blocked until explicit maintainer approval and the remaining runtime/platform gates.

## Report files

- [feature-status.md](feature-status.md) - requirement status register (IMPLEMENTED / VALIDATED / FAILED / BLOCKED / NOT TESTED)
- [validation/build-and-test-results.md](validation/build-and-test-results.md) - builds, tests, package hashes and module SHA-256
- [validation/runtime-server-startup.md](validation/runtime-server-startup.md) - isolated server startup and SQLite migration evidence
- [validation/runtime-omni-bot-stress.md](validation/runtime-omni-bot-stress.md) - Omni-Bot lifecycle, map_restart, 64-slot stress and tinfo fix evidence
- [validation/runtime-omni-bot-stress-excerpt.log](validation/runtime-omni-bot-stress-excerpt.log) - sanitized server log excerpt
- [validation/server-startup-excerpt.log](validation/server-startup-excerpt.log) - sanitized startup log excerpt
- [performance/performance-summary.md](performance/performance-summary.md) - SQLite read/write and server hot-path benchmark results
- [performance/sqlite_benchmark.json](performance/sqlite_benchmark.json) - raw SQLite benchmark data
- [performance/hotpath_benchmark.json](performance/hotpath_benchmark.json) - raw hot-path microbenchmark data
- [stability-performance-audit.md](stability-performance-audit.md) - upstream Xmod `dev-265` comparison and audit limits

## Blockers and limitations

1. **Graphical client runtime / screenshots / `vid_restart` / hitbox visuals**: ET:Legacy graphical client loaded renderer and UI module without menu/module errors, but unattended `+connect` stalled at server-address resolution; live menu walkthrough, client `tinfo2` reception, `vid_restart`/reconnect and in-game hitbox visual validation are NOT TESTED. No pass is claimed.
2. **Other platforms**: only Windows x86/x64 were built locally. Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android and WASM require CI or locally unavailable toolchains; workflows include the new test lists.
3. **`crash_supervisor_test`**: needs `systemd-analyze`, unavailable on Windows.
4. **Publication**: no 3.4.0 release was published, tagged or pushed; explicit maintainer authorization is still required.
