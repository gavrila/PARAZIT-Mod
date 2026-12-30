#!/usr/bin/env python3
"""Rebuild the sectioned PARAZIT 4.1.1 configuration and CVAR audit artifacts.

The generator preserves every active value in parazit/parazit.cfg, adds any
registered public server CVAR omitted by an older profile, groups settings
into the requested numbered sections, and emits the defaults, references,
history, deprecated list and audit report. ``--check`` fails on drift.
"""
import argparse
import ast
import json
import re
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import generate_server_configs as server
import generate_client_reference as client
import generate_cvar_history as history
from stage_server_files import version as project_version

CFG = ROOT / "parazit/parazit.cfg"
DEFAULT_CFG = ROOT / "parazit/parazit_default.cfg"
REFERENCE = ROOT / "parazit_cvars_reference.md"
HISTORY = ROOT / "parazit_cvars_history.md"
COMMANDS = ROOT / "parazit_commands_reference.md"
DEPRECATED = ROOT / "parazit_deprecated_cvars.md"
REPORT = ROOT / "CVAR_AUDIT_REPORT.md"

SECTIONS = [
    "Server General Settings", "PARAZIT-Mod General Settings", "Server Branding",
    "Gameplay Settings", "Player Settings", "Class Settings", "Weapons Settings",
    "Heavy Weapons Settings", "Weapon Charge Times", "Grenades and Explosives",
    "Molotov Settings", "Kickable Grenades and Dynamite", "Weapon Drop", "Body Drag",
    "Kill Cam", "Missile Cameras", "Panzerfaust Camera", "Rifle Grenade Camera",
    "Mortar Camera", "Grenade Camera", "Landmine Camera", "Artillery Camera",
    "Objective Camera", "Revenge System", "First Blood", "Bounty System",
    "Attacker HP", "Bullet Whizz", "Underwater Oxygen", "XP Save", "Player Profile",
    "Rank System", "Daily and Weekly Challenges", "Medals and Awards", "Funny Commands",
    "Funny Sound Pack", "Gavrila Sounds 1, 2 and 3", "Funny End Game Awards",
    "Ghost Mode", "Banana Trap", "Dance Mode", "Karma Kill", "Epic Fail",
    "Serial Victim", "From Downtown", "Random Events", "Intermission Events",
    "Omni-bot General Settings", "Funny Bot", "Bot Names and Personalities",
    "Human Combat Behavior", "Emotional Reactions", "Memory and Rivalries",
    "Tactical Commander", "Bot Conversations", "Player Recognition",
    "Arguments and Drama", "Dynamic Sound Selection", "Advanced AIHuman Systems",
    "Ollama AI Settings", "llama.cpp Settings", "AI Game Assistant",
    "AI Knowledge Base", "Language Detection", "AI Cache and Performance",
    "AI Timeout and Fallback", "PARAZIT AI HUD", "HUD and Client Settings",
    "Shortcuts", "Voting Settings", "Administration", "PRZAC Anti-Cheat",
    "Security Settings", "Network Settings", "Performance Settings",
    "Live Server Statistics", "Web Admin Panel", "Debug and Logging",
    "Compatibility Settings", "Additional PARAZIT Features",
    "AI Core", "Profanity", "AI Personalities", "Funny AI Events", "AI Commentator",
    "AI Performance", "AI Anti-Spam", "AI Sound System", "AI Response Styles",
    "Competitive Gameplay 4.2.0", "Mastery and Progression 4.2.0",
    "Advanced Medic and Cinematic Spectator 4.2.0", "Competitive HUD and Editors 4.2.0",
]

# Ordered keyword rules; first match wins. Unmatched public settings fall into
# section 80 (Additional PARAZIT Features), never silently dropped.
RULES = [
    # PARAZIT 4.2.0 dedicated competitive sections (evaluated first).
    (90, ("g_parazitPlayOfTheGame", "g_parazitReplayDuration", "g_parazitKillCamMode",
          "g_parazitCrashProtection", "g_parazitNetworkOptimization", "g_parazitNetworkEffectBudget",
          "g_parazitMatchTimeline", "g_parazitMatchReport", "g_parazitPerformanceMonitor",
          "g_parazitPerformanceIntervalMs", "g_parazitPerformanceRetention",
          "g_parazitPerformanceWarnFrameUs", "g_parazitPerformanceWarnRssKb",
          "g_parazitWebStatsAdvanced", "g_parazitDynamicBattlefield", "g_parazitWeatherIntensity",
          "g_parazitBattlefieldFog", "g_parazitBattlefieldSmoke", "g_parazitBattlefieldThunder",
          "g_parazitBattlefieldAmbientSounds", "g_parazitBattlefieldLightTransitions")),
    (91, ("g_parazitWeaponMastery", "g_parazitClassMastery", "g_parazitMasteryBotProgress",
          "g_parazitMasteryThresholds", "g_parazitPrestige", "g_parazitPrestigeMaxLevel",
          "g_parazitPlayerTitles", "g_parazitDailyLoginRewards", "g_parazitDailyMinPlaySeconds")),
    (92, ("g_parazitAdvancedMedic", "g_parazitMedicIndicatorRange", "g_parazitCinematicSpectator",
          "g_parazitCinematicInterval", "g_parazitCinematicObjectiveFocus")),
    (93, ("g_parazitDamageDirection", "g_parazitAdvancedScoreboard", "g_parazitWeaponStatsHUD",
          "g_parazitHudEditor", "g_parazitCrosshairEditor")),
    # PARAZIT 4.1.1 dedicated AI sections (evaluated before legacy keyword rules).
    (89, ("g_parazitAIStyle",)),
    (88, ("g_parazitFunnyBotSound", "g_parazitAIDynamicSound", "g_parazitAIEmotionalVoice")),
    (87, ("g_parazitFunnyBotGlobalInterval", "g_parazitFunnyBotMaxMessagesPerMinute")),
    (86, ("g_parazitAILoadProtection",)),
    (85, ("g_parazitAICommentator",)),
    (84, ("g_parazitAIEvent",)),
    (83, ("g_parazitAIPersonalities", "g_parazitAIPersonalityRandomizer", "g_parazitAISarcasm",
          "g_parazitAIRageMode", "g_parazitAIFriendlyMode")),
    (82, ("g_parazitAIProfanity",)),
    (81, ("g_parazitAIAssistant", "g_parazitAIChat", "g_parazitAIOllama", "g_parazitAILlamaPort")),
    (62, ("g_parazitAIInstantAnswers", "g_parazitAIKnowledge", "g_parazitAIAdmin", "g_parazitAIProfile")),
    (64, ("g_parazitAILanguage",)),
    (52, ("g_parazitFunnyBotEmotions", "g_parazitAIHumanReactions")),
    (53, ("g_parazitFunnyBotMemory",)),
    (61, ("g_parazitAIAssistant", "g_parazitAIOllama", "g_parazitAIHud", "g_parazitAICache", "g_parazitAITimeout", "g_parazitAIRetry")),
    (66, ("g_parazitAITimeout", "g_parazitAIRetry", "g_parazitAIFallback")),
    (64, ("g_parazitAICache", "g_parazitAIPerf")),
    (63, ("g_parazitAIKnowledge", "g_parazitAILanguage")),
    (62, ("g_parazitAI",)),
    (48, ("omnibot", "g_parazitBot", "bot_")),
    (49, ("g_parazitFunnyBot",)),
    (35, ("g_parazitFunny", "funnycommand", "commands.db")),
    (34, ("medal", "award", "badge")),
    (32, ("challenge", "daily", "weekly")),
    (31, ("profile", "persistent", "database", "sqlite", "account")),
    (30, ("xp", "rank", "level", "elo", "season")),
    (73, ("przac", "cheat", "antitamper", "antivirus")),
    (71, ("g_admin", "admin", "vote", "ballot", "referee")),
    (70, ("vote_", "g_vote")),
    (72, ("g_vpn", "vpn", "ipban", "ban", "security", "filter")),
    (74, ("net_", "sv_", "rate", "ping", "connection", "packet", "antiwarp", "delay", "lag")),
    (75, ("perf", "fps", "cpu", "memory", "thread", "optimization", "priority")),
    (76, ("liveStats", "stat", "scoreboard")),
    (77, ("web", "discord", "api", "http", "panel", "shoutcast")),
    (78, ("debug", "log", "audit", "trace", "diag")),
    (79, ("compat", "legacy", "fixedphysics", "protocol", "cvar", "server_autoconfig")),
    (25, ("firstblood", "first_blood", "firstBlood")),
    (26, ("bounty",)),
    (24, ("revenge", "nemesis", "grudge")),
    (27, ("attackerhp", "attacker_hp")),
    (28, ("bulletwhizz", "whizz", "bulletmode", "tracer", "reticle")),
    (29, ("oxygen", "underwater")),
    (13, ("drop", "ammo", "weaponbank")),
    (14, ("drag", "body")),
    (15, ("killcam", "kill_cam")),
    (16, ("missilecam", "missile_cam", "missile")),
    (17, ("panzer", "faust")),
    (18, ("riflegrenade", "rifle_grenade")),
    (19, ("mortar",)),
    (20, ("grenadecam", "grenade_cam", "grenadecamera")),
    (21, ("landmine", "mine")),
    (22, ("artillery",)),
    (23, ("objective", "spawn", "maprecord", "maprating", "rotation", "mapvote", "campaign", "map")),
    (12, ("kickable", "dynamite", "satchel", "detonator")),
    (11, ("molotov",)),
    (10, ("grenade", "explosive", "shellshock", "shrapnel")),
    (9, ("chargetime", "chargetimes", "recharge")),
    (8, ("heavy", "flak", "venom", "mg42", "mounted", "weaponrestriction")),
    (7, ("weapon", "weapons", "ammo", "rifle", "smg", "mp40", "thompson", "sten", "kar98", "garand", "carbine", "k43", "silencer", "panzerfaust", "mortar", "mounted")),
    (6, ("class", "soldier", "medic", "engineer", "covertops", "fieldops", "lt", "lieutenant", "spy", "disguise", "skill")),
    (5, ("player", "team", "respawn", "spawn", "limbo", "spectator", "friendlyfire", "inactivity", "shove", "bleed", "injury", "sprint", "stamina")),
    (4, ("gametype", "warmup", "timelimit", "fraglimit", "round", "stopwatch", "lms", "campaign", "gravity", "speed", "jump", "prone", "hitspeed", "damage", "headshot", "fastres", "instant", "balance", "ghost", "banana", "dance", "karma", "epicfail", "victim", "downtown", "random", "intermission", "endgame", "g_fear", "g_fastres")),
    (3, ("hostname", "banner", "motd", "shoutcast", "branding", "website", "adminlog", "mapScript", "server", "g_log")),
    (2, ("g_parazit",)),
    (1, ("fraglimit", "g_", "sv_", "timelimit", "com_", "log_")),
    (67, ("g_parazitAIHud", "cg_parazitAIAssistantHUD")),
    (68, ("hud", "cg_", "ui_")),
    (69, ("bind", "shortcut", "key")),
]


def section_index(name):
    low = name.lower()
    for index, words in RULES:
        if any(word.lower() in low for word in words):
            return index
    return 80


def description(name):
    sources = {p.name.casefold(): p for p in (ROOT / "doc/cvar").glob("cvar.*.xml")}
    text = server.description(name, sources)
    if name == "g_parazitAIHud": return "Enable or disable the automatic PARAZIT AI HUD panel (0 disabled, 1 enabled)."
    if name == "g_parazitAIHudDuration": return "HUD display duration in seconds (0 permanent, 1-86400; total visibility including fade-out)."
    if name == "g_parazitAIHudFadeTime": return "HUD fade-out duration in milliseconds (0 instant, 0-60000)."
    if name == "g_parazitAIHudScale": return "HUD panel and wordmark scale factor (0.50-1.50; default 0.70, i.e. 30% smaller)."
    if name == "g_parazitAIChat": return "Enable free-form local conversational AI for general questions (0 off, 1 Ollama/llama.cpp hybrid)."
    if name == "g_parazitAILlamaPort": return "Loopback port for llama.cpp OpenAI-compatible /v1/chat/completions endpoint (1024-65535; compiled default 8089, physical server shipped 11434; latched)."
    if name == "g_parazitAIOllamaModel": return "Optional local Ollama model name (empty by default/shipped for llama.cpp-only hosts; set only when an Ollama service is actually available)."
    if name == "g_parazitFunnyBotAIChat": return "Optional AI-generated Funny Bot ambient chat in addition to deterministic Funny Bot AI (0 off, 1 enabled; ambient queue, human questions first, bounded interval/spam quota)."
    notes = {
        "g_parazitPlayOfTheGame": "Record match highlights and broadcast Play of the Game; clients render the full-screen cinematic replay plan (0 off, 1 on).",
        "g_parazitReplayDuration": "Bounded highlight replay duration in seconds (8-12; default 10).",
        "g_parazitKillCamMode": "Kill Cam 3.0 mode: 0 disables, 1 inset attacker view, 2 extended inset with metadata/zoom, 3 full-screen cinematic attacker view (clamped 1-3, load fallback).",
        "g_parazitCrashProtection": "Enable intermission entry/exit diagnostics and hardened transition guards (0 off, 1 on; default 1).",
        "g_parazitNetworkOptimization": "Enable reliable reply rate limiting and non-essential effect budgets (0 off, 1 on; does not change engine snapshot rate).",
        "g_parazitNetworkEffectBudget": "Maximum non-essential effect broadcasts per second under network optimization (1-200; default 40).",
        "g_parazitWeaponMastery": "Track per-weapon mastery points, kills, headshots, longshots, accuracy and usage (0 off, 1 on).",
        "g_parazitClassMastery": "Track per-class mastery activities for all five classes (0 off, 1 on).",
        "g_parazitMasteryBotProgress": "Allow mastery progress from bot-involved kills (0 off default, 1 on; anti-farm pair limits always apply).",
        "g_parazitMasteryThresholds": "Six ascending comma-separated mastery point thresholds for Silver..PARAZIT Master.",
        "g_parazitPrestige": "Enable Prestige 2.0 status display and badge text in competitive commands (0 off, 1 on; cosmetic only).",
        "g_parazitPrestigeMaxLevel": "Maximum Prestige level shown/accepted by 4.2.0 commands (1-99; default 99).",
        "g_parazitPlayerTitles": "Enable earned-only cosmetic player titles; protected staff and system names rejected (0 off, 1 on).",
        "g_parazitDailyLoginRewards": "Enable UTC daily login cosmetic rewards with streak and 7-day cycle (0 off, 1 on; no paid/gambling rewards).",
        "g_parazitDailyMinPlaySeconds": "Active playtime required before claiming the daily reward (0-86400; default 300).",
        "g_parazitAdvancedMedic": "Enable !medic request routing to nearby same-team medics with severity/distance indicators (0 off, 1 on).",
        "g_parazitMedicIndicatorRange": "Medic request notification range in world units (200-5000; default 1500).",
        "g_parazitCinematicSpectator": "Enable server-side cinematic spectator rotation among alive players (0 off, 1 on).",
        "g_parazitCinematicInterval": "Cinematic spectator rotation interval in seconds (5-60; default 12).",
        "g_parazitCinematicObjectiveFocus": "Bias cinematic spectator target rotation toward objective activity (0 off, 1 on).",
        "g_parazitDamageDirection": "Server-side enable flag/documentation for client damage direction indicator settings (0 off, 1 on).",
        "g_parazitAdvancedScoreboard": "Enable graphical Advanced Scoreboard pages and extended score data; client cg_parazitAdvancedScoreboard displays them (0 off, 1 on).",
        "g_parazitWeaponStatsHUD": "Send server-authoritative weapon mastery HUD line to authenticated players (0 off, 1 on).",
        "g_parazitHudEditor": "Server flag for client HUD editor preview/grid mode (client cvar cg_parazitHudEditor also required).",
        "g_parazitCrosshairEditor": "Server flag documenting interactive client crosshair editor (command parazit_crosshairedit); no aim assistance.",
        "g_parazitMatchTimeline": "Record bounded chronological match timeline events for !timeline (0 off, 1 on).",
        "g_parazitMatchReport": "Store and display personal match report summaries at round end and via !report (0 off, 1 on).",
        "g_parazitPerformanceMonitor": "Sample bounded server performance ring and log summaries/warnings (0 off, 1 on).",
        "g_parazitPerformanceIntervalMs": "Performance sample interval in milliseconds (1000-60000; default 5000).",
        "g_parazitPerformanceRetention": "Requested performance retention samples (30-120; default 120).",
        "g_parazitPerformanceWarnFrameUs": "Performance warning threshold for frame p95 in microseconds (default 50000).",
        "g_parazitPerformanceWarnRssKb": "Performance warning threshold for process RSS in kilobytes (default 900000).",
        "g_parazitWebStatsAdvanced": "Write escaped HTML+JSON snapshots every 15s for webadmin public /stats and /stats.json (0 off, 1 on).",
        "g_parazitDynamicBattlefield": "Broadcast bounded dynamic battlefield plan; client applies rain/snow, fog, smoke, thunder, ambient/light effects (0 off, 1 on).",
        "g_parazitWeatherIntensity": "Dynamic battlefield precipitation intensity percent (0-100; default 50).",
        "g_parazitBattlefieldFog": "Dynamic battlefield fog strength 0-100 applied on clients via dynamic global fog (restored when disabled).",
        "g_parazitBattlefieldSmoke": "Dynamic battlefield smoke density 0-100 driving drifting client smoke puffs and haze.",
        "g_parazitBattlefieldThunder": "Dynamic battlefield thunder chance percent during rain; lightning flash and distant thunder sound (0-100).",
        "g_parazitBattlefieldAmbientSounds": "Enable low-volume distant battlefield ambient sound while weather is active (0/1; existing audio only).",
        "g_parazitBattlefieldLightTransitions": "Enable client light mood transitions and lightning flash lighting (0/1).",
    }
    if name in notes: return notes[name]
    return text or "Server CVAR documented in the generated PARAZIT CVAR reference."


def formatted_config(settings, version):
    by_section = {i: [] for i in range(1, len(SECTIONS) + 1)}
    for name in sorted(settings, key=str.lower):
        by_section[section_index(name)].append((name, settings[name]))
    now = {"g_parazitAIHud", "g_parazitAIHudDuration", "g_parazitAIHudFadeTime", "g_parazitAIHudScale"}
    lines = [
        "// PARAZIT-Mod " + version + " - complete sectioned server configuration",
        "// Preserves every value from the previous public profile; generated by build-tools/rebuild_configuration.py",
        "// Values are case-insensitive in ET; client-only CVARs stay in docs/CLIENT_CVARS.md.",
        "",
    ]
    for index, title in enumerate(SECTIONS, 1):
        lines += ["// ==================================================",
                  f"// {index:02d}. {title.upper()}",
                  f"// Generated: PARAZIT-Mod {version}",
                  "// =================================================="]
        entries = by_section[index]
        if not entries:
            lines += ["// No dedicated public server CVAR is assigned to this section.", ""]
            continue
        for name, value in entries:
            desc = description(name)
            lines += ["//", f"// {name} - {desc}", f"// Default: {defaults.get(name.lower(), '<native>')} | Shipped: {value}",
                      f"// ==================================================" if False else "//"]
            lines.append(f'set {name} "{value}"')
            lines.append("")
    lines += [
        "// ==================================================",
        "// EXAMPLE CONFIGURATIONS (comment only; choose values and apply deliberately)",
        "// ==================================================",
        "//",
        "// --- Clean AI (no profanity, English/auto language) ---",
        "// set g_parazitAIProfanityMode \"0\"",
        "// set g_parazitFunnyBotProfanity \"0\"",
        "// set g_parazitFunnyBotProfanityChance \"0\"",
        "// set g_parazitAIStyle \"0\"",
        "//",
        "// --- Romanian Funny AI (legacy Funny Bot language + personalities, clean tone) ---",
        "// set g_parazitFunnyBotLanguage \"2\"",
        "// set g_parazitFunnyBotProfanity \"0\"",
        "// set g_parazitAIPersonalities \"1\"",
        "// set g_parazitAILanguageFallback \"2\"",
        "// set g_parazitAIStyle \"2\"",
        "//",
        "// --- Romanian FULL PROFANITY (all supported conversational systems) ---",
        "// set g_parazitFunnyBotLanguage \"2\"",
        "// set g_parazitAIProfanityMode \"3\"",
        "// set g_parazitAIProfanityChance \"100\"",
        "// set g_parazitAIProfanityScope \"127\"",
        "// set g_parazitAIPersonalities \"1\"",
        "// set g_parazitAIEventRevenge \"1\"",
        "// set g_parazitAIEventBetrayal \"1\"",
        "// set g_parazitAICommentatorLive \"1\"",
        "//",
        "// --- Multilingual AI (automatic detection, mixed Funny Bot languages) ---",
        "// set g_parazitFunnyBotLanguage \"5\"",
        "// set g_parazitAILanguageDetection \"1\"",
        "// set g_parazitAILanguageMemory \"1\"",
        "// set g_parazitAILanguageFallback \"1\"",
        "//",
        "// --- Low Resource AI (instant local answers, ambient AI disabled, load protection) ---",
        "// set g_parazitFunnyBotAIChat \"0\"",
        "// set g_parazitAILoadProtection \"1\"",
        "// set g_parazitAIInstantAnswers \"1\"",
        "// set g_parazitAICommentatorLive \"0\"",
        "// set g_parazitFunnyBots \"3\"",
        "//",
        "// --- Full Features AI (advanced assistant, events, commentator, personalities) ---",
        "// set g_parazitFunnyBots \"63\"",
        "// set g_parazitAIAssistant \"2\"",
        "// set g_parazitAIChat \"1\"",
        "// set g_parazitFunnyBotAIChat \"1\"",
        "// set g_parazitAIHud \"1\"",
        "// set g_parazitAIPersonalities \"1\"",
        "// set g_parazitAIPersonalityRandomizer \"1\"",
        "// set g_parazitAIEmotionalVoice \"1\"",
        "// set g_parazitAIEventRevenge \"1\"",
        "// set g_parazitAIEventCamperHunter \"1\"",
        "// set g_parazitAIEventNoobDetector \"1\"",
        "// set g_parazitAIEventLuckyKill \"1\"",
        "// set g_parazitAIEventBetrayal \"1\"",
        "// set g_parazitAIEventRageQuit \"1\"",
        "// set g_parazitAIEventCelebration \"1\"",
        "// set g_parazitAIEventSoundReaction \"1\"",
        "// set g_parazitAICommentator \"1\"",
        "// set g_parazitAICommentatorLive \"1\"",
        "// set g_parazitAICommentatorHype \"1\"",
        "// set g_parazitAICommentatorFails \"1\"",
        "// set g_parazitAICommentatorComeback \"1\"",
        "// set g_parazitAICommentatorPotm \"1\"",
        "// set g_parazitAICommentatorSummary \"1\"",
        "//",
        "// --- 4.2.0 Standard Competitive (POTG, Kill Cam 3.0, mastery, medic, timeline) ---",
        "// set g_parazitPlayOfTheGame \"1\"",
        "// set g_parazitKillCamMode \"1\"",
        "// set g_parazitWeaponMastery \"1\"",
        "// set g_parazitClassMastery \"1\"",
        "// set g_parazitPrestige \"1\"",
        "// set g_parazitPlayerTitles \"1\"",
        "// set g_parazitDailyLoginRewards \"1\"",
        "// set g_parazitAdvancedMedic \"1\"",
        "// set g_parazitMatchTimeline \"1\"",
        "// set g_parazitMatchReport \"1\"",
        "// set g_parazitAdvancedScoreboard \"1\"",
        "// set g_parazitWeaponStatsHUD \"1\"",
        "// set g_parazitCinematicSpectator \"1\"",
        "// set g_parazitDynamicBattlefield \"1\"",
        "// set g_parazitPerformanceMonitor \"1\"",
        "// set g_parazitWebStatsAdvanced \"1\"",
        "//",
        "// --- 4.2.0 Full Experience (all gameplay, editors, weather, web, performance) ---",
        "// set g_parazitPlayOfTheGame \"1\"",
        "// set g_parazitReplayDuration \"10\"",
        "// set g_parazitKillCamMode \"2\"",
        "// set g_parazitWeaponMastery \"1\"",
        "// set g_parazitClassMastery \"1\"",
        "// set g_parazitPrestige \"1\"",
        "// set g_parazitPlayerTitles \"1\"",
        "// set g_parazitDailyLoginRewards \"1\"",
        "// set g_parazitAdvancedMedic \"1\"",
        "// set g_parazitCinematicSpectator \"1\"",
        "// set g_parazitMatchTimeline \"1\"",
        "// set g_parazitMatchReport \"1\"",
        "// set g_parazitAdvancedScoreboard \"1\"",
        "// set g_parazitWeaponStatsHUD \"1\"",
        "// set g_parazitHudEditor \"1\"",
        "// set g_parazitCrosshairEditor \"1\"",
        "// set g_parazitDamageDirection \"1\"",
        "// set g_parazitNetworkOptimization \"1\"",
        "// set g_parazitPerformanceMonitor \"1\"",
        "// set g_parazitWebStatsAdvanced \"1\"",
        "// set g_parazitDynamicBattlefield \"1\"",
        "// set g_parazitWeatherIntensity \"70\"",
        "// set g_parazitBattlefieldFog \"40\"",
        "// set g_parazitBattlefieldSmoke \"30\"",
        "// set g_parazitBattlefieldThunder \"25\"",
        "// set g_parazitBattlefieldAmbientSounds \"1\"",
        "// set g_parazitBattlefieldLightTransitions \"1\"",
        "//",
        "// --- 4.2.0 Low Resource (progression + reports + crash protection, no weather/cinematics) ---",
        "// set g_parazitCrashProtection \"1\"",
        "// set g_parazitWeaponMastery \"1\"",
        "// set g_parazitClassMastery \"1\"",
        "// set g_parazitPlayerTitles \"1\"",
        "// set g_parazitMatchReport \"1\"",
        "// set g_parazitPerformanceMonitor \"1\"",
        "// set g_parazitPerformanceIntervalMs \"10000\"",
        "// set g_parazitNetworkOptimization \"1\"",
        "// set g_parazitNetworkEffectBudget \"15\"",
        "// set g_parazitPlayOfTheGame \"0\"",
        "// set g_parazitCinematicSpectator \"0\"",
        "// set g_parazitDynamicBattlefield \"0\"",
        "// set g_parazitWebStatsAdvanced \"0\"",
        "//",
        "// --- 4.2.0 Competitive Scrim (strict presentation, no bot mastery, no auto camera) ---",
        "// set g_parazitPlayOfTheGame \"1\"",
        "// set g_parazitKillCamMode \"1\"",
        "// set g_parazitWeaponMastery \"1\"",
        "// set g_parazitClassMastery \"1\"",
        "// set g_parazitMasteryBotProgress \"0\"",
        "// set g_parazitAdvancedMedic \"1\"",
        "// set g_parazitAdvancedScoreboard \"1\"",
        "// set g_parazitMatchTimeline \"1\"",
        "// set g_parazitMatchReport \"1\"",
        "// set g_parazitDailyLoginRewards \"0\"",
        "// set g_parazitCinematicSpectator \"0\"",
        "// set g_parazitHudEditor \"0\"",
        "// set g_parazitCrosshairEditor \"0\"",
        "// set g_parazitDynamicBattlefield \"1\"",
        "// set g_parazitWeatherIntensity \"30\"",
        "//",
    ]
    return "\n".join(lines).rstrip() + "\n"


def command_reference():
    inc = (ROOT / "src/game/parazit_ai_knowledge_generated.inc").read_text(encoding="utf-8")
    rows = []
    for match in re.finditer(r'\{Topic::Command,\s*"([^"]+)",\s*\{\s*"((?:[^"\\]|\\.)*)"', inc):
        key, text = match[1], match[2]
        if len(text) > 180: text = text[:177].rstrip() + "..."
        rows.append(f"| `{key}` | {text.replace('|', '\\|')} |")
    lines = [f"# PARAZIT {project_version()} command reference", "",
             "Public Funny Commands, assistant routes, administrative and client entry points.",
             "Commands are public; server/admin commands remain permission-checked.", "",
             "## PARAZIT AI and Funny Commands", "", "| Command | Description |", "| --- | --- |"]
    lines.extend(rows)
    lines += ["", "## Assistant and client console commands", "",
              "| Command | Purpose |", "| --- | --- |",
              "| `!ai [en/ro/hu/pl/de/fr/it/es] <question>` | Private assistant question; automatic language detection; deterministic facts first, optional local model selection. |",
              "| `!aihelp`, `!ask` | Private help route. |",
              "| `!aicvar <name>` | Show a public client/server CVAR; private values and unknown names are refused. |",
              "| `!aibind <key>`, `!aiconfig <setting>` | Show bind/configuration guidance. |",
              "| `!aimap [map]`, `!aiobjective`, `!aifunny <command>` | Map guidance, live objective status, Funny command help. |",
              "| `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout` | 4.1.1 instant localized commands: joke, player roast, player statistics, rank info, tactical advice, funny match story, bot personality, match analysis, PARAZIT AI info. |",
              "| `messagemodeai` | Client private assistant input. |",
              "| `parazit_aiask <question>` | Server-side private assistant client command (never public chat). |",
              "| `parazit_aiHud` | Read-only serverinfo string: `enabled duration fade start scaleMilli`. |",
              "| `!help`, `!admintest`, `!status`, `!listplayers`, `!time`, `!uptime` | Standard PARAZIT/ET administrative and status commands (permission checked). |",
              "| `!mastery [weapon]`, `!weaponmastery [weapon]` | 4.2.0 private weapon mastery stats (server-authoritative, authenticated, persistent DB). |",
              "| `!classmastery` | 4.2.0 private per-class mastery stats for all five classes. |",
              "| `!prestige` | 4.2.0 private Prestige 2.0 status and cosmetic badge text (claim still uses existing parazit_profile_prestige). |",
              "| `!titles [set <key>|clear]` | 4.2.0 earned-only cosmetic titles; protected staff/system names refused. |",
              "| `!daily`, `!dailyreward` | 4.2.0 UTC daily cosmetic reward claim with active-play requirement, streak and 7-day cycle. |",
              "| `!timeline`, `!matchtimeline` | 4.2.0 private recent bounded chronological match timeline. |",
              "| `!report`, `!matchreport` | 4.2.0 personal match report (live summary or last stored report). |",
              "| `!scoreboard [standard|combat|accuracy|teamwork|progression]` | 4.2.0 server-side advanced sorted scoreboard pages (g_parazitAdvancedScoreboard). |",
              "| `!medic` | 4.2.0 request nearby same-team medics with severity/distance notification (5s cooldown, g_parazitAdvancedMedic). |",
              "| `!hudedit`, `!hud`; `!crosshair` | 4.2.0 private client editor guidance (client commands parazit_hudedit / parazit_crosshairedit open the interactive editors; no aim assistance). |",
              "| `parazit_hudedit` | Open/close the interactive drag-and-drop HUD editor in cgame (8 configurable HUD elements, 5% grid snapping, Tab/R/ESC, mouse and arrow keys). |",
              "| `parazit_crosshairedit` | Open/close the interactive Advanced Crosshair Editor (style, 11-color palette, 4 sliders, outline/dot/pulse toggles, live preview, reset/close). |",
              "| `scoreboardPage` | Cycle the graphical Advanced Scoreboard page: Standard, Combat, Accuracy, Teamwork, Progression. |",
              "| `parazit_potg_skip`, `parazit_killcam_skip` | Skip the active Play of the Game cinematic replay or Kill Cam 3.0 presentation. |",
              "| `parazit_killcam_view` | Toggle or print the local Kill Cam perspective setting (`cg_parazitKillCamPerspective`: 0 attacker, 1 victim). |",
              "| `!specauto`, `!cinematic` | Spectator-private resume of Cinematic Spectator auto-follow after a manual follow change (g_parazitCinematicSpectator; spectators only). |",
              ""]
    return "\n".join(lines)


def build():
    global defaults
    version = project_version()
    cvars = server.registrations()
    defaults = {c.name.lower(): c.default for c in cvars}
    current = server.active_settings(CFG.read_text(encoding="utf-8"))
    settings = dict(current)
    for c in cvars:
        key = c.name.lower()
        if c.writable and key not in server.HOST_CVARS | server.PRIVATE_CVARS and key not in settings:
            settings[key] = c.default
    # Preserve original casing when available from registration.
    canonical = {c.name.lower(): c.name for c in cvars}
    for key, value in {"g_parazitAIHud": "1", "g_parazitAIHudDuration": "60",
                       "g_parazitAIHudFadeTime": "1000", "g_parazitAIHudScale": "0.70",
                       "g_parazitAIChat": "1", "g_parazitAILlamaPort": "11434",
                       "g_parazitAIOllama": "0", "g_parazitAIOllamaModel": ""}.items():
        settings[key] = value
    settings = {canonical.get(k, k): v for k, v in settings.items()}
    config = formatted_config(settings, version)
    default_lines = ["// Official PARAZIT-Mod " + version + " compiled defaults for public server CVARs.",
                     "// No host/private credentials. Generated by build-tools/rebuild_configuration.py.", ""]
    for c in cvars:
        if c.writable and c.name.lower() not in server.HOST_CVARS | server.PRIVATE_CVARS:
            default_lines.append(f'set {c.name} "{c.default}"')
    default_text = "\n".join(default_lines) + "\n"

    snapshots = json.loads(history.SNAPSHOT.read_text(encoding="utf-8"))
    current_server = {c.name.lower(): c for c in cvars}
    current_client = {row[0].lower(): row for row in client.registrations(ROOT)}
    current_policy = {name.lower(): name for name in client.policy()}
    history_rows = []
    first_seen = {}
    for tag, entry in snapshots.items():
        for kind, name, values in entry["rows"]:
            first_seen.setdefault(name.lower(), tag)
    for c in cvars:
        key = c.name.lower()
        history_rows.append(f"| `{c.name}` | Server | `{first_seen.get(key, version + ' (or earlier)')}` | `{c.default}` | `{settings.get(c.name, '<not in profile>')}` |")
    for name, row in sorted(current_client.items()):
        history_rows.append(f"| `{row[0]}` | Client | `{first_seen.get(name, version + ' (or earlier)')}` | `{row[1]}` | client preference |")
    hist = [f"# PARAZIT CVAR history (2.x-{version})", "",
            f"Derived from immutable release snapshots (`2.3.5` through `3.1.0`), current {version} source registrations and the generated profile.",
            "`4.1.0 (or earlier)` means the name was not present in the captured old snapshots; it is not a claim that the CVAR first appeared in 4.1.0.", "",
            "| CVAR | Scope | First captured milestone | Compiled default | 4.1.0 shipped |", "| --- | --- | --- | --- | --- |"] + history_rows
    all_old = set(first_seen)
    current_names = set(current_server) | set(current_client) | set(current_policy)
    removed = sorted(all_old - current_names)
    dep = ["# Deprecated, removed or renamed CVARs", "",
           "Historical names that appeared in captured 2.x/3.x source snapshots and are absent from the 4.1.0 server, client and policy registries.",
           "No retired feature is re-enabled automatically; consult `CHANGELOG.md` and the relevant subsystem guide before reusing a name.", "",
           f"| Historical name | Last captured snapshot | Status in {version} |", "| --- | --- | --- |"]
    for name in removed:
        last = max((tag for tag, entry in snapshots.items() if any(n.lower() == name for _, n, _ in entry["rows"])), key=lambda t: list(snapshots).index(t))
        dep.append(f"| `{name}` | `{last}` | Removed/renamed or no longer registered; not accepted in `parazit.cfg` |")
    reference = [f"# PARAZIT {version} CVAR reference", "",
                 f"Generated from {len(cvars)} server registrations, {len(current_client)} client registrations and {len(current_policy)} PRZAC policy entries.",
                 "Full descriptions and defaults are in `docs/SERVER_CVARS.md` and `docs/CLIENT_CVARS.md`.", "",
                 "## Public server CVARs", "", "| CVAR | Compiled default | Shipped | Description |", "| --- | --- | --- | --- |"]
    for c in cvars:
        if c.writable and c.name.lower() not in server.PRIVATE_CVARS:
            reference.append(f"| `{c.name}` | `{c.default}` | `{settings.get(c.name, '<host/not in parazit.cfg>')}` | {description(c.name).replace('|','\\|')} |")
    reference += ["", "## Client CVARs and policy", "", "| CVAR | Default | Source |", "| --- | --- | --- |"]
    for row in client.registrations(ROOT):
        reference.append(f"| `{row[0]}` | `{row[1]}` | `{row[3]}` |")
    for key, (name, value) in client.policy().items():
        reference.append(f"| `{name}` | `{value}` | PRZAC policy |")

    # Auditing
    active = server.active_settings(config)
    duplicates = len(re.findall(r'^\s*set\s+', config, re.M)) - len(active)
    allowed_native = ({k.lower() for k in server.NATIVE_NOTES} | {k.lower() for k in server.NOTES} |
                      {f"g_banner{i}" for i in range(1, 7)} |
                      {name.lower() for name in re.findall(r'set (\w+) \\"', (ROOT / "build-tools/generate_server_configs.py").read_text(encoding="utf-8"))})
    unknown = sorted(k for k in active if k not in defaults and k not in allowed_native and k not in current_client)
    expected = {c.name.lower() for c in cvars if c.writable and c.name.lower() not in server.HOST_CVARS | server.PRIVATE_CVARS}
    missing = sorted(expected - set(active))
    errors = duplicates + len(unknown) + len(missing)
    report = [f"# PARAZIT {version} CVAR audit report", "",
              "Generated by `python build-tools/rebuild_configuration.py --check`.", "",
              "| Metric | Count |", "| --- | --- |",
              f"| Server registrations identified | {len(cvars)} |",
              f"| Public server CVARs in parazit.cfg | {len(active)} |",
              f"| Active public configurable server CVARs | {len(expected)} |",
              f"| Client registrations | {len(current_client)} |",
              f"| PRZAC client policy entries | {len(current_policy)} |",
              f"| Documented in generated reference | {len(cvars) + len(current_client) + len(current_policy)} |",
              f"| Public PARAZIT AI HUD CVARs recovered/added in 4.1.0 | {sum(1 for k in ('g_parazitaihud','g_parazitaihudduration','g_parazitaihudfadetime','g_parazitaihudscale') if k in active)} |",
              f"| Historical names no longer registered (documented deprecated) | {len(removed)} |",
              f"| Missing public server CVARs | {len(missing)} |",
              f"| Duplicate active settings | {duplicates} |",
              f"| Unknown active settings | {len(unknown)} |",
              f"| Errors | {errors} |", "",
              "Bitmask documentation is carried from the source description database (for example `g_weapons`, `g_parazitFunnyBots`, `g_parazitDiscordEvents`); boolean, range and enum semantics are documented in the generated comments and `docs/SERVER_CVARS.md`.",
              "Credentials marked private are represented only by empty values in `pkg/server-private.cfg.m4` and are never emitted into this public profile.", ""]
    if missing: report.append("Missing: " + ", ".join(missing))
    if unknown: report.append("Unknown: " + ", ".join(unknown))
    outputs = {
        CFG: config,
        DEFAULT_CFG: default_text,
        ROOT / "pkg/parazit.cfg.m4": config,
        REFERENCE: "\n".join(reference) + "\n",
        HISTORY: "\n".join(hist) + "\n",
        COMMANDS: command_reference(),
        DEPRECATED: "\n".join(dep) + "\n",
        REPORT: "\n".join(report).rstrip() + "\n",
    }
    return outputs, {"errors": errors, "server": len(cvars), "active": len(active), "client": len(current_client), "removed": len(removed)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    outputs, stats = build()
    stale = []
    for target, content in outputs.items():
        if args.check:
            if not target.exists() or target.read_text(encoding="utf-8") != content:
                stale.append(str(target.relative_to(ROOT)))
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(content, encoding="utf-8", newline="\n")
    if stale:
        raise SystemExit("Stale generated configuration artifacts: " + ", ".join(stale))
    if stats["errors"]:
        raise SystemExit(f"CVAR audit failed with {stats['errors']} errors")
    print(f"CVAR audit PASS: {stats['server']} server registrations, {stats['active']} active settings, "
          f"{stats['client']} client registrations, {stats['removed']} documented deprecated names, 0 errors.")


if __name__ == "__main__":
    main()
