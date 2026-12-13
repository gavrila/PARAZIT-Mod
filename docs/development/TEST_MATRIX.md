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

## Consolidated WWII arsenal pass

Run deterministic generation, native compilation and PK3 checks during development. Run the interactive pass after both launchers are present in the development package. For each weapon confirm the correct Limbo team/class availability, selection persistence, first- and third-person visuals and effects, drop/pickup and ammo, reload behavior, sound, kill notification and independent stats. Repeat in Campaign across changes of map and client slots, then verify Omni-Bot and supported client targets.

### Isolated test setup

Use the modules and PK3 from one verified build. Start an isolated server in Campaign with cheats enabled, and opt both development clients in with `setu cg_parazitRifleTest 1`. Record the commit SHA, package SHA-256, server and client architectures, and each map result. Keep an unmodified client connected for the compatibility checks.

| Check | Evidence to record |
| --- | --- |
| Limbo | All nine icons and names appear only for their intended team and class. Allied Soldiers can distinguish the BAR, DP-27 and Bazooka. Reopen Limbo and confirm the last selected variant and all stock options. |
| Inventory | Fire and reload each weapon. Compare clip and reserve to its profile. Drop, recover and inspect the same variant on both clients. BAR and DP-27 reserve rounds must stay separate. Verify ammo packs and the Field Ops crosshair indicator. |
| Scoped rifle | Alternate attack toggles the Enfield scope. Verify zoom, reticle, mouse sensitivity, and that running, dying, or switching weapons clears aim. Stock scoped rifles retain their behavior. |
| Launchers | Verify the distinct missiles, single-round reload, hit effects, obituary and inset camera. Change weapon before impact to confirm the attribution still names the fired launcher. |
| Stats | Compare `/arsenalstats` before and after each weapon's shots, hits and kills. Check that the normal stats panel and friendly-fire treatment still work. |
| Media | Verify model attachment and magazine alignment in both views. Listen to close, distant, empty and reload cues, and compare the firing audio to the licensed references. |
| Campaign | Repeat selection and variant visibility after a map change, reconnect and slot reuse. Verify one country and masked-IP announcement per true join. Keep MapVote and Advanced Map Rotation disabled. |

The automated package suite also verifies that each launcher script references its own distinct, structurally valid missile MD3 and the rocket trail. Run all six package cases against the same source commit used to build the native modules.

## Revised 2.6.0 candidate

- Six combat media package tests passed on the revised two-weapon source.
- Deterministic generation reproduced all 42 tracked combat media assets.
- Static diff from the arsenal backup confirms the SERVER INFO menu
  definitions and front-end menu injection were not changed.
- PR #17 is open in draft. Exact-head GitHub Actions and local Linux x64 and
  Windows x86 builds are in progress. This is not a release commit.
- Runtime launcher, Omni-Bot, UI aspect-ratio, clean install, upgrade,
  database-preservation and full multiplatform checks remain open.
