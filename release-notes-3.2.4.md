PARAZIT-Mod 3.2.4 Stable ships the HD Engineer update. Install the matching game, client and UI modules together with `parazit-3.2.4.pk3`. Back up your private settings and SQLite database. Move older mod packages and the local `zz_parazit_bomb_hd.pk3` override outside the active mod folder.

### Engineer update

- Both teams use the new procedural Bomb model and weathered PARAZIT crest in held, thrown and pickup views. The Bomb uses the existing Engineer level 5 rule and the 512 bit of `g_weapons`. Damage and timing are unchanged.
- Engineer sandbags feature staggered rows, uneven folds, heavy seams and muddy burlap. Enable `g_parazitSandbags 1` and use `/sandbags` on clear level ground. Collision bounds are unchanged.
- Includes 3.2.3 changes to spectator paging, name colors and corpse animation, plus optional MultiView, Last Stand, Tactical Ping, helmet physics and tracer visuals.

[Activation guide in Romanian](https://github.com/gavrila/PARAZIT-Mod/blob/v3.2.4/docs/ACTIVATION_3.2.4.md) · [Change history](https://github.com/gavrila/PARAZIT-Mod/blob/v3.2.4/CHANGELOG.md)

### Downloads and verification

Use **PARAZIT-Mod-3.2.4-Full.zip** for the complete package. Check downloads against **SHA256SUMS.txt**. The server config bundle contains defaults. Merge settings into an existing deployment to preserve local policy.

[Multiplatform build and documentation](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50843698858) · [Native Linux checks](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50843698677) · [Regression tests](https://github.com/gavrila/PARAZIT-Mod/actions/runs/50843698772)

The exported models were reviewed in Blender. In-game placement, two-client visibility and the previously reported production crashes have not been independently retested in this release.
