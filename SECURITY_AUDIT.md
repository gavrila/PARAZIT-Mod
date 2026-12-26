# Security / PRZAC audit summary - PARAZIT-Mod 4.0.0 Stable

Updated: 2026-12-24

## Verified / implemented in 3.5.0–3.7.0

- **Live Web Admin** (`services/parazit_services/webadmin.py`): localhost bind default; PBKDF2-HMAC-SHA256 password hashes (plaintext startup values converted and discarded); server-side sessions with HttpOnly/SameSite=Strict cookies and expiry; per-session CSRF tokens on all state-changing POSTs; RBAC (`viewer`/`moderator`/`admin`/`owner`) enforced for actions and audit/bans views; per-IP login/GET/POST/action rate limiting; parameterized SQLite access; read-only connection for dashboards; strict allowlists for map names, slots, settings and backup names; HTML escaping (`html.escape`) for dynamic server-rendered values and JSON content-type for APIs; `nosniff`, `X-Frame-Options: DENY`, CSP and no-referrer headers; private settings (`rconpassword`, webhook URLs, passwords, API keys) filtered from public config and rejected for editing; backups verified with `PRAGMA quick_check`, retention pruned, restore validates name/integrity, creates safety backup and atomically replaces DB; structured audit JSONL; tests cover login/CSRF/RBAC/SQLi/XSS/rate-limit/secret redaction/backup-restore.
- **RCON client** (`rcon.py`): UDP command length/control-character validation, redacted `__repr__`, bounded packets/response size, timeout errors.
- **Discord integration**: native webhook queue (`parazit_discord.cpp`) validates HTTPS Discord webhook URLs or explicit loopback mock URLs, rejects arbitrary hosts/redirects, suppresses mentions (`allowed_mentions.parse=[]`), caps payload/content, applies request spacing and retries/backoff with `Retry-After`; private URL stored in `server-private.cfg` and excluded from public templates/PK3; failures logged without URL/secrets. Python companion mirrors validation/routing and logs no URLs/tokens. A separately authorized live Windows test delivered all seven events to a real forum-channel webhook (10 messages, all HTTP 204); the private credential was kept only in the isolated runtime, which was removed afterwards, and no real URL/token appears in Git, reports, logs or packages (`DISCORD_LIVE_VALIDATION.md`). Automated tests continue to use only loopback mock endpoints.
- **Game-side RCON helpers**: validate slot bounds/connection state, sanitize reasons/messages, reuse existing mute/mute-metadata and SetTeam paths, audit every action.
- **Configuration validation**: shared C++/Python ranges; rejects `sv_maxclients > 64`, invalid webhook URLs, duplicate active settings and non-blank private values in the public template.
- **Structured logs**: event/audit/perf JSONL with bounded fields; audit also in SQLite; rotation when oversized.
- **Watchdog**: validates command line, no credential logging, structured logs, bounded restarts/backoff.

## Preserved from 3.4.0

- SQLite transactional schema creation/migrations and verified backups; schema version 3 remains additive and preserves existing player data (`user_version` 2->3 migration tested in unit and runtime smoke).
- PRZAC log retention, private CSV report export with permission checks, client-command flood queue fix, package excluding private/runtime data, original 3.2.6 UI unchanged.
- No production server, unrelated process or 3.2.6 Stable installation modified. No push/publication.

## Limits / remaining

- Web Admin was not deployed behind a production TLS reverse proxy or subjected to long-running soak/penetration testing; local automated security tests PASS.
- Real external Discord delivery was validated only for the authorized Windows native test; Linux/macOS libcurl native transport was not runtime-tested, and the Python companion real-delivery path was not exercised against Discord. Local HTTP mock endpoint tests validate retry/backoff/queue/routing.
- Native Discord transport uses WinHTTP on Windows and libcurl link definitions on Linux/macOS; non-Windows hosts can also use the Python companion service.
- PRZAC screenshot/evidence retention beyond logs, malicious-client fuzzing, wire packet-loss/reorder injection and fault-injected DB corruption beyond `quick_check`/backup tests remain NOT TESTED.
- Project owner authorized the 4.0.0 Stable release; remaining production/long-soak/external-runtime items are WAIVED BY PROJECT OWNER / NOT TESTED (never marked PASS).
