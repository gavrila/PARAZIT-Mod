# Package checksums - PARAZIT-Mod 4.0.0

Date: 2026-12-25
Source tree: branch `parazit-3.4.0-development` at CI-validated commit `42a9360` (PR #29 25/25 checks PASS; modules and all-platform package from GitHub Actions run `51852511772`; Sphinx HTML documentation from run `51852511604` packaged as `Documentation.zip` exactly as the release workflow does)
Output directory: `build/release-4.0.0-final/release`
Platforms packaged: Windows x86/x64, Linux x86/x64/ARM64, Alpine musl x64, macOS universal, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly wasm32 (12 platform targets)

> **Status:** all-platform staging packages prepared and verified; **NOT Stable**. CI at published head `42a9360` passed 25/25 checks including the new Sphinx image-copy hook and `stage_server_files.py`/`package_ci.py` docs-packaging changes. A final Stable release requires a new exact-commit build after changing `project/info.db` to `releaseChannel = stable` and the CHANGELOG Stable heading, plus resolution/acceptance of the residual external gates in `KNOWN_ISSUES.md`.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-4.0.0.pk3` | 27361108 | `0add1d029ef39b9f871ede2d90a5829938ea8f9485f862baf86ea59a96d70f8a` |
| `PARAZIT-Mod-4.0.0-Full.zip` | 96518288 | `22ac2055717b6bf03d4c356c33fd4fc2f2486e86fd4b336bd2fe7f445b292318` |
| `PARAZIT-Mod-4.0.0-Windows.zip` | 5680971 | `21552add5b3d6adb4f633eb93a77a8d0bdff543fa4668563df399a13f1fac498` |
| `PARAZIT-Mod-4.0.0-windows-x64.zip` | 3064049 | `479085d42c612aaf10a1fd8ee3478e2cf4decc00502f36d95c80698d023eb26d` |
| `PARAZIT-Mod-4.0.0-windows-x86.zip` | 2616800 | `a660d4806bcf84450043165abf45f4c97abf15d7e035c75b513833974767c818` |
| `PARAZIT-Mod-4.0.0-Linux.tar.gz` | 13256557 | `7746f968c793943c16bf28890d90d9adf4d8becd10f23b55c982ad5133d37ebd` |
| `PARAZIT-Mod-4.0.0-linux-x64.zip` | 3301114 | `5e738e87845e80c0dc6af5175696ee542e7b078754a7f36cfc1f8f3a20b909bb` |
| `PARAZIT-Mod-4.0.0-linux-x86.zip` | 3308610 | `51fca41bb79a7f7ae56582fc38da8745f0b2855e8f3d109f2ef2a9b801ef4737` |
| `PARAZIT-Mod-4.0.0-linux-arm64.zip` | 3274858 | `6fa3e2677cc6a23499a1dfb1d7455aba38fae44e6de48bfc52b2d439c7713d2f` |
| `PARAZIT-Mod-4.0.0-linux-musl-x64.zip` | 3410731 | `98c914e3ebb7de3bb9e4b970f7c57df3f84ad640a094f6b1618ba98c7781fd33` |
| `PARAZIT-Mod-4.0.0-macOS.zip` | 5126629 | `baefd9ab4a0c3a113da3f4bd249227834186d002a1ca480926635aad3a0c00a2` |
| `PARAZIT-Mod-4.0.0-Android.zip` | 15680753 | `085a308f071a59705cce76116a96fc5a9a6e6271613d45844678cfd138875e74` |
| `PARAZIT-Mod-4.0.0-android-arm64-v8a.zip` | 4171159 | `08ad88a6518dcf4dab2d978759ca7ee2a45370f415ab37eb3328d9480b39fbf1` |
| `PARAZIT-Mod-4.0.0-android-armeabi-v7a.zip` | 3134373 | `5c3e19776793a72f7e044233be9227fae8e7c558140644aa4a2b629112fc0247` |
| `PARAZIT-Mod-4.0.0-android-x86.zip` | 4189602 | `e644d254cfc05f1d036bfb00bec6020608de0459f3cbb5fa0b1f189ce9688efc` |
| `PARAZIT-Mod-4.0.0-android-x86_64.zip` | 4185295 | `b8d7134ceb269f9bca081920e97abe3b019162821caaf1c7c7dfe1d9697fc374` |
| `PARAZIT-Mod-4.0.0-WebAssembly.zip` | 1602599 | `5ccceadecf90abb1ff84f2e22fd1a3d30c9496f9174839dc101498fccff751ec` |
| `PARAZIT-Mod-4.0.0-wasm32.zip` | 1602557 | `e8409e435f1bd0667bd65caae27a2d5f89eeac37ecbe42228f50ee0691bac19b` |
| `PARAZIT-Mod-4.0.0-Server-Configs.zip` | 3059714 | `bb8d6945c757f7641de67791713346827d38f2da9810058aacef8be8587ef991` |
| `PARAZIT-Mod-4.0.0-Documentation.zip` | 14037425 | `f287546eb4dd3962c7f14f186c6c7fe883b97ea7ce3eacd860e34e7134d0b8c7` |
| `SHA256SUMS.txt` | 1976 | `fe6dac0376c144a4535f1ef8a34b0e6e98fe48021460ba71883f0ea7a39225eb` |

## Verification

- `SHA256SUMS.txt`: all 20 release archive/PK3 hashes match their files (verified after replacing `Documentation.zip` with the CI Sphinx HTML package, as the Stable release workflow does).
- All 18 ZIP archives pass `zipfile.testzip()`; `PARAZIT-Mod-4.0.0-Linux.tar.gz` integrity verified by `package_ci.py` in CI; CI package step itself ran `sha256sum --check SHA256SUMS.txt`.
- `parazit-4.0.0.pk3`: 363 entries, 22 client modules (11 platforms × cgame/ui), 0 server modules embedded; 46/46 `ui/*` files match the original 3.2.6 tree; 0 retired/forbidden/NoQuarter paths; no private/runtime files; generated combat media verification PASS in CI.
- `Full.zip`: 179 entries across windows/linux/macos/android/wasm + `parazit/` server files and docs; includes `parazit/docs/VISUAL_OVERVIEW_4_0_0.md` and `parazit/docs/images/4.0.0/*`; blank `server-private.cfg` (`set g_parazitDiscordWebhook ""`).
- `Server-Configs.zip`: 131 entries; includes server config templates, PRZAC rules, Antirush presets, visual docs and `docs/images/4.0.0/*`.
- `Documentation.zip` (1,038 files, from CI Sphinx `-n -W` 0-warning HTML build): includes `VISUAL_OVERVIEW_4_0_0.html`, `RELEASE_NOTES_4_0_0.html`, `images/4.0.0/benchmarks/*.svg`, screenshots and `parazit-logo.png`.
- Secret scan: no real Discord webhook tokens, GitHub tokens, private LAN IPs or private credential values in archives/docs.
- Earlier local staging package (`build/release-4.0.0-final` before CI artifact refresh) is superseded by the `42a9360` CI-built artifacts above; previous windows-only rc2 package is superseded.
- Original 3.2.6 Stable installation, production data and unrelated processes were untouched. No Stable tag/release was created; 4.0.0 remains **NOT Stable** pending the external/manual residual gates in `KNOWN_ISSUES.md` and `EXTENDED_VALIDATION.md`.
- Separate 3.4.0 production-fix package (`build/release-3.4.0-fix`, branch `parazit-3.4.0-fix`, commit `f705196`, local tag `v3.4.0-rc2`): PK3 SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`, ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`.
