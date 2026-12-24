# Platform build matrix - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Source: `parazit-3.4.0-development` at `6f96b9e`

| Platform | Toolchain | Build | Validation | Notes |
| --- | --- | --- | --- | --- |
| Windows x64 Release | MSVC / Visual Studio 18 2026 (`build/msvc-x64`) | **PASS** | **PASS** | `qagame`, `cgame`, `ui` modules and all test targets built; CTest 20/20 |
| Windows x86 Release | MSVC / Visual Studio 18 2026 (`build/msvc-x86`) | **PASS** | **PASS** | 32-bit modules matching installed ET:Legacy/ET 2.60b; CTest 20/20; used for dedicated server and graphical client runtime tests |
| Linux x86_64 | CI workflow / Linux toolchain | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No local `g++`/`clang++`/`make`/`cmake`/`ctest`/sysroot; CI workflows are configured and include updated Python guards |
| Linux x86 (i386) | CI workflow / multilib toolchain | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | Same local toolchain blocker; `build-tools/build-linux32-local.ps1`/CI workflow retained |
| Linux ARM64 | CI/cross toolchain | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No ARM64 cross compiler/sysroot locally; CI workflow retained |
| macOS Intel | GitHub Actions macos runner | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No macOS toolchain on Windows host; CI workflow handles Intel/ARM64 universal build |
| macOS Apple Silicon | GitHub Actions macos runner | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | Same; CI workflow emulates cross-build/architecture verification |
| Android (arm64-v8a, armeabi-v7a, x86, x86_64) | Android NDK | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | NDK/Java/dotnet unavailable locally; CI workflow retained |
| WebAssembly (wasm32) | Emscripten `emsdk` | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | `emsdk` unavailable locally; CI workflow retained |
| Linux crash supervisor (`crash_supervisor_test.py`) | Linux + `systemd-analyze` | **NOT TESTED** | **BLOCKED on Windows host** | Python discovery error is solely missing `systemd-analyze`; must run on Linux CI/compatible host |

## Local toolchain evidence

Checked PATH/known locations: no `g++`, `clang++`, `make`, `bash`, `cmake`/`ctest` on PATH (CMake/CTest found only under Visual Studio installation), no `C:\msys64`, no `emsdk`, no Android NDK, no Java/dotnet. Only Windows MSVC x64/x86 toolchains are installed on this host.

## CI workflow validation

`.github/workflows/build-docs.yml`, `development-integration.yml` and `development-linux-modules.yml` parse as valid YAML and include `tests/omnibot_stability_test.py` and `tests/hotpath_regression_test.py`. They were not executed remotely in this local session (no push authorized/requested).
