# Isolated dedicated-server Omni-Bot, map_restart and 64-slot stress validation

Date: 2026-12-24
Host: Windows, ET:Legacy 2.86.2 win-x86 (`etlded.exe`, installed under `C:\Program Files (x86)\ETLegacy`)
Isolation: fresh `fs_homepath` under `build/runtime-3.4.0-full/server-home`, `fs_game parazit340`, loopback `127.0.0.1:28153`, `sv_advert 0`, `sv_maxclients 64`.
Modules: freshly built `qagame_mp_x86.dll`, `cgame_mp_x86.dll`, `ui_mp_x86.dll` from the current 3.4.0 development tree, plus the final local `parazit-3.4.0.pk3` from `build/release-3.4.0-final` (SHA-256 `4ca9beb3d3299ff447f110f3bbd546a5344daea9fb9ec40ef101e9c3f0cca1dd`) and public `pkg/przac` rules.
Omni-Bot: installed ET:Legacy `legacy/omni-bot` runtime copied into the isolated `parazit340/omni-bot/` directory (`Omni-bot 0.93 initialized`). No production/installed files were modified.

## Result: PASS

Sequence executed by `build/run-runtime-340-full.ps1` (local ignored helper) with RCON and server log capture:

1. **Omni-Bot load and managed fill roster**
   - `Omni-bot 0.93 initialized in 0.72 seconds.`
   - `g_parazitBotTarget 6` / `g_parazitBotReserve 2` / `g_parazitBotDifficulty 2` caused the server to add managed `PRZ-Fill-00..` bots; `status` showed four bots and `omnibot_playing` reported `4`.
2. **`map_restart 0` with Omni-Bot enabled**
   - Server stayed alive; bots were present after restart (`PRZ-Fill-00..04`); no crash, assert or engine error.
3. **Disable Omni-Bot at runtime + `map_restart 0`**
   - `set omnibot_enable 0` then `map_restart 0`: server stayed alive.
   - `status` had **no** `PRZ-Fill-*` entries; `omnibot_playing` returned `0`.
   - Confirms carried fill bots are dropped/rejected and the bot-count cvar resets when Omni-Bot is disabled.
4. **Re-enable + 64-slot Omni-Bot stress**
   - `set omnibot_enable 1`, `g_parazitBotTarget 0`, `map_restart 0`, then 62 `bot addbot` commands.
   - `status` showed **60** `StressBotNN` clients (`omnibot_playing` = `60`), occupying the 64-slot server alongside reserved slots.
   - `map_restart 0` under 60-bot load: server stayed alive, 60 bots present after restart, no crash/error lines.
5. **Map change with bots present**
   - RCON `map radar`: server changed map successfully (`status` map `radar`), 60 `StressBot` clients still present, no errors in the tail of the log.
6. **Clean shutdown**
   - RCON `quit`: dedicated server exited with code `0`.

## Issue found and fixed during this stress test

Before the final run, the real server log showed repeated engine warnings during the 60-bot stress:

```
parazit: trap_SendServerCommand( 42 ... ) length exceeds 1022.
parazit: text [tinfo 60 1 -20 -4 21 100 0 ... ]... truncated
```

`TeamplayInfoMessage` built one `tinfo` command for an entire team in a 1400-byte buffer and sent it unchanged to every connected client. With 60 players on one team the command exceeded the engine's 1022-byte reliable-command limit, so ET:Legacy dropped/truncated it on every team update (and bots do not need the HUD overlay).

Fix applied in the current tree:

- `src/game/g_team.cpp` / `src/bgame/parazit_tinfo_rules.h`: full team data is cached in 4096-byte team buffers; legacy clients receive a bounded `tinfo` prefix (<= ~1009 bytes total) computed by `ParazitTinfoLegacyCount`; clients advertising `parazit_tinfo=1` receive ordered `tinfo2 <chunk> <chunks> <total> <entries...>` commands packed by `ParazitTinfoChunks` to stay far below 1022 bytes; Omni-Bot clients (`SVF_BOT`) are skipped for this HUD-only broadcast.
- `src/cgame/cg_servercmds.cpp` / `src/cgame/cg_main.cpp`: new clients register userinfo capability `parazit_tinfo=1` and accumulate `tinfo2` chunks, clearing stale team health on the final chunk. Legacy clients still use `CG_ParseTeamInfo` and see a bounded legacy list.
- Regression coverage: `tests/parazit_tinfo_rules_test.cpp` (CTest `parazit_tinfo_rules`) covers 64-entry chunk boundaries, legacy budget, oversized entries, empty/null inputs; `tests/hotpath_regression_test.py` guards the server/client wiring.

After the fix the same 60-bot stress run reported:

```
STRESS_BOT_MATCHES=60
STRESS_AFTER_RESTART_BOTS=60
STRESS_ERROR_LINES=0
RELIABLE_OVERFLOW_LINES=0
MAP_CHANGE_RADAR=True
MAP_CHANGE_BOTS=60
MAP_CHANGE_ERROR_LINES=0
SERVER_QUIT_EXIT=0
```

Sanitized log excerpt: `runtime-omni-bot-stress-excerpt.log`.

## Limits / not tested

- The chunked `tinfo2` path in a **live graphical client** was NOT TESTED: the installed ET:Legacy graphical client launched with UI module load and renderer init (NVIDIA OpenGL), but unattended `+connect` did not complete past server-address resolution in this session; no interactive desktop/UI automation was available. Legacy truncation and chunk boundary logic are covered by CTest/source guards; the dedicated server run verifies the overflow is gone and 64-slot load is stable.
- Client `vid_restart`, reconnect synchronization and in-game hitbox visual checks remain NOT TESTED (blocked by the same graphical client runtime limitation). Source/unit coverage is documented in `stability-performance-audit.md`.
