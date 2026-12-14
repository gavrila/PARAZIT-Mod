# Project rules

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
- Game branding string (target): `^1PA^3RAZ^4IT^2-Mod ^xv3.0.0` (apply consistently where version/branding is defined)
- Maintainer: `{PRZ}Gavrila`
- Website: https://www.parazit.ro
- Update README.md, CHANGELOG.md (English), GitHub Wiki, server docs, `parazit.cfg`, CVAR docs, asset attribution/licenses, install instructions. Generate validated packages + SHA256; verify Actions. Publish Stable only after all mandatory requirements and release validation pass.

## Autonomous execution mandate
Continuously repeat AUDIT→IMPLEMENT→COMPILE→TEST→FIX→VALIDATE→DOCUMENT→COMMIT→CONTINUE. Save progress before context/usage limits; if interrupted resume from latest saved checkpoint in these docs.

**Start now:** synchronize/audit done at branch creation; maintain the files under `docs/development/` as the single source of truth for resume.