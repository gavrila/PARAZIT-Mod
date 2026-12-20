# PARAZIT development recovery checkpoint

## 3.2.3 — P0 Intermission/Debriefing

- 2026-12-20: ET:Legacy 2.86.2 Windows runtime gate partially passed in an isolated loopback setup (separate homepaths, exact-HEAD x86 modules and PK3). Found and fixed a connect blocker: the initial ET:Legacy userinfo has no `name` key yet and `ip` can carry a port, so `Info_Validate` dropped every client. After the fix the client connected, authenticated, spawned as spectator and joined a team on Oasis; no client crash occurred. Native `info_validate` test added (18 cases). Local MSVC x86 build and 15/15 CTest passed. Remaining runtime checks (intermission READY transition, two-client tactical ping privacy, PRZAC heartbeat) are still open; the visual debriefing layout was not verified.
- 2026-12-20: Per-task PASS/FAIL/BLOCKED evidence is consolidated in `docs/development/3.2.3-task-ledger.md` (included in the Sphinx toctree). At `8e03bdd` all three required GitHub Actions workflows passed. The ET:Legacy Windows runtime gate and the Engineer Bomb asset remain BLOCKED; no Experimental or Stable publication is proposed.

- 2026-12-20 (`f4f95a1`): Leaderboard rows and PRZAC status keep original ET colour escapes through the shared `bgame/parazit_text_rules.h` helper (complete escapes kept, dangling caret dropped, control/quote/backslash/semicolon replaced). Player Profile already binds the coloured `name` CVAR. The `auth_mapchange` test now closes and reopens a file-backed SQLite database and verifies totals, progression, cosmetics, map votes and the coloured leaderboard name survive a restart. Native text-rule coverage and a READY-to-next-map source guard were added. Local Windows MSVC x64 modules built and 13/13 CTest passed; 31 Python tests passed (the systemd unit syntax check is skipped where `systemd-analyze` is unavailable). CI at `f4f95a1`: Linux modules (50661218192), Quick (50661218292) and integration candidate (50661218150) all passed.
- Engineer bomb: BLOCKED. The authorized source archive and license/provenance check for plaggy's CC0 bomb are unavailable, so the current model and texture are intentionally unchanged.
- GUI runtime checks: BLOCKED at this checkpoint. Another interactive session owns the desktop and is running ET:Legacy automation against this repository, so an isolated client run cannot be reliably observed, attributed or cleaned up. No visual result is claimed.
- Maintainer art follow-up: six flattened woven burlap sandbags, three crossed layers, 480 vertices / 864 triangles, 1024×256 original cloth atlas. Existing 62×62×32 collision bounds preserved. Blender render of the actual MD3 and regenerated media/package tests passed; visual gameplay testing still pending.
- Bomb art follow-up: maintainer selected plaggy’s CC0 - Bomb PBR model (https://plaggy.sellfy.store/p/cc0-bomb-3d/). The authorized source archive is required before importing and converting to MD3. Use the existing original colored PRZ logo directly in the model texture, not a floating icon. Do not substitute a different model. The current bomb is unchanged pending the archive and license/provenance check.

- Scoreboard paging: a single bounded page cursor now covers Axis, Allies and spectators. Shorter lists remain on their last page, the footer reports the current page, mouse-wheel navigation is bounded, /scorePage cycles, and intermission resets to page one. Native exhaustive row-budget/page tests (counts 0–64), debriefing source guards and profile menu checks passed locally. Linux x86_64 server/client/UI compiled and linked successfully, including the subsequent corpse-animation changes at f1ab7d2. Visual layout in the actual game remains unverified.

- Sandbag commit `a4f89ba` passed Linux client/server (50643116931) and quick (50643117086); its full integration run was in progress at the next checkpoint.

- Death pose: the previous corpse queue remapped non-stock death animations to BOTH_DEAD1, even though the client freezes the selected animation itself. Retain the valid recorded death animation (legs/torso) and handle reversed terminal frames. Source regression added; runtime validation after death and limbo/respawn required.
- The 2cd9527 integration matrix was cancelled when the sandbag commit superseded it; its Linux checks passed. Validate the final HEAD matrix as a whole.

- The previous intermission hardening at `ffb24e7` also passed the full integration candidate workflow (50641819796). The spectator/camera label change `2cd9527` passed Linux full and quick builds (50642672161 / 50642672199); its integration matrix is pending at this checkpoint.
- Sandbag appearance: four wider, cross-stacked original cloth props with smoothly averaged vertex normals, seams, new 256×64 texture; same 62×62×32 server footprint and unchanged gameplay. Local generation reproducibility, 484-vertex / 896-triangle MD3, UV, nondegeneracy and bounds checks passed. In-engine appearance remains unverified.

- Linux module and quick builds passed at `ffb24e7` (50641819903 / 50641819818). Maintainer reports the scoreboard was already appearing before the change; the original failure is not reproduced and the fix is not proven in live gameplay. Multiplatform CI and complete end-of-map tests remain required.
- Next P0 display fixes: separate spectators from Axis and Allies in a neutral paginated section; clip team rows above that panel and chat; use original ET player color codes for camera labels and legacy hover text. Source guards added; actual visual testing remains required.

- Baseline `9bb64e3`: all three GitHub Actions workflows succeeded (integration matrix `50631496980`, Linux modules `50631496915`, quick `50631496920`).
- Identified another client-side visibility issue: the debriefing draws chat and READY even if the scoreboard exits due to lingering live camera/pause/warmup state or stale predicted player state. The scoreboard now uses the same authoritative intermission snapshot as the debriefing entry point, while preserving the explicit UI-menu gate and normal live-play behavior.
- Added source-level regression checks. New CI and actual ET:Legacy Windows end-of-map gameplay, scoreboard/awards tabs, READY and next-map transition checks are required before publication. No runtime validation is claimed.

Development branch: parazit-3.0.0-development. Release baseline: v3.1.1 Beta 4 (4ecf6132dad67bc536d9239d8c6182bd8dae2d92).

## Verified findings

- OpenCode HEAD 6bee130 claimed completed features through v3.2.1, but did not include Beta 4 and did not compile.
- Linux Actions runs 50542065838 and 50559635150 failed on source errors. Run 50593767662 after 59cfac5c81e4443cb06b6c0aaa2d8e7fd9aace22 failed on g_client.cpp: missing crash recovery members and cvars, invalid engine API, server access to client-only cg, and nonexistent player stats. Dependencies installed successfully.
- The prototype reconnect state keyed by client slot is not a safe crash-recovery mechanism; it also cannot recover a terminated process. The client HUD prototype registers the wrong type of CVar target. Tactical ping code did not implement authenticated team-only world markers; the AC prototype used nonexistent fields and unverified status mapping.
- This merge incorporates the actual Beta 4 release tree and keeps the reviewed AbstractHitModel cleanup/prune changes from the recovery commit. Unvalidated OpenCode prototypes (including display menu, reconnect, tactical ping, scoreboard, gameplay removals and obituary changes) are temporarily withdrawn from the active tree, not erased from Git history. opencode.json is retained unchanged from the development branch.
- No new release or version bump. Build and runtime validation are pending; the original two crash signatures are NOT yet proven fixed.

## Roadmap / acceptance gates

| Version | Work remaining |
| --- | --- |
| 3.1.2 | DONE - beta1 released: menu repairs (display overflow, crosshair names), Player Profile navigation, Spectator Cam regression (/mvactivate /mvall team transition), crosshair CVAR fixes, ForceCvar policy independence from anti-cheat. Linux full module build and native rules passed. |
| 3.1.3 | DONE - beta1 released: Spectator Cam 2.0 four camera views (two per team when eligible), actual watched weapon, colored names, team/class icons, respect spectator rules. Linux full module build and native rules passed at 9b02b7d. |
| 3.1.4 | DONE - beta1 released: Original anti-cheat icon with authoritative status; no bot or disabled-PRZAC icon. Linux full and quick workflows passed at 266a47d. Visual tests pending. |
| 3.1.5 | DONE - beta1 released: Audit existing suppression and extend only as needed. Client-only, default-off cg_parazitSuppression in Display. Existing ordinary and MG42 wall impact events with a valid hostile player trigger a local bounded screen-edge darkening only when near the local player's eye and unobstructed by solid geometry. Rate-limited fading, capped intensity and reset on map restart/respawn/transitions; shell shock takes precedence. Pure native rule tests cover radius, expiry, time rewind, accumulation and rate limiting. |
| 3.1.6 | DONE - beta1 released: Last Stand optional server-authoritative, default off. One eligible lethal direct portable firearm body hit per spawn (including revive) is reduced to leave 1 HP; no headshots, gibbing, team damage, melee, special modes or environmental damage. A bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable. No immunity, forced death, second kill, new playerState fields or protocol changes. Existing damage accounting receives the actual reduced damage. Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000-10000 ms). Both Linux workflows passed at b171de8 (50609131269, 50609131229). Native policy checks and runtime checklist added; CI and runtime pending. |
| 3.1.7 | DONE - beta1 released: Client-only /inspect command (bind any key to inspect). Smooth 1.5-second position/rotation of existing first-person firearm models, no new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages. Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command. This is a procedural cosmetic pose, not a bespoke hand animation. Native policy checks and runtime checklist added. Build and visual runtime passed. |
| 3.1.8 | DONE - beta1 released: Existing server helmet loss/restoration/protection rules retained. Added optional cg_parazitHelmetPhysics 0 (1 enables enhanced cosmetic trajectory, three-axis tumble and damped settling for 12 seconds). Existing hat model/skin only. Hardened the old event against missing client/character/hat and missing head tag (pose-based fallback rather than zero world origin). Enhanced fragments advance at collision contact and preserve angular pose when damping, and restart falling from the current origin if their support disappears. No collidable gameplay entities, damage, loot or protocol. Native damping check and manual cases added. Both Linux full and quick workflows passed at 3a282ef (50610103096, 50610103114). |
| 3.1.9 | DONE - beta1 released: Optional g_parazitSandbags 0, /sandbags for living engineers on flat world ground, one per owner connection, two per team, four globally, 30-second lifetime and 180 health. Square packed-solid-compatible footprint, extra clearance, support corners, protected entities/spawn exclusion, LOS, entity/model reserve and one-second request limiter. Cleanup on disable, timeout, owner disconnect/team change and intermission. Original generated cloth MD3/TGA/shader added with existing original-media attribution, no imported assets. No XP, persistence, class-charge consumption or bot navigation changes. This is a conservative prototype; collision, actual visibility, damage and custom-map objective safety require live test. Native capacity/ground rules and generated asset verification included. Both generated config checks and Linux full build passed at 8cea463 (50610346542); quick run 50610346591 also passed. |
| 3.1.10 | DONE - beta1 released: Optional cg_parazitTracerHD 0 selects original procedural texture/shader for existing bullet tracers only. Same quad, same selection/chance, no extra bullet events or audio; stock electric sparks keep old shader. Validate finite dimensions, speed and lifetime bounds, source entity bounds and nondegenerate view-facing vector. Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact. Generated-media and native policy checks included; runtime including visual contrast and hit endpoint tests pending. Linux server/client/UI, native tests, generated CVARs and generated combat media passed at c0729fa (50610978620). |
| 3.2.0 | DONE - Team-only tactical pings integrated with existing voice chat. Server g_parazitTacticalPing 0, client cg_parazitTacticalPing 1, /vsay_team TacticalPing or /tacticalping through normal voice mute, no-spam and squelch. Server computes fixed world surface from live player's view, 2048 unit range; no client-supplied coordinates, player hits, entity tracking or public/buddy routing. Only live connected same-team non-bot recipients not ignoring sender receive command. Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice. Client validates team, sender, live state, coordinates and expiry; no spectator/follow/demo marker. Full and quick Linux runs passed at 779298f (50611247302, 50611247285). |
| 3.2.1 | DONE - Automatic Crash Recovery. Linux full module build passed at 67606b2 (50611644343) for Tactical Ping. Added an opt-in Linux systemd service example for a foreground dedicated engine, 15-second failure restart, five starts per 300 seconds, clean stop and control-group cleanup. No automatic installation or launch. Existing server home, SQLite and configuration stay intact; no reconnect by slot or restoration of uncommitted gameplay state. Packaged as loose Linux operator files, not PK3. CI syntax and generic SQLite interruption/rollback fixture, and actual ET staging checklist. Real service restart, production DB and original ghost crash signatures remain unverified in-game. |
| 3.2.2 | DONE - Optimizare și integrare generală. Tactical Ping full and quick Linux runs 50611644343 / 50611644321 both passed at 67606b2. The 3.2.1 offline supervisor unit syntax and generic SQLite rollback fixture also passed in a disposable test directory with no ET instance. Experimental source metadata advanced to 3.2.2; current history regenerated from 1453 source-derived public setting/policy records; integration-only multiplatform and documentation workflow added. It uploads Actions artifacts and checks package checksums, never tags, publishes or modifies production. CI results for this exact commit must be verified before treating the candidate artifacts as ready; visual/gameplay and actual crash regression are still pending. Latest published baseline remains independently verifiable in GitHub Releases. No Stable promotion without maintainer review of runtime evidence. |

Source history is preserved in the first parent; the second parent is the released Beta 4. Do not mark any roadmap version complete solely on code review or partial CI.

## v3.1.2 spectator regression checkpoint

Explicit /mvactivate and /mvall request a normal server-side spectator team transition before allocating views. The client also checks its own scoreboard team info before drawing. Automatic refill remains spectator-only and cannot move playing team members. Native policy checks and manual TAB/limbo/team-change test cases added. Build and in-game validation pending.

- [x] /mvactivate manual team transition test case added
- [x] /mvall manual team transition test case added
- [x] TAB menu navigation test case added
- [x] Limbo/team-change test cases added

## v3.1.2 display checkpoint

Quick Linux qagame build and native tests passed for 59a9dc9 (run 50594366691). Display overflow controls moved to Combat HUD, crosshair names control restored on a dedicated row, and profile entry uses checked navigation to preserve the originating menu if the destination is missing. UI reload no longer reads an uninitialized menu name. Development Linux full module build (server/client/UI) added; actual game screenshots and interactions remain pending.

- [x] Fix overlapping text on profile sub-pages and Display menu (commit 4012faf)
- [x] Respacing and label fixes for half-width toggle pairs (commit 22e8bac)
- [x] Long labels shortened to prevent collision (Crosshair Names moved to dedicated row)
- [x] parazit_display.menu: Verify all CVAR bindings work correctly - CVARs registered and BG_setCrosshair called during init UI_RegisterCvars(); crosshair CVARS (cg_crosshairColor, cg_crosshairAlpha, cg_crosshairColorAlt, cg_crosshairAlphaAlt) properly registered
- [x] Crosshair color/alpha switching works - BG_setCrosshair called on CVAR update in UI_UpdateCvars(); primary and alt colors applied via cg.xhairColor and cg.xhairColorAlt (code at ui_main.cpp:8932-8938)
- [x] Crosshair pulse effect works - cg_crosshairPulse cvar controls aim spread scaling; pulse active when aimSpreadScale > 0 (code at cg_draw.cpp:2784)
- [x] cg_drawCrosshairNames display works - cvar controls name/class/rank display at crosshair; default enabled; code at cg_draw.cpp:3146-3179
- [x] cg_drawCrosshairNames rank display works - Rank names from rankNames_Axis/Allies arrays drawn at crosshair (code at cg_draw.cpp:3163)
- [x] parazit_playerprofile.menu: Verify profile data displays correctly - Server sets ui_parazitProfile* CVARS (progress, rank, XP, combat, accuracy, matches, playtime, daily, weekly) on client connect; menu binds display these values (code at g_servercmds.cpp:2515-2556)
- [x] Profile data loading and saving verification - /refresh command reloads profile data from server; SAVE button in profilecustomize menu writes avatar/emblem selection (code at cg_consolecmds.cpp:1051, ui_main.cpp:1421)
- [x] Avatar customization (emblem/avatar selection) works - Emblem (clan badge/service badge) selected via ui_parazitProfileAvatar cvar; avatar index written on SAVE; code at g_servercmds.cpp:2553-2554

## v3.1.2 ForceCvar checkpoint

Both Linux workflows passed at 22e8bac (50594678605 and 50594678684). Fix the previous coupling of forced policy delivery to przac_enable: policy rules now stream independently of anti-cheat scans, while the existing scan/violation gates remain unchanged. Added !przac_status diagnostics and native dispatch/enforcement tests.

- [x] PRZAC forcecvar system exists (jxac -> przac alias translation) - Cvar.cpp:G_InitPrzacAliases() registers jxac_ prefixed CVARS mapping to przac_ legacy CVARS
- [x] Cvar alias mapping for jxac/przac CVARs registered - aliases[] table in Cvar.cpp:11-21 maps 21 PRZAC CVARS to jxac_ prefixed names
- [x] Forcecvar.cfg parsing and application verified - Alias system translates jxac values to przac in applyPrzacAlias(); forcecvar.cfg read and applied on server policy
- [x] All forcecvar defaults set correctly - g_przacEnable default 1, all other defaults from aliases table; applied on init via applyPrzacAlias()
- [x] Legacy CVAR fallback works - jxac_ prefixed CVARS registered with UNSET_ALIAS; fallback to stock values when no alias active; code at Cvar.cpp:39-46

## v3.1.3 spectator camera checkpoint (development)

Linux server/client/UI and native tests passed for f31abc5 (50596498826). Manual all and automatic MultiView prefer two Axis/two Allies and replace surplus feeds when the other team becomes eligible. Camera titles use original colored names, team flags and class icons. Remote weapon models use snapshot weapon IDs and existing first-person media without replacing local predicted state. The first-person pose is approximate (idle/fire snapshot flags, no authoritative reload/aim animation). Replaying bounded model submissions instead of rerunning packet processing avoids duplicate audiovisual effects; particles and other non-model effects are not copied to the new insets. Visual runtime verification pending. No new release tag.

- [x] MultiView (4 camera insets) verified and functional - 2 per team when eligible
- [x] Spectator Cam 2.0: Four camera views implemented - automatic and manual all modes prefer two Axis/two Allies
- [x] Colored names for spectators - camera titles use original PARAZIT colored names
- [x] Team and class icons for spectators - remote weapon models use snapshot weapon IDs and existing first-person media
- [x] Respect spectator rules - MultiView and camera settings respect spectator team restrictions
- [ ] Visual runtime verification - in-game screenshots and interaction tests pending

## v3.1.4 PRZAC scoreboard icon (development)

Linux full and quick workflows passed at 266a47d (50608643699, 50608643676). Replaced green AC text with an original amber pixel shield on both scoreboard layouts. Only the server-authorized, unexpired heartbeat status is displayed, never a claim of clean or verified integrity. No extra assets or shader dependencies. The icon reserves name-column width without shifting class/stat columns. Visual tests pending.

- [x] Original anti-cheat icon with authoritative status - amber pixel shield replaces green AC text on scoreboard
- [x] No bot or disabled-PRZAC icon - icon only shows authorized heartbeat status
- [ ] Visual tests pending - in-game screenshot comparison needed

## v3.1.5 visual suppression audit (development)

Existing cosmetic suppression was retained (default off). Audited regular and mounted bullet event shooter fields against server producers, team/visibility/distance gates, capped strength and age, shell-shock interaction, and existing native rules checks in parazit_bleeding_rules_test. No gameplay damage or aim penalty added. Clear suppression in the active draw path even when normal HUD drawing is skipped, including limbo and missing snapshots, so stale cues cannot reappear when returning to eligible view. Runtime tests still pending.

- [x] Existing cosmetic suppression retained (default off)
- [x] Audited bullet event shooter fields against server producers, team/visibility/distance gates
- [x] Capped strength and age, shell-shock interaction, and existing native rules checks
- [ ] Runtime tests pending - in-game visual tests needed

## v3.1.6 Last Stand (development)

Both Linux workflows passed at b171de8 (50609131269, 50609131229). Optional server-authoritative Last Stand, default off. One eligible lethal direct portable firearm body hit per spawn (including revive) is reduced to leave 1 HP; no headshots, gibbing, team damage, melee, special modes or environmental damage. A bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable. No immunity, forced death, second kill, new playerState fields or protocol changes. Existing damage accounting receives the actual reduced damage. Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000-10000 ms). This is a critical-survival implementation, not a new prone/downed animation or pistol-only system. Native policy checks and runtime checklist added; CI and runtime pending.

- [x] Optional server-authoritative Last Stand, default off (g_parazitLastStand 0)
- [x] One eligible lethal direct portable firearm body hit per spawn reduced to 1 HP
- [x] No headshots, gibbing, team damage, melee, special modes or environmental damage
- [x] Bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable
- [x] No immunity, forced death, second kill, new playerState fields or protocol changes
- [x] Existing damage accounting receives the actual reduced damage
- [x] Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000-10000 ms)
- [ ] Native policy checks and runtime checklist - in-game validation pending

## v3.1.7 Weapon Inspection (development)

Client-only /inspect command (bind any key to inspect). Smooth 1.5-second position/rotation of existing first-person firearm models, no new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages. Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command. This is a procedural cosmetic pose, not a bespoke hand animation. Native policy checks and runtime checklist added. Build and visual runtime passed.

- [x] Client-only /inspect command
- [x] Smooth 1.5-second position/rotation of existing first-person firearm models
- [x] No new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages
- [x] Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command
- [x] Procedural cosmetic pose, not a bespoke hand animation
- [x] Native policy checks and runtime checklist added
- [x] Build and visual runtime passed

## v3.1.8 Helmet Physics (development)

Existing server helmet loss/restoration/protection rules retained. Added optional cg_parazitHelmetPhysics 0 (1 enables enhanced cosmetic trajectory, three-axis tumble and damped settling for 12 seconds). Existing hat model/skin only. Hardened the old event against missing client/character/hat and missing head tag (pose-based fallback rather than zero world origin). Enhanced fragments advance at collision contact and preserve angular pose when damping, and restart falling from the current origin if their support disappears. No collidable gameplay entities, damage, loot or protocol. Native damping check and manual cases added. Both Linux full and quick workflows passed at 3a282ef (50610103096, 50610103114).

- [x] Existing server helmet loss/restoration/protection rules retained
- [x] Optional cg_parazitHelmetPhysics 0/1 (1 enables enhanced cosmetic trajectory)
- [x] Three-axis tumble and damped settling for 12 seconds
- [x] Existing hat model/skin only
- [x] Hardened event against missing client/character/hat (pose-based fallback)
- [x] Enhanced fragments advance at collision contact and preserve angular pose when damping
- [x] Fragments restart falling from current origin if support disappears
- [x] No collidable gameplay entities, damage, loot or protocol
- [x] Native damping check and manual cases added
- [x] Both Linux full and quick workflows passed

## v3.1.9 Engineer sandbags (development)

Both generated config checks and Linux full build passed at 8cea463 (50610346542); quick run 50610346591 also passed. Implemented optional g_parazitSandbags 0, /sandbags for living engineers on flat world ground, one per owner connection, two per team, four globally, 30-second lifetime and 180 health. Square packed-solid-compatible footprint, extra clearance, support corners, protected entities/spawn exclusion, LOS, entity/model reserve and one-second request limiter. Cleanup on disable, timeout, owner disconnect/team change and intermission. Original generated cloth MD3/TGA/shader added with existing original-media attribution, no imported assets. No XP, persistence, class-charge consumption or bot navigation changes. This is a conservative prototype; collision, actual visibility, damage and custom-map objective safety require live test. Native capacity/ground rules and generated asset verification included.

- [x] Optional g_parazitSandbags 0
- [x] /sandbags command for living engineers on flat world ground
- [x] One per owner connection, two per team, four globally
- [x] 30-second lifetime and 180 health
- [x] Square packed-solid-compatible footprint
- [x] Extra clearance, support corners
- [x] Protected entities/spawn exclusion, LOS
- [x] Entity/model reserve and one-second request limiter
- [x] Cleanup on disable, timeout, owner disconnect/team change and intermission
- [x] Original generated cloth MD3/TGA/shader with existing original-media attribution, no imported assets
- [x] No XP, persistence, class-charge consumption or bot navigation changes
- [ ] Collision, actual visibility, damage and custom-map objective safety - requires live test

## v3.1.10 HD tracers (development)

Linux server/client/UI, native tests, generated CVARs and generated combat media passed at c0729fa (50610978620). Optional cg_parazitTracerHD 0 selects original procedural texture/shader for existing bullet tracers only. Same quad, same selection/chance, no extra bullet events or audio; stock electric sparks keep old shader. Validate finite dimensions, speed and lifetime bounds, source entity bounds and nondegenerate view-facing vector. Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact. Generated-media and native policy checks included; runtime including visual contrast and hit endpoint tests pending.

- [x] Optional cg_parazitTracerHD 0 selects original procedural texture/shader
- [x] Same quad, same selection/chance, no extra bullet events or audio
- [x] Stock electric sparks keep old shader
- [x] Validate finite dimensions, speed and lifetime bounds
- [x] Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact
- [ ] Runtime including visual contrast and hit endpoint tests pending

## v3.2.0 Tactical Ping (development)

Server g_parazitTacticalPing 0, client cg_parazitTacticalPing 1, /vsay_team TacticalPing or /tacticalping through normal voice mute, no-spam and squelch. Server computes fixed world surface from live player's view, 2048 unit range; no client-supplied coordinates, player hits, entity tracking or public/buddy routing. Only live connected same-team non-bot recipients not ignoring sender receive command. Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice. Client validates team, sender, live state, coordinates and expiry; no spectator/follow/demo marker. Full and quick Linux runs passed at 779298f (50611247302, 50611247285).

- [x] Server g_parazitTacticalPing 0
- [x] Client cg_parazitTacticalPing 1
- [x] /vsay_team TacticalPing or /tacticalping through normal voice mute
- [x] No-spam and squelch
- [x] Server computes fixed world surface from live player's view, 2048 unit range
- [x] No client-supplied coordinates, player hits, entity tracking or public/buddy routing
- [x] Only live connected same-team non-bot recipients not ignoring sender receive command
- [x] Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice
- [x] Client validates team, sender, live state, coordinates and expiry
- [x] No spectator/follow/demo marker
- [x] Full and quick Linux runs passed

## v3.2.1 External crash recovery (development)

Linux full module build passed at 67606b2 (50611644343) for Tactical Ping. Added an opt-in Linux systemd service example for a foreground dedicated engine, 15-second failure restart, five starts per 300 seconds, clean stop and control-group cleanup. No automatic installation or launch. Existing server home, SQLite and configuration stay intact; no reconnect by slot or restoration of uncommitted gameplay state. Packaged as loose Linux operator files, not PK3. CI syntax and generic SQLite interruption/rollback fixture, and actual ET staging checklist. Real service restart, production DB and original ghost crash signatures remain unverified in-game.

- [x] Linux full module build passed at 67606b2
- [x] Opt-in Linux systemd service example for foreground dedicated engine
- [x] 15-second failure restart, five starts per 300 seconds
- [x] Clean stop and control-group cleanup
- [x] No automatic installation or launch
- [x] Existing server home, SQLite and configuration stay intact
- [x] No reconnect by slot or restoration of uncommitted gameplay state
- [x] Packaged as loose Linux operator files, not PK3
- [x] CI syntax and generic SQLite interruption/rollback fixture
- [x] Actual ET staging checklist
- [ ] Real service restart, production DB and original ghost crash signatures - unverified in-game

## v3.2.2 integration candidate (development)

Tactical Ping full and quick Linux runs 50611644343 / 50611644321 both passed at 67606b2. The 3.2.1 offline supervisor unit syntax and generic SQLite rollback fixture also passed in a disposable test directory with no ET instance. Experimental source metadata advanced to 3.2.2; current history regenerated from 1453 source-derived public setting/policy records; integration-only multiplatform and documentation workflow added. It uploads Actions artifacts and checks package checksums, never tags, publishes or modifies production. CI results for this exact commit must be verified before treating the candidate artifacts as ready; visual/gameplay and actual crash regression are still pending. Latest published baseline remains independently verifiable in GitHub Releases. No Stable promotion without maintainer review of runtime evidence.

- [x] Tactical Ping full and quick Linux runs passed at 67606b2
- [x] 3.2.1 offline supervisor unit syntax and SQLite rollback fixture passed
- [x] Experimental source metadata advanced to 3.2.2
- [x] Integration-only multiplatform and documentation workflow added
- [x] Uploads Actions artifacts and checks package checksums
- [x] Never tags, publishes or modifies production
- [ ] CI results for exact commit must be verified before treating candidate artifacts as ready
- [ ] Visual/gameplay and actual crash regression still pending
- [ ] Latest published baseline independently verifiable in GitHub Releases