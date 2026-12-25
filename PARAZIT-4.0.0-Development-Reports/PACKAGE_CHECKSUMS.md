# Package checksums - PARAZIT-Mod 4.0.0 local integration candidate

Date: 2026-12-25
Source: branch `parazit-3.4.0-development` at local working commit (version metadata 4.0.0; original 3.2.6 Stable UI preserved; includes Discord live-validation fixes and roadmap output/alias fixes)
Output directory: `build/release-4.0.0-rc2`
Platforms packaged: windows-x64, windows-x86

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-4.0.0/parazit-4.0.0.pk3` | 16097402 | `a5140b34321e5761225de0510f8ab303d50f6c228510ae6e613692e0c58b867a` |
| `parazit-4.0.0.zip` | 22004185 | `09d311fb4b6b0ef2a1aa7a182e6ddc98a195c548d532781f58e97e9cc8c29596` |
| `qagame_mp_x64.dll` | 4139008 | `9e95e8c9340dd203aa1756470a0188c52e3b5d3d83647deee0be454286a79eb8` |
| `qagame_mp_x86.dll` | 3501056 | `5706577e46833b5cf08f262c570ce95524a2a40c04fda9ef49ca155e521eb691` |
| `cgame_mp_x64.dll` | 1609216 | `efbe3f98e8e6a6b7b4448bb83cd9612582cba8f8e5f0707db785d6c31480a9b7` |
| `cgame_mp_x86.dll` | 1354240 | `e8df7c0f19d2330810b6046a0f5e2fa30b4b32fa4fb7daab9504c231d6cc2609` |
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
