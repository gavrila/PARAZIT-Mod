# PARAZIT-Mod 4.1.0 test report — development only

## Executed on Debian 13 x86-64

- PASS: verified llama.cpp source pin and Qwen GGUF hash/size.
- PASS: real llama-server CPU-only build and health check; eight real
  multilingual HTTP completions, plus four prompt retry completions.
- PARTIAL: multilingual language quality, notably Romanian, remains
  unacceptable for unrestricted public chat. See
  [benchmark](docs/development/4.1.0-benchmark.md).
- PASS: Python runtime mock suite (5 tests), configuration release suite
  (5 tests), all three config/reference generators.
- PASS: existing 4.0.5 Funny Bot rules, message database, NCS/XCS transport,
  Funny Bot documentation (4 tests) and regression script (6 tests).
- PASS: native asynchronous queue, bounded and prioritized requests, deadline,
  stop/cancel, UTF-8 to ASCII guarded display, and delivery identity checks.
- PASS: native queue ASan + UBSan with leak detection disabled. LeakSanitizer
  itself cannot run in this ptrace-based executor; full leak validation is
  pending CI, not a PASS.
- PASS: deterministic multilingual help catalog and source-key coverage (21
  entries, 84 fixed answers).
- PASS: native libcurl mock cases, real GGUF completion and offline failure.
- PASS: full Debian 13 Linux x64 qagame Release build (5.4 MiB ELF shared object), ldd -r found no missing or undefined symbols. Android/WASM guarded transport stubs compile locally with -fno-exceptions; these are not actual platform builds.
- PASS: constrained reply-ID proof of concept, 6/6 correct, median 1.1135 s. This does not establish free-chat quality.

## Required remaining gates

- Windows runtime build/real-model benchmark and WinHTTP tests.
- Debian staging game runtime, physical i7-3770 CPU/load measurements.
- Game lifecycle and CVAR/command integration, all 20 feature extensions,
  actual 12-bot 6/6 test with two map changes, real client chat+sound, fallback,
  reconnect and regressions, 15-minute stability.
- Exact-candidate CI for supported platforms; release packaging and authorization.

No release is approved by this report. Prior 4.0.5 evidence remains
historical and is not represented as a new 4.1.0 runtime PASS.
