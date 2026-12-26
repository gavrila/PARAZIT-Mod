# Database, profile, PRZAC and transition validation - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Isolated roots: `build/runtime-mandatory-340/transition-*`, `build/runtime-mandatory-340/dbprzac-*`, `build/runtime-mandatory-340/server-home`
Evidence: `evidence/transition-*`, `evidence/dbprzac-*`, `evidence/sqlite_runtime_check.json`

## Campaign and server transitions

Runtime server: final 3.4.0 package/PK3 + x86 modules, ET:Legacy 2.86.2, map radar/campaign, PRZAC/SQLite/Omni-Bot 0.93 initialized.

| Test | Result | Evidence |
| --- | --- | --- |
| Campaign mode start (`campaign cmpgn_northafrica`, `g_gametype 4`) | **PASS** | `InitGame` reported `g_gametype\4`, `mapname\oasis`, campaign maps `oasis;battery;goldrush`. |
| Campaign transition on timelimit | **PASS (one transition)** | At rcon `set g_timelimit 1`, server logged `Exit: Timelimit hit.` -> `Server: battery` -> full `Game Initialization`; 8 Omni-Bot bots entered the new map (`ClientBegin` 1..8). Further full 3-map campaign cycle was not run (NOT TESTED); direct repeated map transitions were run separately. |
| `nextmap` | **PASS (read/observed)** | `nextmap` cvar reads `map_restart 0` for the active campaign state; automatic timelimit transition above exercised engine map advance. Campaign completion/objective-driven multi-map cycle is NOT TESTED. |
| Repeated map changes | **PASS** | `map radar` -> `map goldrush` -> `campaign cmpgn_northafrica` -> `map_restart 0` twice; map/status followed `battery` -> `radar` -> `goldrush` -> `oasis` -> `oasis` -> `oasis`; 8 bots observed after every transition (no stale duplicates/leaks), 0 bad/overflow lines. |
| Bot cleanup and repopulation | **PASS** | Omni-Bot managed roster maintained 8 bots across `map radar`, `map goldrush`, campaign reload and repeated `map_restart`; no duplicate/stale bot slots observed. |
| Client synchronization | **PASS (reconnect/reauth)** | Real ET:Legacy client reconnected/re-authenticated after `map_restart` and campaign transitions as existing SQLite user (ID=1); current final UI screenshots `compat-nocap-*`/`restored-legacy-*`; client sometimes lands in limbo after map_restart and requires limbo OK/deploy, which is standard ET behavior. |
| XP persistence | **PASS** | Server console `setxp TransitionClient 1000` / `DbPrzacClient 500` set in-memory XP; `g_xpSave 1` + disconnect/`reconnect` wrote `users.xp_skills`; after reconnect client received `Your XP has been restored from ...` and server log confirmed auth; stored value survived map_restart, reconnect and DB backup/restore. |
| Player Profile persistence | **PASS** | Live profile save via cgame `ui_parazitProfileAction=save` path wrote `player_cosmetics (user 1, avatar 1, title DpTitle)` and `player_meta (privacy_mask 2)`; row persisted across server restart and backup/restore. Earlier Profile 2.0 runtime session also persisted `player_cosmetics (1,0,'sadfsas')` in the main runtime DB across stress restarts. |
| SQLite integrity | **PASS** | `PRAGMA quick_check` returned `ok` before/after backup, after restore, and in runtime snapshot; `user_version=2`; all expected tables/indexes present. |

## Database and PRZAC runtime validation

| Test | Result | Evidence |
| --- | --- | --- |
| Database backup (`rcon parazit_backup`) | **PASS** | Server logged `PARAZIT Backup: verified snapshot backup-... saved.`; backup created under `<fs_homepath>/.parazit-backups/parazit/backup-.../` with `players.sqlite`, `level.db`, `COMPLETE` marker; SQLite `quick_check=ok`; contents matched live users/XP/profile/reports. |
| Backup rotation | **PASS** | With `g_parazitBackupRetention 2`, three successive `parazit_backup` calls left exactly 2 verified backups. |
| Database restoration | **PASS** | Stopped isolated server, replaced `parazit.db` with backup `players.sqlite` and restored `level.db`, restarted server: SQLite opened cleanly, `quick_check=ok`, client re-authenticated existing user ID=1 level=1, XP restored, profile (`DpTitle`, privacy 2) and report rows intact. Live DB before restore preserved separately as `evidence/dbprzac-live-before-restore.sqlite`. |
| Persistence across server restarts | **PASS** | Users, auth level, `xp_skills`, `player_cosmetics`, `player_meta`, `player_reports`, exported CSV, PRZAC retained log and backup directories survived client/server restart and backup restore. |
| PRZAC report retention | **PASS** | Created isolated `przac/przac.log` with an old timestamped row (2020-01-01), a recent row (2026-12-24) and a no-timestamp manual line; server startup logged `PRZAC: Log retention kept 2 entries and removed 1 older than 30 days`; retained file contained only recent + manual lines. |
| Live CSV report export | **PASS** | With reviewer level 1 + `+@all`, client `/reportexport` produced `przac/reports/reports-1798148790.csv` and client message `Exported 1 private report rows ...`; header and row present (189 bytes), CSV-quoted description, status `Open`, category `Harassment`. |
| Permission checks | **PASS** | Same client at level 0 (no reportReview) requested `/reportexport` -> client log `[skipnotify]Report review permission required for export.` and no file created. After restart with level 1, export succeeded. |
| Report retention of exported CSV | **PASS (file present)** | Exported CSV persisted across restart/backup/restore; no retention-specific CSV deletion test was requested in source. |

## Discovered defect and fix (ET:Legacy reliable client-command flood protection)

During live DB/PRZAC testing with ET:Legacy default `sv_floodProtect 1`, `/reportexport` was sometimes silently ignored (`client text ignored for DbPrzacClient: reportexport` in developer log) when PRZAC module/digest scan commands were within the engine's 800 ms reliable-command flood window. The existing profile-save path already waited for a 1 s quiet window; the cgame admin/report command branches sent immediately.

**Fix:** `src/cgame/cg_consolecmds.cpp` now queues `reportexport`, `securitypanel`, `adminpanel`, `parazitServerConsole`, `parazitAdminCmd` and multiview/follow admin commands through `CG_QueueParazitClientCommand` and drains one command in `CG_SendPendingParazitProfileCommand` only after the 1 s quiet window. Rebuilt x64/x86 Release cgame. Verified live with `sv_floodProtect 1` and PRZAC active: `/reportexport` returned `Exported 1 private report rows ...` and created `reports-1798150400.csv`. This is a client command-delivery reliability fix; no server protocol or menu/UI change.

## Notes / limits

- All tests used isolated local databases and homes under `build/runtime-mandatory-340`; production data was not touched.
- Campaign objective-driven multi-map completion, per-bot detailed XP progression and fault-injection invalid DB indexes are NOT TESTED.
- `sv_floodProtect 0` was used only for the initial DB/PRZAC export verification; after the cgame fix, export was revalidated with default `sv_floodProtect 1`.
