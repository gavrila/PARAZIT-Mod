# Resume

Read MASTER_ROADMAP.md and IMPLEMENTATION_PROGRESS.md, then verify the tip of `parazit-2.6-development` and the current CI runs for draft PR #17. Use one writer per checkout.

The isolated v2.5.3 connection-announcement gate passed. Dedicated-engine tests on Oasis passed for Grenade Throwback and for exact Kar98 and Carbine ammunition transfer. Interactive client checks and the shared-reserve case remain open. Continue the arsenal protocol audit while those checks are pending. The four remaining stock weapon slots do not accommodate all nine weapons as independent wire IDs. Develop the compatible selection and serialization approach without changing the engine player-state layout, and update the roadmap with the chosen architecture before assigning new IDs.

Keep production outside development and release validation.

Save real screenshots from isolated graphical gameplay for newly implemented weapons and visible features. For each new weapon capture the equipment menu and the in-game weapon and ammunition display. Keep the image files outside Git and share them with the validation results.

Check CI for the explosion audio commit. In isolated runtime, compare explosion detail 0 and 2, check sound attenuation and verify the default mix. Then continue the lighting work and weapon serialization audit.

The Linux build at `12012c5` passed. The isolated Windows clients verified country and masked IPv4 announcements through reconnect and Oasis `map_restart`. The real Oasis dedicated-engine collision test passed both clear and blocked secondary shove cases. Native Linux graphical and interactive equipment checks are still pending.

## Arsenal protocol implementation order

Use stable logical variant IDs distinct from engine weapon IDs. Reserve wire slots 60–63 for carrier classes only after verifying all class-specific prediction paths. Camera, ammunition sharing, limbo, statistics, and inventory must distinguish the logical variant from the carrier.

Prototype rifle variants on a single carrier. Resolve the equipped variant on the server before damage, ammunition grants, drops, or bot decisions. Carry the variant with dropped items and missiles for their full lifetime, independently of the current owner. Send capability-checked variant metadata using the existing mod messaging infrastructure. Treat missing or stale metadata as unsupported and fall back to stock selection. Preserve the existing player-state layout, database weapon indices, and map entity behavior.

The first compatibility gate is a stock player and two different variants firing, dropping, and recovering their weapons during one match. Repeat after reconnect, slot reuse, and Campaign transition. Add launcher and scope carrier logic only after that gate passes.
