# Package checksums - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Source: `parazit-3.4.0-development` at local commit `7a35a41` (package built from final source; original 3.2.6 Stable menus restored)
Output directory: `build/release-3.4.0-final`

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16096492 | `b825936730d829523b1c97c0ef1b6e4bac6d2bb3d1ad7ac427e4ff26bfa95402` |
| `parazit-3.4.0.zip` | 21852147 | `120a44ba2411850cd05b327863102c27c05d84752d3714973cf5b2630cc2dabb` |

## Module SHA-256

- `qagame_mp_x86.dll`: `fbafefe923f2146f41c6ba2aaf0809dfbc55858002a9727556e2dd3eebbf3a20`
- `cgame_mp_x86.dll`: `4a228de430b75a881501428d98e123eb82bbda9e74d85a5b285988fe03881ef2`
- `ui_mp_x86.dll`: `1be04f0a015b251eb646876054d042e04d6ba1548a7a9a8f9e0c23843df7853c`
- `qagame_mp_x64.dll`: `6e7ba183183762e7e7dfaf8844bbe7243b4d0f5becc42f98019d15aefd512c2e`
- `cgame_mp_x64.dll`: `d57633150f3b73de825fb653a050137d14b26e18d3e998f289abac836e328034`
- `ui_mp_x64.dll`: `6b2da8a00fcb7591f25f8176929867476eed5196c5ea91927376ea2259f65269`

## PK3 verification

- Zip integrity (`testzip()`): `None`
- Files: 345
- Version marker `parazit-3.4.0.dat`: True
- Original 3.2.6 Stable UI files verified against tag `v3.2.6`: **PASS** (46 files; 46 `ui/` entries in PK3)
- Removed 3.4.0 redesign theme/hub/HUD-editor/profile-preset entries present: []
- Forbidden/private entries: []
- No outdated 3.2.6 binaries, production databases, credentials, logs, screenshots, temporary runtime files or unrelated untracked files were added.

## Scope

- Local Windows x86/x64 package build; not published, pushed or released. Local annotated release-candidate tag only.
- Linux/macOS/Android/WASM modules were not built locally (missing toolchains); see `PLATFORM_BUILD_MATRIX.md`.
- Omni-Bot runtime files are staged/validated separately in isolated test directories from the installed ET:Legacy Omni-Bot 0.93 distribution; they are not merged into the PARAZIT PK3 (players install Omni-Bot separately as before).
