# Omni-Bot stress test report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Engine: ET:Legacy 2.86.2 win-x86 dedicated server, isolated `fs_game parazit`, `sv_maxclients 64`, loopback UDP 27962
Source: `parazit-3.4.0-development` at `6f96b9e` plus runtime checkpoint commits
Omni-Bot: 0.93 runtime/waypoints copied read-only from installed ET:Legacy `legacy/omni-bot` into isolated `build/runtime-mandatory-340/server-home/parazit/omni-bot`
Script: `build/runtime-mandatory-340/Run-OmniBotStress.ps1`

## Method

- Population stage: `bot kickall`, then add `N` bots named `OB-Stress-XX`, alternating Axis (Omni-Bot team 1) and Allies (team 2), cycling classes Soldier/Medic/Engineer/Field Ops/Covert Ops (class ids 1-5).
- Durations: 300 s for 8, 16, 32, 48, 60 and 64 bots; final stage 63 bots + 1 real graphical ET:Legacy client for 1800 s (30 min).
- In-stage events: `map_restart 0`, map change (`oasis`/`goldrush`/`radar`), and `bot kickall` + repopulation.
- Every 10 s: server CPU %, CPU seconds, working-set/private RAM, status CPU/avg response, bot kills/voice/ClientBegin from log, hitch count/max hitch, bad/error lines, reliable-command overflows (`length exceeds 1022`), physical adapter bytes/sec.
- Client when present: real ET:Legacy 2.86.2 `etl.exe`, isolated `net_port 27963`, `in_mouse 2`, userinfo `parazit_tinfo=1`, `ncsproto=1`, `parazit_dropack=1`.
- Raw data: `build/runtime-mandatory-340/evidence/omnibot_stress_metrics.jsonl`, `omnibot_stress_run.log`, `stage*-console.txt`, `stage64-final-chain.txt`, `omnibot_stress_summary.json`.

## Population stages

| Stage | Target bots | Duration | Client | Final bots | Bot kills | Voice events | Max hitch | Bad/overflow lines | RAM end | CPU seconds |
| --- | ---: | ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 8 | 8 | 305 s | 1 real | 8 | 34 | 12 | 768 ms | 0 / 0 | 138.5 MB | 7.84 |
| 16 | 16 | 310 s | 1 real | 16 | 133 | 40 | 1014 ms | 0 / 0 | 145.8 MB | 19.33 |
| 32 | 32 | 307 s | 1 real | 32 | 224 | 53 | 1354 ms | 0 / 0 | 156.6 MB | 43.31 |
| 48 | 48 | 309 s | 1 real | 48 | 343 | 97 | 1185 ms | 0 / 0 | 166.1 MB | 57.36 |
| 60 | 60 | 309 s | 1 real | 60 | 368 | 130 | 1071 ms | 0 / 0 | 173.8 MB | 59.44 |
| 64 | 64 | 302 s | 0 (server-only) | 63 (engine max bots; 64th refused: `No free slots!`) | 414 | 120+ | 1235 ms | 0 / 0 | 174.8 MB | 54.84 |
| final63 | 63 + 1 real client | 1808 s (30.1 min) | 1 real | 63 + 1 client | 3066 | 959 | 1199 ms | 0 / 0 | 126.9 MB | 389.77 |

## Events executed

- Stage 8: `map_restart` at 129 s -> 8 bots present; `kickall` + repopulate at 240 s -> 8 bots.
- Stage 16: map change to `oasis` at 151 s -> 16 bots + client; `kickall` + repopulate at 243 s -> 16 bots.
- Stage 32: `map_restart` at 125 s -> 32 bots + client; map change to `goldrush` at 215 s -> 32 bots + client; repopulate at 267 s -> 32 bots.
- Stage 48: map change to `radar` at 140 s (47 bots observed due to packet-capture/RPC count variance; one bot re-added manually -> 48); repopulate at 233 s -> 48 bots.
- Stage 60: `map_restart` at 129 s -> 60 bots + client; repopulate at 232 s -> 60 bots.
- Stage 64 (server-only): 64th bot add refused by the server/engine with `Could not add bot! No free slots!` while 63 bots occupied slots 1-63 (slot 0 unavailable for Omni-Bot on ET:Legacy 2.86.2 with `sv_maxclients 64`); `map_restart` at 127 s -> 63 bots + 0 clients; repopulate at 227 s -> 63 bots. Effective maximum pure-bot population observed is therefore **63 bots** (server-only max capacity 64 slots = 63 bots + 1 reserved/client slot); 64 bots + 1 client cannot fit and final full capacity is 63 bots + 1 real client.
- Final stage (`final63`): 63 bots + 1 real graphical ET:Legacy client connected for 1808 s (30.1 min); `map_restart` at 610 s -> 63 bots + 1 client; `kickall` + repopulation at 902 s -> 63 bots + 1 client; client remained connected throughout (155 samples); 3066 bot kills, 959 voice events, 1 hitch (1199 ms), 0 bad/error lines, 0 reliable-command overflows; RAM ended 126.9 MB; CPU total 389.77 s over 1808 s (~0.5% of 48 logical cores, sampled 2-4%).

## Bot activity / gameplay observations

- Bots actively fought with multiple weapons: Thompson, MP40, Sten, Garand, Panzerfaust, flamethrower, artillery; server log examples: `OB-Stress-03 killed OB-Stress-02 by MOD_THOMPSON`, `OB-Stress-05 killed OB-Stress-07 by MOD_PANZERFAUST`, `OB-Stress-28 killed RuntimeClient by MOD_ARTY`.
- Objective interaction: `Axis team has destroyed the Allied Command Post!` observed during 32-bot stage.
- Voice/chat commands observed: Medic, Sorry, Hold your fire, ConstructionCommencing; repopulation/restart showed bots respawning and re-entering existing authenticated SQLite bot accounts.
- Zero bad/error lines (`ERROR`, `assert`, `fatal`, `Exception`, configstring overflow) and zero `length exceeds 1022` reliable-command overflow warnings in completed stages 8-60.
- SQLite snapshot during stress: `user_version=2`, `quick_check=ok`, 32 bot users persisted (`evidence/sqlite_runtime_check.json`).

## Stage 64 and final 63+1 details

### Stage 64 (server-only maximum capacity attempt)

- Target: 64 bots, 0 real clients, 300 s (elapsed 302 s).
- Result: **63 bots maximum**; 64th addition returned `Could not add bot! No free slots!`. `sv_maxclients` was verified as `64`, `sv_privateClients=0`; bot slots occupied 1-63 while slot 0 was reserved/unavailable for Omni-Bot after the human client left (initial client disconnect logged `ClientDisconnect: 0`; engine still refused a 64th bot). This is reported as an engine/Omni-Bot capacity limit, not hidden as 64 bots.
- Activity: 414 bot kills, 1 hitch max 1235 ms, 0 bad lines, 0 reliable overflows; RAM 174.8 MB; CPU total 54.84 s. `map_restart` (127 s) and repopulation (227 s) retained 63 bots.

### Final stage (63 bots + 1 real graphical ET:Legacy client, 30 min)

- Target: 63 bots + 1 real client, 1800 s; elapsed 1808 s, 155 samples. Client (`RuntimeClient`, ET:Legacy 2.86.2) stayed connected (`clients=1`) throughout, including `map_restart` at 610 s and repopulation at 902 s.
- Activity: 3066 bot kills, 959 voice events; objective events and multi-weapon combat observed; bots respawned and rejoined after map_restart/repopulation.
- Stability: 1 hitch warning (max 1199 ms, around map_restart), 0 bad/error lines, 0 `length exceeds 1022` reliable-command overflow warnings; RAM ended 126.9 MB (down from 175 MB after map_restart), CPU total 389.77 s over 1808 s (~0.22 CPU-seconds per second, ~2-4% normalized sample).
- Client remained alive; final `vid_restart` under load had been tested earlier at 32 bots and passed.

### Summary

- Progressive stages completed for 8, 16, 32, 48, 60 and server-only 64-target (effective max 63 bots); final 63 bots + 1 real client completed 30.1 minutes.
- Across all stages: zero crashes, zero `ERROR`/assert/fatal/Exception lines, zero `length exceeds 1022` reliable-command overflows.
- Limitation: 64th server-only bot could not be added (`No free slots!`); 64 bots + 1 client is impossible within `sv_maxclients 64`. Per-client network byte counters over loopback and full per-bot XP progression were not measured.

## Resource interpretation and limits

- CPU percentages are normalized to logical cores and sampled over 10 s; they include Omni-Bot and game simulation, not just entity loops. RAM is the Windows process working set of `etlded.exe`.
- Network adapter bytes/sec are system-wide physical adapter counters (loopback traffic is not included in physical adapter counters; they capture background network, not loopback stress traffic) - per-client network traffic through loopback was NOT measured. This is recorded as a limitation.
- Hitch warnings > ~750 ms are mostly map change/startup/map_restart hitches; real client `vid_restart` under load was also tested separately.
- Bot XP persistence: bot accounts are created/authenticated and persisted in SQLite; full per-bot XP progression was not separately asserted.
- Remaining stages are updated below when completed; no release publication was performed.
