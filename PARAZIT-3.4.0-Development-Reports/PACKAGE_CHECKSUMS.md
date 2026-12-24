# Package checksums - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Source: `parazit-3.4.0-development` at `6f96b9e` plus runtime-validation and 3.2.6 UI-restoration commits (package built from final source)
Output directory: `build/release-3.4.0-final`

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16095743 | `1a70fb59647776b08b814fa270a4ed22e51124b5f4824a0a0fec63dac1084bbd` |
| `parazit-3.4.0.zip` | 21850737 | `f5586ab4bd0fc8158c6862d8aa0b57d507447014fd444fffbd90b08e30014fbd` |

## Module SHA-256

- `qagame_mp_x86.dll`: `fbafefe923f2146f41c6ba2aaf0809dfbc55858002a9727556e2dd3eebbf3a20`
- `cgame_mp_x86.dll`: `b8c96d4c62a9105a5ee2f8453bc5976267cf61d8c20364974d5148f92dcbcefd`
- `ui_mp_x86.dll`: `1be04f0a015b251eb646876054d042e04d6ba1548a7a9a8f9e0c23843df7853c`
- `qagame_mp_x64.dll`: `6e7ba183183762e7e7dfaf8844bbe7243b4d0f5becc42f98019d15aefd512c2e`
- `cgame_mp_x64.dll`: `3f901fc4cd4c8a3b8bd4ce7b0625e12339a893591925df1ab3649ebd9ca6eefa`
- `ui_mp_x64.dll`: `6b2da8a00fcb7591f25f8176929867476eed5196c5ea91927376ea2259f65269`

## PK3 verification

- Zip integrity (`testzip()`): `None`
- Files: 345
- Version marker `parazit-3.4.0.dat`: True
- Theme assets (`prz340`) present: False
- Player profile menu present: True
- Forbidden/private entries: []
- No outdated 3.2.6 binaries, production databases, credentials, logs, screenshots, temporary runtime files or unrelated untracked files were added.

## Scope

- Local Windows x86/x64 package build; not published, tagged or pushed.
- Linux/macOS/Android/WASM modules were not built locally (missing toolchains); see `PLATFORM_BUILD_MATRIX.md`.
- Omni-Bot runtime files are staged/validated separately in the isolated test directory from the installed ET:Legacy Omni-Bot 0.93 distribution; they are not merged into the PARAZIT PK3 (players install Omni-Bot separately as before).
