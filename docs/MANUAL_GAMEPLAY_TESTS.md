# Manual graphical and gameplay test checklist

This checklist is for the ET Legacy client on a clean test profile. It does not
replace automated tests, dedicated-server checks, or package verification. Use
the matching PARAZIT-Mod client PK3 and server modules, and record the engine
version, package SHA-256, map, resolution, and result for each run.

Run the matching dedicated server and client modules from the same package.
Use at least two human clients for combat modes and three for infection and
team-balance scenarios. Keep Objective mode as the control case, then restart
the server after changing the latched `g_parazitGameMode` setting.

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

## Combat experience (2.5.1)

- [ ] Verify ordinary kills, First Blood, revenge, headshot, streak, and
  multikill notifications with each client preference enabled and disabled.
- [ ] Enable the post-death camera and verify only the killer already present
  in the victim's normal client snapshot can be shown. Check disabled/server
  gated behavior, timeout, respawn, disconnect, and spectator transitions.
  Confirm no free spectator view, hidden player location, or historical enemy
  position is revealed.
- [ ] Trigger bounty and nemesis states with authenticated human opponents.
- [ ] Enable `cg_parazitBulletWhizz`, confirm nearby enemy bullets play all
  three sound variants, then disable it and confirm silence.
  Verify the correct notification/reward and duplicate/repeat-kill limits;
  confirm bots and unauthenticated clients cannot farm permanent rewards.
- [ ] Finish a match with several eligible players and verify the MVP is
  announced once using the documented match contribution rules. Check ties,
  draws, disconnects, and a match with no eligible human.
- [ ] Test the PARAZIT-styled camera options and lifetime leaderboard menus
  with mouse and keyboard; confirm Panzer, mortar, rifle grenade, hand grenade,
  landmine, artillery, and Limbo objective views appear only when permitted by
  the server and selected by the client. Verify feeds stop when their entities
  leave the normal client snapshot.
- [ ] Test loose dynamite interaction and confirm armed objective dynamite
  remains fixed and cannot be moved or kicked.
- [ ] Confirm the distributed server defaults are `g_missileCams 63` and
  `g_parazitKillCam 1`; disable each server bit and kill camera independently.
  Verify `g_parazitObjectiveCam 1` allows eligible Limbo objective views, then
  set it to `0` and confirm the server rejects requests. Test the client opt-out
  `cg_parazitObjectiveCam 0` as well.
  Enable server camera bits 1, 2, 4, 8, 16, and 32 one at a time; check
  client feed masks 0, each individual bit, and 63. A client must not see a
  server-disabled feed, and stale/deleted projectile entities must stop drawing.

## Baseline and Last Man Standing

- [ ] Run Objective gameplay with `g_parazitGameMode 0` and random events off.
  Confirm team selection, class loadouts, objective construction, XP, MapVote,
  bots, PRZAC heartbeat, and round transitions still work.
- [ ] Run `g_gametype 5` on an LMS-compatible map. Check warmup, survivor flow,
  round limits, match limits, team balance, spectator follow restrictions, and
  map transitions.

## Gun Game

- [ ] Set `g_parazitGameMode 1`, restart the server, and join with two human clients
  plus optional Omni-Bots.
- [ ] Verify the ten-stage sequence, correct team sidearm/SMG, one- and
  two-kill stage settings, and stage notice after each progression.
- [ ] Verify death resets the stage and partial stage kills.
- [ ] Verify weapon and ammo pickups cannot bypass the current stage.
- [ ] Confirm only a final-stage knife or throwing-knife kill queues intermission
  and records the normal match exit; a final-stage firearm kill does not win.
- [ ] Confirm bots receive the same loadout and can progress.

## Zombie Mode

- [ ] Set `g_parazitGameMode 2`, restart the server, and connect at least two
  players. Verify the initial zombie is announced and other players join the
  human team.
- [ ] Verify team switching cannot escape the assigned zombie/human role and
  that zombies spawn with a knife and cannot pick up weapons or ammo.
- [ ] Check immediate infection and delays of 1 and 60 seconds. Confirm a
  victim joins the zombie side only when the delay expires.
- [ ] For the Omni-Bot 0.92 Zombie test, set `BalanceTeams = 0` in the
  isolated bot configuration. Confirm the console does not repeatedly report
  attempted bot moves between role-locked teams.
- [ ] Test zombies and humans with Omni-Bots, disconnects, reconnects,
  spectators, limbo, and map restart.
- [ ] Verify the round ends after all connected humans become zombies and does
  not end while a human remains.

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
  profile progression, scoreboards, and reconnect protection alongside each
  mode. Confirm mode kills do not create authenticated lifetime progression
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
- [ ] With `g_canisterKick 1`, kick one Axis and one Allied hand grenade. Test the default 500 ms cooldown and values 0 and 5000 using `g_parazitGrenadeKickCooldown`. Confirm the original fuse, thrower damage credit and camera remain intact even with `g_canisterKickOwner 1`. Recheck armed objective dynamite.

## Combat awards

- [ ] Finish a round with eligible weapon and Revenge kills. Click in the Roll of Honor to switch between round and combat awards. Check names, teams, counts, ties, map resets and the absence of empty entries. Older clients should retain their normal round awards.

- [ ] Open the performance page. Compare distance (game units), survival (seconds), deaths and selfkills against the round. Check medic and team support counts, and confirm the displayed Match MVP matches the announcement when enabled.
