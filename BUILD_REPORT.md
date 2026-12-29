# PARAZIT-Mod 4.1.0 build report

Last updated: 2026-12-27.

## Host/toolchain

- Windows 10 Pro 22H2 x64 (10.0.19045), Intel Core i7-2700K (AVX only),
  13.96 GB RAM, NVIDIA GTX 970 unused by AI runtime.
- Git 2.56.1.windows.2; Python 3.13.17; CMake 4.5.2 (official Kitware zip);
  Visual Studio Community 2026 18.13.2 / MSVC 14.52.37025 x86+x64; Windows SDK
  10.0.26100.0. Visual Studio 17 2022 not installed on validation host.
- Version metadata `project/info.db` = 4.1.0, releaseChannel `experimental`
  (unreleased candidate; flip to `stable` only after release gates pass).

## AI runtime build

- `llama.cpp` source commit `4762ad7316dcdec20016ab5985fb46a27902204d`
  (b6000), clean checkout under `~/parazit-ai-runtime/source`.
- Options: Release, static libs, AVX ON; AVX2/AVX512/FMA/F16C/BMI2/NATIVE/CUDA/
  BLAS/CURL disabled; server target only.
- Output `build/bin/Release/llama-server.exe` size 6,616,576 bytes; build exit 0;
  only conversion warnings (C4267/C4244). Fixed generator detection via
  `vswhere` for Visual Studio 18.
- Model `qwen2.5-1.5b-instruct-q4_k_m.gguf`: 1,117,320,736 bytes, SHA-256
  `6a1a2eb6d15622bf3c96857206351ba97e1af16c30d7a74ee38970e434e9407e`.

## PARAZIT-Mod Windows modules

Build root: `%TEMP%\opencode\parazit410-build` (external to Git).

| Target | Arch | Result |
| --- | --- | --- |
| game/qagame | x86 Win32 | Release build PASS |
| cgame | x86 Win32 | Release build PASS |
| ui | x86 Win32 | Release build PASS |
| game/qagame | x64 | Release build PASS |
| cgame | x64 | Release build PASS |
| ui | x64 | Release build PASS |
| 39 test executables/CTest targets | x86 + x64 | build PASS, CTest 39/39 each |

Exports `dllEntry`/`vmMain` and system-only imports verified with `dumpbin`;
`windows_module_load` PASS. No libcurl dependency on Windows. `<cstring>`
included for `std::strlen`/`strcat` diagnostics; all new headers ASCII-safe.

## Linux / multiplatform

Linux x64 qagame/cgame/UI Release build from Codex's imported prototype remains
recorded as PASS for its commit; 4.1.0 source includes new AIHuman/Ollama/test
files and is validated by exact-candidate GitHub Actions `Build Multi-Platform`
and `Quick Build (Mixed Platforms)` after push. Local `g++` is not installed
on the Windows validation host; MSVC compiles all C++17 test targets.

## Known build notes

- CMake emits harmless MSB8029 warning because build output is under `%TEMP%`.
- `tests/parazit_ai_http_mock_test.py` requires the probe binary argument and is
  run by CTest; standalone invocation without an argument is expected to fail.
- No generated build artifacts, model files, logs or images are committed.

## Exact-candidate CI (6ff617b)

- GitHub Actions PR #32: 25/25 checks PASS. Multi-Platform run `52191671969`
  built Windows x86/x64, Linux i386/x86_64/ARM64/musl, macOS Intel/Apple
  Silicon, Android four ABIs and WebAssembly, and created the release package
  artifact; Quick and Docs runs also passed.
- The 221,924,822-byte `parazit-multiplatform-release` artifact was downloaded
  to the external evidence directory and 20/20 `SHA256SUMS.txt` entries were
  verified locally (zero mismatches).
- No release binary log, artifact or model was added to Git.
