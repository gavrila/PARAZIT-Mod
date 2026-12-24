# SQLite performance comparison (Profile 2.0 / 3.4.0)

Script: `build-tools/benchmark_sqlite.py`
Raw JSON: `sqlite_benchmark.json`

Dataset: synthetic SQLite database with 5,000 users, 5,000 player stats rows, 20,000 match history rows, 30,000 weapon-stat rows and privacy masks. Median of repeated query executions, database layer only (not full game frame time).

| Query | Without new indexes | With new indexes | Change |
| --- | ---: | ---: | ---: |
| Leaderboard top 10 (kills, privacy-filtered) | 2.9805 ms | 0.119 ms | ~25.05x faster |
| Match history last 5 for one user | 1.2384 ms | 0.1024 ms | ~12.1x faster |
| Weapon stats top 5 for one user | 0.1013 ms | 0.0985 ms | ~1.03x (already primary-key seek) |

Query plan changed from `SCAN player_stats` + temp B-tree sort to `SEARCH player_stats USING COVERING INDEX idx_player_stats_leaders`.

No before/after measurements were performed for client rendering, menu frame time, memory, network traffic or download performance; those remain NOT TESTED.
