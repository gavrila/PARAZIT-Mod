# PARAZIT-Mod 4.2.0 — Release Notes (candidate, not yet published)

**Status:** development candidate based on `v4.1.1` (`f1b3e25`). This release is
**not published as Stable** until every mandatory runtime, visual, platform and CI
gate passes for the exact candidate commit. See `TEST_REPORT_4.2.0.md` for the
exact list of executed checks, evidence and remaining gaps.

## Highlights

### PARAZIT Baseball Bat (independent native weapon)

- Independent weapon identity `WP_PARAZIT_BAT = 36`, `WS_PARAZIT_BAT = 31`,
  `MOD_PARAZIT_BAT`; the knife is preserved and never replaced.
- Native Limbo **Weapon Select** primary card for all five classes and both teams
  when enabled (`g_parazitBaseballBat`, `g_parazitBaseballBatClasses`). No
  separate checkbox; pistol, knife and class tools remain in the loadout; the
  card is retained through OK, respawn, class change and team change.
- Approved **BaseballBat-SkeletalRework** media: `bat.md3` world model,
  `bat_view_allies.md3` / `bat_view_axis.md3` first-person models (39 frames,
  60 FPS, dedicated `stance_glove` / `stance_sleeve_allies` /
  `stance_sleeve_axis` materials), original textures, icon and the dedicated
  `parazit_baseball.shader` / `parazit_bat_stance.shader`.
- Dedicated third-person skeletal animation on the stock 53-bone human rig:
  `animations/parazit/bat_stance.mdx` (282 frames, 60 FPS) with
  `parazit_bat_idle`, `parazit_bat_walk`, `parazit_bat_run`,
  `parazit_bat_crouch`, `parazit_bat_attack`, `parazit_bat_throw`; registered
  through the real animgroup parser and dispatched only for `Baseball Bat`
  (torso track + normal legs locomotion). No MP40/Thompson/Panzerfaust/
  grenade/knife stance is reused; `bat.md3` is attached to `tag_weapon` with the
  measured constant local correction from `bat_stance_integration.json`.
- First person timing: raised anticipation, contact at 240 ms, recovery;
  server-authoritative swing damage/whoosh synced to the animation.
- Original sounds: `swing_light.wav`, `swing_heavy.wav`, `hit_player.wav`,
  `hit_wall.wav`, `hit_ground.wav`, `throw.wav`, `pickup.wav`; impact sound and
  blood only on confirmed damage (air hits are silent); kick uses `kick.wav`.
- Throw system: Alternative Attack or configurable bind / `/parazit_bat_throw`,
  configurable range/damage/cooldown/lifetime/charges (`ThrowMax` with unlimited
  `-1`, disabled `0`, limited positive values), gravity arc, spin, player/wall/
  ground collision, Activate or automatic pickup, auto-switch when empty,
  friendly-fire policy, charge HUD with infinity icon and separate throw clip.
- Thrown bats are `ET_GENERAL` objects carrying `WP_PARAZIT_BAT`; they are never
  treated as grenades/missiles by the projectile camera and cannot show
  "GRENADE CAM" or grenade stats.

### Dual Weapons (`g_parazitDualWeapons 0` by default)

- Logical loadout variants: **Dual MP40**, **Dual Thompson**, **Dual Sten**,
  **Dual Kar98 Rifle Grenade**, **Dual Carbine Rifle Grenade** — reusing the
  existing ET wire weapon IDs and `MAX_WEAPONS = 64`; no extra physical slots.
- Server-authoritative, replicated state: active variant, left/right clips,
  shared reserve, reload timers, next hand, input edges and shot sequence.
- Fire modes: alternate (`0`), simultaneous (`1`), independent (`2`); per-hand
  reload and grenade semi-auto limits; stock damage and launcher logic.
- Native Limbo cards next to the normal weapons (original weapons, knife,
  pistol and bat preserved), eligibility by team/class or
  `g_parazitDualAllClasses 1`, plus Weapon Bank/HUD integration.
- Two real stock weapon view models (left/right), third-person attachments,
  per-hand flash/sound/casing/smoke/recoil and deduplicated shot events, and a
  `left | right / reserve` HUD controlled by `cg_parazitDualAmmoHUD`.
- Master switch is OFF by default; existing normal and akimbo weapons are not
  modified.

### Tactical Icons, Shove and Kick (preserved)

- 28 original tactical icons, class/team/wall filtered markers, rate limits,
  stacking and lifecycle resets; Medic/Ammo/Engineer requests are only shown to
  authorized teammates.
- Advanced player shove and kick with cooldowns, team/friendly-fire rules,
  first/third-person boot animation and sound; no impact on normal controls.

### AI 4.2.0 EXTREME and Funny Bot (preserved)

- 8-language catalog: 12,800 replies, 2,000 bot conversations, 1,600 welcome
  templates, five configurable vulgarity levels, full words; optional complete
  profanity mode.
- SQLite AI player memory (verified GUID, no raw IP), smart multilingual
  welcome with ET color-safe names, local GeoIP fallback, real game-event
  memory and combat reactions; CPU/queue/spam protection unchanged.

## New / changed configuration

Server CVARs (see generated `parazit_cfg` / `parazit_cvars_reference.md`):
`g_parazitBaseballBat`, `g_parazitBaseballBatDamage` (45),
`g_parazitBaseballBatHeadshotDamage`, `g_parazitBaseballBatKnockback`,
`g_parazitBaseballBatCooldown`, `g_parazitBaseballBatRange` (15),
`g_parazitBaseballBatFriendlyDamage`, `g_parazitBaseballBatBlood` (1),
`g_parazitBaseballBatClasses` (31), `g_parazitBaseballBatThrow*` (
  `Throw`, `ThrowRange` 15, `ThrowDamage` 60, `ThrowCooldown` 2000,
  `ThrowFriendlyFire` 0, `ThrowPickup` 1, `ThrowLifetime` 30, `ThrowMax` 3),
`g_parazitDualWeapons` (0), `g_parazitDualWeaponTypes` (31),
`g_parazitDualAllClasses` (0), `g_parazitDualFireMode` (0),
`g_parazitDualClassMask` (31), `g_parazitDualTeamMode` (0),
`g_parazitDualAmmo` (100), `g_parazitDualDamage` (100),
`g_parazitDualRecoil` (100), `g_parazitDualReload` (100),
`g_parazitDualFriendlyFire` (1), `g_parazitDualPickup` (1),
`g_parazitDualDrop` (1), plus the existing Tactical Icon / Push / Kick / AI 4.2.0 CVARs.

Client CVARs: `cg_parazitTacticalIcons`, `cg_parazitTacticalIconSize`,
`cg_parazitMeleeChoice`, `cg_parazitDualHands`, `cg_parazitDualAmmoHUD`.

Commands / binds: `/parazit_bat 1|0`, `/parazit_bat_throw`,
`/parazit_playershove`, `/parazit_playerkick`, `/parazit_melee`,
`/parazit_lang`, `/parazit_aiwelcome`, `/parazit_aimemory`.
Optional bind entries are available in PARAZIT Options → Key Bindings and
`parazit-bind.cfg`; no default key is replaced.

## Upgrade / compatibility notes

- The bat uses its own dedicated animation group entry; the stock `pak0.pk3` is
  never modified. Server and client must use the matching 4.2.0 PK3 and game /
  cgame / UI DLLs.
- Dual Weapons is off by default; enable it with `g_parazitDualWeapons 1`.
- Production server `parazit.ro:27960`, `etserver.service`, `parazit-ai.service`
  and Debian production configuration were not modified during development.
