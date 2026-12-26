# Performance measurements (PARAZIT-Mod 3.4.0 development)

Date: 2026-12-24
Host: Windows, MSVC Release x64 build
Raw data: `sqlite_benchmark.json`, `hotpath_benchmark.json`

All numbers below are local microbenchmarks on synthetic data. They measure the
changed database and CPU loop patterns only, not full server or client frame time.
Run-to-run variance applies; medians are reported.

## SQLite read queries

Script: `python build-tools/benchmark_sqlite.py --output PARAZIT-3.4.0-Development-Reports/performance/sqlite_benchmark.json`

Dataset: 5,000 users, 5,000 player stats rows, 20,000 match history rows, 30,000 weapon-stat rows.

| Query | Without new indexes | With new indexes | Change |
| --- | ---: | ---: | ---: |
| Leaderboard top 10 (kills, privacy-filtered) | 2.7026 ms | 0.1948 ms | 13.87x faster |
| Match history last 5 for one user | 1.6215 ms | 0.1717 ms | ~9.4x faster |
| Weapon stats top 5 for one user | 0.1974 ms | 0.1862 ms | ~1.06x (primary-key seek) |

The leaderboard plan changed from `SCAN player_stats` plus temp B-tree sort to
`SEARCH player_stats USING COVERING INDEX idx_player_stats_leaders`.
Earlier runs of the same script showed 2.98 ms -> 0.12 ms; absolute values vary by host load.

## SQLite write transactions

Same script, production default journal settings (`synchronous=FULL`, rollback
journal), comparing the production transaction pattern with the same statements
executed as per-statement autocommit baseline.

| Write operation | Autocommit baseline | Transaction | Change |
| --- | ---: | ---: | ---: |
| `save_player_totals` batch of 64 users | 623.77 ms | 8.52 ms | 73.21x faster |
| `record_match` (insert + records + history prune) | 8.99 ms | 5.52 ms | 1.63x faster |
| `record_progress_kill` (pair + progress upsert) | 8.35 ms | 4.32 ms | 1.93x faster |
| `set_player_profile` (cosmetics + privacy upsert) | 8.04 ms | 4.04 ms | 1.99x faster |

## Server hot-path CPU loops

Target: `parazit_hotpath_benchmark` (Release, built from `tests/parazit_hotpath_benchmark.cpp`).
Synthetic map-sized set: 1,024 entities (mixed live/inactive, mines, gas mines,
tripmines, bombs and 11 pending artillery shells) and 64 clients. Both old and
new implementations are verified to produce identical results before timing.

| Pattern | Legacy | Optimized | Change |
| --- | ---: | ---: | ---: |
| Four team mine/tripmine entity scans per frame | 6.70 us | 1.80 us (single pass `G_CountTeamExplosives`) | 3.72x faster |
| Per-client artillery hint scan (64 clients) | 14.20 us | 2.30 us (once-per-frame threat cache + `ArtilleryThreatNear`) | 6.17x faster |
| NCS value validation (one call) | ~203.6 ns (snprintf prefix) | 55.6 ns (single-pass length/control check) | ~3.7x faster |

The legacy artillery loop exits early when a client is already in a valid
warning zone, so the speedup depends on shell placement; 6x is the measured case
with 11 pending shells. The speedup grows when fewer clients are in-zone.

## Not measured (NOT TESTED)

- Full server frame time, hitbox/trace throughput and 64-player tick CPU profile under a profiler: NOT TESTED (no profiler capture/debug-symbol runtime session in this environment).
- Client rendering, HUD/menu frame time, texture/model load time and GPU performance: NOT TESTED (no automated graphical benchmarking; visual client walkthrough remains blocked).
- Memory usage, entity budget peak and SQLite database file/WAL growth: NOT TESTED as a timed benchmark (entity budget behavior is covered by source/unit guards only).
- Network throughput/latency, download time and NCS burst wire timing: NOT TESTED end-to-end (transport correctness covered by unit guards; dedicated server runtime test used loopback bots only).
