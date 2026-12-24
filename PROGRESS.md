# PARAZIT-Mod development progress

Updated: 2026-12-24
Current version: **3.4.0 (local release candidate)**
Current task: Phase 1 final blocker resolution completed; Phase 2 3.5.0 not started.
Branch: `parazit-3.4.0-development` (local only; no push/publish).

## Completed in this session

- Investigated the reported 1199 ms hitch in final63 log: 100 ms after `map_restart`; all hitches correlate with startup/map/map_restart synchronous load; zero steady-state hitches; 30.1 min stress remains valid.
- Task 3 hitbox runtime validation: visual overlays modes 4/5/6 standing/crouch/prone/lean-left/lean-right (15 screenshots); real client hit traces for standing HEAD/TORSO across modes 4/5/6, crouch ARM_LEFT and prone TORSO_LEFT (mode 5); yellow hit flashes; antilag `snap.lerp` vs `cg_delag 0` delta 0/no rewind. Moving-target hit and lean-hit registration NOT TESTED.
- Client compatibility: capability-less ET:Legacy test client 63 bots + 1 human, vid_restart/map_restart/reconnect 0 bad/overflow; ET 2.60b capability-less connect/join/limbo + 8 bots + map_restart 0 bad/overflow; modern clients capability keys 1; real 3.2.6 client disconnects itself by Version Mismatch guard (by design).
- Transitions/persistence: campaign oasis->battery timelimit transition (single), repeated map changes/map_restart with 8 Omni-Bot bots preserved, client reauth; XP save/restore and Profile live save persisted.
- DB/PRZAC: backup verified snapshot + rotation; restore+restart; quick_check ok; retention; live CSV export + permission denial; server restart persistence.
- Discovered defect: ET:Legacy `sv_floodProtect 1` silently dropped cgame admin/report client commands during PRZAC module scan. Fixed in `src/cgame/cg_consolecmds.cpp` (queue until 1 s quiet window); rebuilt x64/x86 cgame; live `/reportexport` PASS with `sv_floodProtect 1`.
- Real 3.2.6 vs 3.4.0 server comparison at 16/32/48/63 bots, 60 s each; CPU/RAM/status/hitches/bad/overflows recorded; no overall gain claim; client/profiler/network metrics NOT TESTED.
- Final builds: x64 Release, x86 Release, x64 Debug PASS; CTest 20/20 all three; Python 51/50/1 known Windows `crash_supervisor_test` error; generators 424 server CVARs / 530 client registrations / 1,504 history.
- Final package rebuilt: PK3 `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402` (345 files, 46/46 original 3.2.6 UI files verified; no redesign/private files); ZIP `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb`.
- Reports/docs updated (including new hitch, compatibility fallback, DB/PRZAC, performance comparison reports; updated readiness/matrices/checksums).

## Running / known state

- All isolated test server/client processes were stopped; no production server or unrelated process touched (port 27960 unrelated PID never touched).
- Tracked branch has local final commit and local annotated RC tag `v3.4.0-rc1`; no push, remote tag or release published. 3.2.6 Stable untouched; `TASK.txt` and `prz_logo.webp` preserved/untracked.

## Next work (Phase 2 — 3.5.0)

Not implemented/validated yet. Implement each 3.5.0 feature behind an individual CVAR with classic behavior when disabled, preserve original 3.2.6 UI and 3.4.0 backend, add tests, runtime validate, then package/tag. See `ROADMAP.md` and `KNOWN_ISSUES.md`.
