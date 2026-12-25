# Package checksums - PARAZIT-Mod 4.0.0

Date: 2026-12-25
Source tree: branch `parazit-3.4.0-development` at local `42a9360` (code modules from CI-validated `452f40b`; only documentation, tests and packaging scripts changed after `452f40b`)
Output directory: `build/release-4.0.0-final/release`
Platforms packaged: all 12 matrix targets (Windows x86/x64, Linux x86/x64/ARM64, Alpine musl x64, macOS universal, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly wasm32)

> **Status:** staging packages prepared for the 4.0.0 release candidate; **NOT Stable**. CI at published head `452f40b` passed 25/25 checks. This local Windows staging build includes updated visual documentation (`EXTENDED_VALIDATION.md`, Sphinx HTML with `images/4.0.0/*`) and the `stage_server_files.py`/`package_ci.py` docs-packaging changes. The official Linux CI build on the final release commit will regenerate these archives and `SHA256SUMS.txt` byte-identically on LF checkouts.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-4.0.0.pk3` | 27361857 | `cb5932645877023e0ee52afc91e5e1a1999df553407d7026676eef6a11cbb87e` |
| `PARAZIT-Mod-4.0.0-Full.zip` | 96520476 | `d5564d2d95f2df98aa750d289a6c1ab09f13e2aa84803819f07be3756ad0cbbe` |
| `PARAZIT-Mod-4.0.0-Windows.zip` | 5680968 | `3063b1893967600ac6389cf4b3b5d12f7cdd5bf7375aaef8792e7ccdd79cea8e` |
| `PARAZIT-Mod-4.0.0-windows-x64.zip` | 3064050 | `3aec2d92e31d2921aec66353b4cdf39f2d22b6d9caf10163d9eef647beb7ee40` |
| `PARAZIT-Mod-4.0.0-windows-x86.zip` | 2616796 | `7b60f9b53ca3726c2fb9c09d5e56c1a072b7046204041a943322326793b27f10` |
| `PARAZIT-Mod-4.0.0-Linux.tar.gz` | 13256542 | `54653a30f70f8bf50b755f9e5deda64ef675564273e911d8ad9e68ba766db76e` |
| `PARAZIT-Mod-4.0.0-linux-x64.zip` | 3301111 | `58fa711699ef7c32f1f7d86261ff1ba0dff5042ab82c863850a5f42ff08c1b4d` |
| `PARAZIT-Mod-4.0.0-linux-x86.zip` | 3308608 | `a733a109845fee6671e6edda33fc2155e94178e2c8e9f0809db21135446e671c` |
| `PARAZIT-Mod-4.0.0-linux-arm64.zip` | 3274856 | `50073a9b416540b847d7b3cf7970a29b54e219aaa38f55fe35a4a78c27b71ea5` |
| `PARAZIT-Mod-4.0.0-linux-musl-x64.zip` | 3410727 | `3f0c54bffeb07723ee4b9197191668eecf2fd404c4833784eab2922984d1851b` |
| `PARAZIT-Mod-4.0.0-macOS.zip` | 5126662 | `4165d0420ffba234f58676f697af49a541c8c6f06d44c99fd923ccfd9b606af1` |
| `PARAZIT-Mod-4.0.0-Android.zip` | 15680726 | `25139a290a3682b329978416993230968fa32c5f692fd8706aa504ff78d615f9` |
| `PARAZIT-Mod-4.0.0-android-arm64-v8a.zip` | 4171123 | `7bc0a1ffb8cd4d77aa5d2ddb58b674d8b837fb66dbba1d59fa411a37965e0b59` |
| `PARAZIT-Mod-4.0.0-android-armeabi-v7a.zip` | 3134327 | `6aa9ffd54acb118e51239f04a847a5de3c972c73f58e1fbb1e4601b0f5ecbce8` |
| `PARAZIT-Mod-4.0.0-android-x86.zip` | 4189584 | `41985067cbf8e97d21c5a0bbcd8d4ba70f65d48e8476cae584adf0bafc6a78fa` |
| `PARAZIT-Mod-4.0.0-android-x86_64.zip` | 4185368 | `af6f56da79b9fce6823e45a157d34c2dc3d1b4bdd5045a1ac96ca9732255e35a` |
| `PARAZIT-Mod-4.0.0-WebAssembly.zip` | 1602630 | `fb3e508e00d4c8b6df16e811cd0bd62d3d6c76709dceb55f1f45008dd70a32ec` |
| `PARAZIT-Mod-4.0.0-wasm32.zip` | 1602588 | `a82f08c9e81f872563cb3adf0e33b062edd75879d62fa3619ff384d6bb42414e` |
| `PARAZIT-Mod-4.0.0-Server-Configs.zip` | 3060794 | `ef1186aa34a825c89e391bdfb0cafc64bd9dcf86be9c09ec4b69771214c7268f` |
| `PARAZIT-Mod-4.0.0-Documentation.zip` | 16283002 | `1ec854b6a3237d6bc930ea20bd5d714f60bb9b2e15d60a3b861469cbe2fef84c` |
| `SHA256SUMS.txt` | 1976 | `2b4418956840f1e7f13f97e1041232727cc24d8661bdebeff522e0e544ae17d6` |

## Verification

- `SHA256SUMS.txt`: all 20 release archive/PK3 hashes match their files (`sha256sum --check` equivalent verified).
- All 18 ZIP archives pass `zipfile.testzip()`; `PARAZIT-Mod-4.0.0-Linux.tar.gz` integrity verified by `package_ci.py`.
- `parazit-4.0.0.pk3`: 363 entries, 22 client modules (11 platforms × cgame/ui), 0 server modules embedded; 46/46 `ui/*` files match the original 3.2.6 tree after LF/CRLF normalization; 0 retired/forbidden/NoQuarter paths; no private/runtime files; generated combat media verification passed against the LF-normalized Linux artifact and local tree content.
- `Full.zip`: 179 entries across windows/linux/macos/android/wasm + `parazit/` server files and docs; includes `parazit/docs/VISUAL_OVERVIEW_4_0_0.md` and `parazit/docs/images/4.0.0/*`; blank `server-private.cfg` (`set g_parazitDiscordWebhook ""`).
- `Server-Configs.zip`: 131 entries; includes stage server configs, PRZAC rules, Antirush presets, visual docs and `docs/images/4.0.0/*`.
- `Documentation.zip`: 1,510 files from Sphinx `-n -W` 0-warning HTML build; includes `VISUAL_OVERVIEW_4_0_0.html`, `RELEASE_NOTES_4_0_0.html`, `images/4.0.0/benchmarks/*.svg`, screenshots and `parazit-logo.png`.
- Secret scan: no real Discord webhook tokens, GitHub tokens, private LAN IPs or private credential values in archives/docs (the only numeric match was the public Windows SDK build string `10.0.19041` in historical build docs).
- Earlier local 4.0.0 rc2 package (`build/release-4.0.0-rc2`, windows only) is superseded; CI artifact `build/ci-452f40b-release` verified separately (20 files SHA256SUMS match, 18 ZIP `testzip` OK, PK3 363 entries, 46 UI normalized match).
- Original 3.2.6 Stable installation, production data and unrelated processes were untouched. No Stable tag/release was created; 4.0.0 remains **NOT Stable** pending the external/manual residual gates in `KNOWN_ISSUES.md` and `EXTENDED_VALIDATION.md`.
- Separate 3.4.0 production-fix package (`build/release-3.4.0-fix`, branch `parazit-3.4.0-fix`, commit `f705196`, local tag `v3.4.0-rc2`): PK3 SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`, ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`.
