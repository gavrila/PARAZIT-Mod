# Network and protocol optimization report - PARAZIT-Mod 3.4.0

Date: 2026-12-24
Updated: 2026-12-24 after live capability-less fallback, 63+1 stress, transition/DB tests and client-command flood fix.

## Implemented improvements

- **Bounded NCS values** (`ParazitNcsValueFits`): single-pass validation rejects negative index, null, quotes/CR/LF and values exceeding the 1022-byte reliable payload (~203.6 ns -> ~55.6 ns/call synthetic benchmark).
- **Opt-in acknowledged NCS transport (`ncsproto=1`)**: server sends at most four 1022-byte data commands plus one `ncsblock` marker per window, waits for `ncsack`, retries markers at most twice at 2 s intervals; legacy clients without `ncsproto=1` keep one command per 100 ms fallback.
- **XCS validation**: quoting/control/length checks and full reliable-command budget; endgame multi-command budget counts each command; rejected values not partially registered.
- **Request synchronization**: 30-bit request IDs with wrap-safe freshness checks, stale/duplicate throttling, `parazit_sync_started` reply and 2.5 s client retry; request-less legacy path remains.
- **Client NCS rebuild**: temporary layout validation keeps previous usable table on overflow; batched `ncs` pairs accepted.
- **`tinfo` / `tinfo2` 64-slot fix**: legacy clients receive bounded `tinfo` prefix (<=1009 bytes); clients advertising `parazit_tinfo=1` receive ordered `tinfo2 <chunk> <chunks> <total> <entries...>` chunks packed below 1022 bytes (976 budget + header); Omni-Bot clients skipped for HUD-only team info. CTest `parazit_tinfo_rules` covers chunking/legacy budget/oversized/empty inputs.
- **Queued disconnect delivery (`parazit_dropack=1`)**: ACK-confirmed drop transport with timeout fallback; legacy clients keep immediate drop.
- **Client command flood-delivery fix (new, reported)**: cgame admin/report commands (`reportexport`, `securitypanel`, `adminpanel`, `parazitServerConsole`, `parazitAdminCmd`, multiview/follow) now queue until the 1 s quiet window instead of sending inside ET:Legacy's 800 ms `sv_floodProtect` reliable-command window. `src/cgame/cg_consolecmds.cpp`. Rebuilt x64/x86 cgame; live `/reportexport` verified with default `sv_floodProtect 1` (new CSV `reports-1798150400.csv`).

## Runtime evidence (final package)

- **Modern ET:Legacy client**: userinfo included `ncsproto=1`, `parazit_tinfo=1`, `parazit_dropack=1`, `cg_xmod_title\PARAZIT-Mod 3.4.0`; connected, joined team, HUD rendered, map changes/`vid_restart`/reconnect PASS across earlier stress; final compat server userinfo confirmed all capability keys = 1.
- **Capability-less ET:Legacy test client** (test-only cgame defaults `0`; not shipped): server userinfo logged `parazit_tinfo\0`, `parazit_dropack\0`, `ncsproto\0`; joined in-game HUD with **63 Omni-Bot bots + 1 client**; `/vid_restart` PASS (`CL_InitCGame 5.71 s`), `map_restart` PASS (63 bots + client, re-authenticated), `/reconnect` PASS (existing SQLite user), 0 bad lines and 0 `length exceeds 1022`/reliable overflow (`COMPATIBILITY_FALLBACK_TEST.md`, `evidence/compat-nocap-*`).
- **Capability-less ET 2.60b test client**: userinfo 0s; connected/authenticated/joined Allies/Limbo rendered; 8 bots + `map_restart` re-auth existing SQLite user ID=65; 0 bad/overflow. In-game spawn in that capability-less variant run NOT TESTED (modern ET260 spawn/HUD PASS earlier).
- **Real 3.2.6 Stable cgame/UI client**: connects/auths to 3.4.0 server but disconnects itself via explicit `Version Mismatch` guard (3.2.6 vs 3.4.0); documented FAIL by design, not a hidden fallback.
- **Transition/DB tests**: 8 bots across `map radar`, `map goldrush`, `campaign cmpgn_northafrica`, repeated `map_restart` and campaign oasis->battery timelimit transition; 0 errors/overflows; client re-auth. DB/PRZAC backup/restore/CSV/retention PASS (`DATABASE_PRZAC_VALIDATION.md`).
- **Omni-Bot stress**: final 63 bots + 1 real client 1808 s / 30.1 min: 3066 bot kills, 959 voice events, 1 hitch 1199 ms (map_restart; see `SERVER_HITCH_INVESTIGATION.md`), 0 bad/error lines, 0 reliable overflows. Progressive 8/16/32/48/60 stages 0 overflow. 64th server-only bot refused `No free slots!` (accepted capacity 63+1).
- **Real performance comparison**: 3.2.6 vs 3.4.0 server at 16/32/48/63 bots (60 s each; server qagame): 0 hitches/bad/overflow both; steady server CPU 3.4.0 lower at 32/48/63 and slightly higher at 16; private RAM equal; see `PERFORMANCE_COMPARISON_326_340.md` (no overall gain claim).

## Unit/source validation

- CTest `parazit_ncs_transport` PASS x64/x86/Debug (payload 1022/1023 boundary, invalid chars, request sequence/wrap, bounded ACK retries).
- CTest `parazit_tinfo_rules` PASS x64/x86/Debug.
- `tests/stability_audit_test.py` 33 guards PASS; `tests/hotpath_regression_test.py` 5 PASS; CTest 20/20 x64/x86 Release and x64 Debug.

## Not tested / limits

- Wire-level packet loss/reordering injection, latency and byte-rate instrumentation under 63 bots + 1 client: NOT TESTED.
- Exact chunk-by-chunk `tinfo2`/`ncsblock`/`ncsack` client instrumentation: NOT TESTED live (unit tests + userinfo path + absence of overflow/errors).
- Live 3.2.6 Stable client fallback: FAIL by explicit version mismatch guard; capability-less fallback exercised with test harness instead.
