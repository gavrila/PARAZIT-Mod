# Omni-Bot stability report - PARAZIT-Mod 3.4.0

Date: 2026-12-24 (updated after all stress stages and final blocker resolution)
Source: `src/omnibot/et/g_etbot_interface.cpp`, `src/game/g_client.cpp`, `src/game/g_main.cpp`, `src/game/g_team.cpp`

## Fixes implemented

- Bounded entity/client handles: `ValidEntityIndex`, `ValidBotClient`, bounded `EntityFromHandle`/`HandleFromEntity`.
- Deferred map-goal buffer overflow no longer fatal (`G_Error`); drops extra goals with one warning; ignores null/non-MG42 entities; `SendDeferredGoals`/`UpdateGoalEntity`/`DeleteMapGoal` require `IsOmnibotLoaded()`.
- Idempotent `Bot_Interface_Init`; failed DLL load deletes ET interface; disabled init sets `omnibot_playing=0`; shutdown/init resets deferred goals, smoke-grenade and MG42 caches.
- Null-safe `Bot_Event_EntityCreated`/`Bot_Event_EntityDeleted`, index validation for queued/deleted entities; smoke cache ignores freed entries.
- Bounded console `Arguments::MaxArgs`, bounded MG42 name copies (`Q_strncpyz`, cache cap 64), zero reinforcement-timer guard in `Bot_Util_CheckForSuicide`, valid-bot target checks in event sends, AddManagedBot name/load validation, `g_maxclients` clamped to `MAX_CLIENTS`.
- Carried/managed fill bots released/rejected when Omni-Bot disabled/unloaded (`ClientConnect`, `PRZRosterFrame`), roster difficulty reset.
- `tinfo` broadcast skips Omni-Bot clients (HUD-only) and is bounded for 64-slot teams.

## Runtime validation (completed stress/testing)

- Installed Omni-Bot 0.93 runtime loaded unchanged from isolated mod `omni-bot/omnibot_et.dll` (`Omni-bot 0.93 initialized`).
- **Progressive stress (final 3.4.0 package, isolated ET:Legacy 2.86.2, `sv_maxclients 64`, radar)**:
  - Stage 8 (305 s): 8 bots + client, 34 bot kills, 0 bad/overflow, RAM 138.5 MB.
  - Stage 16 (310 s): 16 bots + client, 133 bot kills, map->oasis, 0 bad/overflow.
  - Stage 32 (307 s): 32 bots + client, 224 bot kills, map_restart + map->goldrush, 0 bad/overflow.
  - Stage 48 (309 s): 48 bots + client, 343 bot kills, map->radar, 0 bad/overflow.
  - Stage 60 (309 s): 60 bots + client, 368 bot kills, map_restart, 0 bad/overflow.
  - Stage 64 server-only (302 s): **63 bots maximum**; 64th bot refused `Could not add bot! No free slots!`; 414 bot kills, 0 bad/overflow.
  - **Final 63 bots + 1 real ET:Legacy client (1808 s / 30.1 min)**: 3066 bot kills, 959 voice events, 1 hitch 1199 ms (map_restart at 600 s; see `SERVER_HITCH_INVESTIGATION.md`), 0 bad/error lines, 0 reliable-command overflows, RAM ended 126.9 MB, CPU total 389.77 s; client stayed connected across map_restart/repopulation and re-authenticated as existing SQLite user.
- **Managed roster/disabled cleanup**: earlier isolated run (6 fill bots): `map_restart` preserved bots; `set omnibot_enable 0` + `map_restart` dropped fill bots and reported `omnibot_playing=0`; re-enabling recreated roster; clean `quit` exit 0.
- **Additional final transitions**: 8 bots preserved/re-added across `map radar`, `map goldrush`, `campaign cmpgn_northafrica`, repeated `map_restart`, and campaign oasis->battery timelimit transition; 0 bad/overflow.
- **Performance comparison**: 3.2.6 vs 3.4.0 with 16/32/48/63 Omni-Bots (60 s each) completed; 0 hitches/bad/overflow; see `PERFORMANCE_COMPARISON_326_340.md`.
- SQLite persisted bot users (`OB-Stress-*`, `CampBot-*`, `NoCapBot-*`, `Perf326/340-*` rows via bot auth/session); stats/profile rows persisted. Detailed per-bot XP progression not separately asserted.
- Disabled cleanup, deferred-goal buffer overflow, entity handle guards and client reconnect covered by `tests/omnibot_stability_test.py` (6 tests) and CTest 20/20.

## Limits

- 64th pure server-only bot limitation is engine/Omni-Bot slot behavior (`No free slots!`), accepted capacity is 63 bots + 1 real client; no engine slot limit changes made.
- Direct crash fault injection (null entity events, forced deferred-goal overflow, DLL missing/failed load) is covered by source guards/unit tests, not a separate runtime crash-fault suite.
- Per-bot XP save progression not separately asserted; bot users/persistence confirmed in SQLite snapshots.
