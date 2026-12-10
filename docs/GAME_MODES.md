# PARAZIT Game Modes

PARAZIT-Mod keeps Objective gameplay as the default. Alternative modes are
opt-in and use native game code; they do not require Lua scripts. Configure the
mode before starting a map because `g_parazitGameMode` is latched.

## Mode selection

| Setting | Default | Values |
| --- | --- | --- |
| `g_parazitGameMode` | `0` | `0` Objective rules, `1` Gun Game, `2` Zombie Mode. Latched; restart the server to apply reliably. |
| `g_parazitGunGameKillsPerLevel` | `1` | `1`–`10` eligible kills to advance each weapon stage. |
| `g_parazitZombieRespawnDelay` | `0` | `0`–`60` seconds before an infected player changes to the zombie team. |
| `g_parazitRandomEvents` | `0` | `0` disables timed events; `1` enables them. |
| `g_parazitRandomEventInterval` | `180` | `60`–`3600` seconds between events; out-of-range values are clamped. |
| `g_parazitRandomEventDuration` | `30` | `5`–`300` seconds; out-of-range values are clamped. |
| `g_parazitRandomEventTypes` | `1023` | Bitmask `0`–`1023`: `1` low gravity, `2` speed madness, `4` combined movement, `8` knife party, `16` sniper war, `32` panzer madness, `64` unlimited ammo, `128` headshot only, `256` random weapon, `512` double XP. Set any combination; `0` selects no event. |

The generated `parazit.cfg` includes every setting with its default. Objective
gameplay remains unchanged when `g_parazitGameMode` and random events are `0`.

## Last Man Standing

Last Man Standing uses the engine's established `g_gametype 5` rules. Its
round and match limits remain controlled by `g_lms_roundlimit`,
`g_lms_matchlimit`, and the other standard LMS cvars. Use maps with compatible
LMS scripts and spawns; the mod does not replace map-specific objective data.

## Gun Game

Set `g_parazitGameMode 1` and restart the map. Players begin with a knife and
advance after the configured number of enemy kills. The ten stages are knife,
team sidearm, team submachine gun, Sten, M97 shotgun, PPSH, Garand, FG42,
Panzerfaust, and a final knife. A final-stage knife kill wins the match and
queues the normal intermission. Death resets the player's current stage and
partial stage kills. Weapon and ammo pickups are disabled while the mode is
active. Bots use the same weapon progression.

## Zombie Mode

Set `g_parazitGameMode 2` and restart the map. Once at least two players are in
the live teams, the server selects one connected human as the first zombie,
moves the remaining participants to the human team, and announces the role.
Zombie players receive a knife-only loadout. Their team is enforced by native
team selection logic. When a zombie kills a human, the victim becomes a zombie
after the configured delay and joins the zombie team. The round ends when no
connected humans remain. Bots can join either side and can infect players.

For Zombie Mode with Omni-Bot 0.92, set `BalanceTeams = 0` in the active
Omni-Bot configuration. Zombie Mode assigns teams by infection status. With
Omni-Bot balancing enabled, the bot manager can repeatedly request moves
that the game rejects to preserve those roles. Restore the original bot
setting when returning to a mode that uses normal team balancing.

Choose a map whose teams, spawns, and round flow suit this team-based mode.
Objective-specific construction and map scripts remain present, but are not
converted into zombie objectives.

## Random events

Random events are independent of mode selection and remain disabled by
default. Set `g_parazitRandomEvents 1` to enable the event types allowed by
`g_parazitRandomEventTypes`. Low gravity and speed events restore the configured
`g_gravity` and `g_speed` values at the end. Weapon-rule events temporarily
override only their named gameplay cvars and restore their previous values.
Random Weapon chooses from each player's available class-primary weapons at
spawn and prevents switching to a different weapon during the event. Double XP
doubles in-match skill-point awards for the event duration. Pausing, disabling
events, changing modes, or shutting down restores active event settings.

## Example

```cfg
set g_parazitGameMode "1"
set g_parazitGunGameKillsPerLevel "2"
set g_parazitRandomEvents "1"
set g_parazitRandomEventInterval "180"
set g_parazitRandomEventDuration "30"
set g_parazitRandomEventTypes "1023"
```

Restart the server after changing the game mode. The other settings are read
at runtime. Match server and client module versions when hosting PARAZIT-Mod.
