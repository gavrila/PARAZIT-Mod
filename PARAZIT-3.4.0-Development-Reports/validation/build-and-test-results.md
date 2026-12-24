# Build and test results

Validated source: baseline `2cd1757c0f25b735eb2943ff61a29c72cc8688ec` plus the 3.4.0 stability/performance change set on `a0bf517` (see `git log` and `../stability-performance-audit.md`)
Date: 2026-12-24
Host: Windows, Visual Studio 18 2026 MSVC toolchain

## Builds

| Target | Command | Result |
| --- | --- | --- |
| Windows x64 Release | `cmake -S . -B build/msvc-x64 -G "Visual Studio 18 2026" -A x64` then `cmake --build build/msvc-x64 --config Release --parallel 4` | PASS (exit 0) |
| Windows x86 Release | `cmake -S . -B build/msvc-x86 -G "Visual Studio 18 2026" -A Win32` then `cmake --build build/msvc-x86 --config Release --parallel 4` | PASS (exit 0) |

## CTest (x64 Release)

`ctest --test-dir build/msvc-x64 -C Release --output-on-failure`: **19/19 passed** (5.17 s), including `profile_v2`, `parazit_csv_rules`, `parazit_ncs_transport` and `parazit_stability_rules`.

`ctest --test-dir build/msvc-x86 -C Release --output-on-failure`: **19/19 passed** (46.12 s).

## Generator checks

- `python build-tools/generate_server_configs.py --check` - PASS
- `python build-tools/generate_client_reference.py --check` - PASS (563 client registrations, 87 PRZAC rules)
- `python build-tools/generate_cvar_history.py --check` - PASS (1537 historical records through 3.4.0)

## Python tests

`python -m unittest discover -s tests -p "*_test.py"`: 42 tests discovered, 41 passed; `crash_supervisor_test.py` import failed because `systemd-analyze` is not available on Windows (environment blocker). No test failure related to the 3.4.0 changes. `tests/stability_audit_test.py`: 33 source guards PASS.

## Package artifacts (local, not published)

Built before the stability/performance change set and NOT regenerated in this pass; the hashes below describe the earlier 3.4.0 candidate and must be refreshed before publication.

Built with `python build-tools/package_release.py --platforms windows-x86 windows-x64 --output build/release-3.4.0-local`.

| Artifact | Size (bytes) | SHA-256 |
| --- | ---: | --- |
| `parazit-3.4.0.pk3` | 16503215 | `23ce941f61a0deb7bcad695da10edd200f760b94a7944d95e6f010ebfc8f0db5` |
| `parazit-3.4.0.zip` | 22228126 | `93f4f215232b64a471389e4490347591fa2bd774b7d7b4a526b798e4b2a6fe3d` |

PK3 verified: zip integrity OK, 361 files, versioned dat marker `parazit-3.4.0.dat`, new theme/menu/shader/profile cfg assets present, no server-private files.

Module SHA-256 (earlier candidate, before stability change set):

- `qagame_mp_x86.dll`: `bb73620bb741e63ca297e1da16592c145c992eaf7386401252f11642767611db`
- `cgame_mp_x86.dll`: `c9db6360f7835f04d953d374c8eb1694ff8cdd4ae59ab2a5b44c408c10a49e4a`
- `ui_mp_x86.dll`: `693a8b871c7a45d2c2f23120c1d5f3dbbaa5cc29bca0b242e976afa2769b5d12`
- `qagame_mp_x64.dll`: `314f4fd296f35a8032aab2139d3358bb50cabb0d15da80a9e6043f9e24d4b6ff`
- `cgame_mp_x64.dll`: `ff58aaa850a3eb294b7c3f71f18445264251054e87269a4c744d829523a81a6c`
- `ui_mp_x64.dll`: `d5bf128807002d87e91cc8622a6733b4d5bb8ecf0c626cecbdf5832934738789`

## Not performed

- Linux/macOS/Android/WASM builds (not local toolchains; CI pending).
- Full graphical menu interaction/screenshot validation (BLOCKED in this session).
- Full two-client gameplay regression smoke.
