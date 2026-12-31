# 4.2.0 validation

The maintainer explicitly waived live ET Legacy validation on 2026-12-31. Automated CI and release package checks remain required.

## Revised candidate checks

- PASS: native Linux x86_64 game, cgame and UI module compilation/link with GNUmake, explicit linux64 platform profile and -O0. This is a local verification build, not a release build.
- PASS: staging PK3 verification, ZIP CRC, 378 files, all 28 tactical icons and kick media, no removed weapon assets.
- PASS: configuration release (5 tests), UI regression (7 tests), Funny Bot documentation (4 tests), standalone tactical authorization, kick rules and AI welcome/catalog regression.
- PASS: generated server/client configuration and CVAR history, AI knowledge source freshness.
- BLOCKED: GNUmake full package path requires m4, unavailable in this environment. Python staging PK3 builder succeeded instead.
- NOT TESTED: live ET Legacy two-client checks, 12 bots / 15-minute run, physical Windows and live AI runtime on this candidate. No 100-restart stress test required.
- PASS: GitHub Actions for gameplay commit 34b99cf: Build Documentation (52969406372), Quick Build Mixed (52969406223), Quick Build Linux64 (52969406233), Build Multi-Platform (52969406290).
- Final publication build must pass on the release tag. No production services have been touched.
