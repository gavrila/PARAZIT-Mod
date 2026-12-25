# Package checksums — PARAZIT-Mod 4.0.0 local integration candidate

Date: 2026-12-24
Source: branch `parazit-3.4.0-development` at local working commit (version metadata 4.0.0; original 3.2.6 Stable UI preserved)
Output directory: `build/release-4.0.0-rc1`
Platforms packaged: windows-x64, windows-x86

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-4.0.0/parazit-4.0.0.pk3` | 16097403 | `8f93d488c127455a8d5dc099398799aa3fb212ec761ff0986dfa57bd73314651` |
| `parazit-4.0.0.zip` | 21984475 | `a62f8ba96f9636f3c82e08efe61aafcb797dc20962d67b07d6fdf892498e56dc` |
| `qagame_mp_x64.dll` | 4123136 | `9886a8b8e0646a41ce17e0b5458e8e363305202e48f2c6e18bf67f050dbae412` |
| `qagame_mp_x86.dll` | 3486208 | `11d6a13803adb38522502d37c0bc0f2c769c19e0493e5458756747e307ca5d4f` |
| `cgame_mp_x64.dll` | 1609216 | `36edd67fc90e02ffa26568f4a9ab98a47a13f18cb599d1ab4bc0cf811ff73321` |
| `cgame_mp_x86.dll` | 1354240 | `30e80f23b8798a52b933bae552dcacebdb9f44213f7dd0e03e2c0dfc4d7456d9` |
| `ui_mp_x64.dll` | 547328 | `2e2c599713fd1a5fe97cd517ab028643be9f56bdf4d91925e35d268ca60048e0` |
| `ui_mp_x86.dll` | 451584 | `80ddd7988a050e487f7e6a90c43cb8f481e86c79330b29c65b9c4d1f98e0b77e` |

## Verification

- PK3: 345 files, zip integrity check PASS; 46 original 3.2.6 `ui/` entries match working tree exactly; no removed 3.4.0 redesign (`prz340`/`parazit_hub`/theme) entries; no private/runtime data.
- ZIP: 6 platform modules, `server.cfg`, `parazit.cfg`, blank `server-private.cfg` template (10 empty private settings including `g_parazitDiscordWebhook`), 30 loose Antirush map presets, docs references, and 7 companion service files under `parazit/services/`.
- Original 3.2.6 Stable installation, production data and unrelated processes untouched. No push or publication. **4.0.0 is a local integration release candidate, NOT Stable.**
