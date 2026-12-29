# Manual graphical and gameplay test checklist

This checklist is for the ET Legacy client on a clean test profile. It does not
replace automated tests, dedicated-server checks, or package verification. Use
the matching PARAZIT-Mod client PK3 and server modules, and record the engine
version, package SHA-256, map, resolution, and result for each run.

Run the matching dedicated server and client modules from the same package.
Use two human clients for player-to-player combat checks and three for
team-balance scenarios.

## Clean install and menu layout

- [ ] Start ET Legacy with a new writable homepath containing only the base
  game data and the versioned PARAZIT-Mod PK3. Do not install a separate media
  archive.
- [ ] Confirm the PARAZIT main menu, Options, PARAZIT Clan, chat, voice chat,
  Limbo, Player Profile, rank, challenges, achievements, and leaderboard pages
  open and close without script or missing-asset errors.
- [ ] Check 4:3 (for example 1024x768), 16:9 (1920x1080), 16:10 (1920x1200),
  and ultrawide (3440x1440) layouts.
- [ ] Navigate each menu using both mouse and keyboard. Verify focus, back,
  cancel, send-message, admin-chat, and confirmation actions.
- [ ] Confirm chat panels do not show the removed clan logo and that the frame,
  buttons, fonts, and text remain inside the message panel.
- [ ] Check profile data with lifetime stats disabled and enabled. Confirm
  unauthenticated clients see no private identity data.
- [ ] Open Player Profile from the main menu and in game. Check player name,
  selectable built-in avatar, title, country flag when available, permanent
  rank, level progress, KD, headshots, accuracy, wins/losses, playtime, and
  objective totals against the server's authenticated SQLite records.
- [ ] Open rank, challenge, achievement, medal, profile customization, and
  leaderboard pages. Check navigation/back/cancel behavior and confirm daily
  and weekly progress survives a reconnect without granting duplicate rewards.
- [ ] Change avatar and title, reconnect with the same authenticated GUID, and
  verify the settings persist. Use a second GUID and confirm the first profile
  cannot be read or changed through the UI.

## Funny Bot AI 4.0.5 (optional)

- [ ] Install `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` unchanged beside the server and client mod; do not merge them into the official PK3. Copy `commands.db` to the server mod directory and enable `g_parazitFunnyBots 63` and `g_playDead 1` on a staging server with 12 Omni-Bots (6/6).
- [ ] Run `parazit_funnybot_status`: verify version 4.0.5, 2400 messages (`obscene=2000`), 400 conversations, 4 languages, 119 names and expected sound count (122 with the validation database). Check a colored bot name in the client scoreboard/chat.
- [ ] Trigger automatic bot-kill-bot, bot-kill-human and human-kill-bot Funny reactions: verify the selected public command shows its complete `commands.db` chat message (colors and shortcuts included) alongside its sound, with per-instruction `COMMAND_INSTRUCTION` logs; verify Gavrila (Sounds) #1, #2 and #3 and both submenus of each menu can be triggered by bots and show their original voice-chat text/sound (`voice_sounds` counter); external media currently lacks some referenced WAV files, so audible coverage for those remains NOT TESTED. Manual ET Legacy client test confirmed Funny Sound Command audio/music and HUD messages after the automatic-command fix; regression guards in `tests/parazit_funny_regression_test.py` protect the complete sound+chat routing.
- [ ] Verify a public multi-segment command (`chat ...; playsound ...; chat ...; playsound ...`) executes every instruction in order, preserves `^A`/other colors and expands all eleven shortcuts with the executing bot's context; confirm per-instruction `COMMAND_INSTRUCTION` logs and that a blocked command logs its reason without partial chat-only or sound-only execution.
- [ ] Verify all language modes 0/1/2/3/4/5 and profanity modes 0/1/2/3 produce only allowed languages/tiers; check clean-only and mixed-chance 0/100 boundaries.
- [ ] For sound troubleshooting set `cg_parazitSoundDebug 1` on the client (default `0`): confirm `NCSBLOCK`/`NCSACK_SENT` uses a positive epoch, `NCS_SOUND` registers the sound path with a non-zero handle, and `GLOBAL_CLIENT_SOUND`/`GLOBAL_SOUND` logs a non-empty path and handle on initial connect, reconnect, `map_restart` and map change. Return the cvar to `0` afterwards.
- [ ] Verify shuffle rotation shows no repeat until the pool is exhausted, no immediate repeat after reshuffle/map change, and `g_parazitFunnyBotNames 0` restores original Omni-Bot names. Verify individual memory/rivalries/emotions in status and debug (`memory_updates`, `rivalries`, `rival_kills`, `emotion_shifts`, per-bot `emotion`/`nemesis`), and that `g_parazitFunnyBotMemory 0` clears memory.
- [ ] Trigger contextual conversations from medic/ammo voice requests, artillery kills, deaths and objectives; verify `CONTEXT_TYPE=MEDIC|AMMO|ARTILLERY|DEATH|OBJECTIVE` in start/line logs, same language/tier, alternating speakers and clean fallback to general scripts.
- [ ] Trigger `!dada` with a human kill on a bot; verify expanded chat and audible sound on the client (audio output capture is required for an audible PASS).
- [ ] Activate bot Play Dead after a kill: confirm visible death pose, 650 ms timeout, normal recovery and Omni-Bot resumes movement; use `/playdead` as a human and verify movement/attack/use/weapon selection exits normally with clearance fallback.
- [ ] Verify conversations stay in one language/script with natural pauses, do not break real player chat/admin commands, and respect mute/ignore lists.
- [ ] Check anti-spam blocks (per-bot/global interval, minute cap), round events/recap/Map End, and 15-minute stability with 12 bots (6 Axis/6 Allies), a real client and at least two forced map changes/intermissions.

## Combat experience (2.5.1)

- [ ] Verify ordinary kills, First Blood, revenge, headshot, streak, and
  multikill notifications with each client preference enabled and disabled.
- [ ] Enable the post-death camera and verify only the killer already present
  in the victim's normal client snapshot can be shown. Check disabled/server
  gated behavior, timeout, respawn, disconnect, and spectator transitions.
  Confirm no free spectator view, hidden player location, or historical enemy
  position is revealed.
- [ ] Trigger bounty and nemesis states with authenticated human opponents.
- [ ] Verify the correct notification/reward and duplicate/repeat-kill limits;
  confirm bots and unauthenticated clients cannot farm permanent rewards.
- [ ] Finish a match with several eligible players and verify the MVP is
  announced once using the documented match contribution rules. Check ties,
  draws, disconnects, and a match with no eligible human.
- [ ] Test the PARAZIT-styled camera options and lifetime leaderboard menus
  with mouse and keyboard; confirm Panzer, mortar, rifle grenade, hand grenade,
  artillery and Limbo objective views appear only when permitted by
  the server and selected by the client. Verify feeds stop when their entities
  leave the normal client snapshot.
- [ ] Test loose dynamite interaction and confirm armed objective dynamite
  remains fixed and cannot be moved or kicked.
- [ ] Confirm the distributed server defaults are `g_missileCams 47` and
  `g_parazitKillCam 1`; disable each server bit and kill camera independently.
  Verify `g_parazitObjectiveCam 1` allows eligible Limbo objective views, then
  set it to `0` and confirm the server rejects requests. Test the client opt-out
  `cg_parazitObjectiveCam 0` as well.
  Enable server camera bits 1, 2, 4, 8, 16, and 32 one at a time; check
  client feed masks 0, each individual bit, and 63. A client must not see a
  server-disabled feed. Stale/deleted projectile entities must stop drawing
  except for the timed artillery view described below.
- [ ] On isolated Oasis, enable artillery camera bit 32 in both masks and
  `cg_drawCam 1`. As Field Ops, call artillery on open ground. Verify the
  right-hand inset looks down at the target from mission acceptance, stays up
  after the spotter disappears and closes after the final impact. Repeat with
  Signals level 3 or higher for the longer barrage. Verify the second client
  does not get the caller's camera and that disabling bit 32 or restarting the
  map clears the view.

## Optional bleeding system (post-3.0; not yet executed)

- [ ] With the server default `g_parazitBleeding 0`, compare damage, health,
  weapon statistics, Medic packs, revive and respawn behavior against baseline.
- [ ] In an isolated two-client server, enable bleeding and hit an enemy above
  and below `g_parazitBleedMinDamage`. Check actual post-mitigation threshold,
  one active effect at a time, tick damage/interval, duration refresh cap,
  expiry, death, disconnect, team change and `g_parazitBleeding 0` cleanup.
- [ ] Use a friendly Medic's pack on an actively bleeding teammate, both below
  and at maximum health. Verify treatment, normal healing/reward accounting,
  and that enemy or map health pickups do not treat bleeding.
- [ ] Verify `cg_bleedingIndicator 0/1`, server-only private state delivery,
  and cleanup on death, revive, respawn, map restart, disconnect, spectator,
  camera, MultiView and demo transitions. Confirm it reveals no other player's
  condition.
- [ ] Verify health-over-time preserves valid attacker kill attribution but
  does not add repeated hit, weapon-damage, XP or kill-assist damage statistics.
- [ ] With all `g_parazitInjuries`, `g_parazitArmInjury`, and
  `g_parazitLegInjury` defaults at `0`, verify baseline movement, weapon spread,
  hit regions, statistics and Medic readouts are unchanged.
- [ ] In an isolated server, enable the injury master and each limb toggle
  independently. Hit arm/hand and leg/foot hit volumes above/below
  `g_parazitInjuryMinDamage`; verify severity escalation/caps, expiry and
  recovery, leg speed penalty, arm bullet spread, and no effect from torso,
  head, friendly or environmental damage.
- [ ] Enable `cg_advancedHealthIndicator` for a Medic and verify only a
  currently identified visible teammate or a teammate with an active Medic
  voice request shows arm/leg severity and bleeding status. Verify severity is
  appended to the existing request marker until its expiry. Test aiming through
  walls, an enemy, spectator/camera, userinfo opt-out, target disconnect/team
  change and stale-command expiry.
- [ ] Use a friendly Medic health pack on an injured teammate at full and
  reduced health. Verify injuries stop, normal healing/awards are preserved,
  and map, enemy or unrelated packs cannot treat the state.
- [ ] With `g_parazitExplosionSlowdown` at its default `0`, verify baseline
  movement and explosion behavior are unchanged. Enable it on an isolated
  server and apply qualifying direct/radius enemy explosions above and below
  `g_parazitExplosionSlowMinDamage`: verify severity escalation caps at three,
  repeated hits within 500 ms do not escalate, duration refresh respects
  `g_parazitExplosionSlowMaxDuration`, movement slows by the configured percent
  per level, and state clears on expiry, death, respawn, disconnect and disable.
  Verify friendly, self, environmental/map and below-threshold explosions do
  not trigger the penalty, and existing damage, knockback, stats and kill
  attribution are unchanged.
- [ ] With `g_parazitShellShock` at its default `0`, verify baseline damage,
  camera, HUD and sound are unchanged. Enable it on an isolated server and
  apply enemy explosions above and below `g_parazitShellShockMinDamage`:
  verify severity caps at three, repeated hits within 500 ms do not escalate,
  duration refreshes respect `g_parazitShellShockMaxDuration`, intensity
  respects `g_parazitShellShockIntensity`, and the private state clears on
  expiry, death, respawn, disconnect, map restart and server disable.
  Verify friendly, self, environmental/map, spectator and demo sources never
  trigger it, and test `cg_shellShockEffects` values `0`, `1`, `3` and `7`
  (screen, camera sway, audio) independently, including accessibility removal
  of camera sway while HUD/audio remain enabled.
- [ ] With `cg_parazitWeaponRecoil 0` (default), verify stock view kick and
  recovery are unchanged. Enable it and test `cg_parazitRecoilScale`,
  `cg_parazitRecoilRecovery` and `cg_parazitRecoilMaxAngle` at low/default/high
  values across pistols, rifles, scoped weapons and automatic weapons: verify
  kick scales and accumulates without exceeding the configured maximum angle,
  recovery follows the configured spring speed, and disabling the cvar
  restores stock behavior without changing aim/hit registration, server state
  or persisted statistics.
- [ ] With `cg_parazitWoundEffects 0` (default), verify stock flesh impacts are
  unchanged. Enable it and test bullet, head, limb/torso-height and explosion/
  knife flesh hits on teammates/enemies: verify existing bleed/decals/sound are
  preserved, extra streaks/mist respect `cg_parazitWoundIntensity`, rapid hits
  respect `cg_parazitWoundMinInterval`, and effects remain client-only with
  `cg_showblood 0` still suppressing all blood. Verify map change, spectating,
  demo and MultiView do not leak or persist extra effects.
- [ ] With `g_parazitDynamicDeaths 0` (default), verify all stock death
  animations, sounds, timing and corpses are unchanged. Enable it on an
  isolated server and test prone, headshot, non-gib explosion, knife/melee and
  ordinary bullet deaths: verify the expected stock animation plays for each
  context, gib/limbo/respawn behavior is preserved, death sound remains the
  stock sound, and custom models lacking an animation fall back to stock
  selection without errors. Verify disabling the cvar restores baseline.

- [ ] With `g_parazitWeaponMelee 0` (default), the command causes no
  damage, timer, animation or stat changes. Enable it and bind Weapon Melee
  in Misc; test valid close-range enemy, miss, friendly, wall, repeated
  command, empty magazine, reload, firing, weapon switch, prone, ladder,
  mounted, zoomed, paused, dead, spectator, respawn and disguise loss.
  Verify one knife attempt per accepted swing, ordinary knife kill/damage
  classification, no new ammo consumption, stock spawn protection and a
  short local weapon pose. Test stale pose cleanup across map and life
  transitions. Existing knife and Panzerfaust camera must be unchanged.

- [ ] With `g_parazitSniperBreath 0` (default), verify existing scope sway,
  sprint and stamina unchanged. Enable on a matching server and client and
  hold Sprint while stationary with each classic scope: stamina drains, stock
  spread recovers faster, and minimum sway remains. Check release, exhaustion,
  movement, ladder, swimming, zoomed binoculars, reload, fire, switching weapons,
  death, spectator, respawn, reconnect, prone delay, adrenaline and server cvar
  toggle. Compare scope view and server hit alignment with live two-client
  tests; older servers lacking the optional info key must default to off.

- [ ] With `g_parazitKillCam 1`, test an enemy-caused death with the attacker
  present in the existing client snapshot; verify the stock inset lasts no
  more than 2500 ms. Enable `cg_parazitCinematicDeathCam 1` and check smooth
  inward zoom and countdown bar, then disable it and verify stock styling.
  Test suicide, friendly kill, world death, simultaneous death, respawn,
  revival, team switch, follow, spectator, Limbo, map restart, demo,
  scoreboard, HUD-off, and disabled server/client camera. Confirm no new
  server portal, replay or data; Panzerfaust camera remains unchanged.

- [ ] With `g_parazitMultiView 0` (default), no MultiView portals or insets
  may be created. With it enabled, use a matching client as a free spectator
  with both teams viewable. Add/remove slots using the documented commands,
  test four simultaneous insets and slot 31, invalid IDs -1/32/64, malformed
  input, duplicates, global cap and server entity reserve. Verify no forced
  team switch or respawn; live players, limbo, following spectators and
  spectators denied access to either team cannot add views. Lock a team,
  remove invites, disable the cvar, disconnect targets/viewer, switch teams,
  restart map, enter intermission and verify portals/list/insets disappear
  without leaking data or changing the normal spectator view. Check rendering
  with 4:3/widescreen, HUD-off, scoreboard and crowded maps.

- [ ] Beta 4: enable both `g_parazitMultiView 1` and `g_parazitMultiViewAuto 1`.
  Join free spectator without any client command. With four eligible target
  players (human or bot), verify four live insets within one second and
  preference for both teams. Disconnect a target, enter Limbo, switch teams,
  and restart the map; check automatic replacement or fewer views if there
  are not enough eligible slots. Verify manual removal refills with auto on,
  auto off restores manual operation, and master off removes all views.
  Check team locks, follow, spectator disconnect, 32 global portal limit,
  entity reserve and both widescreen and 4:3 rendering.

## Baseline and Last Man Standing

- [ ] Run Objective gameplay with random events off.
  Confirm team selection, class loadouts, objective construction, XP, MapVote,
  bots, PRZAC heartbeat, and round transitions still work.
- [ ] Run `g_gametype 5` on an LMS-compatible map. Check warmup, survivor flow,
  round limits, match limits, team balance, spectator follow restrictions, and
  map transitions.

## Random events and transitions

- [ ] With events disabled, confirm movement speed and gravity match server
  settings over several minutes.
- [ ] Enable each of the ten event mask bits individually; confirm the
  announcement, expected effect, configured duration, and restoration.
- [ ] Verify Random Weapon selects a class-primary weapon on spawn and blocks
  weapon pickups or switches to other weapons until the event ends.
- [ ] Verify Double XP doubles skill awards for the event duration only.
- [ ] Confirm temporary weapon cvars return to their prior values when an event
  ends, is disabled, the match pauses, or the map shuts down.
- [ ] Check interval clamps (59, 60, 3600, 3601), duration clamps (4, 5, 300,
  301), and an empty mask (`0`).
- [ ] Test warmup, pause, intermission, map restart, bot balancing, PRZAC,
  profile progression, scoreboards, and reconnect protection alongside regular gameplay. Confirm kills do not create authenticated lifetime progression
  rewards for bots or unauthenticated clients.

## Evidence to record

- [ ] Attach screenshots for each resolution and each new menu page.
- [ ] Save server console logs for mode start, stage changes, infections,
  random events, match end, and map transitions.
- [ ] Report any missing assets, HUD overlap, client/server mismatch, warnings,
  crashes, or team/score inconsistencies before approving a stable release.

## Revenge target lifetime

- [ ] With `g_revenge 1`, have a human opponent kill another during live play.
  Verify the target survives respawn and grants one Battle Sense XP on revenge.
- [ ] Verify a team change, disconnect, slot reuse, or map restart clears the
  target. Warmup kills, team kills, and bot kills must not create revenge.

## Revenge rewards and hand grenades

- [ ] With `g_revenge 1`, test `g_parazitRevengeXP` at 0 and 1. Confirm the HUD notice in both cases and toggle the audio with `cg_killspreesounds`.
- [ ] Arm dynamite at a primary objective and at a destructible objective construction. Look away and confirm that the engineer sees the remaining seconds while the charge is in range. Repeat with a custom fuse length, then verify the timer disappears on defuse or explosion.
- [ ] With `g_canisterKick 1`, kick one Axis and one Allied hand grenade. Test the default 500 ms cooldown and values 0 and 5000 using `g_parazitGrenadeKickCooldown`. Confirm the original fuse, thrower damage credit and camera remain intact even with `g_canisterKickOwner 1`. Recheck armed objective dynamite.

## Combat awards

- [ ] Finish a round with eligible weapon and Revenge kills. Click in the Roll of Honor to switch between round and combat awards. Check names, teams, counts, ties, map resets and the absence of empty entries. Older clients should retain their normal round awards.

- [ ] Open the performance page. Compare distance (game units), survival (seconds), deaths and selfkills against the round. Check medic and team support counts, and confirm the displayed Match MVP matches the announcement when enabled.


## Grenade Throwback

- [ ] With `g_canisterKick 1` and `g_parazitGrenadeThrowback 1`, aim at a slow live hand grenade within reach and use `/throwback`. Verify it changes direction, keeps its fuse, and credits its original thrower.
- [ ] Try a grenade behind a wall, above or behind the player, beyond reach, still moving quickly, already redirected during cooldown, and a non-hand-grenade projectile. Verify those attempts leave the projectile unchanged.
- [ ] Disable either switch, then try while dead, in limbo, spectating, or using a mounted gun. Verify the command has no effect and normal grenade kicks still work when enabled.

## Rifle-grenade weapon drops

- [ ] With weapon dropping enabled, equip a Kar98 or Carbine with loaded and reserve rifle grenades. Drop it and check both launcher pools are cleared for the original holder. Check the recipient inherits the original loaded and reserve amounts. Repeat the drop and pickup to catch duplicated rounds.
- [ ] Repeat with a recipient who already holds the rifle. Check that launcher rounds go into reserve subject to the existing ammo cap. Verify that manually dropping while mounted or deployed has no effect.
- [ ] Drop and recover a primary weapon with a partial clip and a non-empty reserve. Compare both pools before and after pickup with compatible pickup permissions. Repeat with a shared reserve and with a recipient already at the reserve cap.

## Magazine drops

- [ ] Enable g_parazitAmmoDrop and start live play. Use /dropmagazine while holding an eligible weapon with a full spare magazine. Verify reserve decreases, clip stays unchanged, and the same player cannot drop a second pack before pickup or expiration.
- [ ] Verify compatible teammate pickup consumes the pack once without XP. Try incompatible ammo, insufficient reserve capacity, an enemy, warmup, knife-only mode, and the default disabled setting. Verify the pack expires at the configured lifetime.

## Unarmed dynamite appearances

- [ ] Set cg_parazitDynamiteVariant to 0, 1, then 2 while viewing unarmed charges. Confirm stock, brown bundle and red-brown bundle appearances. Invalid values should use the stock appearance.
- [ ] Arm and disarm the charge on an objective. Confirm armed appearance, fuse cues, defuse HUD, collision and objective behavior remain correct with each client setting.

## Explosion detail

- [ ] Compare cg_parazitExplosionDetail 0, 1, and 2 at close range. Confirm the extra effects stop beyond 1600 units and underwater. Repeat with simultaneous explosions, on map change, and in demo playback.

- [ ] Compare explosion detail 2 and 3. Only level 3 adds the brief warm scene light. Check with dynamic lighting enabled and disabled, on map restart, and while replaying a demo.

## Wounded-player dragging

- [ ] Enable g_dragCorpse. Use secondary activate on a wounded teammate, then revive them. Try an enemy, a limbo player, an objective carrier, a teammate on another floor, and a teammate behind a wall or another player.
- [ ] Have an enemy use play dead and then take lethal damage. Confirm the corpse cannot be dragged even if the play-dead flag persists.



## Objective trigger without a resolved target

- [ ] In an isolated map fixture, detonate armed dynamite overlapping an opposing objective trigger whose target chain has no resolved explosive. Confirm the trigger path completes without a crash and no destruction XP is granted for a missing explosive.
- [ ] With high explosion detail selected, disable Explosions in the Display menu. Verify the added smoke, debris, and light are disabled while the positional audio remains available.

## Experimental M1 Carbine

- [ ] Start isolated Oasis with `devmap oasis` and set `g_allowDropWeapon 1`.
  Join with two Allied Engineers. Set `cg_parazitRifleTest 1` before connecting on the first client only.
  Select the M1 Carbine on the opted-in client and the Garand on the stock client.
  Confirm the respective 15/30 and 8/16 starting rounds. Verify a shot and reload
  on the Carbine.
- [ ] Drop the Carbine using `dropweapon`. With the setting off, the second
  client should retain its Garand when attempting to pick up the Carbine.
  Reconnect with the setting on and choose a stock primary weapon. Pick up
  the dropped Carbine and verify that it retains its clip and reserve.
- [ ] Verify a Carbine and a Garand obituary in separate encounters. Repeat
  the loadout test with cheats disabled and confirm both receive the Garand.

## 3.0.0 HUD and CPR regression checklist (pending runtime)

- [ ] Bind CPR and Next Scoreboard Page in Misc controls; verify each binding invokes its existing command.
- [ ] With CPR disabled, verify no revive or charge consumption. With CPR enabled, test eligible teammates, insufficient charge, enemy targets and limbo targets.
- [ ] Confirm successful CPR updates revive awards and Medic_Revive logs without syringe hits or XP.
- [ ] Exercise all six speedometer modes, Off, refresh limits, spectator target changes and round restarts.
- [ ] Verify invalid crosshair sizes do not render and subsequent HUD colors remain correct.
- [ ] Cycle scoreboard overflow pages with team and spectator rows.

These are pending runtime checks, not recorded passes.


## Post-3.0: optional health and construction HUD

These checks are planned, not recorded as passed.

- [ ] With both new CVARs at 0, verify the existing HUD and cursor hint are unchanged.
- [ ] Enable `cg_advancedHealthIndicator 1`; check HP/capacity and low-health colors on both HUD layouts, with stock Medic bonus and custom class max HP. Check 4:3 and widescreen.
- [ ] As a live Medic, identify a friendly player and check HP/distance; send a team Medic request and compare the marker. Verify no enemy readout, and no new readout on class/team change, in Limbo or while following another player. Change map and reconnect; verify no stale teammate health.
- [ ] Enable `cg_constructionProgress 1` as a live Engineer; inspect a buildable objective at zero, intermediate, and nearly complete stage progress. Check stage resets, no progress on an unrelated repair hint, and no extra bar when following or in third person.
- [ ] Toggle both settings through Display; verify saved configuration is respected after restart.


## Post-3.0: optional hitmarker

- [ ] Verify `cg_hitmarker 0` leaves the existing hit sounds and display unchanged. Enable it and compare normal/head enemy hit notices, friendly hits, misses, counter wrap and rapid hits; no victim identity or damage amount should be displayed.
- [ ] Test both palettes and low/high duration via Display, with hitsounds on/off. Verify the marker fades, and does not appear when spectating, following, in Limbo, in MultiView, or in a camera. Check respawn, map restart, resolution and scoped weapons.


## Post-3.0: optional directional damage indicator (pending runtime)

- [ ] Verify `cg_damageIndicator 0` leaves the old damage blend and HUD unchanged. Enable it and compare front, sides, rear and diagonal incoming direction; rotate during fade and check that the cue remains relative to the latest reported world direction.
- [ ] Compare damage with no reliable horizontal direction (falling/world and near vertical) against a directional event; check for four symmetric dots rather than a false direction. Rapid events should replace the previous cue; no attacker identity or new data should be displayed.
- [ ] Check all four palettes, opacity 0/100, min/max duration and intensity. Verify smooth fade and fit with normal/alternate HUD, wide aspect, hitmarker, construction hint and scoped weapons. Verify no cue on respawn, map restart, death, Limbo, follow, MultiView, demo playback, third-person/camera, binoculars, scoreboard or HUD-off.

- [ ] With hitmarker enabled, toggle `cg_hitmarkerElimination` and compare authorized enemy eliminations to nonlethal hits, teammate/self kills and assists. Check simultaneous hit and elimination, both palettes, duration, and clearing on death/respawn, spectator/follow and map restart. On an older server without `xkill`, only normal/head notices should appear.
- [ ] Toggle `cg_hitmarkerEliminationSound` independently of visual cues and `cg_hitsounds`; compare confirmed enemy eliminations with existing revenge/headshot sounds enabled or disabled, verify no new sound for teammates, self or assists.


## Post-3.0: construction and repair extension (pending runtime)

- [ ] Enable construction progress and inspect a named single-/multi-stage construction, including no progress, stage reset, decay and completion; compare objective name and stage with the actual server target. Try two nearby objectives, switching team/class, dying/respawning and leaving/reentering the trigger.
- [ ] Repair a damaged MG42/AA gun in a stock-compatible map and compare 0–255 repair units with the distinct repair bar/label. Verify no repair bar when the gun is fixed. With the new client and an older server, construction percent should still work without metadata; older clients should receive no new command from a new server. Verify opt-out at runtime, stale metadata timeout, and malformed command rejection.

### Post-3.0 Bomb visual replacement

- [ ] On both teams, equip and throw the existing Bomb; confirm the larger spherical metal shell, legible matching HUD icon and preserved hand/throw animation.
- [ ] Inspect the settled projectile from different angles and on slopes; ensure it neither floats nor clips excessively through the floor. Confirm pickup art displays and the original gameplay behavior is unchanged.
- [ ] Confirm unarmed dynamite variants 1 and 2, original mode 0, and armed dynamite appearance.

### Animated kill feed (post-3.0, feature 175)

- [ ] In Display enable Animated kill feed; with both left-side and Icons obituary modes, verify icon and colored text ease in together, remain at the original position, then fade/slide out. Verify kills, suicides and teamkill colors, rapid bursts, long player names and both popup icon sizes.
- [ ] Verify popup fade 0, short hold, popup count 0, demo seek and changing settings during active notices. Disable animation to restore stock rows; chat, objective/pickup popups and personal notification stay independent.

### Visual suppression (post-3.0, feature 136)

- [ ] With `cg_parazitSuppression 0`, verify unchanged impact effects. Enable Suppression in Display; nearby unobstructed hostile wall impacts should produce subtle fading peripheral darkening; distant impacts, hits behind opaque geometry, teammate and self impacts, flesh hits, non-player shooters and normal projectile explosions must not trigger it.
- [ ] Verify manned MG42, rapid repeated impacts, 4:3 and widescreen, overlap with shell shock, respawn, team switch, demo/follow/third-person, Limbo, HUD off and disable during active effect. No audio, aim change, additional damage or statistics.

### Existing destructible helmets (post-3.0 audit, feature 138)

- [ ] Verify first eligible headshot removes helmet and spawns the existing lost-hat effect; later headshots do not spawn another hat or apply the initial helmet protection. Check scoped-rifle behavior, both teams, dead bodies and respawn. Verify ammo-pack replacement only with `g_weapons` bit 16384, including restoration of visual and protection state.

### Artillery warning HUD (post-3.0, feature 155)

- [ ] Verify immediate stock hint when entering a pending friendly artillery zone; with enhanced banner enabled, verify readability at 4:3 and widescreen. Confirm enemy artillery alone does not trigger it. Stay in zone across refreshes and leave it, disable server/client hints, die, respawn, join spectator/Limbo, map restart and demo playback. Without a refresh the hint must vanish after 2500 ms even on an older server. No simulated countdown or enemy position.

### Disguise status (post-3.0, feature 160)

- [ ] Enable Disguise status in Display. As Covert Ops on both teams, acquire a uniform, verify the existing icon with active label, then lose the disguise and verify the 1.8 s loss label. Reacquire, switch class/team, die/respawn, follow/spectate, record/play demo, disable setting and capture objective. Verify no enemy status or disclosure changes and no overlay overlap in both HUD layouts.


### Best Kill of the Match (post-3.0, feature 169)

- [ ] Default off: existing awards unchanged. Enable on a controlled live two-human round; after distinct qualifying direct firearm deaths, check performance row winner, weapon, approximate distance, confirmed headshot and elapsed match time. Test all three criteria, score ties, unknown masks, and setting changes mid-round.
- [ ] Verify warmup, pause, bots, teamkills, suicides, delayed damage, unsupported weapons, short victim life, alternating same-pair kills and repeats inside the 30-second cooldown cannot win. Confirm no XP, lifetime stats, new camera feed or replay. Test long/color-coded names, disconnect/reconnect, name/team changes, late join during intermission and next map reset.


### Objective progress HUD (post-3.0, feature 176)

- [ ] Default off: existing HUD unchanged. Enable in Display on both teams; compare numbered states to Limbo on Objective, Stopwatch, Campaign and custom maps with stock objective script statuses. Verify complete, failed, explicitly open, omitted and malformed statuses, 1–8 count, and map restart.
- [ ] Verify missing metadata hides the panel, partial metadata marks unknown, other team's state is not shown, HUD-off, spectator/follow, death, Limbo, intermission, camera and demos suppress it. Check right-side stack at 4:3 and widescreen with round timer, Live Stats, reinforcement counter and legacy construction/dynamite hints.


### Welcome Menu (post-3.0, feature 204)

- [ ] Open PARAZIT Options > Welcome on an active server, verify hostname, class guidance, all navigation shortcuts, website/community confirmation, Esc and Continue. Check 4:3 and widescreen, custom menu list fallback, long/color-coded hostname, language rendering and no overlapping text.
- [ ] Default auto-off: no new popup. Select Show next time, open the in-game menu and confirm one presentation, no repeat across menu openings, reconnect or map changes. Do not show again should persist while manual access remains available. Verify no forced popup in active play, loading, intermission or front-end.

## MultiView — real spectator transition (pending runtime)

- [ ] Join Axis, then explicitly run `/mvactivate`; after server team change verify TAB lists your own name under Spectators and only then cameras appear. Repeat from Allies and from limbo.
- [ ] Verify ordinary `/team spectator` with automatic MultiView; cameras appear after free spectator state. With auto enabled, alive and dead playing-team members must never be moved automatically.
- [ ] Verify disabled MultiView, intermission, max-lives denied team change, and locked-team access do not grant any camera views. Rejoin a playing team and confirm cameras disappear and TAB shows the new team. Test toggle with auto disabled and automatic refill with auto enabled.

## v3.1.2 Display navigation (pending runtime)

- [ ] Open Display at 640x480 and widescreen. Verify Crosshair Names has its own row, no overlap, and toggles the existing cg_drawCrosshairNames setting.
- [ ] Open Combat HUD, check every moved option is visible and editable, and verify BACK and ESC return to Display. Return from Display to PARAZIT Options.
- [ ] Open Player Profile from the frontend and in game. If the destination is missing from an older media pack, the current menu remains visible and the console reports the missing target; otherwise verify normal entry and return.

## ForceCvar independent of PRZAC (pending runtime)

- [ ] Set przac_enable 0 and a nonempty przac_forceCvarFile, restart the map, connect a human client and verify an exact rule and a bounded range. Check !przac_status reports file/count/load result. Confirm anti-cheat scans are disabled.
- [ ] Toggle przac_enable 1 then 0 with a connected client and confirm the same rules remain enforced. Verify new connections and vid_restart receive the policy under the deferred command budget.
- [ ] Reload a changed file with !przac_reload. Test missing file (previous rules retained and status reports failure) and explicit empty filename (clear rules without resetting already-applied values).

## Spectator Camera 2.0 (pending runtime)

- [ ] With two eligible Axis and two Allies, verify four distinct feeds, original colored names including long names, correct team flag and class icon. Test manual /mvall and auto mode when one team joins late, and when players disconnect or change team.
- [ ] Verify first-person held stock weapon and parts change when target switches weapons. Test engineer tools, rifles, SMGs, sniper zoom, prone and mounted weapons. Remote pose is approximate; no claim of exact reload, scope or firing animation.
- [ ] Confirm other snapshot players/models appear in camera feeds without duplicating audio or advancing local weapon animation; main HUD and controls remain unchanged. Locked teams, limbo, follow and scoreboard must never show unauthorized feeds.

## PRZAC scoreboard shield (pending runtime)

- [ ] With PRZAC enabled and the authorized admin integrity setting active, verify an amber shield, not AC letters or a green verification check, for a human reporting a heartbeat. Verify normal and compact scoreboards, long colored names, ranks, roles and medals do not shift the statistics columns.
- [ ] Without permission, with PRZAC disabled, with the client setting disabled, on bots or when status expires, no shield is displayed. Verify map restart, disconnect, slot reuse and privilege changes; a heartbeat is not proof of a clean scan.

- [ ] Suppression regression: while a cue is active, briefly open and close Limbo or change camera mode within its 800 ms lifetime. Confirm the old cue does not reappear after returning to local first-person play.

## Last Stand (v3.1.6)

- [ ] With `g_parazitLastStand 0`, compare stock lethal hits and all stats. Enable it and test two opposing players (also a bot): eligible lethal portable firearm body hit leaves 1 HP once per spawn, local center message, normal weapon controls and half movement speed for up to configured duration. No new death, kill XP or revive event.
- [ ] Second hit can kill immediately; headshots, gibbing, mounted guns, melee, friendly fire, explosions, suicide, warmup and sniper/headshot-only modes cannot activate it. Test nonlethal hit, already 1 HP and damage exactly equal to health.
- [ ] Medic pack/regen above 1 HP, duration expiry and disabling release the slowdown without refunding the use. Test death, respawn, revive, team change, map restart, pause, disconnect and slot reuse. Verify stats use actual accepted damage; combine with bleeding and leg injury. No new protocol or menu requirement.

## Weapon inspection (v3.1.7)

- [ ] Use /inspect and bind a key to inspect with standard pistols, SMGs, rifles and extended carrier models. Check first-person pose is smooth and returns to idle in 1.5 seconds, camera aim remains stationary, no model clipping at 4:3/widescreen and various cg_fov/gun offsets. Test repeated key toggles off.
- [ ] Fire, reload, switch, sprint, zoom, hide gun, die, respawn or open camera/limbo during the pose; normal animation resumes immediately without ghost pose. Not available for demo, follow, spectator, third person, deployable mounted weapons or tools. Compare weapon ammo, shots, hit traces and timing against no inspection.

## Helmet Physics (v3.1.8)

- [ ] With cg_parazitHelmetPhysics 0, verify stock headshot helmet loss and protection, including a missing/delayed character model or tag (no error, no hat at map origin). With 1, check existing helmet models tumble in three axes, bounce and settle on slopes, stairs and moving platforms with no angular jump, disappear after about 12 seconds, and fall again if support is removed.
- [ ] Verify first-person, spectator, respawn, corpse gib, helmet restore, map restart, low/high FPS, nodrop pits, fire effects and multiple headshots. Other debris behavior, damage, hit detection, armor and collision must be unchanged.

## Engineer sandbags (v3.1.9)

- [ ] Default disabled. Enable on isolated server, use /sandbags as living Engineer on open flat terrain. Confirm original cloth model is visible to both clients and matches collision in movement, bullets and jumping. Verify no invisible blockers on clients, no additional XP, 180 HP destruction, 30s expiry, one per connection, two/team and four/global.
- [ ] Reject placement from non-Engineer, spectators, dead/limbo, mounted, air, prone, pause/LMS, through walls, slopes, gaps, water, pits, narrow passages, occupied positions, near spawn points, objective triggers, doors, movers or items. Check custom maps and bots specifically; do not enable publicly until these tests pass.
- [ ] Test attack by both teams, rapid requests, entity/model budget exhaustion, disabling, owner team change, disconnect/slot reuse, round and map change. Verify no leftover collisions or modified map entities.

## HD tracers (v3.1.10)

- [ ] Compare default stock style and cg_parazitTracerHD 1 with matching cg_tracerChance, width, length and speed. Verify same occurrence, path endpoints and visibility, no change to weapons/accuracy, no audio or additional information; electric sparks unchanged. Check close, long, mounted, water and flesh impacts, low/high FPS, widescreen and spectators; no tracer beyond impact after muzzle-tag shift or CVAR change.

## Tactical Ping (v3.2.0)

- [ ] Four clients across teams, including spectator/follow: default server 0 yields no marker. Enable 1 and use /vsay_team TacticalPing and /tacticalping aimed at static surface. Sender and live same-team clients get one fixed 5s marker/chat notice; opposing team, spectator/follow/limbo, bots and ignored senders receive no ping data. Inspect client console/reliable messages if available, not only visuals.
- [ ] Reject public/buddy TacticalPing macro, long range/sky/no impact, player hit, dead sender, muted sender, pause and rapidly repeated attempts. Verify no position supplied by client is honored. Check four-second personal/1.5-second team limit, overwrite, expiration and team change/death/respawn/map restart. Toggle client preference and HUD; no stale marker after switching teams or following. Normal voice commands remain unchanged.

## 3.4.0 development candidate checklist (not yet runtime-verified in this session)

- [ ] Launch paired 3.4.0 clients and verify the restored 3.2.6 Stable menus and visual interface at 4:3, 16:9 and ultrawide: main menu, in-game menu, Limbo, vote menu, controls/bind menu, general options, display/graphics settings, HUD options, Player Profile (profile/ranks/challenges/achievements/customize), PRZAC/report/evidence menus, server info, loading/connection and confirmation dialogs. Confirm original fonts, colors, backgrounds, textures, layout and PARAZIT-Clan branding; confirm no 3.4.0 redesign screens/theme are present and ESC/BACK/navigation work.
- [ ] Profile 2.0 backend on isolated server with `g_parazitPersistentStats 1`: play eligible matches, verify weapon rows, match history order, assists, records, achievements, prestige command boundary and privacy mask hiding leaderboard rows; restart server and verify persistence; verify old 3.2.6 database migrates and rollback from backup works. The original 3.2.6 Player Profile menu is the UI reference.
- [ ] PRZAC: with `przac_enable 0` verify ForceCvar still enforced; verify `przac_logRetentionDays` prunes only timestamped lines; verify server-authoritative `securitypanel` returns only own data to regular players and aggregate data only with `evidenceReview`; verify `adminpanel` rejects non-admin and never exposes credentials/raw logs; verify `reportexport` command CSV output.
- [ ] Notifications: with each `g_parazitNotify*` cvar at 0 verify announcement is suppressed while XP/streak/record/first-blood state remains; with 1 verify stock behavior.
- [ ] Existing regression smoke: Panzerfaust/PANZER CAM, Molotov, corpse pose, sandbags, team-only tactical ping with two clients, reconnect, SQLite restart and no external media package loading.


## 4.1.0 AI assistant and human-like AI checks

- [ ] Server starts with compiled defaults off; enabling `g_parazitAIAssistant 1` before map load advertises `parazit_aiAssistant 1` and `!aihelp`, `!aicvar`, `!aibind`, `!aiconfig`, `!aimap`, `!aiobjective`, `!aifunny`, `!ai`/`!ask` reply privately to the requesting client in EN/RO/HU/PL.
- [ ] Mode `2` with local llama.cpp on `127.0.0.1:8089` answers a class-ID selection; stopping the backend degrades to help state `1` without blocking the game, and restarting recovers within the retry window.
- [ ] Optional Ollama (`g_parazitAIOllama 1`, installed model) works only via loopback, fails closed when offline and recovers on a later request.
- [ ] Unknown/unsafe questions fail closed; `!ai write a poem` or questions about RCON/passwords never invent commands or expose private data.
- [ ] `parazit_ai_status` / `parazit_funnybot_status` show `AIHuman enabled=20/20` when all switches are on; toggling individual `g_parazitAI*` switches changes only the matching system.
- [ ] Observe `[PARAZIT-FUNNY] AIHUMAN` lines for tactical commander, commentator, human reactions and challenge start/completion; verify profiles update and `parazit_ai_reset` clears them.
- [ ] Client HUD checkbox `cg_parazitAIAssistantHUD` hides/shows the right-stack card without overlapping timer/objective/statistics; menus/scoreboard/spectator hide it.
