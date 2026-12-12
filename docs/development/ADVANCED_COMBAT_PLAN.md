# Advanced Combat plan

Target milestone is PARAZIT-Mod 2.8.0. Preserve the approved 2.6.x and 2.7.x order before assigning implementation to a release. The released reference is v2.5.3 at 0c146a19530d664a49357969ccdc7c15656f2368.

The supplied specification ends midway through Feature 136, Suppression Effect. Obtain the rest of the feature list and the approved 2.6.x and 2.7.x roadmap before defining behavior, configuration, defaults, or release allocation.

## Integration inventory

- Existing client near-miss handling is in `src/cgame/cg_weapons.cpp`. It includes a rate-limited Bullet Whizz sound cue and the archived `cg_parazitBulletWhizz` setting. Evaluate this event path before adding any suppression hook or sound.
- Existing hit-model near-miss logic is in `src/game/AbstractHitModel.cpp`. Review its purpose and eligibility rules before using it as a gameplay signal.
- Existing support markers and camera are in `src/cgame/cg_servercmds.cpp` and `src/cgame/cg_draw.cpp`. Rocket behavior already has `g_missileSpeed` and `g_rockets`.
- Use the existing native module build and release workflows. Preserve legacy clients, identity and persistent data, PRZAC, Omni-Bot, administration, and Campaign configuration. Keep production outside development and release validation.
