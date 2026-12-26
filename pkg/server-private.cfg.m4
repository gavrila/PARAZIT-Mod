changequote(<<, >>)dnl
include(<<project.m4>>)dnl
dnl
// __title - private credentials (blank release template)
// Fill in your own credentials locally. server.cfg loads this file automatically.
// Never publish a completed copy or put it in a PK3, Git, download directory or release ZIP.
// Keep your existing file on updates. Public release copies contain empty values only.
// Gameplay, VPN enable/level settings and log paths belong in parazit.cfg, not here.

// Remote console password. Empty disables password-based RCON access.
set rconpassword ""

// Password required for every player; empty leaves the server public.
set g_password ""

// Referee login password; empty disables password-based referee login.
set refereePassword ""

// Password for slots reserved with sv_privateClients in server.cfg.
set sv_privatePassword ""

// Shoutcaster password; empty disables password-based shoutcaster login.
set g_shoutcastpassword ""

// Automatic roles. Space-separated 40-hex PARAZIT GUID:32-hex private key pairs.
// Empty disables automatic grants for that role. Use the same key for both roles for one player.
set g_autoShoutcaster ""
set g_autoReferee ""

// vpnapi.io API key. Configure g_vpnBlockerEnabled in parazit.cfg after adding keys.
set g_vpnBlockerApiKey1 ""

// ipapi.is API key. See VPN_BLOCKER.md for provider and administration details.
set g_vpnBlockerApiKey2 ""

// Discord webhook URL for PARAZIT 3.7.0 notifications. Keep private; enable events with g_parazitDiscordEvents in parazit.cfg.
set g_parazitDiscordWebhook ""
