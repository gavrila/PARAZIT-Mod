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
| `parazit_lang <auto/en/ro/hu/pl/de/fr/it/es>` | Personal AI and welcome language preference, stored by verified GUID. |
| `parazit_aiwelcome [0/1]`, `vulgar <0/1>`, `memory <0/1>` | Personal AI welcome opt-out and privacy controls. |
| `parazit_aimemory status`, `parazit_aimemory clear` | Inspect or delete your verified persistent AI player memory. |
| `parazit_playershove`, `parazit_playerkick` | Optional key-bind actions; never assigned by default. |
| `parazit_melee <0|1>` | Client Limbo/melee preference toggle: 1 baseball bat, 0 knife; also sent on Limbo setup. |
| `parazit_aiHud` | Read-only serverinfo string: `enabled duration fade start scaleMilli`. |
| `!help`, `!admintest`, `!status`, `!listplayers`, `!time`, `!uptime` | Standard PARAZIT/ET administrative and status commands (permission checked). |
