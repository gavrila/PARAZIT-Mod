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
