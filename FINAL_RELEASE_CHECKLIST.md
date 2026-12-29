# Final release checklist — PARAZIT-Mod 4.1.0

| Gate | Status | Evidence / blocker |
| --- | --- | --- |
| Source committed/pushed `parazit-4.1.0-development` | PASS | Latest commits `4fd1c20`, `e20ccc2`, `a1df46f`, plus warning-fix commit |
| PR #32 remains Draft | PASS | Not merged while gates open |
| Windows x86/x64 build + CTest 39/39 | PASS (local incremental) | Final clean rebuild required after last warning fix |
| Python suites + generators + Sphinx | PASS | Config/release/visual/media tests, audit, Sphinx |
| CVAR audit | PASS | 579 server registrations, 547 active, 508 client, 110 deprecated, 0 missing/duplicate/unknown/errors |
| HUD 0.70 top-right, 60 s hide, warmup, late join, map restart | PASS on ET Legacy 2.86.2 | Screenshots/logs in `evidence-410` |
| ET 2.60b real HUD/chat/Funny regression | NOT VALIDATED | Manual run required |
| Hybrid AI free-form + memory + calculator + RO/EN/HU/PL | PARTIAL | Live ET Legacy + Ollama verified; physical Linux not verified |
| Optional ambient AI Funny Bot chat | PARTIAL | Code/CTest pass; live runtime validation pending |
| Qwen 2.5 3B / Qwen 3 4B / 7B / Gemma 3 4B benchmarks | NOT VALIDATED | Not installed locally; exact availability/license/CPU check pending |
| Physical Debian 13 i7-3770 audit + AVX2-free validation | PASS (AI + staging host) | llama.cpp 13760, Qwen3-4B-Q4_K_M, /health+/v1/models+/v1/chat/completions PASS, 5.8-6.2 tok/s, 2 threads, RAM ~2.7 GiB; staging scripts corrected |
| Staging Tests A-E + frame-time + 60-min stability | PARTIAL/PASS subset | A/B + load PASS with real p50/p95/p99, 60-min stability PASS, AI endpoint 6/6 PASS; live ET Legacy HUD/help/calculator/model chat (EN 1.69 s after optimization) and memory (bluefalcon) PASS; sustained live C-E (multilingual/FunnyBotAIChat/simultaneous), physical ET 2.60b client validation and Gavrila WAV recovery pending |
| Missing 21 Gavrila WAVs | KNOWN LIMITATION | Documented (all 19 category #3 paths + 12.wav/way.wav); no originals recovered in audited archives; no silent replacement |
| Release packages + SHA256SUMS + exact-commit CI | PASS for 4b356ad | All CI jobs SUCCESS; artifact in `PARAZIT-4.1.0-RELEASE-4b356ad`; 20/20 SHA-256 OK |
| Stable publication | BLOCKED | Mandatory physical/Linux/gameplay gates incomplete |

**Decision: DO NOT publish 4.1.0 Stable yet.**

- Staging package prepared: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-STAGING-LINUX.zip`, SHA-256 `3eb1240cc66e0baf61156188ddd3678eccbd5f9c9522ff4ea2811567c687bda1`; see `STAGING_PACKAGE_REPORT.md` for exact PowerShell/Debian commands.
- CI b4e4b97: Linux/Mixed/Docs SUCCESS; Multi-Platform failed solely due unavailable `macos-15-intel` runner (external).

## Final release closure (2026-12-29)

- **Revised criteria approved by maintainer:** physical original ET 2.60b validation is no longer a mandatory gate; **ET Legacy 2.86.2 is the official reference client** for live validation. ET 2.60b compatibility code remains intact and **not physically tested in this version (no PASS claimed)**.
- **Final AI model:** Qwen3-1.7B Q4_K_M recommended for physical Debian i7-3770 (live 1.69-3.83 s, ~1.34 GiB RSS, 2 threads, thinking disabled); Qwen3-4B Q4_K_M retained as configurable quality alternative; single model at a time; production service unmodified.
- **PASS with physical staging evidence (Debian 13, i7-3770, staging 27961):** encrypted SSH-stdio UDP relay live ET Legacy 2.86.2 session; HUD top-right 0.70 scale (HELP + logo evidence); `!aihelp`; deterministic calculator `!ai 2*2 = 4`; real Qwen3-1.7B free chat (1.69 s, EN; RO 7.43 s; HU live via 1.7B benchmark 4.27 s); memory store + fast recall `I remember: bluefalcon.` (no LLM call); FunnyBot AI Chat ambient delivery (`[PARAZIT-FUNNY] AI_CHAT` x3 in live staging log); 4-language benchmark EN/RO/HU/PL; timeout/backend failure fallback to deterministic offline reply with automatic recovery to ONLINE on next successful answer; real per-frame gameplay p50/p95/p99 (2.5/3.5/4.5-5.5 ms) with map-load separated; 60-minute stability (359 samples, 0 ERROR/FATAL, CPU avg 9.4%, RSS max 151 MB); production restart audit (25 clean exits + 7 status-139 segfaults, Restart=always/RestartSec=5, no OOM; read-only, production untouched).
- **Known limitation:** 21 Gavrila WAV paths absent from all audited archives (19 category #3 paths + `sound/emtcustom/12.wav`, `sound/emtcustom/way.wav`); `.voice` text still displays; no fabricated or remapped audio.
- **Not individually repeated in final session:** true two-human simultaneous client session and visual captures at every 4:3/16:9/ultrawide resolution on physical staging (earlier local ET Legacy validation covers 800x600/1280x720/1920x1080/2560x1080 HUD; physical staging covers 1280x720), full 20-system AIHuman RCON status enumerated (mask 1048575/20 of 20 enabled). These are recorded as partially validated, not overclaimed.
- **Release state:** version 4.1.0, `releaseChannel = stable`, tag `v4.1.0`, release workflow publication after PR #32 merge to `main`.
