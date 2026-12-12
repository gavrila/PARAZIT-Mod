# Test matrix

| Scope | Required evidence | Status |
| --- | --- | --- |
| v2.5.3 connect announcement | Two ET Legacy 2.86.2 Windows clients and a Debian 13 Linux x64 server; joining and observing client each show one notice per join; reconnect, Oasis map restart, Oasis to Battery Campaign transition, and masked IPv4 with country disabled | Passed with official 2.5.3 assets |
| 2.6.x | Arsenal, inventory, throwback, lifecycle, bots, and legacy clients | Open |
| 2.7.x | API authentication, authorization, privacy, migrations and responsive layouts | Open |
| 2.8.0 | Per-feature regressions, compatibility, assets and packaging | Open |

## 2.6.x verified subsets

- C++ tests passed for connection announcements, grenade eligibility, magazine capacity, and equipment limits.
- Media regeneration and the complete, missing, and altered PK3 cases passed locally.
- The Linux x64 build f556e3a loaded on isolated Oasis and accepted a Windows Engineer client. The newer module and gameplay interactions still require runtime verification.

- At fb763aa, six server/shared translation units and five client translation units compiled into Linux x64 objects locally using the PARAZIT_LINUX64 define. Module linking and runtime behavior are separate, still-open checks for this revision.
