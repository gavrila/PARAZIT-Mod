<p align="center">
  <img src="docs/images/4.0.0/parazit-logo.png" width="230" alt="PARAZIT-Clan original emblem">
</p>

<h1 align="center">PARAZIT-Mod</h1>

<p align="center">
  <strong>Wolfenstein: Enemy Territory mod · PARAZIT-Clan identity · built for 64-player servers</strong><br>
  <sub>Original 3.2.6 Stable menus and interface preserved · gameplay, competitive, security and server-management systems extended through 4.1.0</sub>
</p>

<p align="center">
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases"><img src="https://img.shields.io/github/v/release/gavrila/PARAZIT-Mod?label=version&color=ffc857" alt="Latest version badge"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/actions/workflows/build-multiplatform.yml"><img src="https://img.shields.io/github/actions/workflow/status/gavrila/PARAZIT-Mod/build-multiplatform.yml?branch=main&label=build&color=57d68d" alt="Build status badge"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/latest"><img src="https://img.shields.io/badge/download-latest%20release-orange" alt="Download badge"></a>
  <img src="https://img.shields.io/badge/license-Apache%202.0%20%2F%20CC%20BY%204.0-blue" alt="License badge">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-Windows%20x86%20%7C%20x64-0078d4" alt="Windows platforms">
  <img src="https://img.shields.io/badge/platform-Linux%20x86%20%7C%20x64%20%7C%20ARM64-f6c343" alt="Linux platforms">
  <img src="https://img.shields.io/badge/platform-macOS%20Intel%20%7C%20Apple%20Silicon-lightgrey" alt="macOS platforms">
  <img src="https://img.shields.io/badge/platform-Android%20arm64%20%7C%20x86%20%7C%20x64-3ddc84" alt="Android platforms">
  <img src="https://img.shields.io/badge/platform-WebAssembly%20cgame%20%7C%20ui%20%7C%20game-654ff0" alt="WebAssembly platforms">
</p>

> **Release status (2026-12-27):** PARAZIT-Mod **4.0.5 Stable** is the current stable release line (`releaseChannel = stable`, [tag `v4.0.5`](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.5)): Advanced Multilingual Funny Bot AI with 2400 messages (2000 obscene), 16 personalities, individual memory/rivalries/emotions, 400 interactive contextual conversations, 119 colored names, safe public commands/sounds, Gavrila Sounds #1/#2/#3 voice menus and repaired Play Dead. The **4.0.0 Stable** release remains available and the original **3.2.6 Stable** release and production server remain untouched. In 4.1.0, 44 of the 46 3.2.6 UI files remain byte-identical; only `parazit_display.menu` and `parazit_keys.menu` gained additive, optional assistant controls. Physical i7-3770 validation remains pending (manual scripts in `deploy/physical-validation/`, see `PHYSICAL_SERVER_VALIDATION.md`). Evidence and limitations are in [TEST_REPORT_4.0.5.md](TEST_REPORT_4.0.5.md), [STATUS_4.0.5.md](STATUS_4.0.5.md) and [docs/FUNNY_BOT.md](docs/FUNNY_BOT.md).

> **4.1.0 — Advanced Human-Like AI:** local CPU-only llama.cpp/Qwen2.5 runtime, optional loopback Ollama fallback, private verified Game Assistant routes (`!ai`, `!ask`, `!aihelp`, `!aicvar`, `!aibind`, `!aiconfig`, `!aiobjective`, `!aimap`, `!aifunny`), top-right auto-hiding assistant HUD with 0.70 server-controlled scale, free-form local Hybrid AI chat (`g_parazitAIChat`, Ollama primary + llama.cpp alternative, player memory, calculator, language detection, bounded async routing; see `docs/AI_HYBRID.md`) with configurable llama.cpp port (`g_parazitAILlamaPort`, shipped 11434 for physical `parazit.ro`) and backend auto-detection plus optional ambient AI Funny Bot chat (`g_parazitFunnyBotAIChat`), 20 independently configurable deterministic human-like AI extensions, and source-generated multilingual knowledge base. The public configuration was rebuilt into 80 documented sections with automated CVAR audit. See [AI Assistant](docs/AI_ASSISTANT.md), [Ollama](docs/AI_OLLAMA.md), [Human AI](docs/HUMAN_AI.md), [runtime](docs/AI_RUNTIME.md) and [Windows validation](docs/development/4.1.0-windows-validation.md). The 4.0.5 Stable release remains the published baseline until the 4.1.0 release gate is complete.

> **4.0.4 Experimental:** Historical checkpoint for contextual Funny Bot chat, personalities, idle gestures and public sound effects (superseded by 4.0.5). See the [4.0.4 checkpoint](docs/development/4.0.4-status.md).

**Quick links:** [What's New in 4.1.0](#whats-new-in-parazit-mod-410) · [What's New in 4.0.5](#whats-new-in-parazit-mod-405) · [Performance & Stability](#performance--stability) · [Network Optimization](#network-optimization) · [Server Memory Stability](#server-memory-stability) · [Security & PRZAC Protection](#security--przac-protection) · [Gameplay Features](#gameplay-features) · [Player Progression & Competitive Systems](#player-progression--competitive-systems) · [Discord Integration](#discord-integration) · [Live Web Admin](#live-web-admin) · [In-game Screenshot Gallery](#in-game-screenshot-gallery) · [Multi-Platform Compatibility](#multi-platform-compatibility) · [Downloads & Documentation](#downloads--documentation)

---

## What's New in PARAZIT-Mod 4.1.0

PARAZIT-Mod 4.1.0 is the **Advanced Human-Like AI** release. It keeps the
4.0.5 Funny Bot chat/audio/commands and all prior gameplay systems, media
packages and platforms, and adds optional local AI infrastructure plus
deterministic, independently switchable extensions.

| Area | Highlights in 4.1.0 |
| --- | --- |
| **Local AI runtime** | Pinned llama.cpp b6000 / Qwen2.5-1.5B-Instruct Q4_K_M, CPU-only AVX baseline for Intel Ivy Bridge / i7-3770 (no AVX2/FMA/F16C/BMI2/AVX512 requirement), loopback-only `127.0.0.1:8089`, portable Windows/Debian CLI, exact GGUF size/SHA-256 verification, bounded async queue, timeout, cancellation and fail-closed behavior. See [docs/AI_RUNTIME.md](docs/AI_RUNTIME.md). |
| **Game Assistant** | Private read-only chat routes `!ai`, `!ask`, `!aihelp`, `!aicvar`, `!aibind`, `!aiconfig`, `!aiobjective`, `!aimap`, `!aifunny` in EN/RO/HU/PL; real own-team objective progress; source-generated help catalog with over 1,100 verified entries built from public CVAR registrations, templates, bindings, commands sample, map scripts, README/docs/Wiki metadata and version. No free-form model chat or command execution. See [docs/AI_ASSISTANT.md](docs/AI_ASSISTANT.md). |
| **Optional Ollama fallback** | Loopback-only `127.0.0.1:11434` constrained A-F selection fallback after llama.cpp failure; availability detection, 30 s retry/reconnect, cache, rate limit, timeout and fail-closed behavior; configured by `g_parazitAIOllama` and `g_parazitAIOllamaModel`. See [docs/AI_OLLAMA.md](docs/AI_OLLAMA.md). |
| **20 human-like systems** | Individual bounded traits, human-like gameplay variation, dynamic emotions, memory/rivalries, tactical commander, natural conversation prompts, player recognition, arguments/drama, dynamic allowlisted sound selection, Game Assistant, match commentator, intermission show, human reactions, local learning/adaptation, dynamic challenges, human habits, personality evolution, AI player profile, admin status controls and match story; each independently switchable by CVAR. See [docs/HUMAN_AI.md](docs/HUMAN_AI.md). |
| **Assistant HUD** | `cg_parazitAIAssistantHUD` client preference, Display > Combat HUD checkbox and right-stack card gated by server `parazit_aiAssistant` state (off/help/online); private `messagemodeai` input via Key Bindings (unassigned by default). The approved distressed wordmark texture remains pending; colored title text fallback is shipped. |
| **Configuration and docs** | New server CVARs, public `parazit.cfg` template, generated server/client CVAR references, CVAR history, regeneration scripts, knowledge generator, Wiki mappings and AI/upgrade/troubleshooting documentation. Compiled defaults stay off; the public template opts in. |
| **Validation** | Windows x64 real llama.cpp/Qwen runtime, 1/2/4-thread benchmarks, fault recovery, WinHTTP/Ollama mock tests, x86/x64 module builds and CTest 39/39, and a final 904.4 s isolated ET 2.60b run with 12 bots (6/6), real client, two map transitions, AIHuman 20/20, primary model restart/recovery and HUD screenshots. Mandatory audio/full-visual, wordmark texture and physical Debian/i7-3770 game-runtime gates remain open, so 4.1.0 stays experimental. Full evidence and limitations: [docs/development/4.1.0-windows-validation.md](docs/development/4.1.0-windows-validation.md). |

Unrestricted model chat is intentionally not exposed: the pinned small model
failed free-form Romanian/Hungarian naturalness and invented game facts in
Windows validation. The assistant therefore uses verified local facts and
constrained selection only; deterministic fallback works without any model.

---

## What's New in PARAZIT-Mod 4.0.5

PARAZIT-Mod 4.0.5 is the **Advanced Multilingual Funny Bot AI** release. It keeps the original 3.2.6 Stable menus/UI/assets and all 4.0.0 features, and expands the optional Omni-Bot Funny Bot AI without modifying bot aim, navigation, target selection, weapons or gameplay rewards.

| Area | Highlights in 4.0.5 |
| --- | --- |
| **Message database** | 2400 original distinct ASCII messages: 100 clean + 250 mild + 250 strong per language for English, Romanian, Hungarian and Polish (2000 obscene total), with ASCII transliteration for ET font compatibility; balanced event categories and 400 interactive conversation scripts (2-3 lines, 832 scripted lines) with Medic/Ammo/Artillery/Death/Objective contexts. |
| **Behavior and personalization** | 16 nickname-based personalities, per-bot memory (recent victims/killers, nemeses, rivalries with grudge hostility, `RIVAL_KILL`), six emotions that bias chance/category (`g_parazitFunnyBotMemory`/`g_parazitFunnyBotEmotions`), shuffle-bag rotation with global recent-history and cross-map continuation, contextual same-language bot conversations with natural pauses, 119 original ET-colored names (unique after color stripping), ET chat colors. |
| **Events and integration** | Event-based reactions for kills, headshots, knife, revenge, rival kills, first blood, bounty, multikills, streaks, serial victims, epic fails, karma, distance, all explosive weapons, revives, medic/ammo voice requests, objectives (pickup/capture/destruction), Play Dead, dance, map start/end, victory/defeat/intermission and bot-to-bot conversations. |
| **Commands, sounds and Play Dead** | Safe public `commands.db` integration (for example `!dada` after a human kills a bot) with all 122 eligible public commands from 122 loaded rows, ordered multi-instruction execution with ET colors/shortcuts and per-instruction diagnostics; all 57 Gavrila (Sounds) #1/#2/#3 voice-menu entries across six submenus usable by bots; repaired server-authoritative Play Dead animation/recovery for players and bots; external media packages `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` shipped separately and unchanged. |
| **Safety, anti-spam and diagnostics** | Per-bot and global cooldowns, sliding minute cap, event priorities, bounded sound cache, mute/ignore checks, no admin/RCON execution, positive-epoch NCS sound synchronization with a sync-pending gate, `parazit_funnybot_status`, structured debug levels, opt-in client sound diagnostics (`cg_parazitSoundDebug`, default `0`), and 8 ready server configuration examples. |

New server CVARs are documented in [docs/FUNNY_BOT.md](docs/FUNNY_BOT.md), the generated [server CVAR reference](docs/SERVER_CVARS.md), [server setup](docs/SERVER_SETUP.md) and [parazit.cfg](parazit/parazit.cfg). The 119 colored names are listed in [4.0.5 Funny Bot names](docs/development/4.0.5-funny-bot-names.md). Material limitations are explicit: a 2026-12-27 audit of all 22 local PK3/ZIP archives found 36 of the 57 Gavrila-referenced WAV paths in unchanged `z_prz_2027_sound.pk3` and 21 exact paths absent everywhere (`g12`/`sound/emtcustom/12.wav`, `08-2`/`sound/emtcustom/way.wav`, and all 19 category #3 paths); those 21 keep their `.voice` chat text, audible playback is **NOT TESTED**, and no media package was modified, no asset fabricated/remapped, and none bundled into the official PK3. A source/history audit confirms `BANANA_TRAP` and `GHOST_MODE` are reserved identifiers only (mapped to the Emote category in `parazit_funny_messages.h`, no trigger call site or mechanic, never emitted); retired legacy `PANZERSCHRECK`/`BAZOOKA` event mappings only fire if those MOD identifiers are reported.

---

## What's New in PARAZIT-Mod 4.0.0

PARAZIT-Mod 4.0.0 integrates the **3.5.0 gameplay and performance options**, **3.6.0 SQLite schema-v3 competitive/progression systems** and **3.7.0 management services** (native Discord, Python companion, Live Web Admin, RCON helpers, watchdog and structured logs) on top of the 3.4.0 fixes. The original **3.2.6 Stable menus, HUD, Limbo, vote screens, binds, fonts, colors, textures and PARAZIT-Clan branding** remain unchanged.

| Area | Highlights in 4.0.0 |
| --- | --- |
| **Gameplay & HUD** | Configurable HD hitmarker size/thickness and optional headshot label, spectator info overlay, server-broadcast dynamic rain/snow weather, LAST STAND notification fix, Last Man Standing survivor reward, destructible props, smart balance, map ratings, `parazit_perf`, `parazit_configcheck` |
| **Competitive & progression** | SQLite schema v3 additive migration, seasons and season leaderboard, ELO/ranked with K-factor and ranks, clans, weapon mastery, career profile, idempotent daily/weekly reward claims, structured admin audit |
| **Transport & stability** | NCS/XCS opt-in acknowledged transport, `tinfo2` chunking with legacy fallback, reliable-command overflow protection, hitbox/antilag fixes, Omni-Bot lifecycle hardening, SQLite indexes and transaction optimisations |
| **Squads & communication** | `commands.db` shortcut expansion with player context, redesigned categorized `!help`, configurable notifications, Discord native queue with allowlist/rate-limit/retry/`Retry-After`, Python companion CLI delivery |
| **Security & administration** | PRZAC rule/evidence retention, malformed-network resilience, JPEG structural fuzzing, Live Web Admin with HTTPS/TLS, RBAC, sessions, CSRF, backup/verify and audit, RCON helpers, watchdog recovery, JSONL logs |

Detailed engineering records: [IMPLEMENTATION_REPORT.md](PARAZIT-4.0.0-Development-Reports/IMPLEMENTATION_REPORT.md) · [RUNTIME_VALIDATION.md](PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md) · [CHANGELOG.md](CHANGELOG.md) · [ROADMAP_FEATURES.md](docs/ROADMAP_FEATURES.md) · [SERVER_MANAGEMENT.md](docs/SERVER_MANAGEMENT.md).

---

## Performance & Stability

These charts use **only measured data** captured on an isolated local ET:Legacy 2.86.2 win-x86 dedicated server on loopback. No production server or external clients were used. The complete source numbers and exact test conditions are in [`docs/images/4.0.0/benchmarks/source_data.json`](docs/images/4.0.0/benchmarks/source_data.json), and the generator is [`build-tools/generate_40_benchmark_charts.py`](build-tools/generate_40_benchmark_charts.py).

<br>
<p align="center">
  <img src="docs/images/4.0.0/benchmarks/fps_frame_time.svg" width="100%" alt="PARAZIT-Mod 4.0.0 client FPS and server frame timing chart">
</p>

**Measured 4.0.0 conditions:** ET:Legacy 2.86.2 win-x86, `radar` Objective, real ET:Legacy client at 1024×768 windowed, 7 Omni-Bot 0.93 players on loopback. Client HUD capture read **121 FPS** at match HUD and **125 FPS** at peak (`com_maxfps 125`). Server Lua `et_RunFrame` callback collected **439 samples over 20 s**: average **50.00 ms**, min **30 ms**, p50 **48 ms**, p95 **56 ms**, p99 **60 ms**, max **75 ms** at `sv_fps 20` (average game FPS 21.0–21.5/s). **PASS** for this measured local window; no steady-state stall observed. A deliberate `map_restart` under 32 bots produced the expected **883 ms** world-load hitch; no steady gameplay hitch was observed. Dedicated heap profiling and production long-duration soaks remain **NOT TESTED**.

<br>
<p align="center">
  <img src="docs/images/4.0.0/benchmarks/stress_400_scaling.svg" width="100%" alt="PARAZIT-Mod 4.0.0 progressive Omni-Bot stress CPU and RSS chart">
</p>

**Progressive stress conditions:** isolated `radar` Objective server, stages at **8 / 16 / 32 / 48 / 60 / 63 bots + 1 real client** (35 s per stage; 32-bot stage 45 s including deliberate `map_restart`; final 63 bots + real client 180 s). **PASS:** exact target populations observed, **0 reliable-command overflows**, **0 bad log lines**, max server CPU **37.4%**, server RSS **124.9–157.8 MB**, minimum average game FPS **20.1/s** at `sv_fps 20`; all 64 slots were occupied in the final stage (server appends `No free slots!` for a 64th pure server-only bot request — accepted capacity is 63 Omni-Bots + 1 human, with no engine limit changes).

### 3.2.6 Stable comparison (measured baseline)

The following two charts compare **3.2.6 Stable** with the **3.4.0 baseline** on identical 60 s server-only steady-state runs (same 8-logical-CPU Windows host, `radar` Objective, `sv_maxclients 64`, PRZAC enabled, identical Omni-Bot files and bot commands, no client). They are the comparable 3.2.6 baseline measurements; 4.0.0 adds the 3.5.0–3.7.0 feature set and was measured separately in the charts above. No end-to-end 4.0.0-vs-3.2.6 claim is made where a matching measurement does not exist.

<br>
<p align="center">
  <img src="docs/images/4.0.0/benchmarks/cpu_326_vs_340.svg" width="100%" alt="Server CPU comparison: 3.2.6 Stable versus 3.4.0 baseline">
</p>

<br>
<p align="center">
  <img src="docs/images/4.0.0/benchmarks/memory_326_vs_340.svg" width="100%" alt="Server private memory comparison: 3.2.6 Stable versus 3.4.0 baseline">
</p>

**Baseline comparison reading:** at 16 bots the 3.4.0 baseline CPU sample was 0.195% vs 0.153% for 3.2.6; at 32/48/63 bots it was lower by **15.8% / 9.8% / 7.6%** (0.621 vs 0.738, 1.375 vs 1.525, 2.801 vs 3.031 CPU-percent of 8 logical cores). Private committed memory was effectively identical within **0.6 MB** at every population (257.1–274.4 MB for 3.4.0 baseline vs 257.2–274.5 MB for 3.2.6). These are measured 3.2.6-vs-3.4.0 comparisons only.

### Validation status — PASS vs incomplete

| Status | Evidence at the recorded local head |
| --- | --- |
| **PASS** | GitHub Actions PR #29 CI matrix (25/25 checks at the prior validated head `f0879e3`: Build Documentation with warnings-as-errors, Quick Linux 64-bit with TSan + ASan/LSan/UBSan + native POSIX libcurl loopback, Quick Mixed Platforms, Multi-Platform Windows/Linux/i386/ARM64/musl/macOS universal/Android/WASM, glibc load checks, release package); Windows MSVC x64 Release CTest 26/26; Python discovery 78 pass / 1 known Windows environment error (79 total; `crash_supervisor_test.py`: `systemd-analyze` missing); generators (453 server CVARs / 401 configurable, 534 client registrations, 87 PRZAC rules, 1564 history records); UI 7/7; PK3/ZIP integrity; Linux TSan + ASan/LSan/UBSan CI; final `v4.0.0` release packages and checksums are built and verified by the official Build and Release workflow |
| **PASS (local runtime evidence, 2026-12-25/26)** | Client 121-125 FPS; server frame p95 56 ms / p99 60 ms; progressive stress 64/64 clients; UDP loopback traffic profile; memory stability across 3 `map_restart` cycles; 480 s clean soak with 30 Omni-Bots + 1 real client through 3% loss / 5% reorder / 40 ms faults, round end + map reload under faults, 0 bad lines; hitbox moving/lean modes 4/5/6; manual weapon-fire destructible prop; ET 2.60b capability-less spawn; objective-driven campaign `radar -> oasis -> goldrush -> radar`; hitmarker/headshot/spectator visuals; PRZAC retention + malformed network fuzz + protocol-aware authenticated PRZAC fuzz; PRZAC screenshot evidence retention; Live Web Admin 600 s HTTPS soak (23,929/23,929 HTTP 200, 0 errors); Discord Python CLI loopback HTTP/HTTPS delivery + invalid-URL external HTTPS probe; upgrade/rollback/DB integrity matrix; campaign XP/statistics/restart persistence; latency+jitter+loss+reorder impairment; 390 s 63 Omni-Bots + 1 real client stress |
| **PARTIAL / WAIVED BY PROJECT OWNER** | Windows MSVC AddressSanitizer isolated runtime: pre-fix run found a heap-use-after-free in `CustomCommandDB` static destruction (`cmd::registry` destroyed before `customCommandDB`); fixed in `src/game/static.cpp` and `src/game/CustomCommandDB.cpp`; post-fix isolated runtime (real client, 8 Omni-Bots, combat, `map_restart`, `oasis`/`goldrush` map changes, reconnect, clean RCON shutdown/restart with existing DB) produced 0 AddressSanitizer findings in captured logs (`build/runtime-asan-runtime-400/evidence/result.json`). Harness aggregate evidence check remained incomplete (module enumeration output empty; missing log markers), so full formal sanitizer coverage is waived by the project owner and not claimed as PASS. Sanitizer binaries/PDBs excluded from release packages. |
| **WAIVED BY PROJECT OWNER / NOT TESTED** | Linux/macOS gameplay runtime; successful external Python Discord webhook delivery with a real credential (loopback + native live + invalid-URL HTTPS probe PASS); production deployment/long production Web Admin soak; external WAN fault testing; dedicated heap profiler / leak-free proof; fine-grained snapshot-vs-command and bot-internal timing; manual human objective playthrough on every campaign map; full formal Windows runtime sanitizer coverage; any remaining incomplete runtime tests. These are waived by the project owner and are not reported as PASS. |

See [KNOWN_ISSUES.md](KNOWN_ISSUES.md), [TEST_RESULTS.md](TEST_RESULTS.md) and [RUNTIME_VALIDATION.md](PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md) for the complete PASS/BLOCKED registry.

---

## Network Optimization

<p align="center">
  <img src="docs/images/4.0.0/benchmarks/network_traffic.svg" width="100%" alt="PARAZIT-Mod 4.0.0 loopback network traffic profile chart">
</p>

**Measured conditions:** loopback UDP proxy between one real ET:Legacy client and the 4.0.0 server with 7 Omni-Bot players on `radar`; 20 s profile window (21.65 s wall time). **Measured PASS:** client→server **2,899.4 B/s / 125 pkt/s**; server→client **1,140.8 B/s / 20 pkt/s**; total **4,040.2 B/s (~3.95 KB/s)**; average server→client datagram **57.0 B**, max **303 B** over 451 server→client and 2,816 client→server packets. The server→client aggregate combines snapshot and reliable command traffic and is **not** broken down by packet type; no packet loss was injected in this sample.

**4.0.0 network changes:** opt-in `ncsproto` acknowledged NCS/XCS windows (at most four data commands + marker per window, legacy fallback without capability), `tinfo2` chunking for team info with legacy fallback, reliable command overflow protection at 1021/1022/1023-byte boundaries, hardened quote/control-byte validation, and `parazit_dropack` queued disconnect delivery.

**Fault-injection runtime PASS:** separate 25 s local proxy run injected **3% loss + 5% reorder (40 ms delay)** in both directions: server and client stayed alive, `[PRZ]Tester` remained connected, **0 bad/error lines** (`build/runtime-packet-faults-400/evidence/result.json`). Extended **480 s clean soak** (`build/runtime-soak-faults-clean-400/evidence/result.json`): 30 Omni-Bots + 1 real client, 120 s normal + 360 s at 3% loss + 5% reorder/40 ms; round end at 262.35 s and map reload at 322.5 s under active faults; client/server alive across all 31 samples, `[PRZ]Tester` connected throughout, **0 bad lines**; 705 c2s + 227 s2c drops and 1,190 c2s + 373 s2c reorders in the fault phase; server private 264.15 → 262.66 MB, client private 536.00 → 535.80 MB; avg game FPS 20.1–23.0; only startup 4,805 ms and map-reload 905 ms hitches. WAN/jitter/bandwidth shaping and real internet packet-fault testing remain **NOT TESTED**.

---

## Server Memory Stability

<p align="center">
  <img src="docs/images/4.0.0/benchmarks/memory_stability.svg" width="100%" alt="PARAZIT-Mod 4.0.0 server memory stability across map restarts chart">
</p>

**Measured conditions:** isolated 4.0.0 server + real ET:Legacy client + 7 Omni-Bots on `radar`; 20 s profiling window followed by three `map_restart` cycles with 10 s settle each (Windows process private bytes and working set). **Measured PASS:** server private memory `242.31 → 242.10 MB` during the 20 s profile; after restarts `242.23 / 242.45 / 242.46 MB` (net +0.15 MB across profile + 3 restarts); server working set `101.28 → 102.10 MB`; real client private memory `542.77 → 542.74 MB`. Extended **480 s clean soak** with 30 Omni-Bots + 1 real client through 3% loss / 5% reorder / 40 ms faults: server private `264.15 → 262.66 MB`, client private `536.00 → 535.80 MB`, 0 bad lines, round end + map reload under faults (`build/runtime-soak-faults-clean-400/evidence/result.json`). These are process-memory stability observations, **not** a dedicated heap-profiler proof and **not** a leak-free claim; production long-duration soak remains **NOT TESTED**.

---

## Security & PRZAC Protection

| Protection | Implemented / verified |
| --- | --- |
| **PRZAC rules** | 87 generated rules; ForceCvar template pins `cg_hitmarker 0` (operators may relax that rule for the optional hitmarker); rule precedence and range parsing retained; authenticated admin actions and bounded CSV report export |
| **Evidence retention** | Isolated real-client `!ss 0 85` saved a valid **112,828-byte JPEG** + metadata; evidence persisted after server restart; `przac_logRetentionDays` pruned an old 2020 log row while keeping recent/manual rows |
| **Fuzz / malformed input** | PRZAC JPEG structural validator fuzz test: **5,000** deterministic malformed/SOI-prefixed streams + full **0..631-byte truncation sweep**; network fuzz: **150** malformed/random/oversized/partial TCP payloads + **30** concurrent malformed connections left the server alive and `getstatus` reporting `PARAZIT-Mod 4.0.0`; **protocol-aware authenticated fuzz** with real client GUID handshake: 10 scenarios (valid ACK, invalid magic, truncated/fragmented/concatenated frames, unknown types, screenshot frames without pending request, max 16-bit length truncation/body, 30 concurrent authenticated malformed connections) left server/client alive, human connected, **0 bad lines** |
| **Sanitizers / hardening** | Linux **TSan** and **ASan/LSan/UBSan** CI steps PASS at `8800fec`; safe validation/truncation across NCS/XCS/JSON payloads; Live Web Admin HTTPS/TLS ≥1.2, Secure cookies, plaintext rejection, PBKDF2, sessions, CSRF, RBAC, XSS/SQLi/rate-limit protections, secret redaction, verified backups and audit persistence |

<table>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/23-przac-admin-screenshot-evidence.jpg"><img src="docs/images/4.0.0/screenshots/23-przac-admin-screenshot-evidence.jpg" width="100%" alt="PRZAC admin screenshot evidence in-game"></a><br><sub><strong>PRZAC evidence retention — PASS.</strong> Real client admin `!ss 0 85`; the valid JPEG + metadata persisted across server restart (isolated runtime, 2026-12-25).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/21-live-web-admin-login.png"><img src="docs/images/4.0.0/screenshots/21-live-web-admin-login.png" width="100%" alt="Live Web Admin login page"></a><br><sub><strong>Live Web Admin authentication — PASS.</strong> HTTPS/TLS listener with Secure cookies, session login and plaintext rejection validated in the isolated staging run.</sub></td>
  </tr>
</table>

**Waived by project owner / NOT TESTED:** production deployment/production long soak, external WAN exposure/fault testing, successful external Python Discord webhook with a real credential, full formal Windows sanitizer runtime coverage, manual human campaign playthrough, dedicated heap profiling and non-Windows gameplay runtime remain waived by the project owner and are not marked PASS. No production server or 3.2.6 Stable installation was modified.

---

## Gameplay Features

All new gameplay/competitive/service switches default **off**; classic Enemy Territory gameplay is preserved when disabled. The original 3.2.6 Stable menus and assets are unchanged. The hitmarker visual test used an isolated empty ForceCvar policy because the shipped `przac_forcecvar.cfg` template pins `cg_hitmarker 0`; server operators must relax that policy rule to let players enable the optional hitmarker.

<table>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/02-dynamic-weather-snow.jpg"><img src="docs/images/4.0.0/screenshots/02-dynamic-weather-snow.jpg" width="100%" alt="Dynamic snow weather in game"></a><br><sub><strong>Dynamic weather — snow.</strong> Server-broadcast snow captured on a real ET:Legacy client during the isolated 4.0.0 runtime test. <strong>PASS</strong> (visual + live CVAR switch); rain/snow share the existing atmospheric renderer.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/03-dynamic-weather-rain-spectator.jpg"><img src="docs/images/4.0.0/screenshots/03-dynamic-weather-rain-spectator.jpg" width="100%" alt="Dynamic rain weather and spectator view"></a><br><sub><strong>Dynamic weather — rain.</strong> Real client rain particles and restored 3.2.6 spectator feed. <strong>PASS</strong> in the isolated runtime visual matrix.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg"><img src="docs/images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg" width="100%" alt="HD hitmarker with headshot label"></a><br><sub><strong>HD hitmarker — headshot.</strong> Enlarged pink corner marker + `HEADSHOT` label. <strong>PASS</strong> (isolated empty ForceCvar policy; 1024×768 evidence capture).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/05-hd-hitmarker-body.jpg"><img src="docs/images/4.0.0/screenshots/05-hd-hitmarker-body.jpg" width="100%" alt="HD hitmarker body hit"></a><br><sub><strong>HD hitmarker — body hit.</strong> Enlarged cyan corner marker without headshot label. <strong>PASS</strong>; hitmarker size/thickness and optional headshot label are configurable.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/06-spectator-info-overlay.jpg"><img src="docs/images/4.0.0/screenshots/06-spectator-info-overlay.jpg" width="100%" alt="Spectator info overlay"></a><br><sub><strong>Spectator info overlay.</strong> Watched player/HP/class and follow commands displayed; 121 FPS in the same capture. <strong>PASS</strong>.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/07-moving-lean-hitboxes.jpg"><img src="docs/images/4.0.0/screenshots/07-moving-lean-hitboxes.jpg" width="100%" alt="Moving lean hitbox registration"></a><br><sub><strong>Moving/lean hitboxes.</strong> Mode 5 lean-right hit trace with rendered verification zones; moving ~120 u/s and lean ±23.3° tested for modes 4/5/6, including antilag `snap.lerp` delta 9–61 ms. <strong>PASS</strong>.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/08-last-stand.jpg"><img src="docs/images/4.0.0/screenshots/08-last-stand.jpg" width="100%" alt="LAST STAND notification"></a><br><sub><strong>LAST STAND notification.</strong> Real client receives `LAST STAND - Get to cover!` with an actual newline (no literal `\n` escape). <strong>PASS</strong>.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/09-last-man-standing.jpg"><img src="docs/images/4.0.0/screenshots/09-last-man-standing.jpg" width="100%" alt="LAST MAN STANDING reward announcement"></a><br><sub><strong>Last Man Standing.</strong> Real-client 1v1 `GT_WOLF_LMS` on `radar`: survivor receives `LAST MAN STANDING: ... (+5 XP)`, audit row recorded. <strong>PASS</strong> (bots excluded from reward claims).</sub></td>
  </tr>
</table>

**Baseline Engineer kit (original shipped models — reference renders, not in-game captures):**

| Burlap barricade | PARAZIT Bomb |
| --- | --- |
| <img src=".github/previews/sandbags.jpg" width="100%" alt="Seven muddy burlap sandbags in two staggered rows"> | <img src=".github/previews/bomb.jpg" width="100%" alt="Dark metal PARAZIT Engineer Bomb with crest"> |
| Temporary Engineer barricade (original 3.2.4/3.2.6 shipped model). | Level 5 Engineer Bomb with the PARAZIT crest. |

Other verified 4.0.0 gameplay systems include destructible props (Lua engine-damage **PASS** and manual real-client weapon-fire **PASS**: 20 `lclick` shots destroyed prop 274), configurable assist/killstreak/squad XP, smart balance, and `parazit_configcheck` / `parazit_perf`.

---

## Player Progression & Competitive Systems

SQLite schema v3 is **additive**: existing users, stats, profiles, achievements, history and bans are preserved; legacy v2 migration was verified with `PRAGMA quick_check=ok`. New commands: `/season`, `/seasonlb`, `/elo`, `/clan`, `/mastery`, `/career`, `/claim daily|weekly`, `/maprate 5 [map]`, `/maprating [map]`, `/perf`, `/configcheck` (use a leading `/` in the ET console or a key bind).

<table>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/10-preserved-classic-main-menu.jpg"><img src="docs/images/4.0.0/screenshots/10-preserved-classic-main-menu.jpg" width="100%" alt="Preserved classic main menu"></a><br><sub><strong>Classic 3.2.6 main menu preserved.</strong> Original PARAZIT-Clan branding and menu layout remain untouched in 4.0.0.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/11-preserved-classic-limbo.jpg"><img src="docs/images/4.0.0/screenshots/11-preserved-classic-limbo.jpg" width="100%" alt="Preserved classic Limbo team selection"></a><br><sub><strong>Classic 3.2.6 Limbo screen preserved.</strong> Team/class selection, map objectives and original layout remain unchanged.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/12-player-profile.jpg"><img src="docs/images/4.0.0/screenshots/12-player-profile.jpg" width="100%" alt="Player Profile UI"></a><br><sub><strong>Player Profile.</strong> Lifetime statistics, rank points, daily/weekly progress, ranks/challenges/medals/stats navigation; legacy profile protocol compatibility preserved.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/13-competitive-progression-commands.jpg"><img src="docs/images/4.0.0/screenshots/13-competitive-progression-commands.jpg" width="100%" alt="Competitive progression console commands"></a><br><sub><strong>Competitive commands — PASS.</strong> Real client `/maprating`, `/season`, `/elo`, `/clan`, `/mastery`, `/career`, `/claim daily` responses; matching SQLite v3 rows and bot-excluded claim guard.</sub></td>
  </tr>
</table>

**Verified progression results:** two-real-client human-vs-human follow-up claimed weekly (+25 XP) and daily (+10 XP), stored `challenge_claims` rows/audit entries and rejected repeat claims with `Reward already claimed for this period.` Bot-only claim attempts return honest `0 / 1` and never grant rewards. Manual human campaign playthrough on every map remains **NOT TESTED**; an objective-driven isolated campaign harness passed `radar → oasis → goldrush → radar`.

---

## Discord Integration

Native asynchronous Discord delivery uses **WinHTTP on Windows** and **libcurl on Linux/macOS**. Events are selected by bitmask (`0..127` tested exhaustively), limited to 7 event kinds, sent with strict webhook URL allowlist, suppressed mentions (`allowed_mentions.parse=[]`), rate-limit spacing, bounded pending queue (128), retry/backoff with `Retry-After` handling, forum `thread_name` support, configurable prefix, secret redaction and structured JSONL logs. The Python stdlib companion (`python -m services.parazit_services.discord`) tails event JSONL, skips `"nativeDiscord": true` entries by default to prevent duplicate posts, supports opt-in duplicate mode, and drains queued deliveries on `--once`/shutdown.

<p align="center">
  <img src="docs/images/4.0.0/screenshots/22-discord-companion-delivery.png" width="100%" alt="Discord companion loopback delivery evidence panel">
</p>

<sub><strong>Evidence (2026-12-25):</strong> sanitized panel rendered from the authentic Python companion loopback runtime result. Seven event kinds were delivered via **8 HTTP requests** (one intentional `429 Retry-After` retry then `204`), with `thread_name=[PARAZIT 4.0.0 TEST]`, `allowed_mentions.parse=[]`, native event skipped and no secret in logs. A separate authorized native Windows WinHTTP live forum-webhook validation delivered all 7 event kinds (10 messages, all HTTP 204 attempts=1; see [DISCORD_LIVE_VALIDATION.md](DISCORD_LIVE_VALIDATION.md)). **External Python webhook delivery is NOT TESTED**; Linux/macOS libcurl loopback tests and CI execution pending the next push.</sub>

---

## Live Web Admin

A Python stdlib HTTP server and RCON/SQLite control panel for local or audited remote administration: optional HTTPS/TLS ≥1.2 (`PARAZIT_WEBADMIN_TLS_CERT`/`PARAZIT_WEBADMIN_TLS_KEY` or `--tls-cert`/`--tls-key`), Secure cookies on HTTPS, plaintext rejection, server-side sessions, per-session CSRF, PBKDF2 passwords, RBAC (`viewer`, `moderator`, `admin`, `owner`), rate limiting, strict input validation, parameterized SQLite, HTML escaping, secret redaction, live server overview/RCON perf, players table, kick/mute/unmute/say actions, safe config view/set, verified backups/restore and JSONL audit.

<table>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/20-live-web-admin-dashboard.png"><img src="docs/images/4.0.0/screenshots/20-live-web-admin-dashboard.png" width="100%" alt="Live Web Admin dashboard"></a><br><sub><strong>Live Web Admin dashboard — authentic isolated staging capture.</strong> Real server overview/RCON perf, SQLite players, live actions and config panel rendered in headless Edge from the isolated 4.0.0 instance (`build/runtime-webadmin-screenshot-400`).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/21-live-web-admin-login.png"><img src="docs/images/4.0.0/screenshots/21-live-web-admin-login.png" width="100%" alt="Live Web Admin login page"></a><br><sub><strong>Login page.</strong> HTTPS/TLS staging run validated login/logout, Secure cookie flags, CSRF rejection, RBAC, rate limiting and plaintext rejection (self-signed test cert).</sub></td>
  </tr>
</table>

**Measured TLS staging soak — PASS (local):** 60 s and extended **600 s** runs over HTTPS against an isolated SQLite DB and live RCON game server: extended run **23,929 / 23,929 HTTP 200** (18,169 `/healthz` + 2,880 authenticated API GET + 2,880 dashboard), **0 errors**, RSS **27,452 → 29,616 KB**, `/style.css`/`/app.js` 200, `/api/config` and `/api/overview` redacted, backup `PRAGMA quick_check=ok` (68 users), live server CVAR `g_parazitSeasonDays=31` verified via RCON, audit/backup/config persisted after Web Admin restart (`build/runtime-webadmin-soak600-400/evidence/result.json`). **Incomplete / NOT TESTED:** production deployment and production long-duration soak.

---

## In-game Screenshot Gallery

Authentic in-game and runtime screenshots from the isolated 4.0.0/3.4.0 ET:Legacy tests on 2026-12-25. In-game captures are cropped only to remove blank right-side capture bands and recompressed for the web; HUD, console and game content are unmodified. Provenance for every image is recorded in [`docs/images/4.0.0/screenshots/SOURCES.md`](docs/images/4.0.0/screenshots/SOURCES.md). No private IPs, credentials, webhook tokens or personal desktop content are included.

<table>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/01-in-game-performance-fps.jpg"><img src="docs/images/4.0.0/screenshots/01-in-game-performance-fps.jpg" width="100%" alt="In-game HUD at 121 FPS"></a><br><sub><strong>In-game performance capture.</strong> Real ET:Legacy client HUD at 121 FPS under 7 Omni-Bot players, 1024×768 windowed; server frame timing and client profile evidence in `build/runtime-perf-400`.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/07-moving-lean-hitboxes.jpg"><img src="docs/images/4.0.0/screenshots/07-moving-lean-hitboxes.jpg" width="100%" alt="Moving lean hitboxes"></a><br><sub><strong>Hitbox verification overlay.</strong> Mode 5 lean-right test with swept hit zones; moving and lean hits registered for modes 4/5/6 with antilag snapshots (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg"><img src="docs/images/4.0.0/screenshots/04-hd-hitmarker-headshot.jpg" width="100%" alt="HD hitmarker headshot"></a><br><sub><strong>HD hitmarker — headshot.</strong> Pink enlarged corner marker + `HEADSHOT` label, captured on a real client at 125 FPS (<strong>PASS</strong>, isolated empty ForceCvar policy).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/05-hd-hitmarker-body.jpg"><img src="docs/images/4.0.0/screenshots/05-hd-hitmarker-body.jpg" width="100%" alt="HD hitmarker body hit"></a><br><sub><strong>HD hitmarker — body hit.</strong> Cyan enlarged corner marker without headshot label (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/06-spectator-info-overlay.jpg"><img src="docs/images/4.0.0/screenshots/06-spectator-info-overlay.jpg" width="100%" alt="Spectator info overlay"></a><br><sub><strong>Spectator info overlay.</strong> Watched player/HP/class/follow keys; 121 FPS; captured during the isolated visual matrix (<strong>PASS</strong>).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/03-dynamic-weather-rain-spectator.jpg"><img src="docs/images/4.0.0/screenshots/03-dynamic-weather-rain-spectator.jpg" width="100%" alt="Rain weather and spectator view"></a><br><sub><strong>Rain weather + classic spectator view.</strong> Live rain particles and restored 3.2.6 spectator HUD (<strong>PASS</strong>, isolated 4.0.0 runtime).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/02-dynamic-weather-snow.jpg"><img src="docs/images/4.0.0/screenshots/02-dynamic-weather-snow.jpg" width="100%" alt="Snow weather during stress test"></a><br><sub><strong>Snow weather under load.</strong> Server-broadcast snow captured with 63 Omni-Bots connected; live weather CVAR switch verified (<strong>PASS</strong>).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/19-64-slot-stress.jpg"><img src="docs/images/4.0.0/screenshots/19-64-slot-stress.jpg" width="100%" alt="64-slot Omni-Bot stress client view"></a><br><sub><strong>64-slot stress client view.</strong> 63 Omni-Bot 0.93 players + 1 real ET:Legacy client; final 180 s stage at 64/64 slots, 0 bad/overflow lines (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/08-last-stand.jpg"><img src="docs/images/4.0.0/screenshots/08-last-stand.jpg" width="100%" alt="LAST STAND notification"></a><br><sub><strong>LAST STAND.</strong> Direct in-game notification with actual newline formatting; captured on a real client (<strong>PASS</strong>).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/09-last-man-standing.jpg"><img src="docs/images/4.0.0/screenshots/09-last-man-standing.jpg" width="100%" alt="LAST MAN STANDING reward"></a><br><sub><strong>LAST MAN STANDING.</strong> Isolated 1v1 real-client `GT_WOLF_LMS` match: survivor centerprint `LAST MAN STANDING: [PRZ]Tester (+5 XP)`; audit row recorded (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/10-preserved-classic-main-menu.jpg"><img src="docs/images/4.0.0/screenshots/10-preserved-classic-main-menu.jpg" width="100%" alt="Preserved classic main menu"></a><br><sub><strong>Original 3.2.6 main menu preserved.</strong> PARAZIT-Clan logo, colors, layout and original menu entries remain unchanged in 4.0.0.</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/11-preserved-classic-limbo.jpg"><img src="docs/images/4.0.0/screenshots/11-preserved-classic-limbo.jpg" width="100%" alt="Preserved classic Limbo"></a><br><sub><strong>Original 3.2.6 Limbo preserved.</strong> Team/class selection and objective map panel unchanged; source/PK3 UI assets verified by UI regression tests.</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/12-player-profile.jpg"><img src="docs/images/4.0.0/screenshots/12-player-profile.jpg" width="100%" alt="Player Profile UI"></a><br><sub><strong>Player Profile.</strong> Lifetime stats, rank progress, daily/weekly progress and profile navigation; real client + SQLite persistence (<strong>PASS</strong>).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/13-competitive-progression-commands.jpg"><img src="docs/images/4.0.0/screenshots/13-competitive-progression-commands.jpg" width="100%" alt="Competitive progression commands"></a><br><sub><strong>Competitive progression commands.</strong> Real client console output for map rating, season, ELO, clan, mastery, career and daily claim guard (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/14-redesigned-help-commands.jpg"><img src="docs/images/4.0.0/screenshots/14-redesigned-help-commands.jpg" width="100%" alt="Redesigned categorized help output"></a><br><sub><strong>Redesigned `!help`.</strong> Categorized Server/Admin/Funny commands in a white five-column alphabetical layout with counts and bounded paging; verified on a real client with 229 custom commands (<strong>PASS</strong>).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/23-przac-admin-screenshot-evidence.jpg"><img src="docs/images/4.0.0/screenshots/23-przac-admin-screenshot-evidence.jpg" width="100%" alt="PRZAC admin screenshot evidence"></a><br><sub><strong>PRZAC evidence request.</strong> Real client admin `!ss 0 85`; valid JPEG + metadata stored and retained across server restart (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/15-campaign-radar-objectives.jpg"><img src="docs/images/4.0.0/screenshots/15-campaign-radar-objectives.jpg" width="100%" alt="Campaign radar objective progress"></a><br><sub><strong>Objective-driven campaign — radar.</strong> Actual map-script objective events: Main and Side Entrance breached; then two flag deliveries to `truck_exitpoint` (<strong>PASS</strong>, isolated campaign harness).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/16-campaign-oasis-objectives.jpg"><img src="docs/images/4.0.0/screenshots/16-campaign-oasis-objectives.jpg" width="100%" alt="Campaign oasis objective progress"></a><br><sub><strong>Objective-driven campaign — oasis.</strong> Both North and South Anti-Tank Guns destroyed through map-script objective events; no timelimit hit (<strong>PASS</strong>).</sub></td>
  </tr>
  <tr>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/17-campaign-goldrush-objectives.jpg"><img src="docs/images/4.0.0/screenshots/17-campaign-goldrush-objectives.jpg" width="100%" alt="Campaign goldrush objective progress"></a><br><sub><strong>Objective-driven campaign — goldrush.</strong> First and second Gold Crates secured, truck escape objective active; `allies_win` end-round transition (<strong>PASS</strong>).</sub></td>
    <td width="50%" align="center"><a href="docs/images/4.0.0/screenshots/18-et260-compatibility.jpg"><img src="docs/images/4.0.0/screenshots/18-et260-compatibility.jpg" width="100%" alt="ET 2.60b capability-less client spawn"></a><br><sub><strong>ET 2.60b compatibility.</strong> Real ET 2.60b client spawned with test-only capability-less 4.0.0 cgame variant (`parazit_tinfo=0`, `parazit_dropack=0`, `ncsproto=0`); variant is <strong>not shipped</strong> (<strong>PASS</strong>).</sub></td>
  </tr>
</table>

*Some images intentionally repeat across focused sections and the complete gallery for quick scanning. The Web Admin and Discord evidence visuals live in their dedicated sections above and under [`docs/images/4.0.0/screenshots/`](docs/images/4.0.0/screenshots/SOURCES.md). If you need the original PNG captures, the ignored local `build/runtime-*` directories hold the raw evidence; compiled documentation uses optimized JPEG/PNG copies.*

---

## Multi-Platform Compatibility

GitHub Actions CI build matrix passed **25/25 checks** on PR #29 at `92b7942` (and previously at `e2154db` / `06e543e`), covering Windows x86/x64, Linux x86_64/i386/ARM64, Alpine musl x86_64, macOS Intel/Apple Silicon universal, Android arm64-v8a/armeabi-v7a/x86/x86_64, WebAssembly cgame/ui/game, glibc load checks, release package assembly and Sphinx docs. `92b7942` also executed the new native POSIX libcurl loopback test and the `build-native-unix` loopback step; a transient GitHub artifact-upload DNS error on the macOS Apple Silicon job passed on rerun.

| Platform | Architecture | Build output | Status |
| --- | --- | --- | --- |
| Windows | x86 (32-bit), x64 | `qagame_mp_x86.dll` / `qagame_mp_x64.dll` + cgame/ui | **Build PASS** (MSVC); local ET:Legacy runtime **PASS**; Windows sanitizer runtime NOT TESTED |
| Linux | i386, x86_64, ARM64 | `*.mp.i386.so`, `*.mp.x86_64.so`, ARM64 modules | **Build/load PASS**; Linux TSan + ASan/LSan/UBSan CI **PASS**; native gameplay runtime **NOT TESTED** |
| Alpine/musl | x86_64 | matching musl modules | **Build PASS**; runtime NOT TESTED |
| macOS | Intel + Apple Silicon universal | universal modules + glibc load checks | **Build PASS**; runtime NOT TESTED |
| Android | arm64-v8a, armeabi-v7a, x86, x86_64 | Android modules | **Build PASS**; runtime NOT TESTED |
| WebAssembly | wasm32 (Emscripten SIDE_MODULE) | cgame/ui/qagame `.wasm32.so` | **Build PASS**; runtime NOT TESTED |
| Enemy Territory | ET:Legacy 2.86.2; ET 2.60b | existing engine/base assets | ET:Legacy runtime **PASS**; ET 2.60b capability-less spawn **PASS** with test-only cgame variant |

All platforms include static Lua 5.4.7 integration. Compatible ET 2.60b gameplay uses the capability-less fallback; the real 3.2.6 cgame/UI client explicitly disconnects itself via the Version Mismatch guard against 4.0.0/3.4.0 servers (by design). See [docs/VPN_BLOCKER.md](docs/VPN_BLOCKER.md), [docs/BUILD_CURRENT.md](docs/BUILD_CURRENT.md), [docs/BUILD_ANDROID.md](docs/BUILD_ANDROID.md) and [docs/BUILD_MACOS.md](docs/BUILD_MACOS.md).

---

## Downloads & Documentation

<p align="center">
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.5"><img src="https://img.shields.io/badge/download-v4.0.5%20Stable-brightgreen" alt="Download 4.0.5 Stable"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0"><img src="https://img.shields.io/badge/download-v4.0.0%20Stable-brightgreen" alt="Download 4.0.0 Stable"></a>
  <a href="https://github.com/gavrila/PARAZIT-Mod/releases/tag/v3.2.6"><img src="https://img.shields.io/badge/download-3.2.6%20Stable-brightgreen" alt="Download 3.2.6 Stable"></a>
  <a href="docs/images/4.0.0/benchmarks/source_data.json"><img src="https://img.shields.io/badge/data-benchmark%20source%20JSON-blue" alt="Benchmark source data"></a>
  <a href="docs/VISUAL_OVERVIEW_4_0_0.md"><img src="https://img.shields.io/badge/docs-4.0.0%20visual%20overview-informational" alt="4.0.0 visual overview"></a>
</p>

| Task | Links |
| --- | --- |
| **Release notes** | [v4.0.5 Stable](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.5) · [4.0.5 Funny Bot guide](docs/FUNNY_BOT.md) · [4.0.5 test report](TEST_REPORT_4.0.5.md) · [4.0.5 status](STATUS_4.0.5.md) · [CHANGELOG.md](CHANGELOG.md) · [4.0.0 release notes](docs/RELEASE_NOTES_4_0_0.md) · [4.0.0 visual overview](docs/VISUAL_OVERVIEW_4_0_0.md) · [v4.0.0 Stable](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0) · [3.2.6 Stable](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v3.2.6) (historical v4.0.0-rc2 prerelease preserved) |
| **Benchmarks & evidence** | [Benchmark source data](docs/images/4.0.0/benchmarks/source_data.json) · [Screenshot provenance](docs/images/4.0.0/screenshots/SOURCES.md) · [Package checksums](PARAZIT-4.0.0-Development-Reports/PACKAGE_CHECKSUMS.md) · [Runtime validation](PARAZIT-4.0.0-Development-Reports/RUNTIME_VALIDATION.md) · [TEST_RESULTS.md](TEST_RESULTS.md) · [KNOWN_ISSUES.md](KNOWN_ISSUES.md) |
| **Configure a server** | [Configuration guide](docs/CONFIGURATION_GUIDE.md) · [Server setup](docs/SERVER_SETUP.md) · [Server CVARs](docs/SERVER_CVARS.md) · [Client CVARs](docs/CLIENT_CVARS.md) · [PRZAC](docs/PRZAC.md) · [Server management](docs/SERVER_MANAGEMENT.md) |
| **Gameplay & commands** | [Game modes](docs/GAME_MODES.md) · [Roadmap features](docs/ROADMAP_FEATURES.md) · [Commands in-game](docs/CONFIGURATION_GUIDE.md) · [Manual playtest checklist](docs/MANUAL_GAMEPLAY_TESTS.md) |
| **Build & contribute** | [Build current](docs/BUILD_CURRENT.md) · [Visual Studio 2022](docs/BUILD_VS2022.md) · [Android](docs/BUILD_ANDROID.md) · [macOS](docs/BUILD_MACOS.md) · [Contributing](CONTRIBUTING.md) · [Security](SECURITY.md) · [Support](SUPPORT.md) |
| **Wiki & languages** | [GitHub Wiki](https://github.com/gavrila/PARAZIT-Mod/wiki) · [English](docs/en/index.md) · [Română](docs/ro/index.md) · [Deutsch](docs/de/index.md) · [Magyar](docs/hu/index.md) · [Polski](docs/pl/index.md) · [Français](docs/fr/index.md) |
| **Older downloads** | [v2.5.2](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v2.5.2) · [v2.4.5](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v2.4.5) |

### Get started

1. Back up your SQLite database and private configuration (`server-private.cfg`, PRZAC files and custom map rotation).
2. Download the matching **server module** and **client PK3** from the same **v4.0.5 Stable** release (Windows x86/x64 modules and Linux x86/x64/i386/ARM64/musl server builds are published in the release packages and `parazit-4.0.5.pk3`). Keep `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` separate and unchanged in server and client `parazit/` folders when using public command sound and Gavrila voice menus. The **4.0.0 Stable** and original **3.2.6 Stable** releases remain preserved if you need a previous stable line.
3. Move old PK3s and test overrides outside the active mod folder. Merge new settings from `parazit/parazit.cfg` and `przac/przac_forcecvar.cfg` without overwriting private values.
4. Start with `+set fs_game parazit +exec server.cfg`. On an existing server, the first 4.0.x start upgrades the database additively to schema v3 and keeps a backup snapshot; verify with `PRAGMA quick_check` before opening the server. Review the 4.0.5 Funny Bot section in `parazit/parazit.cfg` (compiled defaults stay disabled; the public template opts in with `g_parazitFunnyBots 63`).
5. Player personal binds remain optional: place `parazit-bind.cfg` in the local `parazit/` folder, save with `/writeconfig backup_parazit-bind.cfg`, and load with `/exec parazit-bind.cfg`. Never auto-execute player binds.

**PARAZIT-Clan configuration templates:** [parazit.cfg](parazit/parazit.cfg) · [przac_forcecvar.cfg](parazit/przac/przac_forcecvar.cfg) · [optional player binds](parazit/parazit-bind.cfg). Keep credentials only in local private configuration; never commit webhook tokens, passwords, personal paths or runtime databases.

### License & credits

Applicable PARAZIT/ETBub-derived source code is released under the **Apache 2.0 License** (`LICENSE`), subject to notices preserved in the relevant files. Previously CC BY 4.0-licensed original PARAZIT-Mod media remains under **CC BY 4.0**. [Asset rights and reuse policy](ASSET_LICENSE.txt) sets out the official identity notice and written-permission requirements for individually designated, rights-verified future PARAZIT Reserved Material; it does not revoke existing open licenses or prevent public GitHub forks. Stock Panzerfaust uses resources from the lawful ET installation; withdrawn arsenal assets are no longer shipped.

- **Original Parazit** — Jaybird
- **Current Maintainer** — `{PRZ}Gavrila` · [parazit.ro](https://www.parazit.ro)
- **Anti-Warp Code** — Zinx (June 2007)
- **Lua Integration** — based on ET:Legacy implementation
- **Wolfenstein: Enemy Territory** — [Splash Damage](https://www.splashdamage.com/games/wolfenstein-enemy-territory/)

<details>
<summary>Archived 2.x development notes and upstream credits</summary>

## 2.5.2 game modes (historical)

The 2.5.2 development branch retains Objective and Last Man Standing and provides nine configurable random events (off by default). The distributed server template enables all six server-authorized projectile camera feeds and the private post-death camera; administrators can disable feeds through `g_missileCams`, the kill camera through `g_parazitKillCam`, and Limbo objective camera through `g_parazitObjectiveCam`. See [game modes](docs/GAME_MODES.md) and [manual graphical test checklist](docs/MANUAL_GAMEPLAY_TESTS.md).

PRZAC loaded-module reporting remains independently configurable. The Windows process-memory fingerprint scanner is a separate opt-in (`przac_memoryScan`, default `0`) and does not transmit memory contents. See [PRZAC guide](docs/PRZAC.md).

## Historical release notes

- **2.4.4** — optional headshot/streak/multikill kill-notification details, scoreboard ranks and status indicators ([client setup](docs/SERVER_SETUP.md#client-hud-and-scoreboard)).
- **2.4.3** — authenticated SQLite player statistics and team-switch cooldowns across reconnects ([server setup](docs/SERVER_SETUP.md)).
- **2.4.2** — PRZAC module-report counts and `!adminaudit` command permission decisions.
- **2.4.1** — managed Omni-Bot target population and human team balancing ([map rotation](docs/MAP_ROTATION_2.3.7.md)).
- **2.4.0** — per-map human limits and objective map-vote pool filtering.
- **2.3.8** — Auto Shoutcaster / Auto Referee roles, `g_autoShoutcaster` / `g_autoReferee`, `commands.db` custom commands with `[n]`/`[d]`/`[1]..[9]` expansion and `pkg/commands.db.sample`.
- **2.3.7** — opt-in objective population-aware fallback rotation.
- **2.3.6** — objective-mode map voting, map previews, vote persistence and branded maintainer `{PRZ}Gavrila`.

See [CHANGELOG.md](CHANGELOG.md), [docs/WIKI_NAVIGATION.md](docs/WIKI_NAVIGATION.md) and the [GitHub Wiki](https://github.com/gavrila/PARAZIT-Mod/wiki) for complete history.

</details>

---

<p align="center"><sub>Maintained by <strong>{PRZ}Gavrila</strong> · <a href="https://www.parazit.ro">parazit.ro</a> · PARAZIT-Mod 4.1.0 development candidate · 4.0.5 Stable published · 3.2.6 Stable preserved untouched</sub></p>
