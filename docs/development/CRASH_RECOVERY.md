# Optional Linux dedicated server crash recovery (3.2.1 development)

This is an external process supervisor, not a game CVAR. The included
`parazit-server@.service` is an example, not installed or enabled by the
mod. It requires a Linux host with systemd. The dedicated engine must run
in the foreground. Adjust its executable (ET/ET: Legacy native binary),
service account/group, working directory, fs_basepath, fs_homepath and
per-instance network settings before installation. Use a separate,
non-root account and a unique home and port for each server. Keep
credentials in protected server-private.cfg, not in ExecStart.

- A failing process is restarted after 15 seconds, with at most five
  starts per rolling 300 seconds. A clean exit or explicit service stop
  is not restarted. Review the engine's exit-code contract: an engine
  that reports a crash as exit 0 cannot be distinguished from a clean exit.
- The service stops the entire control group; there is no pid-name search
  or concurrent legacy serverctl loop. Do not start both supervisors.
- The same configured home and mod directory are reused. Existing
  SQLite databases, journals, configs, map rules and permissions are
  neither overwritten nor copied. No live match, health, ammo or client-slot
  state is restored. Existing identity-based persistent records are read
  by the mod normally; writes not committed before a crash can be lost.
- Service logs are available through the journal; original game crash
  logs remain separate. Do not expose private logs or authentication data.

After reviewing the unit, an administrator on a **test host** may copy it
to /etc/systemd/system/parazit-server@.service, reload systemd, and start
an instance named server1. Example commands (not executed automatically):

    sudo systemctl daemon-reload
    sudo systemctl start parazit-server@server1
    sudo systemctl status parazit-server@server1
    sudo journalctl -u parazit-server@server1
    sudo systemctl stop parazit-server@server1

Only enable at boot after successful staging validation. A repeatedly
failing instance remains stopped; diagnose the engine/module/config
before resetting the failure counter (`systemctl reset-failed`).

## Validation before release

On an isolated test instance with copied non-production configuration:
verify normal stop without restart, unexpected non-zero exit and SIGSEGV
with exactly one restart, repeated failure rate limiting, and journal
diagnostics. Use two authenticated test identities with distinct saved
profiles/admin permissions and verify previously committed records do not
cross identities after restart. Check the stopped copy of SQLite with
`PRAGMA integrity_check;` (including any associated journal/WAL files).
Never delete a live journal, and use SQLite backup or a stopped copy
rather than copying an open database blindly.

Repeat map rotations, map_restart, orderly shutdown and an Omni-Bot
disconnect/reconnect scenario while checking ghostCleanup/ghostPrune
and the actual server logs. The CI fixture checks unit syntax and
generic SQLite rollback after an abruptly exited child, not an ET runtime
or actual production database. No guarantee that the reported crashes
are fixed follows from successful compilation or this supervisor.
