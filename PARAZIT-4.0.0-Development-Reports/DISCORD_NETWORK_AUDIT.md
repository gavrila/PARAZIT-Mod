# PARAZIT-Mod 4.0.0 - Discord and NCS/XCS network audit

Date: 2026-12-25
Branch: `parazit-3.4.0-development` (PR #29)
Scope: Discord native transport, companion duplicate contract, NCS/XCS reliable-command boundaries.
Verdict for 4.0.0: **STABLE RELEASED**; remaining external Python credential delivery is WAIVED BY PROJECT OWNER / NOT TESTED (not PASS). Audit fixes and completed local/CI validation remain preserved.

## FIX-001 - Discord thread safety

Findings in `src/game/parazit_discord.cpp`:
- The worker read `timeoutMs` and `maxRetries` outside the mutex while `configure()` wrote them under it.
- Retry backoff subtracted 1000 ms from a remaining counter after condition-variable wait, so a notification from `submit()` (or a spurious wakeup) could shorten the delay.
- `stopping` was a plain bool used from two threads.

Fixes:
- Every configuration read is now copied under `Impl::mutex`; `stopping` is `std::atomic<bool>`.
- Retry backoff uses an absolute `steady_clock` deadline and recomputes remaining time after every wait.
- `stop()` is serialized with `stopMutex`, is safe to call repeatedly/concurrently, and always joins the worker (no detached thread).

Regression coverage (`tests/parazit_discord_native_test.cpp`):
- Concurrent `configure()`, `submit()` and `poll()` with delivered results checked.
- Retry backoff stays >=400 ms when a concurrent submit wakes the worker during the 500 ms backoff.
- Repeated `stop()` calls and submission rejection after stop.

## FIX-002 - Windows HTTP header conversion and Retry-After

Findings:
- `WinHttpQueryHeaders` response headers were converted with `WideCharToMultiByte(..., -1, ...)` into a buffer of `bytes - 1`, which fails with `ERROR_INSUFFICIENT_BUFFER`; `responseHeaders` stayed empty/NUL-filled, disabling `Retry-After` parsing on Windows.
- Conversion return values were not checked; `Widen()` also ignored its second call result.

Fixes:
- Added checked `NarrowUtf8(const wchar_t*, int length)` using explicit wide length, exact required byte count and return-value validation; header buffer now uses `wcsnlen`.
- `Widen()` validates both conversion calls.
- `Retry-After` logic already clamps 0-60 s and supports fractional values; now it receives real headers.

Regression coverage (Windows native test against local scripted HTTP server):
- Fractional `Retry-After: 0.85` produces an elapsed retry delay >=700 ms (failed before fix because fallback was 500 ms).
- Fractional `Retry-After: 1.05` produces an elapsed delay >=900 ms.
- Missing, malformed (`soon`) and oversized (40 digits) values use the bounded 500 ms fallback (elapsed 400-2000 ms).
- Existing `Retry-After: 0.2` 429->204 test retained.
- Rule tests cover malformed, negative, empty, oversized, whitespace and fractional parsing plus clamping.

## FIX-003 - Safe bounded native cancellation

Findings:
- `stop()` joined the worker, but an active WinHTTP/libcurl request could block until timeout (up to 15 s), delaying map changes/shutdown; there was no cancellation path.

Fixes:
- Added `CancelControl` with thread-local binding around the worker transport call.
- WinHTTP: the active request handle is registered and closed by `Cancel()`; the transport validates cancellation before/after each stage and avoids double-close via a scoped registration guard.
- libcurl: `CURLOPT_NOPROGRESS=0` plus `CURLOPT_XFERINFOFUNCTION` aborts on the cancellation flag.
- `stop()` sets `stopping`, clears pending queue, cancels the active request, and joins the worker. In-flight transport is never detached.

Regression coverage:
- Slow local HTTP server (accepts, never responds): request timeout with `timeoutMs=500` completes with attempts=1; active request at `timeoutMs=5000` is cancelled by `stop()` in <1500 ms.
- Injected blocking transport: `stop()` waits for the in-flight callback to return (no detach), then returns.
- Stop during retry backoff returns in <450 ms; pending queue/results are discarded.

## FIX-004 - libcurl initialization and ownership

Findings:
- `curl_global_init` return value ignored inside `std::call_once`.
- Failed second `curl_slist_append` leaked the first list node.

Fixes:
- Stores `CURLcode` inside `std::call_once`; failure returns 0 with `libcurl initialization failed (code N)` diagnostic via testable helpers.
- Checks both header list append calls, frees partial list and cleans curl handle on failure.
- Curl cleanup order and response-code extraction preserved.

Coverage:
- Rules test verifies success/failure helper classification/diagnostic; code path is compiled in Linux/macOS CI builds with libcurl. Runtime `curl_global_init` failure injection and live Linux/macOS delivery are NOT TESTED locally (no Linux/macOS runtime/toolchain).

## FIX-005 - Discord reliability and UTF-8

Fixes:
- `JsonEscape` now preserves complete UTF-8 sequences, never splits a multibyte code point at the byte budget, respects escape expansion budget, and replaces invalid bytes with `\ufffd`.
- Added `TruncateUtf8`; used by `BuildEventMessage`, prefix/thread-name/event text truncation in `parazit_roadmap.cpp` and `SafeText`.
- Existing bounded queue (128), result cap (256), rate limit, retry limits, maximum attempts, forum `thread_name`, `allowed_mentions.parse=[]`, webhook URL allowlist, and secret-free diagnostics preserved.
- Python companion duplicate skip (`nativeDiscord:true`) and service tests preserved.

Additional NCS/XCS audit (`src/bgame/ncs_transport.h`, `tests/parazit_ncs_transport_test.cpp`):
- All values now reject `"`, all control bytes `<0x20`, and DEL; previously only CR/LF/quote were rejected.
- Explicit complete-command boundaries 1021/1022/1023 bytes tested for raw reliable commands, NCS (`ncs <idx> "..."`) and XCS prefixes.
- Request ID parse/wrap/duplicate and ACK retry limits retain regression coverage.

## Validation executed

- Windows x64 Release build: PASS (6 modules + tests).
- Windows x86 Release build: PASS.
- Windows x64 Debug build: PASS.
- CTest: 25/25 PASS on x64 Release, x86 Release and x64 Debug. `parazit_discord_native` runs ~10-15 s including local HTTP server tests.
- Python discovery: 70 tests, 69 pass, 1 known Windows-only error (`crash_supervisor_test.py`, missing `systemd-analyze`).
- Generators + `configuration_release_test.py`: PASS (453 server CVARs/401 configurable; 534 client registrations/499 names; 87 PRZAC rules; 1564 history records).
- `build-quick-test.yml` adds Linux `parazit_roadmap_rules_test` execution and `parazit_discord_native_test` compiled with `-fsanitize=thread`; execution pending GitHub Actions run after push. Local WSL/Linux toolchain is unavailable on this host.

- Linux ASan/LSan/UBSan sanitizer CI step PASS at commit `8800fec` (Quick Build run `51823693197`) alongside TSan.`n`n## Not tested / remaining

- Linux ThreadSanitizer execution: **PASS in CI at commit `06e543e`** (`build-quick-test.yml` -> roadmap rules and native Discord concurrency tests).
- Linux/macOS live native libcurl HTTP runtime and `curl_global_init` failure injection; Python companion live delivery (separate authorized private config). Python companion automated tests now include retry limit, bounded queue 128 and slow-transport stop.
- Remaining Stable blockers listed in `KNOWN_ISSUES.md` (cross-platform runtime, profiling, moving/lean hitboxes, objective campaign, ET260 capability-less spawn, visual matrix, production Web Admin/TLS/soak, PRZAC fuzz/evidence retention, final Stable publication).
