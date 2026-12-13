# PARAZIT-MOD — COMPLETE AUTONOMOUS DEVELOPMENT MASTER SPECIFICATION

## Active release order

The December 13, 2026 release order limits active work to PARAZIT-Mod 2.6.0.
Keep only M1 Bazooka and Panzerschreck in the release arsenal. The full
nine-weapon history is preserved on `backup/2.6.0-nine-weapon-arsenal`.
Preserve SERVER INFO, audit Player Profile and finish the 2.6.0 release
checks before publishing. Retain the roadmap below for reference and stop
development and recovery after 2.6.0 Stable is published.

## 1. EXECUTION ORDER AND AUTHORIZATION

Repository:
https://github.com/gavrila/PARAZIT-Mod

Project:
PARAZIT-Mod for Wolfenstein: Enemy Territory.

This is the complete master development specification.

This specification supersedes previous incomplete development prompts and contains the approved roadmap for versions 2.6.x, 2.7.x and 2.8.x.

All features explicitly listed below are authorized for implementation.

Do not wait for additional feature specifications.

Do not request routine confirmations between development stages.

You are authorized to make reasonable technical decisions concerning architecture, configuration defaults, implementation details, graphical assets, audio assets, performance, compatibility and testing.

Start actual implementation immediately.

Do not respond with a planning-only message.

Do not stop after creating a roadmap, completing a single feature, creating a commit, opening a pull request or finishing an individual development stage.

Continue until all authorized milestones have been completed or genuine external restrictions prevent further progress.

## 2. AUTONOMOUS EXECUTION AND INTERRUPTION RECOVERY

Use authorized cloud execution whenever available so development does not depend exclusively on the local Windows computer.

Maintain persistent development state inside the repository:

- docs/development/MASTER_ROADMAP.md
- docs/development/IMPLEMENTATION_PROGRESS.md
- docs/development/FEATURE_CHECKLIST.md
- docs/development/TEST_MATRIX.md
- docs/development/KNOWN_ISSUES.md
- docs/development/RESUME.md
- docs/development/ASSET_MANIFEST.md
- docs/development/RELEASE_CHECKLIST.md

Before starting implementation, save the complete approved master specification in the repository.

Maintain the following information:

- Current milestone.
- Current development branch.
- Latest verified commit.
- Completed features.
- Partially completed features.
- Remaining features.
- Modified files.
- Required assets.
- Test results.
- Build results.
- Known defects.
- External blockers.
- Exact next implementation action.

Update persistent checkpoints after every meaningful implementation milestone.

Create and push incremental GitHub commits to the authorized development branch.

Never rely exclusively on conversation history, temporary files or uncommitted local changes.

If the execution environment is interrupted:

1. Restore the latest verified checkpoint.
2. Read RESUME.md.
3. Verify the current repository state.
4. Recover unfinished work.
5. Check existing build and test results.
6. Continue from the exact unfinished implementation step.
7. Avoid duplicating completed work.

Handle temporary interruptions including:

- Internet disconnection.
- Local computer shutdown.
- Power failure.
- Operating system restart.
- Codex application restart.
- Temporary API errors.
- Temporary GitHub errors.
- Interrupted builds.
- Interrupted tests.
- Expired execution sessions.

Where supported and authorized, configure persistent task recovery with a 120-second retry interval for temporary recoverable failures.

Use appropriate backoff for service rate limits and repeated failures.

Prevent duplicate processes, duplicate builds, conflicting commits and concurrent modifications of the same files.

Do not bypass operating system permissions, security restrictions, required approvals or sandbox controls.

Do not repeatedly retry permanent permission failures.

If a task is blocked, continue all independent tasks and return to the blocked task when possible.

A local computer cannot execute tasks while powered off. Use an authorized cloud environment when continuous execution independent of local power is required.

If automatic recovery is unavailable, preserve all information necessary for immediate recovery in a new authorized session.

## 3. INITIAL REPOSITORY AUDIT

Before adding new functionality:

- Inspect the current main branch.
- Inspect all active development branches.
- Inspect open and recently merged pull requests.
- Inspect current releases and tags.
- Inspect the latest CHANGELOG.
- Inspect GitHub Actions results.
- Inspect existing registered CVARs.
- Inspect existing gameplay systems.
- Inspect existing menus.
- Inspect existing media assets.
- Inspect existing database schemas.
- Inspect existing PRZAC functionality.
- Inspect existing Omni-Bot functionality.
- Inspect existing development checkpoints.

Do not duplicate functionality that already exists.

Extend and improve existing implementations.

Preserve unrelated local modifications.

Complete unfinished mandatory 2.5.x validation before publishing later stable releases.

Verify the native player connection announcement correction introduced in 2.5.3.

Verify that the joining player and existing players receive the connection announcement.

Verify GeoIP country resolution and masked IPv4 formatting.

Preserve existing functionality when country resolution fails.

Do not expose full public player IP addresses.

## 4. NON-NEGOTIABLE ARCHITECTURE

Maintain one universal PARAZIT-Mod.

- Native C/C++ gameplay implementation.
- No separate PARAZIT Enhanced engine.
- No mandatory custom executable.
- No mandatory engine modifications.
- No mandatory Lua dependency.
- No mandatory ET Legacy dependency.
- No mandatory external web service.
- Preserve supported Enemy Territory clients.
- Preserve existing protocols wherever technically possible.
- Use capability detection and graceful fallback.
- Preserve original gameplay when optional features are disabled.
- Preserve GUIDs.
- Preserve XP Save.
- Preserve player statistics.
- Preserve player profiles.
- Preserve ranks and achievements.
- Preserve existing databases.
- Preserve PRZAC Anti-Cheat.
- Preserve Omni-Bot.
- Preserve administration permissions.
- Preserve authenticated Referee and Shoutcaster functionality.
- Preserve original PARAZIT menus and branding.
- Preserve existing server configuration compatibility.

Do not introduce duplicate CVARs, conflicting gameplay hooks or unnecessary protocol changes.

## 5. PRODUCTION SERVER PROTECTION

The production Linux server is not an experimental development environment.

Public game server:
[production endpoint omitted]

Internal server address:
[private host address omitted]

Mod directory:
[production path omitted]

Preserve Campaign mode.

Required production configuration:

set g_gametype "4"
set g_parazitMapVote "0"
set g_parazitRotation "0"

Do not:

- Restart the production server.
- Stop the production server.
- Replace production binaries.
- Replace production PK3 files.
- Modify production databases.
- Modify production configurations.
- Disconnect existing players.
- Change administrator permissions.
- Modify production network settings.
- Deploy experimental builds.

Production deployment requires separate explicit approval.

Perform development and gameplay testing in isolated environments.

Do not include credentials, private configurations or production databases in source control or public release packages.

## 6. VERSION 2.6.0 — WWII EXTENDED ARSENAL

Implement the following nine in-game weapons.

ALLIES:

1. M1918 BAR.
2. M1 Bazooka.
3. Lee-Enfield No.4 (T).
4. DP-27.
5. M1 Carbine.

AXIS:

6. MP38.
7. MP41.
8. Panzerschreck.
9. Beretta M38.

Audit existing weapons before implementation.

For every new weapon, provide:

- Native gameplay integration.
- Appropriate team and class availability.
- Configurable gameplay damage.
- Configurable ammunition.
- Reload behavior.
- Fire behavior.
- Weapon selection.
- Limbo integration.
- First-person model.
- Third-person model.
- World pickup model.
- Textures.
- Shaders.
- Weapon icons.
- Animations.
- Original or appropriately licensed sound effects.
- Obituary integration.
- Weapon statistics.
- Accuracy statistics.
- Headshot handling where applicable.
- Achievement integration.
- Roll of Honor integration.
- Omni-Bot integration.
- Server configuration.
- Client compatibility handling.
- Automated tests.

Determine reasonable class assignments and balance values based on the existing game architecture.

Do not exceed weapon ID or protocol limits without implementing a compatible solution.

Do not introduce mandatory engine modifications.

### Arsenal protocol decision

The shared player state uses 64 engine weapon IDs across its ownership, reserve, and clip fields. Stock weapon IDs end at 59. Reserve ID 60 for the rifle carrier during development. Keep the carrier out of the default loadout until it passes the gameplay gate, and leave IDs 61 through 63 available. Logical variant IDs are separate from weapon IDs and must never be used as indices into the engine ammunition or ownership fields.

The multiview server packs spectator telemetry into the spectator player state ammo and clip arrays. In that mode, watched clients 0 and 1 use reserve indices 63 through 60. The watched player still supplies real ammo through the standard ammo and clip mappings. Treat these arrays as telemetry when multiview is active, and verify clients 0 and 1 in the carrier compatibility gate. Preserve the existing spectator packing layout.

Keep stock behavior when no valid variant metadata is present. Use an opt-in capability and reliable mod messages for presentation data. For an equipped weapon, tie the association to the client slot and its connection lifetime. For a pickup or projectile, tie it to the entity lifetime so drops, existing missiles, and delayed events retain the original variant after the owner changes weapons or disconnects. Never trust a client-supplied variant as damage input.

The first implementation slice is one rifle carrier with one server-owned M1 Carbine variant. The existing `WP_CARBINE` entry is the Engineer M1 Garand with M7 support and must retain that behavior. The current primary weapon bank has 14 entries and one terminating zero, so adding a carrier to the bank requires room for a new entry and its terminator. This bank belongs to the mod and can grow without changing the engine player state. Start with a single team/class selection and verify ammunition grants, drops, pickup, and kill attribution against the stock path. Verify two simultaneous variants on a shared carrier before enabling that carrier in general gameplay. Audit the client HUD, prediction, stats, and bots before allocating any additional carrier.

## 7. VERSION 2.6.1 — ADDITIONAL EQUIPMENT

Implement:

- RPG-43 in-game grenade equipment.
- Bangalore Torpedo in-game Engineer equipment.

Provide appropriate fictional game mechanics, models, textures, sounds, animations, icons, inventory integration, configuration and bot support.

Bangalore functionality must use compatible game objective and destructible obstacle systems.

Do not require modifications to every existing map.

## 8. VERSION 2.6.2 — COMBAT IMPROVEMENTS

Implement:

### Grenade Throwback

Extend the existing Kickable Grenades system.

Allow eligible in-game grenade interactions while preserving ownership, fuse timing, damage attribution and cooldowns.

Prevent duplication and invalid entity interactions.

### Dynamite Variants

Provide alternate graphical models and textures for in-game dynamite.

Preserve armed objective behavior, map scripts, ownership and existing game rules.

### Advanced Explosion Effects

Improve explosion graphics, smoke, particles, debris, lighting and audio.

Provide configurable performance limits and original visual fallback.

## 9. VERSION 2.6.3 — TACTICAL EQUIPMENT

Implement:

### Body Dragging

Allow eligible teammates to move wounded players using native game mechanics.

Preserve revive eligibility, player ownership, collision rules and objective restrictions.

Prevent movement exploits.

### Alarm Traps

Implement fictional in-game sound-alert equipment.

Provide configurable activation, lifetime, team ownership, visual assets, sounds and cleanup.

Do not reveal unauthorized enemy information.

## 10. VERSION 2.6.4 — BAZOOKA CAMERA

Implement Bazooka Camera using the existing native projectile camera architecture.

Include:

- Server permission.
- Individual client preference.
- Configurable duration.
- Configurable position and size.
- Camera cancellation.
- Projectile lifecycle cleanup.
- Authorized snapshot visibility.
- Safe fallback.

Do not implement Bangalore Camera.

Preserve all existing cameras.

## 11. VERSION 2.6.5 — INVENTORY AND LIMBO

Implement:

- Equipment Inventory.
- Advanced Limbo Menu.

Display available weapons, ammunition, equipment, class restrictions and relevant configuration.

Preserve original PARAZIT metallic frames, buttons, colors and menu layout.

Integrate all new weapons and equipment.

Support mouse and keyboard interaction.

Provide compatibility and performance fallback.

## 12. VERSION 2.6.6 — ADDITIONAL GAMEPLAY MECHANICS

### Weapon Drop

Audit and extend existing weapon-drop functionality.

Preserve ammunition quantities, ownership, pickup restrictions and class restrictions.

Prevent duplication and invalid weapon states.

### Ammo Drop

Audit and extend existing ammunition-sharing and ammunition-drop functionality.

Provide appropriate pickup assets, configurable limits and anti-duplication protection.

### Dog Tags

Implement collectible in-game opponent dog tags.

Create Axis and Allies dog tag models, textures and icons.

Integrate persistent statistics, achievements, medals and Player Profile.

Prevent bot farming, repeated-opponent abuse and artificial reward manipulation.

## 13. VERSIONS 2.6.7–2.6.9 — COMPLETION

2.6.7:

Complete all models, textures, animations, sounds, shaders and icons.

2.6.8:

Complete Omni-Bot integration, weapon balancing, compatibility, performance optimization and regression fixes.

2.6.9:

Complete mandatory testing, platform compilation, documentation, Wiki, official PK3 and release packaging.

Do not publish an incomplete arsenal as Stable.

## 14. VERSION 2.7.0 — SECURE WEB API

Implement an optional secure web integration architecture.

The game mod must remain fully functional without the web platform.

Provide:

- Versioned API endpoints.
- Secure authentication.
- Permission checks.
- Request validation.
- Rate limiting.
- Audit logging.
- Read-only statistics access.
- Authorized administrative operations.
- Secure communication.
- Database concurrency protection.
- Error handling.
- Configuration documentation.

Do not expose raw production SQLite databases to public web clients.

Do not expose authentication keys, RCON passwords, full IP addresses or private identifiers.

## 15. VERSION 2.7.1 — WEB ADMIN PANEL

Create a professional administration panel integrated into www.parazit.ro.

Provide:

- Live server status.
- Connected players.
- Current map.
- Campaign information.
- Team information.
- Server performance.
- Administrator permissions.
- Player management.
- Kick.
- Ban.
- Unban.
- Mute.
- Unmute.
- Warn.
- Team management.
- Shuffle.
- Map management.
- Bot management.
- Administrator level management.
- PRZAC monitoring.
- Authorized RCON console.
- Command history.
- Administrative audit history.

Validate every administrative operation on the backend.

Do not rely exclusively on client-side permission checks.

## 16. VERSION 2.7.2 — RCON AUTHENTICATION AND SECURITY

All administrative game commands must require secure RCON authentication.

Implement:

- Authenticated administrator accounts.
- Backend RCON credential validation.
- Secure session handling.
- Session expiration.
- Rate limiting.
- CSRF protection.
- Input validation.
- Permission checks.
- Sensitive-operation reconfirmation where appropriate.
- Administrative audit logging.
- Secure credential storage or transient handling.
- HTTPS requirements.

Never expose RCON passwords in HTML, JavaScript, URLs, browser storage, logs or source code.

Do not provide an authentication bypass.

## 17. VERSION 2.7.3 — LIVE SERVER STATISTICS

Create a comprehensive public statistics website.

Include:

- Online and offline players.
- Current map.
- Campaign status.
- Remaining match time.
- Axis and Allies scores.
- Player search.
- Country filtering.
- Rank filtering.
- XP filtering.
- Daily rankings.
- Weekly rankings.
- Monthly rankings.
- Lifetime rankings.
- Top 10.
- Top 50.
- Top 100.
- Human and bot distinctions.
- Country flags.
- Player profile links.

Clicking a player must open a dedicated individual profile page.

## 18. VERSION 2.7.4 — ADVANCED PLAYER PROFILE

Each player profile must include available authenticated historical data:

- Player name.
- Avatar.
- Country flag.
- Rank.
- Level.
- XP.
- First seen.
- Last seen.
- Previous player names where appropriate.
- Playtime.
- Sessions.
- Matches.
- Kills.
- Deaths.
- K/D ratio.
- Headshots.
- Accuracy.
- Damage.
- Suicides.
- Teamkills.
- Weapon statistics.
- Class statistics.
- Map statistics.
- Medic statistics.
- Engineer statistics.
- Field Ops statistics.
- Covert Ops statistics.
- Objective statistics.
- Achievements.
- Medals.
- Challenges.
- Personal records.
- Dog Tags.
- Revenge.
- Nemesis.
- Bounty.
- Match MVP.
- Roll of Honor awards.
- Historical evolution.

Do not fabricate historical information that was not previously recorded.

Use explicit unavailable-data indicators.

Never publicly expose full IP addresses, authentication keys or private GUID information.

## 19. VERSIONS 2.7.5–2.7.7 — ADVANCED STATISTICS

2.7.5:

Weapon and Class Statistics.

Provide detailed per-weapon and per-class statistics, rankings, filters and comparisons.

2.7.6:

Match History and Evolution Charts.

Provide daily, weekly, monthly and yearly evolution where data is available.

Include match history, performance trends and personal records.

2.7.7:

Achievements, Challenges and Records.

Integrate existing and newly implemented achievements, medals, challenges, awards and records.

Prevent duplicate records and statistical inflation.

## 20. VERSION 2.7.8 — PARAZIT WEBSITE DESIGN

Both Web Admin Panel and Live Server Statistics must use the original www.parazit.ro visual identity.

Integrate with the existing Game Plus e107 theme.

Inspect the available gameplus.zip theme resources.

Preserve:

- Original logo.
- Original website header.
- Original navigation.
- Original fonts.
- Original colors.
- Original textures.
- Original metallic styling.
- Original community identity.

Use native e107 plugins where compatible:

e107_plugins/parazit_admin/

e107_plugins/parazit_stats/

Keep the existing e107 theme intact wherever possible.

Verify the actual supported e107 and PHP versions before implementation.

Provide responsive layouts for desktop, tablet and mobile.

Do not replace the website with an unrelated generic dashboard.

If the original theme archive is unavailable, continue backend and independent frontend development and document the missing integration dependency.

## 21. VERSION 2.7.9 — WEB RELEASE

Complete:

- Security testing.
- Authentication testing.
- Permission testing.
- API testing.
- Database testing.
- Responsive layout testing.
- Theme integration testing.
- Installation documentation.
- Upgrade documentation.
- Backup documentation.
- Wiki documentation.

Generate:

PARAZIT-WebAdmin-1.0.0.zip

PARAZIT-LiveStats-1.0.0.zip

PARAZIT-WebAPI-1.0.0.zip

PARAZIT-GamePlus-Integration.zip, if required.

Generate checksums.

Do not deploy to the live website without explicit authorization.

## 22. VERSION 2.8.0 — ADVANCED COMBAT & TACTICAL EXPERIENCE

Implement all 30 approved features below.

Every feature must include actual functionality, integration, configuration, required assets, tests and documentation.

### FEATURE 136 — SUPPRESSION EFFECT

Implement a native configurable suppression system triggered by nearby enemy projectiles in the game.

Requirements:

- Integrate with the existing Bullet Whizz system.
- Configurable activation distance.
- Configurable intensity.
- Configurable duration.
- Gradual recovery.
- Optional subtle screen effects.
- Optional directional audio feedback.
- Optional camera effects.
- Maximum intensity limits.
- Protection against excessive stacking.
- Individual client preferences.
- Accessibility options.
- Server-authoritative gameplay behavior.
- No unauthorized enemy information.
- No mandatory engine modification.
- Preserve original gameplay when disabled.

Choose reasonable numerical defaults after auditing the existing architecture.

Do not wait for additional Feature 136 specifications.

### FEATURE 137 — SHELL SHOCK

Implement temporary visual and audio effects following nearby in-game explosions.

Include:

- Configurable intensity.
- Configurable duration.
- Recovery behavior.
- Optional muffled audio.
- Optional camera effects.
- Effect stacking protection.
- Accessibility controls.
- Original gameplay fallback.

### FEATURE 138 — DESTRUCTIBLE HELMETS

Implement helmet detachment following eligible in-game impacts.

Include:

- Axis helmet models.
- Allies helmet models.
- Textures.
- Animations.
- Impact sounds.
- Visible helmet state.
- Entity cleanup.
- Respawn restoration.

Preserve original damage behavior by default.

### FEATURE 139 — BLEEDING SYSTEM

Implement optional progressive in-game health loss following configurable damage events.

Include:

- Bleeding state.
- HUD indicator.
- Configurable duration.
- Configurable intensity.
- Medic treatment.
- Death and revive integration.
- Respawn cleanup.
- Correct damage attribution.
- Protection against excessive stacking.

Keep balance-changing behavior disabled by default until validated.

### FEATURE 142 — WEAPON MELEE

Implement close-range in-game weapon melee.

Include:

- Compatible weapon selection.
- First-person animations.
- Third-person animations.
- Impact sounds.
- Configurable damage.
- Cooldowns.
- Server-authoritative validation.
- Kill attribution.
- Obituaries.
- Statistics.
- Bot integration.
- Weapon restrictions.

### FEATURE 147 — ADVANCED HEALTH INDICATOR

Provide Medics with advanced health information for authorized teammates.

Include:

- Health indicators.
- Injury severity.
- Distance.
- Configurable visibility.
- Existing Medic Request Marker integration.
- Appropriate team restrictions.

Do not expose hidden enemy information.

### FEATURE 151 — CONSTRUCTION PROGRESS HUD

Display Engineer construction and repair progress.

Include:

- Objective name.
- Progress percentage.
- Progress bar.
- Construction state.
- Repair state.
- Actual server-authoritative objective information.
- Original and compatible custom map support.

Do not require unnecessary map modifications.

### FEATURE 155 — ARTILLERY WARNING HUD

Implement authorized artillery warnings.

Include:

- Directional indicators.
- Warning icons.
- Optional sounds.
- Configurable duration.
- Team visibility restrictions.
- Appropriate warning cleanup.

Do not expose hidden enemy information.

### FEATURE 158 — SNIPER BREATH CONTROL

Implement optional in-game sniper breath control.

Include:

- Breath meter.
- Configurable duration.
- Recovery.
- Scope stabilization.
- Movement restrictions.
- Optional audio feedback.
- Client preferences.
- Original sniper behavior when disabled.

### FEATURE 160 — DISGUISE INDICATOR

Implement advanced Covert Ops disguise information.

Include:

- Disguise availability.
- Active disguise state.
- Legitimate disguise-loss conditions.
- HUD indicator.
- Configurable display.

Do not reveal unauthorized enemy identities.

### FEATURE 165 — CINEMATIC DEATH CAMERA

Extend the existing native camera architecture.

Include:

- Configurable duration.
- Camera transitions.
- Camera positioning.
- Client cancellation.
- Server permissions.
- Authorized snapshot visibility.
- Safe lifecycle cleanup.

Do not expose information outside the player's authorized snapshot.

Do not describe live camera behavior as recorded replay.

### FEATURE 168 — SPECTATOR MULTIVIEW

Audit and extend existing MultiView capabilities.

Include:

- Multiple authorized spectator views where supported.
- Selectable layouts.
- View switching.
- Configurable sizes.
- Spectator permissions.
- Locked-team restrictions.
- Competitive restrictions.
- Referee permissions.
- Anti-ghosting protection.
- Capability detection.
- Safe fallback.

Do not require a custom game engine.

### FEATURE 169 — BEST KILL OF THE MATCH

Implement automatic selection of a notable eligible kill.

Include:

- Configurable selection criteria.
- Player identity.
- Weapon information.
- Match context.
- Roll of Honor integration.
- Match statistics.
- Anti-farming protection.

Use actual recorded game data for replay only where supported.

Otherwise provide a statistical highlight without claiming replay functionality.

### FEATURE 173 — ADVANCED DAMAGE INDICATOR

Implement directional incoming-damage indicators.

Include:

- Configurable colors.
- Configurable opacity.
- Configurable duration.
- Configurable intensity.
- Accessibility options.
- Authorized player information only.

### FEATURE 174 — ADVANCED HITMARKER

Implement configurable hitmarker graphics and sounds.

Support:

- Normal hits.
- Headshots.
- Confirmed eliminations where authorized.
- Individual client preferences.
- Configurable sounds.
- Configurable colors.
- Configurable duration.

Do not reveal unauthorized hit information.

### FEATURE 175 — ANIMATED KILL FEED

Implement an animated kill feed matching the original PARAZIT visual identity.

Include:

- Player names.
- Original player name colors.
- Weapon icons.
- Configurable animations.
- Configurable position.
- Configurable duration.
- Configurable maximum entries.
- Existing obituary integration.

Prevent duplicate notifications.

### FEATURE 176 — OBJECTIVE PROGRESS HUD

Implement advanced objective progress information.

Include:

- Primary objectives.
- Secondary objectives.
- Authorized construction states.
- Objective completion.
- Relevant timers.
- Campaign support.
- Objective mode support.
- Compatible custom map support.

Integrate Feature 151 without duplicating systems.

### FEATURE 204 — WELCOME MENU

Create an original PARAZIT welcome menu.

Include:

- Server information.
- Mod introduction.
- Community rules.
- Available classes.
- Basic gameplay instructions.
- Player Profile introduction.
- Camera options.
- PRZAC information.
- Website links.
- Community links.
- Language selection where supported.
- Continue to game.
- Do not show again option.

Preserve preferences and avoid repeated interruptions.

### FEATURE 205 — PLAYER REPORT SYSTEM

Implement native player reporting.

Include:

- In-game reporting menu.
- Report categories.
- Optional descriptions.
- Player selection.
- Match context.
- Map context.
- Timestamp.
- Administrator notifications.
- Persistent report history.
- Report status.
- Rate limiting.
- Duplicate protection.
- Abuse prevention.
- Permission checks.

Do not automatically punish players solely because they receive reports.

### FEATURE 209 — SUSPICIOUS GAMEPLAY STATISTICS

Implement authorized server-side statistical indicators.

Analyze available legitimate gameplay data:

- Accuracy.
- Headshot ratios.
- Weapon-specific performance.
- Unusual performance changes.
- Repeated-opponent patterns.
- Abnormal scoring patterns.
- Existing PRZAC integrity events.

Include:

- Minimum sample sizes.
- Configurable thresholds.
- Contextual analysis.
- Administrator-only visibility.
- Statistical confidence limitations.
- False-positive protection.

Distinguish suspicious statistics from confirmed cheating.

Do not automatically ban players based solely on statistical anomalies.

Do not introduce mandatory invasive client scanning.

### FEATURE 210 — ANTI-CHEAT EVIDENCE DASHBOARD

Create an authorized PRZAC evidence dashboard.

Include:

- Player reports.
- Integrity events.
- Available authorized screenshots.
- Statistical indicators.
- Evidence timestamps.
- Match context.
- Evidence status.
- Administrator notes.
- Review history.
- Permission checks.
- Audit logging.
- Configurable evidence retention.

Integrate with the Web Admin Panel.

The native dashboard must remain functional without the web platform.

Protect private information and credentials.

### FEATURE 223 — DYNAMIC RAIN EFFECTS

Implement optional dynamic rain effects for compatible maps.

Include:

- Configurable intensity.
- Configurable particle density.
- Ambient audio.
- Indoor-area handling where supported.
- Map environment detection.
- Performance limits.
- Low-performance fallback.

### FEATURE 224 — IMPROVED MUZZLE FLASH

Create improved weapon muzzle-flash effects.

Include:

- Weapon-specific effects.
- Textures.
- Shaders.
- Optional dynamic lighting.
- Configurable intensity.
- Existing weapon support.
- New arsenal support.
- Accessibility options.
- Performance fallback.

### FEATURE 225 — BULLET IMPACT EFFECTS

Implement improved surface-dependent impact effects.

Support:

- Metal.
- Stone.
- Wood.
- Dirt.
- Other supported game surfaces.

Include:

- Appropriate particles.
- Decals.
- Sound effects.
- Configurable limits.
- Entity and decal cleanup.

Preserve existing gameplay damage and collision behavior.

### FEATURE 226 — IMPROVED SMOKE GRENADES

Improve smoke grenade visuals.

Include:

- Particle effects.
- Density transitions.
- Configurable performance settings.
- Original fallback.

Maintain fair and consistent gameplay visibility.

Do not provide settings that allow players to see through gameplay-relevant smoke unfairly.

### FEATURE 227 — WEAPON SOUND OVERHAUL

Create or integrate original or appropriately licensed weapon sounds.

Include:

- Firing sounds.
- Reload sounds.
- Impact sounds.
- Mechanical sounds.
- Existing weapons.
- New arsenal weapons.
- Original sound fallback.
- Client volume preferences.

Preserve the recognizable WWII atmosphere.

Do not use unlicensed assets extracted from commercial games.

### FEATURE 228 — INDOOR AND OUTDOOR SOUND EFFECTS

Implement environment-aware audio using available engine capabilities.

Include:

- Indoor sound variations.
- Outdoor sound variations.
- Distance behavior.
- Optional reverberation where supported.
- Capability detection.
- Original audio fallback.

Do not require a custom audio engine.

### FEATURE 230 — CUSTOM PARAZIT ANNOUNCER

Create an original or appropriately licensed PARAZIT announcer pack.

Include announcements for:

- Welcome.
- Match start.
- First Blood.
- Revenge.
- Killing Spree.
- Multikill.
- Bounty.
- Nemesis.
- Objective completed.
- Objective lost.
- Match victory.
- Match defeat.
- Match MVP.
- Best Kill of the Match.
- Roll of Honor.
- New rank.
- Achievement unlocked.

Include:

- Individual preferences.
- Volume controls.
- Cooldowns.
- Subtitle options.
- Existing announcement integration.
- Duplicate playback protection.

### FEATURE 231 — ANIMATED PARAZIT LOGO

Create a professional animated PARAZIT logo.

Use established clan colors:

PA — red.

RAZ — yellow.

IT — blue.

Clan accents — green.

MOD — metallic silver.

Use professional metallic framing and original PARAZIT styling.

Include:

- Game-compatible textures.
- Shaders.
- Main menu integration.
- Welcome menu integration.
- Loading screen integration where supported.
- Static fallback.
- Animation disable option.

Use the supplied PARAZIT logo artwork if accessible and appropriate.

If it is unavailable, create an original compatible logo matching the approved colors and identity.

### FEATURE 232 — DYNAMIC MAIN MENU BACKGROUND

Create a professional dynamic WWII-themed background.

Preserve:

- Original PARAZIT layout.
- Original buttons.
- Metallic frames.
- Original community links.
- Original branding.

Include optional:

- Atmospheric animation.
- Smoke.
- Lighting.
- Environmental movement.

Provide static and low-performance alternatives.

Do not replace the PARAZIT identity with generic gaming graphics.

## 23. ASSET PRODUCTION

Produce every required graphical and audio asset.

Include:

- MD3 models.
- First-person models.
- Third-person models.
- World models.
- Textures.
- Shaders.
- Weapon icons.
- HUD icons.
- Menu graphics.
- Helmet models.
- Dog tag models.
- Equipment models.
- Animations.
- Particle effects.
- Sound effects.
- Announcer audio.
- Animated logo.
- Dynamic background.

Use available authorized Blender, Python and other compatible asset-production tools.

Use formats supported by Enemy Territory.

Maintain reproducible asset-generation scripts where appropriate.

Document asset authorship and licenses.

Do not use placeholder media as final assets.

Do not falsely claim that an asset has been created.

If an essential asset cannot be produced, document the blocker and continue all independent implementation tasks.

## 24. CONFIGURATION AND MENUS

Every new feature must have appropriate configuration where necessary.

Use consistent PARAZIT CVAR naming.

Audit existing registered CVARs before introducing new ones.

Provide:

- Server enable and disable settings.
- Individual client preferences.
- Configurable intensity where appropriate.
- Configurable duration where appropriate.
- Performance settings.
- Accessibility settings.
- Administrator permissions where appropriate.

Create or extend menu sections:

- Advanced Combat Options.
- Tactical HUD Options.
- Camera Options.
- Visual Effects Options.
- Audio Options.
- Accessibility Options.
- Equipment Inventory.
- Player Reports.
- PRZAC Administration.

Enable safe cosmetic features by default where appropriate.

Keep unvalidated balance-changing mechanics disabled by default.

Do not enable experimental features on the production server.

Update generated configuration files and registered CVAR documentation.

## 25. DATABASE AND PLAYER DATA

Preserve existing player data.

Implement safe versioned database migrations.

Preserve:

- GUIDs.
- XP.
- Player identities.
- Administrator levels.
- Player statistics.
- Ranks.
- Achievements.
- Challenges.
- Medals.
- Historical records.
- PRZAC records.

Use transactional migrations.

Create verified backups before migrations.

Do not overwrite existing populated databases without appropriate migration handling.

Test upgrades from previous supported versions.

Do not fabricate missing historical statistics.

## 26. COMPATIBILITY REQUIREMENTS

Preserve all existing supported build targets:

- Windows x86.
- Windows x64.
- Linux x86.
- Linux x64.
- Linux ARM64.
- Alpine Linux x86_64.
- macOS Intel.
- macOS Apple Silicon.
- macOS Universal.
- Android ARM.
- Android ARM64.
- Android x86.
- Android x64.
- Existing supported WASM targets.

Preserve compatibility with:

- Enemy Territory 2.60b.
- ET Legacy.
- ETe.
- Other compatible clients.

Audit:

- Weapon ID limits.
- Entity limits.
- Configstring limits.
- Reliable command limits.
- Sound limits.
- Shader limits.
- Snapshot limits.
- Network bandwidth.
- CPU usage.
- GPU usage.
- Memory usage.

Use capability detection and graceful fallback.

Compilation success does not establish runtime compatibility.

Do not claim compatibility that has not been tested.

## 27. TESTING REQUIREMENTS

Create automated regression tests for all relevant native functionality.

Test every requested feature.

Test:

- Enable and disable behavior.
- Client preferences.
- Server permissions.
- Campaign transitions.
- Map changes.
- Reconnects.
- Death.
- Respawn.
- Spectator transitions.
- Team switching.
- Bot behavior.
- Weapon selection.
- Equipment selection.
- Camera behavior.
- Database persistence.
- XP Save.
- Player Profile.
- Achievements.
- Challenges.
- Rankings.
- Existing PRZAC functionality.
- Existing administrator commands.
- Country flags.
- Native connection announcements.
- Masked IPv4 addresses.
- Clean installations.
- Upgrade installations.
- Migration behavior.
- Network performance.
- Server performance.

Test graphical interfaces at:

- 4:3.
- 16:9.
- 16:10.
- Ultrawide resolutions.

Test keyboard and mouse interaction.

Perform local Windows gameplay validation and supported isolated runtime tests.

Compile Linux targets without deploying experimental binaries to production.

If graphical testing is blocked by environmental restrictions, continue automated testing and prepare a detailed manual gameplay checklist.

Never fabricate test results.

## 28. GITHUB WORKFLOW

Use dedicated development branches appropriate to each release milestone.

Suggested branches:

parazit-2.6-development

parazit-2.7-development

parazit-2.8-development

Reuse appropriate existing branches where available.

Use descriptive English commit messages.

Push meaningful incremental commits.

Update persistent checkpoints.

Create or update appropriate pull requests.

Resolve merge conflicts without discarding unrelated work.

Review all changes before merging.

Do not force-push protected branches.

Do not merge incomplete or failing implementations.

Do not expose private information or credentials.

Continue automatically after completing individual commits and development stages.

## 29. DOCUMENTATION AND WIKI

All repository documentation must be written in English.

Update:

- README.md.
- CHANGELOG.md.
- SERVER_SETUP.md.
- PRZAC.md.
- Registered CVAR documentation.
- Administration command documentation.
- Gameplay documentation.
- Weapon documentation.
- Equipment documentation.
- Camera documentation.
- Accessibility documentation.
- Web API documentation.
- Web installation documentation.
- Security documentation.
- Compatibility documentation.
- Migration documentation.
- Troubleshooting documentation.
- Asset licenses.
- Manual gameplay test documentation.

Update the GitHub Wiki:

https://github.com/gavrila/PARAZIT-Mod/wiki

Preserve existing documentation and historical release information.

Document every implemented feature, setting, permission and known limitation.

## 30. PACKAGING AND RELEASES

For each eligible game release, generate version-specific packages.

Required naming format:

PARAZIT-Mod-VERSION-Full.zip

PARAZIT-Mod-VERSION.pk3

PARAZIT-Mod-VERSION-Windows.zip

PARAZIT-Mod-VERSION-Linux.tar.gz

PARAZIT-Mod-VERSION-Server-Configs.zip

PARAZIT-Mod-VERSION-Documentation.zip

Generate all other supported platform packages.

Generate SHA256SUMS.txt.

Include all required:

- Models.
- Textures.
- Shaders.
- Sounds.
- Animations.
- Menus.
- HUD assets.
- Configuration files.
- Documentation.

Include required game media inside the official PK3.

Do not require separate unofficial media packages.

Verify archive integrity, checksums, module versions and package completeness.

Never include production passwords, authentication keys, private server configurations or production databases.

Publish stable releases only after mandatory implementation and validation requirements pass.

If mandatory runtime testing is blocked, use an appropriately labeled release candidate where authorized.

Do not falsely mark an incomplete build as Stable.

Provide permanent verified direct download links.

## 31. COMPLETE FEATURE CHECKLIST

The 2.8.0 milestone contains exactly 30 selected features:

[ ] 136 — Suppression Effect

[ ] 137 — Shell Shock

[ ] 138 — Destructible Helmets

[ ] 139 — Bleeding System

[ ] 142 — Weapon Melee

[ ] 147 — Advanced Health Indicator

[ ] 151 — Construction Progress HUD

[ ] 155 — Artillery Warning HUD

[ ] 158 — Sniper Breath Control

[ ] 160 — Disguise Indicator

[ ] 165 — Cinematic Death Camera

[ ] 168 — Spectator MultiView

[ ] 169 — Best Kill of the Match

[ ] 173 — Advanced Damage Indicator

[ ] 174 — Advanced Hitmarker

[ ] 175 — Animated Kill Feed

[ ] 176 — Objective Progress HUD

[ ] 204 — Welcome Menu

[ ] 205 — Player Report System

[ ] 209 — Suspicious Gameplay Statistics

[ ] 210 — Anti-Cheat Evidence Dashboard

[ ] 223 — Dynamic Rain Effects

[ ] 224 — Improved Muzzle Flash

[ ] 225 — Bullet Impact Effects

[ ] 226 — Improved Smoke Grenades

[ ] 227 — Weapon Sound Overhaul

[ ] 228 — Indoor and Outdoor Sound Effects

[ ] 230 — Custom PARAZIT Announcer

[ ] 231 — Animated PARAZIT Logo

[ ] 232 — Dynamic Main Menu Background

Maintain this checklist in the repository.

For every feature, track:

- Source implementation.
- Assets.
- Configuration.
- Menu integration.
- Automated tests.
- Runtime tests.
- Compatibility.
- Documentation.
- Packaging.

Do not mark a feature complete merely because its CVAR or menu exists.

Do not silently remove, postpone or replace approved features.

If an engine limitation prevents exact implementation, provide the closest technically valid native alternative and document the difference.

## 32. BLOCKER HANDLING

Do not suspend the entire project because of:

- Missing minor technical details.
- Unspecified numerical defaults.
- Unspecified graphical dimensions.
- Unspecified animation durations.
- Unspecified sound volume.
- Unspecified menu positioning.
- Temporary build failures.
- Temporary test failures.
- Individual asset-production failures.
- Individual platform limitations.

Make reasonable technical decisions.

Document assumptions.

Continue independent work.

Only request user intervention when an essential authorization, inaccessible resource or genuine external restriction prevents further progress.

Do not repeatedly ask for specifications already provided in this document.

Feature 136 is fully specified.

The 2.6.x roadmap is fully specified.

The 2.7.x roadmap is fully specified.

The 2.8.x roadmap is fully specified.

No additional routine approval is required.

## 33. FINAL COMPLETION REPORT

Provide the final report in Romanian.

Include:

- Completed 2.6.x features.
- Completed 2.7.x features.
- Completed 2.8.x features.
- Status of all 30 selected features.
- Created models and media.
- Native functionality.
- Configuration settings.
- Client preferences.
- Database migrations.
- Automated test results.
- Runtime test results.
- Platform compilation results.
- GitHub commits.
- Pull requests.
- Wiki updates.
- Release status.
- Package sizes.
- SHA256 verification.
- Permanent direct download links.
- Remaining blockers.
- Known compatibility limitations.

Report only verified results.

## 34. FINAL EXECUTION DIRECTIVE

Save this complete master specification to the repository immediately.

Resume from the latest verified development checkpoint.

Begin actual implementation.

Complete existing unfinished mandatory validation.

Execute the 2.6.x roadmap.

Execute the 2.7.x roadmap.

Execute the 2.8.x roadmap.

Continue automatically between milestones.

Do not stop after individual features.

Do not stop after individual commits.

Do not stop after individual builds.

Do not stop after individual pull requests.

Do not wait for routine confirmation.

Do not request the missing Feature 136 specification again.

Do not request the missing 2.6.x or 2.7.x roadmap again.

All required specifications are included above.

Preserve persistent checkpoints.

Push incremental progress to GitHub.

Resume interrupted work whenever the authorized execution environment becomes available.

Continue until all approved work is completed or a genuine external blocker prevents further independent progress.

START IMPLEMENTATION NOW.