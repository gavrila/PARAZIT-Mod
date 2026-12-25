# Package checksums — PARAZIT-Mod 4.0.0 local integration candidate

Date: 2026-12-24
Source: branch `parazit-3.4.0-development` at local working commit (version metadata 4.0.0; original 3.2.6 Stable UI preserved)
Output directory: `build/release-4.0.0-rc1`
Platforms packaged: windows-x64, windows-x86

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-4.0.0/parazit-4.0.0.pk3` | 16097403 | `e402410965d6d1fa13514b5a335da2a928b6c77d0ea2b4680e2fc98314a0c1b0` |
| `parazit-4.0.0.zip` | 22000069 | `739d254f2f6263e97cb1254bbe3630486fadef65f75c682f95dd84f3896b40` |
| `qagame_mp_x64.dll` | 4136448 | `55dcb3a6b12b859f3444003b696cdddb4499d29f24b3293e2b16a1926a0dbb3c` |
| `qagame_mp_x86.dll` | 3499520 | `2552ee451c406615e68997939aff5f574f16a55e27d54882f5042e331f212b7b` |
| `cgame_mp_x64.dll` | 1609216 | `39d9aef5e5e3c8194d302c10d98d33e340f4ed7e1ecbb1dae1b35c9a9f90cf4d` |
| `cgame_mp_x86.dll` | 1354240 | `fff456d7a61831fa61e20c453c1942c5024c22d905c6021dce2809354a3dde5f` |
| `ui_mp_x64.dll` | 547328 | `47aaa76b439d2387260369e7ae603138a6484ebfd8cff6f6c682e48a142c266e` |
| `ui_mp_x86.dll` | 451584 | `d521291e91ca4353b23582366d00cc6dde06c1dbdd4aee04c4f57cf8c2273283` |

## Verification

- PK3: 345 files, zip integrity check PASS; 46 original 3.2.6 `ui/` entries match working tree exactly; no removed 3.4.0 redesign (`prz340`/`parazit_hub`/theme) entries; no private/runtime data.
- ZIP: 6 platform modules, `server.cfg`, `parazit.cfg`, blank `server-private.cfg` template (10 empty private settings including `g_parazitDiscordWebhook`), 30 loose Antirush map presets, docs references, and 7 companion service files under `parazit/services/`.
- Original 3.2.6 Stable installation, production data and unrelated processes untouched. No push or publication. **4.0.0 is a local integration release candidate, NOT Stable.**
- Separate 3.4.0 production-fix package (`build/release-3.4.0-fix`, branch `parazit-3.4.0-fix`, commit `f705196`, local tag `v3.4.0-rc2`): PK3 SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`, ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`; see the fix branch report `PACKAGE_CHECKSUMS_FIX.md`.
