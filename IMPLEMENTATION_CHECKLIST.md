# PARAZIT-Mod 4.1.0 implementation checklist

Last updated: 2026-12-27 (release preparation on `parazit-4.1.0-development`).

## Core AI runtime and assistant

- [x] Pinned llama.cpp b6000 / Qwen2.5-1.5B-Instruct Q4_K_M CPU-only AVX runtime
- [x] Exact GGUF size/SHA-256 verification, loopback-only server, safe process options
- [x] Windows Visual Studio 17/18 generator detection, ASCII-safe JSON, 1-8 thread measurement option
- [x] Bounded native queue (8 slots, human priority, duplicate/expiry/cancel/identity/unsafe output)
- [x] Loopback WinHTTP/libcurl transport, strict response parsing, no proxy/redirects
- [x] Optional loopback Ollama A-F fallback with timeout/retry/cache/fail-closed behavior
- [x] Game Assistant routes: `!ai`/`!ask`, `!aihelp`, `!aicvar`, `!aibind`, `!aiconfig`, `!aiobjective`, `!aimap`, `!aifunny`
- [x] Multilingual EN/RO/HU/PL verified responses and localized unknown fallback
- [x] Source-generated knowledge catalog (>1,100 entries) from CVAR references, parazit.cfg, binds, commands sample, map scripts, README/CHANGELOG/docs/Wiki validation and version
- [x] Private delivery, mute/no-spam/anti-flood gates, collision detection, no question logging
- [x] Constrained class-ID selection cache and deterministic fallback when model unavailable
- [x] Server capability gating `parazit_aiAssistant` (0/1/2), client HUD preference and private input binding
- [ ] Approved distressed PARAZIT AI wordmark texture (tricolor text fallback currently shipped)

## 20 approved human-like AI systems (each individually configurable)

- [x] 1 Individual personalities / bounded traits
- [x] 2 Human-like gameplay variation (reaction chance only, no aim/navigation changes)
- [x] 3 Dynamic emotions
- [x] 4 Memory and rivalries
- [x] 5 Tactical commander (real own-team objective progress)
- [x] 6 Natural conversation prompts (deterministic + existing 400 scripts)
- [x] 7 Session-local player recognition
- [x] 8 Arguments/drama
- [x] 9 Dynamic allowlisted sound/command selection bias
- [x] 10 Game Assistant
- [x] 11 Match commentator
- [x] 12 Intermission show
- [x] 13 Human reactions (kills/deaths/medic/ammo/objective/revive)
- [x] 14 Local learning/adaptation statistics
- [x] 15 Dynamic challenges without invented rewards
- [x] 16 Human habits
- [x] 17 Bounded personality evolution
- [x] 18 Local-only AI player profile
- [x] 19 Read-only AI admin status/reset controls
- [x] 20 Event-grounded match story

## Configuration, compatibility, docs

- [x] New server CVARs registered with safe compiled defaults and public template opt-in
- [x] Server/client configuration generators and 5 release configuration tests pass
- [x] `parazit_funnybot_status` extended, `parazit_ai_status`/`parazit_ai_reset` added
- [x] 4.0.5 Funny Bot chat/audio/commands/NCS behavior preserved; no new web admin
- [x] Historical permanent removals respected (no Panzerschreck/Bullet Whizz/Landmine Camera/zombie mode reintroduced)
- [x] AI_RUNTIME/AI_ASSISTANT/AI_OLLAMA/HUMAN_AI/Windows validation/status/benchmark docs
- [x] README, CHANGELOG, CVAR reference/history, Wiki sync mapping, localized indices, configuration/server/management/manual-test guides refreshed
- [ ] GitHub Wiki synchronization verified after push (managed docs/sync mapping updated; release workflow Wiki sync not published)
- [x] Exact-candidate multiplatform CI verified after push: 6ff617b, 25/25 PR #32 checks PASS; CI package artifact 20/20 SHA256SUMS verified locally

## Validation and release

- [x] Windows x86/x64 Release builds, DLL exports/imports/load test, CTest 39/39 each
- [x] Windows-runnable Python suites and Sphinx docs build (final candidate)
- [x] Real model live benchmark + fault injection + Ollama live/offline probe
- [x] AIHuman 20/20 and assistant route runtime smoke test in isolated ET 2.60b
- [x] Final-candidate 15-minute 12-bot/two-map-change stability run: 904.4 s, 45 samples (41 strict steady-state), 0 fatal/error lines, 2 real map transitions, 12 bots 6/6 + real client, 0.85-1.38 s warm Ollama probe and fresh-prompt fail-closed, AIHuman 20/20 + toggle/reset evidence
- [ ] Final package/checksum verification and release publication per `RELEASE_CHECKLIST.md` (WITHHELD: 4.1.0 remains experimental/unreleased until audio/visual, wordmark texture and physical Debian/i7-3770 game-runtime gates are completed)
