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

The theme is a presentation dependency for future PARAZIT e107 plugins. It
does not implement the web API, administrator actions, statistics endpoints,
RCON, authentication or database migrations. Those components require
server-side authorization, rate limiting, audit logging and HTTPS deployment
documentation before packaging.

The supplied theme assets and code retain their upstream notices. Do not mix
this directory into the game PK3 or deploy it to the live website without a
separate reviewed web release.
