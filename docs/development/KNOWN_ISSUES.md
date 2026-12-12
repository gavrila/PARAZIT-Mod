# Known issues

The weapon ownership bitset has 64 slots with IDs 0–59 already assigned. Verify a protocol-compatible design before exposing nine more weapon selections. The 2.5.3 two-client connection-announcement check passed. The current gameplay evidence is specific to ET Legacy 2.86.2 on Windows and Linux.


The same limit covers the per-player reserve and clip arrays in `src/bgame/q_shared.h`. Ownership checks in `src/bgame/bg_pmove.cpp` use the bitset directly, so extending only the weapon enum cannot provide additional compatible network IDs. ID 59 is already assigned to the Allied bomb. A compile-time guard now enforces the engine ABI limit.
