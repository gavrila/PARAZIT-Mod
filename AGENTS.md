# Project rules

## Public clan profile for every future release

- Add every new bindable player command to `PARAZIT Options > Key Bindings` in the same change that introduces it. Include a descriptive label, help text and any required parameters. Preserve each player's existing keys, warn about conflicts and verify that assigning, clearing and saving the binding works after restart. Cover the menu entry in the command's regression tests.
- Maintain the three public templates under `parazit/`. Preserve their layout and chosen values when adding features. Keep live data and credentials private.
- Add new configurable server switches to `parazit/parazit.cfg`. Review new client controls for `parazit/przac/przac_forcecvar.cfg` and add applicable approved rules exactly once. Keep personal preferences, server switches and commands out of ForceCvar. Update the optional `parazit/parazit-bind.cfg` for new player actions without reusing keys.
- Run `python3 build-tools/generate_server_configs.py`, then `python3 build-tools/generate_client_reference.py`, then `python3 build-tools/generate_cvar_history.py`. Commit the generated package copies and references. Run `python3 tests/configuration_release_test.py` and verify all three files in packaged server configurations. Never auto-execute the player binds.


> **Current development continuation:** Work exclusively on `parazit-3.0.0-development` for the 3.1.2–3.2.2 recovery roadmap. `DEVELOPMENT_STATUS.md` is the current checkpoint; PR #21 and the old development branch are historical. The 3.2.2 candidate is experimental. Keep the existing Stable publication gate until verified runtime evidence and explicit maintainer authorization; do not force-push or restart a production server.

> **Post-release continuation (historical):** v3.0.0 was published and PR #20 merged. New development belongs on `parazit-post-3.0-development` (PR #21), using `docs/development/post-3.0-roadmap.md` as the active work register. The 3.0.0 plan below is historical; preserve the released baseline and permanent removals.

> **Current maintainer release gate (3.1.0):** The interactive-test waiver is withdrawn. Keep PR #21 in draft and do not merge/tag/publish Stable until real visual/runtime evidence has been reviewed and the maintainer explicitly authorizes release. Preserve all existing code/media licenses. Apply the prospective Reserved Material and official-identity policy in `ASSET_LICENSE.txt` only to individually verified eligible material; never revoke previous grants, claim unverified rights, rewrite history or change repository visibility. Verify bundled notices in release packages.

> **Maintainer scope update (2026-12-16):** Retire M1 Bazooka, Panzerschreck, BAR, StG44, MP34 and PPSh. Remove their dedicated assets, active selection and settings. Restore stock ET Panzerfaust assets, keeping its missile camera and guidance. Preserve other approved 3.0.0 features and the previous permanent removals. Reserve former IDs/statistics for compatibility. Earlier plans and evidence below are historical where inconsistent; do not reintroduce the withdrawn arsenal. Final current-head CI and runtime validation remain pending.


- Update `CHANGELOG.md` with PARAZIT-Mod changes.
- Write concise English entries in GitHub-compatible Markdown.
- Put each entry under the applicable version in `Fixed`, `Modified`, `Added`, or `Removed`.
- Document implemented behavior and consolidate related entries.
- Keep local screenshots, logs, scratch test data, and build outputs out of Git. Preserve tracked regression tests.

---

# PARAZIT-Mod 3.0.0 Stable — MASTER PLAN (persisted)

This file is the authoritative, persisted plan for the 3.0.0 development effort. Any future AI agent must be able to resume development from this repository state without the user repeating the MASTER plan.

## Repository
- GitHub: https://github.com/gavrila/PARAZIT-Mod.git
- Local: `C:\Users\Gavrila\Documents\GitHub\PARAZIT-Mod`
- Active development branch (for this effort): `parazit-3.0.0-development` (do not perform destructive changes to `main`).

## Current synchronized audit snapshot (2026-12-13, local)
Executed:
- `git status` (clean on `main` before branch creation), `git remote -v`, `git fetch --all --tags`, `git branch -a`, `git log --all --oneline -30`.

Key branches/remotes observed (non-exhaustive):
- `main`, `origin/main`, `origin/HEAD -> origin/main`
- `origin/parazit-2.5.2-development`
- `origin/parazit-2.6.0-cleanup`
- `origin/parazit-3.0-removals`
- `origin/backup/2.6.0-nine-weapon-arsenal`
- `origin/docs/advanced-combat-checkpoints`

Recent mainline commits include 2.5.3 release work and earlier 2.6.0 WIP/cleanup history (see `git log`).  
**Do not reset or discard existing changes. Do not overwrite completed implementations.**

## Non-negotiable rules (from MASTER)
- Do not ask unnecessary questions; do not wait for routine confirmations.
- Do not stop after individual tasks/phases/compiles/commits unless all actionable work is done or a hard technical/blocking limit requires escalation.
- Perform actual development. Loop: **AUDIT → IMPLEMENT → COMPILE → TEST → FIX → VALIDATE → DOCUMENT → COMMIT → CONTINUE**.
- If blocked, document blocker in `docs/development/3.0.0-status.md` and continue with other tasks.
- Never fabricate test results. Never mark untested functionality as tested.
- Never force-push. Never expose credentials. Never bypass mandatory security approvals.
- Preserve: PARAZIT functionality, player GUIDs/XP/accounts/statistics, network protocol compatibility (unless explicitly approved and documented). Keep new optional gameplay configurable; do not change default Objective gameplay unnecessarily.

## Persistent development documents (must stay updated)
- `AGENTS.md` (this file)
- `docs/development/3.0.0-roadmap.md`
- `docs/development/3.0.0-status.md`
- `docs/development/3.0.0-upstream-audit.md`
- `docs/development/3.0.0-testing.md`
- `docs/development/3.0.0-release-checklist.md`

Any future AI agent must be able to resume from these files.

---

## Scope summary (61 approved requirements + 7 mandatory permanent removals)

### NoQuarter — 15
1. M1 Bazooka: replace MD3 models, Weapon Card and textures.
2. Panzerfaust: verify and correct Axis weapon assets.
3. BAR.
4. StG44.
5. MP34.
6. Battlefield CPR.
7. Visible Leaning.
8. Realistic Prone.
9. Kick Airstrike Canisters.
10. Unlimited Class Charge.
11. Unlocked Weapons.
12. Attacker Distance.
13. Improved Antilag.
14. Advanced Weapon Scripts.
15. Security and Gameplay Fixes.

### Jaymod — 12
1. Play Dead.
2. Live Uniform Stealing.
3. Helmet Restoration.
4. Underwater Syringes.
5. Underwater Pliers.
6. Advanced Hit Sounds.
7. Losing Sprees.
8. Prepare to Fight announcement.
9. Fight announcement.
10. Obituary Position.
11. Landmine Timeout.
12. Fixed Physics.

### Xmod — 23
1. Custom Votes.
2. Advanced Antiwarp.
3. Airstrike Cooldown.
4. Artillery Cooldown.
5. Health and Ammo Pack Lifetime.
6. Pack Throw Distance.
7. Graphical Killfeed.
8. Six Custom Crosshairs.
9. Manual Reinforcement Timer.
10. Compact Weapon Selector.
11. 64 Player Scoreboard.
12. Advanced Fireteam HUD.
13. Body Hit Statistics.
14. SMG Rankings.
15. Live Statistics HUD.
16. Weapon Preview Fixes.
17. Speedometer Fixes.
18. Server Website Display.
19. SQLite Reliability Updates.
20. PRZAC Reliability Updates.
21. VPN Reliability Updates.
22. Multiplatform Build Updates.
23. Optional Lua API Extensions.

### N!tmod — 11
1. Dual SMG.
2. Destructible Grenades.
3. Destructible Satchel Charges.
4. Destructible Airstrike Markers.
5. Destructible Smoke Canisters.
6. Destructible Bombs.
7. Destructible Tripmines.
8. No Weapon Overheating.
9. Destructible Rockets.
10. Mortar Collision Box.
11. Server Banners.

### 7 mandatory permanent removals (remove fully, not just disable)
1. Panzerschreck.
2. Engineer Alarm Trap.
3. Bullet Whizz.
4. Bangalore Camera.
5. Landmine Camera.
6. Gun Game.
7. Zombie Mode.

Rules for removals:
- Remove dedicated gameplay code, CVARs, commands, menus, sounds, textures, models and configuration entries belonging exclusively to these features. Do not simply disable them.
- Preserve shared resources, historical statistics and reserved network identifiers.
- Never reintroduce removed functionality.
- Preserve normal weapon firing, impact and hit sounds. Preserve normal landmine gameplay. Preserve Bangalore gameplay if already approved. Remove only their dedicated camera systems.

## Weapon assets (ALLIES: M1 Bazooka, BAR; AXIS: Panzerfaust, StG44, MP34)
- Inspect original NoQuarter resources; verify source and asset redistribution licenses. Import licensed compatible resources or create original replacements when necessary.
- Complete applicable resources: first/third-person MD3, world/dropped/projectile/ammo models as relevant, textures, UV mapping, shaders, Weapon Cards, HUD/Limbo icons, animations, attachment tags, firing/reload sounds.
- Validate models in-game. Preserve PARAZIT graphical identity.
- Audit code and media licenses separately. Never assume a GPL/Apache source-code license covers MD3s, textures, sounds, cards, icons, animations or other media.
- Keep any unverified local source copies outside release/package inputs in ignored storage. Do not put them in the official PK3, source archive or server downloads.
- Do not rewrite public Git history to purge former asset copies without explicit maintainer authorization; document historical exposure and remediation separately.

## Upstream references (verify URLs/versions/licenses; do not copy restricted code/assets)
- PARAZIT: https://github.com/gavrila/PARAZIT-Mod
- Xmod: https://github.com/jay1110/xmod
- NoQuarter candidate: https://github.com/thewolfteam/WET-NoQuarter
- N!tmod docs: https://sebdanielsson.github.io/nitmod/
- ET:Legacy: https://github.com/etlegacy/etlegacy
- Locate authentic Jaymod docs and legally available source packages.

## Duplicate prevention (before implementing each requirement)
Inspect existing source (game/cgame/UI), CVARs/commands, DB schemas, PK3 assets, upstream integrations, Git branches/commits. If exists → test/improve; partial → complete; missing → implement once; blocked → document and continue. No duplication.

## GitHub workflow
- Use branch `parazit-3.0.0-development` (created from current audited state). Do not destructive changes to `main`.
- Meaningful commits; push validated changes when authorized; create/update PR; inspect Actions; fix failed checks. Never force-push.

## Compatibility & testing (must validate when relevant)
Enemy Territory 2.60b, ET:Legacy, Windows/Linux/macOS supported arches, Android/WASM where supported, dedicated server, Omni-Bot, PRZAC, SQLite, client/server PK3s, weapon models/animations, HUD/Limbo, network compat, existing stats, all mandatory removals. Run automated regression where present; run actual gameplay tests where available. Never fabricate results.

## Target release
- Version: **PARAZIT-Mod 3.0.0 Stable**
- Game branding string (target): `^1PA^3RAZ^4IT^2-Mod ^7v3.0.0` (apply consistently where version/branding is defined)
- Maintainer: `{PRZ}Gavrila`
- Website: https://www.parazit.ro
- Update README.md, CHANGELOG.md (English), GitHub Wiki, server docs, `parazit.cfg`, CVAR docs, asset attribution/licenses, install instructions. Generate validated packages + SHA256; verify Actions. Publish Stable only after all mandatory requirements and release validation pass.

## Autonomous execution mandate
Continuously repeat AUDIT→IMPLEMENT→COMPILE→TEST→FIX→VALIDATE→DOCUMENT→COMMIT→CONTINUE. Save progress before context/usage limits; if interrupted resume from latest saved checkpoint in these docs.

## Automatic Git commit and push mode (persistent)

You are authorized to automatically commit and push validated PARAZIT-Mod development changes to GitHub for this workflow when operating on this repository.

- Use the existing development branch: `parazit-3.0.0-development` (do **not** create or switch to other release branches unless explicitly instructed). Never perform destructive changes to `main`.
- Automatically inspect `git status` / diffs as needed, stage **relevant** modified files only (no unrelated edits).
- Generate descriptive commit messages tied to the completed/validated task.
- After every completed and validated development task: run `git commit`, then `git push` to `origin parazit-3.0.0-development` (using credentials already configured on the machine).
- If a PR exists for this branch, keep it updated by pushing; monitor GitHub Actions results when possible and fix failed build checks as part of the loop.
- Do **not** commit passwords, tokens, temporary files, scratch outputs, local screenshots/log dumps outside repo policy, or unrelated changes.
- Never force-push. Never merge into `main` before final validation. Never bypass mandatory security approvals.

These instructions are permanent for this project context: follow them unless the user explicitly revokes them in chat.

## FULL AUTONOMOUS DEVELOPMENT AND RELEASE MODE (PARAZIT-Mod 3.0.0 Stable) — persisted

The following policy is in effect (from user directive) and must be followed:

- Autonomously perform approved lifecycle work: sync, audit, upstream/license checks, duplicate detection, implementation/refactor, fixes, assets (MD3/textures/shaders/cards/HUD/UI/animations/sounds), DB/config changes, authorized deps/build setup, compile, automated/gameplay/regression/compat/perf/security validation, documentation, release prep.
- Complete all **61 approved requirements** and **7 mandatory permanent removals**; preserve approved functionality.
- No unnecessary routine questions/confirmations/waiting for manual Git/GitHub/build/test/docs steps. Make routine technical decisions independently. Do not stop after individual tasks; continue to next approved task. Only ask user when mandatory external authorization/credentials/essential external decision truly blocks independent progress.
- Git: `git status/fetch/diff/add/commit/push` as needed on `parazit-3.0.0-development`, descriptive messages, push validated changes regularly, existing credentials, never commit secrets/unrelated files, never force-push, never discard user changes.
- GitHub (CLI/tools if available): manage branch/PR updates, inspect PR/Actions/logs, fix failed builds, resolve conflicts safely, push fixes, validate checks, maintain docs, prep release notes/artifacts. Do not bypass branch protection/mandatory reviews.
- Builds/tests: use supported toolchains; validate listed platforms/targets per MASTER; fix and rebuild on failures; run available tests; never fabricate results.
- Error recovery: investigate/fix/retry safely; if upstream asset unavailable find legitimate alternative or create original compatible replacement; if license blocks copying create original alternative; if exists validate/improve (no duplication); if blocked record in `docs/development/3.0.0-status.md` and continue.
- Persistence: keep `AGENTS.md` and `docs/development/3.0.0-*.md` current (completed/pending files/decisions/tests/builds/commits/blockers/next task). Save/push checkpoints regularly; before limit exhaustion preserve full state; resume from latest checkpoint without repeating completed work.
- Release (only after all mandatory validation passes): regression, removals verified, weapons/models/textures validated, build targets, DB migrations, network compat, PK3s, Actions green, update README/CHANGELOG (EN)/Wiki/`parazit.cfg`/CVAR docs/install/attribution+licenses, packages + SHA256, checklist complete. Target **PARAZIT-Mod 3.0.0 Stable**, branding `^1PA^3RAZ^4IT^2-Mod ^7v3.0.0`, maintainer `{PRZ}Gavrila`, site https://www.parazit.ro. Merge to `main` and publish only if permissions/approvals allow; never publish incomplete/untested.
- Loop: **AUDIT → IMPLEMENT → COMPILE → TEST → FIX → VALIDATE → DOCUMENT → COMMIT → PUSH → CONTINUE** while actionable approved tasks remain. Do not voluntarily stop with remaining actionable work; do not return only a plan—perform development.

**Start now:** synchronize/audit done at branch creation; maintain `docs/development/*` as source of truth for resume.
