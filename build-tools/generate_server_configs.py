#!/usr/bin/env python3
"""Generate and check the complete Parazit server-cvar template from registrations."""

import argparse
import ast
from dataclasses import dataclass
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
STRING = r'"(?:[^"\\]|\\.)*"'
INTERNAL = {
    "dedicated", "developer", "sv_cheats", "P", "g_currentRound",
    "g_nextTimeLimit", "z_serverflags", "cg_letterbox", "bot_enable",
    "nextmap", "nextcampaign", "g_test", "server_autoconfig",
    "g_parazitFunnyBotState",
}
HOST_CVARS = {"sv_maxclients", "sv_fps", "sv_maxrate", "url"} | {
    "server_motd" + str(index) for index in range(6)
}
PRIVATE_CVARS = {
    "rconpassword", "g_password", "refereepassword", "sv_privatepassword",
    "g_shoutcastpassword", "g_vpnblockerapikey1", "g_vpnblockerapikey2",
    "g_autoshoutcaster", "g_autoreferee", "g_parazitdiscordwebhook",
}
# Preserve the previous starter's practical choices in the file owning each
# setting. Any difference from the registered default is explicitly annotated.
STARTER_OVERRIDES = {
    "g_admin": "1", "g_gametype": "2", "g_log": "games.log",
    "g_logOptions": "33", "g_mapScriptDirectory": "mapscripts",
    "g_teamForceBalance": "1", "omnibot_enable": "0",
    "g_weapons": "13754367",
}
NOTES = {
    "g_hudMessageMode": "0 local/legacy, 1 server defaults with local preference, 2 enforce server layout.",
    "g_hudKillFeedPosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudKillFeedX": "Custom horizontal anchor 0-100 percent.",
    "g_hudKillFeedY": "Custom vertical anchor 0-100 percent.",
    "g_hudKillFeedScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudKillFeedOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudKillFeedDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudKillFeedMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudKillFeedLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudKillFeedAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudKillFeedEnabled": "1 visible, 0 hide category from HUD.",
    "g_hudObjectivePosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudObjectiveX": "Custom horizontal anchor 0-100 percent.",
    "g_hudObjectiveY": "Custom vertical anchor 0-100 percent.",
    "g_hudObjectiveScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudObjectiveOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudObjectiveDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudObjectiveMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudObjectiveLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudObjectiveAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudObjectiveEnabled": "1 visible, 0 hide category from HUD.",
    "g_hudCenterPrintPosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudCenterPrintX": "Custom horizontal anchor 0-100 percent.",
    "g_hudCenterPrintY": "Custom vertical anchor 0-100 percent.",
    "g_hudCenterPrintScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudCenterPrintOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudCenterPrintDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudCenterPrintMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudCenterPrintLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudCenterPrintAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudCenterPrintEnabled": "1 visible, 0 hide category from HUD.",
    "g_hudGameNotificationPosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudGameNotificationX": "Custom horizontal anchor 0-100 percent.",
    "g_hudGameNotificationY": "Custom vertical anchor 0-100 percent.",
    "g_hudGameNotificationScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudGameNotificationOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudGameNotificationDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudGameNotificationMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudGameNotificationLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudGameNotificationAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudGameNotificationEnabled": "1 visible, 0 hide category from HUD.",
    "g_hudChatPosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudChatX": "Custom horizontal anchor 0-100 percent.",
    "g_hudChatY": "Custom vertical anchor 0-100 percent.",
    "g_hudChatScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudChatOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudChatDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudChatMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudChatLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudChatAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudChatEnabled": "1 visible, 0 hide category from HUD.",
    "g_hudAnnouncementPosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudAnnouncementX": "Custom horizontal anchor 0-100 percent.",
    "g_hudAnnouncementY": "Custom vertical anchor 0-100 percent.",
    "g_hudAnnouncementScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudAnnouncementOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudAnnouncementDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudAnnouncementMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudAnnouncementLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudAnnouncementAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudAnnouncementEnabled": "1 visible, 0 hide category from HUD.",
    "g_hudPersonalKillPosition": "0 original renderer; 1-9 screen anchors; 10 custom percentages.",
    "g_hudPersonalKillX": "Custom horizontal anchor 0-100 percent.",
    "g_hudPersonalKillY": "Custom vertical anchor 0-100 percent.",
    "g_hudPersonalKillScale": "Advanced text and icon scale, 25-200 percent.",
    "g_hudPersonalKillOpacity": "Advanced message alpha, 0-100 percent.",
    "g_hudPersonalKillDuration": "Advanced lifetime 0 original or 1-15000 ms.",
    "g_hudPersonalKillMaxLines": "Advanced maximum lines 0 original or 1-20.",
    "g_hudPersonalKillLineSpacing": "Advanced row stride in virtual pixels, 0 automatic or 1-48.",
    "g_hudPersonalKillAlignment": "0 automatic, 1 left, 2 center, 3 right.",
    "g_hudPersonalKillEnabled": "1 visible, 0 hide category from HUD.",

    'fraglimit': 'Kill limit for game modes that use it; 0 disables the limit.',
    'g_banIPs': 'Legacy IP filter list. Keep local administrative values private.',
    'g_doWarmup': 'Enable warmup handling before a match.',
    'g_minGameClients': 'Minimum participating clients required by match-start checks.',
    'g_shutdownExit': 'Nonzero process exit status on game shutdown; 0 keeps normal shutdown behavior.',
    'g_userTimeLimit': 'Administrator override of map time limit in minutes; 0 uses the map default.',
    'pmove_fixed': 'Use fixed-step player movement; coordinate with matching clients.',
    'pmove_msec': 'Fixed movement step duration in milliseconds when fixed movement is active.',
    'timelimit': 'Map time limit in minutes (0 disables the time limit).',
    'omnibot_flags': 'Omni-Bot behavior flags; interpret using the installed matching Omni-Bot version.',
    'g_parazitMapVoteResultTime': 'Winner display time in seconds; nonpositive values use 4, capped at 15.',
    'g_parazitMapVoteRandom': 'Randomize eligible map vote candidates when enabled.',
    'g_parazitMapVotePersistHistory': 'Persist and load recent map history using the local server database.',
    'g_parazitRotation': 'Enable population-aware Objective fallback rotation; a valid map vote takes precedence.',
    'g_parazitRotationThreshold': 'Human player threshold separating small-map and large-map lists.',
    'g_parazitRotationSmallMaps': 'Space-separated map list below the population threshold.',
    'g_parazitRotationLargeMaps': 'Space-separated map list at or above the population threshold.',
    'g_parazitRotationWeights': 'Optional space-separated map:weight entries for weighted rotation.',
    'g_parazitRotationPopularity': 'Include stored map popularity in rotation weighting.',
    'g_parazitBotMaps': 'Per-map overrides, map:target or map:target:difficulty (0–6).',
    'g_parazitBalanceCountBots': 'Include bots in the numerical team population comparison when enabled.',
    'g_parazitBalanceThreshold': 'Minimum difference in team counts that triggers movement; clamped to 2–MAX_CLIENTS.',
    'g_parazitBalanceSkill': 'Optional warmup skill-balance difference threshold (0 off; 1–100).',
    'g_parazitDailyGoal': 'Eligible kills required for the daily challenge; nonpositive values use 10, capped at 1000.',
    'g_parazitWeeklyGoal': 'Eligible kills required for the weekly challenge; nonpositive values use 40, capped at 10000.',
    "g_admin": "Admin command system; set to 1 to enable (!help, !levedit, etc.).",
    "g_antirush": "0 = off; 1 = legacy name rules; 2 = native Antirush. See ANTIRUSH.md.",
    "g_antirushTime": "Protection seconds for legacy mode 1 only. Mode 2 uses antirush/antirush.cfg.",
    "g_mapRecords": "0 = off; 1 = SQLite map records. Commands: !records and !stats.",
    "g_logOptions": "Flags: 1 = date/time, 2 = weapon stats, 4 = reserved, 8 = bans, 16 = legacy date/time, 32 = objectives.",
    "g_vpnBlockerEnabled": "0 = off; 1 = asynchronous VPN/blacklist checks. See VPN_BLOCKER.md.",
    "g_vpnBlockerApiKey1": "VPN provider key. Leave empty here; put private keys in server-private.cfg.",
    "g_vpnBlockerApiKey2": "ipapi.is provider key. Leave empty here; put private keys in server-private.cfg.",
    "g_vpnBlockerMaxLevel": "Authenticated admin levels ABOVE this value bypass VPN checks.",
    "g_vpnBlockerDBPath": "Separate SQLite VPN database for IP allow/block lists and authenticated GUID exceptions; compatible with the old JAR schema.",
    "g_vpnBlockerBanMessageVPN": "Connection rejection message for detected VPN/proxy addresses.",
    "g_vpnBlockerBanMessageBlacklist": "Connection rejection message for manually blacklisted addresses; empty uses the built-in fallback.",
    "g_weaponScriptsDir": "Custom weapon script directory. Must be distributed to clients; restart the map after changing.",
    "g_userConfig": "SQLite user database filename. Keep the existing database when updating.",
    "g_oss": "Supported-client OS/architecture bitmask advertised to the server browser.",
    "omnibot_enable": "Enable native Omni-bot support. Set omnibot_path to the matching bot installation.",
    "omnibot_path": "Directory containing the architecture-matched Omni-bot library.",
    "g_mapConfigs": "Optional directory for per-map cfg files; empty disables per-map overrides.",
    "g_mapScriptDirectory": "Loose map-script directory; the starter selects the supplied mapscripts folder.",
    "g_parazitRandomEvents": "Enable timed random events; 0 disables and 1 enables.",
    "g_parazitRandomEventInterval": "Seconds between random events, clamped to 60-3600.",
    "g_parazitRandomEventDuration": "Duration of each random event in seconds, clamped to 5-300.",
    "g_parazitRandomEventTypes": "Bitmask 1-1023: 1 low gravity, 2 speed, 4 combined, 8 knife party, 16 sniper war, 32 panzer madness, 64 unlimited ammo, 128 headshot only, 256 random weapon, 512 double XP; default 1023 enables all.",
    "g_killSpreeLevels": "Space-separated kill counts; empty uses built-in spree thresholds.",
    "g_loseSpreeLevels": "Space-separated death counts; empty uses built-in losing-spree thresholds.",
    "g_parazitBounty": "Optional live human kill-streak bounty announcements and rewards (0: off, 1: on).",
    "g_parazitBountyMinStreak": "Minimum human kill streak for becoming a bounty target (1-100).",
    "g_parazitBountyXP": "Battle Sense points for claiming a bounty (0-100).",
    "g_parazitBleeding": "Enable optional server-authoritative bleeding after qualifying enemy damage (0: off, 1: on). Off by default.",
    "g_parazitBleedMinDamage": "Minimum post-mitigation hit damage that can start or refresh bleeding (clamped to 1-100).",
    "g_parazitBleedDamage": "Health lost per bleeding tick (clamped to 1-10); ticks are processed on the server's one-second client timer.",
    "g_parazitBleedInterval": "Bleeding tick interval in milliseconds (clamped to 1000-5000).",
    "g_parazitBleedDuration": "Duration after a qualifying hit in milliseconds (clamped to 1000-15000).",
    "g_parazitBleedMaxDuration": "Per-bleed maximum duration despite repeated hits (clamped to 1000-30000 and never below g_parazitBleedDuration).",
    "g_parazitInjuries": "Master enable for optional arm/leg hit injuries (0: off, 1: on). Off by default.",
    "g_parazitArmInjury": "Enable bounded arm-accuracy penalties and Medic injury severity (0: off, 1: on); requires g_parazitInjuries.",
    "g_parazitTacticalPing": "Enable team-only tactical pings from server-traced map surfaces using the voice chat system (0: off, 1: on).",
    "g_parazitSandbags": "Allow living Engineers to deploy limited temporary destructible sandbags on open ground (0: off, 1: on).",
    "g_parazitLastStand": "Optional once-per-spawn survival at 1 HP after an eligible lethal firearm body hit (0: off, 1: on). No invulnerability.",
    "g_parazitLastStandDuration": "Last Stand movement penalty in milliseconds (1000-10000); healing above 1 HP ends it early.",
    "g_parazitLegInjury": "Enable bounded leg-mobility penalties and Medic injury severity (0: off, 1: on); requires g_parazitInjuries.",
    "g_parazitInjuryMinDamage": "Minimum post-mitigation direct arm/leg hit damage that can cause an injury (clamped to 1-100).",
    "g_parazitInjuryDuration": "Body-injury duration in milliseconds (clamped to 1000-30000).",
    "g_parazitInjuryMaxDuration": "Per-injury maximum duration despite repeated hits (clamped to 1000-60000 and never below g_parazitInjuryDuration).",
    "g_parazitLegSpeedPenalty": "Percent reduction to base player speed per leg-injury severity level (clamped to 0-20; total reduction capped at 60%).",
    "g_parazitArmSpreadPenalty": "Percent increase to bullet spread per arm-injury severity level (clamped to 0-50; total spread capped at 250%).",
    "g_parazitExplosionSlowdown": "Enable optional temporary movement slowdown after qualifying enemy explosion damage (0: off, 1: on). Off by default.",
    "g_parazitExplosionSlowMinDamage": "Minimum post-mitigation explosion damage that can trigger or refresh the mobility penalty (clamped to 1-100).",
    "g_parazitExplosionSlowDuration": "Mobility-penalty duration in milliseconds after a qualifying explosion (clamped to 1000-15000).",
    "g_parazitExplosionSlowMaxDuration": "Per-penalty maximum duration despite repeated explosions (clamped to 1000-30000 and never below g_parazitExplosionSlowDuration).",
    "g_parazitExplosionSlowPercent": "Percent reduction to base player speed per explosion-penalty severity level (clamped to 0-20; total reduction capped at 60%).",
    "g_parazitShellShock": "Enable optional server-authoritative shell shock after qualifying enemy explosion damage (0: off, 1: on). Off by default; clients choose optional screen, camera and audio effects with cg_shellShockEffects.",
    "g_parazitShellShockMinDamage": "Minimum post-mitigation explosion damage that can trigger or refresh shell shock (clamped to 1-100).",
    "g_parazitShellShockDuration": "Shell-shock duration in milliseconds after a qualifying explosion (clamped to 1000-15000).",
    "g_parazitShellShockMaxDuration": "Per-shell-shock maximum duration despite repeated explosions (clamped to 1000-30000 and never below g_parazitShellShockDuration).",
    "g_parazitShellShockIntensity": "Client effect intensity percent supplied to opted-in clients (clamped to 0-200).",
    "g_parazitSniperBreath": "Enable optional stationary scoped breath control using Sprint and the existing stamina reservoir (0: off, 1: on). Faster stock spread recovery; no extra input binding.",
    "g_parazitWeaponMelee": "Enable optional close-range weapon melee for eligible classic primary weapons (0: off, 1: on). Enemy players only; legacy knife statistics.",
    "g_shortcuts": "Enable chat text shortcuts such as [p], [n], [w], [t], [a], [d], [h], [k], [l], [r] and [s] (0: off, 1: on). Player names keep ET colors and restore the surrounding chat color.",
    "g_parazitDynamicDeaths": "Enable optional context-aware death animations using existing stock animations (0: off, 1: on). Off by default; custom models without a matching animation keep stock selection.",
    "g_parazitFirstBlood": "Optional first-blood announcement independent of legacy g_killingSpree (0: off, 1: on).",
    "g_parazitEvidenceDashboard": "Enable on-demand private moderator evidence dashboard (0: off, 1: on). Requires B/evidenceReview; report counts additionally require B/reportReview.",
    "przac_logRetentionDays": "Days of structured PRZAC detection-log lines retained at initialization; 0 disables pruning, positive values are clamped to 1-3650. Unparseable lines are preserved.",
    "g_parazitMatchHistoryLimit": "Maximum latest finished matches retained per authenticated account; nonpositive uses 200, clamped to 10-2000.",
    "g_parazitAchKills1": "Profile 2.0 achievement threshold: eligible lifetime kills for bronze (1-1000000).",
    "g_parazitAchKills2": "Profile 2.0 achievement threshold: eligible lifetime kills for silver (1-1000000).",
    "g_parazitAchKills3": "Profile 2.0 achievement threshold: eligible lifetime kills for gold (1-1000000).",
    "g_parazitAchHeadshots": "Profile 2.0 achievement threshold: lifetime headshots (1-1000000).",
    "g_parazitAchAssists": "Profile 2.0 achievement threshold: recorded kill assists (1-1000000).",
    "g_parazitAIAssistant": "Private Game Assistant: 0 off, 1 verified help, 2 experimental bounded local model selection (loopback only); map restart required.",
    "g_parazitAIOllama": "Optional Ollama fallback for constrained assistant selection (0 off, 1 loopback fallback after llama.cpp failure); latched.",
    "g_parazitAIOllamaModel": "Installed Ollama model name used only for constrained A-F selection (loopback 127.0.0.1:11434); latched.",
    "g_parazitAIHumanGameplay": "Enable bounded rule-driven human-like gameplay variation (0 off, 1 on); never changes navigation or aim.",
    "g_parazitAITacticalCommander": "Enable team-aware objective guidance from real map-script status (0 off, 1 on).",
    "g_parazitAINaturalChat": "Enable short deterministic conversation prompts after events (0 off, 1 on); requires Funny Bot conversation.",
    "g_parazitAIRecognition": "Enable session-local human greeting without personal data (0 off, 1 on).",
    "g_parazitAIArguments": "Enable rate-limited rival banter/drama reactions (0 off, 1 on).",
    "g_parazitAIDynamicSound": "Enable bounded allowlisted sound/command selection bias from bot traits (0 off, 1 on).",
    "g_parazitAICommentator": "Enable concise rate-limited match commentary (0 off, 1 on).",
    "g_parazitAIIntermission": "Enable extended intermission profile/show lines (0 off, 1 on).",
    "g_parazitAIHumanReactions": "Enable reactions to kills, deaths, medic, ammo and objective events (0 off, 1 on).",
    "g_parazitAILearning": "Enable bounded local per-bot statistics adaptation; no upload or retraining (0 off, 1 on).",
    "g_parazitAIChallenges": "Enable local dynamic challenges with progress only and no invented rewards (0 off, 1 on).",
    "g_parazitAIHabits": "Enable deterministic human-like habit variation in bot reactions (0 off, 1 on).",
    "g_parazitAIPersonalityEvolution": "Enable bounded resettable personality trait drift from gameplay (0 off, 1 on).",
    "g_parazitAIProfile": "Enable local-only bot profile summaries in server status and intermission (0 off, 1 on).",
    "g_parazitAIAdmin": "Enable read-only AI status and reset console commands (0 off, 1 on); never model-issued commands.",
    "g_parazitAIStory": "Enable brief event-grounded match story summaries without fictional outcomes (0 off, 1 on).",
    "parazit_aiAssistant": "Read-only capability: 0 unavailable, 1 verified help, 2 recent model success.",
    "g_parazitAchWins": "Profile 2.0 achievement threshold: lifetime match wins (1-1000000).",
    "g_parazitAchKillstreak": "Profile 2.0 achievement threshold: best single-match killstreak (1-1000).",
    "g_parazitAchPlaytimeHours": "Profile 2.0 achievement threshold: lifetime playtime hours (1-100000).",
    "g_parazitAchPrestige": "Profile 2.0 achievement threshold: claimed prestige levels (1-100).",
    "g_parazitNotifyAssist": "Show kill-assist notifications to eligible assistants while retaining XP and statistics (1: on, 0: notifications off).",
    "g_parazitNotifyMultikill": "Show existing multikill announcements/stats while retaining tracking (1: on, 0: announcement off).",
    "g_parazitNotifyStreak": "Show existing kill-streak announcements while retaining streak tracking and map records (1: on, 0: announcement off).",
    "g_parazitNotifyFirstBlood": "Show the first-blood announcement/sound while retaining first-blood state (1: on, 0: announcement off).",
    "g_parazitSuspiciousStats": "Enable private, non-punitive classic SMG review statistics (0: off, 1: on). Grant B/evidenceReview to trusted moderators; no automatic actions.",
    "g_parazitPlayerReports": "Enable authenticated player reports with private review, persistent rate limits and 90-day history (0: off, 1: on). Grant B/reportReview only to trusted moderators.",
    "g_parazitBestKill": "Enable the optional round-end Best Kill of the Match performance award (0: off, 1: on). Direct eligible human-vs-human firearm kills only; no XP or replay.",
    "g_parazitBestKillCriteria": "Best Kill score: 1 distance in approximate metres, 2 confirmed headshot (100 points), 3 both. Other values select no winner. Changing settings resets the highlight.",
    "g_parazitMVP": "Announce the highest-scoring human player at live match end (0: off, 1: on).",
    "g_parazitMultiViewAuto": "Automatically maintain up to four private cameras for each authorized human free spectator (0: manual, 1: persistent automatic). Requires g_parazitMultiView 1. Refills vacant views once per second; global maximum 32; manual removal refills while enabled.",
    "g_parazitMultiView": "Enable optional private spectator MultiView (0: off, 1: on). Free spectators with permission to view both teams; maximum four views, slots 0-31.",
    "g_parazitKillCam": "Enable a short private post-death camera from the attacker's client-visible snapshot (0: off, 1: on). No historic replay or spectator view is sent.",
    "g_airstrikeCooldown": "Per-player delay in seconds between airstrike marker throws (0: disabled, maximum: 300).",
    "g_artilleryCooldown": "Per-player delay in seconds between accepted artillery calls (0: disabled, maximum: 300).",
    "URL": "Public server website shown on the loading screen. Leave empty to hide. Use a short public address.",
    "g_weapons": "Weapon bitmask. Add 128 for underwater syringes, 256 for underwater pliers, 16384 for helmet restoration from ammo packs or 4194304 to disable heat on all weapons including mounts. Add 8388608 to unlock level-four secondary choices without granting XP. Bits 1 and 2 independently disable Sten and mobile MG42 heat.",
    "g_customVotes": "Comma-separated preset names for /callvote custom NAME. Use lowercase letters, digits, underscores or hyphens (1-32 characters). Only allow trusted server files under votes/NAME.cfg. Empty disables custom presets.",
    "g_packLifetime": "Seconds before dropped health and ammo packs begin to sink (1 to 300, default: 30).",
    "g_parazitCPR": "Enable /cpr for Medics to revive eligible teammates at the cost of a full class charge (0: off, 1: on).",
    "g_parazitObjectiveCam": "Enable the native Limbo objective camera (0: off, 1: on). Clients also control this view with cg_parazitObjectiveCam.",
    "g_allowShareClip": "Allow players to share a full spare magazine with a nearby teammate who can use it (0: off, 1: on).",
    "g_parazitAmmoDrop": "Permit players to drop a single spare magazine for compatible teammates during live play (0: off, 1: on).",
    "g_parazitAmmoDropLifetime": "Lifetime of a dropped player magazine in seconds (3-30).",
    "g_missileSpeed": "Panzerfaust rocket speed in game units per second; 0 uses 2500, or 300 in guided mode. Positive values are clamped to 100-5000, with a guided maximum of 300.",
    "g_rockets": "Panzerfaust behavior bitmask: 1 steer with the shooter's aim, 2 seek visible enemies ahead, 3 combine both. Default: 0. Guidance takes precedence over rocket gravity.",
    "g_missileCams": "Server allow-list bitmask (0-63): 1 Panzer, 2 mortar, 4 rifle grenade, 8 hand grenade, 32 artillery. Bit 16 is ignored. Default: 47. Objective camera remains in the Limbo panel.",
    "g_parazitNemesis": "Optional repeated-opponent kill announcements and rewards (0: off, 1: on).",
    "g_parazitNemesisKills": "Human kills of the same opponent that trigger nemesis status (2-100 per map).",
    "g_parazitNemesisXP": "Battle Sense points for reaching the nemesis threshold (0-100).",
    "g_canisterKick": "Enable kicking eligible grenades, loose dynamite, smoke/gas canisters, and bombs (0: off, 1: on).",
    "g_canisterKickDistance": "Projectile kick speed, clamped to 50-1000.",
    "g_canisterKickOwner": "Transfer eligible projectile ownership to the kicker (0: off, 1: on). Hand grenades always retain their original owner.",
    "g_parazitGrenadeKickCooldown": "Minimum milliseconds between kicks of the same hand grenade (0-5000).",
    "g_parazitGrenadeThrowback": "Enable the throwback command for live hand grenades in reach and line of sight. Requires g_canisterKick.",

    "g_parazitRevengeXP": "Battle Sense points for a revenge kill (0-100).",
    "g_defaultSkills": "Optional starting skill levels; leave empty for the built-in defaults.",
    "przac_cvarFile": "Optional legacy PRZAC cvar-list file. See PRZAC.md for current rule files.",
    "przac_forceCvarFile": "Forced client cvars; reload with !przac_reload after editing.",
    "przac_md5File": "Local MD5 denylist; GAMEHACK screenshot then kick or przac_autoBan, no masterserver. Reload: !przac_reload.",
    "przac_autoBan": "Permanent SQLite admin ban after cheat screenshot completes or fails. 0: GAMEHACK still kicks; 1: ban. Requires authenticated identity and writable database.",
    "przac_moduleScan": "Loaded-module hashes and SHA-1/MD5 reports. New clients also report SHA-256 and advisory Windows Authenticode status; never overrides server deny rules. !przac_status shows module scan coverage; see PRZAC.md.",
    "przac_memoryScan": "Opt-in Windows process-memory fingerprint scan (0 = disabled, 1 = enabled; default 0).",
}


@dataclass
class Cvar:
    name: str
    default: str
    flags: str
    source: str
    line: int

    @property
    def writable(self):
        return not ("CVAR_ROM" in self.flags or "CVAR_CHEAT" in self.flags or self.name in INTERNAL)


def without_comments(text):
    # Preserve strings (URLs, message text) and line numbers while removing C++ comments.
    return re.sub(STRING + r"|//[^\n]*|/\*[\s\S]*?\*/",
                  lambda m: m[0] if m[0].startswith('"') else "\n" * m[0].count("\n"), text)


def registrations():
    result = {}
    macros = {}
    for source in ("src/bgame/bg_public.h", "src/game/g_parazit.h"):
        for name, value in re.findall(r'^#define\s+(\w+)\s+(' + STRING + ')',
                                      (ROOT / source).read_text(encoding="utf-8"), re.M):
            macros[name] = ast.literal_eval(value)

    def add(name, value, flags, source, line):
        if value.startswith('"'):
            default = ast.literal_eval(value)
        elif value in macros:
            default = macros[value]
        elif "CVAR_ROM" in flags:
            default = "<build-dependent>"
        else:
            raise ValueError(f"Unresolved default {value} for {name} in {source}:{line}")
        key = name.lower()
        entry = Cvar(name, default, flags.strip(), source, line)
        if key in result:
            if result[key].default != default:
                raise ValueError(f"Conflicting registered defaults for {name}")
            result[key].flags += " | " + entry.flags
        else:
            result[key] = entry

    source = "src/game/g_main.cpp"
    text = without_comments((ROOT / source).read_text(encoding="utf-8"))
    begin = text.index("gameCvarTable[] = {")
    end = text.index("\n};", begin)
    table = text[begin:end]
    pattern = r'\{\s*[^,]+,\s*("\w+")\s*,\s*(' + STRING + r'|\w+)\s*,\s*([^,}]+)'
    matches = list(re.finditer(pattern, table))
    if table.count("{") - 1 != len(matches):
        raise ValueError("A gameCvarTable entry was not understood")
    for match in matches:
        add(ast.literal_eval(match[1]), match[2], match[3], source,
            text.count("\n", 0, begin + match.start()) + 1)

    source = "src/game/static.cpp"
    text = without_comments((ROOT / source).read_text(encoding="utf-8"))
    pattern = r'\bCvar\s+\w+\s*\(\s*("\w+")\s*,\s*(' + STRING + r')\s*([^;]*?)\);'
    matches = list(re.finditer(pattern, text))
    if len(re.findall(r'\bCvar\s+\w+\s*\(', text)) != len(matches):
        raise ValueError("A static Cvar registration was not understood")
    for match in matches:
        tail = match[3].lstrip()
        flags = tail[1:].split(",", 1)[0].strip() if tail.startswith(",") else "0"
        add(ast.literal_eval(match[1]), match[2], flags, source, text.count("\n", 0, match.start()) + 1)

    # Registered by map-name lookup helpers rather than gameCvarTable.
    add("mapname", '""', "CVAR_ROM | CVAR_SERVERINFO", "src/game/g_cmds.cpp", 0)
    return sorted(result.values(), key=lambda item: item.name.lower())


NATIVE_NOTES = {
    'g_parazitTacticalIcons': 'Enable server-authoritative 4.2.0 tactical voice/event icons with bounded per-viewer markers (0 off, 1 on).',
    'g_parazitTacticalIconRange': 'Maximum distance in map units for tactical icon recipients (128-4096).',
    'g_parazitTacticalIconWall': 'Allow authorized through-wall display for Medic/Ammo/health/revive aid icons (0 off, 1 on).',
    'g_parazitTacticalAutoStatus': 'Allow automatic low-ammo, critical-health, revive, fire and best-player tactical markers (0 off, 1 on; default 0).',
    'g_parazitPlayerKick': 'Enable the dedicated parazit_playerkick action (0 off, 1 on).',
    'g_parazitPlayerKickTeam': 'Allow parazit_playerkick to push a nearby teammate without direct damage (0 off, 1 on).',
    'g_parazitPlayerKickEnemy': 'Allow parazit_playerkick to damage a nearby enemy (0 off, 1 on).',
    'g_parazitPlayerKickDamage': 'Kick damage applied to enemies when enabled (0-50; no direct teammate damage by default).',
    'g_parazitPlayerKickCooldown': 'Kick cooldown in milliseconds (500-5000).',
    'g_parazitPlayerKickForce': 'Kick horizontal push force in velocity units (0-200).',
    'g_parazitBaseballBat': 'Enable the Limbo-selectable PARAZIT baseball bat in the melee slot (0 off, 1 on); requires matching client media.',
    'g_parazitBaseballBatDamage': 'Base bat damage on a body hit (0-100).',
    'g_parazitBaseballBatHeadshotDamage': 'Bat damage on a detected head hit (0-100).',
    'g_parazitBaseballBatKnockback': 'Bat horizontal knockback velocity (0-200).',
    'g_parazitBaseballBatCooldown': 'Bat swing cooldown in milliseconds (400-3000).',
    'g_parazitBaseballBatFriendlyDamage': 'Allow bat damage to teammates (0 off by default, 1 on).',
    'g_parazitDualWeapons': 'Enable 4.2.0 Dual Weapons logical loadout variants in Limbo against existing base weapons (0 master off default, 1 on). Never adds wire weapon IDs.',
    'g_parazitDualWeaponTypes': 'Dual variant bitmask: 1 Dual MP40, 2 Dual Thompson, 4 Dual Sten, 8 Dual Kar98 Rifle Grenade, 16 Dual Carbine Rifle Grenade (default 31).',
    'g_parazitDualAllClasses': 'Allow eligible dual variants for any living team class while keeping team rules, weapon caps and server authority (0 normal class lists default, 1 all classes).',
    'g_parazitDualFireMode': 'Dual trigger mode: 0 alternate hands (default), 1 simultaneous both hands, 2 independent (primary right hand, alternate attack left hand).',
    'g_parazitDualClassMask': 'Dual class bitmask (default 31): 1 Soldier, 2 Medic, 4 Engineer, 8 Field Ops, 16 Covert Ops; gates slot-2 cards and spawn grants.',
    'g_parazitDualTeamMode': 'Dual team restriction: 0 variant stock team (default), 1 Axis only, 2 Allies only, 3 both teams.',
    'g_parazitDualAmmo': 'Dual ammo percent scaling the shared reserve capacity and spawn ammunition (10-200, default 100).',
    'g_parazitDualDamage': 'Dual weapon damage percent scaling bullets and rifle-grenade explosions (10-300, default 100).',
    'g_parazitDualRecoil': 'Dual camera kick and prediction spread percent (0-200, default 100; 0 removes kick).',
    'g_parazitDualReload': 'Dual reload duration percent (25-300, default 100; 50 is twice as fast).',
    'g_parazitDualFriendlyFire': 'Dual friendly fire: 1 respect g_friendlyFire (default), 0 active dual weapons never damage or knock back teammates.',
    'g_parazitDualPickup': 'Allow picking up weapons while holding an active dual loadout (1 default, 0 blocks weapon pickup only).',
    'g_parazitDualDrop': 'Allow dropping active dual weapons via /dropweapon and death drops (1 default, 0 blocks).',
    'g_parazitAIProfanityLevel': 'Explicit 4.2.0 vulgarity level: 0 CLEAN, 1 MILD, 2 VULGAR, 3 HEAVY, 4 EXTREME; -1 inherits legacy g_parazitAIProfanityMode without reinterpreting old values (new full-word catalog).',
    'g_parazitAIFullWords': 'Use complete natural words in AI catalog messages (1 on, 0 legacy selector) with no censored abbreviations or asterisks.',
    'g_parazitAIAntiRepeat': 'Enable local recent-reply anti-repetition for 4.2.0 AI replies and conversations (0 off, 1 on).',
    'g_parazitAIAntiRepeatHistory': 'Recent reply history size used by 4.2.0 anti-repetition (20-512; bounded in memory, no SQLite polling).',
    'g_parazitAIPlayerMemory': 'Enable verified-GUID SQLite player memory for 4.2.0 AI welcome and reactions (0 off, 1 on; never stores raw IP).',
    'g_parazitAIPlayerMemoryDays': 'Retention in days for AI player memory records (1-3650).',
    'g_parazitAIPlayerMemoryEvents': 'Maximum recent game interactions stored per player in AI memory (0-32; 0 disables event history).',
    'g_parazitAIRivalryMemory': 'Remember bot rivalry encounters in AI player memory (0 off, 1 on).',
    'g_parazitAIWelcome': 'Enable the fast multilingual 4.2.0 AI player welcome system (0 off, 1 on).',
    'g_parazitAIWelcomeNewPlayer': 'Welcome first-time players with verified or default language (0 off, 1 on).',
    'g_parazitAIWelcomeReturningPlayer': 'Welcome known returning players using bounded memory (0 off, 1 on).',
    'g_parazitAIWelcomeProfanity': 'Allow configured vulgarity level in welcome messages (0 forces CLEAN welcome).',
    'g_parazitAIWelcomeUseMemory': 'Use stored player memory for personalized welcome messages (0 generic welcome, 1 memory-based).',
    'g_parazitAIWelcomeColoredName': 'Preserve original safe ET color codes in the welcomed player name and reset color afterwards (0 off, 1 on).',
    'g_parazitAIWelcomeAutoLanguage': 'Resolve welcome language from explicit preference, memory, recent messages, GeoIP and fallback (0 off, 1 on).',
    'g_parazitAIWelcomeGeoIP': 'Use the existing local GeoIP country flag database as a welcome language estimate (0 off, 1 on; no external service).',
    'g_parazitAIWelcomeLanguageFallback': 'Fallback welcome language when no preference or confident estimate exists (1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 German, 6 French, 7 Italian, 8 Spanish).',
    'g_parazitAIWelcomeCooldown': 'Minimum seconds between welcome messages for the same verified player after reconnect spam (0-86400).',
    'g_parazitAIWelcomeDelay': 'Welcome message delay in milliseconds after connection (0-60000), so greetings are fast without blocking the game thread.',
    'g_parazitMapVote': 'Enable experimental objective map voting.',
    'g_parazitMapVoteTime': 'Voting duration in seconds (10-60).',
    'g_parazitMapVoteMaxMaps': 'Maximum candidates (2-9).',
    'g_parazitMapVoteMinAge': 'Exclude maps in the most recent N distinct maps (0-12).',
    'g_parazitMapVoteMaps': 'Space-separated administrator-approved objective maps.',
    'g_parazitMapVoteExclude': 'Space-separated map exclusions.',
    'g_parazitRotationLimits': 'Per-map inclusive human player ranges, for example oasis:0-16.',
    'g_parazitRotationFilterVotes': 'Also apply rotation population rules to objective map vote candidates.',
    'g_parazitRotationHours': 'Server-local opening and closing hours by map, for example oasis:18-06.',
    'g_parazitRotationMinAge': 'Minimum rotation age (0-12 recent maps).',
    'g_parazitBotTarget': 'Target total playing clients to fill with Omni-Bot (0 disables).',
    'g_parazitFunnyBots': 'Optional Funny Bot AI flags: 1 intermission recap, 2 live chat, 4 idle hop, 8 personalities, 16 gestures/panic/play-dead, 32 public custom commands and sounds. 0 disables all; combine flags (63 all). Requires commands.db and external z_prz_2027_sound.pk3 for public audio.',
    'g_parazitFunnyBotChance': 'Base chance of an eligible live reaction, gesture, hop or event message, 0-100 percent; personalities may adjust chat chance. Does not limit the single round recap.',
    'g_parazitFunnyBotInterval': 'Per-bot live chat interval in milliseconds (1000-120000); the global message interval is g_parazitFunnyBotGlobalInterval.',
    'g_parazitFunnyBotLanguage': 'Funny message language: 0 disabled, 1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 mixed languages with balanced selection.',
    'g_parazitFunnyBotProfanity': 'Profanity filter: 0 clean only, 1 clean+mild, 2 clean+mild+strong, 3 mixed clean and obscene controlled by g_parazitFunnyBotProfanityChance.',
    'g_parazitFunnyBotProfanityChance': 'Percentage of obscene messages in profanity mode 3 (0-100; 0 clean only, 100 obscene only).',
    'g_parazitFunnyBotRotation': 'Shuffle bag message rotation: 1 no repeats until eligible pool exhausted, 0 random selection.',
    'g_parazitFunnyBotNoRepeat': 'Global recent-message history size used by rotation to avoid repeats (0-2400).',
    'g_parazitFunnyBotPersonality': 'Enable 16 Funny Bot personality profiles (0 off, 1 on); bit 8 of g_parazitFunnyBots must also be enabled.',
    'g_parazitFunnyBotMemory': 'Enable individual bot memory and rivalries (0 off, 1 on); tracks recent victims/ killers, grudge hostility and RivalKill reactions within a map.',
    'g_parazitFunnyBotEmotions': 'Enable bot emotions (Neutral/Angry/Happy/Sad/Scared/Cocky) influencing reaction chance and occasional message category (0 off, 1 on); requires memory enabled.',
    'g_parazitFunnyBotConversation': 'Enable short 2-3 line Funny Bot conversations (0 off, 1 on).',
    'g_parazitFunnyBotConversationChance': 'Conversation trigger chance 0-100 percent.',
    'g_parazitFunnyBotConversationDelay': 'Delay between conversation lines in milliseconds (500-30000).',
    'g_parazitFunnyBotNames': 'Assign unique colored Funny names from the 119-name pool to bots (0 keep Omni-Bot names, 1 enabled).',
    'g_parazitFunnyBotChatColors': 'Keep ET color codes in bot chat names (0 strip colors, 1 keep colors).',
    'g_parazitFunnyBotCommands': 'Allow bots to use safe public Funny commands from commands.db (0 off, 1 on); admin commands are never executed.',
    'g_parazitFunnyBotCommandChance': 'Funny command trigger chance 0-100 percent.',
    'g_parazitFunnyBotCommandInterval': 'Global Funny command interval in milliseconds (1000-120000).',
    'g_parazitFunnyBotSounds': 'Allow public Funny sound playback from registered commands (0 off, 1 on).',
    'g_parazitFunnyBotSoundChance': 'Funny sound trigger chance 0-100 percent.',
    'g_parazitFunnyBotSoundInterval': 'Global Funny sound interval in milliseconds (1000-120000).',
    'g_parazitFunnyBotPlayDead': 'Allow bots to use the native Play Dead emote when g_playDead is enabled (0 off, 1 on).',
    'g_parazitFunnyBotPlayDeadChance': 'Bot Play Dead trigger chance 0-100 percent.',
    'g_parazitFunnyBotGlobalInterval': 'Minimum global interval between Funny chat messages in milliseconds (0 disables, maximum 60000).',
    'g_parazitFunnyBotMaxMessagesPerMinute': 'Sliding one-minute cap on Funny messages (0 disables, 1-120; default 12).',
    'g_parazitFunnyBotDebug': 'Funny Bot AI diagnostics: 0 off, 1 events and executed actions, 2 detailed probabilities, timers and skip reasons. Live status: parazit_funnybot_status.',
    'g_parazitAILanguageDetection': 'Auto-detect the question language locally for !ai/!ask/!aijoke/!airoast/!aistats/!airank/!aitactic/!aistory/!aibot/!aimatch/!aiabout (0 off, 1 on; default 1). Values: 0-1. Dependencies: en/ro/hu/pl/de/fr/it/es local heuristics; no extra LLM request. Performance: negligible CPU, no network.',
    'g_parazitAILanguageFallback': 'Fallback language when detection is ambiguous and the player has no remembered language (1 English, 2 Romanian, 3 Hungarian, 4 Polish, 5 German, 6 French, 7 Italian, 8 Spanish; default 2). Range: 1-8; invalid values fall back to English. Dependencies: g_parazitAILanguageDetection. Performance: none.',
    'g_parazitAILanguageMemory': 'Remember each player\'s last confidently detected language independently per client slot and clear it on disconnect (0 off, 1 on; default 1). Short/ambiguous questions use the remembered language; explicit prefixes still override. Range: 0-1. Performance: negligible (bounded per-slot state).',
    'g_parazitAIProfanityMode': 'Unified profanity mode for g_parazitAIProfanityScope systems (0 disabled/clean default, 1 mild, 2 strong, 3 mixed mild and strong). Range: 0-3. Backward compatibility: mode 0 leaves legacy g_parazitFunnyBotProfanity behavior untouched; opt in by setting 1-3. Performance: deterministic local text only, no extra LLM call.',
    'g_parazitAIProfanityChance': 'Percentage of eligible conversational replies that must contain profanity when the unified mode is enabled (0-100; default 100). At 100 every eligible scoped reply contains at least one appropriate localized swear word. Range: 0-100. Dependencies: g_parazitAIProfanityMode > 0 and scope bits.',
    'g_parazitAIProfanityScope': 'Bitmask selecting systems for unified profanity: 1 classic Funny Bot, 2 AI bot conversations, 4 AI Commentator, 8 AI Assistant/player questions, 16 kill/death/revenge/emotional reactions, 32 tactical/objective commentary, 64 end-game/intermission; 127 all (default). Range: 0-127. Dependencies: g_parazitAIProfanityMode. Literal commands, CVAR names, URLs and factual values are preserved.',
    'g_parazitAIStyle': 'AI Assistant response style: 0 Normal (default), 1 Friendly, 2 Funny, 3 Sarcastic, 4 Tactical, 5 Aggressive. Range: 0-5; invalid values clamp. Included in the Smart Response Cache key and model prompt. Performance: compact prompt suffix, negligible.',
    'g_parazitAIPersonalities': 'Enable the ten conversational AI personalities for AIHuman/Funny AI output (Friendly, Aggressive, Sarcastic, Funny, Tactical, Nervous, Arrogant, Calm, Competitive, Raging): 0 off (default), 1 on. Range: 0-1. Dependencies: existing g_parazitFunnyBots/AIHuman systems. Performance: deterministic decoration, no LLM; emotional voice uses existing Gavrila sound packs only.',
    'g_parazitAIPersonalityRandomizer': 'Randomize per-bot personality assignment per round seed instead of the stable slot persona (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitAIPersonalities. Performance: negligible.',
    'g_parazitAIEmotionalVoice': 'Bias existing Gavrila voice category selection by the speaking bot personality/emotion (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots custom sounds (32), g_parazitFunnyBotSounds, existing commands.db; never invents sound IDs. Performance: no extra audio requests.',
    'g_parazitAISarcasm': 'Chance percentage to add sarcastic style flavor to AIHuman lines when personalities are enabled (0-100; default 0 off). Range: 0-100. Dependencies: g_parazitAIPersonalities. Performance: local only.',
    'g_parazitAIRageMode': 'Chance percentage to force aggressive/raging style flavor (0-100; default 0 off). Range: 0-100. Dependencies: g_parazitAIPersonalities. Never disconnects players or removes bots. Performance: local only.',
    'g_parazitAIFriendlyMode': 'Chance percentage to force friendly style flavor (0-100; default 0 off). Range: 0-100. Dependencies: g_parazitAIPersonalities. Performance: local only.',
    'g_parazitAILoadProtection': 'Adaptive CPU/load protection: skip low-priority ambient bot AI chat while the single inference worker is busy or a player question is pending, keeping bounded queues and player priority (0 off, 1 on; default 1). Range: 0-1. Dependencies: worker mode 2. Performance: reduces queue contention; no extra threads.',
    'g_parazitAIInstantAnswers': 'Enable deterministic local instant answers for greetings, jokes, stats, rank, tactics, story, bot, match, about, calculator, maps, objectives, memory recall and verified facts before calling the local model (0 off, 1 on; default 1). Range: 0-1. Performance: saves CPU/LLM calls.',
    'g_parazitAIEventRevenge': 'Enable AI Revenge Talk contextual event when a rival kills (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots LiveChat, g_parazitAIEventChance/Cooldown. Performance: deterministic text only.',
    'g_parazitAIEventCamperHunter': 'Enable AI Camper Hunter event when a Camper-personality bot is involved in a kill (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots LiveChat, event chance/cooldown.',
    'g_parazitAIEventNoobDetector': 'Enable AI Noob Detector event when a Noob-personality bot dies (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBots LiveChat, event chance/cooldown.',
    'g_parazitAIEventLuckyKill': 'Enable AI Lucky Kill event on headshot kills (0 off default, 1 on). Range: 0-1. Dependencies: event chance/cooldown.',
    'g_parazitAIEventBetrayal': 'Enable AI Betrayal reaction on friendly fire / team kills (0 off default, 1 on). Range: 0-1. Never punishes players automatically. Dependencies: event chance/cooldown.',
    'g_parazitAIEventRageQuit': 'Enable AI Rage Quit Simulation chat line after bot deaths (0 off default, 1 on). Range: 0-1. Text only: never disconnects players or removes bots, never changes gameplay balance.',
    'g_parazitAIEventCelebration': 'Enable AI Celebration event on objective events or kill streaks (0 off default, 1 on). Range: 0-1. Dependencies: event chance/cooldown.',
    'g_parazitAIEventSoundReaction': 'Enable AI Sound Reaction: a contextual line plus an existing registered public Funny/Gavrila sound when available (0 off default, 1 on). Range: 0-1. Dependencies: g_parazitFunnyBotSounds, commands.db; never invents sound IDs.',
    'g_parazitAIEventChance': 'Chance percentage for each eligible Funny AI event (0-100; default 25). Range: 0-100. Dependencies: individual g_parazitAIEvent* switches.',
    'g_parazitAIEventCooldown': 'Minimum cooldown in milliseconds per Funny AI event type (1000-300000; default 15000). Range: 1000-300000. Prevents excessive chat/sound spam.',
    'g_parazitAICommentatorLive': 'Enable advanced live AI commentator features together with g_parazitAICommentator (0 off default, 1 on). Range: 0-1. Uses actual server events/statistics only. Dependencies: g_parazitAICommentator.',
    'g_parazitAICommentatorHype': 'Enable live hype commentary for First Blood, multikills, revenge and kill streaks (0 off, 1 on default). Range: 0-1. Dependencies: g_parazitAICommentator + g_parazitAICommentatorLive.',
    'g_parazitAICommentatorFails': 'Enable Epic Fail / funny death / friendly fire commentary (0 off, 1 on default). Range: 0-1. Dependencies: live commentator.',
    'g_parazitAICommentatorComeback': 'Enable comeback, close match and last-minute victory commentary based on real team scores (0 off, 1 on default). Range: 0-1. Dependencies: live commentator.',
    'g_parazitAICommentatorPotm': 'Announce the Player of the Match during intermission using real kills/objective statistics (0 off, 1 on default). Range: 0-1. Dependencies: live commentator. Chat only; never interrupts awards or replay cameras.',
    'g_parazitAICommentatorSummary': 'Present a funny match summary and final result during intermission using real scores (0 off, 1 on default). Range: 0-1. Dependencies: live commentator. Chat only, spaced by cooldown.',
    'g_parazitAICommentatorCooldown': 'Minimum milliseconds between AI commentator lines (2000-60000; default 8000). Range: 2000-60000. Prevents chat spam and CPU overhead.',
    'g_parazitFunnyBotState': 'Internal Funny Bot selector persistence state (recent history, last selections and PRNG continuation) used across map reloads; do not edit manually.',
    'g_parazitBotReserve': 'Keep this many slots available to human connections (minimum 1).',
    'g_parazitBotDifficulty': 'Omni-Bot difficulty (0 unchanged, 1-6).',
    'g_parazitTeamBalance': 'Human team balancing (0 off, 1 warmup, 2 warmup and limbo during play).',
    'g_parazitPersistentStats': 'Save authenticated human player totals in SQLite (0 off, 1 on); hourly during play and at round/shutdown boundaries.',
    'g_parazitRankStep': 'Eligible enemy kills per permanent rank.',
    'g_parazitReconnectWindow': 'Preserve team-change cooldown after reconnect for this many seconds (0-300).',
    'g_parazitBackupInterval': 'Retired compatibility setting; automatic game-thread backups are removed. Keep 0. Use manual backup.',
    'g_parazitBackupRetention': 'Number of completed backups to retain (1-100).',
    'lua_modules': 'Space-separated Lua scripts. Native Antirush runs independently of Lua.',
    'g_parazitAssistXP': 'Fixed assist XP reward (1-50); 0 keeps the historical +1/+2 damage-based reward.',
    'g_parazitKillstreakXP': 'Bonus Battle Sense XP at each killstreak interval; 0 disables.',
    'g_parazitKillstreakEvery': 'Killstreak interval for configured bonus XP (1-100).',
    'g_parazitSquadBonus': 'Reward living nearby teammates when a player scores an enemy kill (0 off, 1 on).',
    'g_parazitSquadRadius': 'Squad bonus proximity radius in game units (64-4096).',
    'g_parazitSquadXP': 'Battle Sense XP awarded to nearby squadmates (0-100).',
    'g_parazitWeather': 'Broadcast dynamic weather to compatible maps (0 off, 1 rain, 2 snow).',
    'g_parazitLMSAnnounce': 'Announce the Last Man Standing survivor and optionally reward XP (0 off, 1 on).',
    'g_parazitLMSRewardXP': 'Battle Sense XP reward for surviving as Last Man Standing (0-100).',
    'g_parazitDestructibles': 'Enable/repair damage handling for compatible destructible map props (0 off, 1 on).',
    'g_parazitBalanceMinPlayers': 'Minimum human players before smart team balance acts (2-64).',
    'g_parazitBalanceUseElo': 'Use ranked ELO instead of session K/D for warmup skill balance (0 off, 1 on).',
    'g_parazitRotationUseRating': 'Include player map ratings in weighted automatic rotation (0 off, 1 on).',
    'g_parazitMapRating': 'Enable per-player map ratings via rate/maprating commands (0 off, 1 on).',
    'g_parazitPerfStats': 'Write periodic process/server performance samples to parazit-perf.jsonl (0 off, 1 on).',
    'g_parazitSeasonDays': 'Competitive season length in days (1-3650).',
    'g_parazitRanked': 'Record ELO changes from completed matches for authenticated players (0 off, 1 on).',
    'g_parazitEloK': 'ELO K-factor (1-128).',
    'g_parazitClans': 'Record clan tag match statistics for authenticated players (0 off, 1 on).',
    'g_parazitDailyReward': 'Battle Sense XP reward for claiming a completed daily challenge (0-100).',
    'g_parazitWeeklyReward': 'Battle Sense XP reward for claiming a completed weekly challenge (0-100).',
    'g_parazitEventLog': 'Append structured event records to parazit-events.jsonl (0 off, 1 on).',
    'g_parazitAuditLog': 'Append structured audit records to parazit-audit.jsonl and SQLite (0 off, 1 on).',
    'g_parazitDiscordEvents': 'Bitmask of events sent to the Discord webhook (1 kill, 2 join, 4 leave, 8 match start, 16 match end, 32 chat, 64 audit).',
    'g_parazitDiscordMaxRetries': 'Maximum Discord webhook retries for rate limits and transient failures (0-10).',
    'g_parazitDiscordRateLimitMs': 'Minimum milliseconds between Discord webhook requests (250-60000).',
    'g_parazitDiscordPrefix': 'Optional text prefix prepended to Discord notification content (max 80 characters).',
    'g_parazitDiscordThreadName': 'Optional forum-channel thread name; non-empty adds thread_name to webhook payloads (max 100 characters).',
    'g_parazitDiscordWebhook': 'Private Discord webhook URL. Leave empty in the public template; set only in server-private.cfg.',
    'lua_allowedModules': 'Optional module-signature allow-list. Leave empty to permit configured modules.',
}


def description(name, sources):
    if name in NATIVE_NOTES:
        return NATIVE_NOTES[name]
    if name in NOTES:
        return NOTES[name]
    source = sources.get(f"cvar.{name}.xml".casefold())
    if source is not None:
        match = re.search(r"<refpurpose>(.*?)</refpurpose>", source.read_text(encoding="utf-8"), re.S)
        if match:
            value = re.sub(r"<[^>]+>", "", match[1])
            value = re.sub(r"&([\w-]+);", r"\1", value)
            return " ".join(value.split()).rstrip(".") + "."
    return ""


def quote(value):
    if any(c in value for c in '\r\n"'):
        raise ValueError("Cvar default cannot be safely represented as an ET cfg string")
    return '"' + value + '"'


def generate():
    cvars = registrations()
    lines = []
    groups = [
        ("Gameplay, administration and server defaults", lambda c: c.writable and not c.name.lower().startswith(("przac_", "g_vpn", "omnibot_", "vote_", "team_", "match_", "server_motd"))),
        ("Team, match and voting settings", lambda c: c.writable and c.name.lower().startswith(("vote_", "team_", "match_", "server_motd"))),
        ("Omni-bot", lambda c: c.writable and c.name.lower().startswith("omnibot_")),
        ("PRZAC", lambda c: c.writable and c.name.lower().startswith("przac_")),
        ("VPN blocker", lambda c: c.writable and c.name.lower().startswith("g_vpn")),
    ]
    owned_cvars = [c for c in cvars if c.name.lower() not in HOST_CVARS | PRIVATE_CVARS]
    for _, matches in groups:
        for cvar in filter(matches, owned_cvars):
            value = STARTER_OVERRIDES.get(cvar.name, cvar.default)
            lines.append(f"set {cvar.name} {quote(value)}")
    lines.extend([
        "set g_parazitMapVote \"0\"",
        "set g_parazitMapVoteTime \"25\"",
        "set g_parazitMapVoteMaxMaps \"6\"",
        "set g_parazitMapVoteMinAge \"3\"",
        "set g_parazitMapVoteMaps \"\"",
        "set g_parazitMapVoteExclude \"\"",
        "set g_parazitMapVoteResultTime \"4\"",
        "set g_parazitMapVoteRandom \"1\"",
        "set g_parazitMapVotePersistHistory \"1\"",
        "set g_parazitRotation \"0\"",
        "set g_parazitRotationThreshold \"12\"",
        "set g_parazitRotationSmallMaps \"\"",
        "set g_parazitRotationLargeMaps \"\"",
        "set g_parazitRotationLimits \"\"",
        "set g_parazitRotationFilterVotes \"0\"",
        "set g_parazitRotationHours \"\"",
        "set g_parazitRotationMinAge \"0\"",
        "set g_parazitRotationWeights \"\"",
        "set g_parazitRotationPopularity \"0\"",
        "set g_parazitBotTarget \"0\"",
        "set g_parazitBotReserve \"2\"",
        "set g_parazitBotDifficulty \"0\"",
        "set g_parazitBotMaps \"\"",
        "set g_parazitTeamBalance \"0\"",
        "set g_parazitBalanceCountBots \"0\"",
        "set g_parazitBalanceThreshold \"2\"",
        "set g_parazitBalanceSkill \"0\"",
        "set g_parazitPersistentStats \"0\"",
        "set g_parazitRankStep \"100\"",
        "set g_parazitDailyGoal \"10\"",
        "set g_parazitWeeklyGoal \"40\"",
        "set g_parazitReconnectWindow \"0\"",
        "set g_parazitBackupInterval \"0\"",
        "set g_parazitBackupRetention \"7\"",
        'set lua_modules ""',
        'set lua_allowedModules ""',
    ])
    # The public clan profile owns ordering, comments and intentional overrides.
    return merge_profile((ROOT / "parazit/parazit.cfg").read_text(encoding="utf-8"), lines), cvars


def merge_profile(profile, defaults):
    allowed = active_settings("\n".join(defaults))
    allowed.update({f"g_banner{i}": "" for i in range(1, 7)})
    for number, line in enumerate(profile.splitlines(), 1):
        if line.strip() and not line.lstrip().startswith("//") and not active_settings(line):
            raise ValueError(f"Expected a quoted server setting or comment on profile line {number}")
    values = active_settings(profile)
    unknown = values.keys() - allowed.keys()
    if unknown:
        raise ValueError(f"Unknown, retired or private server settings: {sorted(unknown)}")
    if values.get("g_banips"):
        raise ValueError("Keep live IP lists out of the public profile")
    missing = [line for line in defaults if line.split()[1].lower() not in values]
    if missing:
        profile = profile.rstrip() + "\n\n// New server settings\n" + "\n".join(missing) + "\n"
    return profile


def public_files(config):
    files = {ROOT / "pkg/parazit.cfg.m4": config}
    for relative in ("przac/przac_forcecvar.cfg", "parazit-bind.cfg"):
        files[ROOT / "pkg" / relative] = (ROOT / "parazit" / relative).read_text(encoding="utf-8")
    return files


def check_profile(config):
    if (ROOT / "parazit/parazit.cfg").read_text(encoding="utf-8") != config:
        raise ValueError("Update the public profile with build-tools/generate_server_configs.py")
    for path, content in public_files(config).items():
        if path.read_text(encoding="utf-8") != content:
            raise ValueError(f"Stale {path.name}. Run build-tools/generate_server_configs.py")


def cvar_reference(config, cvars):
    sources = {path.name.casefold(): path for path in (ROOT / "doc/cvar").glob("cvar.*.xml")}
    settings = active_settings(config)
    lines = [
        "# Server CVAR reference",
        "",
        "The table lists public source defaults and the values shipped in `parazit.cfg`.",
        "Host settings belong in `server.cfg`. Credentials belong in `server-private.cfg`.",
        "Latched settings take effect after a restart.",
        "",
        "| CVAR | Compiled default | Configuration | Description |",
        "| --- | --- | --- | --- |",
    ]

    def code(value):
        return "`" + (value or "empty").replace("|", "\\|") + "`"

    for cvar in cvars:
        key = cvar.name.lower()
        if not cvar.writable:
            owner = ("Read-only" if "CVAR_ROM" in cvar.flags else
                     "Development" if "CVAR_CHEAT" in cvar.flags else "Engine or session state")
        elif key in PRIVATE_CVARS:
            owner = "`server-private.cfg`"
        elif key in HOST_CVARS:
            owner = "`server.cfg`"
        else:
            owner = code(settings[key])
        if "CVAR_LATCH" in cvar.flags:
            owner += " (latched)"
        note = description(cvar.name, sources).replace("|", "\\|")
        lines.append(f"| `{cvar.name}` | {code(cvar.default)} | {owner} | {note} |")

    lines.extend(["", "## Native settings outside the registration tables", "",
                  "| CVAR | Shipped value | Description |", "| --- | --- | --- |"])
    registered = {cvar.name.lower() for cvar in cvars}
    for line in config.splitlines():
        if not line.startswith("set "):
            continue
        name = line.split()[1]
        if name.lower() not in registered:
            note = description(name, sources).replace("|", "\\|")
            lines.append(f"| `{name}` | {code(settings[name.lower()])} | {note} |")
    return "\n".join(lines) + "\n"


def active_settings(text):
    result = {}
    for name, value in re.findall(r'^\s*set\s+(\w+)\s+"([^"\r\n]*)"\s*$', text, re.M):
        key = name.lower()
        if key in result:
            raise ValueError("Duplicate active setting: " + name)
        result[key] = value
    return result


def validate_templates():
    config, registry = generate()
    check_profile(config)
    owners = {}
    counts = {}
    for filename in ("server.cfg", "parazit.cfg", "server-private.cfg"):
        text = (ROOT / "pkg" / (filename + ".m4")).read_text(encoding="utf-8-sig")
        values = active_settings(text)
        counts[filename] = len(values)
        for name, value in values.items():
            if name in owners:
                raise ValueError(f"Duplicate {name}: {owners[name]} and {filename}")
            owners[name] = filename
        if filename == "server-private.cfg":
            if set(values) != PRIVATE_CVARS or any(values.values()):
                raise ValueError("Private release template must contain the configured private settings with empty values")
    for cvar in registry:
        key = cvar.name.lower()
        if cvar.writable:
            expected_owner = "server-private.cfg" if key in PRIVATE_CVARS else "server.cfg" if key in HOST_CVARS else "parazit.cfg"
            if owners.get(key) != expected_owner:
                raise ValueError(f"Missing or misplaced {cvar.name}; expected {expected_owner}")
        elif key in owners:
            raise ValueError("Read-only/state/development setting must not be active: " + cvar.name)
    return counts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Fail if the tracked template is stale.")
    args = parser.parse_args()
    content, cvars = generate()
    outputs = {
        ROOT / "parazit/parazit.cfg": content,
        **public_files(content),
        ROOT / "docs/SERVER_CVARS.md": cvar_reference(content, cvars),
    }
    for target, expected in outputs.items():
        if args.check:
            if target.read_text(encoding="utf-8") != expected:
                raise SystemExit(f"{target.name} is stale; run generate_server_configs.py")
        else:
            target.write_text(expected, encoding="utf-8", newline="\n")
    counts = validate_templates()
    print(f"Verified {len(cvars)} unique registered cvars: {sum(c.writable for c in cvars)} configurable, "
          f"{sum(not c.writable for c in cvars)} documented as read-only/state/development; plus native MapVote settings.")
    print("No active duplicates; settings by file: " + ", ".join(f"{name}={count}" for name, count in counts.items()))


if __name__ == "__main__":
    main()
