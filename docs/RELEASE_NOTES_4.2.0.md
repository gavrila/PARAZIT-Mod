# PARAZIT-Mod 4.2.0 - Advanced Gameplay & Competitive Experience

Release notes. Final validation evidence is recorded in `TEST_REPORT_4.2.0.md`
at the repository root; unperformed checks are listed there as NOT TESTED or
BLOCKED and are never claimed as PASS.

## Highlights

- **Play of the Game** highlight scoring and bounded intermission summary
  (explicitly summary/replay-plan only, not a 3D video clip).
- **Kill Cam 3.0** slow-motion progress, skip command, extended label and
  attacker HP/distance/hit metadata on the existing Kill Cam camera.
- **Weapon Mastery** (six levels, configurable thresholds, anti-farm, DB) and
  **Class Mastery** (five classes, affinity weighting, per-minute caps).
- **Prestige 2.0** status/badge tiers and **Player Titles** earned-only catalog
  with protected-name rejection.
- **Daily Login Rewards** (UTC day, active-play requirement, streak, 7-day
  cosmetic cycle, duplicate/rollback protection).
- **Advanced Suppression** accessibility scaling and smooth bounded curve;
  **Advanced Medic** `!medic` request routing; **Cinematic Spectator** server
  auto-follow rotation.
- **Match Timeline** bounded chronological events, **Personal Match Report**
  storage/command, **Advanced Scoreboard** server-sorted pages and
  **Weapon Statistics HUD** server-authoritative client overlay.
- **Damage Direction Indicator** 4/8 direction style, scale and fade;
  **Server Performance Monitor** bounded samples and warnings; **Live Web
  Statistics 2.0** escaped snapshot plus webadmin public `/stats`.
- **Dynamic Battlefield** bounded plan and client precipitation intensity and
  quality (map fog/smoke and thunder/light renderers remain honest partials).
- **Interactive HUD Editor** grid/preview and grid snapping for Weapon HUD;
  **Advanced Crosshair Editor** CVAR-driven procedural crosshair without any
  aim assistance.
- **Advanced Crash Protection**: intermission diagnostics, guarded transition
  order and defensive checks. Historical production signal 11/exit 139 root
  cause was not reproducible or confirmed.
- SQLite **schema v4** additive tables and deletion trigger; backward compatible
  with existing profiles, stats, ranks and 4.1.1 AI/FunnyBot/AIHuman systems.
- Sectioned `parazit.cfg` sections 90-93 with descriptions and four 4.2.0
  example configurations; regenerated CVAR/command references and README.

## Validation summary

See `TEST_REPORT_4.2.0.md` for the exact commands, counts and environment. The
release workflow runs the same configuration/doc audits, cross-platform build
matrix and optional published release gates. Long-duration staging tests
(100 map transitions, 60-minute 30-bot load, physical multi-client capture) are
only claimed if actually executed and recorded.
