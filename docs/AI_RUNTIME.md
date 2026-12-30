# PARAZIT-Mod 4.1.0 — local AI runtime (development)

The optional language model is a separate, local process. It is not a replacement
for Omni-Bot and must never run inference inside the game frame. All current
4.0.5 Funny Bot gameplay, chat, sounds and media remain independent. This first
stage installs and benchmarks the engine; **it does not yet enable AI chat in
the game**. No live server is modified by any command in this guide.

## Pinned baseline

| Component | Selection |
| --- | --- |
| llama.cpp | [b6000](https://github.com/ggml-org/llama.cpp/tree/4762ad7316dcdec20016ab5985fb46a27902204d), commit `4762ad7316dcdec20016ab5985fb46a27902204d` (MIT) |
| Model (recommended) | [Qwen3-1.7B GGUF Q4_K_M](https://huggingface.co/unsloth/Qwen3-1.7B-GGUF) (alternative: Qwen3-4B Q4_K_M, never loaded simultaneously) |
| Legacy pinned baseline | [Qwen2.5 1.5B Instruct GGUF](https://huggingface.co/Qwen/Qwen2.5-1.5B-Instruct-GGUF/tree/91cad51170dc346986eccefdc2dd33a9da36ead9), Q4_K_M (Apache-2.0) |
| Model SHA-256 | `6a1a2eb6d15622bf3c96857206351ba97e1af16c30d7a74ee38970e434e9407e` |
| Exact GGUF size | 1,117,320,736 bytes |
| CPU profile | x86-64 AVX; AVX2, AVX512, FMA, F16C, BMI2 and native auto-optimization disabled |
| Runtime | 2 threads, 2 batch threads, 2048 context, one inference slot, zero GPU layers (`--threads` 1-8 is accepted for measured scaling; the default and supported baseline remain 2) |
| Endpoint | `127.0.0.1:8089`, no public listener, no web UI, no inference request logs |
| Request budget (benchmark) | 60 generated tokens, 15-second socket timeout |
| Optional backend | Ollama loopback fallback for constrained class-ID selection only; see [AI_OLLAMA.md](AI_OLLAMA.md) |

The pinned versions are a reproducible initial test baseline, not a claim that
they are the newest or that they have passed a security audit. Future upgrades
must deliberately update the pinned source/model checksums and re-run validation.
The external source and model are never included in mod PK3s or Git commits.

## Debian 13 staging

Prerequisites: a 64-bit AVX CPU, Git, CMake, GCC/G++, make and Python 3.9 or newer.
On a **test** machine install missing packages using
`sudo apt install git cmake build-essential python3`. Run from the repository root:

```bash
bash build-tools/ai/runtime.sh build
bash build-tools/ai/runtime.sh download
bash build-tools/ai/runtime.sh start
```

With the server running, use another terminal:

```bash
bash build-tools/ai/runtime.sh status
bash build-tools/ai/runtime.sh benchmark --rounds 2
bash build-tools/ai/runtime.sh benchmark-select --rounds 2
```

By default files live under `~/parazit-ai-runtime`; select separate test
directories using `--root /path/to/staging` **before** the subcommand. Use
`--port 8089` and `--threads 2` before the subcommand if needed. Stop a foreground
process with Ctrl+C. A failed partial model download must be moved aside before
retrying; an incorrect complete model is never overwritten or started.

For a staged systemd installation, review
[`build-tools/ai/parazit-ai.service`](../build-tools/ai/parazit-ai.service).
Create a dedicated non-root system account named `parazit-ai`, install the
runtime script, verified model and built binary in the specified `/opt/parazit-ai`
layout, and make these files read-only to the service account. After testing
the unit manually, an administrator may install it and use
`systemctl start/status/stop parazit-ai`. It limits CPU to two cores' worth of
time, memory to 4 GiB, and networking to localhost. Do not enable it on the
public server until its measured load and game stability pass.

## Windows x64 staging

Install Git, CMake 3.20+, Python 3.9+ and Visual Studio 2022 Build Tools or
Visual Studio 2026 with the Desktop development with C++ workload. The build
detects the installed Visual Studio generator through `vswhere` (Visual Studio
17 2022 or 18 2026) and targets x64 even if the dedicated ET game server itself
is x86; they communicate via localhost.

```powershell
.\build-tools\ai\runtime.ps1 build
.\build-tools\ai\runtime.ps1 download
.\build-tools\ai\runtime.ps1 start
```

From another PowerShell terminal:

```powershell
.\build-tools\ai\runtime.ps1 status
.\build-tools\ai\runtime.ps1 benchmark --rounds 2
.\build-tools\ai\runtime.ps1 benchmark-select --rounds 2
```

The foreground process can be stopped with Ctrl+C. No service is installed
automatically. Neither scripts nor the unit require API keys. The benchmark
commands default to a 15-second per-request socket timeout; on a slower CPU pass
`--timeout 60`. JSON output is ASCII-escaped so legacy Windows console code
pages cannot fail on Polish or Hungarian response letters.

## Validation

`python3 tests/parazit_ai_runtime_test.py` runs offline against a mock loopback
endpoint. It checks CPU profile, exact-hash gating, failure/size handling,
no redirects/proxy and the four-language benchmark request contract. The
benchmark reports measured latency and completion tokens per wall second;
it is not proof of answer accuracy or ET compatibility. See
[AI benchmark evidence](development/4.1.0-benchmark.md),
[Windows validation](development/4.1.0-windows-validation.md) and
[development status](development/4.1.0-status.md).

The standalone native worker/transport and generated source-verified help
catalog are wired to the optional Game Assistant (`docs/AI_ASSISTANT.md`) and
the 20 deterministic human-like extensions (`docs/HUMAN_AI.md`), covered by
isolated unit/mock tests and Windows ET 2.60b runtime validation. The worker
uses a hard total deadline, a bounded priority queue, main-thread-only delivery
after map/client identity validation, a bounded selection cache and a
deterministic fallback without model access. Optional Ollama fallback is
loopback-only and narrow (`docs/AI_OLLAMA.md`). The model cannot execute
commands, select unauthorized sounds, access secrets, change gameplay directly,
or provide hidden enemy positions. Do not expose either inference listener to
the LAN or internet.


## 4.2.0 AI content, memory and welcome

PARAZIT 4.2.0 keeps the pinned local Qwen3-1.7B Q4_K_M / llama.cpp baseline and
the existing two-thread limit unchanged. The new Extreme content catalog,
welcome system, anti-repetition and SQLite player memory are deterministic local
features and do not call the model for every game event. See
[FUNNY_BOT.md](FUNNY_BOT.md) for all 4.2.0 CVARs, the 5 vulgarity levels
(0 CLEAN through 4 EXTREME), 8 languages, 12,800 replies, 2,000 conversations,
1,600 welcome templates, `parazit_lang`, `parazit_aiwelcome`,
`parazit_aimemory` and the additive `ai_player_memory` table. The added SQLite
work is bounded to cached reads and batched writes on existing connections.
