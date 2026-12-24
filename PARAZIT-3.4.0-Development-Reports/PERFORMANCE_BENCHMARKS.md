# Performance benchmarks - PARAZIT-Mod 3.4.0

Date: 2026-12-24 (final update)
Host: Windows, MSVC x64/x86 Release; synthetic offline microbenchmarks + real 3.2.6-vs-3.4.0 server comparison + live Omni-Bot stress sampling.

## 1. Reproducible microbenchmarks (preserved)

Commands:
```
python build-tools/benchmark_sqlite.py --output PARAZIT-3.4.0-Development-Reports/performance/sqlite_benchmark.json
build\msvc-x64\Release\parazit_hotpath_benchmark.exe --json PARAZIT-3.4.0-Development-Reports/performance/hotpath_benchmark.json
```

### SQLite (5,000 users, 20,000 match rows, 30,000 weapon rows; median)
| Operation | Baseline | Optimized | Result |
| --- | ---: | ---: | --- |
| Leaderboard top 10 (no new indexes vs covering index) | 2.7026 ms | 0.1948 ms | 13.87x faster |
| Match history last 5 (no new index vs user index) | 1.6215 ms | 0.1717 ms | ~9.4x faster |
| Weapon stats top 5 | 0.1974 ms | 0.1862 ms | ~1.06x |
| `save_player_totals` 64-user batch (autocommit vs transaction) | 623.77 ms | 8.52 ms | 73.21x faster |
| `record_match` with prune (autocommit vs transaction) | 8.99 ms | 5.52 ms | 1.63x faster |
| `record_progress_kill` (autocommit vs transaction) | 8.35 ms | 4.32 ms | 1.93x faster |
| `set_player_profile` (autocommit vs transaction) | 8.04 ms | 4.04 ms | 1.99x faster |

Raw: `performance/sqlite_benchmark.json`. `performance/performance-summary.md` has methodology.

### Server hot-path loops (`parazit_hotpath_benchmark`, synthetic 1,024 entities / 64 clients; old vs new verified equal)
| Pattern | Legacy | Optimized | Result |
| --- | ---: | ---: | --- |
| Four mine/tripmine entity scans per frame | 6.70 us | 1.80 us single pass | 3.72x faster |
| Per-client artillery hint entity scan (11 pending shells) | 14.20 us | 2.30 us cached threat list | 6.17x faster |
| NCS value validation per call | ~203.6 ns | 55.6 ns single-pass | ~3.7x faster |

Raw: `performance/hotpath_benchmark.json`. These are loop microbenchmarks, not overall frame-time claims.

## 2. Real server comparison: 3.2.6 Stable vs 3.4.0

Same host (8 logical processors), ET:Legacy 2.86.2 `etlded.exe` win-x86 loopback port 27976, map `radar`, Objective, timelimit 0, warmup 0, `g_antilag 1`, `sv_maxclients 64`, PRZAC enabled, identical unmodified Omni-Bot 0.93 files/addbot commands/team-class rotation. One 60 s sample per population after 6 s settle; bots kicked between stages; fresh isolated homes per version; no map transitions during sampling. Raw: `evidence/perf_compare_326.json`, `evidence/perf_compare_340.json`, logs `evidence/perf_compare_326.log`, `evidence/perf_compare_340.log`; details: `PERFORMANCE_COMPARISON_326_340.md`.

| Bots | Version | Server CPU % system (8 cores) | CPU s / 60 s | Working set avg (MB) | Private avg (MB) | status response avg / p95 / max (ms) | Hitches | Bad / overflow |
| ---: | --- | ---: | ---: | ---: | ---: | --- | ---: | --- |
| 16 | 3.2.6 | 0.153 | 0.73 | 141.3 | 257.2 | 2.75 / 3 / 3 | 0 | 0 / 0 |
| 16 | 3.4.0 | 0.195 | 0.94 | 138.3 | 257.1 | 2.83 / 3 / 3 | 0 | 0 / 0 |
| 32 | 3.2.6 | 0.738 | 3.55 | 151.4 | 262.9 | 6.58 / 9 / 9 | 0 | 0 / 0 |
| 32 | 3.4.0 | 0.621 | 2.98 | 146.8 | 263.1 | 6.67 / 8 / 8 | 0 | 0 / 0 |
| 48 | 3.2.6 | 1.525 | 7.33 | 161.5 | 268.8 | 11.0 / 13 / 13 | 0 | 0 / 0 |
| 48 | 3.4.0 | 1.375 | 6.61 | 157.4 | 269.1 | 9.92 / 12 / 12 | 0 | 0 / 0 |
| 63 | 3.2.6 | 3.031 | 14.58 | 86.1* | 274.5 | 17.0 / 22 / 22 | 0 | 0 / 0 |
| 63 | 3.4.0 | 2.801 | 13.47 | 167.6 | 274.4 | 16.42 / 23 / 23 | 0 | 0 / 0 |

\* 3.2.6 working set was OS-trimmed to ~86 MB at 63 bots; private committed bytes equal (274.5 vs 274.4 MB).

**Interpretation:** 3.4.0 server CPU was lower at 32/48/63 bots in these single 60 s runs (-15.8%/-9.8%/-7.6% system CPU) and essentially noise at 16 bots (+0.04 percentage points); private RAM was equal; status response similar; 0 hitches/bad/overflow both. No general performance-gain claim is made from these runs or from microbenchmarks.

## 3. Live Omni-Bot stress (3.4.0)

Final 63 bots + 1 real ET:Legacy client, 1808 s (30.1 min): 3066 bot kills, 959 voice events, 1 hitch 1199 ms (map_restart; root cause in `SERVER_HITCH_INVESTIGATION.md`), 0 bad/error lines, 0 reliable-command overflows, RAM end 126.9 MB, CPU total 389.77 s. Progressive 8/16/32/48/60 stages 5 min each, 0 bad/overflow. Full details `OMNIBOT_STRESS_TEST.md`.

## 4. Not tested / limitations

- Client FPS/frame time, HUD/menu rendering time, texture/model load time: **NOT TESTED** (no automated graphical frame profiler).
- Server per-frame processing time beyond engine `Hitch warning`/status response: **NOT TESTED** (no low-overhead per-frame export in this setup).
- Loopback network throughput/byte rates, snapshot generation timing, Omni-Bot internal processing breakdown, reliable-command per-frame timing: **NOT TESTED** as isolated metrics.
- SQLite live throughput during stress runs: not isolated; rely on separate microbenchmark and DB integrity tests.
- Memory leak heap-profiler session: **NOT TESTED**; only observed RAM over 30.1 min stress and 60 s comparisons.
- Results are local single-host; no overall 3.2.6-vs-3.4.0 frame-rate gain claimed.
