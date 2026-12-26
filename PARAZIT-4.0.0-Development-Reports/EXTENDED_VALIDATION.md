# PARAZIT-Mod 4.0.0 - Extended runtime validation (2026-12-25)

Candidate: 4.0.0 branch `parazit-3.4.0-development`  
Environment: Windows host, ET:Legacy 2.86.2 win-x86 (isolated stock-only `etlegacy-base/etmain` for new tests), ET 2.60b for the compatibility suite, Omni-Bot 0.93, loopback networking, Python 3.13.  
All evidence directories are under ignored local `build/`; no production server, production credentials or 3.2.6 Stable installation was modified.

## 1. Long client-server / packet-fault soak (PASS)

Primary clean run: `build/runtime-soak-faults-clean-400/evidence/result.json` (`samples.jsonl`, `server-etconsole.log`, `client-etconsole.log`, `soak-faults-client.png`).

- Conditions: ET:Legacy 2.86.2 loopback `radar` Objective, `timelimit 20` behavior (objective completion ended the round at **262.35 s**, intermission and map reload at **322.5 s**), isolated stock-only basepath, PRZAC listener disabled for the fault test, **32 Omni-Bot 0.93 players added**; Omni-Bot `CountSpectators 0` removed one bot when the real graphical client joined, leaving **30 bots + 1 real ET:Legacy client = 31 clients** for the run. Real client at 1024x768 windowed through a UDP fault proxy: **120 s normal** followed by **360 s with 3% loss + 5% reorder (40 ms delayed delivery)** in both directions.
- Result: **PASS** - real client and server stayed alive across all **31 samples** (15 s cadence); `[PRZ]Tester` remained connected in every sample including across round end/intermission and map reload under active faults; **0 bad/error/overflow log lines**.
- Fault-phase proxy deltas: 24,314 c2s packets / 7,238 s2c packets forwarded; **705 c2s + 227 s2c drops**; **1,190 c2s + 373 s2c reorders**. Total proxy counters at end: 40,428 c2s / 10,056 s2c packets, 1,191,320 c2s bytes / 888,042 s2c bytes, 705/227 drops, 1,190/373 reorders.
- Server: `process_rss` 147.41 -> 99.55 MB; process private bytes **264.15 -> 262.66 MB**; CPU seconds 5.98 -> 38.75 over ~8 min; avg game FPS **20.1-23.0** at `server_fps=20`, 558 entities, clients=31 (1 human + 30 bots).
- Client: private bytes **536.00 -> 535.80 MB**; working set 344.64 -> 287.21 MB.
- Hitches: 4,805 ms during initial map startup (before client/bots settled) and 905 ms at deliberate/automatic map reload after round end; no steady-state hitch. No bad lines.
- Supplementary 600 s run (`build/runtime-soak-faults-400/evidence/result.json`) also stayed alive with 23 bots + 1 human, active 3%/5%/40 ms faults for the last 360 s, round end at 256 s and map reload at 316 s; 1,299/215 drops and 2,121/363 reorders in the fault phase; server private 260.92 -> 260.27 MB; client private 531.18 -> 531.47 MB; 0 bad lines. This run is supplementary because its inherited server config loaded extra 3.2.6 assets from the installed base directory; the clean run above used an isolated stock-only basepath.

## 2. Upgrade, rollback and database integrity matrix (PASS)

Evidence: `build/runtime-upgrade-rollback-400/evidence/result.json`; SQLite snapshots `parazit-v326-pre-upgrade.db`, `parazit-after-upgrade-from-326.db`, `parazit-after-upgrade-from-v2.db`; server logs `seed-326-server.log`, `upgrade-326-server.log`, `upgrade-v2-server.log`, `rollback-326-restored.log`, `rollback-326-on-v3.log`, `restore-400.log`.

| Scenario | Result | Evidence |
| --- | --- | --- |
| Official 3.2.6 Stable binary + client create a legacy DB (`user_version=0`, 12 tables) | **PASS** | `seed_326_server_started=true`, `seed_326_client_begin=true` (official `PARAZIT-Mod-3.2.6-Full.zip` module/PK3 + official 3.2.6 client), 1 user seeded, `quick_check=ok` |
| Upgrade 3.2.6 schema v0 -> 4.0.0 schema v3 with real 4.0.0 server boot | **PASS** | `user_version 0 -> 3`, tables **12 -> 23**, users preserved (1), `quick_check=ok`; `parazit_perf` and `parazit_configcheck` OK; `parazit_backup` created verified snapshot `backup-1798233660797-0a925eda0` with `COMPLETE`, `players.sqlite`, `commands.db`, `server-private.cfg`, `server.cfg`; snapshot DB v3 `quick_check=ok` |
| Upgrade schema v2 (3.4.0/69-user legacy DB) -> v3 | **PASS** | `user_version 2 -> 3`, tables 18 -> 23, `quick_check=ok`; **69 users preserved** (all IDs present; only the reconnecting real client's `name`/`lastSeen` updated as expected), `player_stats=1`, `player_cosmetics=1`, `match_history=2` byte-content equal; real 4.0.0 client connected and spawned (row update path on migrated DB) |
| Rollback to 3.2.6 using original pre-upgrade DB | **PASS** | Official 3.2.6 server booted on restored v0 DB (`quick_check=ok`, 12 tables), official 3.2.6 client connected/authenticated |
| Rollback 3.2.6 code on migrated v3 DB (forward compatibility) | **PASS** | Official 3.2.6 server booted on the v3 DB, `quick_check=ok`, 23 tables retained, map `radar` |
| Restore 4.0.0 `parazit_backup` snapshot into a fresh isolated home and boot 4.0.0 | **PASS** | Snapshot `players.sqlite` v3 copied to fresh home; server booted `radar`, `quick_check=ok`, 1 user preserved, `parazit_perf` OK |

## 3. PRZAC protocol-aware authenticated fuzzing (PASS)

Evidence: `build/runtime-przac-protocol-fuzz-400/evidence/result.json`, `server-etconsole.log`, `client-etconsole.log`.

- Real ET:Legacy 4.0.0 client connected to isolated server with PRZAC enabled and TCP listener on loopback game port; handshake used the authenticated client's GUID from SQLite (`72b28c...`), PRZAC `magic=0x4A584143`, 4-byte packed header + 39-byte handshake payload.
- **10 protocol scenarios PASS**: valid handshake + ACK (`05000000`) + clean disconnect; invalid magic; truncated handshake; unknown message type after handshake; screenshot START/DATA/END frames without pending request; byte-by-byte fragmented handshake; concatenated handshake/unknown/disconnect; max 16-bit `dataLen` truncated frame; max-length unknown frame body; **30 concurrent handshaked connections** sending malformed/random framed messages.
- Server and real client alive after fuzzing, human still connected, `getstatus` reports `PARAZIT-Mod` / `4.0.0`, **0 bad/assert/error/overflow lines**; expected `PRZAC TCP: Invalid handshake magic` / `Unknown message type` logs only. Combined with `parazit_przac_fuzz` 5,000-stream JPEG validator and previous unauthenticated network fuzz.

## 4. Live Web Admin extended HTTPS soak (PASS)

Evidence: `build/runtime-webadmin-soak600-400/evidence/result.json`, `webadmin.log`, `audit.jsonl`, game log, and earlier 60 s staging result `build/runtime-webadmin-400/evidence/result.json`.

- Isolated HTTPS/TLS self-signed listener (`127.0.0.1:28463`), live RCON game server (`28024`), isolated copy of staging SQLite DB; **600 s soak** with 8 health workers + 4 authenticated workers, plus static asset/config/redaction/restart checks.
- **23,929 / 23,929 HTTP 200** responses: 18,169 `/healthz` + 2,880 authenticated API GET + 2,880 dashboard requests; **0 errors**; process RSS **27,452 -> 29,616 KB** (≈+2.1 MB over 10 min); plaintext rejected (`ConnectionResetError`); login 303 + Secure cookie.
- `style.css` and `app.js` HTTP 200; `/api/config` 200 and redacted; `/api/overview` contains RCON perf and redacted secret; backup `backup-1798234026754.sqlite` `quick_check=ok` (68 users); live config set `g_parazitSeasonDays=31` verified via RCON; audit lines 2; after WebAdmin restart overview 200, audit/backup/config persisted.

## 5. Discord validation status

- **PASS**: Python companion CLI loopback delivery (7 event kinds, 8 HTTP requests including 429 Retry-After then 204, forum `thread_name`, `allowed_mentions.parse=[]`, native event skipped, log secret redacted) - `build/runtime-discord-python-400/evidence/result.json`.
- **PASS (native live)**: Windows WinHTTP real forum-channel webhook delivered all 7 event kinds (10 messages, HTTP 204 attempts=1, mentions disabled, prefix `[PARAZIT 4.0.0 TEST]`, credentials removed) - `DISCORD_LIVE_VALIDATION.md`.
- **PASS (external path reachability probe)**: Python companion sent a single audit event to a deliberately invalid, non-secret `discord.com/api/webhooks/1/invalid-test-...` URL; **HTTP 404**, attempts=1 (no retry on 404), URL absent from logs - `build/runtime-discord-python-400/evidence/external-probe.json`. This confirms outbound TLS/API path and secret redaction; a **successful real external Python webhook delivery** still requires a valid credential and was not attempted.
- **NOT TESTED**: external successful Python companion delivery with a real webhook credential; Linux/macOS live libcurl loopback tests are CI PASS at `92b7942`/`452f40b`/`42a9360`.

## 6. Multi-platform and final package status

- PR #29 CI at `42a9360` (latest published docs commit): **25/25 checks PASS** (Build Documentation with warnings-as-errors, Quick Linux x64 TSan + ASan/LSan/UBSan + POSIX libcurl loopback, Quick Mixed, Multi-Platform Windows/Linux x86/i386/ARM64/musl/macOS universal/Android/WASM, glibc load checks, release package).
- Artifact verification: `build/ci-452f40b-release/` (20 files) and `build/ci-42a9360-release/` (20 files) each have matching `SHA256SUMS.txt` and all 18 ZIP archives pass `testzip()`; PK3 has **363 entries, 22 client modules (11 platforms × cgame/ui), 0 server modules, 46/46 UI files (line-ending normalized), 0 retired/forbidden assets, 0 private/runtime entries**; Full ZIP includes blank `server-private.cfg`, all platform modules and staged visual docs/images. Local Windows `verify_combat_media` byte comparison against CI LF artifacts differs only by CRLF/LF normalization on shader text (same content normalized); CI Linux verification PASS. Final staged packages (`build/release-4.0.0-final/release`, 20 files, Sphinx Documentation.zip with `images/4.0.0/*`, all SHA256SUMS verified) are recorded in `PACKAGE_CHECKSUMS.md`.
- Sphinx docs build with pinned requirements PASS locally (`-n -W`, 0 warnings); final stable/normal release build must include the new `docs/_ext/parazit_reference.py` image-copy hook and `stage_server_files.py`/`package_ci.py` visual docs packaging changes validated in CI at `42a9360`.

## 7. Campaign XP, statistics and restart persistence (PASS)

Evidence: `build/runtime-campaign-xp-400/evidence/result.json`, `server-etconsole-initial.log`, `server-etconsole.log`, `client-etconsole-initial.log`, `client-etconsole.log`, `campaign-restart-xp-restored.png`; isolated homes `server-home`/`client-home`.

- Isolated `parazit_validation` campaign (`GT_WOLF_CAMPAIGN`, gametype 4) with real ET:Legacy client and map-script objective harness; server `g_parazitPersistentStats 1`, `g_parazitRanked 1`, `g_parazitClans 1`, `g_xpSave 1`, `g_parazitMatchHistoryLimit 200`. To exercise real XP persistence the harness granted XP through the game's own `et.G_AddSkillPoints` when each objective completed (radar delivery +20, oasis guns +15, goldrush delivery +30); this is still an automated objective harness, not a human playthrough.
- Map sequence **PASS**: `radar -> oasis -> goldrush -> radar-loop` with campaign map index `0 -> 1 -> 2 -> 0`; `Exit: Wolf EndRound.` on each map, no `Timelimit hit`, no stuck state.
- XP and statistics per transition (database snapshots, `PRAGMA quick_check=ok`, schema v3):
  - Start: `xp_total=0`, `player_stats xp=0 wins=0`, `match_history=0`.
  - After radar: `xp_total=20`, `users.xp_skills` decoded CRC-valid `[20,0,0,0,0,0,0]`, `player_stats xp=2000 wins=1 play_ms=8050`, `match_history` row radar xp=2000, `season_stats S693 wins=1 xp=2000`, `player_elo 1016 (1 match)`, `clan_stats PRZ wins=1`, `player_records` row created.
  - After oasis: `xp_total=35`, decoded `[20,15,0,0,0,0,0]`, `player_stats xp=3500 wins=2`, `match_history` rows xp 2000 + 3500 (oasis), `season_stats wins=2 xp=5500`, `player_elo 1031 (2 matches)`, `clan_stats PRZ wins=2`.
  - After goldrush return to radar: `xp_total=65`, decoded `[20,15,0,0,30,0,0]`, `player_stats xp=6500 wins=3`, `match_history` rows xp 2000/3500/6500, `season_stats S693 wins=3 xp=12000`, `player_elo 1046 (3 matches)`, `clan_stats PRZ wins=3`.
- **Full server + client restart PASS**: both processes stopped, server and real client started again on the same homes/DB; client authenticated as existing user ID 1 (`GUID 72b28c98...`), `lua_camp_status` reported `connected=true team=2 health=100 xp_total=65.0`, the decoded `users.xp_skills` remained `[20,15,0,0,30,0,0]` (CRC valid), and `match_history=3`/`season_stats=1`/`player_elo=1`/`clan_stats=1` persisted with `quick_check=ok`. The restart screenshot was captured (`campaign-restart-xp-restored.png`). This validates automated campaign progression, XP persistence/restore and statistics across transitions and restart; a **manual human playthrough remains NOT TESTED**.

## 8. Loopback network impairment with latency + jitter + loss + reorder (PASS)

Evidence: `build/runtime-network-impairment-400/evidence/result.json`, `samples.jsonl`, logs and client screenshot.

- Isolated ET:Legacy server (`radar` Objective) + real graphical client through a UDP proxy; **16 Omni-Bots + 1 real client** (`clients=17 humans=1 bots=16` in perf), **270 s** total: 30 s normal + 240 s impaired both directions with **2% packet loss**, **5% reorder** (extra 40 ms), **80 ms base latency with +/-30 ms uniform jitter**.
- Result: **PASS** across all **18 samples** (15 s cadence; elapsed 271.8 s): server and client alive every sample, `[PRZ]Tester` present every sample, 16 bots observed every sample, **0 bad/error/overflow log lines**. Round end/reload occurred under the impaired link; only hitches were startup 3,725 ms and map reload 750 ms.
- Proxy counters at end: 25,776 c2s / 5,885 s2c packets, 803,782 c2s bytes / 869,427 s2c bytes; **419 c2s + 94 s2c drops**, **973 c2s + 214 s2c reorders**; measured applied latency min **50.02 ms**, avg **82.00 ms**, max **149.96 ms** across 24,955 delayed packets.
- Server private memory 258.59 -> 257.95 MB, client private 531.63 -> 535.42 MB; avg game FPS 21.1-22.2 at `server_fps=20`. WAN/external impairment remains NOT TESTED.

## 9. Python Discord companion HTTPS loopback with local CA (PASS, loopback only)

Evidence: `build/runtime-discord-https-400/evidence/result.json`, `events.jsonl`, `test-cert.pem`/`test-key.pem` (local test material under ignored `build/`).

- Loopback HTTPS mock server using a locally generated self-signed certificate (`CN=localhost`, SAN `DNS:localhost,IP:127.0.0.1`) trusted by the client via `SSL_CERT_FILE`; real `python -m services.parazit_services.discord --once` subprocess consumed 8 JSONL events (one native-marked duplicate, one partial/invalid trailing line) and delivered over HTTPS.
- **9 HTTP POSTs** (first deliberately answered `429 Retry-After: 0.1`, retried; then 204 for all), **8 unique message contents**, all `allowed_mentions.parse=[]`, forum `thread_name="[PARAZIT 4.0.0 HTTPS TEST]"`, `nativeDiscord` event skipped, partial trailing JSON ignored, webhook path token absent from process output (`log_redacts_secret=true`), process exit 0. External successful delivery to a real Discord webhook still requires a real credential and remains NOT TESTED; native Windows live delivery is separately validated.

## 10. Extended 63 Omni-Bots + 1 real client stress (PASS)

Evidence: `build/runtime-stress63-extended-400/evidence/result.json`, `samples.jsonl`, `server-etconsole.log`, `client-etconsole.log`, `stress63-extended-client.png` (932,123 bytes); isolated homes `server-home`/`client-home`; CI-validated 4.0.0 PK3 + Windows modules staged.

- Conditions: isolated ET:Legacy 2.86.2 `radar` Objective (`sv_maxclients 64`, `server_fps 20`, Omni-Bot 0.93) with **63 Omni-Bot players added after the real client joined** and **1 real ET:Legacy graphical client** (`clients=64 humans=1 bots=63 entities=558` throughout); **390 s** measurement window, 15 s sample cadence, real client routed through a UDP counting proxy (no injected faults).
- Result: **PASS** - 26 samples, server and client alive all samples, `[PRZ]Tester` present all samples, **exactly 63 bots observed in every sample** (`min=max=63`), **0 bad/error/overflow log lines**; **130 kill lines** logged. Round objective end and **automatic map reload occurred at t=241.9 s** (`reload_events` `previous_uptime 278 s -> 10 s`); the real client and all 63 bots remained connected across round end/intermission/reload and a further 157 s of play.
- Frame timing: instantaneous server FPS min **19.96** / avg **20.06** / max **21.51** across valid intervals, frame time avg **49.86 ms** / max **50.10 ms**; `avg_game_fps` **20.2-22.2** with `server_fps=20`.
- CPU/memory: server process CPU delta avg **12.07%** of one core (max **27.11%**), client avg **75.43%**; server private bytes **274.68 -> 273.37 MB** (sampled range 273.37-275.13 MB, no growth), working set 159.73 -> 119.12 MB (sampled range 119.12-169.88 MB); client private bytes **538.04 -> 537.55 MB** (sampled range 537.48-537.75 MB), working set 346.28 -> 289.14 MB.
- Network (real client through counting UDP proxy): **c2s avg 124.08 pkt/s / 3.81 KiB/s** and **s2c avg 20.22 pkt/s / 2.32 KiB/s**; totals **51,731 c2s packets (1,618,625 B)** and **8,817 s2c packets (1,274,424 B)** including connection setup.
- Hitches: only **3,227 ms** at initial map load/startup and **1,186 ms** at the round-end map reload; no steady-state hitch across the 390 s. No map-name change occurred (same `radar` reload); this run is stress capacity/stability evidence, not a replacement for the 63+1 human playthrough gate.

## Remaining external / not-tested gates

- **Linux/macOS gameplay runtime**: no local Linux/macOS machine, WSL distro or VM (local discovery: `wsl.exe -l -v` shows no installed distribution; `docker`, `qemu-system-*`, `vmrun`, `VBoxManage`, `podman` not found on PATH); CI provides cross-builds, glibc load checks, sanitizers and POSIX libcurl/discord native tests, not ET gameplay.
- **External Python Discord successful webhook delivery**: credential required; no `DISCORD`/`WEBHOOK` environment variable and no credential file in `.parazit-auto`; loopback HTTP/HTTPS full delivery, native live delivery and invalid-endpoint HTTPS reachability probe PASS.
- **Manual human objective playthrough on every campaign map**: automated objective-driven real-client/Lua map-script harness PASS; no human input session performed.
- **Dedicated heap profiler / fine-grained snapshot vs command packet attribution**: ASan/LSan CI and process private/working-set/RSS samples PASS; no heap-profiler leak-free claim. Local tools checked: Windows Performance Toolkit `wpr.exe`/`xperf.exe` exist, but `wpr -start Heap -filemode` returned `Access is denied` (privileged trace session), and `umdh.exe`, `gflags.exe`, `procdump.exe`, `drstrace.exe`, `heaptrack`, `valgrind` are unavailable.
- **Production server deployment / long production Web Admin soak / WAN fault tests**: forbidden or unavailable externally; isolated 600 s HTTPS soak, 480 s fault soak, 270 s latency+jitter+loss+reorder run and 390 s 63+1 stress PASS.
- **Windows sanitizer runtime**: Linux TSan/ASan/LSan/UBSan CI PASS; no MSVC sanitizer runtime locally.

Verdict: **4.0.0 STABLE RELEASED** (project-owner authorized 2026-12-26). All remaining external/manual gates are recorded in `KNOWN_ISSUES.md` as WAIVED BY PROJECT OWNER / NOT TESTED (not PASS); completed evidence in this report is preserved.
