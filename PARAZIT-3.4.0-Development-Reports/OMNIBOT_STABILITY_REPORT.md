# Omni-Bot stability report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Source: `src/omnibot/et/g_etbot_interface.cpp`, `src/game/g_client.cpp`, `src/game/g_main.cpp`, `src/game/g_team.cpp`

## Fixes implemented

- Bounded entity/client handles: `ValidEntityIndex`, `ValidBotClient`, bounded `EntityFromHandle`/`HandleFromEntity`.
- Deferred map-goal buffer overflow no longer calls fatal `G_Error`; drops extra goals with one warning; ignores null/non-MG42 entities; `SendDeferredGoals`/`UpdateGoalEntity`/`DeleteMapGoal` require `IsOmnibotLoaded()`.
- Idempotent `Bot_Interface_Init`; failed DLL load deletes ET interface; disabled init sets `omnibot_playing=0`; shutdown/init handles reset deferred goals, smoke-grenade and MG42 caches.
- Null-safe `Bot_Event_EntityCreated`/`Bot_Event_EntityDeleted`, index validation for queued/deleted entities; smoke cache ignores freed entries.
- Bounded console `Arguments::MaxArgs`, bounded MG42 name copies (`Q_strncpyz`, cache cap 64), zero reinforcement-timer guard in `Bot_Util_CheckForSuicide`, valid-bot target checks in event sends, AddManagedBot name/load validation, `g_maxclients` clamped to `MAX_CLIENTS`.
- Carried/managed fill bots released or rejected when Omni-Bot disabled/unloaded (`ClientConnect`, `PRZRosterFrame`), roster difficulty reset.
- `tinfo` broadcast skips Omni-Bot clients (HUD-only) and is bounded for 64-slot teams.

## Runtime validation

- Installed Omni-Bot 0.93 runtime loaded from isolated `parazit/omni-bot/omnibot_et.dll`: `Omni-bot 0.93 initialized`.
- Managed roster `g_parazitBotTarget 6` added `PRZ-Fill-00..` bots; `map_restart` preserved bots; `set omnibot_enable 0` + `map_restart` dropped fill bots and reported `omnibot_playing=0`; re-enabling worked; clean `quit` exit 0 (earlier isolated run `runtime-omni-bot-stress.md` and current `OMNIBOT_STRESS_TEST.md`).
- Live Omni-Bot 0.93 in current isolated server ran active multi-stage combat: bots killed each other and the real client, used voice commands, destroyed objectives (`Axis team has destroyed the Allied Command Post!`), resurrected/respawned across `map_restart`.
- Live Omni-Bot stress stages show `bad=0`, `reliable_overflows=0`, no crashes; see `OMNIBOT_STRESS_TEST.md` and `evidence/omnibot_stress_*`.
- Disabled cleanup, deferred-goal buffer overflow, entity handle guards and client reconnect covered by `tests/omnibot_stability_test.py` (6 tests) and CTest 20/20.

## Limits

- Direct fault injection (null entity events, forced deferred-goal overflow, DLL missing/failed load) is covered by source guards/unit tests, not a separate runtime crash-fault suite.
- Bot XP persistence uses SQLite bot users (`OB-Stress-*` persisted as users; `player_stats`/match rows only written when stats/XP conditions apply); detailed per-bot XP save progression not separately asserted.
- Live Omni-Bot stress duration/population results are recorded in `OMNIBOT_STRESS_TEST.md`; stages still running at time of writing are updated there.
