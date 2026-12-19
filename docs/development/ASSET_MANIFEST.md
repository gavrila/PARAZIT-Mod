# Asset manifest

The 3.0.0 candidate no longer ships the withdrawn custom arsenal (M1 Bazooka,
Panzerschreck, BAR, StG44, MP34, PPSh or custom Panzerfaust replacements).
Stock Panzerfaust assets are resolved from the user's lawful Enemy Territory
installation; its missile camera remains supported. No base-game asset files
are added by this change.

Remaining reproducible combat media:
- `models/parazit/charges/{canvas,waxed}.*`: original brown and red-brown bundle models and textures.
- `models/parazit/charges/bomb_{world,held,pickup}.md3`, `bomb_metal.tga`, `icons/parazit_bomb.tga`: original weathered-metal spherical Bomb artwork; procedural, no imported reference images.
- `sound/parazit/explosion_tail.wav`: original generated explosion audio.
- `sound/parazit/shellshock_ring.wav`: original generated shell-shock ringing audio.
- `sound/parazit/announcer_ready.wav`: original generated PARAZIT round-ready cue.
- `scripts/parazit_charges.shader`: charge rendering configuration.

The original generated media listed above retains its existing CC BY 4.0
license (see `ASSET_LICENSE.txt`). No listed item is reclassified as restricted.
Future Reserved Material must have its exact path, verified rights holder,
provenance, license and written authorization recorded here before inclusion.
Do not classify third-party or already open-licensed material as Reserved
Material, or claim exclusive rights merely because a file was regenerated.
The original code license remains separate. See `THIRD_PARTY_NOTICES.md` for
historic NoQuarter and independently licensed media provenance. Known restricted
asset hashes and retired media paths remain blocked by package verification.
Run `python build-tools/check_generated_combat_media.py` to verify the retained
generated assets.
