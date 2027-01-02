# PARAZIT-Mod 4.2.1 — Campaign Recovery, WW2 Mission Briefing & Stability

**Development candidate — not a published Stable release.**

## Changes
- WW2 Mission Briefing for Objective and Campaign loading; 116 map previews, 100/100 campaign artwork coverage, original-map and neutral fallback.
- Map-specific descriptions and objective summaries, cleaned display formatting, visible current version.
- Campaign BSP diagnostics, checkpoint recovery and guarded campaign transitions.
- Funny Bot AI: 240 original Romanian EXTREME event replies, 50 matched dialogues, 64 strong interjections; multilingual emphasis localization, bounded anti-repetition and reduced chat frequency.
- Tactical icons, player shove/kick, local GeoIP, existing AI preferences and original Akimbo retained.
- Omni-Bot callback and loader hardening, bounded reports, SQLite retention fixes, memory/network stability improvements and optional HUD message editor.
- Generated public configuration grouped by observed version; 617 active settings; no missing public registered settings, duplicates or unknown names.
- Licensing notices, source provenance and package integrity checks; runtime and independent media stay separate.
- Baseball Bat, Dual Weapons and Server & Clan Rules are not part of this release.

## Validation status
The Linux development snapshot and Windows validation reports are recorded in [TEST_REPORT_4.2.1.md](TEST_REPORT_4.2.1.md). Exact-head CI is tracked on [PR #38](https://github.com/gavrila/PARAZIT-Mod/pull/38).

Stable publication requires final exact-candidate CI, a real ET:Legacy session with 12 bots and one client, the corresponding-source and package preflight, and clearance of the outstanding [Omni-Bot source licensing review](docs/LICENSING.md). No release tag or public server has been modified.
