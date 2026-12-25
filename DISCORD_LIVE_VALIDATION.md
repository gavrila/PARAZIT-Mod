# PARAZIT-Mod 4.0.0 - Live Discord Validation

Date: 2026-12-25
Candidate: 4.0.0 local integration RC (branch `parazit-3.4.0-development`)
Server: isolated ET:Legacy 2.86.2 dedicated, loopback `127.0.0.1:27995`, real ET:Legacy client, Omni-Bot 0.93
Authorization: project owner explicitly authorized real Discord webhook testing and supplied the destination privately.
Transport tested: **native server-side Discord webhook queue** (Windows WinHTTP), real `https://discord.com/api/webhooks/...` endpoint. No mock endpoint was used for this live test.

## Result

**PASS - real native delivery for all seven event types.** Ten live HTTP deliveries were accepted by Discord (`HTTP 204`, `attempts=1`, zero delivery failures):

| Event bit | Event kind | Live trigger | Delivery result |
| --- | --- | --- | --- |
| 8 | `match_start` | Server loaded `radar` with the live configuration | `204`, `attempts=1` |
| 2 | `join` | Real client connected and joined the game | `204`, `attempts=1` |
| 64 | `audit` | `parazit_web_say "live audit test"` via RCON | `204`, `attempts=1` |
| 32 | `chat` | Real client in-game chat with ET color codes, Unicode/mention text | `204`, `attempts=1` |
| 1 | `kill` | Real `G_Damage` kill between the connected client and an Omni-Bot opponent (triggered by an isolated Lua test harness, normal player death/event path) | `204`, `attempts=1` |
| 16 | `match_end` | `timelimit` reached at the end of the `radar` match | `204`, `attempts=1` |
| 4 | `leave` | Connected human client left the server | `204`, `attempts=1` |

The remaining deliveries were additional chat events from the scripted client session (including `!help`, an automated test command and one console-quit line) and the post-restart event; all were accepted with `204`. Total was deliberately limited to 10 notifications. Every event line in the isolated event JSONL was marked `"nativeDiscord":true` and corresponded to exactly one native delivery.

## Configuration used on the isolated server

The isolated `server-private.cfg` contained the owner-supplied webhook URL only; the public template and repository were never modified with the credential. Effective live settings:

```cfg
set g_parazitDiscordEvents "127"        // all docs: 1 kill, 2 join, 4 leave, 8 match start, 16 match end, 32 chat, 64 audit
set g_parazitDiscordMaxRetries "3"
set g_parazitDiscordRateLimitMs "1200"
set g_parazitDiscordPrefix "[PARAZIT 4.0.0 TEST]"
set g_parazitDiscordThreadName "[PARAZIT 4.0.0 TEST]"
```

During the final transition phase the event mask was temporarily reduced to `117` (all events except `match_start` and `join`) so the automatic map reload did not add extra notifications beyond the test budget. Notifications were then disabled with `set g_parazitDiscordEvents 0` before the server was stopped. The isolated runtime directory, including the private config and logs, was removed after validation.

## Defect found and fixed during live testing

The first real request returned `HTTP 400` with Discord error code `220001`: the supplied webhook belongs to a forum channel, and forum-channel webhooks require `thread_name` (or `thread_id`). This was a real integration gap discovered only by the live test.

Changes made and rebuilt/retested:

- Added optional private CVAR `g_parazitDiscordThreadName`; when non-empty, native payloads include `thread_name` (max 100 characters, JSON-escaped). Empty value keeps normal text-channel payloads unchanged.
- Added optional `g_parazitDiscordPrefix` (max 80 characters, control characters replaced) prepended to Discord notifications.
- Mirrored `thread_name` support in the Python companion payload builder and `PARAZIT_DISCORD_THREAD_NAME` environment variable.
- Verification after rebuild: live `match_start` delivered `HTTP 204`, followed by all other live events above with `attempts=1`.

## Formatting, rate limiting, retry, queue and duplicate prevention

| Check | Result | Evidence |
| --- | --- | --- |
| HTTPS URL allowlist and private credential exclusion | PASS | `parazit_discord_rules.h` rules; live URL loaded only from isolated `server-private.cfg`; no URL/token in logs, reports, Git or packages. |
| ET color codes, Unicode and JSON escaping | PASS | Rules/native tests cover `^1PA^3RAZ^4IT^2`, UTF-8 (`știință ✓`), quotes, backslashes, newlines; Python payload tests cover the same and `allowed_mentions.parse=[]`. Live chat delivered ET color codes (`^1ColorTest^7`) and `@everyone` text and was accepted; Unicode live body delivery was not separately sent to the private channel (covered by payload tests only). |
| Mass-mention suppression | PASS | Every payload includes `"allowed_mentions":{"parse":[]}`; live chat mentioned `@everyone` as plain content with mentions disabled. |
| Bounded queue | PASS | `parazit_discord_native_test`: blocked worker, exactly 128 pending entries accepted, overflow rejected, drain after unblock. |
| Retry/backoff and network-failure recovery | PASS | Native test retries HTTP 500/429 and status-0 transport failures up to configured limit and recovers; Python tests cover Retry-After/backoff. Live deliveries required no retry (all `attempts=1`). |
| Rate limiting | PASS | Native test verifies successive sends are spaced by at least the configured interval (250 ms test); live log timestamps show each request spaced beyond 1200 ms. |
| Non-blocking server operation | PASS | Worker thread owns all HTTP; live server/client stayed responsive and served game events while deliveries completed asynchronously. |
| Duplicate prevention native + Python companion | PASS (automated + live design check) | Native queue sets `"nativeDiscord":true` in `parazit-events.jsonl` when a native delivery is queued; Python `EventTailer` skips those lines by default (`PARAZIT_DISCORD_ALLOW_NATIVE_DUPLICATES=1` is the explicit opt-in). Live test ran native only and observed exactly one delivery per event, with no duplicate companion post. |
| Secret cleanup | PASS | Live runtime directory removed; repository/Git/history/package scans for real webhook URLs found only placeholder test URLs (`webhooks/1/...`). |

## Limitations

- Linux/macOS native transport now also compiles against libcurl in the game build definitions, but no Linux/macOS runtime was available to exercise it; native real delivery was tested on Windows only. The Python companion remains the supported fallback and was tested only against loopback mocks.
- The test intentionally capped messages at 10 and did not spam retry/rate-limit failures against the real Discord service; those paths remain covered by deterministic local tests. Live `204` responses verify Discord acceptance, not visual inspection of the private channel from the server.
- No webhook URL, token, ID or private configuration is recorded in this report or repository.
