# Post-3.0 development roadmap

Baseline: published v3.0.0, commit b13c699f826f36b7cf3e81c0ea1998db7d6093c0. PR #20 merged; [release workflow](https://github.com/gavrila/PARAZIT-Mod/actions/runs/49917109858) succeeded. Release API confirms non-draft, non-prerelease and 21 assets including SHA256SUMS.txt. Independent archive checksum recalculation not performed. Historical release documentation remains unchanged. Gameplay/visual tests and test expansion waived for 3.0.0, not passed.

Historical backlog labels are not new release numbers. Maintainer authorized preparation and publication of the next stable release after release gates pass. Keep features optional/default off, preserve protocol, stats, database and configurations. Audit before implementation; compile and validate before pushing code. Record exact files, CVARs, commits and results per item. No live server restart. No restricted media or public IP/GUID/secrets. Preserve stock Panzerfaust and PANZER CAM; retired arsenal and seven permanent removals stay excluded.

## Work register

All pending rows require duplicate audit. Partial implementations are not completion or runtime validation.

| ID | Requirement | Status |
|---|---|---|
| 2.5.3 | Two-client connection announcements | Interactive two-client gate explicitly waived by maintainer; not passed |
| 2.6.0–2.6.9 | Equipment, combat systems, approved arsenal audit, release validation | Stock-compatible audit complete; withdrawn custom arsenal remains suspended; interactive release validation pending |
| 2.7.0–2.7.9 | Web integration | Withdrawn by maintainer; excluded from future packages |
| 136 | Suppression Effect | Implemented optional visual cue on nearby visible enemy wall impacts; runtime pending |
| 137 | Shell Shock | Implemented with Combat 9; runtime pending |
| 138 | Destructible Helmets | Existing: first eligible head hit removes helmet and protection; optional ammo-pack replacement; runtime pending |
| 139 | Bleeding System | Implemented; final build/CI and runtime verification pending |
| 142 | Weapon Melee | Implemented opt-in classic primary weapon swing; runtime pending |
| 147 | Advanced Health Indicator | Implemented: optional own HP/capacity and Medic teammate HP/distance/injury severity; current build/runtime verification pending |
| 151 | Construction Progress HUD | Implemented stage/build and emplaced-gun repair percent/bar, exact objective name/stage on compatible servers; runtime pending |
| 155 | Artillery Warning HUD | Enhanced existing friendly artillery hint with optional high-contrast banner and bounded refresh/expiry; runtime pending |
| 158 | Sniper Breath Control | Implemented opt-in stationary scoped stamina/recovery control; runtime pending |
| 160 | Disguise Indicator | Existing own disguise icon augmented with optional active/lost label; runtime pending |
| 165 | Cinematic Death Camera | Existing private kill camera hardened with optional cinematic styling; runtime pending |
| 168 | Spectator MultiView | Opt-in private spectator insets using existing portals; runtime pending |
| 169 | Best Kill of the Match | Implemented optional statistical highlight in Roll of Honor; runtime pending |
| 173 | Advanced Damage Indicator | Implemented optional eight-sector HUD with palette/opacity/duration/intensity; runtime pending |
| 174 | Advanced Hitmarker | Implemented optional body/head/confirmed elimination cues, palettes, duration and independent sound; runtime pending |
| 175 | Animated Kill Feed | Implemented optional eased entrance/exit for existing death popup queue, speed setting and safe zero fade; runtime pending |
| 176 | Objective Progress HUD | Implemented optional numbered own-team map-script status; primary/secondary labels unavailable in generic metadata, runtime pending |
| 204 | Welcome Menu | Implemented original opt-in guide with native navigation, runtime/translation coverage pending |
| 205 | Player Report System | Implemented authenticated, private durable reports with explicit review privilege; runtime pending |
| 209 | Suspicious Gameplay Statistics | Implemented optional private match-local direct SMG sample and conservative review hints; runtime pending |
| 210 | Anti-Cheat Evidence Dashboard | Implemented optional native private on-demand moderator dashboard; runtime pending |
| 223 | Dynamic Rain Effects | Existing map-authored rain/snow particle system audited; no duplicate extension required |
| 224 | Improved Muzzle Flash | Implemented optional client-only local muzzle lighting; runtime pending |
| 225 | Bullet Impact Effects | Implemented optional client-only impact detail; runtime pending |
| 226 | Improved Smoke Grenades | Implemented optional client-only smoke density; runtime pending |
| 227 | Weapon Sound Overhaul | Existing per-weapon fire/reload/echo sound routing audited; no duplicate replacement layer added |
| 228 | Indoor and Outdoor Sound Effects | Existing spatial sound and material-specific impact routing audited; no fabricated indoor classifier added |
| 230 | Custom PARAZIT Announcer | Implemented optional original round-ready cue; runtime pending |
| 231 | Animated PARAZIT Logo | Implemented optional shader-pulsed logo; runtime pending |
| 232 | Dynamic Main Menu Background | Implemented optional shader-pulsed background; runtime pending |
| Combat 2 | Advanced Body Injuries (leg mobility and arm accuracy) | Implemented; current build/runtime verification pending |
| Combat 3 | Explosion Mobility Penalty | Implemented; current build/runtime verification pending |
| Combat 1 | Advanced Bleeding | Implemented with 139; final build/CI and runtime verification pending |
| Combat 6 | Advanced Weapon Recoil | Implemented; current build/runtime verification pending |
| Combat 9 | Advanced Shell Shock (137) | Implemented; current build/runtime verification pending |
| Combat 18 | Advanced Wound Effects | Implemented; current build/runtime verification pending |
| Combat 19 | Dynamic Death Animations | Implemented; current build/runtime verification pending |
| Old 2.6.0 arsenal | Nine weapon models, textures, HUD, meshes, animations, sounds, identities, stats, ammo, pickups, Limbo, packaging | SUSPENDED; no retired weapons or assets |

Registered bleeding CVARs: `g_parazitBleeding=0`, `g_parazitBleedMinDamage=20`, `g_parazitBleedDamage=2`, `g_parazitBleedInterval=1500`, `g_parazitBleedDuration=6000`, and `g_parazitBleedMaxDuration=12000`. Registered injury CVARs: `g_parazitInjuries=0`, independent `g_parazitArmInjury=0` / `g_parazitLegInjury=0` switches, `g_parazitInjuryMinDamage=20`, duration `10000` ms, maximum `30000` ms, and severity-scaled spread/speed penalties defaulting to `15%` per level. `cg_advancedHealthIndicator` remains default off and is opt-in via userinfo for Medic injury detail. All new effects remain disabled by default.

Registered explosion-mobility CVARs: `g_parazitExplosionSlowdown=0`, `g_parazitExplosionSlowMinDamage=20`, `g_parazitExplosionSlowDuration=4000` ms, `g_parazitExplosionSlowMaxDuration=12000` ms, and `g_parazitExplosionSlowPercent=20` per severity level (capped at 60%).

Registered shell-shock CVARs: server `g_parazitShellShock=0`, `g_parazitShellShockMinDamage=20`, `g_parazitShellShockDuration=3000` ms, `g_parazitShellShockMaxDuration=9000` ms, `g_parazitShellShockIntensity=100`; client `cg_shellShockEffects=7` (bit 1 screen, bit 2 camera sway, bit 4 audio; `0` gives optional audio/camera reduction while retaining server state). All disabled or effect-free at the stock baseline.

Registered weapon-recoil CVARs (client-only): `cg_parazitWeaponRecoil=0`, `cg_parazitRecoilScale=100` (0-200%), `cg_parazitRecoilRecovery=100` (25-200%), and `cg_parazitRecoilMaxAngle=12` degrees (4-25). When disabled, stock view recoil code runs unchanged; no protocol, server state or hit-registration behavior is modified.

Registered wound-effect CVARs (client-only): `cg_parazitWoundEffects=0`, `cg_parazitWoundIntensity=100` (25-200%), and `cg_parazitWoundMinInterval=80` ms (40-500). Enhanced effects layer on existing flesh impact media and require `cg_showblood 1`; no new persistent state, assets, protocol or server behavior are added.

Registered dynamic-death CVAR (server): `g_parazitDynamicDeaths=0` enables context-aware selection among existing stock death animations (prone, headshot, explosive, melee, default) without new assets, animation definitions, playerState fields or protocol changes. Missing model animations keep stock selection.

Anti-cheat indicators are evidence, not verdicts or automatic bans. Restrict evidence dashboard to administrators. Cinematic Death Camera is not Bangalore/Landmine Camera. Use original/licensed media only.

## Checkpoint
2026-12-17 UTC: roadmap initialization, documentation only; no code changes, no new compilation claimed. Next: inventory existing combat/HUD/CVAR implementations against the register, then implement the first non-duplicated feature with build evidence.

### HUD increment 1

- `cg_advancedHealthIndicator 0`: optional current/max HP in both stock HUD layouts; low-health colors at 25% and 50%; Medic-only friendly crosshair HP/distance and existing support-request HP/distance, no new enemy readout. Team-info validity is cleared for changed teams/map restart. Existing crosshair and support visibility controls still apply. The numerical HP thresholds are not limb-injury diagnosis.
- `cg_constructionProgress 0`: optional Engineer stage percentage, derived from the existing server cursor hint (250 progress units = complete). No reuse of MG42 repair-health values. No additional network fields, gameplay stats, assets, or weapon identities.
- Both settings are exposed in the PARAZIT Display menu. `src/cgame/parazit_hud_values.h` includes compile-time arithmetic checks. See `docs/MANUAL_GAMEPLAY_TESTS.md` for unexecuted runtime scenarios.
- Current gaps: objective name/stage numbering and repair semantics for 151; injury-specific severity for 147. Existing MultiView, disguise, objective, atmosphere, damage and combat effects must be extended rather than duplicated. Suppression must not restore the retired Bullet Whizz feature.
- Next increment: audit existing hitsounds and damage-feedback paths, then extend a non-duplicated HUD feature and compile; continue with server-authoritative optional combat systems in the register.

- Build evidence: clean Linux x86_64 release client compilation (`src/lua src/base src/cgame`) succeeded; linked `cgame.mp.x86_64.so`. Visual/runtime and other-platform CI validation pending.

### HUD increment 2

- `cg_hitmarker 0`: optional original asset-free corner marker from the existing server enemy-hit notification counters, never a predicted trace or a friendly counter. Larger shape for head-region notices; `cg_hitmarkerPalette 0` selects white/gold or 1 cyan/pink; `cg_hitmarkerDuration 300` is clamped to 100–750 ms. Existing `cg_hitsounds` controls sound independently. Display menu exposes all three preferences.
- Local living player only, no follow, Limbo, MultiView, demo playback, binoculars, third person or camera. Clears across respawn/map restart and does not render for expired/rewound time. Compile-time checks cover wrapping hit counters and duration bounds. Existing notices may count a hit before damage immunity checks; the marker does not claim damage amount or an elimination. No new server data or assets.
- Pending for 174: confirmed elimination marker from already-authorized obituary events, runtime verification. Next: 173 directional damage feedback from existing playerstate damage events, then complete gaps in 147/151/174.

- Build evidence: clean Linux x86_64 client build and rebuild after moving marker state handling ahead of transition resets succeeded. Runtime and multi-platform CI pending.

### HUD increment 3

- Previous commit `8c832f92481987df901f893df56e5e4509e956de`: all five GitHub Actions completed successfully (Documentation 49974733819, Linux PR 49974733778, Mixed 49974733965, Multi-Platform 49974733787, Linux push 49974726649).
- `cg_damageIndicator 0`: optional eight-sector chevron indicating the existing local playerstate incoming-damage vector; the newest notification is shown relative to current view yaw. World/near-vertical damage displays four symmetric dots instead of a misleading direction. Existing damage blend and view kick are unchanged. No new attacker identity, location, network or gameplay data.
- `cg_damageIndicatorPalette 0` selects red (1 gold, 2 cyan, 3 white); `cg_damageIndicatorOpacity 80` clamps to 0–100 percent, `cg_damageIndicatorDuration 650` clamps to 150–1500 ms, `cg_damageIndicatorIntensity 100` clamps to 50–200 percent. Shape and placement convey direction independently of color; size reflects the capped existing damage count. Smooth fade, no flashing, default disabled. Display menu exposes all five preferences.
- Shared local combat HUD transition validation clears state on map restart, respawn, team/client change, nonliving, spectator, follow, Limbo or demo/MultiView. Rendering also excludes third person, camera, binoculars, scoreboard and HUD-off. Compile-time checks verify direction reversal, sector wrap and duration bounds. Runtime/visual validation remains pending; no claim of an exact attacker position or direction for world/vertical damage.
- Next increment: complete 174 with an existing authorized elimination notice, then audit 147/151 remaining requirements, optional injury/bleeding systems.

- Build evidence: clean Linux x86_64 release client compilation and final renderer rebuild/link succeeded; `cgame.mp.x86_64.so` generated. Other platforms and runtime pending.

### HUD increment 4

- `cg_hitmarkerElimination 0` adds a distinct optional confirmed-elimination cue when `cg_hitmarker` is enabled. It is driven exclusively by the existing private server `xkill` command, which is sent to the enemy killer. Strict victim parsing, opposing team check and matching living local playerstate on both snapshot sides prevent self/team, follow/spectator, respawn or map-restart cues. No new network data, obituary inference or new assets.
- The elimination cue uses a larger shape with additional corner dots, green in Classic and white in High contrast, prioritizing it over simultaneous body/head notices while maintaining their existing independent timing and shared duration bounds. Existing `cg_hitsounds` behavior is preserved. `cg_hitmarkerEliminationSound 0` optionally uses the existing general feedback sample independently of the visual toggle; existing enabled revenge/headshot sounds take priority. Display and Sound menus expose the new preferences.
- 174 code requirements now implemented with the existing supported notification path; servers that do not send `xkill` retain body/head feedback only. Runtime/visual validation remains pending. Clean Linux x86_64 client build succeeded. Next: 151 construction and repair semantics and objective name availability, then the remaining combat backlog.

### HUD increment 5

- `cg_constructionProgress 0`: extended the existing Engineer hint to distinguish actual construction (250 stage units) and stock MG/AA-gun repair (255 repair units). Separate labels and colors; both show 0–100 percent, including an empty bar before activity. The normal hint remains unchanged with the option disabled. Build/repair progress is the existing server hint value, not guessed from weapon health or local timestamps.
- Enabled new clients advertise their existing setting through userinfo. Only opted-in connected clients receive a private `xbuild` command with the actual touching objective index and active stage/count, bounded by the map format. No playerstate/configstring layout changes, no new data about remote teams, no custom-map edits. Send on objective/stage changes and at most one unchanged refresh per 500 ms; clear on leaving the construction context. The client validates numeric fields and local live Engineer snapshot transitions, expires the metadata after 1250 ms and resolves the name from existing OID configstrings. Missing/expired metadata or older servers fall back to the generic authoritative percentage. Custom map scripts that explicitly override hint semantics are not reinterpreted beyond the stock hint type.
- Display menu retains the existing default-off toggle. Compile-time checks distinguish 250 construction units from 255 repair units. No runtime or graphical validation performed. Up next: injury-specific severity for 147 after server-authoritative injury/bleeding audit; continue the remaining approved work.

- Build evidence: clean Linux x86_64 release client/server objects compiled; linked both modules using the full SQLite and JSON dependencies, and final rebuild completed successfully. The initial incomplete link command omitted required libraries; the corrected CI-equivalent module list succeeded. Runtime and other platforms pending.

### Combat increment 1 — bleeding system

- Implemented the optional `g_parazitBleeding 0` server system. Qualifying post-mitigation enemy damage starts or refreshes one bounded per-life bleed; a stored attacker is tied to its connection lifetime. DOT ticks are rate/damage/duration bounded and stop on expiry, death, respawn, disconnect or feature disable.
- Compatible friendly Medic health packs treat bleeding, including when a patient has already healed to their health cap. The private `xbleed` command reports only the recipient's own state; the local `cg_bleedingIndicator 0` preference draws a text-only cue. Neither the playerState layout, database, nor existing damage/weapon statistics are extended; DOT damage skips hit, weapon-damage, XP and assist-damage counters while retaining standard kill attribution when the source connection is still valid.
- Added pure rule-bound tests to CMake/CTest and the quick Linux Actions job. These test limits/stack prevention only; they do not simulate gameplay. Initial Actions builds found C++ `bool`-to-`qboolean` conversions in the status helper and pack gate; both now return explicit enum values, with fresh builds pending. Runtime validation is pending and manual testing has not been performed.
- Local regression evidence: `python build-tools/generate_server_configs.py --check` passed (376 unique registrations); `python tests/player_profile_menu_test.py` passed (2 tests); `python tests/combat_media_package_test.py` passed (9 tests); Python compile check and `git diff --check` passed. This Windows environment has no C++ compiler, CMake, or installed WSL distribution, so the new C++ test and module compile are pending CI.
- Next: validate the new body-injury/147 implementation, then continue with Explosion Mobility Penalty and Advanced Shell Shock.

### Combat increment 2 — body injuries and Medic severity (build pending)

- Added optional `g_parazitInjuries 0` with independent default-off arm and leg injury toggles. Only actual enemy bullet hits mapped to existing arm/hand or leg/foot hit regions can raise severity; values cap at three, hit cadence and per-injury lifetime prevent unbounded stacking, and expiry/reset/Medic-pack treatment clear the state.
- Leg severity scales the existing `playerState.speed` before server Pmove; arm severity increases server bullet spread, including the native M97 path. No new playerState fields, DB schema, persistent statistics or weapon identifiers are introduced.
- Completed the injury-severity portion of 147 by extending the existing optional Medic HUD. Only opted-in Medics (`cg_advancedHealthIndicator` userinfo) receive an expiring private `xinjury` update for either a server-traced line-of-sight teammate or a same-team player with a current Medic voice request. Client rendering rechecks local Medic/team/crosshair/support-marker state; malformed and stale messages are rejected/hidden. Severity is appended to the existing Medic request marker.
- Added rule-bound tests for severity, refresh caps, speed/spread limits; runtime and graphical checks remain explicitly unexecuted. Local cvar generation/check passed with 384 unique registrations, the existing Python regression scripts passed (2 + 9 tests), and the generator py_compile check passed. The new C++ test/module build and CI for this increment remain pending; this Windows host has no compiler.

### Combat increment 3 — explosion mobility penalty

- Implemented the optional `g_parazitExplosionSlowdown 0` server system. Only post-mitigation positive explosion damage from a connected enemy player (existing `G_WeaponIsExplosive` means-of-death set, excluding self/friendly/map sources) starts or refreshes one bounded per-life penalty. Severity caps at three, repeated hits within 500 ms do not escalate, and the end time is capped by the per-life maximum duration. No health damage, stats, playerState, protocol layout or database fields are added.
- Severity scales the existing server `playerState.speed` after the optional leg-injury scale (each bounded, penalties multiply). The penalty scales from default `20%` per level with a `60%` cap, expires on its own, and is cleared on death, respawn, disconnect or feature disable. All state is per-life server memory only.
- Added bounded pure-rule checks to the existing C++ rules test. Registered CVARs: `g_parazitExplosionSlowdown=0`, `g_parazitExplosionSlowMinDamage=20`, `g_parazitExplosionSlowDuration=4000`, `g_parazitExplosionSlowMaxDuration=12000`, `g_parazitExplosionSlowPercent=20`; generated starter config and CVAR reference updated (389 unique registrations). Runtime validation remains pending.

### Combat increment 4 - advanced shell shock (137 / Combat 9)

- Implemented the optional `g_parazitShellShock 0` server system. Only post-mitigation positive explosion damage from a connected enemy player (existing `G_WeaponIsExplosive` means-of-death set, excluding self/friendly/map sources) starts or refreshes one bounded per-life state. Severity caps at three, repeated hits within 500 ms do not escalate, and refresh end time is bounded by the per-life cap. No damage, stats, playerState, protocol layout or database fields are added.
- The server sends only the affected player's private `xshellshock severity remaining intensity` update and a private `xshellshock 0 0 0` clear on expiry, death, respawn, disconnect or feature disable. The client stores it in per-life client memory only and rejects malformed, stale or out-of-range values. All client effects are opt-in via `cg_shellShockEffects` (default 7: 1 screen edge/tint, 2 camera sway, 4 audio; set 0 for no effects); `cg_shellShockEffects` is exposed in Display.
- Added an original procedurally generated ringing-audio asset (`pak/sound/parazit/shellshock_ring.wav`, generator `build-tools/generate_shellshock_audio.py` under CC BY 4.0 project media terms) and registered it with the existing combat media checks. Added rule-bound C++ tests for bounds, escalation, refresh caps and remaining time. Runtime/manual gameplay verification remains unexecuted.
- Registered server CVARs: `g_parazitShellShock=0`, `g_parazitShellShockMinDamage=20`, `g_parazitShellShockDuration=3000`, `g_parazitShellShockMaxDuration=9000`, `g_parazitShellShockIntensity=100`; regenerated `pkg/parazit.cfg.m4` and `docs/SERVER_CVARS.md`.

### Combat increment 5 - advanced weapon recoil (Combat 6)

- Implemented optional client-only view recoil (`cg_parazitWeaponRecoil 0` by default). When enabled, the existing per-weapon fire recoil impulse is scaled (`cg_parazitRecoilScale`, 0-200%) and added to the existing bounded spring velocity instead of replacing it, with bounded maximum kick angle (`cg_parazitRecoilMaxAngle`, 4-25 degrees) and configurable spring recovery (`cg_parazitRecoilRecovery`, 25-200%). When disabled the stock code path is unchanged.
- No server code, protocol, playerState, statistics, database or hit-registration behavior is touched. Added pure C++ rule tests for bounds, scaling, accumulation and spring speed; runtime/graphical verification remains pending.

### Combat increment 6 - advanced wound effects (Combat 18)

- Implemented optional client-only wound enrichment (`cg_parazitWoundEffects 0` by default). Existing bullet and missile flesh impacts keep all stock bleed, decal, sound and damage behavior; when enabled and `cg_showblood` is active, the client adds region-aware (head/torso/limb) extra blood streaks and flesh mist using existing generated media, scaled by `cg_parazitWoundIntensity` (25-200%) and throttled per player by `cg_parazitWoundMinInterval` (40-500 ms).
- All state is transient client memory; no server code, protocol, playerState, stats, database or new media are changed. Added pure C++ rule tests for classification, counts, duration, speed, intensity and throttle bounds; runtime/graphical verification remains pending.

### Combat increment 7 - dynamic death animations (Combat 19)

- Implemented optional server-side `g_parazitDynamicDeaths 0` (off by default). On enabled servers the existing death script event still runs first (preserving death sound, timing and stock fallback), then the server overrides torso/legs with an existing stock animation selected from death context: prone `prone_die1`, headshot `death_rifle_head_2`, non-gib explosive `death_gut`, knife/melee `death_machinegun_2`, otherwise `death_machinegun_1`.
- Added a non-fatal animation-name lookup (`BG_FindAnimationIndex`) and safe play helper (`BG_PlayAnimSafeName`) so custom models lacking a named animation keep the stock script selection without `Com_Error`. No new animation assets, playerState layout, protocol, stats, database or existing stock behavior when disabled are changed. Added pure C++ rule tests for mapping, priority and names; runtime/manual verification remains pending.

### Maintainer-requested charge and Bomb visual refresh

- Unarmed dynamite: original brown and red-brown bundle artwork, replacing the two previous alternative models under their existing filenames and cvar values. Stock mode 0, held and armed dynamite remain unchanged.
- Existing Axis and Allied Bomb: original dark, worn metallic spherical mesh, shared texture and HUD icon; enlarged projectile and pickup, compact held body and unchanged existing hand carrier and animation configuration. Only client display origin changes; no gameplay rules, weapon IDs, damage, fuse, collision or other retired arsenal media changes.
- Deterministic asset checks and package reference checks cover the new media. Actual ET:Legacy/2.60b gameplay and first-person fit remain pending.

### Visual increment — animated kill feed (175)

- New archived client-only `cg_parazitKillFeedAnim=0` and `cg_parazitKillFeedAnimTime=200` (80–600 ms), exposed in Display. Existing PM_DEATH rows ease into their original position, fade using the existing lifetime, and slide subtly on exit. Icon and text move together, constrained by available screen width; icon tint, event ordering, counts, filters, console/chat and non-death popups remain intact. Guard zero fade and out-of-range opacity. No network, server, media, stats or database changes.
- Existing native pure-rule suite extended with entrance, exit, disabled, short-duration, expired, zero-fade and clock-reset cases; compilation and execution with C++11 and warnings-as-errors passed. Linux x86_64 client, server and UI modules rebuilt successfully; 11 combat media package cases and 2 profile menu cases passed. Actual ET gameplay/rendering and remote CI verification remain pending.

### Visual increment — suppression (136)

- Client-only, default-off `cg_parazitSuppression` in Display. Existing ordinary and MG42 wall impact events with a valid hostile player trigger a local bounded screen-edge darkening only when near the local player's eye and unobstructed by solid geometry. Unknown/friendly/self shooters, flesh hits, observers, demos, third-person and inactive players are excluded. Rate-limited fading, capped intensity and reset on map restart/respawn/transitions; shell shock takes precedence. No Bullet Whizz audio, near-miss trajectory reconstruction, aim, movement, damage, protocol, assets or gameplay statistics changes.
- Pure native rule tests cover radius, expiry, time rewind, accumulation and rate limiting; runtime scenarios in MANUAL_GAMEPLAY_TESTS remain pending.

### Existing feature audit — destructible helmets (138)

- No duplicate helmet health system: `Client.cpp` already applies first-headshot protection (except scoped-rifle cases), sends `EV_LOSE_HAT`, and sets `EF_HEADSHOT`. Client event rendering calls `CG_LoseHat`; `cg_players.cpp` suppresses the equipped hat/rank attachments while the flag is set. `BG_AddMagicAmmo` in `bg_misc.cpp` restores the helmet when `g_weapons` includes `SBW_HELMET` (16384). Existing pop command, respawn, HUD portrait and other approved hit paths remain intact. Verify stock loss/restoration and damage behavior in actual gameplay; no new gameplay implementation claimed.

- Build evidence: clean Linux x86_64 release client/server/UI modules linked successfully; C++11 native rules passed with warnings as errors, generated combat assets verified (11), combat media package tests (11) and player profile menu tests (2) passed. Actual ET gameplay/rendering remains unverified.

### HUD increment — artillery warning (155)

- The existing server sends a private friendly artillery zone warning only. Preserve its radius, team restriction, and legacy command syntax. Send immediately on entry, refresh once per second and clear on exit, feature disable, death or spectator/Limbo. Client independently expires the hint after 2500 ms without refresh and resets it on map/life transitions and toggling `cg_artilleryHints`.
- Optional `cg_parazitArtilleryAlert 0` in Display replaces the stock icon/text with a prominent high-contrast banner; stock presentation remains default. No enemy disclosure, direction, countdown, new audio, or new server protocol. Existing command has no directional or timing metadata beyond the zone flag, so no fabricated information is displayed. Runtime pending.

- Build evidence: Linux x86_64 release client/server/UI rebuilt and linked; C++11 pure-rule tests with warnings-as-errors and all 13 Python package/profile cases passed. Interactive ET and other-platform CI pending.

### HUD increment — disguise status (160)

- Existing uniform powerup, disguise acquisition/loss, objective priority and level-four Field Ops detection are unchanged. Optional `cg_parazitDisguiseStatus 0` adds a local active label beside the uniform icon or a brief loss label after the authoritative local Covert Ops snapshot changes from disguised to undisguised within one life. No new enemy information, server state, stats, protocol or audio. Cleared on cvar change, respawn, invalid transitions and map restart. Objective icons take precedence. Runtime pending.

- Build evidence: Linux x86_64 release client/server/UI rebuilt and linked; C++11 pure-rule tests with warnings-as-errors and all 13 Python package/profile cases passed. Interactive ET and other-platform CI pending.

### 142 — Weapon Melee

- New default-off server setting `g_parazitWeaponMelee`, with unbound `weaponmelee` in the Misc controls. No retired weapon IDs, new network state, media files or database changes. Server checks the player's life, team, pause, weapon and stance; accepted swings consume a bounded cooldown even on misses and use an obstructed enemy-only trace. Existing knife damage classification covers attacks, kills and obituaries, intentionally sharing the existing statistics bucket.
- Matching client receives a private accepted-swing cue and animates the local weapon pose without changing aim; no dedicated third-person animation. Existing knife controls and Panzerfaust camera are untouched. Manual two-client runtime validation remains pending.
- Validation: clean Linux x86_64 release builds for game/cgame/ui, C++11 pure-rule tests with warnings-as-errors, all 13 Python package/profile tests and generated cvar checks passed. Other-platform CI and interactive validation pending.
### 158 — Sniper Breath Control

- The stock scope sway already combines minimum amplitude and authoritative aim spread; existing sprint stamina and server/client movement code provide a compatible control surface. Default-off `g_parazitSniperBreath` is synchronized using an unused optional PARAZITINFO2 key; older servers omit it and the matching client defaults to off. Hold Sprint with an idle, stationary, grounded classic scoped weapon for twice the normal spread recovery rate while consuming existing stamina. No new weapon, state field, aim formula, damage modifier or separate binding. Exhausted held control cannot regenerate; release or leave the eligible stance to return to stock stamina handling. No extra minimum sway reduction.
- Validation: Linux x86_64 release rebuild for game/cgame/ui, C++11 pure-rule tests with warnings-as-errors, 13 media/profile Python tests and generated cvar checks passed. Interactive scope/impact alignment, stamina prediction and compatibility validation pending. Next audit: 165 existing death camera and 168 existing MultiView; do not duplicate or reintroduce retired cameras.

### 165 — Cinematic Death Camera

- Existing server permission `g_parazitKillCam` and private `xdeath` command retain their wire format. Camera requires a connected living enemy attacker, active match and a local living-to-dead snapshot transition of the same life; client cancels on expiry, rewind, respawn, map restart, invalid target, follow/Limbo/spectator/demo/MultiView. HUD and conflicting view states suppress rendering.
- New optional client-only `cg_parazitCinematicDeathCam 0` in Cameras adds a modest inward zoom and lifetime bar within the existing 2500 ms inset. No new snapshot data, spectator portal, replay, or additional camera category. Panzerfaust camera and permanent camera removals remain untouched. Interactive validation pending.
- Validation: clean Linux x86_64 game/cgame/UI release build, camera rules (C++17 with warnings-as-errors), 13 Python package/profile tests and generated server cvar checks passed. Other-platform CI and visual validation pending.

### 168 — Spectator MultiView

- Audit: legacy `MV_SUPPORT` was disabled. The dormant command path had an out-of-range client index, unchecked deletion, signed mask shifts, unsafe live-player/limbo transitions and stale permission/portal concerns. The old client window path mutates the authoritative snapshot's playerstate. It is not enabled.
- New server opt-in `g_parazitMultiView 0` reuses the native single-client PVS merge portals and existing `PW_MVCLIENTLIST` mask. Require a connected free spectator who may follow both teams (a portal merges a whole PVS). No forced team or life changes. Validate slot and target; cap four views per spectator and 32 globally, preserve a conservative entity-capacity reserve. Recheck permissions each portal frame and remove views on target/recipient disconnect, team change, cvar disable, intermission and invalid target. Require explicit selection after map restart rather than restoring potentially reused slots.
- Client displays at most four compact insets from the already merged snapshot without changing the main-view playerstate or packing private health/ammo/charge data. Renderer obeys server authorization via optional PARAZITINFO2 key Q, spectator state, blackout, scoreboard and HUD settings. Existing weapon/missile/kill cameras are unchanged. Commands: `/mvactivate`, `/mvadd ID`, `/mvdel ID`, `/mvaxis`, `/mvallies`, `/mvall`, `/mvnone`. Existing ABI supports slots 0–31 only; no 64-slot expansion or recorded replay. Interactive permission, rendering and performance validation pending.
- Validation: Linux x86_64 game/cgame/UI release rebuild, C++11 access/ID/capacity rules with warnings-as-errors, C++17 camera rules, 13 Python package/profile tests and generated cvar checks passed. CI and in-game multi-client tests pending. Next audit: 169 Best Kill of the Match, then 176 Objective Progress HUD and 204 Welcome Menu.

### Match highlight (169)

- Reuses the existing 12-row performance awards RPCS and the previously unused seventh-index row, including late-join replay of award strings (not gameplay replay). Server snapshots the player display name, team, eligible firearm MOD label, approximate distance, confirmed headshot and elapsed match time at the kill. Tie retains the earliest result even if the player subsequently changes name or disconnects. No new network layout, persistent DB or legacy XP award.
- `g_parazitBestKill 0` is default off; `g_parazitBestKillCriteria 3` combines distance (1) and confirmed headshot (2, 100 points). Invalid masks cannot select a winner; changing settings clears the prior highlight. Excludes indirect damage, unsupported weapons, suppressed-stat damage, team/self kills, non-human or disconnected clients, non-playing/paused rounds, victim life under 10 seconds, and pair repeats under 30 seconds in either direction. A repeat extends the cooldown; these are heuristics, not comprehensive anti-cheat detection.
- The displayed distance is approximate separation at the actual direct-fire kill, not projectile travel distance. No recorded replay or real gameplay verification claimed. Native pure-rule tests cover limits, scoring, cooldown and existing awards parsing. Previous MultiView CI: Documentation, Linux Quick, Mixed Quick passed; Multi-Platform native/macOS Intel/Windows/Linux/Android/WASM jobs passed, Apple Silicon cancelled, dependent packaging skipped.
- Next: 176 Objective Progress HUD and 204 Welcome Menu.

- Validation: clean native Linux x86_64 release builds of game, cgame and UI succeeded; C++11 combat rules with warnings as errors, all 13 Python tests and generated 400-cvar configuration checks passed. Remote CI and interactive gameplay remain pending.

### Objective progress HUD (176)

- Added `cg_parazitObjectiveProgress 0` in Display. Uses the existing public map-script CS_MULTI_INFO numobjectives (strict 1–8) and CS_MULTI_OBJECTIVE local-team xN/aN keys from the same authoritative source as Limbo. Compact right-side stacked panel below the round timer shows confirmed completions/total and numbered symbols/colors: + complete, - open, X failed, ? unreported/malformed. No panel if all states are unknown; invalid objective counts are rejected. Unknown does not imply pending or completed.
- Active local player in Objective, Stopwatch or Campaign only; no spectator/follow, Limbo, camera, demo or HUD-off display. Compatible custom maps that publish stock script statuses work without custom map edits. Existing 151 construction/repair and objective dynamite countdown render independently; no duplicate timers or progress values. No additional server data, media, gameplay or protocol changes. Generic map metadata does not classify numbered objectives as primary/secondary, so the HUD does not invent classifications or names; that part requires map-authored metadata.
- Validation: C++11 scoring/parse rules (warnings-as-errors), Linux x86_64 release rebuild and Python package/profile tests passed. Actual rendering and custom-map/interactive validation remain pending.
- Next: 204 Welcome Menu, then 205 Player Report System with access controls and durable storage.

### Welcome Menu (204)

- New original `parazit_welcome` panel is registered in the native list and loader fallback for older menu lists. Manual access in PARAZIT Options; connected server display name read from existing CS_SERVERINFO, class and objective guidance, fair-play/PRZAC introduction, native shortcuts to server info, Player Profile, Cameras, Options, Website and community. Existing website/community dialogs retain their confirmation behavior. No new server commands, statistics, network fields or external requests on open.
- `ui_parazitWelcomeAuto 0` and `ui_parazitWelcomeSeen 0` are archived. Show next time opts in to one automatic presentation on the next active multiplayer in-game menu opening; it is marked seen before activation. Continue dismisses it; Do not show again disables automatic display; the manual entry stays available. It does not interrupt live gameplay. Custom labels are in English; no unsupported new translations or exact rules from external B4 media are claimed. Existing server-specific rules are not overwritten.
- Validation: native Linux x86_64 UI rebuilt successfully, full 14 Python tests passed, menu registration/navigation/opt-in checked by regression, traditional preprocessing balanced braces. Standard C preprocessor rejects the repository's existing game-specific string-token-paste macros; the game uses its own menu parser, so actual in-game parser/rendering remains unverified. Next: 205 Player Report System with authenticated access/limits, then evidence statistics/dashboard.


### Player Report System (205)

- Default-off `g_parazitPlayerReports 0` enables all new report commands only when set. An original PARAZIT Options > Report Player panel lists connected players. Confirm Selected Player binds a target slot to the server-authenticated account and checks the caller's displayed name hash against current server state. Wait for confirmation, choose one of five reasons, optionally enter up to 120 ASCII characters of details and submit within 60 seconds. Changing selection clears the previous one; server rechecks both accounts and rejects self, bots, unauthenticated participants and changed/expired targets. Console fallback: `/reportprepare SLOT`, `/reportsubmit CATEGORY "details"` (1 suspected cheating, 2 harassment, 3 griefing, 4 abusive name, 5 other). `/reportclear` cancels the pending selection.
- SQLite migration preserves existing player tables. Parameterized insert persists internal account IDs, sanitized display names, map, elapsed match seconds, creation time, category, bounded description and review status. Reports are not broadcast, included in public statistics or sent to external services. Rate limits persist across reconnects: one report per 60 seconds, same account pair/category once per ten minutes, ten reports per rolling 24 hours. List/update commands are also throttled in-game. Target has no unsolicited notification. Report IDs and descriptions are not proof of wrongdoing.
- Authenticated players use `/myreports [beforeID]` for their own ten newest reports. Authenticated positive-level administrators with `B/reportReview` (including grants through existing privilege wildcards) use `/reports [beforeID]` for private review and `/reportstatus ID 0|1|2|3` for open/reviewing/resolved/dismissed. The server stores only the latest reviewer/status/time; no automatic kick, ban, mute or anti-cheat verdict. Administrators may see reporter display names; no raw GUID, HWID, IP or account ID in the report display. Avoid including personal information in details.
- Active history expires after 90 days; expired entries are pruned on database open and successful submission, and excluded by history/update queries even before pruning. Deleting a user deletes their sent/received reports and clears their reviewer references. Existing database backups can contain historic records; operators must protect backups and manage retention independently. No claim of secure disk erasure or retroactive backup deletion.
- Manual runtime matrix: default off rejects reports; two authenticated clients confirm original target, submit and see private acknowledgment; swap/disconnect target or change account before submit and verify rejection; verify a third ordinary player cannot read or change others' reports; grant and revoke reviewer privilege and verify immediate access change; test cooldown across reconnect/map restart, duplicate/category limit, daily quota, paging, empty/error handling and default-off behavior with stock/older client. Verify actual menu parsing and text rendering. No live server deploy or runtime completion claimed.
- Next: 209 Suspicious Gameplay Statistics and 210 Anti-Cheat Evidence Dashboard, with non-punitive evidence, minimum samples and review access.
- Validation: clean Linux x86_64 release builds (qagame, cgame, UI) linked after rebuilding affected generated objects/PCH; native SQLite and sanitization tests passed with C++11 warnings-as-errors, all 15 Python tests and 401 registered cvar checks passed. Menu preprocessed with balanced braces; actual game parser and gameplay remain pending. Previous Welcome commit's Multi-Platform run 50339787445 had 21 successful jobs, Apple Silicon cancelled and three dependent jobs skipped. New CI pending.


### Suspicious Gameplay Statistics (209)

- Audit: stock round/user weapon statistics and PRZAC screenshot/module evidence already exist. Stock hit counters can include bot combat or body-gib attempts, so they are not used as anti-cheat evidence. The new `g_parazitSuspiciousStats 0` (default off) records a separate in-memory map-local sample for classic MP40, Thompson and Sten, never changing XP, existing accuracy, anti-cheat decisions or protocol.
- Capture one shot observation at the original Bullet_Fire call and at most one accepted positive-damage hit in the direct Client bullet-damage path. No hit credit for bots, unauthenticated accounts, self, teammates, dead/limbo, blocked damage, non-SMG shots, ricochet, penetration or delayed/splash damage. All eligible shots (including misses, shots at bots and indirect traces) enter the denominator; only direct confirmed enemy-human hits enter the numerator. Thus the result is a conservative human-hit ratio, not overall weapon accuracy. Requires active unpaused play, authenticated human shooter on a playing team, and ordinary headshot mode. Special headshot-only/instagib/sniper-war modes are excluded.
- Collect distinct target accounts only up to the three-account minimum, without names or exposed account IDs. Hints require at least 200 shots, 100 qualifying hits and three distinct opponents per weapon. Descriptive thresholds (75 percent qualifying-hit ratio or 70 percent head-hit ratio) are not calibrated infraction criteria. Server prints counts/denominators and sample status; skill, custom weapon rules, map geometry and latency may explain the ratios. No rankings, verdicts, sanctions, automated PRZAC calls, persistence or notification.
- Authenticated positive-level administrators with `B/evidenceReview` (including existing privilege wildcards) use `/reviewstats SLOT`. Commands are private, rate-limited per requester and bound to the target's current authenticated account and team. Reset on map restart, connect/disconnect, observed team/account change and feature/headshot-mode configuration change. No raw identifiers, public chat, cvars containing player data, external requests or storage. Existing PRZAC checks and report system remain independent.
- Runtime matrix: enable from default off; fire 200+ shots at at least three authenticated opponents with verified hit/heads; verify misses, bot, friendly, invulnerable/corpse hits, reflected and penetrated bullet exclusions; check warmup/pause/headshot-mode exclusion and identity/team/slot reset; confirm unauthorized players never see summaries, admin permission revoke takes effect immediately, existing weapon statistics and gameplay unchanged. Interactive test pending.
- Next: 210 Anti-Cheat Evidence Dashboard, exposing selected review statistics and existing authorized report/PRZAC context in a private moderator view, without new enforcement or raw identifiers.
- Validation: clean Linux x86_64 game/cgame/UI release build linked, native review-ratio/sample tests passed with C++11 warnings as errors, all 15 Python regression tests and 402 registered cvar checks passed. CI for previous 205 commit: Documentation, Linux Quick and Mixed Quick successful; Multi-Platform queued at time of verification. Interactive ET and other-platform validation for this increment pending.


### Anti-Cheat Evidence Dashboard (210)

- Default-off `g_parazitEvidenceDashboard 0`. Original native PARAZIT Options > Evidence Review panel selects one connected authenticated human and requests a snapshot only on explicit Refresh Selected. Server validates current account/slot/name hash, positive authenticated admin level, `B/evidenceReview` and two-second request throttle shared with `/reviewstats`. Separate `B/reportReview` and enabled reports are required even for aggregate report counts; no new access to report descriptions or identities.
- Shows current PRZAC status and existing recorded event count/memory report state when available; these are monitoring context, not proof of a clean or compromised client. Shows only counts of suspected-cheating allegations by existing open/reviewing/resolved/dismissed status over the last 90 days via a parameterized target-scoped query, without reporter names, text or account IDs. Shows independent current-map SMG statistics with denominators and sample hints from 209; unavailable sources stay unavailable. No combined score/ranking, action to ban/kick, raw screenshot, raw PRZAC violation detail, GUID/HWID/IP, web request, or new recording/database tables.
- Fixed-size private single response, sanitized and matched by the client against the current one-time request token. Demo playback ignores dashboard response; panel data is non-archived, cleared on new requests, close/escape/focus loss, 30-second expiry, map restart and client init/shutdown. A moderator may still see a previously authorized snapshot until expiry or refresh; server rechecks privileges before every new disclosure. Private network commands may be present in moderator demo recordings or locally captured screenshots; do not share these. No claim of erasing already viewed/copied information.
- Runtime matrix: enable dashboard while reporting/stats independently disabled/enabled, verify unavailable vs actual zero; authorized moderator opens current player and refreshes, non-admin/bot/stale slot/name denied, revoke evidence vs report privilege and refresh, check counts after status changes/expiry/deletion, rate limit, late responses after closing/new request/map change ignored and data expires. Verify native menu parsing, scaling and actual render in ET/ET:Legacy. No runtime validation claimed.
- Next: 223 Dynamic Rain Effects and 224–232 graphics/audio; preserve original and licensed assets, retired feature exclusions and existing optional cvars.
- Validation: clean Linux x86_64 game/cgame/UI release build and incremental UI rebuild passed; C++11 report aggregation/storage tests and review rules passed with warnings-as-errors; 16 Python regression tests, generated 403-cvar settings and menu preprocessing/balanced braces passed. Previous 209 commit Documentation, Linux Quick and Mixed Quick successful; Multi-Platform in progress. Native ET menu rendering, actual moderator permissions in a live game and other-platform validation remain pending.

### Visual increment — muzzle, impact and smoke detail (224–226)

- Added optional client-only `cg_parazitMuzzleFlash 0`, `cg_parazitImpactEffects 0`, and `cg_parazitSmokeDetail 0`. Enabled clients receive bounded local muzzle lighting from existing weapon flash colors, a restrained second dust/debris burst on eligible wall impacts, and modestly denser grenade smoke using the existing sprite pool and physics.
- Defaults preserve the stock renderer, sounds, media, gameplay, protocol and statistics. The settings are exposed in the PARAZIT Display menu; runtime/rendering validation remains pending.
- Validation after commits `61de0be`, `9dff932`, and `349e400`: generated server configuration integrity passed (403 registrations), Python profile/media regressions passed (5 + 11 tests), and `git diff --check` passed. Remote compilation is pending for the latest smoke-detail commit.

### Audio increment — custom announcer cue (230)

- Added `build-tools/generate_parazit_announcer.py` and the original generated `pak/sound/parazit/announcer_ready.wav`. `cg_parazitAnnouncer 0` is default-off and layers the cue only on the existing local round-start announcement; it adds no server command, protocol field, gameplay effect or replacement of stock announcer media.
- Runtime and remote compilation validation remain pending.

### UI increment — animated logo (231)

- Added the optional archived `ui_parazitAnimatedLogo 0` setting. The native menu-art integration selects a shader-pulsed version of the existing original PARAZIT logo only when enabled; no new model, protocol, server state or external media is introduced.
- Runtime UI rendering and remote compilation validation remain pending.

### UI increment — dynamic background (232)

- Added the optional archived `ui_parazitDynamicBackground 0` setting. The native menu-art integration selects a restrained shader-pulsed version of the existing original PARAZIT panel only when enabled; no new assets, protocol, server state or gameplay behavior is introduced.
- Runtime UI rendering and remote compilation validation remain pending.

### Atmospheric audit — dynamic rain (223)

- Existing `src/cgame/cg_atmospheric.cpp` already implements map-authored rain and snow, gust parameters, trace-map visibility, bounded particle allocation, shader registration and `cg_atmosphericEffects` density control. Rendering is integrated into the normal view and MultiView paths.
- No new generic weather toggle was added: forcing rain on maps without authored atmospheric metadata would fabricate weather and alter stock maps. The feature remains compatible with ET 2.60b/ET:Legacy and requires no protocol or asset changes.

### Audio audit — weapon and environment routing (227–228)

- Weapon fire, reload, echo, impact, material and distance variants are already selected through the native `weaponInfo_t` media tables and `CG_MissileHitWall`/`CG_MissileHitWallSmall` paths. Replacing those tables globally would alter stock weapon identity and ET 2.60b compatibility, so no duplicate overhaul was introduced.
- Spatial attenuation is delegated to the engine through positional `trap_S_StartSound*` calls; material-specific impact sounds already distinguish metal, wood, glass, stone, water, snow and flesh. The code has no authoritative indoor/outdoor map classification, so no client-side heuristic or unauthorized protocol field was added. The original opt-in announcer cue is the only new audio layer.

### Historical release/dependency audit (2.6.x–2.7.x)

- Web integration withdrawn by maintainer; theme, API, preview and packaging script removed. Native statistics and game administration remain in scope.
- The retired nine-weapon arsenal remains excluded by package checks and the asset manifest. Stock Panzerfaust and PANZER CAM compatibility remain preserved. The remaining 2.6.x status is therefore interactive package/runtime validation, not reintroduction of retired weapon identities.


## Mandatory 3.1.0 release gate: multilingual documentation and Wiki

Maintainer requirement: ship organized, beginner-friendly documentation and GitHub Wiki in English, German, Romanian, Hungarian, Polish and French (en/de/ro/hu/pl/fr) in 3.1.0 itself, not a later release. Use consistent language navigation, separate player/client, server, PRZAC/administration, installation, release notes and developer guides. Preserve historical records separately. Translate explanations, not command names or CVAR identifiers. Document defaults, supported values, dependencies and examples from verified source; distinguish forced client values from server settings. Keep Wiki synchronized with canonical repository documentation. Verify language coverage, links, strict documentation build and actual Wiki publication before stable release. Do not mark this gate complete until evidence exists. No game web integration is authorized.

### Release preparation checkpoint

- The maintainer withdrew the interactive-test waiver: two-client announcements, visual checks and live compatibility sessions require actual recorded results before Stable publication. Keep the PR in draft; do not merge, tag or publish until visual evidence is reviewed and the maintainer approves release. Automated compile, regression, packaging, strict Sphinx and verified actual Wiki gates remain mandatory. No live server restart.
- Asset rights release gate: preserve all existing Apache 2.0, CC BY 4.0, CC0 and third-party grants; package the complete source-code license, current asset license and third-party notices. The prospective reserved-material policy requires item-specific rights verification, not blanket reclassification. Verify the notices are present in final PK3 and loose release files before publication.
- Complete server template verification: 403 registered settings, 370 active `parazit.cfg` settings, 32 host settings and nine empty private settings. The maintainer's commented appendix is preserved as a generator input. The client reference covers 522 distinct registrations (487 names) and 80 distinct shipped PRZAC rules. Historical snapshots compare all six published game tags from 2.3.5 through 3.0.0 with 3.1.0, including source defaults and shipped policy.
- Six localized operator guides and shared English technical inventories are included. Strict Sphinx and the actual GitHub Wiki read-back verification remain release gates. This is not a full translation of every technical reference row.

- Local clean Linux x86_64 Release rebuild of game, cgame and UI succeeded (all three binaries report PARAZIT-Mod 3.1.0); ten standalone C++ rule tests and SQLite report storage test passed with warnings as errors. Sphinx run 50458127280 on commit ac3cf99dec302a0944f5996f815ae23296078ab8 completed successfully. The follow-up packages all six operator guides and shared CVAR references outside the client PK3; release workflow creates a separate strict-Sphinx HTML archive and verifies published asset bytes against SHA256SUMS. Final current-head CI and actual Wiki/release readback remain pending.

### Live ET:Legacy validation checkpoint (2026-12-19, PR #21 follow-up)

- An isolated loopback dedicated server (fresh homepath, fresh SQLite database, all post-3.0 server features enabled) and two ET:Legacy 2.86.2 win-x86 clients were run from a locally built `parazit-3.1.0.pk3` (x86 cgame/ui loaded from the PK3; qagame loose). The public server was not touched. Screenshots were captured for: server browser entry, spectator warmup (oasis), Limbo, first-person spawns on both teams (advanced HP `100/100`, fireteam header, Objective Progress panel `0/8` on oasis and `0/6` on battery), the PARAZIT Welcome menu (204) and the in-game MAIN MENU with PARAZIT OPTIONS / PLAYER PROFILE entries. Map change oasis→battery via RCON retained team, HUD and profile auth.
- Executed and observed: both clients authenticated by SQLite (new users created; `users` row persisted with GUID/HWID hashes), live kills by client 1 on client 2 (score/XP updated, corpse visible, kill line in console), PRZAC server initialization (80 forced CVARs, 306 MD5 hashes, TCP listener) with both clients remaining connected, stock weapon models in first person. No retired weapon assets were present or selected; stock Panzerfaust media and missile-camera code paths were not altered by this checkpoint.
- Bugs found by the live pass and fixed in the same checkpoint: (1) `sprites/medic_revive2` shader registration warning — PARAZIT-only sprite definitions lived only in `materials/sprites.shader`, which the renderer does not load, and `objective_blue`/`objective_red`/`undercover` textures were missing from every package; definitions now ship in `pak/scripts/sprites_parazit.shader` with original generated textures (`build-tools/generate_sprite_media.py`). Warning verified gone on reconnect. (2) Re-authentication after the warmup→round restart never completed for clients connected before the restart: the immediate `guid_request` reply landed in the client-command flood window and was dropped without retry; the reply is now deferred to `frame()` behind the same quiet-interval gate as the role proof. Verified live: `1:00 guid_request → 1:02 authenticate received → authenticated successfully`. (3) Release packaging duplicate archive names (`Invalid archive: PARAZIT-Mod-3.1.0-Documentation.zip` in CI run 50458447450, job Create Release Package) — documentation entries now keep staged relative paths.
- Windows MSVC Release builds of game/cgame/UI succeeded for Win32 and x64; CTest passed 11/11 on both architectures; the 18 Python regression tests and generated-configuration checks passed.
- Not visually verified in this checkpoint (synthetic input on this host could not reliably navigate native menus beyond Welcome/Main Menu, enter console commands consistently, or aim/fire on demand): Player Profile, Display/Cameras/Sound, Report Player and Evidence Review page interiors; hitmarker/directional-damage/bleeding/injury/shell-shock visual timing; MultiView insets; Panzerfaust missile-camera flight; dynamite variants and Bomb flight. These remain covered by the native rule tests and menu-registration regression tests only and are **not** marked passed. The 3.1.0 release hold remains in force: do not merge or publish until visual validation is completed and explicitly approved.

### Omni-Bot live checkpoint (2026-12-19, PR #21 follow-up)

- Manual movement/teleport steering was abandoned after synthetic input proved unreliable for aiming and console command submission on this host (ENTER submits as chat, `cmd`/slash forwarding does not reach cheat commands, relative mouse overshoots in menus). Testing switched to Omni-Bot on the same isolated server, as directed.
- Omni-bot installation verified in the isolated layout: library `omnibot_et.dll` plus `.gm`/`.way` navigation and `_goals.gm` for oasis, battery, goldrush, radar, railgun and fueldump. With the shipped default `omnibot_path ""` the loader's fallbacks (`\<lib>.dll`, `.\omni-bot\<lib>.dll` relative to the process directory) do not resolve inside a `parazit/` mod folder; this matches the documented operator requirement to set `omnibot_path` to the matching bot installation (`docs/SERVER_CVARS.md`). Setting it to the absolute `omni-bot` directory in the isolated test config loaded the library successfully. No shipped-code change was made for this; it is an operator configuration point, not a loader bug fix.
- With `omnibot_enable 1` and `g_parazitBotTarget 8` the roster filled to eight playing clients (PRZ-Fill bot plus named Omni-Bot opponents). Observed live with two real clients kept for player-specific HUD/PRZAC/MultiView paths: bot-vs-bot kills by MP40, Thompson and landmines in `games.log`; bots capturing and failing map objectives (Objective Progress HUD advancing 1/8 → 3/8, `Allies capture the Old City!` announcements); bot voice-chat lines; a real client taking bot fire (110 → 55 HP) and dying, entering spectator (previous checkpoint's killfeed also exercised bot kills); weapons, models, textures and animations rendering for bot players in first-person and spectator views.
- Spectator MultiView (168) was verified live before the bot fill: `mvactivate`/`mvadd 0` showed a stable `VIEW 0` inset of another player's view on the spectator client. Stacking a second inset (`mvadd 1`) and `mvnone` clearing were not confirmed in the same session and remain unverified.
- Still not visually captured in this checkpoint: hitmarker/bleeding/directional-damage/shell-shock/recoil/suppression visual timing during a live client firing exchange (clients died quickly when exposed and blind steering could not place a target in the crosshair for a sustained burst), injury severity readouts in combat, dynamic-death animation variants frame-by-frame, explosion/shell-shock screen effects, Panzerfaust missile-camera flight, and dynamite/Bomb flight. Bot combat proves the server/gameplay paths execute; those client-side visual timings remain **not verified** and covered by native rule tests only. The 3.1.0 release hold remains in force.

### Maintainer-reported watermark restoration (3.1.0)

- Restored the exact maintainer-supplied B4-equivalent `watermark/parazit.tga` logo and an explicit transparent HUD shader. The previous default special-case rendered only PARAZIT text; default and legacy watermark names now register the logo, with text fallback only if registration fails. Existing custom names, size, timing, opacity and protocol remain unchanged.
- Packaging now rejects missing or altered official logo and shader. Verify the default in an actual ET:Legacy session with `g_watermark "parazit"`, client opacity and fade enabled, plus the empty and custom watermark cases. Visual validation remains pending; Stable publication remains on hold.

### Resolved: throwing-knife first-person viewmodel (2026-12-19)

- The reported missing hand/forearm/sleeve during knife charge/throw was reproduced only with the optional external `z_parazit_media.b4.pk3` present (it ships incompatible knife hand/weapon.cfg files at the stock-shared paths and loads after the PARAZIT PK3, overriding the throw animation set). Without that optional package the original PARAZIT implementation is correct: idle, ARMING charge, throw release, post-throw and normal stab all render the complete hand/forearm/sleeve on Allied and Axis, verified live on the isolated bot server with no missing-model/shader warnings. PARAZIT-Mod does not depend on or include the B4 package. The temporary private-path isolation attempt was reverted (895f6e2/6ef1f24 reverted by 92fd54b); original models, paths and weapon configuration are restored. Marked resolved; no further knife media changes are planned.

### Omni-Bot live checkpoint, part 2 (2026-12-19)

- Input-path findings from retesting developer binds: cgame-handled bind commands (`mvactivate`/`mvadd`, `set` cvar packs, `follownext`) execute reliably from a single keypress, and `give all` bind works with cheats enabled. Server-forwarded commands executed from binds (`setviewpos`, `where`, with or without `cmd`/slash prefixes) silently do nothing in ET:Legacy on this host, so teleport/position steering remains unavailable; synthetic console ENTER also submits as chat rather than executing, for the same focus-routing reasons. These are test-harness limitations, not shipped-code changes.
- PANZER CAM verified live: with `g_missileCams 47`, `cg_drawCam 1` and the stock Panzerfaust (obtained via Soldier latched loadout and `give all`), a fired rocket showed the labeled `PANZER CAM` inset with countdown in the corner of the shooter's view, alongside the rocket in flight. Stock Panzerfaust model/guidance and the missile-camera masks (server `L` in PARAZITINFO2, client `cg_parazitMissileCamTypes`) behave as designed; earlier stills that missed the inset were timing failures (sub-second flight to nearby geometry), not a tracking bug — server sets `s.clientNum` on the missile for camera tracking and the client mask includes the Panzerfaust bit.
- Also captured in the same exchanges: a bot Medic reviving the real client (advanced HP readout `55/110`), wounded/reinforcement-queue state with the player's body on the ground, a Panzerfaust team-kill on a friendly bot (killfeed, corpse, blood, self splash HP loss), explosion splash XP credit to the real client, bot models in third person (uniforms, rank chevrons, backpacks), and the intermission performance scoreboard listing humans and BOT-tagged clients with K/D/XP.
- Client-caused hitmarker, bleeding indicator, directional damage chevrons, shell-shock screen/audio effects and injury severity readouts were still not isolated in a still frame (hits registered — XP/splash evidence — but markers at 750 ms did not survive screenshot latency). Dynamite variants and Bomb flight likewise remain uncaptured. Menu interiors (Player Profile, Display, Cameras, Sound, Report, Evidence) remain unverified visually; Welcome and the main menu render correctly. The 3.1.0 release hold remains in force: do not merge or publish until visual validation is completed and explicitly approved.

### Menu layout fixes and continued live validation (2026-12-19)

- Maintainer-reported overlapping text was reproduced and fixed: on the Player Profile sub-pages the large Daily/Weekly and medal rows collided with the captions beneath them (and the second Ranks caption overlapped the last rank row), and on the PARAZIT Display page the half-width toggle pairs (`Muzzle Flash`/`Flash Lighting`, `Smoke`/`Smoke Detail`, `Impact FX`/`Impact Detail`, `Trails`/`PARAZIT Cue`) printed both values over the neighbouring label while `Draw Gun Color`/`Drawgun Alpha` and the objective-hint rows crowded into each other. Rows were respaced (captions moved below the large rows, medal spacing tightened, half-width first items narrowed to 142px) and over-long labels shortened (`Impact FX`, `Obj. hint dist.`, `Hit colors` `High-vis`, `Kill feed anim.`). Regression: the Python menu/configuration suites pass.
- Verified live at 800x600 after the fix: Player Profile main page with authenticated lifetime data (Recruit, rank points, K/D, accuracy, daily/weekly counters) once persistent statistics are enabled on the server (with the shipped default `g_parazitPersistentStats 0` the profile correctly reports statistics unavailable); Achievements & Medals page with no overlaps; PARAZIT Display page with all post-3.0 toggles readable and non-overlapping; PARAZIT Options index; Discord confirmation dialog; Credits page. The restored `watermark/parazit.tga` logo renders in HUD corners on both real clients. Challenges page layout was corrected by the same geometry as Achievements but was not re-screenshotted (relative-mouse navigation could not reliably select it).
- MultiView: a free spectator again showed a stable `VIEW 0` inset. Additional views (`mvadd` for other slots and `mvaxis`) never appeared in repeated attempts: the selected targets were in limbo/follow states at press instants (server rejects those), and the one reliably playing bot slot did not produce a second inset. Server and client code support up to four insets (2x2 grid); multi-inset stacking remains **not verified**.
- Still not captured in stills: client-caused hitmarker/bleeding/directional-damage/shell-shock/injury-severity visuals, dynamite variant viewmodels and Bomb flight, Cameras/Sound/Report/Evidence page interiors. Combat registration itself is proven (XP, splash, kills). The 3.1.0 release hold remains in force: do not merge or publish until visual validation is completed and explicitly approved.

### Continued validation after menu fixes (2026-12-19)

- Cameras page verified live (kill/missile/objective/support/cinematic toggles render cleanly). Sound, Report Player and Evidence Review interiors could not be navigated to reliably with synthetic relative-mouse input (cursor clamping and per-call deltas are inconsistent on this host) and remain unverified visually; their registration and command paths are covered by the Python menu tests and native rules tests.
- `give all` via bind works with cheats enabled; weapon-bank cycling by number keys is inconsistent (slot 3 cycles through owned primaries/heavy weapons depending on state), and server-forwarded bind commands (`setviewpos`/`where`) still do not execute. Client-caused hitmarker/bleeding/directional-damage stills were attempted with synchronized burst captures after correcting aim pitch; hits registered (XP) but no marker frame was isolated. Dynamite/Bomb viewmodels were not reached (Medic latched loadout; Engineer limbo selection not achieved with synthetic clicks).
- CI for the menu-fix commits is green on the pushed heads (including the strict Sphinx fix for the asset-manifest heading). The 3.1.0 release hold remains in force.
- Additional interiors verified in the same session: Cameras page renders cleanly (kill/missile/objective/support/cinematic toggles); Server Info page via Welcome; Credits page. Clipboard paste (Ctrl+V) inserts text into the client console intact, but synthetic ENTER still does not execute the submitted line reliably, and relative-mouse menu navigation remains unstable (observed cursor scaling varies roughly 0.2x–5x between calls), so Sound, Report Player and Evidence Review interiors and a re-screenshot of the fixed Challenges page were not obtained. Those pages are covered by the menu registration/navigation regression tests only.
