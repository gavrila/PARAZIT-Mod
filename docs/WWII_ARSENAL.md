# WWII launcher loadouts

PARAZIT-Mod 2.6.0 adds two Soldier launchers.

| Team | Class | Weapon | Variant ID |
| --- | --- | --- | --- |
| Allies | Soldier | M1 Bazooka | 2 |
| Axis | Soldier | Panzerschreck | 8 |

The current build exposes these options on a cheat-enabled isolated server
to clients that set the userinfo capability with `setu cg_parazitRifleTest 1`
before connecting. The capability name is retained for compatibility.
Select the launcher in Limbo and spawn as a Soldier.

The launchers share the Panzer missile-camera preference. Their projectiles
have their own models and kill attribution. Use `/arsenalstats` to see the
current match counters for each variant.
