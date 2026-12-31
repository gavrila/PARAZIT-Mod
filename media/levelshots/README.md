# Optional PARAZIT level previews

112 original JPEG payloads imported unchanged from the maintainer-supplied
OpenCode-generated archive `z.prz.levelshots.4x-min.pk3`. The two additional
512×512 images, `decoder_beta4.jpg` and `mitchelldown.jpg`, are original
AI-generated thematic illustrations, not screenshots or reproductions of
the corresponding maps. No map files or external texture files were imported.

Themes referenced from public map descriptions:
- Decoder: https://etclan.de/map.php?m=decoder_beta4
- Mitchell Down: https://www.gamefront.com/games/wolfenstein-enemy-territory/file/mitchell-down-et

The source archive SHA-256 before adding the two missing previews was
`f39eec0a04224a4f574b0c7df240f16aa7b88eb499931b695f6878a8a416e849`.
The accompanying SHA256SUMS.txt pins the JPEG payloads, not ZIP metadata.
Existing third-party rights are preserved. No new exclusivity or reserved
material designation is asserted.

Build with `python3 build-tools/package_levelshots.py`. The release packager
includes the resulting separate PK3 in Full.zip and Levelshots.zip; the core
client module PK3 and command-map resources do not contain the new artwork.
Install just one copy under the mod's parazit directory. Do not retain both
the older 112-image PK3 and the replacement 114-image PK3.

The levelshots are illustrative previews only; map geometry and objectives
are not altered.
