# Licensing, credits and corresponding source

PARAZIT-Mod is an independent Enemy Territory modification, with its own
`fs_game parazit`, `PARAZIT-Mod` identity, version and www.parazit.ro URL.
The ET: Legacy engine can be used to play it; it does not represent an official
ET: Legacy build. We thank the original Xmod/Parazit, ET: Legacy, id Software,
ETPub and other contributors.

## Distribution terms

The repository root LICENSE contains the standard GPLv3 text; LICENSES/README.md explains its scope, and the historical License.rtf is not the current combined-code license. 

- Combined game code: GPLv3, with applicable Wolf ET additional terms.
  Full text: [ET-COPYING.txt](https://github.com/gavrila/PARAZIT-Mod/blob/main/LICENSES/ET-COPYING.txt), retrieved from
  [upstream](https://github.com/etlegacy/etlegacy/blob/master/COPYING.txt)
  (blob ee2f635aaadd7e8f7ecaff6d4b613d7396aa0263).
- [Historical Apache 2.0 notice](https://github.com/gavrila/PARAZIT-Mod/blob/main/LICENSES/APACHE-2.0-HISTORICAL.txt)
  retains the prior grants and authors' copyright. Existing grants are not
  withdrawn. See [Apache GPL compatibility](https://apache.org/licenses/GPL-compatibility.html).
- Independent art and dependencies keep their respective licenses; do not
  apply reserved-media restrictions to required Corresponding Source.
- Source: https://github.com/gavrila/PARAZIT-Mod — the file SOURCE-CODE.txt
  in binary packages identifies the build checkout and source URL.
  Official CI additionally produces an exact Git source ZIP including build
  and packaging scripts. Release checksums include it.
  Local dirty-worktree packages are development-only, not exact release evidence.

## Source provenance audit

The following findings apply to the current 4.2.1 development revision,
not historical binary releases.

| Source area | Evidence | Status |
| --- | --- | --- |
| GeoIP | `g_geoip.cpp/.h` explicitly cite ET: Legacy; `GeoIP_seek_record` shares implementation; upstream credits mcwf/ETPub | Notices added; original import revision unresolved |
| Lua | `g_lua.cpp/.h` reference ET: Legacy; upstream credits ETPub, NQ, ETPro inspiration, quad and pheno | Notices added; original import revision unresolved |
| UI and renderer | `ui_atoms.cpp`, `ui_shared.cpp`, `cg_draw.cpp`, `cg_drawtools.cpp`, `cg_info.cpp`, `cg_view.cpp`, `cg_main.cpp`, `cg_local.h`, `cg_limbopanel.cpp`, `przac_opengl.cpp` cite upstream approaches or compatibility | Exact copied versus independent expressions require historical diff |
| Other inherited game code | Original ET/Xmod/Parazit lineage; historical files may lack original headers | Full historical provenance audit pending |
| Libraries and media | Independent licenses and prior asset audit | Verify license notices and distribution provenance per dependency |

### Xmod lineage evidence

The Xmod repository at revision
[dc1f6cb19c9f798fb98375864d75e56d3f371622](https://github.com/jay1110/xmod/tree/dc1f6cb19c9f798fb98375864d75e56d3f371622)
explicitly credits ET: Legacy in its
[GeoIP implementation](https://github.com/jay1110/xmod/blob/dc1f6cb19c9f798fb98375864d75e56d3f371622/src/game/g_geoip.cpp)
and [Lua implementation](https://github.com/jay1110/xmod/blob/dc1f6cb19c9f798fb98375864d75e56d3f371622/src/game/g_lua.cpp).
This is evidence of upstream lineage, not proof of the exact PARAZIT import revision.
Preserve existing notices and continue tracing the original imports.

The inherited animation parser (`src/bgame/bg_animation.cpp`) matches original
Wolf ET parser routines and file identification in
[id Software's `src/game/bg_animation.c`](https://github.com/id-Software/Enemy-Territory/blob/master/src/game/bg_animation.c)
(blob `1831cd293a6c93d6e80f7abc47fa0ba4ac0a64ba`). Its full original source
notice has been restored; the precise intermediate import history remains open.

The following inherited files retain matching original ET routine names or
file-identifying comments. Their original full Wolf ET notices are restored
without removing existing notices or changing game logic:

| PARAZIT file | Original id Software source (blob SHA) |
| --- | --- |
| `src/game/g_main.cpp` | [g_main.c](https://github.com/id-Software/Enemy-Territory/blob/master/src/game/g_main.c) — `f672790f8335ab6a6b57a503a9f66dcbf7c4656c` |
| `src/game/g_client.cpp` | [g_client.c](https://github.com/id-Software/Enemy-Territory/blob/master/src/game/g_client.c) — `2bfb5bf25851e3037dd920790463567b1268708d` |
| `src/game/g_utils.cpp` | [g_utils.c](https://github.com/id-Software/Enemy-Territory/blob/master/src/game/g_utils.c) — `a81d627e72a3c8c870dd20330b39dda0f0be8410` |
| `src/bgame/q_shared.h` | [q_shared.h](https://github.com/id-Software/Enemy-Territory/blob/master/src/game/q_shared.h) — `6e6e5d5296d82c2cd83a093b8eba5b3348106fc0` |
| `src/cgame/cg_draw.cpp` | [cg_draw.c](https://github.com/id-Software/Enemy-Territory/blob/master/src/cgame/cg_draw.c) — `60e7d90535c4e033cac7b2b49d37fecf127b3020` |
| `src/ui/ui_atoms.cpp` | [ui_atoms.c](https://github.com/id-Software/Enemy-Territory/blob/master/src/ui/ui_atoms.c) — `2235352dd65932a7274d489463570d8a41a0bb76` |

This restores the original notices for identifiable inherited material;
it does not establish the full intermediate Xmod/ET: Legacy import history.

### Dependency review

- Lua 5.4.7: bundled `src/lua/lua.h` carries its copyright and license; distributed as LUA-COPYRIGHT.h.
- JsonCpp 1.9.5: bundled `src/jsoncpp/LICENSE` accompanies the distribution.
- SQLite 3.47.2: bundled `src/sqlite3/sqlite3.h` disclaims copyright; the notice is also included in packages as SQLITE-PUBLIC-DOMAIN.txt.
- Omni-Bot: the repository includes 17 interface files under `src/omnibot`, not the external bot DLL/runtime. The upstream [loader](https://github.com/jswigart/omni-bot/blob/c2f664a9b03202e78c5260ac0924b467dff558d3/Omnibot/Common/BotLoadLibrary.cpp) contains related KeyVals code. The upstream [License.txt](https://github.com/jswigart/omni-bot/blob/c2f664a9b03202e78c5260ac0924b467dff558d3/Omnibot/License.txt) (blob `4b5ea88f7a5e3d391f2a7f5ff774d0f5893a2222`) contains only the heading `File: Omni-bot Licence`, not a substantive license grant. Independent verification re-confirmed the heading-only content and located a documented permission statement: Omni-Bot issue [#33](https://github.com/jswigart/omni-bot/issues/33) (open since 2025-07-06), where collaborator `plastovicka` (`author_association` `COLLABORATOR`) wrote on 2025-07-09: *"You can distribute binaries or make release packages for any OS. If you modify the source code, then you must make a pull request to this repository."* That is a collaborator comment granting binary/package redistribution, not a formal license, and it attaches a source-modification pull-request condition. ET:Legacy separately ships an ET Omni-Bot interface (`src/game/g_etbot_interface.h`, `src/game/etbot/g_etbot_interface.cpp`) under GPLv3 with the Wolf ET additional terms, and bundles the same `vendor/Omnibot/Common/` framework headers present here under `src/omnibot/common/`. The exact PARAZIT import revision relative to that lineage remains unresolved. Release provenance therefore remains `REVIEW REQUIRED`, not `CLEARED`; a maintainer decision plus a license/PR-condition resolution are required before clearing. The external Omni-Bot runtime stays separately installed. Follow-up blob comparison (2027-01-01) against ET:Legacy master `3df26b95a65e7c3e59c346a68a56b8f6ea59a65a` (`vendor/Omnibot/Common/`, 12 files): no local file under `src/omnibot/common/` is blob-identical to the ET:Legacy copy (SequenceMatcher line ratios 0.37-0.83; every local file is shorter), so GPLv3 coverage cannot be claimed for these exact files through the ET:Legacy vendor copy. This does not change the REVIEW REQUIRED gate.

RELEASE SOURCE PROVENANCE STATUS: REVIEW REQUIRED

This is not a declaration that all historical files, rights or binary packages
have been independently verified. Do not mark the release audit cleared until
the corresponding source, applicable upstream notices and independent
dependencies have been reviewed at the exact candidate. Existing public
historical releases need a separate remediation review; no tags were changed.
The live server's advertised identity has not been tested here.

### 4.2.1 distribution and dependency audit snapshot (2027-01-01)

- The mechanical gate (`python build-tools/check_license_compliance.py`) passes
  on the current clean 4.2.1 development checkout. The `--release` preflight
  intentionally remains blocked because source provenance is `REVIEW REQUIRED`
  for the exact Omni-Bot interface imports described above; no false clearance
  is recorded.
- Binary packages contain the complete GPLv3 and Wolf ET texts, the historical
  Apache 2.0 notice, `AUTHORS`, `THIRD_PARTY_NOTICES.md`, `ASSET_LICENSE.txt`,
  dependency notices (`JSONCPP-LICENSE.txt`, `SQLITE-PUBLIC-DOMAIN.txt`,
  `LUA-COPYRIGHT.h`) and `SOURCE-CODE.txt`. The client PK3 also embeds the
  license/notice set under `docs/`.
- The exact-commit GitHub Actions release job builds the corresponding source
  archive from a clean checkout using `git archive`, verifies archive CRCs and
  streaming checksums, and ties every platform module to the 4.2.1 version.
  Local packages are marked as development packages and are not exact release
  evidence until rebuilt from the committed candidate.
- Reviewed dependencies remain independently licensed and are not relicensed:
  Lua 5.4.7 (MIT, notice in `src/lua/lua.h`), JsonCpp 1.9.5 (MIT, included
  license), SQLite 3.47.2 (public domain notice), and the ET: Legacy GPLv3 +
  Wolf ET combined-code terms. The external Omni-Bot 0.93 runtime is supplied
  separately by the operator and is not bundled in PARAZIT packages; the 17
  interface files under `src/omnibot` remain covered by the unresolved
  provenance review above.
- Optional `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` remain
  separate operator-supplied media dependencies. The optional 116-preview
  levelshot PK3 is distributed separately from the executable client PK3 and
  retains its own asset manifest, notices and license terms.
- Stable publication remains withheld: unresolved Omni-Bot source provenance
  and the absence of explicit maintainer approval for 4.2.1 Stable are release
  gates, not documentation items.

Upstream policy: [Modding, Naming & Licensing Policy](https://github.com/etlegacy/etlegacy/wiki/Modding,-Naming-&-Licensing-Policy)
and [AI Agent Rules Constraints](https://github.com/etlegacy/etlegacy/wiki/AI-Agent-Rules-Constraints).
