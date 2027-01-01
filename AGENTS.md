# Project rules

## ET: Legacy naming, attribution and licensing gate

- Keep `fs_game parazit`, PARAZIT-Mod version strings, own logo and URL;
  never advertise a modified build as the official Legacy mod. Credit the
  ET: Legacy project for adapted code.
- Combined game code is distributed under GPLv3 with applicable Wolf ET
  terms. Preserve Apache 2.0 grants and independent dependency/media terms.
  Retain upstream notices verbatim, mark adaptations, and include appropriate
  GPLv3 notices on new project source and build scripts. Record provenance.
- Include full license texts, credits and matching Corresponding Source
  reference with each distributed binary archive. Never use asset restrictions
  to withhold GPL-covered source or build inputs.
- Run `python3 build-tools/check_license_compliance.py`; release preflight
  additionally requires the provenance/release audit to be cleared for the
  candidate, and matching source archive and package checks. No false clearance.
- Policy: https://www.etlegacy.com/blog/using-legacy-code-a-note-to-modders


## Public clan profile for every future release

- Add every new bindable player command to `PARAZIT Options > Key Bindings` in the same change that introduces it. Include a descriptive label, help text and any required parameters. Preserve each player's existing keys, warn about conflicts and verify that assigning, clearing and saving the binding works after restart. Cover the menu entry in the command's regression tests.
- Maintain the three public templates under `parazit/`. Preserve their layout and chosen values when adding features. Keep live data and credentials private.
- Add new configurable server switches to `parazit/parazit.cfg`. Review new client controls for `parazit/przac/przac_forcecvar.cfg` and add applicable approved rules exactly once. Keep personal preferences, server switches and commands out of ForceCvar. Update the optional `parazit/parazit-bind.cfg` for new player actions without reusing keys.
- Run `python3 build-tools/generate_server_configs.py`, then `python3 build-tools/generate_client_reference.py`, then `python3 build-tools/generate_cvar_history.py`. Commit the generated package copies and references. Run `python3 tests/configuration_release_test.py` and verify all three files in packaged server configurations. Never auto-execute the player binds.


## Active development directive (authoritative)

- Active branch: `parazit-4.1.0-development`, based on published v4.0.5 (`650eb1b9589f43ddf8f90e2d72b37a6227935ede`).
- Target: **4.1.0 – Advanced Human-Like AI**. Follow `docs/development/4.1.0-roadmap.md`, `docs/development/4.1.0-status.md` and `docs/AI_RUNTIME.md`.
- Start with actual local llama.cpp CPU-only validation (Qwen2.5 1.5B Q4_K_M) on Windows and Debian 13, then asynchronous game integration and the approved 20 features. Keep the 4.0.5 Funny Bot chat, audio and positive NCS epoch fix untouched unless a verified regression requires a change.
- Git author/committer: `gavrila <5654154+gavrila@users.noreply.github.com>`. Normal commits/pushes on this branch are authorized. When direct Git authentication is unavailable, the maintainer explicitly authorizes normal non-force ref updates through the authenticated GitHub connector for account `gavrila`, accepting its default GitHub profile author/committer identity. Verify the exact tree and expected parent/head before advancing the ref; do not bypass authentication or network policy. Do not merge main, publish, tag, change historical releases, or touch the public server. Stable release requires exact-candidate mandatory evidence and explicit maintainer approval.
- Work autonomously; persist checkpoints; mark blocked/not tested accurately. No new web admin; no AI-controlled RCON or shell. External model/source/media must not be bundled.
- Test with 12 bots (6/6), real client audio/chat, two map changes and a 15-minute stability run, rather than a 60-minute run. Keep Linux/Windows and supported multiplatform build gates.

## Historical development directive (4.0.5, published)

- Former development branch: `parazit-4.0.5-development`, based on the published 4.0.4 development history (`35c47b0`). Preserve every published tag, release and asset; never rewrite history or force-push.
- Target: **4.0.5 Stable - Advanced Multilingual Funny Bot AI**. Follow `docs/development/4.0.5-status.md`, `docs/FUNNY_BOT.md` and `TEST_REPORT_4.0.5.md`. Keep 3.2.6 Stable and 4.0.4 Experimental assets untouched.
- Git author/committer: `gavrila <5654154+gavrila@users.noreply.github.com>`. Normal commits and pushes are authorized on the development branch; merging into `main`, tagging `v4.0.5` and dispatching the Build and Release workflow with `publish=true` are authorized only after all mandatory unit, runtime, 60-minute stability, documentation, multi-platform CI and package checks pass for the exact candidate.
- Work autonomously; never fabricate PASS evidence. Mark unavailable/unsupported checks explicitly as NOT TESTED/BLOCKED and document the limitation. External media packages `z_prz_2027_sound.pk3` and `z_parazit_media.3.2.6.pk3` are separate dependencies and must not be merged into the official PK3 or modified.
- Previous branch directives below are historical.

## Historical development directive (3.2.6, superseded)

- Active branch: `fix/przac-antivirus-3.2.6`
- Active pull request: #26
- Target version: **3.2.6 Experimental**
- Git author/committer: `gavrila <5654154+gavrila@users.noreply.github.com>`
- Work autonomously on the active branch: inspect CI failures, implement and fix compilation/runtime errors, preserve existing platforms and implemented features, and verify changes with repository tests. Do not ask routine questions.
- Automatic normal commits and pushes to the active branch are authorized for validated changes. Commit relevant files as `gavrila`, then push with `git push origin HEAD:fix/przac-antivirus-3.2.6` (run from the repository working directory; no `git -C`, no extra flags).
- Force-push, destructive resets/cleans, branch/tag/release deletion, history rewrites, writes to `main`, secret exposure, production server restarts, and unauthorized release publication are prohibited.
- Do not publish a 3.2.6 release (Experimental or Stable) until all required builds and validation pass for the exact commit and the maintainer explicitly authorizes publication.
- Keep `.parazit-auto/AGENTS.md` and `.opencode/opencode.json` aligned with this directive. Historical branch names and plans below are preserved as reference only; the active-branch directive above takes precedence.

> **Historical recovery continuation (3.1.2–3.2.2, superseded):** This work previously used `parazit-3.0.0-development` for the 3.1.2–3.2.2 recovery roadmap. `DEVELOPMENT_STATUS.md` remains the checkpoint document; PR #21 and that old development branch are historical. Keep the Stable publication gate until verified runtime evidence and explicit maintainer authorization; do not force-push or restart a production server.

> **Post-release continuation (historical):** v3.0.0 was published and PR #20 merged. Development for that phase moved to `parazit-post-3.0-development` (PR #21), using `docs/development/post-3.0-roadmap.md` as the historical work register. The 3.0.0 plan below is historical; preserve the released baseline and permanent removals.

> **Historical maintainer release gate (3.1.0):** The interactive-test waiver was withdrawn. PR #21 was kept in draft until real visual/runtime evidence was reviewed and the maintainer explicitly authorized release. Preserve all existing code/media licenses. Apply the prospective Reserved Material and official-identity policy in `ASSET_LICENSE.txt` only to individually verified eligible material; never revoke previous grants, claim unverified rights, rewrite history or change repository visibility. Verify bundled notices in release packages.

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
- Historical development branch used for the archived 3.0.0 effort: `parazit-3.0.0-development` (superseded by the active directive above; do not perform destructive changes to `main`).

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

## Historical scope summary (61 approved requirements + 7 mandatory permanent removals)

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
- Historical branch used for the archived 3.0.0 effort: `parazit-3.0.0-development` (superseded by the active branch directive above). Do not perform destructive changes to `main`.
- Meaningful commits; push validated changes when authorized; create/update PR; inspect Actions; fix failed checks. Never force-push.

## Compatibility & testing (must validate when relevant)
Enemy Territory 2.60b, ET:Legacy, Windows/Linux/macOS supported arches, Android/WASM where supported, dedicated server, Omni-Bot, PRZAC, SQLite, client/server PK3s, weapon models/animations, HUD/Limbo, network compat, existing stats, all mandatory removals. Run automated regression where present; run actual gameplay tests where available. Never fabricate results.

## Historical target release (3.0.0 archive)
- Historical version: **PARAZIT-Mod 3.0.0 Stable**
- Game branding string (target): `^1PA^3RAZ^4IT^2-Mod ^7v3.0.0` (apply consistently where version/branding is defined)
- Maintainer: `{PRZ}Gavrila`
- Website: https://www.parazit.ro
- Update README.md, CHANGELOG.md (English), GitHub Wiki, server docs, `parazit.cfg`, CVAR docs, asset attribution/licenses, install instructions. Generate validated packages + SHA256; verify Actions. Publish Stable only after all mandatory requirements and release validation pass.

## Autonomous execution mandate
Continuously repeat AUDIT→IMPLEMENT→COMPILE→TEST→FIX→VALIDATE→DOCUMENT→COMMIT→CONTINUE. Save progress before context/usage limits; if interrupted resume from latest saved checkpoint in these docs.

## Automatic Git commit and push mode (persistent)

You are authorized to automatically commit and push validated PARAZIT-Mod development changes to GitHub for this workflow when operating on this repository.

- Use the active development branch: `fix/przac-antivirus-3.2.6` (PR #26; do **not** create or switch to other release branches unless explicitly instructed). Never perform destructive changes to `main`.
- Automatically inspect `git status` / diffs as needed, stage **relevant** modified files only (no unrelated edits).
- Commit as author/committer `gavrila` with descriptive commit messages tied to the completed/validated task.
- After every completed and validated development task: run `git commit`, then `git push origin HEAD:fix/przac-antivirus-3.2.6` from the repository working directory (using credentials already configured on the machine; no `git -C`, no extra flags).
- Keep PR #26 updated by pushing; monitor GitHub Actions results with `gh run list`, `gh run view --log-failed`, and `gh run watch` when possible, and fix failed build checks as part of the loop.
- Do **not** commit passwords, tokens, temporary files, scratch outputs, local screenshots/log dumps outside repo policy, or unrelated changes.
- Never force-push. Never merge into `main` or publish a release before all required builds/tests pass and the maintainer explicitly authorizes it. Never bypass mandatory security approvals.

These instructions are permanent for this project context: follow them unless the user explicitly revokes them in chat.

## FULL AUTONOMOUS DEVELOPMENT MODE (PARAZIT-Mod 3.2.6 Experimental, PR #26) - persisted

The following policy is in effect (from user directive) and must be followed:

- Autonomously perform approved lifecycle work: sync, audit, upstream/license checks, duplicate detection, implementation/refactor, fixes, assets (MD3/textures/shaders/cards/HUD/UI/animations/sounds), DB/config changes, authorized deps/build setup, compile, automated/gameplay/regression/compat/perf/security validation, documentation, and release preparation.
- Complete the active 3.2.6 PR #26 requirements and preserve all previously approved functionality, platforms, protocol compatibility, SQLite/PRZAC/Omni-bot behavior, and permanent removals from the historical 3.0.0 scope.
- No unnecessary routine questions/confirmations/waiting for manual Git/GitHub/build/test/docs steps. Make routine technical decisions independently. Do not stop after individual tasks; continue to the next approved task. Only ask the user when mandatory external authorization/credentials/essential external decisions truly block independent progress.
- Git: `git status/fetch/diff/add/commit/push` as needed on `fix/przac-antivirus-3.2.6`, author `gavrila`, descriptive messages, push validated changes regularly to `origin HEAD:fix/przac-antivirus-3.2.6`, use existing credentials, never commit secrets/unrelated files, never force-push, never discard user changes.
- GitHub (CLI/tools if available): manage PR #26 updates, inspect Actions/logs, fix failed builds, resolve conflicts safely, push fixes, validate checks, maintain docs, and prepare release notes/artifacts. Do not bypass branch protection/mandatory reviews.
- Builds/tests: use supported toolchains; validate all existing platforms/targets; fix and rebuild on failures; run available tests; never fabricate results.
- Error recovery: investigate/fix/retry safely; if upstream asset is unavailable find a legitimate alternative or create an original compatible replacement; if a license blocks copying create an original alternative; if an implementation exists, validate/improve it (no duplication); if blocked record it in `DEVELOPMENT_STATUS.md` and continue.
- Persistence: keep `AGENTS.md` and `DEVELOPMENT_STATUS.md` current (completed/pending files, decisions, tests, builds, commits, blockers, next task). Save/push checkpoints regularly; before limit exhaustion preserve full state; resume from latest checkpoint without repeating completed work.
- Release (only after all mandatory validation passes for the exact commit): complete regression, feature/removal verification, build targets, DB migrations, network compatibility, PK3s, green Actions, update README/CHANGELOG (EN)/Wiki/`parazit.cfg`/CVAR docs/install/attribution+licenses, packages + SHA256, and checklist. Never publish an incomplete/untested build; do not publish Stable without explicit maintainer approval and runtime evidence.
- Loop: **AUDIT -> IMPLEMENT -> COMPILE -> TEST -> FIX -> VALIDATE -> DOCUMENT -> COMMIT -> PUSH -> CONTINUE** while actionable approved tasks remain. Do not voluntarily stop with remaining actionable work; do not return only a plan—perform development.

**Start now:** synchronize/audit the active branch, fix compilation/CI failures, maintain `DEVELOPMENT_STATUS.md` as source of truth for resume, and continue until all active PR #26 work is complete and validated.

## Maintainer communication language (permanent)

- Communicate with the maintainer exclusively in Romanian for all messages, explanations, progress reports and test reports.
- Keep source code, code comments, Git commit messages and public repository documentation in English.
- This rule persists across restarts, model changes and session resumes. Do not delete or overwrite existing instructions.

## PARAZIT-Mod 4.0.0 Stable autonomous completion mandate (permanent)

- Single objective: complete, validate and publish PARAZIT-Mod 4.0.0 Stable from branch `parazit-3.4.0-development` / PR #29, preserving 3.2.6 Stable and never modifying the production server.
- Work continuously through TASKS.md, KNOWN_ISSUES.md and RESUME_STATE.json without routine confirmations, intermediate stops or waiting for the maintainer between phases.
- Use local isolated servers/clients and staging infrastructure for runtime validation; use GitHub Actions for Linux/macOS/sanitizer validation when local infrastructure is unavailable.
- Never claim PASS without real evidence; record blockers and continue independent work.
- Commits use authorized identity `gavrila`. If git push is denied by tool policy, keep local commits and continue; never bypass permissions or expose credentials.
- Publish Stable only after every mandatory gate passes for the exact commit; otherwise keep prerelease and document the exact external intervention required.
- Communicate with the maintainer exclusively in Romanian; keep code, comments, commits and public documentation in English.
