# Real server performance comparison: PARAZIT 3.2.6 Stable vs 3.4.0

Date: 2026-12-24
Hardware: same Windows host (8 logical processors), NVIDIA GTX 970 host; dedicated ET:Legacy 2.86.2 `etlded.exe` win-x86 on loopback port 27976.
Map/settings: `radar`, Objective, `g_doWarmup 0`, `g_warmup 0`, timelimit 0, `g_antilag 1`, `sv_maxclients 64`, PRZAC enabled, Omni-Bot 0.93 with identical bot add commands/team/class rotation and identical unmodified Omni-Bot files.
Runs: one 60 s steady-state sample per population (16, 32, 48, 63 Omni-Bot bots), after population settled 6 s; bots kicked between stages; no map changes during sampling. 3.2.6 used installed `parazit-3.2.6.pk3` + `qagame_mp_x86.dll` + PRZAC/mapscripts/antirush/Omni-Bot staged unchanged in isolated `perf-326-server-home`; 3.4.0 used final package `parazit-3.4.0.pk3` + `qagame_mp_x86.dll` + same staged files in `perf-340-server-home`.
Raw data: `evidence/perf_compare_326.json`, `evidence/perf_compare_340.json`, logs `evidence/perf_compare_326.log`, `evidence/perf_compare_340.log`. Runner: `build/runtime-mandatory-340/perf_compare.ps1`.

## Server metrics (60 s each, 1 s process samples, status every 5 s)

| Bots | Version | CPU % of 8 logical cores | CPU seconds | Working set avg / max (MB) | Private avg / max (MB) | status avg response avg / p95 / max (ms) | Bot kills | Hitches | Bad / overflow |
| ---: | --- | ---: | ---: | --- | --- | --- | ---: | ---: | --- |
| 16 | 3.2.6 | 0.153% | 0.73 | 141.3 / 141.7 | 257.2 / 257.2 | 2.75 / 3 / 3 | 29 | 0 | 0 / 0 |
| 16 | 3.4.0 | 0.195% | 0.94 | 138.3 / 138.5 | 257.1 / 257.2 | 2.83 / 3 / 3 | 24 | 0 | 0 / 0 |
| 32 | 3.2.6 | 0.738% | 3.55 | 151.4 / 151.7 | 262.9 / 263.0 | 6.58 / 9 / 9 | 24 | 0 | 0 / 0 |
| 32 | 3.4.0 | 0.621% | 2.98 | 146.8 / 147.4 | 263.1 / 263.1 | 6.67 / 8 / 8 | 41 | 0 | 0 / 0 |
| 48 | 3.2.6 | 1.525% | 7.33 | 161.5 / 161.7 | 268.8 / 268.9 | 11.0 / 13 / 13 | 105 | 0 | 0 / 0 |
| 48 | 3.4.0 | 1.375% | 6.61 | 157.4 / 158.8 | 269.1 / 269.3 | 9.92 / 12 / 12 | 90 | 0 | 0 / 0 |
| 63 | 3.2.6 | 3.031% | 14.58 | 86.1 / 86.4* | 274.5 / 274.9 | 17.0 / 22 / 22 | 124 | 0 | 0 / 0 |
| 63 | 3.4.0 | 2.801% | 13.47 | 167.6 / 169.3 | 274.4 / 275.1 | 16.42 / 23 / 23 | 136 | 0 | 0 / 0 |

\* 3.2.6 working set dropped to ~86 MB at 63 bots (OS trimmed working set); private bytes remained 274.5 MB vs 274.4 MB for 3.4.0, so the working-set difference at 63 bots is OS trimming rather than lower committed memory. Database file size at end: 3.2.6 122-131 KB; 3.4.0 184-193 KB (additional schema/indexes).

## Interpretation (no overall performance-gain claim from microbenchmarks)

- Steady-state server CPU was lower for 3.4.0 at 32/48/63 bots in these 60 s runs (-15.8%, -9.8%, -7.6% system CPU) and slightly higher at 16 bots (+0.04 percentage points absolute; sub-1 CPU-second noise). Private committed memory was effectively identical across populations; status response times were similar. Both versions produced 0 hitches, 0 bad lines and 0 reliable overflows during steady-state samples.
- Bot kill counts differ due to AI randomness/layout and are reported as activity context, not a performance score.
- These results are single 60 s runs without a connected client, profiler, packet capture or frame-time instrumentation; they do not establish a general 3.4.0 performance gain. Existing synthetic microbenchmark improvements (SQLite indexes/transactions, server hot-path loops, NCS validation) remain separately recorded in `PERFORMANCE_BENCHMARKS.md`.

## Not measured / limitations

- Server per-frame processing time beyond engine `Hitch warning` and status response time: NOT TESTED (engine has no low-overhead per-frame export in this setup).
- Client FPS/frame time, snapshot processing, Omni-Bot internal processing breakdown, reliable-command processing timing and loopback network byte-rate: NOT TESTED; no per-process loopback packet telemetry/profiler in this environment. (Client visual/functional validation and 63+1 stress are separate passes.)
- SQLite live throughput during these 60 s runs was not isolated; use the existing SQLite microbenchmark and DB integrity results separately.
- Memory leak conclusion: NOT TESTED beyond observed stable private bytes across 60 s samples and earlier 30.1 min stress (RAM ended 126.9 MB).
