# PARAZIT Map Voting 2.3.6 — implementation plan

Status: design only; no runtime changes yet. Base: 3d27f563659eb775dbe8ead3597c1bee383b2a35.

## Compatibility
Use existing GT_WOLF objective mode only for the first iteration. Do not introduce gametype 6, alter shared enums, network protocol, menus, XP/session storage or Omni-Bot interfaces. ET: Legacy's map voting is a reference for behavior, not copied source: https://etlegacy.readthedocs.io/en/latest/cvars.html and https://github.com/etlegacy/etlegacy/wiki/Dynamic-map-vote-list. Verify licensing before any direct reuse.

## Proposed settings (not implemented)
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
