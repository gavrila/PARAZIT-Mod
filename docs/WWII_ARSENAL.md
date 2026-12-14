# WWII launcher loadouts

Soldier launcher availability depends on the team.

| Team | Class | Weapon | Variant ID |
| --- | --- | --- | --- |
| Allies | Soldier | M1 Bazooka | 2 |
| Axis | Soldier | Panzerfaust | Stock weapon |

Set `g_parazitLaunchers 1` in the server configuration before loading a
map. The default is `0`. Current native clients advertise launcher support
using the existing `cg_parazitRifleTest` compatibility key. On supported
clients, select the launcher in Limbo and spawn as a Soldier.

The M1 Bazooka uses the Panzer missile-camera preference and has its own
projectile model and kill attribution. Variant ID 8 remains reserved for
compatibility with historical Panzerschreck statistics. Use `/arsenalstats` to see the
current match counters for each variant.
