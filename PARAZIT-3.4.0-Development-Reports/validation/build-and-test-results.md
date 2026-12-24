# Build and test results

Validated source commit: `4f16480f145b963106dff02a5c22c9e1c7c44886`
Date: 2026-12-24
Host: Windows, Visual Studio 18 2026 MSVC toolchain

## Builds

| Target | Command | Result |
| --- | --- | --- |
| Windows x64 Release | `cmake -S . -B build/msvc-x64 -G "Visual Studio 18 2026" -A x64` then `cmake --build build/msvc-x64 --config Release --parallel 4` | PASS (exit 0) |
| Windows x86 Release | `cmake -S . -B build/msvc-x86 -G "Visual Studio 18 2026" -A Win32` then `cmake --build build/msvc-x86 --config Release --parallel 4` | PASS (exit 0) |

## CTest (x64 Release)

`ctest --test-dir build/msvc-x64 -C Release --output-on-failure`: **16/16 passed** (4.02 s), including new `profile_v2`.

## Generator checks

- `python build-tools/generate_server_configs.py --check` - PASS
- `python build-tools/generate_client_reference.py --check` - PASS (561 client registrations, 87 PRZAC rules)
- `python build-tools/generate_cvar_history.py --check` - PASS (1534 historical records through 3.4.0)

## Python tests

`python -m unittest discover -s tests -p "*_test.py"`: 41 tests passed; `crash_supervisor_test.py` import failed because `systemd-analyze` is not available on Windows (environment blocker). No test failure related to the 3.4.0 changes.

## Package artifacts (local, not published)

Built with `python build-tools/package_release.py --platforms windows-x86 windows-x64 --output build/release-3.4.0-local`.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16503041 | `c26f34e4fbdee2d28c68c48362f9c01cae2f280d81e8e01f1bf201f6008f6d6f` |
| `parazit-3.4.0.zip` | 22221319 | `60f898f0074b7c5cc09f1cabe2cf8c1034ad465a1f0fddcaa8fec304090b7352` |

PK3 verified: zip integrity OK, 361 files, versioned dat marker `parazit-3.4.0.dat`, new theme/menu/shader/profile cfg assets present, no server-private files.

Module SHA-256:

- `qagame_mp_x86.dll`: `6da23cb4193cc9734f13d1472b65b29a103259d2a4f5ef953e22098e6f739a04`
- `cgame_mp_x86.dll`: `832d7d6f04c88e2d47d26f9d93d22e3e0d23e9904d53038a3b4ced2562a8520c`
- `ui_mp_x86.dll`: `919e93bfacccb2f4847005e9ae9b06d50d91638e9adb34e3c1d39df21db5bcf2`
- `qagame_mp_x64.dll`: `3849193df6ac366c56b1d2eb607b16c04602b8d6dc85d0b072ac79fe2bfbfce4`
- `cgame_mp_x64.dll`: `e7f673801dfffd1025220853c11f3ea6083c4ed3701122e5b7b12ab63177d253`
- `ui_mp_x64.dll`: `d8ab82782e37b1bccd047a0f29ecb4dad61edf527c7d340dd26d042f53c7fe58`

## Not performed

- Linux/macOS/Android/WASM builds (not local toolchains; CI pending).
- Full graphical menu interaction/screenshot validation (BLOCKED in this session).
- Full two-client gameplay regression smoke.
