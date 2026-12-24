# Network and protocol optimization report - PARAZIT-Mod 3.4.0

Date: 2026-12-24

## Implemented improvements

- **Bounded NCS values** (`ParazitNcsValueFits` in `src/bgame/ncs_transport.h`): rejects negative index, null, quotes/CR/LF and values that exceed the 1022-byte reliable command payload; single-pass validation removed `snprintf` formatting from the hot path (~203.6 ns -> ~55.6 ns/call in local microbenchmark).
- **Opt-in acknowledged NCS transport (`ncsproto=1`)**: server sends at most four 1022-byte data commands plus one `ncsblock` marker per window, waits for `ncsack`, retries markers at most twice at 2 s intervals; legacy clients without `ncsproto=1` keep one command per 100 ms fallback.
- **XCS validation**: commands checked for quoting/control characters and full reliable command budget; endgame multi-command budget counts each command; rejected values are not partially registered.
- **Request synchronization**: 30-bit request IDs with wrap-safe freshness checks, stale/duplicate throttling, `parazit_sync_started` reply and 2.5 s client retry; request-less legacy path remains.
- **Client NCS rebuild**: temporary layout validation keeps previous usable table on overflow; batched `ncs` pairs accepted.
- **`tinfo` / `tinfo2` 64-slot fix**: legacy clients receive a bounded `tinfo` prefix (<=1009 bytes); clients advertising `parazit_tinfo=1` receive ordered `tinfo2 <chunk> <chunks> <total> <entries...>` chunks packed below 1022 bytes (budget 976 + header); Omni-Bot (`SVF_BOT`) clients are skipped for HUD-only team info. CTest `parazit_tinfo_rules` covers 64-entry chunking, legacy budget, oversized entries, empty/null inputs.
- **Queued disconnect delivery (`parazit_dropack=1`)**: ACK-confirmed drop transport with timeout fallback; legacy clients keep immediate drop.

## Runtime evidence

- Server/client userinfo during live ET:Legacy and ET 2.60b sessions included `ncsproto=1`, `parazit_tinfo=1`, `parazit_dropack=1` and `cg_xmod_title\PARAZIT-Mod 3.4.0`; client loaded and played across map changes and `vid_restart`.
- Before the `tinfo` fix, 60 bots on one team produced repeated `trap_SendServerCommand ... length exceeds 1022` warnings. After the fix: `RELIABLE_OVERFLOW_LINES=0` in the 60-bot run and zero `length exceeds 1022` matches in stress stage logs (8/16/32 bots and stage 8/16 map changes).
- Omni-Bot stress stages: client stayed connected (`clients=1`) across map changes and `map_restart`; no server/client errors or reliable overflows recorded in stage summaries.

## Unit/source validation

- CTest `parazit_ncs_transport`: PASS on x64 and x86 (payload boundary 1022/1023, NCS/XCS invalid chars, request sequence/wrap, bounded ACK retries).
- CTest `parazit_tinfo_rules`: PASS on x64 and x86.
- `tests/stability_audit_test.py`: 33 guards PASS; `tests/hotpath_regression_test.py`: 5 guards PASS.

## Not tested / limits

- Wire-level packet loss/reordering injection and measured throughput/latency under 63 bots + 1 client were NOT TESTED.
- Live client with `ncsproto`/`parazit_tinfo`/`parazit_dropack` absent was NOT available because 3.4.0 PK3 menus require the shipped mod UI/cgame; legacy fallback is covered by unit/source guards only.
- Exact chunk-by-chunk `tinfo2` client instrumentation was NOT TESTED (server-side overflow absence and normal HUD/scoreboard updates observed).
