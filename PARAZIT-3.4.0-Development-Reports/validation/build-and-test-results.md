# Build and test results

Validated source commit: `c98dac385a44c50a2ecad439a1f73caf79a8a3ce`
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
| `parazit-3.4.0.pk3` | 16503003 | `1669ea644196e579d2f9f1059e2584447a6f8ead1c83f124e61553209ff96cce` |
| `parazit-3.4.0.zip` | 22221318 | `523359a1a8a260673eeb59f4583e7a97cda772a6a0b4baa6ccdbe6b953f76fea` |

PK3 verified: zip integrity OK, 361 files, versioned dat marker `parazit-3.4.0.dat`, new theme/menu/shader/profile cfg assets present, no server-private files.

Module SHA-256:

- `qagame_mp_x86.dll`: `6da23cb4193cc9734f13d1472b65b29a103259d2a4f5ef953e22098e6f739a04`
- `cgame_mp_x86.dll`: `d76fffa72bd9b784b5868982902f9b00997483882ed727e3e2ea4ebf03a55b0f`
- `ui_mp_x86.dll`: `083e5fa45d1669ef7a2b86159795a7032275eb0b705091f02e910a826254de49`
- `qagame_mp_x64.dll`: `3849193df6ac366c56b1d2eb607b16c04602b8d6dc85d0b072ac79fe2bfbfce4`
- `cgame_mp_x64.dll`: `19a7fa2ba42ace3c9af1de4ff0afd168538afecdf5ad240bc1de5da4e03daa7a`
- `ui_mp_x64.dll`: `6793eea506c968a4bdaf15fca2ceb0160e4d1aa77519c295bc6987ae71ec0e6e`

## Not performed

- Linux/macOS/Android/WASM builds (not local toolchains; CI pending).
- Full graphical menu interaction/screenshot validation (BLOCKED in this session).
- Full two-client gameplay regression smoke.
