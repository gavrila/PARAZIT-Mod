# PARAZIT Map Voting 2.3.6

## Status

Map Voting V1–V6 is merged into main (018f632). Multi-Platform #41 passed all 27 jobs on retry; Quick Linux and Mixed #37 passed. Documentation #9 passed on the feature branch. The maintainer confirmed V6 server testing. GitHub release publication is pending.

## Implemented features

- Objective-mode, opt-in map voting with administrator allowlist, exclusions, BSP validation and duplicate/current-map filtering.
- Recent-map history across map changes, minimum map age and oldest-map tie breaking.
- Human Axis/Allies ballots, replaceable votes, rate limiting, and original rotation fallback.
- Graphical intermission menu with map previews, mouse and 1–9 keyboard voting, countdown and live counts.
- V4: green winner highlight, vote percentages, voter total, frozen final counts, voting lock and configurable result display.
- V5: optional randomized candidate sampling across the full eligible allowlist, without duplicates.
- V6: optional disk-backed recent-map history (up to 13 distinct maps), restored after restart; incomplete writes are ignored.
- Generated configuration includes result time, random selection and persistent history; voting remains opt-in.
- Maintainer branding updated to `{PRZ}Gavrila`; upstream copyright and credits retained.

## Server configuration

```cfg
set g_parazitMapVote "0"
set g_parazitMapVoteTime "25"
set g_parazitMapVoteMaxMaps "6"
set g_parazitMapVoteMinAge "3"
set g_parazitMapVoteMaps ""
set g_parazitMapVoteExclude ""
set g_parazitMapVoteResultTime "4"
set g_parazitMapVoteRandom "1"
set g_parazitMapVotePersistHistory "1"
```

Enable with 1 and populate the allowlist with installed objective maps separated by spaces. Voting duration is clamped to 10–60 seconds; candidate count to 2–9; minimum age to 0–12. Result display defaults to 4 seconds and is capped at 15 seconds. Both result time and random selection are included in generated configuration templates. Set g_parazitMapVoteRandom to 1 to sample eligible maps across the allowlist, or 0 to preserve the first eligible maps in allowlist order. Existing configs without this setting retain ordered selection. History is held in g_parazitMapVoteHistory across map changes. With g_parazitMapVotePersistHistory 1, the server also writes parazit-mapvote-history.txt in the writable mod homepath and restores it when the runtime cvar is empty. Existing configs without this setting retain memory-only history. The file stores up to 13 distinct recent maps; invalid map tokens are filtered by the existing history parser. Writes are not atomic; incomplete files are ignored on load. Use separate writable homepaths for independent servers. To reset history, stop the server, remove the file and clear any configured history cvar. No votes or fewer than two eligible maps use the original rotation. Ties favor the least recently played map, then candidate order. Use matching server and client builds because V4 changes the voting message format.

## Player instructions

At intermission, click a map, press 1–9, or enter /mapvote NUMBER. The final result is displayed before the next map when a winner exists. Bots and spectators cannot vote.

## Original design and acceptance checklist

The following is retained as historical design context; implementation status is given above.

## Compatibility
Use existing GT_WOLF objective mode only for the first iteration. Do not introduce gametype 6, alter shared enums, network protocol, menus, XP/session storage or Omni-Bot interfaces. ET: Legacy's map voting is a reference for behavior, not copied source: https://etlegacy.readthedocs.io/en/latest/cvars.html and https://github.com/etlegacy/etlegacy/wiki/Dynamic-map-vote-list. Verify licensing before any direct reuse.

## Original proposed settings (historical; now implemented)
- g_parazitMapVote 0 (opt-in)
- g_parazitMapVoteTime 25 (seconds, clamp 10–60)
- g_parazitMapVoteMaxMaps 6 (clamp 2–9)
- g_parazitMapVoteMinAge 3
- g_parazitMapVoteMaps "" (explicit whitespace-separated administrator allowlist)
- g_parazitMapVoteExclude "" (explicit exclusions)

## Integration
- src/game/g_main.cpp: initialize voting at BeginIntermission after state transition. Use a separate real start/deadline because level.intermissiontime is backdated by g_intermissionTime. In CheckIntermissionExit preserve existing end-of-match statistics actions, then hold normal ready-based exit only during active vote; define admin allready behavior explicitly. In ExitLevel select validated winning map only in objective mode, preserve common session write and client reconnect cleanup. No vote or insufficient candidates: retain vstr nextmap. Preserve rotation configuration and test nextmap semantics after direct map command.
- src/game/g_cmds.cpp: handle dedicated mapvote command after authentication and connection checks; avoid changing existing vote command. Verify Lua hook ordering and command ownership. Use existing print/cp messages for first prototype; no client binaries or UI changes needed for voting transport.
- Validate allowlist entries using strict ASCII map-name grammar and virtual filesystem existence checks for maps/<name>.bsp. Never interpolate unchecked player input into console commands. Exclude current map, deduplicate case-insensitively, enforce bounded candidate count. Check objective compatibility using arena metadata where available; admin allowlist remains required.
- One ballot per connected human Axis/Allies player, replaceable before deadline. Clear ballot on disconnect or team change, prevent slot reuse inheriting votes. Exclude bots and spectators. Rate limit requests. Tie: least recently played, then stable candidate order. Keep history bounded and server-owned; persistence is a later step.
- No vote: original rotation. If history leaves fewer than two candidates, fall back to original rotation. Do not silently relax exclusions.
- Version bump and packaging only after runtime prototype passes tests. GUI with thumbnails is a later independent change.

## Acceptance tests
Disabled behavior unchanged; objective-only guard; empty/invalid/duplicate allowlist; missing BSP; current map exclusion; malicious command characters; no players; bots only; spectator voting; vote replacement; disconnect and slot reuse; team switch; ties; timeout with all players ready; admin allready; no votes; map restart; map rotation continuity; XP save and Omni-Bot; existing Lua scripts; Windows/Linux/macOS/Android/WASM builds; actual dedicated server and client smoke tests. Keep main untouched until review.
