# PARAZIT-Mod changelog

## 2.4.2 (unreleased)

### English

#### Added

- Report received and client-reported module counts for the last completed PRZAC scan.
- Show recent command permission decisions with `!adminaudit` without exposing arguments or player identifiers.

#### Fixed

- Give PRZAC heartbeats and paced cvar replies reliable command slots during module scans.
- Exclude the auto-role key and engine passwords from PRZAC cvar replies.

### Deutsch

#### Added

- Empfangene und vom Client gemeldete Modulzahlen für den letzten abgeschlossenen PRZAC-Scan anzeigen.
- Letzte Berechtigungsentscheidungen mit `!adminaudit` anzeigen, ohne Argumente oder Spielerkennungen offenzulegen.

#### Fixed

- PRZAC-Heartbeats und dosierten Cvar-Antworten während Modulscans Platz für zuverlässige Befehle geben.
- Auto-Rollenschlüssel und Engine-Passwörter von PRZAC-Cvar-Antworten ausschließen.

## 2.4.1 (unreleased)

### English

#### Added

- Fill objective teams with managed Omni-Bot players while reserving slots for humans.
- Optionally balance human teams during warmup or when an eligible player is in limbo.

#### Fixed

- Prevent bots using the loopback address from receiving local referee privileges.

### Deutsch

#### Added

- Objective-Teams mit verwalteten Omni-Bots auffüllen und Plätze für Menschen freihalten.
- Menschliche Teams optional im Warmup oder bei einem geeigneten Spieler im Limbo ausgleichen.

#### Fixed

- Bots mit Loopback-Adresse erhalten keine lokalen Schiedsrichterrechte.

## 2.4.0 (unreleased)

### English

#### Added

- Configure inclusive human-player limits per map for objective rotation.
- Optionally filter objective vote candidates by the current population and rotation pool.

### Deutsch

#### Added

- Inklusive Grenzen für menschliche Spieler pro Karte in der Objective-Rotation konfigurieren.
- Kandidaten für Objective-Abstimmungen optional nach Spielerzahl und Rotationsliste filtern.

## 2.3.8 (unreleased)

### Added

- Native Auto Shoutcaster and Auto Referee grant roles after Xmod GUID authentication and a private key challenge. Both roles are disabled by default.
- Display the remaining fuse seconds on the dynamite crosshair and keep the countdown tied to the fuse set when the charge was armed.

### Fixed

- Auto-role verification waits for the connection command burst to clear and retries if the engine throttles the response.
- Space out background JXAC status and module reports so the engine's flood protection can deliver them to the server.

### Modified

- Rename Xmod GUID, Authentication, and Database to PARAZIT. Migrate the default SQLite database to `parazit.db` with a backup and preserve existing GUIDs and authentication protocol.
- Rename JXAC to PRZAC, import legacy configurations and screenshots, and retain legacy cvar and command aliases.

## 2.3.7 — Advanced Map Rotation (unreleased)

V1 adds opt-in objective-mode population-aware fallback rotation: count connected human Axis/Allies players at match exit, choose the small or large administrator map list, select the next valid map in list order (wrap to first), exclude current map and configured voting exclusions, validate BSPs, preserve a valid map-vote winner and fall back to original nextmap if no eligible map exists. Build and runtime validation pending.
## 2.3.7 — Native connection announcements (unreleased)

- Resolve GeoIP country after session initialization and restoration.
- Include country and masked IPv4 in the native human connection announcement; hide other address formats.
- Preserve existing country flag configuration and skip announcements on map changes.
- Remove the duplicate German changelog translation.


## 2.3.6 — Advanced Map Voting (validated; release publication pending)

- Objective-mode, opt-in map voting with administrator allowlist, exclusions, BSP validation and duplicate/current-map filtering.
- Recent-map history across map changes, minimum map age and oldest-map tie breaking.
- Human Axis/Allies ballots, replaceable votes, rate limiting, and original rotation fallback.
- Graphical intermission menu with map previews, mouse and 1–9 keyboard voting, countdown and live counts.
- V4: green winner highlight, vote percentages, voter total, frozen final counts, voting lock and configurable result display.
- V5: optional randomized candidate sampling across the full eligible allowlist, without duplicates.
- V6: optional disk-backed recent-map history (up to 13 distinct maps), restored after restart; incomplete writes are ignored.
- Generated configuration includes result time, random selection and persistent history; voting remains opt-in.
- Maintainer branding updated to `{PRZ}Gavrila`; upstream copyright and credits retained.

Map Voting V1–V6 is merged into main (018f632). Multi-Platform #41 passed all 27 jobs on retry; Quick Linux and Mixed #37 passed. Documentation #9 passed on the feature branch. The maintainer confirmed V6 server testing. GitHub release publication is pending.

## 2.3.5


- Rebranded public configuration and multiplatform packaging; added client PK3 generation.

Updated: 2026-10-09 · Unreleased

- **Fixed:**
  - Fixed macOS architecture checks and Universal packaging in GitHub Actions; added missing Alpine Linux headers.
  - Fixed configuration documentation lookup on case-sensitive filesystems to unblock Linux documentation builds.
  - Removed a duplicate cvar reference that broke Read the Docs builds on Linux.
  - Store relative admin and JXAC logs in the mod directory; default JXAC logs use `jxac/jxac.log`.
  - Prevented duplicate archive members when rebuilding WASM libraries.
  - Moved VPN API checks off the game thread; cancelled stale decisions after disconnects and map changes.
  - Isolated Unix VPN socket signals and kept DNS resolver code loaded across map changes; preserved musl crash logs.
  - Preserved pointer-sized native engine arguments, including macOS ARM64; corrected musl bot compilation.
  - Prevented repeated Daybreak countdown completion and separated bomb and secret-room counters.
  - Protected `level.db` against overwrites after load errors; atomic saves with a backup.
  - Corrected bomb models, textures and weapon icons.
  - Fixed loading issues caused by oversized MD3 surfaces.
  - Both bombs can be thrown on either team after `/give all`.
  - Fixed Limbo and intermission panels drifting after map changes.
  - Fireteam data is correctly reset and reloaded after `vid_restart`.
  - Corrected the PPSH graphic in the Limbo menu.
  - Applied custom weapon settings consistently on the server and client, including zero values and disabled flags.
  - Reapplied forced cvars continuously and restored them after client restarts.
  - Preserved chat text and special characters; limited JXAC bulk traffic and adapted UDP screenshot chunks to engine limits.
  - Fixed false JXAC heartbeat timeouts after connecting, map changes and client restarts; cleared stale client state.
  - Persisted timed and permanent `!nospam` restrictions, sharing one cooldown across text and voice channels.

- **Modified:**
  - Separate host, mod and private settings across three configs without duplicate assignments.
  - Ship editable Antirush rules beside the server modules, outside the PK3.
  - Updated mod version, build metadata and PK3/release names to 2.0.4.
  - Separate Axis and Allies bombs with dedicated models and weapon scripts.
  - Nitmod-style intermission with twelve awards, icons and result values.
  - The game world remains visible behind the intermission menu.
  - Logged objective names for planting, defusing, dropping, returning, capturing and destruction.
  - `g_logOptions`: flag 1 adds local date/time, flag 4 stays unused; flag 32 enables objective logs.

- **Added:**
  - Complete `server.cfg`, `parazit.cfg` and a blank `server-private.cfg` template in release archives.
  - Sphinx documentation and Read the Docs configuration with searchable command and cvar references.
  - Built-in Antirush and VPN admin commands with permissions, help and audit logs.
  - Persistent VPN IP/range lists and authenticated Xmod GUID exemptions, compatible with the old Java database.
  - Native Antirush with 30 map presets, objective/trickplant protection, bot holds, class charge drain and an authenticated GUID editor.
  - Integrated PR #192 VPN providers with bundled JsonCpp and native Windows, Linux and macOS support.
  - Extended VPN release builds to Linux x86/x64/ARM64, macOS Intel/Apple Silicon and separate Alpine/musl modules.
  - `weaponcard03.tga` for the PPSH in the Limbo menu.
  - Round counters for sprees, healing, revives and class achievements.
  - Local Linux 32/64-bit builds on Windows without WSL.
  - Updated Windows, Linux 32/64-bit and WASM32 builds.
  - Gitignore rules for the test environment, local tests, screenshots and logs.
  - `/records`, `!records` and `!stats`, with SQLite map records controlled by `g_mapRecords` (default: 1).

- **Removed:**
  - Obsolete bomb models replaced by the new models.
