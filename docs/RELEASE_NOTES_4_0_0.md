# PARAZIT-Mod 4.0.0 - Release Notes (Stable)

<p align="center"><img src="images/4.0.0/parazit-logo.png" width="190" alt="PARAZIT-Clan original emblem"></p>

> **Publication status:** PARAZIT-Mod **4.0.0 Stable** is the stable release; original **3.2.6 Stable** remains preserved and untouched. The historical `v4.0.0-rc2` prerelease is preserved in GitHub Releases. Project-owner-authorized waivers are recorded in [KNOWN_ISSUES.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/KNOWN_ISSUES.md) as **WAIVED BY PROJECT OWNER / NOT TESTED** (never marked as PASS).

**Downloads:** [v4.0.0 Stable assets](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0) · [3.2.6 Stable](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v3.2.6) · [Package checksums](https://github.com/gavrila/PARAZIT-Mod/blob/main/PARAZIT-4.0.0-Development-Reports/PACKAGE_CHECKSUMS.md) · [Full visual overview](VISUAL_OVERVIEW_4_0_0.md) · [README](https://github.com/gavrila/PARAZIT-Mod/blob/main/README.md) · [CHANGELOG](https://github.com/gavrila/PARAZIT-Mod/blob/main/CHANGELOG.md) · historical [v4.0.0-rc2 prerelease](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0-rc2)

## What's new

- **Gameplay & HUD (3.5.0):** configurable HD hitmarker size/thickness and optional headshot label, spectator info overlay, dynamic server-broadcast rain/snow weather, LAST STAND notification fix, Last Man Standing survivor reward, destructible props, configurable assist/killstreak/squad XP, smart balance, map ratings, `parazit_perf`, `parazit_configcheck`.
- **Competitive progression (3.6.0, SQLite schema v3 additive):** seasons and season leaderboard, ELO/ranked with K-factor/ranks, clans, weapon mastery, career profile, idempotent daily/weekly reward claims, structured admin audit. Existing players/stats/profiles/achievements/history/bans are preserved.
- **Management & services (3.7.0):** native asynchronous Discord webhook queue (allowlist, mention suppression, rate-limit, retries/`Retry-After`, forum `thread_name`, prefix), Python companion Discord/RCON/watchdog services, Live Web Admin with optional HTTPS/TLS ≥1.2, RBAC/sessions/CSRF/XSS/SQLi/rate-limit protections, backups/restore and audit, RCON helper commands, structured JSONL event/audit/perf logs.
- **Stability & security:** NCS/XCS opt-in acknowledged transport, `tinfo2` chunking with legacy fallback, reliable-command overflow protection, SQLite indexes/transactions, PRZAC evidence/log retention, JPEG structural fuzzing and malformed-network resilience, Discord transport audit fixes (WinHTTP header sizing, cancellation, UTF-8 truncation, synchronized config, absolute retry deadlines).
- **Compatibility:** original 3.2.6 Stable menus, HUD, Limbo, vote screens, Key Bindings and PARAZIT-Clan branding are preserved unchanged; withdrawn arsenal assets are not present.

## Measured performance & stability (real local evidence)

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/fps_frame_time.svg" width="100%" alt="Client FPS and server frame timing"></td>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/network_traffic.svg" width="100%" alt="Loopback network traffic profile"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS:</strong> ET:Legacy 2.86.2, radar Objective, real client 1024×768 + 7 Omni-Bots on loopback: 121–125 FPS; 439 frame-callback samples over 20 s, avg 50.00 ms, p95 56 ms, p99 60 ms, max 75 ms at sv_fps 20.</sub></td>
    <td align="center"><sub><strong>PASS (loopback UDP proxy):</strong> c2s 2,899.4 B/s / 125 pkt/s; s2c 1,140.8 B/s / 20 pkt/s; avg s2c packet 57.0 B, max 303 B. Separate 25 s proxy run with 3% loss + 5% reorder: client/server alive, 0 bad lines.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/stress_400_scaling.svg" width="100%" alt="Progressive Omni-Bot stress"></td>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/memory_stability.svg" width="100%" alt="Memory stability across map restarts"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS:</strong> 8/16/32/48/60/63 bots + 1 real client (final stage 180 s): 64/64 slots, 0 overflows, 0 bad lines, max CPU 37.4%, RSS 124.9–157.8 MB; one expected 883 ms map_restart hitch.</sub></td>
    <td align="center"><sub><strong>PASS (process memory):</strong> server private 242.31 → 242.10 MB over 20 s profile; 242.23/242.45/242.46 MB across 3 map_restart cycles; client private stable 542.77 → 542.74 MB. No heap-profiler / leak-free claim.</sub></td>
  </tr>
</table>

**3.2.6 comparison:** the [CPU](images/4.0.0/benchmarks/cpu_326_vs_340.svg) and [private-memory](images/4.0.0/benchmarks/memory_326_vs_340.svg) charts compare 3.2.6 Stable with the 3.4.0 baseline under identical 60 s server-only steady-state runs (16/32/48/63 bots). 3.4.0 baseline CPU was 15.8%/9.8%/7.6% lower at 32/48/63 bots and higher at 16 bots; memory stayed within 0.6 MB at every population. No 4.0.0-vs-3.2.6 end-to-end claim is made where matching measurements do not exist. All conditions and numbers: [benchmark source_data.json](images/4.0.0/benchmarks/source_data.json).

## Authentic in-game screenshots & service evidence

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg" width="100%" alt="HD hitmarker headshot"><br><sub><strong>PASS</strong> — HD hitmarker headshot marker + label (isolated empty ForceCvar policy; shipped template pins cg_hitmarker 0).</sub></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/02-dynamic-weather-snow.jpg" width="100%" alt="Dynamic snow weather"><br><sub><strong>PASS</strong> — dynamic server-broadcast snow weather under load.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/07-moving-lean-hitboxes.jpg" width="100%" alt="Moving lean hitbox registration"><br><sub><strong>PASS</strong> — moving/lean hit registration, modes 4/5/6 with antilag snapshots.</sub></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/12-player-profile.jpg" width="100%" alt="Player Profile"><br><sub><strong>Player Profile</strong> — lifetime statistics, rank progress and SQLite v3 data.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/20-live-web-admin-dashboard.png" width="100%" alt="Live Web Admin dashboard"><br><sub><strong>PASS (local staging)</strong> — Live Web Admin dashboard; 60 s and 600 s HTTPS soaks (23,929/23,929 HTTP 200, 0 errors in extended run), verified backup, restart persistence.</sub></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/22-discord-companion-delivery.png" width="100%" alt="Discord companion delivery evidence"><br><sub><strong>PASS (loopback)</strong> — Python companion CLI delivered 7 event kinds via 8 HTTP requests (1× 429 Retry-After retry); mentions disabled; secret redacted. Invalid-URL external HTTPS probe got HTTP 404 with URL redacted; successful external Python webhook NOT TESTED.</sub></td>
  </tr>
</table>

Complete gallery: [README In-game Screenshot Gallery](https://github.com/gavrila/PARAZIT-Mod/blob/main/README.md#in-game-screenshot-gallery) · [Visual overview](VISUAL_OVERVIEW_4_0_0.md) · [Screenshot provenance](https://github.com/gavrila/PARAZIT-Mod/blob/main/docs/images/4.0.0/screenshots/SOURCES.md).

## Validation status — PASS vs incomplete

| Status | Scope |
| --- | --- |
| **PASS** | GitHub Actions PR #29 CI matrix (25/25 checks at prior validated head `f0879e3`; Sphinx docs, Quick Linux + TSan + ASan/LSan/UBSan + POSIX libcurl loopback, Quick Mixed, Multi-Platform builds, release package); Windows MSVC x64 Release CTest 26/26; Python discovery 78 pass / 1 known Windows environment error; configuration generators and release checks; UI 7/7 preserved; PK3/ZIP integrity and secret scan; Linux TSan and ASan/LSan/UBSan CI; 600 s Web Admin HTTPS soak; 480 s packet-fault soak; upgrade/rollback/DB matrix; PRZAC protocol-aware authenticated fuzz; campaign XP/statistics/restart; network impairment and 63+1 extended stress; local runtime evidence in the reports |
| **PASS (authorized live validation)** | Native Windows Discord delivery to a real forum-channel webhook: all 7 event kinds, 10 messages, HTTP 204 attempts=1, mentions disabled, prefix `[PARAZIT 4.0.0 TEST]`, credentials removed ([DISCORD_LIVE_VALIDATION.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/DISCORD_LIVE_VALIDATION.md)) |
| **PARTIAL / WAIVED BY PROJECT OWNER (Windows MSVC ASan runtime)** | Pre-fix isolated MSVC AddressSanitizer run exposed a heap-use-after-free in `CustomCommandDB::~CustomCommandDB()` (`cmd::registry` destroyed before `customCommandDB`); fixed in `src/game/static.cpp`/`src/game/CustomCommandDB.cpp`; post-fix isolated ET:Legacy runtime with real client, 8 Omni-Bots, combat, `map_restart`, `oasis`/`goldrush` map changes, reconnect, clean RCON shutdown and restart with existing DB produced 0 AddressSanitizer findings in captured logs (`build/runtime-asan-runtime-400/evidence/result.json`). Harness aggregate evidence check remained incomplete (module enumeration empty), so full formal sanitizer coverage is waived by the project owner, not marked PASS. Sanitizer binaries excluded from release packages. |
| **WAIVED BY PROJECT OWNER / NOT TESTED** | Linux/macOS gameplay runtime; successful external Python companion Discord webhook with a valid credential (loopback HTTP/HTTPS + native live + invalid-URL HTTPS probe PASS); production deployment/long production Web Admin soak; external WAN fault testing; dedicated heap profiler / leak-free proof; snapshot-vs-command and bot-internal fine timing; manual human objective playthrough on every campaign map; full formal Windows runtime sanitizer coverage; any remaining incomplete runtime tests. Not reported as PASS. |

## Upgrade / install notes

1. Back up SQLite databases, `server-private.cfg`, PRZAC files and custom map rotation before upgrading.
2. Keep private settings local; the release packages include blank credential templates only and no webhook tokens or passwords.
3. First 4.0.0 start migrates the database additively to schema v3 and keeps a verified backup snapshot; confirm `PRAGMA quick_check` afterward.
4. Use the same version on server and clients. The original 3.2.6 Stable client explicitly disconnects from 3.4.0/4.0.0 servers via the Version Mismatch guard; ET 2.60b uses the capability-less fallback, validated with a test-only cgame variant (not shipped).
5. 4.0.0 Stable is authorized; back up production data, verify the published `SHA256SUMS.txt`, keep private credentials local and preserve 3.2.6 Stable if you need the previous line.

<sub>Maintained by {PRZ}Gavrila · [parazit.ro](https://www.parazit.ro) · 4.0.0 Stable released; 3.2.6 Stable remains preserved and untouched.</sub>
