# Performance benchmarks - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Host: Windows, MSVC x64 Release; synthetic offline microbenchmarks plus live server resource sampling during Omni-Bot stress.

## Reproducible microbenchmarks

Commands:

```
python build-tools/benchmark_sqlite.py --output PARAZIT-3.4.0-Development-Reports/performance/sqlite_benchmark.json
build\msvc-x64\Release\parazit_hotpath_benchmark.exe --json PARAZIT-3.4.0-Development-Reports/performance/hotpath_benchmark.json
```

### SQLite (5,000 users, 20,000 match rows, 30,000 weapon rows; median)

| Operation | Baseline | Optimized | Result |
| --- | ---: | ---: | --- |
| Leaderboard top 10 (no new indexes vs covering index) | 2.7026 ms | 0.1948 ms | 13.87x faster |
| Match history last 5 (no new indexes vs user index) | 1.6215 ms | 0.1717 ms | ~9.4x faster |
| Weapon stats top 5 | 0.1974 ms | 0.1862 ms | ~1.06x (PK seek) |
| `save_player_totals` 64-user batch (autocommit vs transaction) | 623.77 ms | 8.52 ms | 73.21x faster |
| `record_match` with prune (autocommit vs transaction) | 8.99 ms | 5.52 ms | 1.63x faster |
| `record_progress_kill` (autocommit vs transaction) | 8.35 ms | 4.32 ms | 1.93x faster |
| `set_player_profile` (autocommit vs transaction) | 8.04 ms | 4.04 ms | 1.99x faster |

Earlier runs showed 2.98 ms -> 0.12 ms leaderboard; absolute values vary by host load. Raw data: `performance/sqlite_benchmark.json`.

### Server CPU loop patterns (`parazit_hotpath_benchmark`, synthetic 1,024 entities / 64 clients; old vs new verified equal)

| Pattern | Legacy | Optimized | Result |
| --- | ---: | ---: | --- |
| Four mine/tripmine entity scans per frame | 6.70 us | 1.80 us single pass | 3.72x faster |
| Per-client artillery hint entity scan (11 pending shells) | 14.20 us | 2.30 us cached threat list | 6.17x faster |
| NCS value validation per call | ~203.6 ns (`snprintf` prefix) | 55.6 ns single-pass check | ~3.7x faster |

Raw data: `performance/hotpath_benchmark.json`; methodology and NOT TESTED axes: `performance/performance-summary.md`.

## Live stress resource sampling (Omni-Bot stages)

`Run-OmniBotStress.ps1` samples every 10 s during each stage: process CPU % (normalized to logical cores), CPU seconds, working set/private RAM, `status` server CPU/avg response, hitch warnings/max hitch ms, kills/bot kills/voice events, bad/error lines, reliable overflow count (`length exceeds 1022`), and physical adapter bytes/sec. Raw per-sample data: `build/runtime-mandatory-340/evidence/omnibot_stress_metrics.jsonl`; per-stage summaries in `OMNIBOT_STRESS_TEST.md`.

Representative completed stages:
- Stage 8 (8 bots): CPU ~0.3%, RAM ~138 MB, 34 bot kills, 12 voice events, 0 bad/overflow lines.
- Stage 16 (16 bots): 133 bot kills, 40 voice events, map change to oasis, RAM ~145.8 MB, CPU ~0.9% near end, max hitch 1014 ms (map change), 0 bad/overflow.
- Stage 32 (32 bots): 224 bot kills, map_restart + map change to goldrush + repopulation, RAM ~156 MB, CPU ~2.2%, max hitch 1354 ms, 0 bad/overflow.
- Later stages (48/60/64/final 63+1) recorded in `OMNIBOT_STRESS_TEST.md`.

## Not tested / limitations (no overall gain claimed)

- Client FPS/frame time, HUD/menu rendering time, texture/model load time: **NOT TESTED** (no automated graphical frame profiler).
- Full server tick/frame processing time under profiler (beyond engine `Hitch warning`/`avg response time` and CPU sampling): **NOT TESTED**.
- Server/client network throughput and latency profiling (packet loss injection, byte-rate per client): **NOT TESTED**; only system adapter byte-rate sampling during stress was collected.
- Snapshot generation, reliable command processing per-frame timings and Omni-Bot internal processing time: **NOT TESTED** as isolated profiler measurements.
- Direct 3.2.6 Stable vs 3.4.0 live server/client FPS/RAM comparison: **NOT TESTED** in this session (installed 3.2.6 stable environment was not modified; separate controlled benchmark run not executed).
- Memory leak conclusion: **NOT TESTED** beyond observed RAM during stress stages; no heap profiler session.
- The reported speedups are microbenchmark/loop-pattern results and must not be interpreted as an overall game frame-time gain claim.
