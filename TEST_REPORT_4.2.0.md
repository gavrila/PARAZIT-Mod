# 4.2.0 validation

Prior weapon development evidence is not evidence for the revised candidate. Exact-candidate live validation and multiplatform CI are required before Stable publication.

## Revised candidate checks

- PASS: native Linux x86_64 game, cgame and UI module compilation/link with GNUmake, explicit linux64 platform profile and -O0. This is a local verification build, not a release build.
- PASS: staging PK3 verification, ZIP CRC, 378 files, all 28 tactical icons and kick media, no removed weapon assets.
- PASS: configuration release (5 tests), UI regression (7 tests), Funny Bot documentation (4 tests), standalone tactical authorization, kick rules and AI welcome/catalog regression.
- PASS: generated server/client configuration and CVAR history, AI knowledge source freshness.
- BLOCKED: GNUmake full package path requires m4, unavailable in this environment. Python staging PK3 builder succeeded instead.
- NOT TESTED: live ET Legacy two-client checks, 12 bots / 15-minute run, physical Windows, final multi-platform CI and live AI runtime on this candidate. No 100-restart stress test required.
- The active release channel remains experimental and no production services have been touched. Do not tag or publish Stable until the required gates pass.
