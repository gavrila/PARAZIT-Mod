# Server management and companion services (3.7.0)

PARAZIT-Mod 3.7.0 adds native server-side event/audit export, Discord webhook delivery, and Python 3 companion services for Live Web Admin and crash recovery. All services use only the Python standard library and bind to localhost by default. No production deployment, external Discord call or GitHub publication is performed automatically.

## Native server features

| Setting / command | Purpose |
| --- | --- |
| `g_parazitEventLog` | Append structured JSONL events (join/leave/kill/match/chat/audit) to `parazit-events.jsonl` beside the mod database. Off by default. |
| `g_parazitAuditLog` | Append structured audit records to `parazit-audit.jsonl` and the SQLite `admin_audit_log` table. Off by default. |
| `g_parazitPerfStats` | Append periodic process/server samples to `parazit-perf.jsonl` every 60 seconds. |
| `g_parazitDiscordEvents` | Event bitmask for direct native Discord delivery: 1 kill, 2 join, 4 leave, 8 match start, 16 match end, 32 chat, 64 audit. 0 disables all Discord traffic. |
| `g_parazitDiscordWebhook` | Private webhook URL. Stored only in `server-private.cfg`; blank in the public template. HTTPS Discord webhook URLs or explicit loopback mock URLs are accepted. |
| `g_parazitDiscordMaxRetries` | Retry count for HTTP 429, 5xx and transport failures (0-10). |
| `g_parazitDiscordRateLimitMs` | Minimum interval between requests (250-60000 ms). |
| `g_parazitDiscordPrefix` | Optional notification text prefix (max 80 characters); useful for test labels such as `[PARAZIT 4.0.0 TEST]`. |
| `g_parazitDiscordThreadName` | Optional forum-channel thread name (max 100 characters). When non-empty, native payloads include `thread_name` (required for forum-channel webhooks); text-channel webhooks leave it empty. |
| `parazit_perf` (console/RCON) | Prints map, uptime, frame rate, clients/humans/bots, entities, RSS, CPU, frame/gap maxima, and over-budget counts. Used by Live Web Admin. |
| `parazit_profiler` (console/RCON) | Per-stage game VM and Omni-Bot timings: count, average, maximum and recent maximum in ms. |
| `parazit_netdiag` (console/RCON) | With `g_parazitPerfStats 1`, per-human-slot callback gap and sampled ping variation. Does not measure wire loss or true network jitter. |
| `parazit_campaigncheck [campaign_shortname]` (console/RCON, 4.2.1) | Lists playable/missing BSP slots in loaded multiplayer campaigns. Reports whether the current campaign has a nextcampaign command; makes no changes. |
| `parazit_configcheck` (console/RCON) | Validates new gameplay/competitive/service CVAR ranges, `sv_maxclients` up to 64, and Discord URL. |
| `parazit_funnybot_status` (console/RCON, 4.0.5) | Prints Funny Bot version/flags, clamped tuning, message/audio/name counts, client distribution, event/action/skip counters, round state and per-bot personality/cooldowns. |
| `parazit_web_kick <slot> [reason]` | Validated slot kick using the existing drop-client path with an audit record. |
| `parazit_web_mute <slot> <minutes> [reason]` / `parazit_web_unmute <slot>` | Uses existing mute metadata/session helpers; never affects invalid slots. |
| `parazit_web_team <slot> <axis|allies|spectator>` | Moves a validated connected slot using the existing team change path. |
| `parazit_web_say <message>` | Broadcasts a sanitized administrator chat line and records an audit entry. |

Native Discord delivery uses a bounded asynchronous worker queue (`parazit_discord.cpp`), exponential backoff, `Retry-After` support, strict URL validation (no arbitrary hosts, no redirects), mention suppression (`allowed_mentions.parse = []`), and a 1800-byte content cap. Credentials and URLs are never written to logs. Windows uses WinHTTP; Linux and macOS builds use libcurl via the existing `VPNHTTP.l` link definition, and the Python companion remains the fallback for platforms/runtimes where native transport is unavailable or not tested. Native server-side real delivery was validated on Windows for all seven event types; see `DISCORD_LIVE_VALIDATION.md`.

When both native delivery and the Python companion are enabled, each event written to `parazit-events.jsonl` after native queue acceptance carries `"nativeDiscord":true`. `EventTailer` skips those lines by default so the two transports do not double-post; set `PARAZIT_DISCORD_ALLOW_NATIVE_DUPLICATES=1` only for deliberate duplication tests. Events rejected by a full native queue are not marked and can still be delivered by the companion. A forum-channel webhook requires `g_parazitDiscordThreadName` (or Python `PARAZIT_DISCORD_THREAD_NAME`) because Discord rejects forum webhooks without `thread_name`/`thread_id` (`220001`).

## Omni-Bot and Funny Bot AI operations (4.0.5)

Use one bot population/team-balance manager at a time. For the optional Funny Bot AI, install a compatible Omni-Bot 0.93 population (for validation: exactly 12 bots, 6 Axis / 6 Allies, with the server's normal Objective config), copy the separate unchanged media packages (`z_prz_2027_sound.pk3`, `z_parazit_media.3.2.6.pk3`) beside the mod on server and clients, place `commands.db` server-side and enable `g_parazitFunnyBots 63`. Keep `omnibot_enable 1` and point `omnibot_path` at the matching architecture library; never replace the PARAZIT qagame module with an Omni-Bot-bundled qagame. `parazit_funnybot_status` and `g_parazitFunnyBotDebug 1|2` are the supported diagnostics. The QA script `python3 tests/parazit_funny_docs_test.py` guards the 4.0.5 guide, examples and media dependency docs; full configuration and limitations are in [FUNNY_BOT.md](FUNNY_BOT.md).

## Companion services (`services/parazit_services`)

Run from the `services` directory or add it to `PYTHONPATH`:

```text
python -m parazit_services.webadmin --help
python -m parazit_services.discord --help
python -m parazit_services.watchdog --help
```

### Live Web Admin

The server is bound to `127.0.0.1:8080` by default and uses RCON for live changes and a read-only SQLite connection for dashboards/profile views.

Environment configuration (do not commit real values):

- `PARAZIT_DB_PATH` (default `parazit.db` in `PARAZIT_MOD_DIR`)
- `PARAZIT_CFG_PATH` (default `parazit.cfg`; private keys are always filtered from responses)
- `PARAZIT_BACKUP_DIR`, `PARAZIT_BACKUP_RETENTION`
- `PARAZIT_RCON_HOST`, `PARAZIT_RCON_PORT`, `PARAZIT_RCON_PASSWORD`
- `PARAZIT_WEBADMIN_HOST`, `PARAZIT_WEBADMIN_PORT`
- `PARAZIT_WEBADMIN_USERS`: JSON map of username to `{ "role": "...", "password": "..." }` or `{ "role": "...", "hash": "...", "salt": "...", "iterations": N }`. Plaintext values supplied at startup are immediately converted to PBKDF2-SHA256 hashes and discarded.
- `PARAZIT_WEBADMIN_AUDIT` (structured JSONL audit path)

Roles: `viewer` (read dashboards/profiles/history/leaderboards), `moderator` (kick/mute/unmute/team/say + audit view), `admin` (ban/unban/map/restart/config/backup), `owner` (database restore). Every state-changing POST requires the session CSRF token. Sessions use HttpOnly/SameSite=Strict cookies; login attempts, API reads and actions are rate limited. Responses include `nosniff`, `X-Frame-Options: DENY`, CSP and no-referrer headers. SQLite queries are parameterized; HTML rendering escapes all dynamic text. Backups use SQLite's online backup API with `PRAGMA quick_check` verification and retention; restore validates the backup name (no path traversal), verifies integrity, creates a pre-restore safety backup and atomically replaces the database.

The dashboard and `/app.js` show live overview, bot count from `parazit_perf`, players, profiles, history, bans, audit, leaderboards, configuration and charts. Configuration writes are limited to an explicit safe-name allowlist and are validated before RCON. Private values (`rconpassword`, webhook URLs, API keys, passwords) are never returned or accepted for editing.

### Discord companion

`discord.py` reads `PARAZIT_DISCORD_WEBHOOK`, optional `PARAZIT_DISCORD_CHANNELS` (JSON mapping event kind to webhook URL), `PARAZIT_DISCORD_EVENTS` bitmask, `PARAZIT_DISCORD_MAX_RETRIES`, `PARAZIT_DISCORD_RATE_LIMIT_MS` and optional `PARAZIT_DISCORD_THREAD_NAME`, and tails `parazit-events.jsonl` (or `--events PATH`). It applies the same URL validation, mention suppression, channel routing, rate limiting, `429 Retry-After` and exponential backoff rules as the native queue, and skips lines already marked `"nativeDiscord":true` unless `PARAZIT_DISCORD_ALLOW_NATIVE_DUPLICATES=1`. Automated tests use only a local loopback HTTP mock endpoint; the separately authorized live native test is recorded in `DISCORD_LIVE_VALIDATION.md`.

### Watchdog and crash recovery

`watchdog.py` supervises a configured server command, rotates structured JSONL logs, performs optional RCON `status` health checks, restarts crashed or unhealthy processes with exponential backoff, enforces max restarts per rolling window, and records structured events. `rotate_backups` prunes old `backup-*` files. The existing Linux systemd unit and crash recovery documentation remain available.

## Configuration validation and PRZAC

`parazit_configcheck` and `config_validation.py` share the same documented CVAR ranges. Validation rejects out-of-range values (including `sv_maxclients > 64`), invalid Discord URLs, duplicate active settings and non-blank private template values. Existing PRZAC scanning, configurable rules, retention and reporting remain enabled; the new audit/event logs complement them for false-positive review. PRZAC screenshot/evidence retention and malicious-client fuzz testing remain NOT TESTED in this local candidate.

## Database maintenance

Automatic in-game backups are removed. A legacy positive `g_parazitBackupInterval` value is ignored; the shipped profile uses zero. Verified `parazit_backup` (server console/RCON) and authenticated Web Admin backup/restore remain available. Schedule maintenance copies outside active play. Persistent aggregate statistics are committed hourly, at round end, on clean shutdown and before manual backups; failed writes are retried without dropping pending counters. An unexpected process crash can lose uncommitted aggregate data.


## 4.1.0 AI console diagnostics

- `parazit_funnybot_status` prints the existing Funny Bot counters plus
  `AIHuman version=4.1.0` state, enabled-system emit counters and per-bot local
  profiles (kills/deaths/revives/objectives/support/evolution/traits).
- `parazit_ai_status` prints the AIHuman mask/enabled count, local challenge,
  story state and profiles on demand (RCON/server console only).
- `parazit_ai_reset` clears the local AIHuman profiles/traits for the next
  event while keeping the configured system mask.
- `parazit_aiAssistant` server-info values are
  read-only capability state (`0` off, `1` help-only, `2` verified model).
  No command from the model can call RCON or admin commands.


## 4.2.1 campaign and memory diagnostics

Run `parazit_campaigncheck` once from the isolated server console (or specify
`cmpgn_prz1`). The result `BSP_AVAILABLE` means every listed file is present
and nonempty according to the engine filesystem, not that every map has
successfully loaded. A valid rotation requires both the required BSPs and the
correct `nextcampaign` chain. The command never executes the chain.

Before starting the test server, inventory the actual locally installed map
archives without extracting or modifying them:

```text
python build-tools/validate_campaigns.py "C:/ET/etmain/z.prz.campaign.100.maps.2027.b4.pk3" "C:/ET/etmain" "C:/ET/parazit"
```

Replace the example paths with the actual test installation. Supply additional
homepath data directories as needed. Inventory checks exact BSP names and
reports case mismatches, missing entries and malformed campaign definitions.
It does not emulate engine search precedence, validate complete BSP payloads
or execute config scripts. Confirm results with the server command.

`parazit_perf` and the existing 60-second JSONL sampler also report
`process_rss_available` / `rssAvailable` and process lifetime high-water RSS
(`process_peak_rss_mb` / `peakRssMb`) with an availability flag. Linux uses
VmHWM, Windows uses PeakWorkingSetSize. Unsupported metrics are explicitly
unavailable. The peak is not reset at map changes and is not proof of a leak;
compare timestamped current RSS under equivalent gameplay load.
