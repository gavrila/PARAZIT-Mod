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
