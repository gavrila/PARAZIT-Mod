# PARAZIT-Mod 3.4.0 Development Progress

## Active branch and baseline

- Development branch: `parazit-3.4.0-development` (created from `dd8e259`, the 3.2.6 development/Stable baseline).
- Validated source commits: `c98dac385a44c50a2ecad439a1f73caf79a8a3ce` (native UI, Profile 2.0, PRZAC retention/admin panels, notification switches, docs/configs/tests), `4f16480f145b963106dff02a5c22c9e1c7c44886` (admin panel reports/actions routed through the existing chat admin parser) and `2cd1757c0f25b735eb2943ff61a29c72cc8688ec` (bounded private CSV report export with review permission, CSV rules and tests).
- Reports commit: see `git log` after `2cd1757` (adds/updates `PARAZIT-3.4.0-Development-Reports/` and this progress record).
- Backup branch: `backup/pre-340-dd8e259` at `dd8e259`.
- Published `main` and tag `v3.2.6` were not modified. No release was published and nothing was pushed.
- Untracked local inputs `TASK.txt` and `prz_logo.webp` were preserved untouched and are not committed.

## Completed checkpoints

### Checkpoint 1 - Repository audit

- Audited existing 3.2.6 systems: 24 menu files, custom ownerdraw UI, Profile/SQLite tables, reports/evidence dashboard, PRZAC server/module checks, server administration commands, existing combat effects, assists, hitmarkers, damage indicators, team balancing, backups and reconnect logic.
- Avoided duplicate implementation of existing systems: additive schema migration and additive command protocol fields are used instead of replacing existing tables/commands.

### Checkpoint 2 - Profile 2.0 (`3.3.1`) and SQLite performance (`3.4.0`)

- Added additive SQLite schema (`PRAGMA user_version = 2`): `player_meta`, `player_records`, `player_weapon_stats`, `match_history`, `player_achievements`, `admin_audit_log` and indexes.
- Added per-weapon deltas, match history rows, assists, records, prestige claims, achievement unlocks and privacy mask enforcement in the leaderboard query.
- Added `parazit_profile_prestige`, optional fourth privacy argument for `parazit_profile_save`, and additive server/client commands (`parazitprofilemeta`, `parazitweapon`, `parazitmatch`) while keeping the legacy `parazitprofile` protocol intact.
- Added Profile 2.0 pages: service record, match history, stats/achievements/privacy/prestige controls.
- Added `tests/profile_v2_test.cpp` (CTest) and `build-tools/benchmark_sqlite.py`.
- Measured SQLite leaderboard query median: 2.98 ms without new index vs 0.12 ms with index on synthetic 5,000-user/20,000-match data (~25x).

### Checkpoint 3 - Native UI redesign (`3.3.0`)

- Added original generated theme in `pak/ui/prz340/` and shaders in `pak/scripts/parazit_theme.shader`; original `przclean/logo.tga` reused unchanged.
- Rebuilt `ingame_main`, `parazit_main`, `parazit_options` with `^1PA^3RAZ^4IT^2-Clan` branding and working navigation.
- Added `pak/ui/parazit_hub.menu`: Security, Administration, Server Information, Config Profiles, HUD Editor, Crosshair Selector, Client CVAR Configurator and Weapon Information pages.
- Added native ownerdraws `UI_PARAZIT_CROSSHAIR_PREVIEW` and `UI_PARAZIT_CVAR_LIST`; added cgame HUD widgets (`cg_parazitHudClock`, `cg_parazitHudStats`, `cg_parazitHudPerf` with X/Y/Scale/Opacity).
- Added four graphics profile cfg files with only registered client CVARs; added UI handlers for HUD save/load/reset, config save/load/backup/restore, CVAR filtering/cycling/reset, server info refresh and admin actions.

### Checkpoint 4 - PRZAC 2.0 (`3.3.2`), panels and notifications (`3.3.3` / `3.3.4`)

- Added `przac_logRetentionDays` retention pruning at PRZAC init (timestamped lines only; malformed lines retained).
- Added server-authoritative `securitypanel` and `adminpanel` handlers with rate limits, role checks (`evidenceReview` / admin level) and no credentials or raw log disclosure.
- Added cgame handlers for `xsecuritypanel`/`xadminpanel`, UI security/admin refresh, private player reporting/evidence links and whitelisted admin action forwarding (`parazitAdminCmd`).
- Added `g_parazitNotifyAssist`, `g_parazitNotifyMultikill`, `g_parazitNotifyStreak`, `g_parazitNotifyFirstBlood`; tracking, XP and records remain unchanged.
- Preserved existing PRZAC protections and permanent removals; no old withdrawn arsenal or external media package is referenced.

### Checkpoint 6 - Private CSV report export (`3.3.2` continuation)

- Added `reportexport` server client-command handler in `src/game/parazit_main_ext.cpp`: requires authenticated `reportReview`, 5-second per-slot rate limit, bounded to 1000 sanitized rows from the last 90 days, writes `przac/reports/reports-<epoch>.csv` under the server mod folder, returns only the relative filename, never broadcasts.
- Added `ReadPlayerReportsForExport` in `src/game/parazit_report_store.h` and `Database::readReportsForExport`.
- Added `src/bgame/parazit_csv_rules.h` with uniformly quoted, length-bounded ASCII fields and spreadsheet formula-injection neutralization; added CTest `parazit_csv_rules`.
- Added Evidence Review button `EXPORT REPORTS CSV (REVIEW)`, UI script `parazitReportExport`, cgame `reportexport` command registration and server-error feedback display.
- Validation after this checkpoint: Windows x64/x86 builds succeed; CTest 17/17 passed; UI/config/profile/menu Python tests passed; package rebuilt and SHA-256 updated in reports. Live file-write export runtime test NOT TESTED.
- Added 14 files/changes in commit `2cd1757c0f25b735eb2943ff61a29c72cc8688ec`.

### Checkpoint 5 - Configuration, documentation and version metadata

- Updated version metadata to 3.4.0 (`releaseChannel = experimental`).
- Regenerated `parazit/parazit.cfg`, `pkg/parazit.cfg.m4`, `pkg/parazit-bind.cfg`, server/client CVAR references and CVAR history.
- Added descriptions for new server/client settings and documented 3.4.0 behavior in `README.md`, `CHANGELOG.md`, configuration/PRZAC/server setup/manual test docs and all six localized index files (EN/RO/DE/HU/PL/FR).

### Checkpoint 7 - Stability and performance audit (`3.4.0`, 2026-12-24)

- Compared the complete local source tree against upstream Xmod `dev-265` (`6331efe35b666c8d24bcd3e6452b21f3d7186e1b`). Full findings and compatibility limits are in `PARAZIT-3.4.0-Development-Reports/stability-performance-audit.md`.
- Server stability: entity budget and expired-event reclaim; bounded flame/impact/rail temp entities; opt-in queued disconnect ACK transport; full 40-character Max-Lives GUID storage and NAT-safe GUID-only enforcement; campaign parser and invalid-campaign guards; bounded campaign XP history/cvars/chunks; mover duration validation; strict client index bounds in match stats, intermission stats and crosshair classification; atomic SQLite schema migration and profile save transactions.
- Client-server communication: NCS/XCS value/command validation; opt-in acknowledged `ncsproto` transport with bounded four-command windows, `ncsblock`/`ncsack`, marker/ACK retry limits and legacy 100 ms fallback; wrap-safe request IDs and `parazit_sync_started`; atomic client NCS rebuild; `vid_restart` request/ACK retry state.
- Hitbox accuracy: advanced mode 5 right torso zone corrected to `ZONE_TORSO_RIGHT`; confirmed mirrored lean right-vector fix in modes 4-6 (already present and now guarded); restored `cg_delag` opt-out/default, `g_antilag` gate and exact-frame antilag snapshot handling.
- Added `tests/parazit_ncs_transport_test.cpp`, `tests/parazit_stability_rules_test.cpp` and `tests/stability_audit_test.py`; regenerated server/client/CVAR references.
- Validation: Windows x64 and x86 Release builds succeeded; CTest 19/19 passed on both architectures; Python stability audit (33 guards), debriefing (5), profile menu (6), combat media (15) and configuration release (5) passed; full Python discovery ran 42 tests with only the known Windows `crash_supervisor_test`/`systemd-analyze` environment error.
- Runtime in-game validation (64-player/map_restart/vid_restart/reconnect/hitbox visuals) NOT TESTED in this session; Linux/macOS/Android/WASM CI pending. No release or push performed.

## Validation evidence

- Windows x64 Release modules: build succeeded (`build/msvc-x64`).
- Windows x86 Release modules: build succeeded (`build/msvc-x86`).
- CTest x64 Release: 17/17 passed, including new `profile_v2` and `parazit_csv_rules` tests.
- Python tests: 41 passed; `crash_supervisor_test` could not be imported on Windows because `systemd-analyze` is unavailable (environment blocker for that Linux-only check).
- Generators: `generate_server_configs.py --check`, `generate_client_reference.py --check`, `generate_cvar_history.py --check` all passed.
- Packaging: `package_release.py --platforms windows-x86 windows-x64` verified package contents and integrity.
- Runtime server smoke (isolated loopback, custom `fs_game` directory without external media): ET:Legacy 2.86.2 dedicated server loaded `parazit-3.4.0.pk3` (361 files), initialized PRZAC and SQLite, created schema `user_version 2`, `PRAGMA quick_check = ok`.
- Visual client/menu interaction and screenshots: NOT COMPLETED in this session (see `PARAZIT-3.4.0-Development-Reports/feature-status.md`); client smoke reached UI module load/renderer init with no menu/module errors in log, but unattended connection/menu walkthrough and screenshot capture were not verified. No pass is claimed.

## Remaining work / resume instructions

1. Run an interactive or UI-automation runtime pass on a desktop session covering every new menu, HUD editor, crosshair preview, CVAR configurator, profile pages, security/admin panels, graphics profiles, save/load/reset, ESC/BACK, 4:3/16:9/ultrawide, and capture real in-game screenshots.
2. Run CI matrix for Linux x86/x64/ARM64, macOS Intel/Apple Silicon, Android and WASM; fix any platform compiler issues. Only Windows x86/x64 were locally built here.
3. Run Linux `crash_supervisor_test` where `systemd-analyze` is available.
4. Complete a full two-client gameplay regression smoke (PRZAC ForceCvar with PRZAC off, tactical ping privacy, reconnect, map end/READY, existing features) before any publication decision.
5. Do not publish the 3.4.0 candidate or update Stable tags/releases without explicit maintainer authorization and all required gates passing for the exact commit.

## Key files

- Profile/DB: `src/game/parazit_database.*`, `src/game/parazit_globals.*`, `src/cgame/cg_servercmds.cpp`, `pak/ui/parazit_playerprofile.menu`, `tests/profile_v2_test.cpp`.
- UI: `pak/ui/parazit_hub.menu`, `pak/ui/parazit_main.menu`, `pak/ui/ingame_main.menu`, `pak/ui/parazit_options.menu`, `pak/ui/prz340/*`, `pak/scripts/parazit_theme.shader`, `src/ui/ui_main.cpp`, `src/cgame/cg_draw.cpp`, `src/cgame/cg_main.cpp`.
- Panels/PRZAC/admin: `src/game/parazit_main_ext.cpp`, `src/game/przac/przac_server.cpp`, `src/cgame/cg_consolecmds.cpp`.
- Reports: `PARAZIT-3.4.0-Development-Reports/`.
