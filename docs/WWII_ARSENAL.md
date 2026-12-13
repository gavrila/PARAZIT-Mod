# WWII launcher loadouts

PARAZIT-Mod 2.6.0 adds two Soldier launchers.

| Team | Class | Weapon | Variant ID |
| --- | --- | --- | --- |
| Allies | Soldier | M1 Bazooka | 2 |
| Axis | Soldier | Panzerschreck | 8 |

Set `g_parazitLaunchers 1` in the server configuration before loading a
map. The default is `0`. Current native clients advertise launcher support
using the existing `cg_parazitRifleTest` compatibility key. On supported
clients, select the launcher in Limbo and spawn as a Soldier.

The launchers share the Panzer missile-camera preference. Their projectiles
have their own models and kill attribution. Use `/arsenalstats` to see the
current match counters for each variant.
