# ET 2.60b compatibility report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Engine: original Enemy Territory 2.60b win-x86 (`C:\Program Files (x86)\Wolfenstein - Enemy Territory\etded.exe` and `et.exe`)
Source: `parazit-3.4.0-development` at `6f96b9e` plus runtime checkpoint commits
Isolated root: `C:\Users\Gavrila\Documents\GitHub\PARAZIT-Mod\build\runtime-mandatory-340`

## Status summary

| Area | Result | Evidence |
| --- | --- | --- |
| Dedicated server startup | **PASS** | Isolated basepath `et260-base` (copied stock `pak0.pk3`, `pak1.pk3`, `pak2.pk3` and cycle cfgs only; no installed `parazit` folder), homepath `et260-server-home`, `fs_game parazit`, port 27964. Initial default hunk failed (`ERROR: Hunk_Alloc failed on 1215232`); starting with `+set com_hunkMegs 256 +set com_zoneMegs 64` fixed startup and is the documented requirement for ET 2.60b with 3.4.0 assets. |
| Version/protocol identification | **PASS** | `getstatus`: `gamename=PARAZIT-Mod`, `mod_version=3.4.0`, `protocol=84`, `sv_maxclients=64`, `mapname=radar`, `version=ET 2.60b win-x86 May  8 2006`; `InitGame` serverinfo matches; server search path loaded only final `parazit-3.4.0.pk3` + stock paks, zero `3.2.6` references |
| Modules / PRZAC / SQLite / Omni-Bot | **PASS** | Server log: final qagame loaded, `PRZAC: Server initialized successfully`, `SQLite database opened`, `Omni-bot 0.93 initialized`; no `Sys_LoadDll` failure |
| Graphical client connection | **PASS** | Original `et.exe` launched isolated (`fs_basepath et260-base`, `fs_homepath client-et260-home`, `fs_game parazit`, `net_port 27965`, `com_hunkMegs 256`, `com_zoneMegs 64`, `+connect 127.0.0.1:27964`); log: PK3 loaded, cgame/ui extracted/loaded, `ClientConnect` and `ClientBegin`; server log `[SQLite] Syncing/authenticated` user `ET260Client` |
| PK3 / cgame / UI loading | **PASS (with mod UI/cgame)** | ET 2.60b client loaded the mod's `cgame_mp_x86.dll` / `ui_mp_x86.dll` from the packaged PK3 and connected. Non-fatal warnings recorded: missing legacy shader images `gfx/limbo/cm_ic_soldier`, `cm_ic_medic`, `cm_ic_engineer`, `cm_ic_fieldops`, `cm_ic_covertops`, `sprites/cm_ammo_icon`, and `unknown cmd vdr` / `unknown cmd userinfo` from stock compatibility. |
| Main menu / Limbo / HUD | **PASS (baseline)** | Client reached spectator with PARAZIT HUD/logo (`evidence/client-et260-12s.png`), console `/team b` / `team b` joined Allies, spawned at Allied spawn with HUD and first-person weapon (`evidence/client-et260-ingame2.png`) |
| Team selection + spawning | **PASS** | Server log `ClientUserinfoChanged: 0 n\ET260Client\t\2\c\2...`, `broadcast: print "ET260Client^7 entered the game"`, `ClientBegin: 0`; client screenshot shows in-game soldier HUD `100/100`, `30/30`, objectives `0/5`, radar map |
| `map_restart` | **PASS** | RCON `map_restart 0` on ET 2.60b server: server alive, map `radar`, client `Legacy260` re-authenticated as existing SQLite user ID 2 and reconnected (`ClientBegin`) |
| PRZAC | **PASS (baseline)** | Server log PRZAC init; client 0 module scan showed `et.exe` unsigned advisory + Microsoft system modules verified; no server/client kick or auth failure |
| Legacy capability fallback | **PARTIAL / NOT FULLY TESTED** | The mod's shipped cgame advertises `ncsproto=1`, `parazit_tinfo=1`, `parazit_dropack=1` even under ET 2.60b; these negotiated paths worked on ET 2.60b. A live client without those keys could not be produced locally without replacing mod UI/cgame: stock ET 2.60b `ui_mp_x86.dll` cannot parse 3.4.0 menus (`unknown menu item keyword fitText`, `couldn't parse menu item keyword tooltip` in `ui/parazit_leaderboard.menu` / `ui/parazit_misc.menu`) and exits. Server-side fallback code is covered by `parazit_ncs_transport` CTest and source guards; live pre-3.4.0 client fallback verification remains NOT TESTED. |

## Notes and limitations

- ET 2.60b needs increased hunk/zone memory (`com_hunkMegs 256`, `com_zoneMegs 64`) with the 3.4.0 PK3; default hunk allocation fails at `Hunk_Alloc`. This is a startup configuration requirement for ET 2.60b, not a crash of the final module.
- ET 2.60b `etmain` isolated basepath was populated only with stock `pak0/1/2.pk3` and loading/cycle configs. Extra files from the installed machine's etmain (`artic_gun.pk3`, `etl_bergen_v3.pk3`, `z_fanpatch.pk3`, `z.prz.campaign...`) were intentionally excluded.
- Old shader image warnings (`gfx/limbo/cm_ic_*`, `sprites/cm_ammo_icon`) are non-fatal and relate to stock ET 2.60b UI/HUD image lookup differences; HUD rendered correctly in screenshots. They are recorded as a cosmetic compatibility follow-up, not a connection/gameplay blocker.
- ET 2.60b client connection used the mod's packaged UI/cgame (as a normal ET 2.60b player installing PARAZIT 3.4.0 would). A stock-UI-only ET 2.60b client without mod modules is not a supported configuration for 3.4.0 menus.
- Live graphical verification of Player Profile/Settings/PRZAC panels on ET 2.60b is **NOT TESTED** (baseline connection/spawn/HUD/map_restart passed; those panels were exercised on ET:Legacy).
- In-game hitbox modes 4/5/6 on ET 2.60b are **NOT TESTED**; see `HITBOX_RUNTIME_TEST.md`.

## Evidence files

- Screenshots: `build/runtime-mandatory-340/evidence/client-et260-12s.png`, `client-et260-ingame.png`, `client-et260-ingame2.png`, `client-et260-teamb.png`, `client-et260-teamb2.png`, `et260-legacy-ingame.png`, `et260-legacy-ingame2.png`.
- ET 2.60b server log: `build/runtime-mandatory-340/evidence/server-et260-pause.log`, live `et260-server-home/parazit/etconsole.log`.
- ET 2.60b client log: `build/runtime-mandatory-340/evidence/client-et260-pause.log`, live `client-et260-home/parazit/etconsole.log`, `client-et260-legacy-home/parazit/etconsole.log` (stock-UI parse error evidence).

## Final blocker-resolution update (2026-12-24)

- ET 2.60b capability-less test client (same test-only variant cgame + 3.4.0 UI; userinfo ncsproto/parazit_tinfo/parazit_dropack all 0): connected, authenticated new SQLite user ID=65, joined Allies (`/team b`), restored 3.2.6 Limbo/Command Map rendered (`evidence/compat-260-nocap-connected.png`, `compat-260-nocap-joined.png`); 8 Omni-Bot bots + server `map_restart` preserved client/bots, re-authenticated existing ID=65, 0 bad/overflow (`compat-260-nocap-status-after-maprestart.txt`, `compat-260-nocap-server.log`). In-game spawn in this capability-less variant run was NOT TESTED (client stayed in Limbo); the earlier 3.4.0-module ET 2.60b run spawned Allies with HUD and survived map_restart (PASS).
- ET 2.60b modern client connected/authenticated with all three capability keys = 1 (`compat-260-modern-server.log`, `compat-260-modern-connected.png`).
- Windows 64-bit testing used `com_hunkMegs 256`/`com_zoneMegs 64`; non-fatal legacy HUD shader warnings remain as recorded previously.
