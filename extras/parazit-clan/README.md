# Optional PARAZIT Clan dock

This directory is **not** used by the core mod packager. Insert only
`pak/ui/parazit_clan_dock.menu` (archive path `ui/parazit_clan_dock.menu`)
into the separate clan media PK3. Keep the existing clan page files that
the maintainer owns. Do not copy a global `ui/menus.txt`, mod options,
UI headers or old cross-mod UI artwork back into the media.

The mod discovers the template only if the optional archive is installed.
Verify that the existing pages have their expected names and macro dependencies
(`rules_main`, `website_menu`, `forums_menu`, `facebook4_menu`,
`configx`, `download`), and replace any incompatible old clan-specific
macro at source. Missing targets do not produce clickable dock buttons.
The actual Windows media archive has not been edited or tested here.
