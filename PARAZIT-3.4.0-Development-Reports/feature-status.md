# Feature status register - PARAZIT-Mod 3.4.0 development candidate

Validated source commit: `2cd1757c0f25b735eb2943ff61a29c72cc8688ec`.
Statuses use exactly: IMPLEMENTED, VALIDATED, FAILED, BLOCKED, NOT TESTED.

| Phase | Requirement area | Status | Evidence / note |
| --- | --- | --- | --- |
| 3.3.0 | Original native theme assets (`pak/ui/prz340`, shaders, original logo preserved) | VALIDATED | TGA headers/dimensions verified by `tests/ui_redesign_test.py`; assets present in packaged PK3. |
| 3.3.0 | Unified main/in-game menu structure with exact `^1PA^3RAZ^4IT^2-Clan` branding and working actions | IMPLEMENTED | `ingame_main.menu`, `parazit_main.menu`, `parazit_options.menu`, `parazit_hub.menu`; uiScript handlers implemented; menu runtime click-through NOT TESTED. |
| 3.3.0 | Submenus: Settings, Player Profile, Voting, PRZAC, Server Info, Admin, Config Profiles, HUD, Crosshair, CVAR, Weapon Info | IMPLEMENTED | Native `.menu` pages + C++ handlers; parser/build checks pass; visual runtime NOT TESTED. |
| 3.3.0 | Interactive HUD editor (position, size/scale, visibility, opacity, save/load/reset) | IMPLEMENTED | Cvars `cg_parazitHudClock/Stats/Perf*`, live HUD widgets in `cg_draw.cpp`, `parazit_hud.cfg` save/load/reset; runtime visual verification NOT TESTED. |
| 3.3.0 | Crosshair selector with live preview and size/color/opacity/pulse controls | IMPLEMENTED | `UI_PARAZIT_CROSSHAIR_PREVIEW`, 16 shipped reticles + Off, registered cg_* cvars; runtime visual verification NOT TESTED. |
| 3.3.0 | Client CVAR configurator with search/categories/reset defaults | IMPLEMENTED | Curated registered-client-CVAR table, ownerdraw list, category/search filters, cycle/reset; forced server policy remains authoritative. Runtime keyboard test NOT TESTED. |
| 3.3.0 | Graphics profiles LOW/BALANCED/HIGH/ULTRA/CUSTOM and config import/export/backup/restore | IMPLEMENTED | 4 shipped profile cfg files using registered client CVARs (checked by test); custom save/load/backup/restore via `writeconfig`/`exec`; runtime test NOT TESTED. |
| 3.3.0 | Navigation fixes (ESC/BACK, click-through, accidental activation, 4:3/16:9/ultrawide) | NOT TESTED | Menu coordinates use 640x480 virtual space and pages close before opening another; actual input/focus/resolution walkthrough was not performed. |
| 3.3.0 | Multilingual documentation EN/RO/DE/HU/PL/FR | VALIDATED | Localized 3.4.0 summary appended to all six `docs/<lang>/index.md`; doc generator tests pass. Interface strings remain English like the ET stock UI. |
| 3.3.1 | Extended SQLite profile schema/migrations preserving existing data | VALIDATED | Additive schema, `PRAGMA user_version = 2`; `tests/profile_v2_test.py` C++ test and isolated ET:Legacy DB creation confirmed tables/indexes/quick_check. |
| 3.3.1 | Weapon statistics, match history, records, assists, achievements, prestige | VALIDATED (unit/DB) | Storage and profile protocol tested by `profile_v2` and build; live multi-match gameplay collection NOT TESTED. |
| 3.3.1 | Privacy controls and leaderboard visibility | VALIDATED (unit/DB) | `privacy_mask` and leaderboard exclusion verified by `profile_v2`; GUI toggle save runtime NOT TESTED. |
| 3.3.1 | Profile pages (service record, match history, privacy, prestige) | IMPLEMENTED | Native menu pages registered; protocol handlers compile; visual runtime NOT TESTED. |
| 3.3.1 | Database integrity checks, backups and rollback instructions | IMPLEMENTED | `PRAGMA quick_check` on open; existing verified backup scheduler preserved; rollback documented in Configuration Guide; full restore drill NOT TESTED. |
| 3.3.1 | XP farming protection | VALIDATED (existing) | Existing pair daily/cooldown limits retained; CTest suite passed. |
| 3.3.2 | Structured PRZAC log retention (`przac_logRetentionDays`) | IMPLEMENTED | Pruning function added at PRZAC init; runtime startup loaded config; actual old-line pruning NOT TESTED. |
| 3.3.2 | Native PRZAC Security panel, privileged detection summary, event filtering | IMPLEMENTED | `securitypanel`/`xsecuritypanel` + menu; role-gated (`evidenceReview`); panel interaction NOT TESTED. |
| 3.3.2 | Player reporting, evidence dashboard, MD5/Authenticode/SHA-256 rules preserved | VALIDATED (existing) | Existing C++/Python tests pass (`przac_*`, reports/evidence); no weakening or client-override introduced. |
| 3.3.2 | Report export (private CSV export) | IMPLEMENTED | `reportexport` requires `reportReview`, rate-limited 5s, writes sanitized 90-day CSV to `przac/reports/`; CSV rules and export DB query covered by CTest; runtime file-write on live server NOT TESTED. |
| 3.3.3 | Kill assists, multikill, killstreak, first blood, hitmarkers, damage indicators | VALIDATED (existing/build) | Existing features preserved; new notification toggles compile and are documented; live gameplay NOT TESTED. |
| 3.3.3 | Configurable gameplay notifications (individual CVARs) | IMPLEMENTED | `g_parazitNotifyAssist/Multikill/Streak/FirstBlood` default 1; tracking/XP unchanged; runtime toggle test NOT TESTED. |
| 3.3.3 | Automatic team balancing, spectator interface, secure reconnect/restore | VALIDATED (existing tests) | Preserved existing team balance, spectator and reconnect code; `auth_mapchange` CTest passes. Full two-client gameplay smoke NOT TESTED. |
| 3.3.4 | Existing admin commands, role privileges, audit, voting, rotation, backups preserved | VALIDATED (existing) | Existing command framework and tests compiled/passed; no permission bypass introduced. |
| 3.3.4 | Native Administration panel + server-authoritative `adminpanel` | IMPLEMENTED | Read-only dashboard requires admin level; actions forwarded to existing role-validated server commands; runtime panel/action test NOT TESTED. |
| 3.3.4 | Server-side writable CVAR configurator | FAILED | Client CVAR configurator implemented, but a server-policy write editor was not delivered in this checkpoint. |
| 3.4.0 | SQLite query/index performance | VALIDATED | Benchmark median leaderboard query 2.98 ms -> 0.12 ms (~25x) on synthetic dataset; indexes confirmed in runtime DB. |
| 3.4.0 | Other performance axes (memory, network, download, rendering, menu frame time) | NOT TESTED | No before/after measurements were performed for these axes in this session. |
| 3.4.0 | Windows x86/x64 builds and local package | VALIDATED | Both Release builds succeeded; packaged PK3/zip verified for content and SHA-256. |
| 3.4.0 | Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android, WASM builds | NOT TESTED | Not built locally in this session; existing CI workflows unchanged and must run. |
| 3.4.0 | Isolated dedicated server startup + DB migration | VALIDATED | ET:Legacy 2.86.2 loopback server loaded PK3/modules, PRZAC and SQLite; log excerpt and schema check in `validation/`. |
| 3.4.0 | Isolated graphical client full menu walkthrough + screenshots | BLOCKED | Client launched isolated with UI module loaded and no menu/module errors in log, but unattended connection/menu click-through and real screenshot capture were not verified; no PASS claimed. |
| 3.4.0 | Stable/Experimental release publication | BLOCKED | Intentionally withheld pending full runtime gates and explicit maintainer authorization. |
| 3.4.0 | Server stability audit (entity budget/reclaim, queued disconnects, Max-Lives GUID/NAT, campaign/mover guards, client index bounds) | IMPLEMENTED / VALIDATED (unit/build) | Changes compiled on Windows x64/x86; `parazit_stability_rules` and source guards pass; 64-player/map_restart/vid_restart runtime scenarios NOT TESTED. |
| 3.4.0 | SQLite atomic migration/profile transactions | VALIDATED (unit/build) | Schema/migration and profile save use `BEGIN IMMEDIATE`/`COMMIT` with rollback; `profile_v2` and `auth_mapchange` pass on x64/x86; production DB restore drill NOT TESTED. |
| 3.4.0 | NCS/XCS bounded transport and sync validation | IMPLEMENTED / VALIDATED (unit/build) | `parazit_ncs_transport` boundary/retry tests and source guards pass; legacy clients without `ncsproto=1` keep paced path; live reconnect/vid_restart NOT TESTED. |
| 3.4.0 | Hitbox mirrored lean modes 4-6 and advanced right torso zone | FIXED / VALIDATED (source/unit) | Standard/Advanced/Oriented lean right-vector negation confirmed; Advanced `_torsoRightBox` uses `ZONE_TORSO_RIGHT`; antilag opt-out/exact-frame fixes added; in-game visual hitbox verification NOT TESTED. |
| 3.4.0 | Stability audit report and regression guards | VALIDATED | `PARAZIT-3.4.0-Development-Reports/stability-performance-audit.md`, `tests/stability_audit_test.py` (33 guards), `parazit_ncs_transport` and `parazit_stability_rules` CTest targets pass. |
