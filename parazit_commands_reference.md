# PARAZIT 4.2.0 command reference

Public Funny Commands, assistant routes, administrative and client entry points.
Commands are public; server/admin commands remain permission-checked.

## PARAZIT AI and Funny Commands

| Command | Description |
| --- | --- |
| `beer` | Funny command !beer: Announce beer time. Command requires commands.db. |
| `afk` | Funny command !afk: Puts yourself in spectator with AFK message. Command requires commands.db. |
| `brb` | Funny command !brb: Puts yourself in spectator with BRB message. Command requires commands.db. |
| `coffee` | Funny command !coffee: Request coffee break. Command requires commands.db. |
| `ss` | Funny command !ss: Takes screenshot from selected player (!ss name or !ss id). Command requires commands.db. |
| `maxbots` | Funny command !maxbots: Sets the maximum number of bots on the server. Command requires commands.db. |
| `minbots` | Funny command !minbots: Sets the minimum number of bots on the server. Command requires commands.db. |
| `addbot` | Funny command !addbot: Adds a bot (!addbot team skill name). Command requires commands.db. |

## Assistant and client console commands

| Command | Purpose |
| --- | --- |
| `!ai [en/ro/hu/pl/de/fr/it/es] <question>` | Private assistant question; automatic language detection; deterministic facts first, optional local model selection. |
| `!aihelp`, `!ask` | Private help route. |
| `!aicvar <name>` | Show a public client/server CVAR; private values and unknown names are refused. |
| `!aibind <key>`, `!aiconfig <setting>` | Show bind/configuration guidance. |
| `!aimap [map]`, `!aiobjective`, `!aifunny <command>` | Map guidance, live objective status, Funny command help. |
| `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout` | 4.1.1 instant localized commands: joke, player roast, player statistics, rank info, tactical advice, funny match story, bot personality, match analysis, PARAZIT AI info. |
| `messagemodeai` | Client private assistant input. |
| `parazit_aiask <question>` | Server-side private assistant client command (never public chat). |
| `parazit_aiHud` | Read-only serverinfo string: `enabled duration fade start scaleMilli`. |
| `!help`, `!admintest`, `!status`, `!listplayers`, `!time`, `!uptime` | Standard PARAZIT/ET administrative and status commands (permission checked). |
| `!mastery [weapon]`, `!weaponmastery [weapon]` | 4.2.0 private weapon mastery stats (server-authoritative, authenticated, persistent DB). |
| `!classmastery` | 4.2.0 private per-class mastery stats for all five classes. |
| `!prestige` | 4.2.0 private Prestige 2.0 status and cosmetic badge text (claim still uses existing parazit_profile_prestige). |
| `!titles [set <key>|clear]` | 4.2.0 earned-only cosmetic titles; protected staff/system names refused. |
| `!daily`, `!dailyreward` | 4.2.0 UTC daily cosmetic reward claim with active-play requirement, streak and 7-day cycle. |
| `!timeline`, `!matchtimeline` | 4.2.0 private recent bounded chronological match timeline. |
| `!report`, `!matchreport` | 4.2.0 personal match report (live summary or last stored report). |
| `!scoreboard [standard|combat|accuracy|teamwork|progression]` | 4.2.0 server-side advanced sorted scoreboard pages (g_parazitAdvancedScoreboard). |
| `!medic` | 4.2.0 request nearby same-team medics with severity/distance notification (5s cooldown, g_parazitAdvancedMedic). |
| `!hudedit`, `!hud`; `!crosshair` | 4.2.0 private client editor guidance (client commands parazit_hudedit / parazit_crosshairedit open the interactive editors; no aim assistance). |
| `parazit_hudedit` | Open/close the interactive drag-and-drop HUD editor in cgame (8 configurable HUD elements, 5% grid snapping, Tab/R/ESC, mouse and arrow keys). |
| `parazit_crosshairedit` | Open/close the interactive Advanced Crosshair Editor (style, 11-color palette, 4 sliders, outline/dot/pulse toggles, live preview, reset/close). |
| `scoreboardPage` | Cycle the graphical Advanced Scoreboard page: Standard, Combat, Accuracy, Teamwork, Progression. |
| `parazit_potg_skip`, `parazit_killcam_skip` | Skip the active Play of the Game cinematic replay or Kill Cam 3.0 presentation. |
| `parazit_killcam_view` | Toggle or print the local Kill Cam perspective setting (`cg_parazitKillCamPerspective`: 0 attacker, 1 victim). |
| `!specauto`, `!cinematic` | Spectator-private resume of Cinematic Spectator auto-follow after a manual follow change (g_parazitCinematicSpectator; spectators only). |
