# Third-Party Notices

This notice records provenance and licensing evidence reviewed for PARAZIT-Mod.
It does not replace third-party license texts or establish rights that are not
documented by the relevant rights holder.

## Stable-release redistribution status

**RELEASE REDISTRIBUTION STATUS: BLOCKED**

No Stable release, tag, or public release package may be published while
third-party asset redistribution rights remain unverified. The current source
tree still contains NoQuarter-derived assets. The release packaging path must
exclude those files or replace them with verified compatible assets before
redistribution. The source-code license does not grant rights to these media.

## NoQuarter assets

| Asset group | Provenance / author | License and redistribution evidence | PARAZIT-Mod decision |
|---|---|---|---|
| Bazooka models, skins, textures and animation configuration | ET:Legacy's asset catalog lists the files as authored by **Meyer**, resource **NQ**, origin **ETL**. The ET:Legacy import commit is `ed6fb5d219c7fbfcc17f00602287791ac565e4eb`. | No asset-specific redistribution license or permission grant to ET:Legacy was found in the catalog, issue #351, or import commit. NoQuarter's own 1.2.7 and 1.2.8 asset readmes say original content is © the NoQuarter mod team and use of files inside NoQuarter PK3s is prohibited without consent. | Do not include in an official release unless rights-holder consent or a license explicitly covering these assets is verified. Preserve current source copies unchanged pending the licensing/package decision. |
| Bazooka and Panzerfaust ammo models, HUD icons and Limbo card imported during 3.0.0 development | Maintainer-provided NoQuarter 1.2.9 client PK3; source and hashes are recorded in `docs/development/3.0.0-upstream-audit.md`. | The package itself did not provide an asset-specific redistribution grant. Maintainer permission to inspect/use a supplied package is not a rights-holder license. | Not cleared for official redistribution. The local importer can make a user-local overlay from the user's own PK3; it does not confer permission. |
| BAR, StG44 and MP34 model, texture, icon, animation and sound files integrated in commit `92066e2a1d70f11531fd0cd87ebec52e675cec9a` | Integration commit identifies these as NoQuarter content. | No separate media license or redistribution grant was found. The NoQuarter PK3 asset notice applies unless a rights holder documents an exception. | Remains part of the release blocker; do not claim these assets have been replaced or cleared. |

### NoQuarter license scope

The public NoQuarter repository includes a Modified Reciprocal Public License
text for software. That software license is not evidence that the separate
PK3 media has been licensed for redistribution. The asset readme is specific:
it identifies NoQuarter's original content as copyrighted and prohibits use
of PK3 files without consent. The 1.2.7 readme directs requests to
`meyerinchains@hotmail.com`; the 1.2.8 readme directs users to request consent
on the NoQuarter forums. No public evidence that ET:Legacy received such
consent was found. This is an evidence finding, not a claim that private
permission never existed.

## ET:Legacy evidence

- Asset catalog: <https://etlegacy-assets.readthedocs.io/en/latest/asset-documentation.html>
- Bazooka catalog entries name Meyer and list NQ as the resource; the Panzerfaust
  section labels several original-game assets as `pak0` and `missing`.
- Import commit: <https://github.com/etlegacy/etlegacy/commit/ed6fb5d219c7fbfcc17f00602287791ac565e4eb>
- Related issue #351 contains no license or permission terms.
- ET:Legacy's source-code GPLv3 and its public request for rights to redistribute
  original game assets do not establish licensing for NoQuarter media.

## Alternatives reviewed

| Project | Evidence reviewed | Asset-specific result |
|---|---|---|
| TheWolfTeam / NoQuarter | <https://github.com/thewolfteam/WET-NoQuarter>; public NoQuarter source and its `assets/readme.txt` | Same NoQuarter provenance; the asset readme prohibits PK3-file use without consent. Not an independently licensed alternative. |
| ET-Revaluation | <https://www.moddb.com/mods/et-revaluation> and <https://www.moddb.com/mods/et-revaluation/images/panzerfaust> | The image describes a darker version of the Panzerfaust already in `pak0.pk3`; no asset license or redistribution permission was located. Not cleared for reuse. |
| Silent Mod (silEnT) | <https://www.wolfenstein4ever.de/index.php/downloads/viewdownload/27-et-mods/2373-silent-mod> | No model-, texture-, or skin-specific redistribution license was located. Not cleared for reuse. |
| N!tmod | <https://sites.google.com/site/peyoteet/enemy-territory-resources/mods/ntmod-2-0-documentation> | No model-, texture-, or skin-specific redistribution license was located. Not cleared for reuse. |
| `thunderpwn/ETL_weapons` | <https://github.com/thunderpwn/ETL_weapons>; repository declares CC0-1.0; commit `9da50eaf828c0978c7105b772be3cee346ec32c6` adds `panzerfaust.ms3d` and diffuse/normal/specular textures. | A possible licensed Panzerfaust source-model alternative, but it is not a ready-to-use MD3 and is not a Bazooka alternative. It has not been converted, imported, or gameplay-validated. The CC0 license is scoped to that repository's published files, not unrelated ET:Legacy/NQ assets. |

## Local NoQuarter asset import

`build-tools/import_nq_assets.py` creates a separate, user-local overlay PK3
from an explicitly supplied NoQuarter client PK3. It copies selected files
byte-for-byte, preserves their original paths for model texture references,
adds aliases used by PARAZIT's existing paths, and does not import or replace
PARAZIT weapon scripts. The output is written outside the checkout and is
git-ignored. It is not used by CI or official release packaging.

This is a convenience for a user who already has the source PK3; it does not
grant rights to extract, use, or redistribute the content. The importer output
must remain local unless the relevant rights holder grants permission.

## Other code and assets

- `LICENSE` contains the Apache License 2.0 notice for the code to which it
  applies. It must not be interpreted as licensing third-party game media.
- Preserve upstream copyright and license notices in source files and
  distributions. See `AUTHORS` and repository history for contributor records.
- Any newly identified third-party asset requires a source, author, exact
  license/permission evidence, and a release decision recorded here before
  inclusion in an official package.
