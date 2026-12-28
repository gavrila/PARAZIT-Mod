# Optional Ollama fallback for PARAZIT AI

Ollama support is optional, loopback-only and deliberately narrow. The primary
runtime remains the pinned llama.cpp `b6000` / Qwen2.5-1.5B Q4_K_M server in
`docs/AI_RUNTIME.md`. When the assistant is in mode `2` and the primary
`127.0.0.1:8089` request fails, the same asynchronous worker may use a local
Ollama instance at `127.0.0.1:11434` for the constrained `A`-`F` role-selection
question only. It is never used for unrestricted chat, configuration facts or
commands.

## Configuration

| CVAR | Compiled default | Public template | Meaning |
| --- | --- | --- | --- |
| `g_parazitAIOllama` | `0` (off) | `1` | Enable loopback Ollama fallback for constrained selection |
| `g_parazitAIOllamaModel` | `qwen2.5:1.5b` | `qwen2.5:1.5b` | Installed Ollama model name, for example a model shown by `ollama list` |

Both settings are latched: change them and restart the map/server. The model
name accepts only `[A-Za-z0-9_.:-]` up to 64 characters. The adapter posts to
`http://127.0.0.1:11434/api/generate` with `stream: false`, `think: false`,
`num_predict: 4`, `temperature: 0`, no proxy, no redirects and a 15-second
socket/deadline cap. Only `response` containing exactly one `A`-`F` with
`done: true` is accepted; all other output fails closed.

## Behavior

- **Availability detection:** there is no separate background probe; a real
  assistant selection request is the probe. Successful output advertises
  assistant state `2`; failure silently keeps verified help state `1` and sets
  a 30-second retry delay.
- **Fallback:** try llama.cpp first, then Ollama only if enabled and the
  request is a constrained selection and at least 250 ms of deadline remain.
- **Reconnect:** each new eligible request after the retry delay attempts the
  backends again; no sticky failed state is stored. A restarted Ollama or
  llama.cpp recovers automatically.
- **Timeout/cache/rate limit:** assistant per-client cooldown, pending-request
  limit, queue capacity, 5-minute bounded selection cache and existing minute
  quota apply to all backends. A cached result avoids the model entirely.
- **CPU/RAM:** each backend process is separate from the game server; the
  server only holds the bounded queue and short HTTP buffers. Configure model
  size accordingly; no inference runs in the game frame.
- **Security:** loopback numeric host only, no proxy/redirects, no API keys,
  no external providers, no command execution. RCON and private settings are
  outside the catalog and never sent to a backend.

## Local validation

On the Windows validation host Ollama was already installed with
`qwen3.5:4b` and `parazit-coder:latest`; no new Ollama installation or model
download was required and nothing was deleted. Direct loopback probes to
`qwen3.5:4b` returned `B` in 0.85-1.38 s for a repeated/warm prompt
(`think: false` is required for the thinking model; without it the tiny token
budget exhausted on hidden reasoning). A fresh uncached prompt on the 4B
hybrid model caused full prompt reprocessing and exceeded the 15-second
in-game deadline on this host; the in-game fallback therefore failed closed to
the deterministic unknown answer and the server stayed healthy, while the
primary llama.cpp restart answered the next class-selection query. A closed
port failed closed in about 2.05 s. Offline mock tests in
`tests/parazit_ai_http_mock_test.py` cover valid single-letter replies,
trailing newline, multi-character/unsafe replies, `done: false`, HTTP 503 and
timeout; they run in CTest as `parazit_ai_http_mock`. Keep the configured
Ollama model small/warm (or use the primary llama.cpp runtime) on slower
CPUs; this is a capacity note, not a correctness failure.
## Free-form Hybrid AI (4.1.0)

With `g_parazitAIAssistant 2`, `g_parazitAIChat 1` and `g_parazitAIOllama 1`, Ollama is the primary loopback engine for general free-form questions (with llama.cpp as the alternative); constrained class selection still prefers llama.cpp and falls back to Ollama. Requests remain asynchronous through one worker queue with bounded prompt/output sizes, cancellation, 15 s timeout, sanitized ASCII output and no command execution. Player memory is local and bounded to four exchanges. See `docs/AI_HYBRID.md` for routing, benchmark and live validation.
