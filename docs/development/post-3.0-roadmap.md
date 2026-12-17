# Post-3.0 development roadmap

Baseline: published v3.0.0, commit b13c699f826f36b7cf3e81c0ea1998db7d6093c0. PR #20 merged; [release workflow](https://github.com/gavrila/PARAZIT-Mod/actions/runs/49917109858) succeeded. Release API confirms non-draft, non-prerelease and 21 assets including SHA256SUMS.txt. Independent archive checksum recalculation not performed. Historical release documentation remains unchanged. Gameplay/visual tests and test expansion waived for 3.0.0, not passed.

Historical backlog labels are not new release numbers. No new Stable publication without authorization. Keep features optional/default off, preserve protocol, stats, database and configurations. Audit before implementation; compile and validate before pushing code. Record exact files, CVARs, commits and results per item. No live server restart. No restricted media or public IP/GUID/secrets. Preserve stock Panzerfaust and PANZER CAM; retired arsenal and seven permanent removals stay excluded.

## Work register

All pending rows require duplicate audit; no implementation or test success claimed here.

| ID | Requirement | Status |
|---|---|---|
| 2.5.3 | Two-client connection announcements | Runtime blocked pending real authorized two-client session |
| 2.6.0–2.6.9 | Equipment, combat systems, approved arsenal audit, release validation | Pending audit |
| 2.7.0–2.7.9 | Web API, administration, player data, theme, packaging | Pending audit; authentication, authorization, minimization, rate limits |
| 136 | Suppression Effect | Pending audit |
| 137 | Shell Shock | Pending audit |
| 138 | Destructible Helmets | Pending audit |
| 139 | Bleeding System | Pending audit |
| 142 | Weapon Melee | Pending audit |
| 147 | Advanced Health Indicator | Pending audit |
| 151 | Construction Progress HUD | Pending audit |
| 155 | Artillery Warning HUD | Pending audit |
| 158 | Sniper Breath Control | Pending audit |
| 160 | Disguise Indicator | Pending audit |
| 165 | Cinematic Death Camera | Pending audit |
| 168 | Spectator MultiView | Pending audit |
| 169 | Best Kill of the Match | Pending audit |
| 173 | Advanced Damage Indicator | Pending audit |
| 174 | Advanced Hitmarker | Pending audit |
| 175 | Animated Kill Feed | Pending audit |
| 176 | Objective Progress HUD | Pending audit |
| 204 | Welcome Menu | Pending audit |
| 205 | Player Report System | Pending audit |
| 209 | Suspicious Gameplay Statistics | Pending audit |
| 210 | Anti-Cheat Evidence Dashboard | Pending audit |
| 223 | Dynamic Rain Effects | Pending audit |
| 224 | Improved Muzzle Flash | Pending audit |
| 225 | Bullet Impact Effects | Pending audit |
| 226 | Improved Smoke Grenades | Pending audit |
| 227 | Weapon Sound Overhaul | Pending audit |
| 228 | Indoor and Outdoor Sound Effects | Pending audit |
| 230 | Custom PARAZIT Announcer | Pending audit |
| 231 | Animated PARAZIT Logo | Pending audit |
| 232 | Dynamic Main Menu Background | Pending audit |
| Combat 2 | Advanced Body Injuries (leg mobility and arm accuracy) | Pending audit |
| Combat 3 | Explosion Mobility Penalty | Pending audit |
| Combat 1 | Advanced Bleeding | Merge with 139 |
| Combat 6 | Advanced Weapon Recoil | Pending audit |
| Combat 9 | Advanced Shell Shock | Merge with 137 |
| Combat 18 | Advanced Wound Effects | Pending audit |
| Combat 19 | Dynamic Death Animations | Pending audit |
| Old 2.6.0 arsenal | Nine weapon models, textures, HUD, meshes, animations, sounds, identities, stats, ammo, pickups, Limbo, packaging | SUSPENDED; no retired weapons or assets |

Proposed CVARs (audit before registration): g_parazitInjuries=0, g_parazitLegInjury=0, g_parazitArmInjury=0, g_parazitBleeding=0, g_parazitBleedDamage=2, g_parazitBleedInterval=3000, g_parazitExplosionSlowdown=0, g_parazitShellShock=0, g_parazitAdvancedRecoil=0, g_parazitRecoilScale=1.0, g_parazitWoundEffects=0, g_parazitDeathAnimations=0.

Anti-cheat indicators are evidence, not verdicts or automatic bans. Restrict evidence dashboard to administrators. Cinematic Death Camera is not Bangalore/Landmine Camera. Use original/licensed media only.

## Checkpoint
2026-12-17 UTC: roadmap initialization, documentation only; no code changes, no new compilation claimed. Next: inventory existing combat/HUD/CVAR and web implementations against the register, then implement the first non-duplicated feature with build evidence.
