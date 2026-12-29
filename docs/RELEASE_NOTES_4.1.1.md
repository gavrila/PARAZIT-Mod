# PARAZIT-Mod 4.1.1 - Advanced AI & Funny Experience

Release notes - final validation record is in `TEST_REPORT_4.1.1.md` (repository root).

## Highlights

- Language CVAR fix (0 off, 1 EN, 2 RO, 3 HU, 4 PL, 5 mixed) across every
  language-aware Funny Bot/AIHuman system, including ambient AI bot chat.
- Automatic local language detection for EN/RO/HU/PL/DE/FR/IT/ES without extra
  LLM calls, with per-player memory and explicit-prefix compatibility.
- Unified scoped profanity engine (modes 0-3, chance 0-100, scope bitmask
  0-127), deterministic enforcement and backward-compatible defaults.
- Ten AI personalities, emotional voice bias, eight Funny AI events and
  advanced live/intermission AI Commentator backed by real events.
- New instant localized commands: `!aijoke`, `!airoast`, `!aistats`,
  `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout`.
- Response styles 0-5, cache keys with language/style/profanity, adaptive
  load protection and instant local answers.
- Complete `parazit.cfg` AI section reorganization with metadata and six
  example configurations.
- New README homepage, promotional illustrations in `docs/images/4.1.1/`
  (clearly labeled as mockups), updated Wiki/docs/test report.

## Validation summary

Validated with local MSVC x64/x86 builds, CTest 40/40, configuration/knowledge/
shell/docs audits, GitHub Actions cross-platform builds and isolated physical
Debian 13/i7-3770 staging with ET Legacy 2.86.2 and temporary Qwen3-1.7B
Q4_K_M on loopback 11435. Production service (27960) and production AI
service (127.0.0.1:11434) were never modified; staging was stopped and
temporary model files removed.

Unperformed checks are listed as NOT TESTED / BLOCKED in `TEST_REPORT_4.1.1.md`
and are never claimed as PASS. Known limitations: original ET 2.60b is not
physically re-tested in this version (compatibility code preserved); 21 Gavrila
WAV paths remain absent from audited archives; advanced intermission
POTM/summary fix is unit tested but not captured live; named command routes are
unit tested and shared live handler/`!aiabout`/`!aijoke` exercised live;
simultaneous physical two-client concurrency was not repeated live (queue and
per-player language isolation unit tested).
