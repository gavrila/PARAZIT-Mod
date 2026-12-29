# AI benchmark report — PARAZIT-Mod 4.1.0

## Executed benchmarks (Windows host, 2026-12-28)

Direct loopback Ollama `/api/generate`, sequential, one loaded model at a time, models unloaded between runs; prompt "Say hello in one short sentence.", `num_predict=24`, `num_ctx=512`, `temperature=0.2`, `think=false`. Raw results: `evidence-410/hybrid-model-benchmark.json`.

| Model | Installed size | Cold/load | Warm | Decision |
| --- | ---: | ---: | ---: | --- |
| `qwen2.5:1.5b` | 986 MB | 3.06 s | 0.16 s | Selected CPU/i7-3770 fallback and default |
| `qwen3.5:4b` | 3.3 GB | 48.68 s | 1.40 s | Too slow cold; installed tag is `qwen3.5:4b`, not exact `qwen3:4b` |
| `parazit-coder:latest` | 3.3 GB | 39.98 s | 1.41 s | Coding alternative; slower |

Live ET Legacy 2.86.2 with `qwen2.5:1.5b`: free-form joke, context follow-up, deterministic calculator, constrained class selection and HUD ONLINE were exercised. See `docs/AI_HYBRID.md` and `evidence-410/hud-hybrid-chat.log`.

## Requested but NOT available locally / NOT benchmarked

The offline Ollama library contained only the three models above. The following requested tags were absent and were not downloaded or claimed:

- Qwen 2.5 3B Instruct Q4 — not installed
- Qwen 3 4B Q4 exact tag — not installed
- Qwen 2.5 7B Instruct Q4 — not installed
- Gemma 3 4B — not installed

License verification and redistribution decisions for any newly downloaded model must be performed by the operator from the upstream publisher; no model weights are redistributed by PARAZIT-Mod.

## Metrics still required on physical Debian 13 i7-3770

The local run measured only cold/warm latency and short generation. Still required on physical hardware with production protection: answer accuracy, conversation quality, RO/EN/HU/PL quality, math/translation/context scores, tokens/s, CPU%, RSS, game-server frame-time (p95/p99), queue length, timeouts and 60-minute stability for Tests A-E. Do not report QEMU or Windows results as physical i7-3770 validation.
## Operator-reported physical i7-3770 benchmark (not independently measured from this host)

- llama.cpp build 13760 commit 5f7397193, Ivy Bridge build, Qwen3-4B-Q4_K_M.gguf, 2 threads, CPUQuota 200%, MemoryHigh 4G / MemoryMax 5G, context 2048, parallel 1, Nice 15.
- Reported throughput: **5.80-6.22 tokens/sec**; reported RSS **~2.7 GiB**; endpoint `http://127.0.0.1:11434/v1/chat/completions`; health OK; cost zero.
- Still required: independent SSH verification on `parazit.ro:5525` (currently `Permission denied (publickey,password)` from this host), staging Tests A-E with frame-time p95/p99 and CPU/RAM, 60-minute stability, and real ET 2.60b/ET Legacy gameplay validation.
## Confirmed physical AI observations (operator)

- llama.cpp Ivy Bridge build 13760 (5f7397193), Qwen3-4B-Q4_K_M, model ID `/opt/parazit-ai/models/Qwen3-4B-Q4_K_M.gguf`, endpoint 127.0.0.1:11434, context 2048, params 4,022,468,096, Q4_K_M, 2 threads, parallel 1, RAM ~2.7 GiB, generation ~5.8-6.2 tok/s, latency ~8-21 s.
- Health `/health` OK, `/v1/models` metadata OK, `/v1/chat/completions` generation OK. Game frame-time p95/p99 and 60-minute staging stability are still to be measured via corrected `benchmark-staging.sh` on isolated UDP 27961.

## Physical llama.cpp endpoint benchmark (executed 2026-12-29)

Executed on parazit.ro against `127.0.0.1:11434` (Qwen3-4B-Q4_K_M via llama.cpp Ivy Bridge, 2 threads, context 2048, one request at a time, thinking disabled). Evidence: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-VALIDATION-EVIDENCE\ai-endpoint-20261229T005727Z.json` and `/opt/parazit-staging-4.1.0/logs/ai-endpoint-20261229T005727Z.json`.

| Task | Latency | Completion tokens | Tokens/s | Result |
| --- | ---: | ---: | ---: | --- |
| EN general knowledge | 6.24 s | 3 | 0.48 | Paris. |
| RO class/role | 9.59 s | 41 | 4.27 | Corect: medicul tratează și readuce coechipierii. |
| HU greeting | 4.77 s | 4 | 0.84 | Szia! |
| PL physics | 7.44 s | 28 | 3.76 | Corect: câmpul atrage/respinge particule încărcate. |
| Math 17*6+4 | 8.26 s | 32 | 3.87 | 106 (calculation correct). |
| Translation EN->RO | 4.48 s | 10 | 2.23 | Inginerul repară podul. |

Latency 4.48-9.59 s; physical throughput for longer outputs up to ~4.27 tokens/s in these short tasks (steady benchmark session reported 5.8-6.2 tokens/s by operator). Game frame max (steady-state cumulative field after load) measured at 31.263 ms on radar and 9.999 ms on railgun; p95/p99 histogram instrumentation is still a release follow-up (current perf JSONL exposes cumulative max, not percentiles).

## Real gameplay frame-time percentiles (4b356ad, physical i7-3770)

| Scenario | Gameplay frames | p50 | p95 | p99 | max | Map-load gap (separate) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| AI OFF, 16 bots | 1193 | 2.500 ms | 3.500 ms | 4.500 ms | 28.153 ms | 5735 ms |
| AI ON idle, 16 bots | 1193 | 2.500 ms | 3.500 ms | 5.500 ms | 22.189 ms | 5010 ms |
| AI ON + direct llama load, 16 bots | 2393 | 2.500 ms | 3.500 ms | 4.500 ms | 49.767 ms | 5010 ms |

These are real per-frame gameplay samples excluding warmup/map loading/intermission (1 ms histogram buckets). Under direct llama.cpp load, staging CPU avg 6.96%/max 7.94%, RSS max 134.5 MB, all endpoint answers OK (0.676-6.172 s). The earlier 60-minute stability run (359 samples, CPU 9.4% avg, RSS 151.2 MB max, 0 errors) used the preceding module without the histogram field; the histogram itself was validated with the A/B/load runs above.

## Model output sanitization after emoji rejection (4b5d3c5)

- Physical staging probe against the live local Qwen3-4B endpoint (exact game payload) showed replies such as `Spune ceva? ... 😄` and `Why don't skeletons fight each other? They don't have the guts! 😄`: finish_reason `stop`, 18-36 tokens, 3.2-11.2 s, but unsupported emoji caused `DisplayText` to reject the entire reply (State::UnsafeOutput) and fall back offline.
- `CleanModelText` now strips unsupported UTF-8 code points (emoji/smart punctuation/stray bytes) and keeps supported Romanian/Hungarian/Polish accents for transliteration; unit tests cover these cases. The Linux/WinHTTP transfer cap was raised from 15 s to 25 s to honor the general chat deadline.
- The fixed staging module (SHA-256 `95a0a033816dafd55fec61ef547d940dc171bed36f6b1c5d274e3cacba4619e9`) is deployed; however a complete post-fix live gameplay Test C-E capture over the physical staging tunnel is still pending (console forwarding/limbo overlay automation was intermittent), so the live model-answer gate is NOT marked PASS.

## Latency investigation and optimization (dee3995 / 999fdc2)

### Root cause of 20 s responses
- Prompt prefill dominated: the previous system+user prompt was ~260 chars system plus up to 760 chars conversation, with a 48-token reply cap. On the physical i7-3770 with Qwen3-4B (2 threads) the old prompt produced TTFT 7.3-11.5 s and total 11.8-16.5 s in direct single-model benchmarks, versus TTFT 1.7-6.3 s and total 4.3-9.1 s with the compact prompt on the same model/threads.
- Ambient bot chat (`g_parazitFunnyBotAIChat`) submitted an LLM request every 18 s on the same single-worker queue; a human question waited behind an in-flight ambient inference, and ambient replies were then dropped by the global/minute Funny Bot stamp/quota (wasted CPU). With 4B this pushed live responses to ~20.9 s.
- Explicit memory-recall questions still invoked the LLM instead of using stored player memory.

### Implemented (commits dee3995, 999fdc2, 27c969b)
- Compact prompts: system message ~165 chars; general prompt <= 420 chars with history budget 180 chars; explicit "at most 25 words" instruction.
- General reply cap 32 tokens (20-30 words), ambient 24 tokens; general TTL 25 s, ambient TTL 3 s.
- Immediate colored `PARAZIT AI: Thinking...` message; `[PARAZIT-AI-PERF] slot=... ok=... selection=... total_ms=...` latency log.
- Fast Response Engine memory recall: "what did I ask/say/remember" style questions in EN/RO/HU/PL are answered directly from the player's own stored memory (per-player memory unchanged, survives maps, cleared on disconnect) without an LLM call; unit-tested.
- Smart Response Cache: 32 entries, 15 min TTL, normalized keys (case/whitespace/trailing punctuation), only successful sanitized answers cached.
- Smart queue: `SubmitBotChat` skips ambient while any player question is pending; ambient is suppressed for 15 s after a player model question (`PlayerRecentlyActive`); ambient replies are delivered instead of dropped.
- Thinking mode disabled is confirmed effective: identical request with `chat_template_kwargs.enable_thinking=false` returns `content` and 0 reasoning chars; without it Qwen3 returns empty content and 82-84 chars of `reasoning_content`.

### Single-model benchmark on physical Debian staging (i7-3770, 2 threads, ctx 2048, 1 slot, one model at a time on 127.0.0.1:11435)
| Model | RSS | New prompt+32 tok total (EN/RO/HU/PL joke, EN/RO capital) | Old prompt+48 tok total | New TTFT |
| --- | ---: | --- | --- | --- |
| Qwen3-4B Q4_K_M (current production) | 2,819,568 KB (2.69 GiB) | 4.27 / 8.04 / 8.46 / 9.11 / 9.03 / 7.78 s | 14.87 / 11.80 / 15.43 / 13.92 / 16.46 / 14.28 s | 1.72-6.34 s |
| Qwen3-1.7B Q4_K_M (downloaded to /var/tmp, removed) | 1,404,112 KB (1.34 GiB) | 1.61 / 4.63 / 4.27 / 4.13 / 2.41 / 2.35 s | 5.78 / 6.48 / 7.25 / 7.56 / 4.16 / 3.57 s | 0.67-1.91 s |

- Raw data: `C:\Users\Gavrila\Desktop\PARAZIT-4.1.0-VALIDATION-EVIDENCE\bench-qwen3-4b.jsonl` and `bench-qwen3-1.7b.jsonl`.
- Selection: **Qwen3-1.7B Q4_K_M** recommended for latency targets (simple questions 1.6-2.4 s for EN/capitals, complex multilingual <= 4.6 s; -50% RAM; same 2 threads, no CPU increase). Quality note: Qwen3-1.7B answers are shorter and multilingual jokes can be weaker/truncated; Qwen3-4B remains the higher-quality fallback and is still what the unmodified production service runs. Changing the production model requires operator action (replace GGUF / unit), which was not performed.
- Live staging over the encrypted SSH-stdio UDP relay (ET Legacy 2.86.2 client, staging module 4be628a8, temporary 1.7B on 11435): `!ai tell me a joke` -> immediate `Thinking...`, model answer "Why did the tomato turn red? Because it was angry!" at `total_ms=1688` (1.69 s) with emoji stripped, state ONLINE (2), ASCII-clean. Earlier in the same window, memory "remember this word: bluefalcon" -> model answer "Bluefalcon remembered...", follow-up -> model answer "Bluefalcon. Next time you need help, just say parazit!" (live memory PASS). Multilingual live answers with the previous 4B module included RO/HU real model answers (20.8 s / ~20.4 s, the latency problem that motivated this optimization).
- Target check: simple EN 1.69 s (1-3 s target met); multilingual 1.7B 2.4-4.6 s (within 3-8 s complex band for RO/HU/PL jokes/capitals); memory fast path < 1 s by design/unit test (no model call); reflexive tests for full live C-E after the fix and physical ET 2.60b remain pending.

## Final release addendum (2026-12-29)

- Selected default recommendation: Qwen3-1.7B Q4_K_M (live staging 1.69 s, 1.87 s, 3.83 s on repeated EN jokes; RSS 1.34 GiB; 2 threads); Qwen3-4B quality alternative retained.
- Truncated replies (`finish_reason = length`) are now accepted and truncated at a clean word boundary (fixes HU/PL empty fallback). Live Qwen3-1.7B verdicts after fix: EN 3.83 s, RO joke 7.43 s (Romanian, ASCII), Fast recall `I remember: bluefalcon.` instant. Full multilingual bench data: `bench-qwen3-4b.jsonl`, `bench-qwen3-1.7b.jsonl`.
- FunnyBot AI ambient: live staging log `[PARAZIT-FUNNY] AI_CHAT BOT=11/9/6` with clean 1.7B English lines after tag-mask fix (module b5b18452...).
- Final staging telemetry log: `PARAZIT-4.1.0-VALIDATION-EVIDENCE\staging-final-etconsole.log`.
