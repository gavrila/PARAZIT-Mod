# Performance report - PARAZIT-Mod 3.4.0 RC

Date: 2026-12-24

See `PARAZIT-3.4.0-Development-Reports/PERFORMANCE_BENCHMARKS.md` and `PERFORMANCE_COMPARISON_326_340.md` for full tables and limits.

- Microbenchmarks preserved: SQLite leaderboard 13.87x; 64-user totals flush 73.21x vs autocommit; hot-path mine scan 3.72x; artillery hint 6.17x; NCS validation ~3.7x. These are synthetic microbenchmarks only, not overall frame-rate claims.
- Real server comparison (same host 8 logical CPUs, ET:Legacy 2.86.2, radar, 60 s per stage, identical Omni-Bot 0.93 files/commands):
  - 16 bots: 3.2.6 CPU 0.153% vs 3.4.0 0.195%; private RAM 257.2 vs 257.1 MB; status response 2.75 vs 2.83 ms.
  - 32 bots: 3.2.6 0.738% vs 3.4.0 0.621% (-15.8%); RAM 262.9 vs 263.1 MB; response 6.58 vs 6.67 ms.
  - 48 bots: 3.2.6 1.525% vs 3.4.0 1.375% (-9.8%); RAM 268.8 vs 269.1 MB; response 11.0 vs 9.92 ms.
  - 63 bots: 3.2.6 3.031% vs 3.4.0 2.801% (-7.6%); private RAM 274.5 vs 274.4 MB (3.2.6 working set OS-trimmed to 86 MB); response 17.0 vs 16.42 ms.
  - 0 hitches, 0 bad lines, 0 reliable overflows both versions during steady 60 s samples.
- Omni-Bot 63+1 final stress: 30.1 min, 0 steady gameplay hitches, 1 map_restart hitch 1199 ms (synchronous world load), RAM end 126.9 MB.
- NOT TESTED: client FPS/frame time, server per-frame profiler, loopback network byte-rate, snapshot/bot-internal/reliable-command timing, live SQLite throughput, heap leak profiling.
