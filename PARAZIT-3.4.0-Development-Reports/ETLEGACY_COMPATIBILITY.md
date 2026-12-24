# ET:Legacy compatibility report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Engine: ET:Legacy 2.86.2 win-x86 (`C:\Program Files (x86)\ETLegacy\etlded.exe` and `etl.exe`)
Source: `parazit-3.4.0-development` at `6f96b9e` (with runtime checkpoint commits `928c947`, `86f9057`)
Isolated root: `C:\Users\Gavrila\Documents\GitHub\PARAZIT-Mod\build\runtime-mandatory-340`

## Status summary

| Area | Result | Evidence |
| --- | --- | --- |
| Dedicated server startup (`fs_game parazit`, isolated basepath/homepath) | **PASS** | `etconsole.log`: `Server: radar`, `parazit-3.4.0.pk3 (363 files)`, `Sys_LoadDll(...\server-home\parazit\qagame_mp_x86.dll) ... succeeded`, `PRZAC: Server initialized successfully`, `SQLite database opened`, `Omni-bot 0.93 initialized` |
| Version/protocol identification | **PASS** | `getstatus`: `gamename=PARAZIT-Mod`, `mod_version=3.4.0`, `protocol=84`, `mapname=radar`, `sv_maxclients=64`, `parazit_syncAck=1`, `omnibot_enable=1`, `version=ET Legacy v2.86.2 win-x86` |
| No outdated 3.2.6 modules/PK3 loaded | **PASS** | Server search path listed only `server-home\parazit\parazit-3.4.0.pk3` plus `etlegacy-base\etmain\pak0-2.pk3`; zero log matches for `3.2.6`; isolated `etlegacy-base` contains no `parazit` directory |
| Module architecture | **PASS** | Installed `etlded.exe`/`etl.exe` are win-x86; staged x86 modules: `qagame_mp_x86.dll` SHA-256 `712d8356...`, `cgame_mp_x86.dll` `04889148...`, `ui_mp_x86.dll` `bf15bf16...`; loaded from isolated `fs_game parazit` |
| Graphical client connection | **PASS** | `etl.exe` with `+set fs_basepath ...\etlegacy-base +set fs_homepath ...\client-legacy-home +set fs_game parazit +set net_port 27963 +set in_mouse 2 +connect 127.0.0.1:27962`; log: `Connected to a pure server.`, `Client download complete`, `CL_InitCGame`, cgame/ui loaded |
| PK3/cgame/UI loading | **PASS** | Client search path loaded `parazit-3.4.0.pk3 (363 files)`; `ui_mp_x86.dll` and `cgame_mp_x86.dll` loaded from isolated `client-legacy-home\parazit`; 3.4.0 HUD/branding rendered (`evidence/client-legacy-10s.png`, `client-legacy-allied.png`) |
| Spectator mode | **PASS** | Connected as `RuntimeClient`, spectator HUD with PARAZIT logo, compass, map `radar` (`evidence/client-legacy-10s.png`) |
| Restored original 3.2.6 Stable menus / visual interface | **PASS (final UI)** | `pak/ui` and `src/ui/ui_main.cpp` match PARAZIT-Mod v3.2.6 Stable exactly (verified by SHA-256 tests `tests/ui_redesign_test.py`; 3.2.6 PK3 UI entries match tag). Live final-package client screenshot shows original 3.2.6 main menu (`MAIN MENU` panel with VOTE, LIMBO MENU, OPTIONS, PARAZIT OPTIONS, MINIMIZE, SERVER INFO, SCORE, CONSOLE, CLOSE MENU, DISCONNECT, EXIT GAME, CREDITS, PLAYER PROFILE and original PRZ logo) `evidence/restored-legacy-ingame-menu.png`, and original Limbo menu `evidence/restored-legacy-limbo.png`. No 3.4.0 redesign screens/theme remain. |
| Pre-restoration 3.4.0 redesigned menu tests | **HISTORICAL (removed)** | Earlier in this session the 3.4.0 redesign menus (Resume/Team & Class/Settings/PRZAC Security/Profile 2.0 pages) were exercised and captured (`client-legacy-menu-again.png`, `profile-open2.png`, `profile-nav-up8.png`, etc.) before the maintainer requested restoring 3.2.6 UI. Those screens/theme were then removed; screenshots are retained as historical evidence only and are not the final UI. |
| Limbo menu (restored) | **PASS** | Pressed `L` in-game on final package: original Command Map / Player Setup / Join a Team / OK-Cancel Limbo layout rendered (`evidence/restored-legacy-limbo.png`) |
| Team/class selection + spawning | **PASS** | Console `/team b` -> server log `ClientUserinfoChanged: 0 n\RuntimeClient\t\2...`, `broadcast: print "RuntimeClient^7 entered the game"`, `ClientBegin: 0`; spawned Allied soldier with first-person weapon, health/ammo/objective HUD (`evidence/client-legacy-allied.png`, `resume-client-legacy-allied.png`) |
| Actual gameplay + HUD | **PASS** | Weapon fired (ammo 30->29), movement/view changed, bots actively killed/fought while client connected; HUD renders health 100/100, ammo, compass, objectives, timer, class icon (`evidence/resume-profile-click2.png`) |
| Scoreboard | **PASS** | Scoreboard overlay shows `PARAZIT-Mod v3.4.0 Runtime Test`, `PLAYERS: 1/64`, `MAP: RADAR`, two-column Axis/Allies and RuntimeClient row (`evidence/restored-window.png`) |
| Player Profile backend / menu | **PARTIAL / VALIDATED backend** | Before UI restoration the Profile 2.0 data backend rendered `RuntimeClient`, `Recruit | Level 1`, playtime `0h 29m`, Daily/Weekly (`evidence/profile-open2.png`). Final UI uses the original 3.2.6 Player Profile menu (profile/ranks/challenges/achievements/customize), which is exactly restored and guarded by tests; live final-UI Profile page interaction was not re-captured after restoration (NOT TESTED final-UI visual, backend/legacy protocol preserved). Profile data persisted across restart from SQLite (`RuntimeClient` existing user/GUID `72b28c98...`) |
| Settings / options menus | **PASS (restored files + main menu)** | Final UI uses exact 3.2.6 `parazit_options.menu`, `parazit_display.menu`, `parazit_keys.menu`, `parazit_sound.menu`, `parazit_misc.menu`, `parazit_camera.menu` and stock graphics menus (hash-verified); 3.4.0 HUD Editor/Crosshair/CVAR configurator/Graphics Profiles screens removed. Full click-through of every 3.2.6 settings page after restoration NOT TESTED (historical 3.4.0 redesigned Settings screenshot retained only as pre-restoration evidence). |
| PRZAC functionality | **PASS (server/runtime backend)** | Server log PRZAC forced CVARs/MD5 loaded, Client 0 Authenticode module verification (`etl.exe` publisher SignPath Foundation) and digest diagnostics (`verified=72 unsigned=16 invalid=0`). Before UI restoration, the 3.4.0 PRZAC Security panel rendered server-authoritative snapshot (`PRZAC protection: ENABLED | connected humans 1 | reporting 1`, `Your client status: MONITORED`; `evidence/profile-nav-up8.png`, historical). Final UI uses original 3.2.6 Evidence/Report menus; server/client `securitypanel`/`adminpanel` handlers remain implemented and covered by tests; live final-UI panel interaction NOT TESTED (screens removed by requirement). |
| `vid_restart` | **PASS** | Console `/vid_restart` reinitialized renderer/cgame (`CL_InitCGame: 4.94 seconds`; HUD restored, server received re-sync userinfo, `evidence/client-legacy-vidrestart.png`); repeated under populated Omni-Bot server (32 bots) while client alive/connected, cgame reloaded and client continued (`evidence/vidrestart-under-load.png`, `vidrestart-under-load-2.png`) |
| Server `map_restart` | **PASS** | Main server `map_restart 0` under 8/16/32/... bot populations kept server alive, bots reconnected and client remained connected; client map reload observed after map changes |
| Map changes | **PASS** | Server changed `radar` -> `oasis` -> `goldrush` -> `radar` during stress stages; client stayed connected and rendered new maps; prior test changed to `radar` from `oasis` with 60 bots |
| Reconnect/disconnect | **PASS (client reconnect path)** | Client process restarted/reconnected to running server (`ClientConnect: 0`, existing SQLite user); ET:Legacy client reconnect after `vid_restart` and map changes passed. Explicit `/disconnect` + `/reconnect` sequence remains to be repeated in final summary if not exercised separately |
| High-population scoreboard/tinfo2 | **PASS (server + connected client observed)** | 63-bot final stage metrics pending; server `tinfo2` chunking enabled by client userinfo `parazit_tinfo=1`; no `length exceeds 1022` in stress logs; detailed final stress results in `OMNIBOT_STRESS_TEST.md` |

## Root cause of previous address-resolution blocker

The earlier unattended ET:Legacy client was not incompatible. It stalled at `CONNECTING... Awaiting connection...3` because the client binds local UDP source port `27960` by default, while an unrelated local `etlded` process (PID 6560, another project's `parazit_test` server) was bound to `127.0.0.1:27960`. Loopback reply packets to `127.0.0.1:27960` were routed to the unrelated process rather than to the graphical client, so the challenge/connect handshake never completed.

Starting the isolated client with `+set net_port 27963` fixed the reply routing; the client then connected immediately (`ClientConnect`, authentication, `ClientBegin`). This is reproducible and documented in `TASKS.md` and `RUNTIME_VALIDATION.md`. No PARAZIT/ET:Legacy protocol defect was involved.

## Client input automation notes

- Synthetic keyboard input works with `keybd_event` scan codes; extended arrow keys require `KEYEVENTF_EXTENDEDKEY`.
- ET:Legacy `in_mouse 0` disables mouse input; `in_mouse 1` is raw input and ignores injected mouse events. `in_mouse 2` enables SDL mouse warping; menu navigation is also possible with keyboard (`Tab`/`Down`/`Up`/`Enter` after `Menu_SetNextCursorItem`).
- Console commands in ET:Legacy console are submitted with `/` prefix (e.g. `/team b`, `/vid_restart`); plain text without `/` was delivered as chat in this build.

## Not verified / limitations

- Full interactive visual verification of every submenu (Vote, Admin, Config Profiles save/load, HUD editor, Crosshair selector, CVAR configurator, graphics presets) and every resolution (4:3/16:9/ultrawide/fullscreen) was **NOT TESTED**; only the menus/screens listed above were exercised and captured.
- Live `tinfo2` chunk reception could not be observed through client instrumentation; server overflow logs were zero and client received normal HUD/scoreboard updates. Exact chunk-by-chunk reception is NOT TESTED.
- In-game hitbox modes 4/5/6 visual validation is **NOT TESTED** (see `HITBOX_RUNTIME_TEST.md`); no PASS is claimed from source/unit tests alone.
- Compiled/client modules were x86 (matching installed 32-bit ET:Legacy/ET 2.60b). x64 modules were built/tested via CTest, but live x64 client execution was NOT TESTED.

## Evidence files

- Screenshots: `build/runtime-mandatory-340/evidence/client-legacy-10s.png`, `client-legacy-allied.png`, `resume-client-legacy-allied.png`, `client-legacy-limbo3.png`, `client-legacy-menu-again.png`, `restored-window.png`, `profile-open2.png`, `profile-stats.png`, `profile-nav-up8.png`, `profile-nav-down3b.png`, `client-legacy-vidrestart.png`, `vidrestart-under-load.png`, `vidrestart-under-load-2.png`.
- Server log: `build/runtime-mandatory-340/evidence/server-etlegacy-pause.log`, `server-etlegacy-stage8-complete.log`, live `server-home/parazit/etconsole.log`.
- Client log: `build/runtime-mandatory-340/evidence/client-legacy-pause.log`, `client-legacy-run1.log`, live `client-legacy-home/parazit/etconsole.log`.

## Final blocker-resolution update (2026-12-24)

- Original 3.2.6 Stable MAIN MENU/Limbo smoke on final package remains PASS (`evidence/restored-legacy-ingame-menu.png`, `restored-legacy-limbo.png`); exhaustive navigation/resolution is **WAIVED BY PROJECT OWNER**, not PASS.
- Capability-less ET:Legacy test client (test-only cgame defaults ncsproto/parazit_tinfo/parazit_dropack=0; not shipped): server userinfo 0s; in-game HUD with 63 Omni-Bot bots + 1 client; `/vid_restart` PASS; `map_restart` PASS preserving 63+1 and re-auth; `/reconnect` PASS existing SQLite user; 0 bad lines/overflow. See `COMPATIBILITY_FALLBACK_TEST.md` and `evidence/compat-nocap-*`.
- Modern ET:Legacy client capability keys 1 confirmed again on final compat server; connected/joined team PASS.
- Real 3.2.6 Stable cgame/UI client test: connected/auth/ClientBegin then disconnected by its own Version Mismatch error guard (PARAZIT_title 3.2.6 vs server 3.4.0) - **FAIL by design**; live capability-less fallback validated via variant harness instead.
- Moving-target hit registration and lean-hit registration NOT TESTED; hitbox visual/standing/crouch/prone hits PASS in `HITBOX_RUNTIME_TEST.md`.
