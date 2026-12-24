# Server hitch investigation - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Evidence: `build/runtime-mandatory-340/evidence/server-etlegacy-final63.log`, `omnibot_stress_run.log`, `stage*-console.txt`

## Reported event

The final 63 Omni-Bot bots + 1 real ET:Legacy client stage (1808 s / 30.1 min) recorded one `Hitch warning: 1199 msec frame time`.

## Full log correlation

All hitch warnings in the final63 server log and the preceding server event:

| Server time (ms) | Hitch (ms) | Preceding event | Category |
| ---: | ---: | --- | --- |
| 300 | 775 | Startup immediately after `Game Initialization`, SQLite open, PRZAC init, Omni-Bot 0.93 init and map/objectives load | Startup world load / engine |
| 1056300 | 1014 | Rcon `map` at 1056300 (100 ms earlier) | Map transition / engine synchronous world load |
| 1368950 | 964 | Rcon `map_restart` at 1368950 | Map transition / engine synchronous world load |
| 1459550 | 1354 | Rcon `map` at 1459550 | Map transition / engine synchronous world load |
| 1692700 | 1185 | Rcon `map` at 1692700 | Map transition / engine synchronous world load |
| 1992100 | 1071 | Rcon `map_restart` at 1992100 | Map transition / engine synchronous world load |
| 2452500 | 1235 | Rcon `map_restart` at 2452500 | Map transition / engine synchronous world load |
| **3256850** | **1199** | **Rcon `map_restart` at 3256850 (100 ms earlier)** | **Map transition / engine synchronous world load** |
| 4456350 | 1730 | Next stress stage startup (`Game Initialization` -> SQLite open -> Omni-Bot init -> map load) | Startup world load / engine |

- **Zero** hitch warnings occurred during steady-state gameplay; the stage run log shows `hitches=0` for every sample before the scheduled `map_restart`, and `hitches=1` appears only in samples after the `map_restart` at t≈600 s (`max_hitch=1199ms`).
- Every >900 ms hitch is followed within the log by synchronous `SV_SpawnServer`/game initialization work: map entities/bsp load, SQLite database open, PRZAC server initialization/rules load, Omni-Bot 0.93 initialization, waypoint load and goal load. Steady-state SQLite writes are separately flushed/transactional (`flushPlayerStatistics` every 10 s; benchmarked transactions) and did not coincide with any hitch.
- No entity-processing, network-processing, filesystem, reliable-command or crash/error lines coincide with the 1199 ms hitch.

## Root cause

The 1199 ms hitch was caused by the engine's synchronous `map_restart`/map world load, which blocks the server main loop while reloading the map and game module state, including SQLite open, PRZAC initialization and Omni-Bot map/goal loading. It is a deterministic map-transition cost of the ET/ET:Legacy dedicated engine, not a steady-state gameplay defect in PARAZIT 3.4.0. The same behavior is seen on startup and every direct map load in the logs. No source workaround was introduced (e.g., async map loading is an engine feature and not part of this mod); changing engine behavior was out of scope and would not be safe.

## Stress validity

No source changes were made as a result of this investigation. The 30.1 min final 63+1 stress run remains valid. The 1199 ms event is recorded as a map_restart transition hitch, not a gameplay-loop hitch; the 64-slot capacity is accepted as 63 Omni-Bot bots + 1 real client (the 64th server-only bot is refused by the engine/Omni-Bot with `Could not add bot! No free slots!`; see `OMNIBOT_STRESS_TEST.md`).
