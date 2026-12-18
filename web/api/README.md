# PARAZIT Web API foundation

This directory contains a dependency-free PHP 7.4-compatible API foundation.
It is intentionally read-only and does not connect to the game database.

## Endpoints

- `GET /api/v1/health` — public service/version and theme metadata.
- `GET /api/v1/theme` — public Game Plus theme compatibility metadata.

The implementation rejects non-GET requests, requires HTTPS, and emits JSON
only with conservative security headers. If TLS terminates at a trusted
reverse proxy, set `PARAZIT_API_TRUST_PROXY=1` before accepting
`X-Forwarded-Proto: https`; the header is ignored by default. A protected route must use a Bearer token
from `PARAZIT_API_READ_TOKEN`; token comparison is constant-time. APCu is
required for protected-route rate limiting and requests fail closed when it is
unavailable.

No player statistics, administrative operations, RCON credentials, raw SQLite
files or personal identifiers are exposed. A future statistics adapter must
define an explicit allow-listed schema and read-only connection before a
stats endpoint is added.

## Installation

Set `PARAZIT_API_READ_TOKEN` outside the web root and route `/api/v1/` to
`v1/index.php` using the host's existing e107/PHP front controller. Do not put
the token in source, HTML, JavaScript, URLs, logs or browser storage. There is
no insecure-production override: deploy only after PHP 7.4+ syntax/security
testing and HTTPS proxy configuration have been verified.
