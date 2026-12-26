# !help redesign validation

Date: 2026-12-24/25
Branch: `parazit-3.4.0-development` (local only)
Status: **IMPLEMENTED AND RUNTIME VALIDATED** on isolated dedicated server + real ET:Legacy 2.86.2 client

## Implementation

- `src/game/cmd/help_rules.h` (header-only, regression tested): classification and formatting.
  - `Funny Commands`: custom commands loaded from `commands.db` (`Privilege::TYPE_CUSTOM`), never hardcoded.
  - `Admin Commands`: native administration/moderation/permissions/database/PRZAC commands.
  - `Server Commands`: native server/gameplay management and information commands.
  - Exact category titles: `^1PA^3RAZ^4IT^2 Server Commands`, `^1PA^3RAZ^4IT^2 Admin Commands`, `^1PA^3RAZ^4IT^2 Funny Commands`.
  - White command names (`^7`), five aligned columns, column width auto-sized to the longest displayed command, alphabetical sorting, duplicate suppression, category counts in each heading, hidden empty categories, blank line + separator between categories, total count at the bottom.
- `src/game/cmd/Help.cpp`:
  - Collects only commands the invoking user is authorized for (`hasPermission`), deduplicates by name/pointer.
  - `!help` lists all non-empty categories; `!help server|admin|funny` filters a category; `!help commandname` preserves existing NAME/PRIVILEGE/SYNOPSIS/DESCRIPTION output and now denies unauthorized command details.
  - Output is built in `text::Buffer` and delivered through `Page::report` so long command lists (e.g. large `commands.db`) are paged (max 20 lines/page, up to 99 pages) and each printed chunk is bounded to <=1022 bytes by the existing base64 command splitter, preventing reliable-command overflow.
  - Newly added `commands.db` entries appear automatically after `!dbload` (verified live).
- Original 3.2.6 `pak/ui` files and `src/ui/ui_main.cpp` unchanged.

## Automated tests

- `tests/parazit_help_rules_test.cpp`: classification, exact titles/colors, alphabetical/white/5-column layout, auto column width, category counts, hidden empty categories, separator/blank lines, total, filters, deduplication, 215-command layout/pagination input.
- `tests/parazit_production_fixes_test.py`: source guards for grouping, permission check, paged output, exact titles.
- Existing CTest suite remains PASS.

## Runtime evidence (isolated)

Setup: `build/runtime-mandatory-340-fix`, dedicated ET:Legacy 2.86.2 port 27991, real ET:Legacy client (1024x768), `commands.db` with 228 commands initially, then 229 after live `!dbload`; `level.db` with levels 0 (default), 1 (moderator), 2/6 (`+@all`). Evidence: `evidence/shortcut-help-*.log`, `evidence/help-output-page1.png` .. `help-output-page4.png`.

| Check | Result |
| --- | --- |
| Level 0 unauthorized `!help` | Server Commands (9), Admin Commands (2: admintest/resetmyxp), Funny Commands (228); unauthorized `kick` hidden. **PASS** |
| `!help kick` at level 0 | Denied as invalid command, no description/usage leaked. **PASS** |
| Level 1 moderator (`!setlevel 0 1`) | Admin Commands increased to 7 (admintest, freeze, kick, mute, putteam, resetmyxp, unfreeze); `!help kick` showed preserved NAME/PRIVILEGE/SYNOPSIS/DESCRIPTION. **PASS** |
| Level 2 admin + `!help` / screenshots | 47 Server + 46 Admin + 229 Funny = 322 total; categories colored exact codes, commands white, five aligned columns, separators/blank lines, category counts, total at bottom; `help-output-page1..4.png` captured with console visible. **PASS** |
| `!help server` / `!help admin` / `!help funny` | Filters show only selected category and its total; column width adapts to filtered set (e.g. Funny width 8 vs global width 13). **PASS** |
| `!help test4` | Preserved detailed output (NAME test4, PRIVILEGE X/test4, SYNOPSIS, DESCRIPTION "All shortcuts test"). **PASS** |
| Live `!dbload` + new `newfunny` entry | Reload log: 229 commands; `!help funny` heading 229; `newfunny` appears in page 3/last page; at level 2 page 4 shows `newfunny` and total 322 (47 Server + 46 Admin + 229 Funny). **PASS** |
| Bounded/paged output | Level 2 listing split into 4 pages (`--page 1 of 4` .. `4 of 4`), <=20 lines each; no reliable-command overflow or errors in server/client logs. **PASS** |
| Large commands.db (>=215) | 228/229 custom commands displayed across pages; total 322; no duplicates. **PASS** |

## Remaining limits

- ET 2.60b client and ultra-wide/4:3 resolutions were not repeated for this `!help` capture (output uses existing `xpr`/`Page` path unchanged and original UI untouched); 1024x768 ET:Legacy real-client screenshots captured.
- Console screenshots show called page content; individual `!help server/admin/funny/test4` outputs were captured in `shortcut-help-client.log` and visually inspected for layout on page1/page4.

## 3.4.0 fix package

Included in local package `build/release-3.4.0-fix` (branch `parazit-3.4.0-fix`, commit `f705196`, local tag `v3.4.0-rc2`); PK3 SHA-256 `158d2e417945158d232008018c3188fd90c4351fa65c298c8e3bf43ac49488b3`, ZIP SHA-256 `21a3af9ce97be3066c165f7f961f3c39cf0dc7a58ac3af9dc78da9bd9f6fea8f`; original 3.2.6 UI 46/46 unchanged; x64/x86 CTest 22/22 PASS.
