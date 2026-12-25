"""Server configuration validation shared by the web admin and watchdog."""
from __future__ import annotations

import re

RANGES = {
    "g_parazitAssistXP": (0, 50),
    "g_parazitKillstreakXP": (0, 100),
    "g_parazitKillstreakEvery": (1, 100),
    "g_parazitSquadRadius": (64, 4096),
    "g_parazitSquadXP": (0, 100),
    "g_parazitWeather": (0, 2),
    "g_parazitLMSRewardXP": (0, 100),
    "g_parazitSeasonDays": (1, 3650),
    "g_parazitEloK": (1, 128),
    "g_parazitDailyReward": (0, 100),
    "g_parazitWeeklyReward": (0, 100),
    "g_parazitDiscordEvents": (0, 127),
    "g_parazitDiscordMaxRetries": (0, 10),
    "g_parazitDiscordRateLimitMs": (250, 60000),
    "sv_maxclients": (1, 64),
    "g_parazitMapRating": (0, 1),
    "g_parazitRanked": (0, 1),
    "g_parazitClans": (0, 1),
    "g_parazitPersistentStats": (0, 1),
    "g_parazitDestructibles": (0, 1),
    "g_parazitSquadBonus": (0, 1),
    "g_parazitEventLog": (0, 1),
    "g_parazitAuditLog": (0, 1),
}

RANGES = {key.lower(): value for key, value in RANGES.items()}

PRIVATE_KEYS = {
    "rconpassword", "g_password", "refereepassword", "sv_privatepassword",
    "g_shoutcastpassword", "g_autoshoutcaster", "g_autoreferee",
    "g_vpnblockerapikey1", "g_vpnblockerapikey2", "g_parazitdiscordwebhook",
}

SETTING_RE = re.compile(r'^\s*(seta?)\s+([A-Za-z0-9_]+)\s+"([^"\r\n]*)"\s*$', re.I)


def parse_settings(text: str):
    settings = {}
    duplicates = []
    for lineno, raw in enumerate(text.splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("//"):
            continue
        match = SETTING_RE.match(raw)
        if not match:
            continue
        name = match.group(2)
        key = name.lower()
        if key in settings:
            duplicates.append(f"duplicate setting {name} at line {lineno}")
        settings[key] = (name, match.group(3))
    return settings, duplicates


def validate_setting(name: str, value: str):
    issues = []
    key = name.lower()
    if key in RANGES:
        low, high = RANGES[key]
        try:
            number = int(value, 10)
        except ValueError:
            issues.append(f"{name} must be an integer in {low}..{high}")
        else:
            if number < low or number > high:
                issues.append(f"{name}={number} expected {low}..{high}")
    if key == "g_parazitdiscordwebhook" and value:
        from .discord import validate_webhook_url
        if not validate_webhook_url(value):
            issues.append("g_parazitDiscordWebhook is not a valid Discord or loopback URL")
    return issues


def validate_cfg_text(text: str):
    settings, issues = parse_settings(text)
    for key, (name, value) in settings.items():
        issues.extend(validate_setting(name, value))
    return issues


def validate_templates(server_text: str, parazit_text: str, private_text: str):
    """Check that active settings are unique and the public private-template is blank."""
    issues = []
    owners = {}
    all_settings = {}
    for filename, text in (("server.cfg", server_text), ("parazit.cfg", parazit_text),
                           ("server-private.cfg", private_text)):
        settings, duplicates = parse_settings(text)
        issues.extend(f"{filename}: {d}" for d in duplicates)
        for key, (name, value) in settings.items():
            if key in owners:
                issues.append(f"duplicate {name} in {owners[key]} and {filename}")
            owners[key] = filename
            all_settings[key] = (filename, name, value)
            if filename == "server-private.cfg" and value:
                issues.append(f"private template value must be empty: {name}")
            if filename != "server-private.cfg" and key in PRIVATE_KEYS:
                issues.append(f"private setting must not be active in {filename}: {name}")
    for key, (filename, name, value) in all_settings.items():
        for issue in validate_setting(name, value):
            issues.append(f"{filename}: {issue}")
    return issues


def validate_cfg_file(path):
    try:
        with open(path, encoding="utf-8-sig") as handle:
            return validate_cfg_text(handle.read())
    except OSError as exc:
        return [f"cannot read configuration: {exc}"]
