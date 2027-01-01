# Optional PARAZIT level previews

112 original JPEG payloads imported unchanged from the maintainer-supplied
OpenCode-generated archive `z.prz.levelshots.4x-min.pk3`. The four additional
512×512 images, `decoder_beta4.jpg`, `mitchelldown.jpg`, `facility31_b1.jpg` and `praetoria_m2.jpg`, are original
AI-generated thematic illustrations, not screenshots or reproductions of
the corresponding maps. No map files or external texture files were imported.

Themes referenced from public map descriptions:
- Decoder: https://etclan.de/map.php?m=decoder_beta4
- Mitchell Down: https://www.gamefront.com/games/wolfenstein-enemy-territory/file/mitchell-down-et

Facility31 and Praetoria Mission Two use fictional WWII scenes based on
the maintainer-supplied arena descriptions. All 116 arena names are covered.

The source archive SHA-256 before adding the two missing previews was
`f39eec0a04224a4f574b0c7df240f16aa7b88eb499931b695f6878a8a416e849`.
The accompanying SHA256SUMS.txt pins the JPEG payloads, not ZIP metadata.
Existing third-party rights are preserved. No new exclusivity or reserved
material designation is asserted.

Build with `python3 build-tools/package_levelshots.py`. The release packager
includes the resulting separate PK3 in Full.zip and Levelshots.zip; the core
client module PK3 and command-map resources do not contain the new artwork.
The new package is `z.prz.levelshots.4x-briefing.pk3`. JPEG names are
lowercased under `gfx/parazit/levelshots/`, a separate renderer namespace
that avoids stock levelshot TGA/shader collisions. The JPEG bytes remain
unchanged. Install the new package in the mod's `parazit` directory on the
server and clients; remove only old copies of the optional preview package
from that test installation (not stock or custom map PK3 files). Older
clients do not understand the new path and must use the updated modules.

The levelshots are illustrative previews only; map geometry and objectives
are not altered.
