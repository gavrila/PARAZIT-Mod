# PARAZIT-Mod 3.4.0 stability and performance audit

Date: 2026-12-24
Local tree: `parazit-3.4.0-development`, audit baseline `a0bf517` plus the
stability/performance change set recorded in `git log`.
Upstream reference: `jay1110/xmod` tag `dev-265`, commit
`6331efe35b666c8d24bcd3e6452b21f3d7186e1b` (2026-12-21).

The complete upstream source tree was cloned and compared with the local tree.
PARAZIT-Mod contains substantial PARAZIT/PRZAC/PROFILE/UI divergence, so only
compatible fixes with a verified local failure or a clear upstream safety
equivalent were ported. No protocol change is enabled for clients that do not
advertise the new capability keys.

## Priority 1 - Server stability

| Area | Finding | Action |
| --- | --- | --- |
| Entity lifecycle | `G_Spawn` could fail when expired event entities occupied the shared pool; flame chunks and impact effects had no reserve. | Added expired-event reclaim, `G_AvailableEntitySlots`, `G_ReserveEntitySlots` and `G_TryTempEntity`; guarded flame chunks, missile impacts, bullet impacts, MG42 impacts, M97 and rail trails. |
| Queued disconnects | Rejecting a connected client during map restart could leave the slot active while engine removal was requested. | Added `SEngine` pending-drop queue with token ACK, 30-second fallback and ClientBegin spectator quarantine. Only clients advertising `parazit_dropack=1` use it; older clients keep immediate engine removal. |
| Max-Lives GUIDs | GUID storage was 33 bytes while authenticated GUIDs are 40 characters; IP bans could hit unrelated NAT peers. | Storage is 41 bytes with length/dedup validation; fresh authenticated identity is checked at `authenticate`; IP Max-Lives bans removed. |
| Campaign/nextmap/warmup | `next` overwrote `shortname`, map list parsing used an unchecked 128-byte buffer, selected campaign index was wrong, duplicate campaign files could load, and invalid `currentCampaign=-1` was indexed. | Fixed field/buffer/index handling, bounded filename construction, skipped duplicate campaign file, guarded campaign access in init, ClientConnect, session data, LogExit and ExitLevel. |
| Campaign XP / config overflow | Legacy `g_axismapxp`/`g_alliedmapxp` used repeated `strcat` without a bound; chunk read/write could exceed buffers; campaign XP XCS messages could exceed reliable limits. | Added pure bounded map-history helpers keeping only complete maps that fit, validated chunk reads, cleared all chunk indices, bounded cvar values to 255 chars and XCS values to the reliable command budget. |
| Mover scripts | `gotomarker` duration could overflow `INT_MAX` or divide by a zero/negative speed. | Ported bounded duration calculation and `2 * ent->gDuration` acceleration/deceleration handling. |
| 64-player / client bounds | `G_parseStats` allowed index `MAX_CLIENTS`; intermission weapon stats allowed `> MAX_CLIENTS`; crosshair classified entity `MAX_CLIENTS` as a player and read `cgs.clientinfo[64]`. | Corrected all three to strict `< MAX_CLIENTS` / `>= MAX_CLIENTS` bounds. |
| SQLite transactions | Schema creation and in-place migrations were separate autocommit statements; profile avatar/title/privacy were two transactions. | Wrapped schema/migration and profile save in `BEGIN IMMEDIATE`/`COMMIT` with `ROLLBACK` on failure; existing `quick_check`, flush and verified backup behavior retained. |
| Crash logs | Validated ghost cleanup/prune, shutdown order and existing SQLite close/flush path; no invalid free was found in the current tree. | Retained existing fixes; added source guards. |

## Priority 2 - Client-server communication

| Area | Finding | Action |
| --- | --- | --- |
| NCS values | Any value up to 1023 bytes was accepted although `ncs <index> "<value>"` can exceed the 1022-byte reliable payload limit; quotes/newlines could alter commands. | Added `ParazitNcsValueFits`; rejected invalid values before replacing the last usable entry and logged the index without contents. |
| Reliable command overflow | On map restart or `vid_restart` the legacy sender could emit six commands per frame per client while loading clients could not acknowledge them. | Ported compatible window transport: new clients advertise `ncsproto=1`; server sends at most four 1022-byte data commands plus one `ncsblock` marker, waits for `ncsack`, retries markers at most twice at 2-second intervals. Legacy clients receive one command per 100 ms. |
| Request resync | `xmod_request` restarted the full sync for every request; stale/repeated requests could trigger redundant floods. | Added optional 30-bit request IDs with wrap-safe freshness checks, older-request rejection, duplicate confirmation throttling, and `parazit_sync_started` reply; clients retry unconfirmed requests every 2.5 seconds. Request-less legacy requests remain supported at one per two seconds. |
| XCS commands | XCS values were not length/quoting checked and the local multi-command endgame phase returned one sent count for up to three commands. | Added `ParazitReliableValueFits`, full command checks and exact per-command budget accounting; rejected malformed/oversized commands without injection. |
| Client NCS buffer | Client rebuild could partially overwrite offsets/data on overflow before reporting failure. | Rebuild now prepares a temporary layout first; on overflow it keeps the previous usable resource table and skips registration. Client also accepts single or batched `ncs` index/value pairs. |
| `vid_restart` / reconnect | Client cgame reload requests NCS/XCS resend, ACK retries and request retry were absent. | Implemented retry state in `cg_view.cpp`, init request ID detection from `parazit_syncAck`, and ACK/block handlers in `cg_servercmds.cpp`. Live in-game validation is still required. |

## Priority 3 - Hitbox accuracy

| Area | Finding | Action |
| --- | --- | --- |
| Mirrored lean modes 4-6 | Upstream commit `e75bd58` fixed mirrored lean by negating `axis[1]` (AnglesToAxis `axis[1]` is LEFT); the local tree already contains this fix in Standard (4), Advanced (5) and Oriented (6) models, and Basic/Etmain match upstream. | Confirmed by complete file diff and added source guards for all three modes. |
| Advanced mode 5 right torso | `_torsoRightBox` was constructed with `ZONE_TORSO_LEFT`; upstream `ace2dda` fixes this to `ZONE_TORSO_RIGHT`. | Applied the fix and regression guard. |
| Anti-lag opt-out / timing | `cg_delag` missing key was treated as opt-out; `TraceContext` ignored `pers.antilag`; `g_antilag 0` did not disable rewind; exact-frame hits still allocated/lerped a ghost. | Restored upstream-compatible opt-out, `g_antilag` gate and exact-frame `hmUpper = hmLower` assignment; retained local ghost prune/cleanup hardening. |

## Validation performed in this session

- Windows MSVC x64 Release build: PASS, including `qagame`, `cgame`, `ui` and all tests.
- Windows MSVC x86 Release build: PASS, including modules and tests.
- CTest x64 Release: 19/19 PASS (`parazit_ncs_transport` and `parazit_stability_rules` added).
- CTest x86 Release: 19/19 PASS.
- Python tests: `stability_audit_test.py` PASS (33 source guards); generated configuration release test PASS; combat media package 15 PASS; debriefing contract 5 PASS; player profile menu 6 PASS. Full discovery ran 42 tests with the known Windows-only `crash_supervisor_test` environment error (`systemd-analyze` unavailable); no new failures.
- Generated configs/client reference/CVAR history: regenerated and verified (`parazit_syncAck`, `ncsproto`, `parazit_dropack` documented).

## Not validated / remaining

- Live two-client and 64-bot map_restart, `vid_restart`, reconnect and NAT/Max-Lives scenarios were NOT TESTED in this session.
- In-game hitbox visual verification in lean modes 4-6 was NOT TESTED; only source parity and guards were checked.
- Linux/macOS/Android/WASM builds and CI for this change set remain pending.
- Package hashes/artifacts in the existing reports were not regenerated for this source change set.

## Upstream comparison limits

- Upstream-only HUD editor, HUD Studio, UI/theme, gameplay balance and new feature commits were not ported; the task scope is stability and performance.
- Upstream `xmod_drop`/`ncsblock`/`ncsack` mechanisms were adapted behind new opt-in capability keys so existing supported ET clients keep their original command behavior.
