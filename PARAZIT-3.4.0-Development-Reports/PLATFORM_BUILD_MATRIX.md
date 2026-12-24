# Platform build matrix - PARAZIT-Mod 3.4.0

Date: 2026-12-24 (final blocker resolution)
Source: `parazit-3.4.0-development` (local; not pushed/tagged stable; package built from final source including cgame flood-queue fix).

| Platform | Toolchain | Build | Validation | Notes |
| --- | --- | --- | --- | --- |
| Windows x64 Release | MSVC / Visual Studio 18 2026 (`build/msvc-x64`) | **PASS** | **PASS** | `qagame`, `cgame`, `ui` and all test targets built; CTest **20/20** |
| Windows x86 Release | MSVC / Visual Studio 18 2026 (`build/msvc-x86`) | **PASS** | **PASS** | 32-bit modules matching ET:Legacy/ET 2.60b; CTest **20/20**; used for dedicated servers and real graphical clients |
| Windows x64 Debug | MSVC / Visual Studio 18 2026 (`build/msvc-x64`) | **PASS** | **PASS** | Debug game/cgame/ui modules and all test targets built; CTest **20/20** Debug |
| Linux x86_64 | CI workflow / Linux toolchain | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No local `g++`/`clang++`/`make`/`cmake`/`ctest`/sysroot; no WSL distro installed (`wsl.exe` only prints help); CI workflows configured but not executed (no push authorized) |
| Linux x86 (i386) | CI workflow / multilib toolchain | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | Same local toolchain blocker |
| Linux ARM64 | CI/cross toolchain | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No ARM64 cross compiler/sysroot locally |
| macOS Intel | GitHub Actions macos runner | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No macOS toolchain on Windows host |
| macOS Apple Silicon | GitHub Actions macos runner | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | Same; CI workflow retained |
| Android (arm64-v8a, armeabi-v7a, x86, x86_64) | Android NDK | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No NDK/Android SDK/Java/dotnet local |
| WebAssembly (wasm32) | Emscripten `emsdk` | **NOT TESTED (BLOCKED locally)** | **NOT TESTED** | No `emsdk` local |
| Linux crash supervisor (`tests/crash_supervisor_test.py`) | Linux + `systemd-analyze` | **NOT TESTED** | **BLOCKED on Windows host** | Python discovery 51 tests/50 pass/1 error solely this test; must run on Linux CI/compatible host |

## Local toolchain evidence

Checked PATH and known locations (`Get-Command` / directories): `gcc`, `g++`, `clang`, `clang++`, `cl`, `make`, `bash`, `ninja`, `cmake`, `ctest` absent from default PATH (Visual Studio CMake/CTest used explicitly from VS install); `C:\msys64`, `C:\mingw64`, `C:\Android`, `C:\emsdk`, `C:\Program Files\LLVM` absent; `wsl.exe` lists/launches no installed distribution (prints usage); `java`, `dotnet`, `emcc`, `adb`, `ndk-build`, `docker`, `podman` absent. Only Windows MSVC x64/x86 toolchains exist on this host. Remote CI was not triggered because pushing/remote changes require explicit approval; no untested platform is marked PASS.

## CI workflow validation

`.github/workflows/build-docs.yml`, `development-integration.yml`, `development-linux-modules.yml` remain configured for Linux/macOS/Android/WASM and include updated Python guards. They were not executed remotely in this local session.
