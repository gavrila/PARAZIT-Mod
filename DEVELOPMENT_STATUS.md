# PARAZIT development recovery checkpoint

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
| 3.1.6 | Pending - Last Stand. |
| 3.1.7 | Pending - Weapon inspection. |
| 3.1.8 | Pending - Helmet physics. |
| 3.1.9 | Pending - Engineer sandbags. |
| 3.1.10 | Pending - Bullet tracers HD. |
| 3.2.0 | Pending - Team-only tactical pings integrated with existing voice chat. |
| 3.2.1 | Pending - External crash supervisor, safe restart and validated persistence. |
| 3.2.2 | Pending - Integration, optimization, full build and release verification. |
| 3.2.3 | Pending - Experimental: NoQuarter weapon asset integration, 7 mandatory permanent removals verification, Jaymod/Xmod/N!tmod requirements audit |

Source history is preserved in the first parent; the second parent is the released Beta 4. Do not mark any roadmap version complete solely on code review or partial CI.

## v3.1.2 spectator regression checkpoint

Explicit /mvactivate and /mvall request a normal server-side spectator team transition before allocating views. The client also checks its own scoreboard team info before drawing. Automatic refill remains spectator-only and cannot move playing team members. Native policy checks and manual TAB/limbo/team-change test cases added. Build and in-game validation pending.

## v3.1.2 display checkpoint

Quick Linux qagame build and native tests passed for 59a9dc9 (run 50594366691). Display overflow controls moved to Combat HUD, crosshair names control restored on a dedicated row, and profile entry uses checked navigation to preserve the originating menu if the destination is missing. UI reload no longer reads an uninitialized menu name. Development Linux full module build (server/client/UI) added; actual game screenshots and interactions remain pending.

## v3.1.2 ForceCvar checkpoint

Both Linux workflows passed at 22e8bac (50594678605 and 50594678684). Fix the previous coupling of forced policy delivery to przac_enable: policy rules now stream independently of anti-cheat scans, while the existing scan/violation gates remain unchanged. Added !przac_status diagnostics and native dispatch/enforcement tests. In-game verification still pending.

## v3.1.3 spectator camera checkpoint (development)

Linux server/client/UI and native tests passed for f31abc5 (50596498826). Manual all and automatic MultiView prefer two Axis/two Allies and replace surplus feeds when the other team becomes eligible. Camera titles use original colored names, team flags and class icons. Remote weapon models use snapshot weapon IDs and existing first-person media without replacing local predicted state. The first-person pose is approximate (idle/fire snapshot flags, no authoritative reload/aim animation). Replaying bounded model submissions instead of rerunning packet processing avoids duplicate audiovisual effects; particles and other non-model effects are not copied to the new insets. Visual runtime verification pending. No new release tag.

## v3.1.4 PRZAC scoreboard icon (development)

Linux full and quick workflows passed at 266a47d (50608643699, 50608643676). Replaced green AC text with an original amber pixel shield on both scoreboard layouts. Only the server-authorized, unexpired heartbeat status is displayed, never a claim of clean or verified integrity. No extra assets or shader dependencies. The icon reserves name-column width without shifting class/stat columns. Visual tests pending.

## v3.1.5 visual suppression audit (development)

Existing cosmetic suppression was retained (default off). Audited regular and mounted bullet event shooter fields against server producers, team/visibility/distance gates, capped strength and age, shell-shock interaction, and existing native rules checks in parazit_bleeding_rules_test. No gameplay damage or aim penalty added. Clear suppression in the active draw path even when normal HUD drawing is skipped, including limbo and missing snapshots, so stale cues cannot reappear when returning to eligible view. Runtime tests still pending.

## v3.1.6 Last Stand (development)

Both Linux workflows passed at b171de8 (50609131269, 50609131229). Optional server-authoritative Last Stand, default off. One eligible lethal direct portable firearm body hit per spawn (including revive) is reduced to leave 1 HP; no headshots, gibbing, team damage, melee, special modes or environmental damage. A bounded 50% movement penalty ends on healing above 1 HP, timeout, death or disable. No immunity, forced death, second kill, new playerState fields or protocol changes. Existing damage accounting receives the actual reduced damage. Cvars: g_parazitLastStand 0 and g_parazitLastStandDuration 4000 (1000–10000 ms). This is a critical-survival implementation, not a new prone/downed animation or pistol-only system. Native policy checks and runtime checklist added; CI and runtime pending.

## v3.1.7 Weapon Inspection (development)

Client-only /inspect command (bind any key to inspect). Smooth 1.5-second position/rotation of existing first-person firearm models, no new artwork/animations, no change to camera aim, shot direction, weaponstate, ammo, prediction or network messages. Cancels on attack, reload, sprint, switch, zoom, death, follow, camera, third person, hidden gun, demo, loading, respawn or repeated command. This is a procedural cosmetic pose, not a bespoke hand animation. Native policy checks and runtime checklist added. Build and visual runtime pending.

## v3.1.8 Helmet Physics (development)

Existing server helmet loss/restoration/protection rules retained. Added optional cg_parazitHelmetPhysics 0 (1 enables enhanced cosmetic trajectory, three-axis tumble and damped settling for 12 seconds). Existing hat model/skin only. Hardened the old event against missing client/character/hat and missing head tag (pose-based fallback rather than zero world origin). Enhanced fragments advance at collision contact and preserve angular pose when damping, and restart falling from the current origin if their support disappears. No collidable gameplay entities, damage, loot or protocol. Native damping check and manual cases added. Build and visual runtime pending.

## Configuration/checkpoint synchronization

Both Linux workflows passed at 3a282ef (50610103096, 50610103114), including cumulative Last Stand, inspection and helmet physics sources and native rules. Updated generated server template, both registered CVAR references, quick reference, changelog and active roadmap. Development CI now checks both generated reference scripts. Actual visual/gameplay and multiplatform validation remain pending.

## v3.1.9 Engineer sandbags (development)

Both generated config checks and Linux full build passed at 8cea463 (50610346542); quick run 50610346591 also passed. Implemented optional `g_parazitSandbags 0`, `/sandbags` for living engineers on flat world ground, one per owner connection, two per team, four globally, 30-second lifetime and 180 health. Square packed-solid-compatible footprint, extra clearance, support corners, protected entities/spawn exclusion, LOS, entity/model reserve and one-second request limiter. Cleanup on disable, timeout, owner disconnect/team change and intermission. Original generated cloth MD3/TGA/shader added with existing original-media attribution, no imported assets. No XP, persistence, class-charge consumption or bot navigation changes. This is a conservative prototype; collision, actual visibility, damage and custom-map objective safety require live test. Native capacity/ground rules and generated asset verification included.

## v3.1.10 HD tracers (development)

Linux server/client/UI, native tests, generated CVARs and generated combat media passed at c0729fa (50610978620). Optional `cg_parazitTracerHD 0` selects original procedural texture/shader for existing bullet tracers only. Same quad, same selection/chance, no extra bullet events or audio; stock electric sparks keep old shader. Validate finite dimensions, speed and lifetime bounds, source entity bounds and nondegenerate view-facing vector. Recalculate direction after muzzle tag offset, store length on moving tracer, cap path before impact. Generated-media and native policy checks included; runtime, including visual contrast and hit endpoint tests, pending.

## v3.2.0 Tactical Ping (development)

Full and quick Linux runs passed at 779298f (50611247302, 50611247285). Added server `g_parazitTacticalPing 0`, client `cg_parazitTacticalPing 1`, `/vsay_team TacticalPing` or `/tacticalping` through normal voice mute, no-spam and squelch. Server computes fixed world surface from live player's view, 2048 unit range; no client-supplied coordinates, player hits, entity tracking or public/buddy routing. Only live connected same-team non-bot recipients not ignoring sender receive command. Sender 4-second/team 1.5-second limit, one latest five-second marker and chat notice. Client validates team, sender, live state, coordinates and expiry; no spectator/follow/demo marker. No voice asset or stock quick-menu overwrite. Native policy checks and runtime privacy checklist included; runtime pending.


## v3.2.1 External crash recovery (development)

Linux full module build passed at 67606b2 (50611644343) for Tactical Ping. Added an opt-in Linux systemd service example for a foreground dedicated engine, 15-second failure restart, five starts per 300 seconds, clean stop and control-group cleanup. No automatic installation or launch. Existing server home, SQLite and configuration stay intact; no reconnect by slot or restoration of uncommitted gameplay state. Packaged as loose Linux operator files, not PK3. CI syntax and generic SQLite interruption/rollback fixture, and actual ET staging checklist. Real service restart, production DB and original ghost crash signatures remain unverified in-game.


## v3.2.2 integration candidate (development)

Tactical Ping full and quick Linux runs 50611644343 / 50611644321 both passed at 67606b2. The 3.2.1 offline supervisor unit syntax and generic SQLite rollback fixture also passed in a disposable test directory with no ET instance. Experimental source metadata advanced to 3.2.2; current history regenerated from 1453 source-derived public setting/policy records; integration-only multiplatform and documentation workflow added. It uploads Actions artifacts and checks package checksums, never tags, publishes or modifies production. CI results for this exact commit must be verified before treating the candidate artifacts as ready; visual/gameplay and actual crash regression are still pending. Latest published baseline remains independently verifiable in GitHub Releases. No Stable promotion without maintainer review of runtime evidence.


Integration run 50612240975 initially stopped at a legacy profile-source assertion: the injected frontend button originates in the stock ET `main` menu. The current manifest and guarded reparenting implementation are checked explicitly instead of demanding a duplicate mod-owned main menu. The previous run passed generated CVAR history, combat asset generation, SQLite fixture and configuration tests before reaching that assertion; retry required.
