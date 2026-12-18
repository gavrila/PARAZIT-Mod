# PARAZIT web integration workspace

This directory contains deployment-ready source material only. Nothing here is
deployed automatically and no production credentials or databases are stored.

## Game Plus theme

`e107_themes/gameplus/` is the supplied `gameplus.zip` archive, preserved under
its original contents and metadata:

- e107 compatibility: 2.0
- source theme date: 2017-04-14
- supplied documentation: e107 2.3.3 / PHP 7.4
- author metadata: Gavrila / parazit.ro
- supplied archive SHA-256: `e75dfe0e9ed838c37159169e06486ca58a37e01257de501ff40fa168452a8d8d`

The theme is a presentation dependency for future PARAZIT e107 plugins. It
does not implement the web API, administrator actions, statistics endpoints,
RCON, authentication or database migrations. Those components require
server-side authorization, rate limiting, audit logging and HTTPS deployment
documentation before packaging.

The supplied theme assets and code retain their upstream notices. Do not mix
this directory into the game PK3 or deploy it to the live website without a
separate reviewed web release.

The initial read-only API foundation is under `api/`. It exposes only health
and authenticated theme metadata; it does not expose game statistics or
administrative operations.

The integration archive is generated with:

```text
python build-tools/package_web_integration.py
```

The command writes the archive and checksum under `release/`, which are build
outputs and must not be committed or deployed automatically.
