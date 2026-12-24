# Isolated ET:Legacy dedicated server startup validation

Validated commit: `c98dac385a44c50a2ecad439a1f73caf79a8a3ce`
Engine: ET:Legacy 2.86.2 win-x86 (`etlded.exe`, installed under `C:\Program Files (x86)\ETLegacy`)
Isolation: separate `fs_homepath` under `build/runtime-3.4.0-smoke2`, custom `fs_game parazit340` to avoid loading any external media package from the installed stable `parazit` directory, loopback bind `127.0.0.1:28149`, `sv_advert 0`.
Modules staged: `qagame_mp_x86.dll` built from this commit plus `parazit-3.4.0.pk3` (361 files) and public `pkg/przac` rules.

## Result: PASS (server startup and database migration)

Observed in the real server log (sanitized excerpt in `server-startup-excerpt.log`):

- ET:Legacy loaded `parazit-3.4.0.pk3`.
- `Sys_LoadDll(parazit340/qagame) ... succeeded`.
- `PRZAC: Loaded 87 forced CVARs ...`, `PRZAC: Loaded 306 MD5 hashes ...`, `PRZAC: Server initialized successfully`.
- `SQLite database opened: <isolated>/server-home/parazit340/parazit.db`.
- `PARAZIT Database initialized successfully`.
- Map `oasis` initialized with the PARAZIT game module.

Database inspected independently with Python `sqlite3` after startup:

- `PRAGMA user_version` = `2`
- Tables present: `admin_audit_log`, `bans`, `levels`, `map_popularity`, `maps`, `match_history`, `names`, `player_achievements`, `player_cosmetics`, `player_meta`, `player_progress`, `player_records`, `player_reports`, `player_stats`, `player_weapon_stats`, `progression_pairs`, `users`
- New indexes present: `idx_admin_audit_created`, `idx_match_history_ended`, `idx_match_history_user`, `idx_player_achievements_user`, `idx_player_stats_leaders`, `idx_player_stats_xp`, `idx_weapon_stats_kills`
- `PRAGMA quick_check` = `ok`

## Result: BLOCKED / NOT TESTED (graphical client walkthrough)

An isolated client launch with x86 cgame/UI modules and the new PK3 reached renderer/UI module loading with zero logged menu/module parse errors, but the unattended client connection and graphical menu walkthrough did not complete in this session. Therefore menu clicking, live previews, screenshots, resolution checks and two-client gameplay checks are **not** reported as passed. See `../feature-status.md`.

## Cleanup

Only processes started by this validation run were stopped by recorded PID in the scripts' `finally` blocks. Existing unrelated processes and the installed stable installation were not modified or stopped.
