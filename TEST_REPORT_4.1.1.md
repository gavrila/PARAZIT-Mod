# PARAZIT-Mod 4.1.1 test report

Status: development validation in progress (updated with final CI and staging
results before stable publication). No unperformed test is marked PASS.

## Automated unit and build checks

| Check | Result | Evidence |
| --- | --- | --- |
| Local MSVC x64 Release build | PASS | CMake build of game/client modules |
| Local MSVC x86 Release build | tracked in CI | GitHub Actions Windows 32-bit |
| Local CTest suite (40 tests incl. new `parazit_ai_411`) | PASS (40/40) | Windows x64 Release ctest |
| `parazit_ai_http_mock_test.py` + AI runtime mock | PASS | CTest |
| Configuration/CVAR generation and release audit | PASS | `generate_server_configs.py --check`, `generate_client_reference.py --check`, `generate_cvar_history.py --check`, `rebuild_configuration.py --check`, `configuration_release_test.py` |
| Knowledge catalog current/source-grounded | PASS | `generate_ai_knowledge.py`, `parazit_ai_knowledge_source_test.py` |
| Shell script LF/syntax check | PASS | `build-tools/check_shell_scripts.py` |
| Funny Bot docs guard | PASS | `parazit_funny_docs_test.py` |
| Visual docs links/images | PASS | `visual_docs_test.py` |
| GitHub Actions cross-platform matrix | tracked in PR | build-multiplatform, quick tests, docs, release preflight |

## Feature coverage added by `parazit_ai_411_test.cpp`

- Language CVAR mapping (0/1/2/3/4/5) and selector language tables.
- Automatic detection for RO (with/without diacritics), HU (with/without
  accents), EN, PL, DE, FR, IT, ES; ambiguous/short questions not confident.
- Per-player language memory, switching between consecutive questions,
  explicit prefix overrides, fallback CVAR and language isolation.
- Profanity modes 0-3, chances 0/25/50/75/100, scope bitmask, all-language
  enforcement, factual/CVAR preservation, idempotence and 120-char limit.
- All ten personalities, deterministic/random assignment, style decorations,
  profanity bias and invalid value clamping.
- All eight Funny AI events, individual switches, chances, cooldowns, reset and
  safety (Rage Quit text-only; Sound Reaction uses existing sound hint only).
- Commentator live events, friendly fire, objectives, dynamite actions,
  comeback/last-minute logic, cooldown, intermission POTM -> summary -> result
  sequence, reset and localized output for all events.
- All new and existing assistant routes, help content, every localized command
  answer, real-values usage, cache keys (language/style/profanity), prompt
  limits and localized fallbacks.
- Adaptive load protection: queue Busy/Depth, human-priority reservation,
  ambient queue limit, invalid request rejection and clean stop.

## Staging validation (Debian 13, i7-3770, isolated loopback 27961, ET Legacy 2.86.2)

Tracked here after deployment of the validated 4.1.1 Linux module. Production
services (27960 and 11434) are never modified. Items not performed are marked
NOT TESTED with the exact reason.

## Known limitations

- ET 2.60b compatibility code preserved; physical ET 2.60b validation NOT TESTED
  (not a 4.1.1 release gate; ET Legacy 2.86.2 is the official reference client).
- 21 Gavrila WAV paths absent from all audited media archives: text displays,
  audio NOT TESTED; no fabricated or remapped media.
- DE/FR/IT/ES deterministic rule answers are localized; curated model facts
  without translation use English fallback.
