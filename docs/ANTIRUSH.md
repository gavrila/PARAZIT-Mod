# PARAZIT-Mod native Antirush

The AutoAdmin 4.4.5 rules from the supplied `antirush_v2.tgz` are implemented in C++ in PARAZIT-Mod 2.3.5. Lua is not required. The package includes all 30 original map configurations (36 objective points).

## Enable

Install the updated server module and PARAZIT-Mod PK3, then put this in the server configuration:

```cfg
set g_antirush "2"
```

Modes: `0` disables protection; `1` keeps the existing name-based rules in `antirush_objectives.cfg` and the duration from `g_antirushTime`; `2` uses the native AutoAdmin rules below. Do not load the original Antirush Lua module alongside mode 2.

Copy the loose `antirush/` folder from the release ZIP to `<fs_homepath>/<fs_game>/antirush/`. It contains `antirush.cfg` and 30 editable map presets; these server files are deliberately absent from the PK3. Preserve your existing edited rules, GUID permissions and mode cache when updating. Restart the map to reload manually edited files. Maps without configured points have no restrictions.

## Rules and settings

| Setting | Default | Meaning |
| --- | --- | --- |
| `PROTECT_PERCENT` | `1 / 3` | Fraction of map timelimit protected; accepts fractions or decimals from 0 to 1. |
| `ADMIN_LEVEL` | `999` | Legacy exact level grant; explicit admin ACL denials take priority. |
| `USER_LEVEL` | `-1` | Legacy editor level; -1 disables, 0 permits authenticated level-0 users unless explicitly denied. |
| `ANTIRUSH_SCAN_RANGE` | `500` | Objective scan range and initial saved protection radius. |
| `TRICKPLANT_SCAN_RANGE` | `200` | Dynamite scan range and initial trickplant radius. |
| `COVERT_DRAIN_RANGE_MULTIPLIER` | `2` | Multiplier when importing legacy `true` charge-drain rows. |
| `ANTIRUSH_COUNTDOWN_INTERVAL_SECONDS` | `60` | Countdown interval; 0 disables announcements. |
| `START_MESSAGE_DELAY_SECONDS` | `5` | Initial announcement delay. |
| `MESSAGES_ENABLED` | `true` | Public announcements; admin replies remain visible. |
| `ANTIRUSH_LOG_FILE` | `antirush/antirush.log` | Admin edit log; an empty string disables it. |

Human players are killed when taking protected objectives or arming dynamite inside a protected sphere. The pickup is rejected before scoring or map script events. Rejected dynamite is removed before objective events and XP. Bots can pick up objectives but cannot move with them until protection expires. This restriction is separate from `!freeze`; death, team changes, objective loss, disconnects and map changes clear it.

Engineer and Covert Ops charge can be drained at independently configured distances, only for the attacking team. Pauses do not consume protection time. Warmup and intermission are excluded. A zero timelimit or protection fraction disables timed protection. Trickplant spheres remove newly armed dynamite throughout the active match without killing the planter, unless a timed antirush sphere also applies. `!antirush off` disables both kinds of protection and charge drain.

Announcements use `MSG_<name>_CHANNEL` and `MSG_<name>_TEXT`. Names: `START`, `END`, `COUNTDOWN`, `RUSH`, `BOT`, `TRICKPLANT`, `TRICKPLANT_UNKNOWN`, `OBJECTIVE_SAVED`. Channels: `chat`, `cpm`, `cp`, `print`, `off`. Supported placeholders are documented beside each entry in the configuration.

## Commands and permissions

`!aa` and `!antirush` are built-in PARAZIT-Mod admin commands, listed by `!help` and recorded in the admin log. Enable the admin system with `set g_admin "1"`. `/aa` remains a client-console alias and uses the same access checks and logging. All player permissions require completed internal PARAZIT-Mod authentication; userinfo GUIDs and bots do not grant access.

Grant `C/aa` for editing and `C/antirush` for status, on/off and GUID management:

```text
!levedit LEVEL -acl +C/aa -acl +C/antirush
!help aa
!help antirush
```

Existing exact `ADMIN_LEVEL`, `USER_LEVEL` and `guids.cfg` grants remain compatible. Explicit level/user denials (`-C/aa`, `-C/antirush`, `-@ALL`, `-@COMMANDS`) take priority. GUID grants only permit editing. Adding/removing GUIDs requires both editor and management access. `!aa ...` works with all editor subcommands below.

| Command | Action |
| --- | --- |
| `/aa help`, `/aa info` | Help, timing and configured maps. |
| `/aa antirush` | List nearby objectives with engine entity IDs. |
| `/aa antirush <entity ID>` | Save an objective protection sphere. |
| `/aa trickplant [entity ID]` | List nearby dynamite or save a trickplant sphere. |
| `/aa list`, `/aa distance` | Saved point IDs, radii and distances. |
| `/aa edit <point ID> <radius or name>` | Change protection radius or objective name; quote multiword names. |
| `/aa edit <point ID> c <radius>` | Covert Ops charge drain distance; 0 disables. |
| `/aa edit <point ID> e <radius>` | Engineer charge drain distance; 0 disables. |
| `/aa remove <point ID>` | Remove a saved point. |
| `/aa addguid <player slot>` | Authorize a connected authenticated human; editor and management access. |
| `/aa removeguid [list ID]` | List GUID permissions or remove an entry from your last list; editor and management access. |
| `!antirush [status]` | Show selected mode, map and remaining active protection time. |
| `!antirush on`, `!antirush off` | Save native protection on/off and select `g_antirush 2`; management access. |

The server console/RCON accepts `!aa ...`, `!antirush status|on|off` and the plain `aa`/`antirush` aliases. Console scans list all matching entities because the console has no player position. `;aa` and `;antirush` are chat aliases using the normal admin dispatch. On/off saves the switch in `settings.cache`; also set `g_antirush 2` in the server configuration so a future server launch does not override the selected feature mode.

Nitmod GUIDs cannot be converted to PARAZIT-Mod identities. The original authorization file, logs and saved mode are intentionally not imported. Reauthorize connected users with `aa addguid <slot>`.

## Map and runtime files

`antirush/maps/<map>.cfg`:

```ini
[antirush]
"Protected objective" 100 200 300 500 750 0
[trickplant]
100 200 300 200
```

Antirush rows contain name, x/y/z, protection radius, Covert Ops radius and Engineer radius. Four-number rows have no charge drain. A legacy fifth value `true` enables both class radii using the configured multiplier; `false` disables them. Trickplant rows contain x/y/z and radius. Editor IDs list antirush entries first, then trickplant entries.

Edits are saved under `<fs_homepath>/<fs_game>/antirush/`. GUID permissions are stored in `guids.cfg`, and the on/off switch in `settings.cache`. Writes replace files atomically and preserve the previous local file as `.bak`. A failed write leaves active settings unchanged. Invalid/unreadable map, GUID or mode files disable editing of that file until repaired and reloaded, preventing a partial load from overwriting existing data. Objective enforcement does not depend on game logging or SQLite.
