# Package checksums - PARAZIT-Mod 4.0.0 local integration candidate

Date: 2026-12-25
Source: branch `parazit-3.4.0-development` at local working commit (version metadata 4.0.0; original 3.2.6 Stable UI preserved; includes Discord live-validation fixes and roadmap output/alias fixes)
Output directory: `build/release-4.0.0-rc2`
Platforms packaged: windows-x64, windows-x86

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-4.0.0/parazit-4.0.0.pk3` | 16097400 | `6ed07932eb76305f3d0d51ca532ed31144db2b085ec01c9a4a7c0ce23c8527ac` |
| `parazit-4.0.0.zip` | 22004106 | `56577133c2aaa51600fb13aa3a519648e34a6ae014d4183a38b9a1c9d68ae6af` |
| `qagame_mp_x64.dll` | 4139008 | `7bb41ab3e3c13e36ffd7884d3c1d7660adae588aaf3bafeee47178ff3f0e13b6` |
| `qagame_mp_x86.dll` | 3501056 | `34fce5d6b6883ca606ecd288bb98cd3b5a4f65559bc641a0c84cb9ff2f0f2c06` |
| `cgame_mp_x64.dll` | 1609216 | `462e0d4c844f685df8b91896a39f4142dc5adf558790fb2955ff41e92aa10d3a` |
| `cgame_mp_x86.dll` | 1354240 | `5ee564b5e001f81d1f09ad417713c0cf08b528f6458740f2f06c2f4c1fef4c4c` |
| `ui_mp_x64.dll` | 547328 | `08b6c5bc76bf3a982b12a1fdb2cc944274de92275c6848a09b76a7e850624e2d` |
| `ui_mp_x86.dll` | 451584 | `7d19f17124152c0290fa6cd6fdd817373195a3d44d7e9b218cb14961c6c84e74` |

## Verification

- PK3: 345 files, zip integrity check PASS; 46 original 3.2.6 `ui/` entries match the working tree exactly; UI tests 7/7 PASS; no removed 3.4.0 redesign (`prz340`/`parazit_hub`/theme) entries; no private/runtime data.
- ZIP: 107 entries; 6 platform modules, `server.cfg`, `parazit.cfg`, blank `server-private.cfg` template (10 empty private settings including `g_parazitDiscordWebhook`), 30 loose Antirush map presets, docs references, and 7 companion service files under `parazit/services/`.
- Secret scan: no real Discord webhook URL/token patterns in PK3 or ZIP; server-private template has `set g_parazitDiscordWebhook ""` and no non-blank private values.
- Configuration tests: 453 server CVARs (401 configurable; server.cfg 32, parazit.cfg 424, server-private.cfg 10); 534 client registrations/499 names; 87 PRZAC rules; 1564 history records; `configuration_release_test.py` 5/5 PASS.
- Original 3.2.6 Stable installation, production data and unrelated processes untouched. No push or publication at package time. **4.0.0 is a local integration release candidate, NOT Stable.**
- Earlier 4.0.0 rc1 package (`build/release-4.0.0-rc1`) superseded: PK3 SHA-256 `e402410965d6d1fa13514b5a335da2a928b6c77d0ea2b4680e2fc98314a0c1b0`, ZIP SHA-256 `739d254f2f6263e97cb1254bbe3630486fadef65f75c682f95dd84f3896b40`.
- Separate 3.4.0 production-fix package (`build/release-3.4.0-fix`, branch `parazit-3.4.0-fix`, commit `f705196`, local tag `v3.4.0-rc2`): PK3 SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`, ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`; see the fix branch report `PACKAGE_CHECKSUMS_FIX.md`.
