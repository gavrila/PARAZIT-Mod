# Resume

> **Maintainer scope update (2026-12-16):** Retire M1 Bazooka, Panzerschreck, BAR, StG44, MP34 and PPSh. Remove their dedicated assets, active selection and settings. Restore stock ET Panzerfaust assets, keeping its missile camera and guidance. Preserve other approved 3.0.0 features and the previous permanent removals. Reserve former IDs/statistics for compatibility. Earlier plans and evidence below are historical where inconsistent; do not reintroduce the withdrawn arsenal. Final current-head CI and runtime validation remain pending.


Read MASTER_ROADMAP.md and IMPLEMENTATION_PROGRESS.md, then verify the tip of `parazit-2.6-development` and the current CI runs for draft PR #17. Use one writer per checkout.

The isolated v2.5.3 connection-announcement gate passed. Dedicated-engine tests on Oasis passed for Grenade Throwback and for exact Kar98 and Carbine ammunition transfer. The shared-reserve Luger case also passed. Interactive client checks remain open. Continue the arsenal protocol audit while those checks are pending. The four remaining stock weapon slots do not accommodate all nine weapons as independent wire IDs. Develop the compatible selection and serialization approach without changing the engine player-state layout, and update the roadmap with the chosen architecture before assigning new IDs.

Keep production outside development and release validation.

Check CI for the explosion audio commit. In isolated runtime, compare explosion detail 0 and 2, check sound attenuation and verify the default mix. Then continue the lighting work and weapon serialization audit.

The Linux build at `12012c5` passed. The isolated Windows clients verified country and masked IPv4 announcements through reconnect and Oasis `map_restart`. The real Oasis dedicated-engine collision test passed both clear and blocked secondary shove cases. At `9f7a033`, the full multiplatform, quick mixed, quick Linux and documentation workflows passed. The isolated Windows client loaded the alarm-enabled cgame and UI with pure package checks enabled. Next, use the complete Linux CI artifact and the matching fixture PK3 to verify graphical join on Oasis. Then verify the alarm bell with the targeted steps in MANUAL_GAMEPLAY_TESTS.md.

## Arsenal protocol implementation order

Use stable logical variant IDs distinct from engine weapon IDs. Reserve wire slots 60–63 for carrier classes only after verifying all class-specific prediction paths. Camera, ammunition sharing, limbo, statistics, and inventory must distinguish the logical variant from the carrier.

Prototype rifle variants on a single carrier. Resolve the equipped variant on the server before damage, ammunition grants, drops, or bot decisions. Carry the variant with dropped items and missiles for their full lifetime, independently of the current owner. Send capability-checked variant metadata using the existing mod messaging infrastructure. Treat missing or stale metadata as unsupported and fall back to stock selection. Preserve the existing player-state layout, database weapon indices, and map entity behavior.

The first compatibility gate is a stock player and two different variants firing, dropping, and recovering their weapons during one match. Repeat after reconnect, slot reuse, and Campaign transition. Add launcher and scope carrier logic only after that gate passes.

The stock weapon-bank gate passed on isolated Oasis at 4137fc8. The experimental carrier now has a mod-side primary bank slot. The next step is a server-owned rifle selection, enabled only for the isolated build until its gameplay gate passes. Use the existing `BG_FindAmmoForWeapon`, `BG_FindClipForWeapon`, and `BG_WeapStatForWeapon` paths as the wire-weapon boundary. Audit the Omni-Bot weapon translation and multiview telemetry before activating a new slot. Keep 61 through 63 free until the compatibility gate can exercise stock and variant weapons together.

For the first rifle asset, use the wartime fixed-stock M1 Carbine silhouette and finishes. Use the opposing side profiles in Figure 5 as visual reference and author original geometry and textures. [M1 Carbine from Omaha Beach, June 6, 1944](https://americansocietyofarmscollectors.org/wp-content/uploads/2019/06/2013-B108-M1-Carbine-From-Omaha-Beach-June-6-1944.pdf#page=4).

### WWII arsenal package

The generated models, textures, icons, attachment meshes and client media definitions now cover all nine weapons. The M1 Carbine has the existing native test path. Next finish first- and third-person animation, distinct audio assets and native carrier selection without assigning nine fixed wire IDs. Extend the existing Limbo weapon selection after server validation is in place. Continue automated checks. Run the consolidated interactive pass after assembling the complete development package.

Player rendering and firing sounds now resolve the synchronized variant for the shared rifle slot. The five media package checks pass, and the changed weapon renderer cleared its isolated Linux syntax check. Reload and empty-trigger audio now share the variant lookup. Omni-Bot currently reports unknown weapon slots as ET_WP_NONE. Keep experimental carriers out of bot loadouts until their behavior is verified. Next prototype the automatic carrier under the existing compatibility gates. Multiview ammo telemetry already reads via shared ammo and clip indices.

Linux syntax checks for the variant rendering and handling changes passed at 946014a. The game now stores carried variant identity in slot 9 of the existing 16-entry player-state stats array. Spawn, drop and pickup keep that value synchronized with the carrier ownership bit. The same stat is available to shared movement prediction for automatic variants. Next add carrier slot 61 and use the stat for variant-specific clip sizes and fire intervals.

Wire slot 61 is reserved in the shared weapon tables. The BAR, DP-27, MP38, MP41 and Beretta now have explicit game-balance profiles with a compile-time roster check. Slot 61 remains unavailable in loadouts. Next add the carrier item and shared movement use of those profiles, then wire authoritative loadout selection and variant damage scripts.

Linux syntax checks for the shared tables, session identity, server scripts and dropped-item handling passed at f25267f. Shared movement now reads the automatic profile from the player state when checking reloads, sizing magazines and scheduling repeat shots. Invalid variant IDs cannot fire the automatic carrier. Next register the item with server-side grant and pickup validation, then pass the logical ID as an optional final team-command argument and latch it with the requested primary.

Linux syntax checks for the shared movement timing changes passed at 27880ec. The new automatic item is appended to preserve existing item indices, and its dropped model is resolved by validated variant ID. Automatic grants and pickups are blocked until a validated loadout can supply the ID. Next thread the optional team-command ID through SetTeam and G_SetClientWeapons, including the same-team path and setup reset.

Linux server/client syntax checks for the gated item passed at d83d6db. The team command accepts an optional one-digit automatic variant ID. Same-team and team-change paths validate its carrier, team, class and isolated opt-in before latching. Ordinary team commands retain their existing argument list. Next validate the latched ID again at spawn, enable native clip and reserve grants, and add authoritative damage and drop/pickup support before exposing the new choices in Limbo.

Linux syntax check for the automatic loadout command passed at 1c53b45. The server now resolves automatic hitscan damage, spread and kill attribution by validated variant ID, including headshots and friendly-fire reflection. Automatic grants are still gated off. Next grant the variant at spawn and preserve its ID across drop and pickup. Keep separate arsenal statistics because the stock statistics message uses a fixed-width mask.

Linux syntax checks for the automatic hitscan and obituary code passed at 247a1f5. The shared ammo path now resolves the selected variant for clip size and reserve cap, including ammo packs and the Field Ops crosshair indicator. Manual magazine sharing remains gated until it can distinguish variants using the same wire slot. Next enable the validated spawn grant and implement variant-aware drops and pickups.

Drops and pickups now carry the validated automatic variant ID. A player already holding an automatic variant must drop it before picking up a different variant that shares the slot. The generic give command skips that shared slot. Next enable the validated spawn grant, add the carrier to client weapon cycling, and connect the selection to Limbo.

Valid automatic requests now survive class validation at spawn and receive their own clip and reserve. The shared automatic carrier is in the primary bank, and local media can resolve the verified ID from the player snapshot. Next add the five automatic choices to Limbo, persist selection by logical ID, and make the expanded list fit the available panel.

Linux syntax checks for the automatic spawn grants passed at e96f0ff. Limbo now shows all five automatic variants in their approved classes with distinct cards. Its expanded rows fit the available vertical space, and the latched variant distinguishes the BAR from DP-27 when the panel reopens. Next use variant media for the equipped HUD icon and add the scoped carrier, followed by launcher integration.

Linux client syntax checks for the Limbo variant selection passed at 23ae53e. The equipped HUD and multiview now use the same weapon media as the player renderer, including distinct icons for carriers shared by several variants. Next add the Enfield scope with an isolated aim toggle and the existing scope presentation.

Linux client syntax checks for the variant HUD passed at a279d3c. The Enfield now has reserved wire slot 62, ammunition and obituary data, and a predicted scope toggle. The toggle resets when the player switches away, dies, or mounts a weapon. Next connect the scope state to client FOV and reticle, then add a validated grant for Allied Covert Ops.

The Enfield scope state now drives the existing scope reticle, zoom and mouse sensitivity in live play, follow view and demos. The first-person model is hidden only while aiming, and running drops the scope. Next add the Enfield item, validate Allied Covert Ops selection and spawn, and connect the authoritative bolt-action shot.

Linux client syntax checks for the Enfield scope passed at 5ad8720. The isolated Enfield loadout now uses the same validated selection, spawn, drop and pickup paths as the automatic arsenal. It appears for Allied Covert Ops and fires a native bolt-action shot with different aimed and unaimed spread. Next reserve slot 63 and integrate the Bazooka and Panzerschreck under the same test gate.

Wire slot 63 is reserved for the Bazooka and Panzerschreck. Their projectiles carry the variant independently of the shooter and use separate game-balance profiles and kill attribution. Panzerfaust settings still apply only to Panzerfaust rockets. Next enable the launcher loadouts with item registration, reload and selection rules, then connect missile rendering and impact media.

Linux server syntax checks for the Enfield and launcher projectile code passed at 439d4b8. Bazooka and Panzerschreck now appear as isolated Soldier loadouts for their respective teams, use a reloadable single-round chamber, share the Panzer camera setting, and show variant labels. Next complete original missile models, separate statistics and package-level validation before the consolidated interactive pass.

All nine variants now track separate shots, hits, kills, deaths and hit zones during the map. The isolated test command /arsenalstats shows the counters without adding fields to the stock statistics protocol. Friendly hits contribute to the existing team-damage calculation. Next finish the original launcher projectile models and begin a full package build from the verified shared commit.

Linux server syntax checks for the variant statistics passed at f12e397. Both launchers now have reproducible original projectile MD3s, with script references covered by the PK3 validator. Next inspect the multiplatform build for the current PR head, prepare the same-commit development package, and close the remaining animation and audio acceptance gaps before the consolidated interactive pass.

The deterministic regeneration check passed for all 146 combat assets. The full multiplatform workflow 49101663517 is building 4103106. Use only its own module and PK3 outputs for this build check. The consolidated protocol is in TEST_MATRIX.md. While the workflow runs, continue independent media work and hold the documentation checkpoint locally so it does not start an overlapping build.

First-person automatic magazines now use their own animated tag and exact fitted geometry. The DP-27 pan lifts upward and the four box magazines move downward during reload. The PK3 regression verifies the attachment tag and direction. Review the fit in the consolidated interactive pass.

All 151 assets regenerated byte-for-byte at 32092cc. The isolated Linux build runs from ~/arsenal-source-32092cc9fc52-lf under ~/build26.lock. Read ~/arsenal-build-32092cc9fc52-lf.log. The build fixture normalizes the Python launcher shebang and generates the platform metadata with PLATFORM=linux64 and VARIANT=release. The checked-in version metadata still reads 2.5.3; update its source of truth before assembling the 2.6.0 test package.

Native build metadata now identifies 2.6.0 as development, including optimized release-variant builds. Git now pins the directly executed project/info.py script to LF for future exports. The ongoing 32092cc compile verifies the integrated code but predates the version bump, so assemble the test archive only after building an updated commit.

Automatic reload sound timing now matches the detachable magazine animation. The PK3 test verifies the sample length to one animation frame. The five updated WAVs remain original synthesis. The M1 Carbine and MP38 recording sources require sign-in for original downloads, so their references and licenses are documented for comparison.

The 2.6.0 development checkpoint 1215c5a is on PR #17. Its multiplatform run 49102686088 is queued. Fixed third-person animation conditions so automatic and launcher carriers reuse stock SMG and launcher stances, and the scoped carrier remaps only weapon conditions. The isolated Linux build is still compiling its dependencies.

Manual ammo sharing and dropped magazines now check the logical variant before transferring rounds. Identical carriers with different variant IDs cannot exchange magazines. Existing stock ammo compatibility still uses the shared reserve index. Add both transfer paths to the consolidated match check.

Freeze 3ea2f2dc1d59a9bf99209f407d60408b06f92371 for the first 2.6.0 package candidate. Its full GitHub Actions run 49103060366 is queued. The same source snapshot is being staged in the isolated guest at ~/arsenal-source-3ea2f2dc1d59. The local Windows x86 compiler installation uses ~/arsenal-mingw-setup.log. Keep the 32092cc compile and candidate builds serialized under ~/build26.lock. Use the candidate's own PK3 and modules together.

The 3ea2f2d source snapshot unpacked cleanly. The media-only staging archive under ~/arsenal-assembly-3ea2f2dc1d59 passed PK3 verification with 475 entries and SHA-256 339fbec45f7d0cbc04c42e4f681ce40d144b5727af2b04f9f3f41d91dd4e9d97. Public server configs are staged separately. Local candidate compilation will appear in ~/arsenal-candidate-3ea2f2dc1d59.log after the baseline unlocks. Only package the final archive when both candidate module sets pass.

The isolated guest finalizer is ~/arsenal-assembly-3ea2f2dc1d59/finalize_package.py. Its syntax is verified. Once ~/arsenal-candidate-3ea2f2dc1d59.log reports LINUX_EXIT=0 and WIN32_EXIT=0, run it to verify module architecture and version, assemble the PK3 and test ZIP, and write BUILD-MANIFEST.json and SHA256SUMS.txt under verified/.

Retired the superseded 32092cc preflight while its SQLite compiler was still running. Seeded the frozen candidate with the existing Linux x64 SQLite object after comparing its source, header, build rules, platform and optimization flags. Its SHA-256 is 2de47bb6a15f4823503a4cece9fd5f7af236657d8074a032cf9b55112fbb8d64. The exact 3ea2f2d build is now running. Its Linux and Windows module logs are ~/arsenal-linux-3ea2f2dc1d59.log and ~/arsenal-win32-3ea2f2dc1d59.log.

A single guest packaging process now waits on ~/arsenal-candidate.lock and writes ~/arsenal-finalize-3ea2f2dc1d59.log. It requires both successful builds, checks Windows x86 runtime imports, assembles the test archive, and verifies all published checksums locally. If the guest restarts, recover from the last build log before starting a replacement process.

The consolidated Campaign fixture is staged at ~/arsenal-runtime-3ea2f2dc1d59/parazit/arsenal-campaign-test.cfg. It uses a fresh home directory, pure matching assets, the existing isolated ET Legacy engine and North Africa Campaign, with MapVote and Advanced Rotation disabled. Install only the verified candidate archive before starting the fixture.

Linux qagame for 3ea2f2d linked. It identifies as PARAZIT-Mod 2.6.0, is ELF x86-64, exports dllEntry and vmMain, and has SHA-256 04057f1a225ba640646ae3d2f31fb13a9acd5fbf43f49b7b4df6121db3f0781f. Linux cgame and UI are still compiling. Keep runtime checks consolidated after the Windows modules and PK3 are assembled.

Linux x64 build for 3ea2f2d passed with LINUX_EXIT=0. The cgame and UI modules are x86-64 ELF, report 2.6.0 and export dllEntry and vmMain. Their SHA-256 digests are e9c3cc81ae25109386856e845e0438c9260cf4bcb1e5f80ddfdfde1fe2483db3 and 959e3993ef17315c4e7fc588ddb02f42bf8dfde6bd960d007205173de1239e82 respectively. Windows x86 compilation started automatically.

The 3ea2f2d test ZIP verified on Linux x64 and Windows x86. Both Windows clients loaded the matching PK3 and entered the isolated pure Oasis server. The game accepted the BAR and MP38 loadouts. Initial firing counters were inconclusive during match startup. Repeat firing and reload after Campaign enters live play. The next candidate is needed to verify the shorter and fitted Limbo labels and the cleaned config in the assembled package.

Use e5113210b37c for the current 2.6.0 test candidate. Both client targets rebuilt after the Limbo label fix. The validated test ZIP and its manifest are under work/linux-validation/arsenal-e5113210b37c on the host. ZIP SHA-256 is ab412b7f33a4305939357c35c87e1e336f84e490f7ed67aeded3d76245a881ed. The archive has a comment-free parazit.cfg with the same 336 assignments and includes the new CVAR and Arsenal pages. The isolated guest runtime is ~/arsenal-runtime-e5113210b37c, forwarded on 127.0.0.1:27992. Two Windows clients were started against this package. Read their etconsole.log files under allies/parazit and axis/parazit in the candidate directory. Verify live-game fire, reload, variants and Limbo before any release.

## PARAZIT-Mod 2.6.0 release scope

The published backup branch `backup/2.6.0-nine-weapon-arsenal` preserves
the nine-weapon development state at `17c2454`. The active 2.6.0 release
contains only M1 Bazooka (ID 2) and Panzerschreck (ID 8).
Retired item and protocol positions remain reserved. Keep the existing
SERVER INFO buttons and Player Profile navigation. No work beyond 2.6.0
is authorized under this release order.

Next: finish retired gameplay-path cleanup and enable the remaining
launchers with a safe server opt-in. Complete the Profile menu and
launcher asset audits, then build and test the exact candidate on an
isolated server. The e5113210b37c fixture predates this scope change.
Do not merge, tag, or publish before the final release gates pass.

Launcher authorization now uses latched server CVAR `g_parazitLaunchers` (default 0) and the existing userinfo capability. Use `+set g_parazitLaunchers 1` for the isolated Campaign runtime. Test without enabling cheats.

Build checkpoint: candidate `6b6274953af3` is on PR #17. Its isolated
guest checkout is `~/release-6b6274953af3` and the single build log is
`~/rebuild-release-6b6274953af3.log`. The corrected build generates
platform metadata with explicit `PLATFORM` and `VARIANT` environment
values. Wait for LINUX_EXIT and WIN32_EXIT before staging a new runtime
fixture. The former nine-weapon pack must not be used for release tests.

Profile text fitting was added in `0037611`. The current branch also
includes original launcher flash effects and additional MD3 structure
checks. The `6b6274953af3` guest build is a preliminary smoke-test
candidate. Do not treat it as proof for the final commit. Its dev
assembler and Campaign fixture are `~/assemble-soldier-candidate.py`
and `~/stage-soldier-campaign.sh` respectively.

The exact `1a51994492a3` smoke-test package used verified Linux server
and Linux/Windows client artifacts from GitHub Actions. Its host fixture
is `work/linux-validation/ci-1a51994`. The current runtime is the pure
Campaign fixture `~/qa-soldier-campaign-1a51994492a3` on localhost
port 27992. Both Windows clients loaded the PK3 and spawned on the
intended teams. Engine screenshots confirmed the two first-person
models render without the previously reported stretched triangles, but
showed that the original rigs lacked visible gloves. Follow-up media
adds original gloves and cuffs. Repeat rendering and firing on the new
package. The first run did not confirm firing counters or render Limbo.
The test VM has no Omni-Bot library and that gate remains open.

The exact `512d2600d8b4` candidate passed all 27 multiplatform CI jobs
and all 20 artifact checksums. On the isolated Campaign server both
launchers fired and reloaded from 0/2 to 1/1. Both Soldier Limbo cards
rendered. The host capture folder is `work/linux-validation/ci-512d260`.
Limbo displayed zero because the shared launcher carrier maps to
`WS_MAX`. The follow-up requests the selected variant's server-side
stats and rejects replies for other variants. Build both modules from
the follow-up commit and retest that each launcher shows one shot after
firing and the other launcher's counter remains independent. Stable
publication remains gated on the remaining runtime checks.
