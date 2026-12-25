# PARAZIT-Mod

A **Wolfenstein: Enemy Territory** mod with Engineer equipment, spectator cameras, persistent player profiles and server administration tools.

**[Download 3.2.6 Stable](https://github.com/gavrila/PARAZIT-Mod/releases/download/v3.2.6/PARAZIT-Mod-3.2.6-Full.zip)** · [All platforms and checksums](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v3.2.6) · [Configuration guide](docs/CONFIGURATION_GUIDE.md) · [Changelog](CHANGELOG.md)

## 4.0.0 Local integration candidate (unpublished - NOT Stable)

The 4.0.0 tree integrates the 3.5.0 gameplay/performance options, 3.6.0 SQLite schema-v3 competitive/progression commands and 3.7.0 native Discord/Web Admin/RCON/watchdog services on top of the 3.4.0 fixes. It is a **local integration release candidate, not a Stable release**: real external Discord delivery was validated on Windows with an owner-supplied private webhook (`DISCORD_LIVE_VALIDATION.md`), LAST STAND/weather/competitive commands and a three-map campaign rotation were exercised on an isolated real ET:Legacy client/server, and progressive Omni-Bot stress evidence is in `PARAZIT-4.0.0-Development-Reports/`. Cross-platform CI builds passed on draft PR #29 (Windows, Linux x86_64/i386/ARM64, Alpine musl, macOS Intel/Apple Silicon, Android, WebAssembly); cross-platform runtime validation, full profiling, moving/lean hitbox registration, ET 2.60b capability-less in-game spawn and production Web Admin/TLS soak remain pending. A clearly labeled NOT Stable prerelease is available at [v4.0.0-rc2](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v4.0.0-rc2); see `KNOWN_ISSUES.md`, `TEST_RESULTS.md` and [changelog](CHANGELOG.md).

## 3.4.0 Development candidate (unpublished)

The original PARAZIT-Mod 3.2.6 Stable menus and visual interface (main menu, Limbo, vote, controls/binds, graphics, HUD options, fonts, colors, backgrounds, textures, layout and PARAZIT-Clan branding) are restored exactly from the 3.2.6 source/PK3 assets; the new 3.4.0 UI redesign screens and theme were removed. All 3.4.0 backend improvements remain: server stability, client-server NCS/RPCS/XCS transport and `tinfo2` chunking with legacy fallback, reliable command overflow protection, hitbox/antilag fixes, Omni-Bot fixes, SQLite optimizations, Profile 2.0 persistence backend (weapon statistics, match history, records, assists, achievements, prestige, privacy), PRZAC security improvements and CSV reports, configurable notification switches, and performance optimizations. Keep the released 3.2.6 package for production until the 3.4.0 validation and publication gates are approved. See [development reports](PARAZIT-3.4.0-Development-Reports/README.md) and [changelog](CHANGELOG.md).

## 3.2.6 Stable

Chat shortcuts are enabled by default and grouped into three Key Bindings pages, spectator feeds show player slots, and normal death animations finish cleanly on corpses. The Molotov now has a cloth wick, animated flame and smoke, and PRZAC clients report advisory SHA-256 digests and Windows Authenticode status without overriding server rules. See the [configuration guide](docs/CONFIGURATION_GUIDE.md).

## 3.2.5 Stable

See [player controls](docs/CONFIGURATION_GUIDE.md) for the Key Bindings menu, Space camera rotation and personal timer controls. Use the same version on clients and server.

## PARAZIT-Clan configuration

[Server settings](parazit/parazit.cfg) · [PRZAC rules](parazit/przac/przac_forcecvar.cfg) · [Optional player binds](parazit/parazit-bind.cfg)

These files are the current profile for new builds. For 3.2.4 Stable, use the [supplementary clan archive](https://github.com/gavrila/PARAZIT-Mod/raw/refs/heads/main/.github/downloads/PARAZIT-Clan-3.2.4-Config.zip). Keep the folder layout. Review the Linux Omni-bot path, campaign settings and PRZAC policy before deploying. Back up existing files and keep credentials in `server-private.cfg`.

Players can put `parazit-bind.cfg` in the local `parazit/` directory, save their bindings with `/writeconfig backup_parazit-bind.cfg` and run `/exec parazit-bind.cfg`. This replaces 36 bindings including NumPad 1–6. MultiView can switch you to spectator. Select the target slot in Key Bindings.

## Get started

1. Back up your SQLite database and private configuration. Install the matching server module and `parazit-3.2.6.pk3`. Move old PK3s and local Bomb test overrides outside the active mod folder.
2. Merge the [server settings](docs/SERVER_SETUP.md) into your configuration. Keep existing private files and map rotations.
3. Start with `+set fs_game parazit +exec server.cfg`. To enable Engineer barricades, set `g_parazitSandbags "1"` in `parazit.cfg` and use `/sandbags` on clear, level ground.

## Engineer equipment

| Burlap barricade | PARAZIT Bomb |
| --- | --- |
| ![Seven muddy burlap bags in two staggered rows](.github/previews/sandbags.jpg) | ![Dark metal Bomb with the PARAZIT crest](.github/previews/bomb.jpg) |
| The temporary barricade lasts up to 30 seconds. | Level 5 Engineers receive it when the 512 bit of `g_weapons` is enabled. |

Both previews are Blender renders of the shipped 3.2.4 models. In-game lighting varies by map.

## Resources

| Task | Links |
| --- | --- |
| Configure a server | [Configuration](docs/CONFIGURATION_GUIDE.md) · [Server CVARs](docs/SERVER_CVARS.md) · [Client CVARs](docs/CLIENT_CVARS.md) · [PRZAC](docs/PRZAC.md) |
| Find a command | [Player commands](#commands) · [Admin commands](#admin-commands) · [Game modes](docs/GAME_MODES.md) |
| Build or contribute | [Build instructions](docs/BUILD_CURRENT.md) · [Contributing](CONTRIBUTING.md) · [Security](SECURITY.md) · [Support](SUPPORT.md) |
| Older downloads | [2.5.2](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v2.5.2) · [2.4.5](https://github.com/gavrila/PARAZIT-Mod/releases/tag/v2.4.5) |

[English](docs/en/index.md) · [Română](docs/ro/index.md) · [Deutsch](docs/de/index.md) · [Magyar](docs/hu/index.md) · [Polski](docs/pl/index.md) · [Français](docs/fr/index.md) · [Wiki](https://github.com/gavrila/PARAZIT-Mod/wiki)

Maintained by **{PRZ}Gavrila** · [parazit.ro](https://www.parazit.ro)

## Table of Contents

- [Features](#features)
  - [Gameplay Features](#gameplay-features)
  - [Admin System](#admin-system)
  - [Lua Scripting](#lua-scripting)
  - [Bot Support](#bot-support)
- [Installation](#installation)
- [Server Configuration](#server-configuration)
  - [Key CVARs](#key-cvars)
  - [Game Modes](#game-modes)
- [Admin Commands](#admin-commands)
- [Building from Source](#building-from-source)
- [Platform Support](#platform-support)
- [License](#license)

---

## Commands

- Use `/inspect` with a supported weapon. Use `/tacticalping` on a visible surface when the server enables team pings.
- For automatic spectator views, enable both `g_parazitMultiView` and `g_parazitMultiViewAuto` on the server. Spectator permissions still apply.

- Use `/scorePage` to cycle overflow rows with the scoreboard open. Each team column cycles independently.
- Set `cg_liveStats 1` for personal score updates every five seconds during play. Use `/hitregions` for enemy hit counts and `/smgranks` for the top five active players by combined classic SMG kills (MP40, Thompson and Sten; the reserved former PPSh statistics slot remains for compatibility).
- Enable `cg_compactSelector 1` for a short bank display, `cg_drawFireteamOverlay 2` for health gauges and `cg_obituaryLocation 2` for graphical death notifications.
- Development option: `g_parazitEvidenceDashboard 1` enables PARAZIT Options > Evidence Review for authenticated positive-level moderators with `B/evidenceReview`. Select a connected player and refresh for a private 30-second snapshot; report counts additionally require `B/reportReview` and enabled reporting. PRZAC status, allegations and statistical hints remain separate, not a verdict.
- Development option: `g_parazitSuspiciousStats 1` enables private match-local SMG review statistics. Authenticated positive-level administrators with `B/evidenceReview` can use `/reviewstats SLOT` to see per-weapon shot/human-hit/head-hit counts and minimum-sample review hints. These are descriptive statistics, never automatic sanctions or cheat verdicts.
- Development option: `g_parazitPlayerReports 1` enables PARAZIT Options > Report Player. Players confirm the connected target before submitting; `/myreports [beforeID]` lists only their own reports. Authenticated administrators with `B/reportReview` (and positive admin level) use `/reports [beforeID]` and `/reportstatus ID 0|1|2|3` (open/reviewing/resolved/dismissed). No automatic sanctions. See [report operation and privacy](docs/development/post-3.0-roadmap.md#player-report-system-205).
- PARAZIT Options > Welcome opens the introductory guide. Show next time opts in to showing it once on the next in-game menu opening; Do not show again keeps it disabled. It never forces a popup into active play.
- Development option: `cg_parazitObjectiveProgress 1` (Display) shows the local team's numbered map-script objectives: + complete, - open, X failed and ? not reported. Uses existing objective-mode, Stopwatch and Campaign metadata.
- Development option: `g_parazitBestKill 1` adds a round-end human-versus-human firearm highlight to Roll of Honor > Performance; criteria 1 = distance, 2 = confirmed headshot, 3 = both (`g_parazitBestKillCriteria 3`). No replay.
- Development option: `g_parazitMultiView 1` enables up to four free-spectator insets for authorized players in client slots 0–31. Use `/mvactivate`, `/mvadd ID`, `/mvdel ID`, `/mvnone`; both teams must be viewable.
- Development option: `cg_parazitCinematicDeathCam 1` adds optional styling to the existing server-authorized kill camera in Cameras; no replay or extended feed.
- Development option: `g_parazitSniperBreath 1` enables stationary scoped breath control with the existing Sprint key and stamina meter. Release to recover stamina.
- Development option: `g_parazitWeaponMelee 1` enables an optional unbound `weaponmelee` control in Misc; only eligible classic primary weapons, with an enemy-only server trace and local swing. Knife statistics are shared.
- Development option: `cg_parazitDisguiseStatus 1` adds own disguise active/lost labels beside the existing uniform icon in Display.
- Development option: `cg_parazitArtilleryAlert 1` replaces the existing friendly artillery hint with a high-contrast banner (Display), respecting `cg_artilleryHints`.
- Development option: `cg_parazitSuppression 1` enables subtle fading screen edges on nearby visible enemy wall impacts (Display), without audio or gameplay penalties.
- Development option: `cg_parazitKillFeedAnim 1` animates the existing obituary popup feed (Display); `cg_parazitKillFeedAnimTime` controls the 80–600 ms entrance duration, default 200 ms.
- Optional Lua modules can call `et.GetHitRegions(slot)` for a snapshot with head, body, arms and legs counters. Disconnected slots return nil.
- Administrators can list trusted preset names in `g_customVotes`. For example, `set g_customVotes "practice"` permits `/callvote custom practice` if the server provides `votes/practice.cfg`. Keep the list empty to disable presets. Review all commands in the file and ensure supplemental packages cannot override it.

## Package and gameplay features

The Full package includes the client PK3, matching server modules, public
configuration, and installation documentation. Upgrade the server and clients
together. Back up player databases and PRZAC files before any migration.

- Use time windows, weights, persistent history, and MapVote popularity to configure objective rotation.
- Manage Omni-Bot population, difficulty, and classes per map, with population and skill-based balancing.
- Save lifetime player stats, enforce temporary punishments, and retain eligible reconnect cooldowns and round XP.
- View the authenticated Player Profile from the main menu or bind `parazitprofile` to a key. Enable lifetime statistics for permanent ranks and UTC challenges.
- Browse permanent ranks, UTC challenges, and five lifetime progression medals from the Player Profile. Medal unlocks use credited kills against authenticated human opponents and survive reconnects.
- View the authenticated lifetime kill leaderboard from the Player Profile or `!stats --top`.
- Configure server-authorized Panzer, mortar, rifle-grenade, hand-grenade, artillery, Limbo objective, and optional post-death camera views in **PARAZIT Options → Cameras**.
- Configure kill notifications, optional scoreboard details, and private SQLite snapshots.

[Installation and migration](docs/SERVER_SETUP.md) · [Changelog](CHANGELOG.md)

## Features

### Gameplay Features

| Feature | Description | CVAR |
|---------|-------------|------|
| **XP Save** | Saves player XP across map changes and reconnects | `g_xpSave` |
| **Killing Spree** | Announces killing sprees and tracks records | `g_killingSpree` |
| **Goomba Kills** | Damage from landing on other players (Mario-style) | `g_goomba` |
| **Player Shove** | Push teammates out of your way | `g_shove` |
| **Corpse Dragging** | Drag dead bodies to safety for revival | `g_dragCorpse` |
| **Play Dead** | Fake death to surprise enemies | `g_playDead` |
| **Poison Syringes** | Medics can poison enemies with special syringes | `g_poisonSyringes` |
| **Anti-Warp** | Prevents warping exploits from laggy players | `g_antiwarp` |
| **Private Messages** | Send private messages between players | `g_privateMessages` |
| **Banners** | Rotating server messages | `g_banners` |
| **Watermark** | Display server watermark on screen | `g_watermark` |
| **Trip Mines** | Engineers (skill lvl 3+) can place laser-triggered tripmine explosives | `g_weapons` (8192) |

### Fun Game Modes

| Mode | Description | CVAR |
|------|-------------|------|
| **Panzer War** | All players spawn with Panzerfausts, infinite ammo, reduced damage | `g_panzerWar` |
| **Sniper War** | All players spawn as Covert Ops with sniper rifles, instant headshot kills | `g_sniperWar` |
| **Knife Only** | Melee-only combat | `g_knifeonly` |

### Admin System

PARAZIT-Mod includes a powerful admin system with multi-level permissions:

- **Level-based administration** - Assign different permission levels to admins
- **User database** - Persistent storage of admin accounts and bans
- **Ban system** - IP and GUID-based banning with duration support
- **Admin logging** - Track all admin actions
- **Custom Commands** - Define your own admin commands via `commands.db`

Enable with: `g_admin 1`

### Lua Scripting

Lua 5.4.7 is fully integrated for server-side scripting:

- Create custom game logic
- Extend admin commands
- Add new gameplay features
- Supports up to 64 Lua VMs simultaneously

**Supported Platforms:**
- Linux 32-bit (i386)
- Linux 64-bit (x86_64)
- Windows 32-bit (x86)
- Windows 64-bit (x64)

Lua is compiled as a static library—no external installation required.

### Bot Support

Full **Omnibot** integration for AI-controlled players:

- Enable with: `omnibot_enable 1`
- Requires Omnibot library files (not included)

---

## Installation

1. Download the latest release from the [Releases](../../releases) page
2. Extract files to your ET server's mod folder:
   ```
   /path/to/enemy-territory/parazit/
   ```
3. Start your server with `+set fs_game parazit`

### Required Files

```
parazit/
├── parazit-<version>.pk3  # Client-side assets (cgame, ui)
├── qagame.mp.*.so      # Linux server module
├── qagame_mp_*.dll     # Windows server module
├── parazit.cfg            # Mod configuration
└── server.cfg          # Server configuration
```

---

## Server Configuration

### Key CVARs

#### Gameplay Settings

| CVAR | Default | Description |
|------|---------|-------------|
| `g_xpSave` | 0 | XP save mode (0=off, 1=on, 2=reset on campaign) |
| `g_xpSaveTimeout` | 0 | Time in seconds before saved XP expires |
| `g_xpMax` | 0 | Maximum XP a player can earn (0=unlimited) |
| `g_killingSpree` | 0 | Killing spree announcements (0=off, 1=on, 2=record) |
| `g_goomba` | 0 | Goomba damage multiplier (0=disabled) |
| `g_shove` | 0 | Shove distance (0=disabled, try 100) |
| `g_dragCorpse` | 0 | Enable corpse dragging |
| `g_playDead` | 0 | Enable play dead feature |
| `g_poisonSyringes` | 0 | Enable poison syringes |
| `g_antiwarp` | 1 | Anti-warp protection flags |

#### Team Settings

| CVAR | Default | Description |
|------|---------|-------------|
| `team_maxMedics` | -1 | Max medics per team (-1=unlimited) |
| `team_maxEngineers` | -1 | Max engineers per team |
| `team_maxFieldOps` | -1 | Max field ops per team |
| `team_maxCovertOps` | -1 | Max covert ops per team |
| `team_maxPanzers` | -1 | Max players with Panzerfaust |
| `team_maxMortars` | -1 | Max players with mortar |

#### Admin Settings

| CVAR | Default | Description |
|------|---------|-------------|
| `g_admin` | 0 | Enable admin system |
| `g_adminLog` | "" | Admin action log file |
| `g_kickTime` | 120 | Default kick duration (seconds) |
| `g_muteTime` | 60 | Default mute duration (seconds) |

---

## Admin Commands

Admin commands use the `!` prefix (e.g., `!kick player`).

### Player Management

| Command | Description | Usage |
|---------|-------------|-------|
| `!kick` | Kick a player | `!kick <player> [reason]` |
| `!ban` | Ban a player | `!ban <player> [duration] [reason]` |
| `!unban` | Remove a ban | `!unban <ban#>` |
| `!mute` | Mute a player | `!mute <player> [duration]` |
| `!unmute` | Unmute a player | `!unmute <player>` |
| `!putteam` | Move player to team | `!putteam <player> <r/b/s>` |
| `!spec` | Move player to spectator | `!spec <player>` |
| `!rename` | Rename a player | `!rename <player> <newname>` |

### Fun Commands

| Command | Description | Usage |
|---------|-------------|-------|
| `!slap` | Slap a player (damage + knockback) | `!slap <player>` |
| `!smite` | Kill a player with lightning | `!smite <player>` |
| `!fling` | Launch a player into the air | `!fling <player>` |
| `!throw` | Throw a player in view direction | `!throw <player>` |
| `!splat` | Flatten a player | `!splat <player>` |
| `!shake` | Shake a player's screen | `!shake <player>` |
| `!disorient` | Disorient a player's controls | `!disorient <player>` |
| `!glow` | Make a player glow | `!glow <player> <color>` |
| `!pants` | Remove a player's pants | `!pants <player>` |
| `!chicken` | Turn player into a chicken | `!chicken <player>` |
| `!crybaby` | Make player cry | `!crybaby <player>` |

### Server Management

| Command | Description | Usage |
|---------|-------------|-------|
| `!nextmap` | Skip to next map | `!nextmap` |
| `!restart` | Restart current map | `!restart` |
| `!reset` | Reset match | `!reset` |
| `!pause` | Pause the game | `!pause` |
| `!unpause` | Unpause the game | `!unpause` |
| `!lock` | Lock a team | `!lock <r/b>` |
| `!unlock` | Unlock a team | `!unlock <r/b>` |
| `!shuffle` | Shuffle teams by XP | `!shuffle` |
| `!swap` | Swap teams | `!swap` |

### Level Management

| Command | Description | Usage |
|---------|-------------|-------|
| `!setlevel` | Set player's admin level | `!setlevel <player> <level>` |
| `!listplayers` | List all players | `!listplayers` |
| `!levlist` | List admin levels | `!levlist` |
| `!levinfo` | Show level details | `!levinfo <level>` |
| `!levadd` | Add admin level | `!levadd <level> <name>` |
| `!levdelete` | Delete admin level | `!levdelete <level>` |

### Information Commands

| Command | Description | Usage |
|---------|-------------|-------|
| `!help` | Show command help | `!help [command]` |
| `!about` | Show mod information | `!about` |
| `!status` | Show server status | `!status` |
| `!time` | Show server time | `!time` |
| `!uptime` | Show server uptime | `!uptime` |
| `!finger` | Show player info | `!finger <player>` |
| `!seen` | When player was last seen | `!seen <name>` |

### Custom Commands

PARAZIT-Mod supports user-defined admin commands via a `commands.db` file. This allows server administrators to create custom commands without modifying the mod code.

**Setup:**
1. Create a `commands.db` file in your parazit folder (e.g., `etmain/parazit/commands.db`)
2. See `pkg/commands.db.sample` for format and examples

**File Format:**
```
**********

name    = beer
exec    = qsay [n] ^7gives everyone a cold ^3Beer!!!
desc    = Announce beer time
levels  = 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 999
```

**Variable Substitutions:**
| Variable | Description |
|----------|-------------|
| `[n]` | Name of the player executing the command (colored; surrounding template color restored when `g_shortcuts 1`) |
| `[d]` | Name of the first argument if it is a valid player; otherwise, when `g_shortcuts 1` and invoked by a player, the chat "last killer" shortcut (`nobody` if unknown). RCON has no player context and keeps legacy behavior. |
| `[1]` | First command argument (sanitized; `;`, quotes, backslashes and control characters cannot inject commands) |
| `[2]` | Second command argument |
| `[3]-[9]` | Additional command arguments |

When `g_shortcuts 1` (default), all player chat shortcuts are also available inside `exec` and use the invoking player's live context: `[a]` last ammo giver, `[d]` last killer (unless the legacy target-argument conflict above applies), `[h]` last health giver, `[k]` last victim, `[l]` location, `[n]` own colored nickname, `[p]` same-team player under cursor, `[r]` last reviver, `[s]` health, `[t]` ammo and `[w]` weapon. Expansion is single-pass (inserted values are not recursively expanded), bounded and preserves ET color codes while restoring the surrounding template color after player-name shortcuts. With `g_shortcuts 0`, only the legacy `[n]`/`[d]`/`[1]..[9]` placeholders expand and chat shortcuts stay literal. Existing `commands.db` files need no changes.

**Example Commands:**
```
# AFK command - puts yourself in spectator
**********
name    = afk
exec    = chat "^1[n] ^7is going AFK!";!putteam [n] s
desc    = Puts yourself in spectator with AFK message
levels  = 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 999

# Screenshot command - take screenshot of a player
**********
name    = ss
exec    = getss [1]
desc    = Takes screenshot from selected player
levels  = 8, 9, 10, 11, 999
```

---

## Building from Source

### Quick Start Options

**Option 1: Visual Studio 2022 (Windows)**

Install the C++ desktop workload, CMake and Python 3. The Windows server module
must use MSVC to match the Omni-Bot DLL's C++ ABI. The **Build and Release** and
**Build Multi-Platform** GitHub Actions workflows run these builds automatically;
Linux continues to use GNU Make.

```powershell
cmake -S . -B build/msvc-x86 -G "Visual Studio 17 2022" -A Win32
cmake --build build/msvc-x86 --config Release --parallel
ctest --test-dir build/msvc-x86 -C Release --output-on-failure

cmake -S . -B build/msvc-x64 -G "Visual Studio 17 2022" -A x64
cmake --build build/msvc-x64 --config Release --parallel
ctest --test-dir build/msvc-x64 -C Release --output-on-failure
```

The DLLs are under `build/msvc-<arch>/<game|cgame|ui>/Release/`.
Use `omnibot_et.dll` with x86 and `omnibot_et_x64.dll` with x64, and set
`omnibot_path` to the directory containing the matching Omni-Bot installation.

**Option 2: GNU Make (Linux/MinGW) - Build Single Platform**
```bash
# Linux 64-bit
PLATFORM=linux64 make release

# Linux 32-bit (requires gcc-multilib g++-multilib)
PLATFORM=linux make release

# Windows 32-bit (MinGW; not compatible with MSVC Omni-Bot DLLs)
PLATFORM=mingw make release

# Windows 64-bit (MinGW; not compatible with MSVC Omni-Bot DLLs)
PLATFORM=mingw64 make release
```

**Option 3: Android NDK (Linux) - Build Android Libraries**
```bash
# Android ARM64 (requires Android NDK)
PLATFORM=android-arm64 make release

# Android x86_64
PLATFORM=android-x86_64 make release

# Android x86 (32-bit)
PLATFORM=android-x86 make release
```
See [docs/BUILD_ANDROID.md](docs/BUILD_ANDROID.md) for detailed instructions.

**Option 4: Emscripten (Linux) - Build WebAssembly Modules**
```bash
# Activate the Emscripten SDK first (provides em++/emar):
#   git clone https://github.com/emscripten-core/emsdk
#   ./emsdk/emsdk install latest && ./emsdk/emsdk activate latest
#   source ./emsdk/emsdk_env.sh

# WebAssembly (wasm32) - builds cgame, ui and qagame as Emscripten SIDE_MODULEs
PLATFORM=wasm make release
```
The modules (`cgame.mp.wasm32.so`, `ui.mp.wasm32.so`, `qagame.mp.wasm32.so`) are
WebAssembly binaries linked as Emscripten `SIDE_MODULE`s and export the standard
`dllEntry`/`vmMain` entry points, so a `MAIN_MODULE` (Emscripten) build of the ET
engine can load them at runtime via `dlopen`, exactly like the native `.so`/`.dll`
modules. This mirrors the ET:Legacy in-browser (Emscripten/WASM) approach.

### Visual Studio 2022 Build System

Linux 32/64-bit modules can also be compiled directly on Windows without WSL:

```powershell
./build-tools/build-linux32-local.ps1
./build-tools/build-linux64-local.ps1
```

These use MSYS2 tools and Windows-hosted Clang with separate Linux sysroots.
See [VPN server platforms and runtime requirements](docs/VPN_BLOCKER.md)
for native Windows, Linux, macOS and Alpine/musl compatibility. The release
workflows build and check the Unix targets through `build-native-unix.yml`.

**New!** Complete cross-platform build system for Windows developers:

- **Visual Studio 2022** - Build Windows 32-bit and 64-bit natively using MSVC
- **WSL2 Integration** - Build Linux 32-bit and 64-bit from Windows
- **One-Click Release** - Creates complete release package matching GitHub workflow output

**Prerequisites:**
- Visual Studio 2022 with "Desktop development with C++" workload
- WSL2 with Ubuntu (optional, for Linux builds)

**Quick Build:**
```powershell
.\build-all.ps1
```

**Output:** `release/parazit-<version>.zip` with all platform binaries, pk3 file, and configs.

📖 **Full Documentation:** [docs/BUILD_VS2022.md](docs/BUILD_VS2022.md)

### GNU Make Build System

**Prerequisites:**
- GCC/G++ (Linux) or MinGW-w64 (Windows cross-compile)
- GNU Make 3.80+
- Python 3.x
- GNU M4

**Build Targets:**

| Target | Description |
|--------|-------------|
| `make` | Build default variant |
| `make release` | Build release variant |
| `make debug` | Build debug variant |
| `make clean` | Clean build output |
| `make pkg` | Build and package |

📖 **Full Documentation:** [BUILD.md](BUILD.md) | [notes/BuildSystem.txt](notes/BuildSystem.txt)

### GitHub Actions - Automated Builds

**Don't want to build locally?** Use GitHub Actions to build automatically on every pull request!

**Quick Build (3-5 minutes):**
- Automatically builds on every PR push
- Linux 64-bit binaries only
- Download artifacts from Actions tab
- Perfect for rapid testing

**Build Multi-Platform (15-30 minutes):**
- Builds all platforms (Linux, Windows, macOS, Android)
- Available via manual trigger or automatic on main/develop
- Complete release package

**How to use:**
1. Push to your PR branch
2. Go to [Actions tab](../../actions)
3. Download artifacts when build completes

**You never need to close the PR to get builds!**

📖 **Full Documentation:** [.github/USING_GITHUB_ACTIONS.md](.github/USING_GITHUB_ACTIONS.md)

---

## Platform Support

| Platform | Architecture | Build Command | Output |
|----------|--------------|---------------|--------|
| Linux | i386 (32-bit) | `PLATFORM=linux make` | `qagame.mp.i386.so` |
| Linux | x86_64 (64-bit) | `PLATFORM=linux64 make` | `qagame.mp.x86_64.so` |
| Windows | x86 (32-bit) | MSVC/CMake, `-A Win32` (see above) | `qagame_mp_x86.dll` |
| Windows | x64 (64-bit) | MSVC/CMake, `-A x64` (see above) | `qagame_mp_x64.dll` |
| Android | ARM64-v8a | `PLATFORM=android-arm64 make` | `libqagame.mp.android.arm64-v8a.so` |
| Android | x86_64 (64-bit) | `PLATFORM=android-x86_64 make` | `libqagame.mp.android.x86_64.so` |
| Android | x86 (32-bit) | `PLATFORM=android-x86 make` | `libqagame.mp.android.i386.so` |
| WebAssembly | wasm32 (Emscripten) | `PLATFORM=wasm make` | `qagame.mp.wasm32.so` |

All platforms include full Lua 5.4.7 integration.

📖 **Android Build Guide:** [docs/BUILD_ANDROID.md](docs/BUILD_ANDROID.md)

---

## License

Applicable PARAZIT/ETBub-derived source code is released under the **Apache 2.0 License** (see `LICENSE`), subject to notices preserved in the relevant files.

Previously CC BY 4.0-licensed original PARAZIT-Mod media remains under **CC BY 4.0**. [Asset rights and reuse policy](ASSET_LICENSE.txt) sets out the official identity notice and written-permission requirements for individually designated, rights-verified future PARAZIT Reserved Material. It does not revoke existing open licenses or prevent GitHub public-repository forks. Stock Panzerfaust uses resources from the lawful ET installation. The replacement media and other withdrawn arsenal assets are no longer shipped.

---

## Credits

- **Original Parazit** - Jaybird
- **Current Maintainer** - jay1110
- **Anti-Warp Code** - Zinx (June 2007)
- **Lua Integration** - Based on ET Legacy implementation

## Links

- [Documentation and server setup](docs/index.md)
- [Build the searchable documentation locally](docs/README.md)
- [Native Antirush setup and commands](docs/ANTIRUSH.md)
- [PARAZIT-Mod source and issues](https://github.com/gavrila/PARAZIT-Mod)
- [Wolfenstein: Enemy Territory](https://www.splashdamage.com/games/wolfenstein-enemy-territory/)


<details>
<summary>Archived 2.x development notes</summary>

## 2.5.2 game modes (development)

The 2.5.2 development branch retains Objective and Last Man Standing and
provides nine configurable random events. Random events are off by default. Its distributed server template enables all six server-authorized
projectile camera feeds and the private post-death camera; administrators can
disable feeds through `g_missileCams`, the kill camera through
`g_parazitKillCam`, and the Limbo objective camera through
`g_parazitObjectiveCam`. See the [game modes guide](docs/GAME_MODES.md) and the
[manual graphical test checklist](docs/MANUAL_GAMEPLAY_TESTS.md). These
features are not part of a stable release until their automated and manual
validation is complete.

PRZAC loaded-module reporting remains independently configurable. The Windows
process-memory fingerprint scanner is a separate opt-in (`przac_memoryScan`,
default `0`) and does not transmit memory contents. See the [PRZAC guide](docs/PRZAC.md).

## What's new in 2.4.4 (development)

Players can add headshot, streak, and multikill details to kill notifications and
enable optional scoreboard ranks and status indicators. See the [client setup
options](docs/SERVER_SETUP.md#client-hud-and-scoreboard).

## What's new in 2.4.3 (development)

Servers can persist authenticated player statistics in SQLite and keep team-switch
cooldowns across reconnects. See the [server setup guide](docs/SERVER_SETUP.md).

## What's new in 2.4.2 (development)

PRZAC status reports how many module reports the server received for the last scan.
Authorized administrators can review recent command permission decisions with `!adminaudit`.

## What's new in 2.4.1 (development)

Servers can set a target population for managed Omni-Bot players and enable automatic
human team balancing during warmup or limbo. See the [map rotation guide](docs/MAP_ROTATION_2.3.7.md).

## What's new in 2.4.0 (development)

Objective rotation can apply per-map limits to the number of human players.
Servers can also use those limits and the selected rotation pool to filter objective
map votes. See the [map rotation guide](docs/MAP_ROTATION_2.3.7.md).

## What's new in 2.3.8 (development)

Auto Shoutcaster and Auto Referee assign the existing in-game roles on connection without Lua.
The new client PK3 responds to the server's one-time challenge after PARAZIT GUID authentication.
Password logins and console role commands remain available.

1. In `server-private.cfg`, set `g_autoShoutcaster` or `g_autoReferee` to a space-separated list of `GUID:KEY` pairs. Use the player's 40-character PARAZIT GUID from `!userinfo` and a unique, randomly generated 32-character hexadecimal key. Each setting supports up to three pairs.
2. Share the key privately with the player. On the client, set `cg_parazitAutoRoleKey` to that key before connecting. If one player has both roles, use the same key in both lists.
3. Keep both settings empty to disable automatic grants. Configuration changes apply on the next connection. To remove an active grant, use the existing server console role-removal command or have the player disconnect.

### Upgrading an existing server

Stop the server before deploying the new build and keep its existing mod homepath.
The first startup creates `parazit.db` from an earlier default database and retains
both the original and a backup snapshot. Custom database filenames configured through
`g_userConfig` stay in use. Player GUIDs, including those in role allowlists, keep their values.

The server imports previous integrity rules, logs, and screenshots into `przac/`.
See the [PRZAC migration guide](docs/PRZAC.md).

## What's new in 2.3.7 (development)

V1 adds opt-in objective-mode population-aware fallback rotation. At match exit,
it counts human Axis and Allies players and selects the next valid map from the
small or large rotation pool. It preserves a valid vote winner and uses the
original next-map command when no eligible map exists.

See the [Advanced Map Rotation guide](docs/MAP_ROTATION_2.3.7.md).

## What's new in 2.3.6

- Objective-mode, opt-in map voting with administrator allowlist, exclusions, BSP validation and duplicate/current-map filtering.
- Recent-map history across map changes, minimum map age and oldest-map tie breaking.
- Human Axis/Allies ballots, replaceable votes, rate limiting, and original rotation fallback.
- Graphical intermission menu with map previews, mouse and 1–9 keyboard voting, countdown and live counts.
- V4: green winner highlight, vote percentages, voter total, frozen final counts, voting lock and configurable result display.
- V5: optional randomized candidate sampling across the full eligible allowlist, without duplicates.
- V6: optional disk-backed recent-map history (up to 13 distinct maps), restored after restart; incomplete writes are ignored.
- Generated configuration includes result time, random selection and persistent history; voting remains opt-in.
- Maintainer branding updated to `{PRZ}Gavrila`; upstream copyright and credits retained.

See the [Map Voting guide](docs/MAP_VOTING_2.3.6.md) and [changelog](CHANGELOG.md).


</details>
