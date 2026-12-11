# PARAZIT Game Modes

PARAZIT-Mod keeps Objective gameplay as the default. Last Man Standing and optional random events use native game code.

## Random event settings

| Setting | Default | Values |
| --- | --- | --- |
| `g_parazitRandomEvents` | `0` | `0` disables timed events; `1` enables them. |
| `g_parazitRandomEventInterval` | `180` | `60`–`3600` seconds between events; out-of-range values are clamped. |
| `g_parazitRandomEventDuration` | `30` | `5`–`300` seconds; out-of-range values are clamped. |
| `g_parazitRandomEventTypes` | `1023` | Bitmask `0`–`1023`: `1` low gravity, `2` speed madness, `4` combined movement, `8` knife party, `16` sniper war, `32` panzer madness, `64` unlimited ammo, `128` headshot only, `256` random weapon, `512` double XP. Set any combination; `0` selects no event. |

The generated `parazit.cfg` includes every random event setting with its default.

## Last Man Standing

Last Man Standing uses the engine's established `g_gametype 5` rules. Its
round and match limits remain controlled by `g_lms_roundlimit`,
`g_lms_matchlimit`, and the other standard LMS cvars. Use maps with compatible
LMS scripts and spawns; the mod does not replace map-specific objective data.

## Random events

Random events remain disabled by default. Set `g_parazitRandomEvents 1` to enable the event types allowed by
`g_parazitRandomEventTypes`. Low gravity and speed events restore the configured
`g_gravity` and `g_speed` values at the end. Weapon-rule events temporarily
override only their named gameplay cvars and restore their previous values.
Random Weapon chooses from each player's available class-primary weapons at
spawn and prevents switching to a different weapon during the event. Double XP
doubles in-match skill-point awards for the event duration. Pausing, disabling
events, changing modes, or shutting down restores active event settings.

## Example

```cfg
set g_parazitRandomEvents "1"
set g_parazitRandomEventInterval "180"
set g_parazitRandomEventDuration "30"
set g_parazitRandomEventTypes "1023"
```

The random event settings are read at runtime. Match server and client module versions when hosting PARAZIT-Mod.
