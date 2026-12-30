# Server setup

See the [server CVAR reference](SERVER_CVARS.md) for descriptions, defaults and configuration ownership.

For mode selection, defaults, ranges and example configurations, see the
[native game modes guide](GAME_MODES.md). Use the
[manual graphical and gameplay checklist](MANUAL_GAMEPLAY_TESTS.md) for client
validation before approving a stable release.

## Install the release

Copy the PARAZIT-Mod PK3 and the server module matching your engine's operating system
and architecture into its `parazit` mod directory. Use the loose `server.cfg`,
`parazit.cfg`, `server-private.cfg` and `antirush/` files from the release ZIP.
The Antirush directory belongs on the server filesystem and is absent from the
PK3 so administrators can edit map rules directly.

The server's writable mod directory is `<fs_homepath>/<fs_game>`; with
`fs_game parazit`, this is `<fs_homepath>/parazit`. Install the configuration and
editable server data there. Keep the PK3/client files accessible through the
engine's normal mod search path. Preserve existing user/level databases,
custom Antirush rules and private settings when updating.

### 4.0.5 Funny Bot AI media packages and upgrade

The 4.0.5 Funny Bot AI (`g_parazitFunnyBots 63` in the public template) uses the
optional external media packages `z_prz_2027_sound.pk3` (public Funny command
sounds, including `sound/parazitsound/dada.wav`) and
`z_parazit_media.3.2.6.pk3` (original PARAZIT media, no audio). They are not
included in the official PARAZIT-Mod PK3. Copy both files unchanged into the
server `parazit` mod directory and into every client's `parazit` directory; do
not rename or merge them into the official PK3. Public command audio additionally
needs the server-only `<fs_homepath>/parazit/commands.db` in the existing
custom-command format. Without `commands.db` or `z_prz_2027_sound.pk3`, text,
names, conversations, gestures and Play Dead still work and sound actions are
blocked safely.

Back up `parazit.cfg`, `server-private.cfg`, `commands.db` and `parazit.db`
before upgrading. Replace the platform modules and official PK3, preserve
existing SQLite data, update `parazit.cfg` with the 4.0.5 Funny Bot section from
the generated template (the generated files are refreshed with `python3
build-tools/generate_server_configs.py`, `generate_client_reference.py` and
`generate_cvar_history.py`). Verify the live status with `parazit_funnybot_status`
in the server console/RCON: it reports `FunnyBot version=4.0.5`, 2400 messages
(`obscene=2000`), 400 conversations, 4 languages and 119 names. Full behavior, event coverage, limitations, the 16
personalities and eight configuration examples are in [FUNNY_BOT.md](FUNNY_BOT.md).
Keep `g_parazitFunnyBotDebug 2` only on staging.

Start the dedicated engine with the mod and server configuration, for example:

```text
etlded64 +set fs_game parazit +exec server.cfg
```

Use your engine's actual executable name and set `fs_homepath` explicitly if
you keep the writable data outside its default directory. The chosen map must
be installed in the engine's search path.

## Configuration order

| File | Purpose |
| --- | --- |
| `server.cfg` | Host, network, MOTD and map-rotation setup. Executes the next two files before starting the map. |
| `parazit.cfg` | Gameplay, administration, logging and other mod cvars. This is the file to edit for mod behavior. |
| `server-private.cfg` | Passwords and VPN provider keys. Loaded last so public defaults cannot overwrite private values. |

The credential fields in the supplied private template are empty:
`rconpassword`, `g_password`, `refereePassword`, `sv_privatePassword`,
`g_shoutcastpassword`, `g_vpnBlockerApiKey1`, `g_vpnBlockerApiKey2`,
`g_autoShoutcaster`, and `g_autoReferee`.
Fill only the credentials needed by your server. Preserve this local file
when installing updates and keep it out of Git and client PK3s.

The [registered server cvars](_generated/registered-cvars.md) show the defaults
compiled into the current source. The release templates also apply documented
starter settings, such as enabling the admin system. Personal client settings
(`cg_`, renderer settings and key bindings) belong to the client configuration.
Latched cvars take effect after the required map/server restart.

## Administration and logs

`set g_admin "1"` enables the admin system. `!help` lists commands available to
the authenticated user; `!help COMMAND` shows syntax and its privilege name.
The server console/RCON is trusted. Player permissions use confirmed internal
PARAZIT-Mod GUIDs.

Use the dedicated guides for [Antirush](ANTIRUSH.md), the
[VPN blocker and persistent lists](VPN_BLOCKER.md) and [PRZAC](PRZAC.md).
These commands are part of the normal admin system, with individual `C/...`
privileges and admin logging.

Use `!mute PLAYER -duration 30s REASON` for a single temporary mute, or
`!mute PLAYER REASON` to use the server's `g_muteTime` setting. The explicit
duration accepts a positive whole number with a unit of `s`, `m`, `h`, or
`d`, up to 365 days. Mutes and temporary bans remain in SQLite across a restart
and expire while a player is offline.

The relative log defaults resolve inside the writable mod directory:

- `g_adminLog "admin.log"` writes `<fs_homepath>/<fs_game>/admin.log`.
- `przac_logFile "przac/przac.log"` writes the PRZAC log in its `przac` subdirectory.
- While the admin log is open, `!adminaudit [1-20]` shows recent permission decisions
  for authorized readers. The summary contains the timestamp, command, actor slot
  or console, and permission result.

Existing explicit absolute log paths remain supported. Legacy paths beginning
with the current mod folder, such as `parazit/admin.log`, are normalized to avoid
an extra nested mod directory.

Connection announcements mask addresses. Loopback and private IPv4 addresses
appear as local connections. For public IPv4 country names and country flags,
provide a compatible legacy-format `GeoIP.dat` in the server's mod search path
and enable `g_countryflags`. When no country can be resolved, the connection
message omits the location.

## Lifetime statistics and reconnects

| Setting | Default | Values |
| --- | --- | --- |
| `g_parazitPersistentStats` | `0` | `0` disables collection and `1` saves authenticated human totals and enables Player Profile progression during live play. |
| `g_parazitRankStep` | `100` | Eligible kills per rank, from 1 to 100000. |
| `g_parazitDailyGoal` | `10` | Eligible kills for the daily challenge, from 1 to 1000. |
| `g_parazitWeeklyGoal` | `40` | Eligible kills for the weekly challenge, from 1 to 10000. |
| `g_parazitReconnectWindow` | `0` | `0` disables protection. Set `1`–`300` seconds to preserve the team-switch cooldown during an authenticated reconnect on the current map. |

Player Profile opens from the main menu or with `parazitprofile`. A server with lifetime statistics enabled records rank points and challenge progress for kills against authenticated humans on the opposing team during live play. An opponent can contribute up to three points per UTC day with at least 60 seconds between credited kills against that opponent. Daily progress resets at UTC midnight and weekly progress resets on Monday at UTC midnight. Rank points are independent of round XP. Title and avatar changes apply only to the authenticated player making the request.

The profile includes separate rank, challenge, achievement, and medal pages. Lifetime medals unlock at 1, 25, 100, 500, and 1,000 credited progression kills. They are calculated from the authenticated player's persistent progression counter, so duplicate rewards cannot be collected and reconnecting does not reset progress. Bots, unauthenticated players, teammates, warmup kills, and kills blocked by the per-opponent cooldown do not count toward rank or medal progression.

The **Leaders** page shows the top ten authenticated players by lifetime kills,
matching the `!stats --top` ranking. Only the authenticated player can access
their private profile.

`!stats [PLAYER]` shows current round statistics and saved totals when collection
is enabled. `!stats --top` ranks up to ten players by kills, breaking ties by
fewer deaths. The server console can reset an online authenticated player's
totals with `!stats --reset PLAYER`. Engineer objectives follow the existing
round counters. When XP Save is disabled, an eligible live reconnect can also
restore the player's XP from the same round. The cache is consumed on restore
and does not carry round XP across a restart. When XP Save is enabled, its
normal policy continues to control XP restoration.

The database creates its statistics table on startup. A server restart retains
saved totals. Recent samples are written periodically and when a round or
server session ends.

## Kickable projectiles

| Cvar | Default | Valid values | Effect |
| --- | --- | --- | --- |
| `g_canisterKick` | `0` | `0` or `1` | Enables kicking eligible grenades, loose unarmed dynamite, smoke and gas canisters, and bombs with the existing activate action. Armed dynamite stays fixed. |
| `g_canisterKickDistance` | `250` | `50`–`1000` | Sets the horizontal kick speed; values outside the range are clamped. |
| `g_canisterKickOwner` | `0` | `0` or `1` | When enabled, attributes the kicked projectile to the kicker. Dynamite's armed/unarmed marker is preserved. |

Kicking is disabled by default. A projectile must have slowed to a safe speed;
the feature does not let players kick fast airborne explosives or armed
dynamite. An unarmed charge keeps its original team-state marker when ownership
is transferred.

## Client HUD and scoreboard

These settings are archived locally by the client. Each accepts `0` for off or
`1` for on. `cg_parazitKillCam` defaults to `1`; the
other settings in this table default to `0`.

| Setting | Effect |
| --- | --- |
| `cg_parazitKillDetails` | Adds lethal headshots, streaks of at least three, and qualifying multikills to the existing kill message. Enable `cg_drawKillNotifications` to see the text. |
| `cg_parazitKillCam` | Draws the optional post-death camera when the server also enables `g_parazitKillCam`. Defaults to `1`; set to `0` to disable it locally. |
| `cg_parazitMissileCamTypes` | Client feed preference bitmask (`0`–`63`, default `47`): Panzer `1`, mortar `2`, rifle grenade `4`, hand grenade `8`, artillery `32`. Bit `16` is ignored. Server authorization still applies. |
| `cg_parazitHeadshotSound` | Plays the packaged headshot sound for a lethal headshot. |
| `cg_parazitScoreboardRank` | Shows team rank in the scoreboard's current XP or kills order. |
| `cg_parazitScoreboardRoles` | Shows `R` for referees and `SC` for shoutcasters. |
| `cg_parazitScoreboardIntegrity` | Shows `AC` for a received PRZAC heartbeat when the server authorizes the viewer. |

The server sends the heartbeat indicator only to authenticated players with
the PRZAC status command permission. The indicator describes a received
heartbeat. Existing country flags, latency, and match statistics remain
available. Old servers continue to display the original kill notification
fields, and the server's existing `g_killingSpree` setting governs multikills.

## PARAZIT combat rewards

Combat reward features are optional and disabled by default. Rewards apply only
to live human-versus-human kills; bots, team kills, suicides and warmup do not
qualify.

| Cvar | Default | Valid values | Effect |
| --- | --- | --- | --- |
| `g_parazitBounty` | `0` | `0` or `1` | Announce and reward the end of the current highest human kill streak. |
| `g_parazitBountyMinStreak` | `5` | `1`–`100` kills | Minimum streak required to become the bounty target. |
| `g_parazitBountyXP` | `5` | `0`–`100` skill points | Battle Sense points awarded for claiming a bounty. |
| `g_parazitNemesis` | `0` | `0` or `1` | Announce a nemesis when one human reaches the configured opponent kill count on the current map. |
| `g_parazitNemesisKills` | `3` | `2`–`100` kills | Opponent kill count that triggers the nemesis announcement. |
| `g_parazitNemesisXP` | `2` | `0`–`100` skill points | Battle Sense points awarded when the threshold is reached. |
| `g_parazitMVP` | `0` | `0` or `1` | Announce the highest-scoring human at live match end. |
| `g_parazitFirstBlood` | `0` | `0` or `1` | Enable the first-blood announcement independently of the legacy kill-spree setting. |
| `g_parazitKillCam` | `1` | `0` or `1` | Enable a 2.5-second private post-death camera, using only the attacker's entity if it remains in the victim's normal client snapshot. |
| `g_parazitObjectiveCam` | `1` | `0` or `1` | Allow the native Limbo objective camera for eligible dead players and spectators. |
| `g_missileCams` | `47` | `0`–`63` bitmask | Server allow-list: `1` Panzer, `2` mortar, `4` rifle grenade, `8` hand grenade, `32` artillery. Bit `16` is ignored. Add values to allow several feeds. |

Clients can disable the kill camera with the archived `cg_parazitKillCam 0`
setting and the Limbo objective camera with `cg_parazitObjectiveCam 0`.
The camera is not a recorded replay: it cannot request extra entities or
spectator-only state, and it stops for spectators, followed players, respawn,
or when the attacker is no longer present in the ordinary snapshot.
Clients can configure this view and the missile camera from **PARAZIT Options
→ Cameras**. The kill-camera setting is saved locally and also requires the
server cvar above. Missile feed selection is saved as
`cg_parazitMissileCamTypes` (`47` by default; bit values match the server list)
and cannot enable a feed the server has not authorized. All six projectile feeds
and the private kill camera are enabled in the distributed configuration; set
`g_missileCams 0`, `g_parazitKillCam 0`, or `g_parazitObjectiveCam 0` to disable
each category independently. The objective camera is the existing Enemy
Territory Limbo camera and is not part of the `g_missileCams` bitmask.

Nemesis counters and bounty state reset when a player disconnects or the map
changes. MVP selection uses match points and excludes bots and spectators.

## Server backup and recovery

| Setting | Default | Values |
| --- | --- | --- |
| `g_parazitBackupInterval` | `0` | `0` disables the scheduler. Use `5`–`1440` minutes for periodic snapshots. |
| `g_parazitBackupRetention` | `7` | Keep `1`–`100` completed snapshots per mod directory. |

Use `parazit_backup` from the dedicated console or RCON for an immediate snapshot.
Use an absolute `fs_homepath` and keep its `.parazit-backups` directory outside
any HTTP download directory. The server requires restrictive filesystem
permissions and skips backup if these cannot be enforced. WebAssembly does not
provide an operating-system-backed private backup directory.

Each completed directory contains `players.sqlite`, available configuration and
administration files, and a `COMPLETE` marker. The database is a consistent
SQLite snapshot. The server verifies it before publishing the directory. Copy
completed backups to protected storage as needed.

To restore, stop every server using the target homepath. Keep a separate copy of
its current database and configuration. Choose a completed snapshot and run
`sqlite3 players.sqlite "PRAGMA quick_check;"` from that directory. The result
must be `ok`. Read the original database filename on the second line of
`COMPLETE`. Copy the verified snapshot to a temporary file in the writable mod
directory, then replace the database with that file. Move any existing SQLite
`-wal` and `-shm` files to the same rollback directory as the previous database
before restarting. Restore only the configuration files you intend to revert,
and keep private files restricted to server operators. After restart, check
authentication, privileges, and statistics before reopening the server.

## Optional combat equipment

The following optional settings are disabled by default.

| Server setting | Player command | Behavior |
| --- | --- | --- |
| `g_parazitAmmoDrop 1` | `/dropmagazine` | A player can drop one full spare magazine from reserve. A teammate needs a compatible weapon and enough reserve space to collect it. |
| `g_parazitGrenadeThrowback 1` with `g_canisterKick 1` | `/throwback` | Aimed interaction redirects a slow, nearby live hand grenade. The original owner and fuse remain in effect. |


## Player commands

Stock Panzerfaust gameplay and its missile camera remain available. The optional custom arsenal was retired; see [weapon roster](WWII_ARSENAL.md).

The following commands take no arguments.

| Command | Availability |
| --- | --- |
| `/dropweapon` | Requires `g_allowDropWeapon 1` and an active player on either team. Drops the primary weapon when the player is alive, mobile, and off mounted equipment. |
| `/shareclip` | Requires `g_allowShareClip 1`, a magazine-fed weapon with reserve ammo, and a compatible teammate in aim within 192 game units. |
| `/parazitprofile` | Opens Player Profile on clients that load the native PARAZIT-Mod UI. |
| `/records` | Requests current map records from the server. |

## 3.4.0 administration and security backend

The 3.4.0 backend implements read-only `securitypanel` and `adminpanel` commands with client response handlers, while the UI uses the original 3.2.6 Stable menus. `adminpanel` rejects unauthenticated or non-admin callers; its summary contains connected human/team counts, map, next map, database open state, account count, backup interval/retention and admin level. It never sends RCON passwords, private configuration or raw log contents. Existing server commands (`mute`, `unmute`, `kick`, `putteam`, `slap`) retain their role checks and audit logging. Use `adminaudit`, `listplayers`, `przac_status` and `status` from an authorized account for console detail.

PRZAC log retention is configured with `set przac_logRetentionDays "30"` (0 disables pruning). The default server profile already ships the new 3.4.0 settings generated from source; merge them into an existing configuration instead of overwriting private settings.


## 4.1.0 AI upgrade and runtime setup

4.1.0 is additive over 4.0.5/4.0.4: back up the server directory and SQLite
database, replace the server modules and client PK3 together, merge the new
`g_parazitAI*` settings from `parazit.cfg`, and preserve `commands.db`,
`server-private.cfg` and external media packages (`z_prz_2027_sound.pk3`,
`z_parazit_media.3.2.6.pk3`, unchanged and separate). The public template
enables Funny Bot and the verified assistant; compiled defaults stay off.

Install the optional local runtime on a test CPU-only host with
`./build-tools/ai/runtime.sh build|download|start` (Debian) or
`.\build-tools\ai\runtime.ps1 build|download|start` (Windows), verify the model
SHA-256, then set `g_parazitAIAssistant 2` in `parazit.cfg` if constrained
class selection is wanted (`1` needs no model). Optional Ollama fallback uses
`g_parazitAIOllama 1` and an installed model in `g_parazitAIOllamaModel` on
loopback `127.0.0.1:11434`. Keep both listeners loopback-only. Full guides:
`docs/AI_RUNTIME.md`, `docs/AI_ASSISTANT.md`, `docs/AI_OLLAMA.md`,
`docs/HUMAN_AI.md`; validation and troubleshooting are in
`docs/development/4.1.0-windows-validation.md` and `docs/development/4.1.0-status.md`.

Troubleshooting: if `parazit_aiAssistant` is `0`, check `g_parazitAIAssistant`
and restart the map (latched); if help state stays `1` in mode `2`, check the
llama.cpp health endpoint `http://127.0.0.1:8089/health`, model hash and
`g_parazitAIOllama`/model name; verify no custom command collision and inspect
`parazit_funnybot_status`, `parazit_ai_status` and server console
`[PARAZIT-AI]` / `[PARAZIT-FUNNY] AIHUMAN` lines. Never expose the API ports.


### 4.2.0 AI player memory and welcome

The 4.2.0 development branch adds an additive SQLite table
`ai_player_memory` keyed by verified server GUID; no raw IP address is stored.
Existing `parazit.db` files upgrade in place without deleting old tables.
Configure retention with `g_parazitAIPlayerMemoryDays` (default 30) and recent
event depth with `g_parazitAIPlayerMemoryEvents` (default 16). Players can
inspect or delete their own row with `parazit_aimemory status` and
`parazit_aimemory clear`. Welcome templates are generated locally without
waiting for the LLM; see `docs/FUNNY_BOT.md` and `docs/SERVER_CVARS.md`.

### 4.2.0 Dual Weapons

Dual Weapons is disabled by default (`g_parazitDualWeapons 0`). When enabled,
each eligible loadout is a logical variant of an existing ET base weapon
(`WP_MP40`, `WP_THOMPSON`, `WP_STEN`, `WP_KAR98`, `WP_CARBINE`); the wire
weapon ABI, `MAX_WEAPONS`, weapon banks and ordinary weapons are unchanged.
Variants are chosen from their own cards in the native Limbo weapon list
(next to the normal weapon, knife, pistols and baseball bat), retained through
OK/respawn/reconnect, and validated by the server against team rules, normal
class lists, existing weapon caps and `g_parazitDualWeaponTypes` (bitmask:
1 MP40, 2 Thompson, 4 Sten, 8 Kar98 rifle grenade, 16 Carbine rifle grenade;
default 31). `g_parazitDualAllClasses 1` lets any living team class pick an
otherwise eligible dual variant while still enforcing team, cap and server
authority rules.

`g_parazitDualFireMode` selects `0` alternate hands (default), `1`
simultaneous both hands, or `2` independent hands. In mode 2 primary attack
fires the right hand and the existing alternate-attack key (`+attack2`)
fires the left hand only while a dual weapon is active; other weapons,
rifles, grenades, binoculars, scoped weapons and the baseball bat keep their
stock alternate attack. All modes use the stock reload key for the shared
reload. Grenade variants fire semi-automatically per press through the
stock launcher limits and consume the same engineer charge rules.

Client presentation is controlled by `cg_parazitDualHands` (default 1,
minimized stock hand models when available; 0 draws the two stock weapon
models only) and `cg_parazitDualAmmoHUD` (default 1, bottom-right
`left|right/reserve` readout with variant and reload label). The server sends
the four policy values to clients through the existing PARAZITINFO2
mechanism and the selected/active variant through `CS_PLAYERS`; no additional
player binds are required. The feature was compile-verified and unit-tested
with the standalone shared rules test in this change; live client visual
validation on an ET server remains a separate gate.
