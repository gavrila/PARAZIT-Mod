# PARAZIT Hybrid AI Free Edition (4.1.0 experimental)

## What is implemented

- Free-form private `!ai` / `!ask` answers for general questions when `g_parazitAIAssistant 2` and `g_parazitAIChat 1` are set. Curated game facts, maps, classes and CVARs still answer deterministically before any model call.
- Bounded, per-player conversation memory (4 exchanges, preserved across map changes, cleared on disconnect) with context-aware follow-up prompts.
- Deterministic local calculator (`+ - * / % ^`, parentheses, decimals) executed before model routing, with localized results; failed/unsafe expressions get a deterministic refusal.
- Automatic language detection for English, Romanian, Hungarian and Polish using stop-word scoring, with explicit `!ai en/ro/hu/pl` override; model prompts request the detected language.
- Deterministic offline fallbacks for greetings, thanks, identity, jokes and short stories, plus the existing verified `Unknown` answer.
- Hybrid loopback routing: selection requests try llama.cpp (`127.0.0.1:8089`) then Ollama (`127.0.0.1:11434`); free-form requests try Ollama first (primary conversational engine) then llama.cpp as alternative. Both use the existing single background worker, queue (8 max, player priority), cancellation and 15 s deadline; the game thread never waits for inference.
- Output remains plain sanitized ASCII chat text (no command execution, no admin/RCON, no secrets, no quotes/semicolons/backslashes/control characters). Model output is never parsed as a command.
- Server-side `g_parazitAIChat` (`0` compiled default, `1` shipped in `parazit/parazit.cfg`) enables the free-form layer independently from the deterministic assistant and HUD.

## Configuration

| CVAR | Compiled default | Shipped | Meaning |
| --- | --- | --- | --- |
| `g_parazitAIAssistant` | `0` | `1` | `0` off, `1` verified private help, `2` local AI worker (latched) |
| `g_parazitAIOllama` | `0` | `1` | Enable loopback Ollama backend (latched) |
| `g_parazitAIOllamaModel` | `qwen2.5:1.5b` | `qwen2.5:1.5b` | Installed Ollama model name (latched) |
| `g_parazitAIChat` | `0` | `1` | Enable free-form general chat answers (latched) |

## Local model benchmark (Windows host, 2026-12-28)

Direct loopback `/api/generate`, one model loaded at a time, prompt "Say hello in one short sentence.", `num_predict=24`, `num_ctx=512`, `temperature=0.2`, `think=false`; results saved in `evidence-410/hybrid-model-benchmark.json`.

| Model | Size | First request (cold/load) | Warm request | Notes |
| --- | --- | --- | --- | --- |
| `qwen2.5:1.5b` | ~1.0 GB | 3.06 s | 0.16 s | Selected default for CPU/i7-3770-oriented use |
| `qwen3.5:4b` | ~3.3 GB | 48.68 s | 1.40 s | Too slow cold; exact `qwen3:4b` tag was not present in the local Ollama library |
| `parazit-coder:latest` | ~3.3 GB | 39.98 s | 1.41 s | Coding-oriented fallback; slower than 1.5B |

All tested models ran sequentially and were unloaded between tests. `qwen2.5:1.5b` is the recommended default for a 4-core/8-thread Intel i7-3770 class CPU without AVX2; exact AVX2-free hardware validation on the physical Debian server is still pending.

## Live in-game validation

ET Legacy 2.86.2 with the new x86 modules and `g_parazitAIChat 1`, Ollama `qwen2.5:1.5b` warm:

- `!ai tell me a joke` returned a model-generated joke.
- Follow-up `!ai what did i just ask me` used the stored conversation context in the prompt (small-model accuracy remains limited).
- `!ai calculate 12*12-6` returned deterministic `Result: 12*12-6 = 138` without invoking a model.
- `!ai which class is best for me?` still uses the constrained A-F selection path and returns the verified Medic answer.
- HUD ONLINE state and all prior HUD captures remain unchanged; free-form replies arrive as private `[PARAZIT-AI]` answers and do not require the HUD.

## Limitations and remaining gates

- Natural-language quality is bounded by the local 1.5B model and the 120-character chat response limit; this is a free local assistant, not a cloud LLM.
- Funny Bot and Omni-bot share the server runtime and existing human-like AI systems, but direct bot-initiated free-form model conversations are not enabled (they remain deterministic/opt-in to protect server CPU and avoid bot spam).
- Model tests on Debian 13 and the physical i7-3770 are not complete; QEMU/virtualized results must not be reported as physical validation.
- 4.1.0 remains unreleased/experimental until all mandatory gates are evidenced.
## Optional AI-generated Funny Bot chat (4.1.0)

`g_parazitFunnyBotAIChat` (compiled default `0`, optional opt-in) lets Funny Bot AI request ambient free-form lines through the same single worker queue. Ambient requests have lower priority than player questions, use a bounded 18 s request interval, one worker slot, sanitized ASCII output, and pass through the existing Funny Bot global/minute spam quotas, ignore lists and safe `FunnySendChat` serializer. Contexts rotate through kills, deaths, tactics, rival arguments, jokes and objective warnings; deterministic Funny Bot messages/commands/Gavrila sounds remain the fallback and are never replaced. AI output is chat only and can never execute commands. Live bot-chat runtime validation on ET 2.60b/ET Legacy is still pending; compile/CTest and deterministic integration are passing.

## Model coverage note

The 2026-12-28 local benchmark covered the three models actually installed in the offline Ollama library (`qwen2.5:1.5b`, `qwen3.5:4b`, `parazit-coder:latest`). Qwen 2.5 3B, Qwen 3 4B exact, Qwen 2.5 7B and Gemma 3 4B were not present locally and were not downloaded or claimed as benchmarked; the exact Qwen 3 4B tag must be supplied/verified before any recommendation. Upstream licenses remain with their publishers and the mod does not redistribute model weights. AVX2-free physical i7-3770 validation remains a release gate.
## Physical llama.cpp endpoint integration (2026-12-28)

- New latched CVAR `g_parazitAILlamaPort` (compiled default `8089`, shipped `parazit.cfg` value `11434` for the physical server). llama.cpp uses its OpenAI-compatible `POST /v1/chat/completions`; Ollama uses `POST /api/generate`. The bridge performs automatic backend detection per request: a wrong API shape/404 or connection failure falls through to the other loopback backend, with deterministic fallback when both are unavailable.
- Physical server details supplied by the operator (not independently measured from this host because SSH port 5525 rejected BatchMode publickey/password): `/opt/parazit-ai/`, permanent `parazit-ai.service`, endpoint `http://127.0.0.1:11434/v1/chat/completions`, health `http://127.0.0.1:11434/health` OK, llama.cpp build 13760 / commit 5f7397193 compiled for Ivy Bridge, Qwen3-4B-Q4_K_M.gguf, 2 CPU threads, CPUQuota 200%, MemoryHigh 4G / MemoryMax 5G, context 2048, parallel 1, Nice 15, RSS ~2.7 GiB, physical benchmark 5.80-6.22 tokens/s, API cost zero. The model and endpoints must remain bound to loopback; port 11434 must not be exposed publicly; no API key is required for loopback.
- Response sanitization: `CleanModelText` removes `...`/reasoning tags, Markdown emphasis/headings/code fences, JSON braces/brackets and backticks before strict ASCII `DisplayText` validation; unsafe or oversized output is rejected, never executed. Markdown/JSON/reasoning output never reaches game chat.
- Local physical-server commands cannot be run from this host; use `deploy/physical-validation/` with `ssh -p 5525` from an authorized operator shell.
## Native llama.cpp API detection and response policy

- Native llama.cpp server is verified at `http://127.0.0.1:11434` with OpenAI-compatible `GET /v1/models`, `GET /health` and `POST /v1/chat/completions`; `/api/generate` is Ollama-only and is not assumed for llama.cpp.
- Exact physical model ID reported by operator: `/opt/parazit-ai/models/Qwen3-4B-Q4_K_M.gguf`. `LocalCompletion` queries `GET /v1/models` (1.2 s probe budget), caches the returned ID for 10 minutes, and falls back to local alias only if metadata is unavailable. Shipped public config leaves `g_parazitAIOllamaModel` empty and `g_parazitAIOllama 0`; Ollama remains fully supported when the operator enables it and sets a valid Ollama model.
- Qwen3 thinking is disabled in requests (`chat_template_kwargs.enable_thinking=false`, `think=false` for Ollama) for short game responses. Max output is 48 tokens for chat (25 s deadline, HTTP cap 25 s) and 4 tokens for class selection; prompt history is bounded. General replies are cached 5 minutes (16 entries) alongside the selection cache.
- Knowledge base facts/math calculator still return instantly before any model call; responses are concise ASCII/ET-color-safe plain chat, Markdown/JSON/reasoning tags stripped.


## Remote staging client transport

SSH `-L` forwards TCP only and cannot carry ET 2.60b/ET Legacy UDP gameplay. Remote clients must use the staging-only WireGuard UDP tunnel (ET connect address `10.77.0.1:27961`, WireGuard UDP 51820 allowlisted to operator IP, DNAT only on wg interface to `127.0.0.1:27961`). AI port 11434 remains loopback-only. See `deploy/physical-validation/wireguard/README.md`.
