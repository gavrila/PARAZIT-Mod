# Implementation progress

Active milestone is 2.6.x on `parazit-2.6-development`. Baseline release is `v2.5.3` (`0c146a1`). The 2.5.3 package pipeline passed. Local two-client announcement validation passed.

The full scope is recorded in MASTER_ROADMAP.md. Production coordinates were omitted from the public copy.

## Grenade Throwback

Added the optional native /throwback command, with the original projectile, owner, fuse, and shared redirect cooldown. The C++ throwback rules test and v2.5.3 connection announcement unit test passed locally. Generated server configuration has 364 unique registered CVARs. Multiplayer runtime and CI results are pending.

## Stable 2.5.3 connection-announcement runtime gate

Verified the release SHA-256 manifest for the official Linux x64 and Windows x86 archives and the official PK3. Ran ET Legacy 2.86.2 on an isolated Debian 13 VM and two Windows ET Legacy 2.86.2 clients. A guest-local UDP relay supplied a fixture address that the bundled legacy GeoIP database resolved as country ID 184.

- Oasis, North Africa Campaign. The observer logged one masked Romania announcement for the second client. The second client logged its own announcement once.
- Client re-entry. The observer and reconnecting client each logged one new masked Romania announcement.
- An Oasis map restart ran each existing client's Begin path without another connection announcement.
- The match timer ended Oasis and the server advanced to Battery at Campaign index 1. Both clients loaded Battery and no connection notices were duplicated.
- With country flags disabled on the fixture, the observer and the newly joining client each logged one masked IPv4 announcement with no country text.

This gates the connection announcement on the tested engine pair. The wider 2.5.x compatibility matrix and 2.6.x throwback gameplay validation remain open. No production service was used.

## Weapon drop

Dropped Kar98 and Carbine weapons now transfer both rifle-grenade pools and clear those pools on the donor. An ownership check rejects attempts to spawn duplicate drops. Mounted and deployed state blocks manual drops. Runtime validation and broader primary reserve preservation remain open.

Primary reserve rounds now follow ordinary dropped weapons. A reserve shared by another held weapon stays with its holder. Pickup observes the existing reserve cap. This state is server-side; stock snapshots are unchanged. Retest ordinary and shared-ammo cases along with the rifle-grenade fix.

## Ammo drop

Added the optional native /dropmagazine command. A pack uses the existing ammunition pickup model. It carries one full magazine from the donor's reserve, expires at the configured lifetime, and can be collected once by a compatible teammate with sufficient capacity. No XP is generated. The local C++ capacity test and generated configuration validation passed; multiplayer and CI validation are pending.

## Dynamite variants

Added two original unarmed charge models and textures with the archived client preference cg_parazitDynamiteVariant. The armed charge retains the base model and fuse signaling. MD3 and TGA structure and deterministic regeneration passed local checks. Renderer and gameplay verification remain pending.

## Explosion effects

Added optional bounded close-range smoke and debris. cg_parazitExplosionDetail defaults to 0 for stock effects. Level 1 adds two smoke puffs, and level 2 adds up to four puffs and four debris fragments. Renderer validation, lighting, and audio improvements remain open.
