# Implementation progress

Active milestone is 2.6.x on `parazit-2.6-development`. Baseline release is `v2.5.3` (`0c146a1`). The 2.5.3 package pipeline passed. Local two-client announcement validation is open.

The full scope is recorded in MASTER_ROADMAP.md. Production coordinates were omitted from the public copy.

## Grenade Throwback

Added the optional native /throwback command, with the original projectile, owner, fuse, and shared redirect cooldown. The C++ throwback rules test and v2.5.3 connection announcement unit test passed locally. Generated server configuration has 364 unique registered CVARs. Multiplayer runtime and CI results are pending.
