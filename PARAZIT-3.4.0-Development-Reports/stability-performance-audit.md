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

## Priority 4 - Omni-Bot stability

| Area | Finding | Action |
| --- | --- | --- |
| Deferred map goals | `AddDeferredGoal` called fatal `G_Error` at the buffer limit and accepted any entity; deferred goal submission relied only on a stale ready flag. | Overflow now drops extra goals with one warning; non-MG42/null entities are ignored; submission/update/delete require `IsOmnibotLoaded()`. |
| Init/shutdown/caches | Double init could leak an interface; shutdown and map restart left stale deferred goals, smoke-grenade and MG42 cache state; `omnibot_playing` was not cleared when disabled. | `Bot_Interface_Init` is idempotent, releases the interface on failed DLL load and sets `omnibot_playing=0` when disabled; shutdown/init-handles reset deferred goals, smoke cache and MG42 state. |
| Handles and events | Entity handles and client event targets were indexed without bounds/client checks; `Bot_Event_EntityCreated` dereferenced a possibly null entity for the smoke cache; bot console args/MG42 names were unbounded. | Added `ValidEntityIndex`/`ValidBotClient`, bounded `EntityFromHandle`/`HandleFromEntity`, null-safe entity created/deleted paths, `Arguments::MaxArgs` clamp, `Q_strncpyz` MG42 names and 64-entry MG42 cache cap; `CheckForSuicide` guards zero reinforcement timers. |
| Disabled / carried bots | On map restart with Omni-Bot disabled or DLL missing, carried bot slots could persist; managed fill bots were not dropped. | `ClientConnect` rejects `isBot && !firstTime` when disabled/unloaded; `PRZRosterFrame` drops tracked fill bots and resets roster difficulty. |
| Fill roster | Managed bot add path did not validate name/library state. | `Bot_Interface_AddManagedBot` requires loaded library and non-null name; update loop clamps `g_maxclients` to `MAX_CLIENTS`. |
| Runtime evidence | Installed Omni-Bot 0.93 runtime detected under ET:Legacy; isolated dedicated server tested with managed fill bots and 60-bot stress. | PASS: init, fill roster, `map_restart`, disable drop (`omnibot_playing=0`, no fill bots), re-enable, 60 bots in 64 slots, map change to `radar`, clean quit; see `validation/runtime-omni-bot-stress.md`. |

## Priority 5 - Performance and stress follow-up

| Area | Finding | Action / measurement |
| --- | --- | --- |
| SQLite writes | Index benchmark existed, but write transactions had no reproducible measurement. | Extended `build-tools/benchmark_sqlite.py` with `save_player_totals` batch, `record_match`, `record_progress_kill` and `set_player_profile`: totals flush 623.77 ms -> 8.52 ms (73.21x) vs autocommit; other writes 1.6-2.0x faster. Reads: leaderboard 2.70 ms -> 0.19 ms (13.87x). |
| Server entity counters | `G_RunFrame` scanned all entities four times per frame for team landmine/tripmine counters. | Added `G_CountTeamExplosives` single pass; synthetic 1,024-entity benchmark 6.70 us -> 1.80 us/frame (3.72x). |
| Artillery hints | Every living player scanned all entities every frame for pending friendly artillery. | `G_RefreshArtilleryThreats` gathers once per server frame and checks with pure `ArtilleryThreatNear`; 64-client synthetic benchmark 14.20 us -> 2.30 us/frame (6.17x) with 11 pending shells. |
| Airstrike configstring | Rebuilt the info string with repeated key scans every frame. | Single bounded `Com_sprintf` preserving key order/values, with `G_TeamMaxArtillery()` read once. |
| NCS validation | `ParazitNcsValueFits` formatted a `snprintf` prefix on every call during full resyncs. | Single-pass control/length check with digit-based prefix length; microbenchmark ~203.6 ns -> 55.6 ns/call (~3.7x); CTest boundary cases still pass. |
| 64-slot team info | Runtime stress exposed `tinfo` exceeding the 1022-byte reliable command limit for a 60-player team (engine dropped/truncated the command on every update). | Team cache enlarged to 4096 bytes; legacy clients get a bounded `tinfo` prefix; `parazit_tinfo=1` clients get ordered `tinfo2` chunks; Omni-Bot clients are skipped for this HUD-only update. CTest `parazit_tinfo_rules` + runtime stress verify `RELIABLE_OVERFLOW_LINES=0`. |
| Client/HUD audit | Reviewed `CG_DrawActiveFrame` frame hooks, `CG_UpdateCvars`/forced cvars, compass voice loop, scoreboard/fireteam loops and MultiView capture. | No behavior-preserving client-side loop change with measurable offline evidence was identified; rendering/HUD frame timing remains NOT TESTED. |

## Validation performed in this session

- Windows MSVC x64 Release build: PASS, including `qagame`, `cgame`, `ui` and all tests.
- Windows MSVC x86 Release build: PASS, including modules and tests.
- CTest x64 Release: 20/20 PASS (adds `parazit_ncs_transport`, `parazit_stability_rules`, `parazit_tinfo_rules`).
- CTest x86 Release: 20/20 PASS.
- Python tests: full discovery 53 tests, 52 pass; only the known Windows-only `crash_supervisor_test` error (`systemd-analyze` unavailable). Focused: `stability_audit_test.py` 33 guards PASS, `omnibot_stability_test.py` 6 PASS, `hotpath_regression_test.py` 5 PASS, UI redesign 9 PASS, player profile menu 6 PASS, debriefing 5 PASS, combat media 15 PASS, configuration release 5 PASS.
- Generated configs/client reference/CVAR history: regenerated and verified (564 client registrations/529 names, 1,538 historical records; `parazit_syncAck`, `ncsproto`, `parazit_dropack`, `parazit_tinfo` documented).
- Isolated ET:Legacy dedicated server: Omni-Bot 0.93 load, managed fill bots, `map_restart`, disable cleanup (`omnibot_playing=0`, no fill bots), 60-bot 64-slot stress, map change to `radar`, clean quit exit 0, zero reliable-overflow lines.
- Local package rebuilt from final source (`build/release-3.4.0-final`): PK3 zip integrity OK, 363 files, no private/runtime files; new SHA-256 values recorded in `validation/build-and-test-results.md`.

## Not validated / remaining

- Graphical client unattended connection did not complete past server-address resolution; live `tinfo2` chunk reception, client `vid_restart`, reconnect synchronization, interactive menus and two-client human gameplay were NOT TESTED/BLOCKED in this session.
- In-game hitbox visual verification in lean modes 4-6 was NOT TESTED; only source parity and guards were checked.
- Linux/macOS/Android/WASM builds and CI for this change set remain pending (no local toolchains).
- Profiler-based full frame timing, rendering/HUD timing, memory and network throughput benchmarks were NOT TESTED (only synthetic offline microbenchmarks recorded).

## Upstream comparison limits

- Upstream-only HUD editor, HUD Studio, UI/theme, gameplay balance and new feature commits were not ported; the task scope is stability and performance.
- Upstream `xmod_drop`/`ncsblock`/`ncsack` mechanisms were adapted behind new opt-in capability keys so existing supported ET clients keep their original command behavior.
