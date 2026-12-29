# PARAZIT-Mod 4.1.1 - Advanced AI & Funny Experience

Release notes (in progress until final validation and publication).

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

See [TEST_REPORT_4.1.1.md](../TEST_REPORT_4.1.1.md) for exact builds, tests and
staging evidence. Unperformed checks are listed as NOT TESTED / BLOCKED and
never claimed as PASS.
