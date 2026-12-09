# Manual graphical and gameplay test checklist

This checklist is for the ET Legacy client on a clean test profile. It does not
replace automated tests, dedicated-server checks, or package verification. Use
the matching PARAZIT-Mod client PK3 and server modules, and record the engine
version, package SHA-256, map, resolution, and result for each run.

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

## Baseline and Last Man Standing

- [ ] Run Objective gameplay with `g_parazitGameMode 0` and random events off.
  Confirm team selection, class loadouts, objective construction, XP, MapVote,
  bots, PRZAC heartbeat, and round transitions still work.
- [ ] Run `g_gametype 5` on an LMS-compatible map. Check warmup, survivor flow,
  round limits, match limits, team balance, spectator follow restrictions, and
  map transitions.

## Gun Game

- [ ] Set `g_parazitGameMode 1`, restart the map, and join with two human clients
  plus optional Omni-Bots.
- [ ] Verify the ten-stage sequence, correct team sidearm/SMG, one- and
  two-kill stage settings, and stage notice after each progression.
- [ ] Verify death resets the stage and partial stage kills.
- [ ] Verify weapon and ammo pickups cannot bypass the current stage.
- [ ] Confirm only a final-stage knife or throwing-knife kill queues intermission
  and records the normal match exit; a final-stage firearm kill does not win.
- [ ] Confirm bots receive the same loadout and can progress.

## Zombie Mode

- [ ] Set `g_parazitGameMode 2`, restart the map, and connect at least two
  players. Verify the initial zombie is announced and other players join the
  human team.
- [ ] Verify team switching cannot escape the assigned zombie/human role and
  that zombies spawn with a knife and cannot pick up weapons or ammo.
- [ ] Check immediate infection and delays of 1 and 60 seconds. Confirm a
  victim joins the zombie side only when the delay expires.
- [ ] Test zombies and humans with Omni-Bots, disconnects, reconnects,
  spectators, limbo, and map restart.
- [ ] Verify the round ends after all connected humans become zombies and does
  not end while a human remains.

## Random events and transitions

- [ ] With events disabled, confirm movement speed and gravity match server
  settings over several minutes.
- [ ] Enable each individual mask bit (`1`, `2`, `4`) and `7`; confirm the
  announcement, effect, configured duration, and restoration afterward.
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
