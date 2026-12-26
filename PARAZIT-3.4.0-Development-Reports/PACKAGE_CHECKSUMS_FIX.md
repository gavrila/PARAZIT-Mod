# Package checksums — PARAZIT-Mod 3.4.0 production-fix package

Date: 2026-12-25
Branch: `parazit-3.4.0-fix` (local only; based on `v3.4.0-rc1`; original 3.2.6 Stable UI/assets preserved)
Fixes included: shared commands.db shortcut expansion, LAST STAND newline, !help redesign
Output directory: `build/release-3.4.0-fix`
Platforms packaged: windows-x64, windows-x86

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0/parazit-3.4.0.pk3` | 16096892 | `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3` |
| `parazit-3.4.0.zip` | 21869621 | `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f` |
| `qagame_mp_x64.dll` | 4027392 | `9acb6becac66ed1397c6d44338e69996af5e5bc4f831ec26ef7233a2fec7b747` |
| `qagame_mp_x86.dll` | 3403264 | `aa67a7fbb4fea14b5a5ff8e3c2caa00c36e25edfd80033b4857818d732f15136` |
| `cgame_mp_x64.dll` | 1607680 | `7e73486435d332fd829a00340ef609de54b9745ea169d1ff4b88054781e55968` |
| `cgame_mp_x86.dll` | 1352192 | `a4fe07b3fb0397b72edac23be6e97380a8c0c149130363698c7f7d9a6a3b78f7` |
| `ui_mp_x64.dll` | 547328 | `d46bc497d867b44bedf68c258c1aa7a8f1b25cfc8ff8ee397d9510e8b29584ba` |
| `ui_mp_x86.dll` | 451584 | `1ddd07c33f3beff6fb6cce7d8486bd691aa0ce6323f66208fdc9e2fe0e47074e` |

## Verification

- Built from 3.4.0 source branch (`project/info.db` 3.4.0; modules report 3.4.0).
- PK3: 345 files, 46 original 3.2.6 `ui/` entries match source working tree exactly; no removed 3.4.0 redesign entries; no private/runtime data.
- ZIP: 6 platform modules, server.cfg, parazit.cfg, blank server-private.cfg template, 30 loose Antirush presets.
- Windows x64/x86 Release builds PASS; CTest 22/22 both (includes new `parazit_help_rules` and `parazit_custom_command_rules`); Python discovery 54 tests / 53 pass / 1 known Windows `crash_supervisor_test` error (`systemd-analyze` missing); `parazit_production_fixes_test.py`, `configuration_release_test.py` and `ui_redesign_test.py` PASS.
- Runtime validation: `SHORTCUT_VALIDATION.md` and `HELP_REDESIGN_VALIDATION.md` (isolated ET:Legacy 2.86.2 dedicated server + real ET:Legacy client + Omni-Bot 0.93; 229 custom commands; alive/dead; screenshots in `build/runtime-mandatory-340-fix/evidence/`).
- Production server and 3.2.6 Stable were not modified; package not pushed or published.
