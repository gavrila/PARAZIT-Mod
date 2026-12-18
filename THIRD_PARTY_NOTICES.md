# Third-Party Notices

This notice records the provenance and license of media in the 3.0.0 candidate
package. It does not replace the complete license texts included with the
release or grant rights to any game data that is not shipped here.

## Stable-release redistribution status

**RELEASE REDISTRIBUTION STATUS: CLEARED FOR IDENTIFIED NOQUARTER MEDIA REPLACEMENTS**

This scoped current-tree finding is not a claim of rights over every historical
Git object or over game data supplied by the user. Final multiplatform package
verification remains a separate release gate.

The current `pak/` tree no longer contains the identified NoQuarter assets.
Official package generation rejects known restricted NoQuarter hashes and
legacy-only NoQuarter paths. This finding covers the current media tree only;
it does not remove NoQuarter blobs from prior public Git history. Final
publication still requires successful current-head CI and exact-package
verification.

## PARAZIT-Mod original media

Remaining original generated assets (charge variants, spherical Bomb models, textures and HUD icon, explosion tail, shell-shock audio and announcer cue) are
licensed under CC BY 4.0; see `ASSET_LICENSE.txt`. The withdrawn arsenal
replacement models and media are no longer distributed. Standard Panzerfaust
assets come from the user's lawful ET installation.

## Supplied Game Plus e107 theme

The source archive supplied by the maintainer is preserved under
`web/e107_themes/gameplus/`. Its `theme.xml` identifies it as “BS Game Plus”
by Gavrila, dated 2017-04-14, compatible with e107 2.0. The PHP source retains
the e107 copyright and GPL notice where present; the theme archive's images,
fonts and other presentation files are not relicensed by this repository.
Review the upstream distribution terms before a public web deployment.

## Historical CC0 Panzerfaust source

The former replacement used independently licensed CC0 1.0 material by Are
Kristiansen from ETL_weapons (commit
`9da50eaf828c0978c7105b772be3cee346ec32c6`). That source and its converted
derivatives have been removed from the current package and source tree;
credit is retained here for historical provenance.

## NoQuarter assets: replacements and historical access

ET:Legacy's asset catalog credits Meyer for NoQuarter Bazooka assets and lists
NoQuarter as their source. NoQuarter's 1.2.7 and 1.2.8 asset readmes state that
original PK3 content is copyrighted by the NoQuarter mod team and use of files
inside those PK3s is prohibited without consent. No asset-specific
redistribution permission to ET:Legacy or PARAZIT-Mod was found. The
NoQuarter source-code license does not establish a media license.

The candidate release omits the former Bazooka, BAR, StG44, MP34 and
Panzerfaust replacement assets, PPSh media and the NoQuarter Limbo card.
Identified NoQuarter hashes and retired paths remain rejected by package
verification. Optional local importing and weapon generators were removed.

**Historical Git note:** prior public commits
`06a3fd6`, `277583d`, `49f9736`, `090e14e` and `92066e2` contain the earlier
NoQuarter assets. Git history was not rewritten. Those old blobs remain
reachable in public history, but are absent from the current source tree and
tagged source archive. Further remediation would require either verifiable
rights-holder permission covering those historical copies or explicit
maintainer authorization to rewrite/purge public history. No history rewrite
was performed.

## Code and configuration provenance

- `LICENSE` applies to source code to which its Apache 2.0 notice applies; it
  does not license third-party game media.
- `src/game/g_weaponscripts.cpp` and `pak/weapons/README.txt` retain an
  attribution that PARAZIT's weapon-script format/system was based on
  NoQuarter. The withdrawn weapon definitions and their generator were removed. This configuration/code provenance is separate from
  media licensing.
- Generic client `.weap` files are configuration, not game media. `binocs`,
  `knife` and `poison` are byte-identical to the files in the initial PARAZIT
  source commit `1252bf1`; `landmine` has later project history. The current
  versions reference stock Enemy Territory asset paths and do not package
  those base-game files. Same-named NoQuarter comparisons were not byte-exact;
  textual similarity alone does not establish either independent authorship
  or derivation. Their deeper configuration lineage is recorded as unresolved
  in the upstream audit rather than presented as proven. Do not treat this as
  a license for base-game assets referenced from the user's ET installation.
- Preserve upstream copyright and license notices in source files and
  distributions. `AUTHORS` and repository history record the project credits.

## Other candidates reviewed

- ET-Revaluation's Panzerfaust description refers to a darker version of the
  original `pak0.pk3` asset; no separate redistribution license was located.
- Silent Mod and N!tmod documentation/download references did not provide
  model-, texture- or skin-specific redistribution licenses.
- TheWolfTeam's NoQuarter repository uses the same restricted NQ asset source.

See `docs/development/3.0.0-upstream-audit.md` for the detailed source records.
