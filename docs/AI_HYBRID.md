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
