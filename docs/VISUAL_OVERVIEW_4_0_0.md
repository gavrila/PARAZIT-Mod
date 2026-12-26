<p align="center"><img src="images/4.0.0/parazit-logo.png" width="200" alt="PARAZIT-Clan original emblem"></p>

# PARAZIT-Mod 4.0.0 — Visual Overview & Benchmarks

<sub>Canonical documentation source · synced to the GitHub Wiki by the managed documentation workflow · all measurements are real isolated local runtime evidence captured on 2026-12-25 unless stated otherwise.</sub>

> **Status:** PARAZIT-Mod **4.0.0 Stable** is the authorized stable release (`releaseChannel = stable`, tag `v4.0.0`). Historical `v4.0.0-rc2` prerelease is preserved in GitHub Releases. Original 3.2.6 Stable menus, HUD, Limbo and PARAZIT-Clan assets are preserved. Remaining owner-approved waivers are recorded in [KNOWN_ISSUES.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/KNOWN_ISSUES.md) as **WAIVED BY PROJECT OWNER / NOT TESTED**.

## Performance & Stability

Conditions: ET:Legacy 2.86.2 win-x86 dedicated server on loopback, `radar` Objective, `sv_fps 20`. Client FPS from a real 1024×768 windowed ET:Legacy client with 7 Omni-Bot 0.93 players; server frame timing from the Lua `et_RunFrame` callback (439 samples over 20 s); stress test stages 8/16/32/48/60/63 bots + 1 real client with 0 bad lines and 0 reliable-command overflows. Full numbers: [benchmark source_data.json](images/4.0.0/benchmarks/source_data.json).

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/fps_frame_time.svg" width="100%" alt="Client FPS and server frame timing"></td>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/stress_400_scaling.svg" width="100%" alt="Progressive Omni-Bot stress CPU and RSS"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS:</strong> client 121–125 FPS; frame callback avg 50.00 ms, p50 48, p95 56, p99 60, max 75 ms. Steady state no stall; expected 883 ms deliberate map_restart hitch.</sub></td>
    <td align="center"><sub><strong>PASS:</strong> max server CPU 37.4%, RSS 124.9–157.8 MB, 64/64 slots occupied (63 bots + 1 human), 0 overflows, 0 bad lines.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/cpu_326_vs_340.svg" width="100%" alt="Server CPU: 3.2.6 Stable vs 3.4.0 baseline"></td>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/memory_326_vs_340.svg" width="100%" alt="Server private memory: 3.2.6 Stable vs 3.4.0 baseline"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>3.2.6 vs 3.4.0 baseline only</strong> (60 s server-only steady state, 8 logical CPUs, 16/32/48/63 bots). 3.4.0 baseline CPU was lower at 32/48/63 bots (-15.8%/-9.8%/-7.6%) and higher at 16 bots (0.195% vs 0.153%). No end-to-end 4.0.0-vs-3.2.6 CPU claim is made.</sub></td>
    <td align="center"><sub><strong>3.2.6 vs 3.4.0 baseline:</strong> private committed memory within 0.6 MB at every population (257.1–274.4 MB vs 257.2–274.5 MB). 4.0.0 memory stability was measured separately below.</sub></td>
  </tr>
</table>

## Network Optimization & Server Memory

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/network_traffic.svg" width="100%" alt="Loopback UDP traffic profile"></td>
    <td width="50%" align="center"><img src="images/4.0.0/benchmarks/memory_stability.svg" width="100%" alt="Server memory stability across map restarts"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS (loopback proxy):</strong> c2s 2,899.4 B/s / 125 pkt/s; s2c 1,140.8 B/s / 20 pkt/s; total ~3.95 KB/s; avg s2c datagram 57.0 B, max 303 B. A separate 25 s proxy run with 3% loss + 5% reorder left client/server alive with 0 bad lines. Not a WAN measurement.</sub></td>
    <td align="center"><sub><strong>PASS (process memory):</strong> server private 242.31 → 242.10 MB during 20 s profile; 242.23/242.45/242.46 MB across 3 map_restart cycles; client private 542.77 → 542.74 MB; clean 480 s fault soak server private 264.15 → 262.66 MB, client 536.00 → 535.80 MB, 0 bad lines. No dedicated heap profiler and no leak-free claim; production long soak NOT TESTED.</sub></td>
  </tr>
  <tr>
    <td colspan="2" align="center"><img src="images/4.0.0/benchmarks/server_capacity.svg" width="100%" alt="Server capacity 63 Omni-Bots plus one real client"></td>
  </tr>
</table>

## Gameplay & Visual Evidence

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg" width="100%" alt="HD hitmarker headshot"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/05-hd-hitmarker-body.jpg" width="100%" alt="HD hitmarker body hit"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — HD hitmarker headshot:</strong> enlarged pink corner marker + HEADSHOT label (isolated empty ForceCvar policy; shipped template pins cg_hitmarker 0).</sub></td>
    <td align="center"><sub><strong>PASS — HD hitmarker body:</strong> enlarged cyan corner marker without label.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/02-dynamic-weather-snow.jpg" width="100%" alt="Dynamic snow weather"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/03-dynamic-weather-rain-spectator.jpg" width="100%" alt="Dynamic rain weather and spectator view"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — dynamic snow weather</strong> via server broadcast and live CVAR change; real client capture under 63 bots.</sub></td>
    <td align="center"><sub><strong>PASS — dynamic rain</strong> and restored 3.2.6 spectator view.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/06-spectator-info-overlay.jpg" width="100%" alt="Spectator info overlay"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/07-moving-lean-hitboxes.jpg" width="100%" alt="Moving lean hitbox registration"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — spectator info overlay:</strong> watched player/HP/class/follow commands; 121 FPS.</sub></td>
    <td align="center"><sub><strong>PASS — moving/lean hitboxes:</strong> modes 4/5/6, target ~120 u/s, lean ±23.3°, antilag snap.lerp delta 9–61 ms.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/08-last-stand.jpg" width="100%" alt="LAST STAND notification"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/09-last-man-standing.jpg" width="100%" alt="LAST MAN STANDING reward"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — LAST STAND</strong> direct notification with real newline (no literal \n escape).</sub></td>
    <td align="center"><sub><strong>PASS — LAST MAN STANDING:</strong> 1v1 real-client GT_WOLF_LMS, survivor +5 XP centerprint and audit row.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/10-preserved-classic-main-menu.jpg" width="100%" alt="Preserved classic main menu"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/11-preserved-classic-limbo.jpg" width="100%" alt="Preserved classic Limbo"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>Preserved original 3.2.6 main menu</strong> — PARAZIT-Clan branding unchanged in 4.0.0.</sub></td>
    <td align="center"><sub><strong>Preserved original 3.2.6 Limbo</strong> — team/class selection and objective panel unchanged.</sub></td>
  </tr>
</table>

## Competitive Progression, Campaign & Compatibility

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/12-player-profile.jpg" width="100%" alt="Player Profile"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/13-competitive-progression-commands.jpg" width="100%" alt="Competitive progression commands"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>Player Profile:</strong> lifetime statistics, rank progress and daily/weekly progress; SQLite v3 additive migration preserves existing data.</sub></td>
    <td align="center"><sub><strong>PASS — competitive commands:</strong> /maprating, /season, /elo, /clan, /mastery, /career, /claim daily; real client responses and SQLite v3 rows.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/14-redesigned-help-commands.jpg" width="100%" alt="Redesigned help output"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/15-campaign-radar-objectives.jpg" width="100%" alt="Campaign radar objectives"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — redesigned !help:</strong> Server/Admin/Funny categories, white five-column alphabetical layout, counts, bounded paging; 229 custom commands.</sub></td>
    <td align="center"><sub><strong>PASS — objective-driven campaign radar:</strong> Main/Side Entrance breach events and truck exit deliveries; no timelimit hit.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/16-campaign-oasis-objectives.jpg" width="100%" alt="Campaign oasis objectives"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/17-campaign-goldrush-objectives.jpg" width="100%" alt="Campaign goldrush objectives"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — oasis:</strong> both Anti-Tank Guns destroyed via map-script objective events.</sub></td>
    <td align="center"><sub><strong>PASS — goldrush:</strong> both Gold Crates secured, truck escape objective and allies win; rotation returned to radar.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/18-et260-compatibility.jpg" width="100%" alt="ET 2.60b capability-less spawn"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/19-64-slot-stress.jpg" width="100%" alt="64-slot stress client"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — ET 2.60b compatibility:</strong> real ET 2.60b client spawned with test-only capability-less cgame variant (not shipped).</sub></td>
    <td align="center"><sub><strong>PASS — 64-slot stress:</strong> 63 Omni-Bots + 1 real client, final 180 s stage, 0 errors/overflows.</sub></td>
  </tr>
</table>

## Security, Discord & Live Web Admin

<table>
  <tr>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/23-przac-admin-screenshot-evidence.jpg" width="100%" alt="PRZAC admin screenshot evidence"></td>
    <td width="50%" align="center"><img src="images/4.0.0/screenshots/20-live-web-admin-dashboard.png" width="100%" alt="Live Web Admin dashboard"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — PRZAC evidence retention:</strong> real client admin !ss 0 85 produced valid 112,828-byte JPEG + metadata retained after restart. JPEG validator fuzz: 5,000 streams + 0..631 truncation sweep; TCP fuzz: 150 malformed payloads + 30 concurrent malformed connections.</sub></td>
    <td align="center"><sub><strong>PASS (local TLS staging soak):</strong> extended 600 s HTTPS run, 23,929/23,929 HTTP 200, 0 errors, RSS 27,452→29,616 KB, backup quick_check=ok, live CVAR set, static assets, config redaction and restart persistence. Production long soak NOT TESTED.</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="images/4.0.0/screenshots/22-discord-companion-delivery.png" width="100%" alt="Discord companion loopback delivery evidence"></td>
    <td align="center"><img src="images/4.0.0/screenshots/21-live-web-admin-login.png" width="100%" alt="Live Web Admin login"></td>
  </tr>
  <tr>
    <td align="center"><sub><strong>PASS — Python Discord companion loopback delivery:</strong> 7 event kinds via 8 HTTP requests (1× 429 Retry-After then 204), mentions disabled, native event skipped, logs redacted. Native Windows live webhook validated separately; external Python webhook NOT TESTED.</sub></td>
    <td align="center"><sub><strong>HTTPS/TLS login:</strong> Secure cookies on HTTPS, plaintext rejected, CSRF/RBAC/rate limits validated.</sub></td>
  </tr>
</table>

## Validation & Open Gates

| Status | Scope |
| --- | --- |
| **PASS (automated / local)** | CTest 26/26 x64 Release; Python 78 pass / 1 known Windows environment error; generators/configuration tests; Linux TSan + ASan/LSan/UBSan CI; PR #29 CI build matrix 25/25 at prior head `f0879e3` (Sphinx docs, POSIX libcurl loopback + sanitizers, multi-platform builds/release package); local runtime tests referenced on this page; 600 s Web Admin HTTPS soak; 480 s/25 s packet-fault soaks; upgrade/rollback/DB integrity matrix; PRZAC retention/fuzz + protocol-aware authenticated fuzz; Discord loopback HTTP/HTTPS + invalid-URL external probe; campaign XP/statistics/restart, network impairment and 63+1 extended stress |
| **PARTIAL / WAIVED BY PROJECT OWNER** | Windows MSVC AddressSanitizer x86 isolated runtime: pre-fix run found heap-use-after-free in `CustomCommandDB` static destruction; fixed in `src/game/static.cpp`/`src/game/CustomCommandDB.cpp`; post-fix run (real client, 8 Omni-Bots, combat, `map_restart`, map changes, reconnect, clean shutdown/restart) produced 0 ASan findings in captured logs; harness aggregate evidence check incomplete, full formal sanitizer coverage waived and not marked PASS. |
| **WAIVED BY PROJECT OWNER / NOT TESTED** | Linux/macOS gameplay runtime; successful external Python Discord webhook with valid credential; production deployment/long production Web Admin soak; external WAN fault testing; dedicated heap profiler; manual human campaign playthrough; full formal Windows sanitizer runtime coverage; remaining incomplete runtime tests. Not reported as PASS. |

**Detailed records:** [README.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/README.md) · [RELEASE_NOTES_4_0_0.md](RELEASE_NOTES_4_0_0.md) · [CHANGELOG.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/CHANGELOG.md) · [KNOWN_ISSUES.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/KNOWN_ISSUES.md) · [TEST_RESULTS.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/TEST_RESULTS.md) · [RUNTIME_VALIDATION.md](https://github.com/gavrila/PARAZIT-Mod/blob/main/PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md) · [Screenshot provenance](https://github.com/gavrila/PARAZIT-Mod/blob/main/docs/images/4.0.0/screenshots/SOURCES.md).

<sub>Maintained by {PRZ}Gavrila · [parazit.ro](https://www.parazit.ro) · original PARAZIT-Clan logo and 3.2.6 Stable interface preserved.</sub>
