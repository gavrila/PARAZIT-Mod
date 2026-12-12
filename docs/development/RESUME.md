# Resume

Read MASTER_ROADMAP.md and IMPLEMENTATION_PROGRESS.md, then verify the tip of `parazit-2.6-development` and the current CI runs for draft PR #17. Use one writer per checkout.

The isolated v2.5.3 connection-announcement gate passed. Grenade Throwback and dropped-weapon ammunition changes still need isolated 2.6.x gameplay verification. Continue the arsenal protocol audit while those checks are pending. The four remaining stock weapon slots do not accommodate all nine weapons as independent wire IDs. Develop the compatible selection and serialization approach without changing the engine player-state layout, and update the roadmap with the chosen architecture before assigning new IDs.

Keep production outside development and release validation.

Check CI for the explosion audio commit. In isolated runtime, compare explosion detail 0 and 2, check sound attenuation and verify the default mix. Then continue the lighting work and weapon serialization audit.
