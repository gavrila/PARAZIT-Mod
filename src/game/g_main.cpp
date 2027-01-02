/*
===========================================================================

Wolfenstein: Enemy Territory GPL Source Code
Copyright (C) 1999-2010 id Software LLC, a ZeniMax Media company. 

This file is part of the Wolfenstein: Enemy Territory GPL Source Code (Wolf ET Source Code).  

Wolf ET Source Code is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Wolf ET Source Code is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Wolf ET Source Code.  If not, see <http://www.gnu.org/licenses/>.

In addition, the Wolf: ET Source Code is also subject to certain additional terms. You should have received a copy of these additional terms immediately following the terms and conditions of the GNU General Public License which accompanied the Wolf ET Source Code.  If not, please request a copy in writing from id Software at the address below.

If you have questions concerning this license or the applicable additional terms, you may contact in writing id Software LLC, c/o ZeniMax Media Inc., Suite 120, Rockville, Maryland 20850 USA.

===========================================================================
*/

// Adapted for PARAZIT-Mod; retains the original Wolf ET license notice.

#include <algorithm>
#include <bgame/parazit_hud_message_rules.h>
#include <bgame/impl.h>
#include <bgame/parazit_warmup.h>
#include <bgame/parazit_stability_rules.h>
#include <game/parazit_review.h>
#include <bgame/parazit_gamemodes.h>
#include <game/g_antirush.h>
#include <omnibot/et/g_etbot_interface.h>
#include <omnibot/common/BotExports.h>
#include <game/g_lua.h>
#include <game/przac/przac_server.h>
#include <game/parazit_globals.h>
#include <game/g_geoip.h>
#include <game/g_weaponscripts.h>
#include <game/vpn_globals.h>
#include <game/parazit_roadmap.h>
#include <game/parazit_perf_rules.h>
#include <game/parazit_ai_assistant.h>
#include <game/parazit_runtime_safety.h>
#include <limits>

// Forward declaration for Bot_Event_EntityCreated (defined in g_etbot_interface.cpp)
void Bot_Event_EntityCreated(gentity_t *pEnt);

level_locals_t	level;

typedef struct {
	vmCvar_t	*vmCvar;
	char		*cvarName;
	char		*defaultString;
	int			cvarFlags;
	int			modificationCount;	// for tracking changes
	qboolean	trackChange;		// track this variable, and announce if changed
	qboolean	fConfigReset;		// OSP: set this var to the default on a config reset
	qboolean	teamShader;			// track and if changed, update shader state
} cvarTable_t;

gentity_t		g_entities[MAX_GENTITIES];
gclient_t		g_clients[MAX_CLIENTS];

g_campaignInfo_t g_campaigns[MAX_CAMPAIGNS];

mapEntityData_Team_t mapEntityData[2];

vmCvar_t	g_OmniBotPath;
vmCvar_t	g_OmniBotEnable;
vmCvar_t	g_OmniBotFlags;
vmCvar_t	g_OmniBotPlaying;

vmCvar_t	g_gametype;
vmCvar_t	g_fraglimit;
vmCvar_t	g_timelimit;
vmCvar_t	g_friendlyFire;
vmCvar_t	g_password;
vmCvar_t	sv_privatepassword;
vmCvar_t	g_maxclients;
vmCvar_t	g_maxGameClients;
vmCvar_t	g_minGameClients;		// NERVE - SMF
vmCvar_t	g_dedicated;
vmCvar_t	g_speed;
vmCvar_t	g_gravity;
vmCvar_t	g_cheats;
vmCvar_t	g_knockback;
vmCvar_t	g_forcerespawn;
vmCvar_t	g_inactivity;
vmCvar_t	g_debugMove;
vmCvar_t	g_debugDamage;
vmCvar_t	g_debugAlloc;

// NERVE - SMF
vmCvar_t	g_nextTimeLimit;
vmCvar_t	g_userTimeLimit;
vmCvar_t	g_userAlliedRespawnTime;
vmCvar_t	g_userAxisRespawnTime;
vmCvar_t	g_currentRound;
vmCvar_t	g_noTeamSwitching;
vmCvar_t	g_altStopwatchMode;
vmCvar_t	g_swapteams;
// -NERVE - SMF

vmCvar_t	g_restarted;
vmCvar_t	g_log;
vmCvar_t	g_logSync;
vmCvar_t	voteFlags;
vmCvar_t	g_complaintlimit;		// DHM - Nerve
vmCvar_t	g_ipcomplaintlimit;
vmCvar_t	g_filtercams;
vmCvar_t	g_maxlives;				// DHM - Nerve
vmCvar_t	g_maxlivesRespawnPenalty;
vmCvar_t	g_voiceChatsAllowed;	// DHM - Nerve
vmCvar_t	g_alliedmaxlives;		// Xian
vmCvar_t	g_axismaxlives;			// Xian
vmCvar_t	g_fastres;				// Xian
vmCvar_t	g_knifeonly;			// Xian
vmCvar_t	g_enforcemaxlives;		// Xian

vmCvar_t	g_needpass;
vmCvar_t	g_balancedteams;
vmCvar_t	g_doWarmup;
vmCvar_t	g_teamAutoJoin;
vmCvar_t	g_teamForceBalance;
vmCvar_t	g_banIPs;
vmCvar_t	g_filterBan;
vmCvar_t	g_smoothClients;
vmCvar_t	pmove_fixed;
vmCvar_t	pmove_msec;

// Rafael
vmCvar_t	g_scriptName;		// name of script file to run (instead of default for that map)

vmCvar_t	g_developer;

// JPW NERVE multiplayer reinforcement times
vmCvar_t		g_redlimbotime;
vmCvar_t		g_bluelimbotime;
// charge times for character class special weapons
vmCvar_t		g_medicChargeTime;
vmCvar_t g_parazitCPR;
vmCvar_t		g_engineerChargeTime;
vmCvar_t		g_LTChargeTime;
vmCvar_t		g_soldierChargeTime;
// screen shakey magnitude multiplier

// Gordon
vmCvar_t		g_antilag;

// OSP
vmCvar_t		g_spectatorInactivity;
vmCvar_t		g_inactivityOptions;
vmCvar_t		match_latejoin;
vmCvar_t		match_minplayers;
vmCvar_t		match_mutespecs;
vmCvar_t		match_readypercent;
vmCvar_t		match_timeoutcount;
vmCvar_t		match_timeoutlength;
vmCvar_t		match_warmupDamage;
vmCvar_t		server_autoconfig;
vmCvar_t		team_maxplayers;
vmCvar_t		team_nocontrols;
vmCvar_t		server_motd0;
vmCvar_t		server_motd1;
vmCvar_t		server_motd2;
vmCvar_t		server_motd3;
vmCvar_t		server_motd4;
vmCvar_t		server_motd5;
vmCvar_t		vote_allow_comp;
vmCvar_t		vote_allow_gametype;
vmCvar_t		vote_allow_generic;
vmCvar_t		vote_allow_kick;
vmCvar_t		vote_allow_map;
vmCvar_t		vote_allow_matchreset;
vmCvar_t		vote_allow_matchrestart;
vmCvar_t		vote_allow_mutespecs;
vmCvar_t		vote_allow_nextmap;
vmCvar_t		vote_allow_pub;
vmCvar_t		vote_allow_referee;
vmCvar_t		vote_allow_shuffleteamsxp;
vmCvar_t		vote_allow_startmatch;
vmCvar_t		vote_allow_swapteams;
vmCvar_t		vote_allow_friendlyfire;
vmCvar_t		vote_allow_timelimit;
vmCvar_t		vote_allow_warmupdamage;
vmCvar_t		vote_allow_balancedteams;
vmCvar_t		vote_allow_muting;
vmCvar_t		vote_limit;
vmCvar_t		vote_percent;
vmCvar_t		z_serverflags;


vmCvar_t		g_covertopsChargeTime;
vmCvar_t		refereePassword;
vmCvar_t		g_debugConstruct;
vmCvar_t		g_landminetimeout;

// Variable for setting the current level of debug printing/logging
// enabled in bot scripts and regular scripts.
// Added by Mad Doctor I, 8/23/2002
vmCvar_t		g_scriptDebugLevel;
vmCvar_t		g_movespeed;

vmCvar_t g_axismapxp;
vmCvar_t g_alliedmapxp;
vmCvar_t g_oldCampaign;
vmCvar_t g_currentCampaign;
vmCvar_t g_currentCampaignMap;

// Arnout: for LMS
vmCvar_t g_axiswins;
vmCvar_t g_alliedwins;
vmCvar_t g_lms_teamForceBalance;
vmCvar_t g_lms_roundlimit;
vmCvar_t g_lms_matchlimit;
vmCvar_t g_lms_currentMatch;
vmCvar_t g_lms_lockTeams;
vmCvar_t g_lms_followTeamOnly;

vmCvar_t		url;

vmCvar_t		g_letterbox;
vmCvar_t		bot_enable;

vmCvar_t		g_debugSkills;
vmCvar_t		g_heavyWeaponRestriction;
vmCvar_t		g_autoFireteams;

vmCvar_t		g_nextmap;
vmCvar_t		g_nextcampaign;

vmCvar_t		g_disableComplaints;

/*********************
* Start Parazit Cvars *
*********************/
vmCvar_t		sv_uptime;
vmCvar_t		sv_uptimeStamp;
vmCvar_t		g_privateMessages;
vmCvar_t		g_playDead;
vmCvar_t		g_corpseDrag;
vmCvar_t		g_shove;
vmCvar_t		g_classChange;
vmCvar_t		team_maxArtillery;
vmCvar_t		g_artilleryHints;
vmCvar_t		g_dragCorpse;
vmCvar_t		g_killingSpree;
vmCvar_t		g_xpSave;
vmCvar_t		g_xpSaveTimeout;
vmCvar_t		g_xpMax;
vmCvar_t		g_xpCap;
vmCvar_t		g_ammoRechargeTime;
vmCvar_t		g_healthRechargeTime;
vmCvar_t		g_packDistance;
vmCvar_t g_customVotes;
vmCvar_t		g_packLifetime;
vmCvar_t g_airstrikeCooldown;
vmCvar_t g_artilleryCooldown;
vmCvar_t		g_dropHealth;
vmCvar_t		g_dropAmmo;
vmCvar_t		g_saveCampaignStats;
vmCvar_t		g_intermissionTime;
vmCvar_t		g_intermissionReadyPercent;
vmCvar_t		g_spectator;
vmCvar_t		g_spawnInvul;
vmCvar_t		g_shoveNoZ;
vmCvar_t		g_mapConfigs;
vmCvar_t		g_slashKill;

vmCvar_t		g_censor;
vmCvar_t		g_censorPenalty;

vmCvar_t		g_moverScale;
vmCvar_t		g_watermark;
vmCvar_t		g_watermarkFadeAfter;
vmCvar_t		g_watermarkFadeTime;
vmCvar_t		g_goomba;
vmCvar_t		g_headshot;
vmCvar_t		g_shortcuts;
vmCvar_t		g_campaignFile;
vmCvar_t		g_truePing;
vmCvar_t		sv_fps;
vmCvar_t		g_shoutcastpassword;
vmCvar_t		g_autoShoutcaster;
vmCvar_t		g_autoReferee;
vmCvar_t		g_damagexp;
vmCvar_t		g_mapScriptDirectory;
vmCvar_t		g_logOptions;
vmCvar_t		g_userConfig;
vmCvar_t		g_fear;
vmCvar_t		g_parazitRandomEvents;
vmCvar_t		g_parazitRandomEventInterval;
vmCvar_t		g_parazitRandomEventDuration;
vmCvar_t		g_parazitRandomEventTypes;

static int parazitNextRandomEventTime = 0;
static int parazitRandomEventEndTime = 0;
static int parazitRandomEventType = 0;
static qboolean parazitRandomEventActive = qfalse;
qboolean g_parazitDoubleXPActive = qfalse;
static struct {
	const char *name;
	char value[MAX_CVAR_VALUE_STRING];
} parazitEventSavedCvars[2];
static int parazitEventSavedCvarCount = 0;

int G_ParazitRandomEventType( void ) {
	return parazitRandomEventType;
}

static void G_ParazitRestoreRandomEventSettings( void ) {
	for (int i = 0; i < parazitEventSavedCvarCount; ++i)
		trap_Cvar_Set( parazitEventSavedCvars[i].name, parazitEventSavedCvars[i].value );
	parazitEventSavedCvarCount = 0;
	g_parazitDoubleXPActive = qfalse;
}

static void G_ParazitBeginRandomEvent( int type ) {
	const char *overrides[2] = { NULL, NULL };
	G_ParazitRestoreRandomEventSettings();
	switch (type) {
	case parazit::PARAZIT_EVENT_KNIFE_PARTY: overrides[0] = "g_knifeonly"; break;
	case parazit::PARAZIT_EVENT_SNIPER_WAR: overrides[0] = "g_sniperWar"; break;
	case parazit::PARAZIT_EVENT_PANZER_MADNESS: overrides[0] = "g_panzerWar"; break;
	case parazit::PARAZIT_EVENT_UNLIMITED_AMMO:
		overrides[0] = "g_noReload";
		overrides[1] = "g_noCharge";
		break;
	case parazit::PARAZIT_EVENT_HEADSHOT_ONLY: overrides[0] = "g_headshot"; break;
	case parazit::PARAZIT_EVENT_DOUBLE_XP:
		g_parazitDoubleXPActive = qtrue;
		break;
	default:
		break;
	}
	for (int i = 0; i < 2 && overrides[i]; ++i) {
		parazitEventSavedCvars[i].name = overrides[i];
		trap_Cvar_VariableStringBuffer( overrides[i], parazitEventSavedCvars[i].value,
										 sizeof(parazitEventSavedCvars[i].value) );
		trap_Cvar_Set( overrides[i], "1" );
		++parazitEventSavedCvarCount;
	}
	if (type == parazit::PARAZIT_EVENT_RANDOM_WEAPON) {
		for (int i = 0; i < level.maxclients; ++i) {
			gentity_t *ent = &g_entities[i];
			if (ent->client && ent->client->pers.connected == CON_CONNECTED && ent->health > 0)
				G_ParazitSelectEventWeapon( ent );
		}
	}
}

static void G_ParazitEndRandomEvent( void ) {
	G_ParazitRestoreRandomEventSettings();
	for (int i = 0; i < level.maxclients; ++i) {
		gclient_t *client = &level.clients[i];
		if (client->pers.connected == CON_CONNECTED) {
			client->ps.gravity = g_gravity.integer;
			client->ps.speed = g_speed.integer;
			client->pers.parazitEventWeapon = WP_NONE;
		}
	}
	parazitRandomEventType = parazit::PARAZIT_EVENT_NONE;
	parazitRandomEventActive = qfalse;
}

static const char *G_ParazitRandomEventName( int type ) {
	switch (type) {
	case parazit::PARAZIT_EVENT_LOW_GRAVITY: return "Low Gravity";
	case parazit::PARAZIT_EVENT_SPEED_MADNESS: return "Speed Madness";
	case parazit::PARAZIT_EVENT_GRAVITY_AND_SPEED: return "Low Gravity and Speed Madness";
	case parazit::PARAZIT_EVENT_KNIFE_PARTY: return "Knife Party";
	case parazit::PARAZIT_EVENT_SNIPER_WAR: return "Sniper War";
	case parazit::PARAZIT_EVENT_PANZER_MADNESS: return "Panzer Madness";
	case parazit::PARAZIT_EVENT_UNLIMITED_AMMO: return "Unlimited Ammo";
	case parazit::PARAZIT_EVENT_HEADSHOT_ONLY: return "Headshot Only";
	case parazit::PARAZIT_EVENT_RANDOM_WEAPON: return "Random Weapon";
	case parazit::PARAZIT_EVENT_DOUBLE_XP: return "Double XP";
	default: return "Unknown";
	}
}
vmCvar_t		g_reflectFriendlyFire;
vmCvar_t		g_teamDamageRestriction;
vmCvar_t		g_teamDamageMinHits;
vmCvar_t		vote_voteBased;
vmCvar_t		vote_minPercent;
vmCvar_t        g_muteTime;
vmCvar_t        g_antiwarp;
vmCvar_t        g_antirush;
vmCvar_t        g_antirushTime;

// GeoIP Country Flags
vmCvar_t        g_countryflags;

vmCvar_t        sv_maxRate;

// Class specific
vmCvar_t		g_engineers;
vmCvar_t		g_soldiers;

vmCvar_t		g_medicSelfHealDelay;
vmCvar_t		g_medics;
vmCvar_t		g_classesMaxHP;

// Killing Sprees
vmCvar_t		g_killSpreeLevels;
vmCvar_t		g_loseSpreeLevels;

// Custom levels
vmCvar_t		g_levels_battlesense;
vmCvar_t		g_levels_covertops;
vmCvar_t		g_levels_engineer;
vmCvar_t		g_levels_fieldops;
vmCvar_t		g_levels_lightweapons;
vmCvar_t		g_levels_medic;
vmCvar_t		g_levels_soldier;
vmCvar_t		g_defaultSkills;

// Banners
vmCvar_t		g_bannerLocation;
vmCvar_t g_hudMessageMode;
vmCvar_t g_hudKillFeedPosition;
vmCvar_t g_hudKillFeedX;
vmCvar_t g_hudKillFeedY;
vmCvar_t g_hudKillFeedScale;
vmCvar_t g_hudKillFeedOpacity;
vmCvar_t g_hudKillFeedDuration;
vmCvar_t g_hudKillFeedMaxLines;
vmCvar_t g_hudKillFeedLineSpacing;
vmCvar_t g_hudKillFeedAlignment;
vmCvar_t g_hudKillFeedEnabled;
vmCvar_t g_hudObjectivePosition;
vmCvar_t g_hudObjectiveX;
vmCvar_t g_hudObjectiveY;
vmCvar_t g_hudObjectiveScale;
vmCvar_t g_hudObjectiveOpacity;
vmCvar_t g_hudObjectiveDuration;
vmCvar_t g_hudObjectiveMaxLines;
vmCvar_t g_hudObjectiveLineSpacing;
vmCvar_t g_hudObjectiveAlignment;
vmCvar_t g_hudObjectiveEnabled;
vmCvar_t g_hudCenterPrintPosition;
vmCvar_t g_hudCenterPrintX;
vmCvar_t g_hudCenterPrintY;
vmCvar_t g_hudCenterPrintScale;
vmCvar_t g_hudCenterPrintOpacity;
vmCvar_t g_hudCenterPrintDuration;
vmCvar_t g_hudCenterPrintMaxLines;
vmCvar_t g_hudCenterPrintLineSpacing;
vmCvar_t g_hudCenterPrintAlignment;
vmCvar_t g_hudCenterPrintEnabled;
vmCvar_t g_hudGameNotificationPosition;
vmCvar_t g_hudGameNotificationX;
vmCvar_t g_hudGameNotificationY;
vmCvar_t g_hudGameNotificationScale;
vmCvar_t g_hudGameNotificationOpacity;
vmCvar_t g_hudGameNotificationDuration;
vmCvar_t g_hudGameNotificationMaxLines;
vmCvar_t g_hudGameNotificationLineSpacing;
vmCvar_t g_hudGameNotificationAlignment;
vmCvar_t g_hudGameNotificationEnabled;
vmCvar_t g_hudChatPosition;
vmCvar_t g_hudChatX;
vmCvar_t g_hudChatY;
vmCvar_t g_hudChatScale;
vmCvar_t g_hudChatOpacity;
vmCvar_t g_hudChatDuration;
vmCvar_t g_hudChatMaxLines;
vmCvar_t g_hudChatLineSpacing;
vmCvar_t g_hudChatAlignment;
vmCvar_t g_hudChatEnabled;
vmCvar_t g_hudAnnouncementPosition;
vmCvar_t g_hudAnnouncementX;
vmCvar_t g_hudAnnouncementY;
vmCvar_t g_hudAnnouncementScale;
vmCvar_t g_hudAnnouncementOpacity;
vmCvar_t g_hudAnnouncementDuration;
vmCvar_t g_hudAnnouncementMaxLines;
vmCvar_t g_hudAnnouncementLineSpacing;
vmCvar_t g_hudAnnouncementAlignment;
vmCvar_t g_hudAnnouncementEnabled;
vmCvar_t g_hudPersonalKillPosition;
vmCvar_t g_hudPersonalKillX;
vmCvar_t g_hudPersonalKillY;
vmCvar_t g_hudPersonalKillScale;
vmCvar_t g_hudPersonalKillOpacity;
vmCvar_t g_hudPersonalKillDuration;
vmCvar_t g_hudPersonalKillMaxLines;
vmCvar_t g_hudPersonalKillLineSpacing;
vmCvar_t g_hudPersonalKillAlignment;
vmCvar_t g_hudPersonalKillEnabled;

std::string G_HudMessagePolicy() {
    std::string result = std::to_string(parazit::HudClamp(g_hudMessageMode.integer, 0, 2));
    const parazit::HudLayout layouts[] = {
        {g_hudKillFeedPosition.integer, g_hudKillFeedX.integer, g_hudKillFeedY.integer, g_hudKillFeedScale.integer, g_hudKillFeedOpacity.integer, g_hudKillFeedDuration.integer, g_hudKillFeedMaxLines.integer, g_hudKillFeedLineSpacing.integer, g_hudKillFeedAlignment.integer, g_hudKillFeedEnabled.integer},
        {g_hudObjectivePosition.integer, g_hudObjectiveX.integer, g_hudObjectiveY.integer, g_hudObjectiveScale.integer, g_hudObjectiveOpacity.integer, g_hudObjectiveDuration.integer, g_hudObjectiveMaxLines.integer, g_hudObjectiveLineSpacing.integer, g_hudObjectiveAlignment.integer, g_hudObjectiveEnabled.integer},
        {g_hudCenterPrintPosition.integer, g_hudCenterPrintX.integer, g_hudCenterPrintY.integer, g_hudCenterPrintScale.integer, g_hudCenterPrintOpacity.integer, g_hudCenterPrintDuration.integer, g_hudCenterPrintMaxLines.integer, g_hudCenterPrintLineSpacing.integer, g_hudCenterPrintAlignment.integer, g_hudCenterPrintEnabled.integer},
        {g_hudGameNotificationPosition.integer, g_hudGameNotificationX.integer, g_hudGameNotificationY.integer, g_hudGameNotificationScale.integer, g_hudGameNotificationOpacity.integer, g_hudGameNotificationDuration.integer, g_hudGameNotificationMaxLines.integer, g_hudGameNotificationLineSpacing.integer, g_hudGameNotificationAlignment.integer, g_hudGameNotificationEnabled.integer},
        {g_hudChatPosition.integer, g_hudChatX.integer, g_hudChatY.integer, g_hudChatScale.integer, g_hudChatOpacity.integer, g_hudChatDuration.integer, g_hudChatMaxLines.integer, g_hudChatLineSpacing.integer, g_hudChatAlignment.integer, g_hudChatEnabled.integer},
        {g_hudAnnouncementPosition.integer, g_hudAnnouncementX.integer, g_hudAnnouncementY.integer, g_hudAnnouncementScale.integer, g_hudAnnouncementOpacity.integer, g_hudAnnouncementDuration.integer, g_hudAnnouncementMaxLines.integer, g_hudAnnouncementLineSpacing.integer, g_hudAnnouncementAlignment.integer, g_hudAnnouncementEnabled.integer},
        {g_hudPersonalKillPosition.integer, g_hudPersonalKillX.integer, g_hudPersonalKillY.integer, g_hudPersonalKillScale.integer, g_hudPersonalKillOpacity.integer, g_hudPersonalKillDuration.integer, g_hudPersonalKillMaxLines.integer, g_hudPersonalKillLineSpacing.integer, g_hudPersonalKillAlignment.integer, g_hudPersonalKillEnabled.integer},
    };
    for (auto value : layouts) {
        value = parazit::NormalizeHudLayout(value);
        for (int field : {value.position, value.x, value.y, value.scale, value.opacity,
                          value.duration, value.maxLines, value.spacing, value.alignment, value.enabled}) {
            result += " " + std::to_string(field);
        }
    }
    return result;
}
bool G_CustomHudAnnouncement() {
    return g_hudMessageMode.integer > 0 && g_hudMessageMode.integer <= 2 &&
        (g_hudAnnouncementPosition.integer > 0 || !g_hudAnnouncementEnabled.integer);
}

vmCvar_t		g_bannerTime;
vmCvar_t		g_banners;

///////////////////////////////////////////////////////////////////////////////

// Warn
vmCvar_t        g_warnDecay;
vmCvar_t        g_warnMuteLevel;
vmCvar_t        g_warnBanLevel;

// Canister kicking
vmCvar_t        g_canisterKick;
vmCvar_t        g_canisterKickOwner;
vmCvar_t        g_canisterKickDistance;
vmCvar_t        g_parazitGrenadeKickCooldown;
vmCvar_t        g_parazitGrenadeThrowback;
vmCvar_t        g_parazitRevengeXP;

// Dual SMG
vmCvar_t        g_dualSMG;

// Pick any weapon
vmCvar_t        g_pickAnyWeapon;

// Damage weapons (shoot to destroy)
vmCvar_t        g_damageweapons;
vmCvar_t        g_missileSpeed;
vmCvar_t        g_rockets;

// Weapon scripts directory
vmCvar_t        g_weaponScriptsDir;

// New gameplay cvars
vmCvar_t        g_noAttackInvul;     // Lose spawn protection when attacking
vmCvar_t        g_spectatorNames;    // Spectators see names above players
vmCvar_t        g_teamChangeDelay;   // Minimum delay in ms before team change
vmCvar_t        g_revenge;           // Show "REVENGE!" and award 1XP
vmCvar_t        g_parazitBounty;
vmCvar_t        g_parazitBountyMinStreak;
vmCvar_t        g_parazitBountyXP;
vmCvar_t        g_parazitNemesis;
vmCvar_t        g_parazitNemesisKills;
vmCvar_t        g_parazitNemesisXP;
vmCvar_t        g_parazitMVP;
vmCvar_t        g_parazitPlayerReports;
vmCvar_t        g_parazitSuspiciousStats;
vmCvar_t        g_parazitEvidenceDashboard;
vmCvar_t        g_parazitBestKill;
vmCvar_t        g_parazitBestKillCriteria;
vmCvar_t        g_parazitFirstBlood;
vmCvar_t        g_parazitKillCam;
vmCvar_t        g_parazitMultiView;
vmCvar_t        g_parazitMultiViewAuto;
vmCvar_t        g_parazitObjectiveCam;
vmCvar_t        g_noReload;          // Unlimited ammo, clips auto-refill
vmCvar_t        g_noCharge;          // No charge usage
vmCvar_t        g_instantSpawn;      // Players respawn instantly
vmCvar_t        g_mapRecords;
vmCvar_t        g_instantJoinTeam;   // 1=instant spawn from spectator, 2=also from other team
vmCvar_t        g_spawnInvulNoClip;  // Players can pass through bodies during spawn invul

// Kill Assistance
vmCvar_t        g_killAssistances;   // Enable kill assistance XP and notifications

// Multi-Revive System
vmCvar_t        g_reviveSpreeOptions;// Bitflags for revive spree options
vmCvar_t        g_multiReviveTime;   // Max delay between revives for multi-revive

// Admin Chat
vmCvar_t        g_adminChat;         // Enable admin chat

// Missile Cameras
vmCvar_t        g_missileCams;       // Bitmask: 1=Panzer, 2=Mortar, 4=Rifle, 8=Grenade, 32=Artillery (16 reserved)

// Drop Objective / Drop Weapon
vmCvar_t        g_dropObj;           // Max times per life a player can drop the objective (0=disabled)
vmCvar_t        g_allowShareClip;
vmCvar_t        g_parazitAmmoDrop;
vmCvar_t        g_parazitAmmoDropLifetime;
vmCvar_t        g_parazitSandbags;
vmCvar_t        g_parazitTacticalPing;
vmCvar_t        g_parazitLastStand;
vmCvar_t        g_parazitLastStandDuration;
vmCvar_t        g_parazitBleeding;
vmCvar_t        g_parazitBleedMinDamage;
vmCvar_t        g_parazitBleedDamage;
vmCvar_t        g_parazitBleedInterval;
vmCvar_t        g_parazitBleedDuration;
vmCvar_t        g_parazitBleedMaxDuration;
vmCvar_t        g_parazitInjuries;
vmCvar_t        g_parazitArmInjury;
vmCvar_t        g_parazitLegInjury;
vmCvar_t        g_parazitInjuryMinDamage;
vmCvar_t        g_parazitInjuryDuration;
vmCvar_t        g_parazitInjuryMaxDuration;
vmCvar_t        g_parazitLegSpeedPenalty;
vmCvar_t        g_parazitArmSpreadPenalty;
vmCvar_t        g_parazitExplosionSlowdown;
vmCvar_t        g_parazitExplosionSlowMinDamage;
vmCvar_t        g_parazitExplosionSlowDuration;
vmCvar_t        g_parazitExplosionSlowMaxDuration;
vmCvar_t        g_parazitExplosionSlowPercent;
vmCvar_t        g_parazitShellShock;
vmCvar_t        g_parazitShellShockMinDamage;
vmCvar_t        g_parazitShellShockDuration;
vmCvar_t        g_parazitShellShockMaxDuration;
vmCvar_t        g_parazitShellShockIntensity;
vmCvar_t        g_parazitDynamicDeaths;
vmCvar_t        g_parazitWeaponMelee;
vmCvar_t        g_allowDropWeapon;   // Allow players to drop their primary weapon (0=disabled, 1=enabled)

// OS/Architecture support
vmCvar_t        g_oss;               // Supported OS/architecture bitflags for server browser

// PARAZIT 3.5.0 gameplay & performance settings
vmCvar_t        g_parazitAssistXP;
vmCvar_t        g_parazitKillstreakXP;
vmCvar_t        g_parazitKillstreakEvery;
vmCvar_t        g_parazitSquadBonus;
vmCvar_t        g_parazitSquadRadius;
vmCvar_t        g_parazitSquadXP;
vmCvar_t        g_parazitWeather;
vmCvar_t        g_parazitLMSAnnounce;
vmCvar_t        g_parazitLMSRewardXP;
vmCvar_t        g_parazitDestructibles;
vmCvar_t        g_parazitBalanceMinPlayers;
vmCvar_t        g_parazitBalanceUseElo;
vmCvar_t        g_parazitRotationUseRating;
vmCvar_t        g_parazitMapRating;
vmCvar_t        g_parazitPerfStats;
vmCvar_t        g_parazitFunnyBots;
vmCvar_t        g_parazitAIAssistant;
vmCvar_t        g_parazitAIOllama;
vmCvar_t        g_parazitAIOllamaModel;
vmCvar_t        g_parazitAIChat;
vmCvar_t        g_parazitAILlamaPort;
vmCvar_t        g_parazitFunnyBotAIChat;
vmCvar_t        g_parazitAIHud;
vmCvar_t        g_parazitAIHudDuration;
vmCvar_t        g_parazitAIHudFadeTime;
vmCvar_t        g_parazitAIHudScale;
vmCvar_t        g_parazitAILanguageDetection;
vmCvar_t        g_parazitAILanguageFallback;
vmCvar_t        g_parazitAILanguageMemory;
vmCvar_t        g_parazitAIProfanityMode;
vmCvar_t        g_parazitAIProfanityChance;
vmCvar_t        g_parazitAIProfanityScope;
vmCvar_t        g_parazitAIProfanityLevel;
vmCvar_t        g_parazitAIFullWords;
vmCvar_t        g_parazitAIAntiRepeat;
vmCvar_t        g_parazitAIAntiRepeatHistory;
vmCvar_t        g_parazitAIPlayerMemory;
vmCvar_t        g_parazitAIPlayerMemoryDays;
vmCvar_t        g_parazitAIPlayerMemoryEvents;
vmCvar_t        g_parazitAIRivalryMemory;
vmCvar_t        g_parazitAIWelcome;
vmCvar_t        g_parazitAIWelcomeNewPlayer;
vmCvar_t        g_parazitAIWelcomeReturningPlayer;
vmCvar_t        g_parazitAIWelcomeProfanity;
vmCvar_t        g_parazitAIWelcomeUseMemory;
vmCvar_t        g_parazitAIWelcomeColoredName;
vmCvar_t        g_parazitAIWelcomeAutoLanguage;
vmCvar_t        g_parazitAIWelcomeGeoIP;
vmCvar_t        g_parazitAIWelcomeLanguageFallback;
vmCvar_t        g_parazitAIWelcomeCooldown;
vmCvar_t        g_parazitAIWelcomeDelay;
vmCvar_t        g_parazitAIStyle;
vmCvar_t        g_parazitAIPersonalities;
vmCvar_t        g_parazitAIPersonalityRandomizer;
vmCvar_t        g_parazitAIEmotionalVoice;
vmCvar_t        g_parazitAISarcasm;
vmCvar_t        g_parazitAIRageMode;
vmCvar_t        g_parazitAIFriendlyMode;
vmCvar_t        g_parazitAILoadProtection;
vmCvar_t        g_parazitAIInstantAnswers;
vmCvar_t        g_parazitAIEventRevenge;
vmCvar_t        g_parazitAIEventCamperHunter;
vmCvar_t        g_parazitAIEventNoobDetector;
vmCvar_t        g_parazitAIEventLuckyKill;
vmCvar_t        g_parazitAIEventBetrayal;
vmCvar_t        g_parazitAIEventRageQuit;
vmCvar_t        g_parazitAIEventCelebration;
vmCvar_t        g_parazitAIEventSoundReaction;
vmCvar_t        g_parazitAIEventChance;
vmCvar_t        g_parazitAIEventCooldown;
vmCvar_t        g_parazitAICommentatorLive;
vmCvar_t        g_parazitAICommentatorHype;
vmCvar_t        g_parazitAICommentatorFails;
vmCvar_t        g_parazitAICommentatorComeback;
vmCvar_t        g_parazitAICommentatorPotm;
vmCvar_t        g_parazitAICommentatorSummary;
vmCvar_t        g_parazitAICommentatorCooldown;
vmCvar_t        g_parazitAIHumanGameplay;
vmCvar_t        g_parazitAITacticalCommander;
vmCvar_t        g_parazitAINaturalChat;
vmCvar_t        g_parazitAIRecognition;
vmCvar_t        g_parazitAIArguments;
vmCvar_t        g_parazitAIDynamicSound;
vmCvar_t        g_parazitAICommentator;
vmCvar_t        g_parazitAIIntermission;
vmCvar_t        g_parazitAIHumanReactions;
vmCvar_t        g_parazitAILearning;
vmCvar_t        g_parazitAIChallenges;
vmCvar_t        g_parazitAIHabits;
vmCvar_t        g_parazitAIPersonalityEvolution;
vmCvar_t        g_parazitAIProfile;
vmCvar_t        g_parazitAIAdmin;
vmCvar_t        g_parazitAIStory;
vmCvar_t        g_parazitFunnyBotChance;
vmCvar_t        g_parazitFunnyBotInterval;
vmCvar_t        g_parazitFunnyBotLanguage;
vmCvar_t        g_parazitFunnyBotProfanity;
vmCvar_t        g_parazitFunnyBotProfanityChance;
vmCvar_t        g_parazitFunnyBotRotation;
vmCvar_t        g_parazitFunnyBotNoRepeat;
vmCvar_t        g_parazitFunnyBotPersonality;
vmCvar_t        g_parazitFunnyBotMemory;
vmCvar_t        g_parazitFunnyBotEmotions;
vmCvar_t        g_parazitFunnyBotConversation;
vmCvar_t        g_parazitFunnyBotConversationChance;
vmCvar_t        g_parazitFunnyBotConversationDelay;
vmCvar_t        g_parazitFunnyBotNames;
vmCvar_t        g_parazitFunnyBotChatColors;
vmCvar_t        g_parazitFunnyBotCommands;
vmCvar_t        g_parazitFunnyBotCommandChance;
vmCvar_t        g_parazitFunnyBotCommandInterval;
vmCvar_t        g_parazitFunnyBotSounds;
vmCvar_t        g_parazitFunnyBotSoundChance;
vmCvar_t        g_parazitFunnyBotSoundInterval;
vmCvar_t        g_parazitFunnyBotPlayDead;
vmCvar_t        g_parazitFunnyBotPlayDeadChance;
vmCvar_t        g_parazitFunnyBotGlobalInterval;
vmCvar_t        g_parazitFunnyBotMaxMessagesPerMinute;
vmCvar_t        g_parazitFunnyBotDebug;
vmCvar_t        g_parazitFunnyBotState;

// PARAZIT 3.6.0 competitive & progression settings
vmCvar_t        g_parazitSeasonDays;
vmCvar_t        g_parazitRanked;
vmCvar_t        g_parazitEloK;
vmCvar_t        g_parazitClans;
vmCvar_t        g_parazitDailyReward;
vmCvar_t        g_parazitWeeklyReward;

// PARAZIT 3.7.0 server management & online services settings
vmCvar_t        g_parazitEventLog;
vmCvar_t        g_parazitAuditLog;
vmCvar_t        g_parazitDiscordEvents;
vmCvar_t        g_parazitDiscordMaxRetries;
vmCvar_t        g_parazitDiscordRateLimitMs;
vmCvar_t        g_parazitDownloadFpsCap;
vmCvar_t        g_parazitDiscordPrefix;
vmCvar_t        g_parazitDiscordThreadName;
vmCvar_t        g_parazitDiscordWebhook;

/*********************
* End Parazit Cvars   *
*********************/

cvarTable_t		gameCvarTable[] = {
    // Parazit CVARS
    { NULL, "g_parazit_title",       PARAZIT_title,       CVAR_ROM },
    { NULL, "g_parazit_buildTarget", PARAZIT_buildTarget, CVAR_ROM },
    { NULL, "g_parazit_repoLCDate",  PARAZIT_repoLCDate,  CVAR_ROM },
    { NULL, "g_parazit_repoLCRev",   PARAZIT_repoLCRev,   CVAR_ROM },
    { NULL, "g_parazit_repoUUID",    PARAZIT_repoUUID,    CVAR_ROM },

    { &sv_uptime,      "sv_uptime",      ""  , CVAR_ROM },
    { &sv_uptimeStamp, "sv_uptimeStamp", "-1", CVAR_ROM },

	{ &g_moverScale,		"g_moverScale",			"1.0",		CVAR_ARCHIVE },
	{ &g_privateMessages,	"g_privateMessages",	"0",		CVAR_ARCHIVE },
	{ &g_playDead,			"g_playDead",			"0",		CVAR_ARCHIVE },
	{ &g_dragCorpse,		"g_dragCorpse",			"0",		CVAR_ARCHIVE },
	{ &g_shove,				"g_shove",				"0",		CVAR_ARCHIVE },
	{ &g_classChange,		"g_classChange",		"0",		CVAR_ARCHIVE },
	{ &team_maxArtillery,	"team_maxArtillery",	"6",		CVAR_ARCHIVE | CVAR_PARAZITINFO },
	{ &g_artilleryHints,	"g_artilleryHints",		"1",		CVAR_ARCHIVE },
	{ &g_xpSave,			"g_xpSave",				"0",		CVAR_ARCHIVE | CVAR_LATCH },
	{ &g_xpSaveTimeout,		"g_xpSaveTimeout",		"1h",		CVAR_ARCHIVE },
	{ &g_xpMax,				"g_xpMax",				"0",		CVAR_ARCHIVE },
	{ &g_xpCap,				"g_xpCap",				"0",		CVAR_ARCHIVE },
	{ &g_ammoRechargeTime,	"g_ammoRechargeTime",	"60000",	CVAR_ARCHIVE },
	{ &g_healthRechargeTime,"g_healthRechargeTime",	"10000",	CVAR_ARCHIVE },
	{ &g_packDistance,		"g_packDistance",		"1",		CVAR_ARCHIVE },
	{ &g_customVotes, "g_customVotes", "", CVAR_ARCHIVE },
	{ &g_packLifetime, "g_packLifetime", "30", CVAR_ARCHIVE },
	{ &g_airstrikeCooldown, "g_airstrikeCooldown", "0", CVAR_ARCHIVE },
	{ &g_artilleryCooldown, "g_artilleryCooldown", "0", CVAR_ARCHIVE },
	{ &g_dropHealth,		"g_dropHealth",			"0",		CVAR_ARCHIVE },
	{ &g_dropAmmo,			"g_dropAmmo",			"0",		CVAR_ARCHIVE },
	{ &g_saveCampaignStats,	"g_saveCampaignStats",	"1",		CVAR_ARCHIVE },
	{ &g_intermissionTime,	"g_intermissionTime",	"60",		0 },
	{ &g_intermissionReadyPercent, "g_intermissionReadyPercent", "100", 0 },
	{ &g_spectator,			"g_spectator",			"0",		CVAR_ARCHIVE },
	{ &g_spawnInvul,		"g_spawnInvul",			"3",		CVAR_ARCHIVE },
	{ &g_shoveNoZ,			"g_shoveNoZ",			"0",		CVAR_ARCHIVE },
	{ &g_mapConfigs,		"g_mapConfigs",			"",			CVAR_ARCHIVE },
	{ &g_slashKill,			"g_slashKill",			"0",		CVAR_ARCHIVE },
	{ &g_fear,				"g_fear",				"0",		CVAR_ARCHIVE },
	{ &g_reflectFriendlyFire,"g_reflectFriendlyFire","100",		CVAR_ARCHIVE },
	{ &g_teamDamageRestriction,"g_teamDamageRestriction","0",	0 },
	{ &g_teamDamageMinHits,	"g_teamDamageMinHits",	"6",		0 },
	{ &vote_voteBased,		"vote_voteBased",		"0",		0 },
	{ &vote_minPercent,		"vote_minPercent",		"0",		0 },

	{ &g_censor,			"g_censor",				"0",		0 },
	{ &g_censorPenalty,		"g_censorPenalty",		"0",		0 },

	{ &g_watermark,			"g_watermark",			"parazit",	CVAR_ARCHIVE },
	{ &g_watermarkFadeAfter,"g_watermarkFadeAfter",	"60",		CVAR_ARCHIVE },
	{ &g_watermarkFadeTime,	"g_watermarkFadeTime",	"60",		CVAR_ARCHIVE },
	{ &g_goomba,			"g_goomba",				"0",		CVAR_ARCHIVE },
	{ &g_headshot,			"g_headshot",			"0",		CVAR_ARCHIVE },
	{ &g_shortcuts,			"g_shortcuts",			"1",		CVAR_ARCHIVE },
	{ &g_campaignFile,		"g_campaignFile",		"",			0 },
	{ &g_truePing,			"g_truePing",			"1",		0 },
	{ &sv_fps,				"sv_fps",				"20",		CVAR_SYSTEMINFO | CVAR_ARCHIVE },
	{ &g_shoutcastpassword,	"g_shoutcastpassword",	"",			0 },
	{ &g_autoShoutcaster, "g_autoShoutcaster", "", 0 },
	{ &g_autoReferee, "g_autoReferee", "", 0 },
	{ &g_damagexp,			"g_damagexp",			"0",		0 },
	{ &g_mapScriptDirectory,"g_mapScriptDirectory",	"",			0 },
	{ &g_logOptions,		"g_logOptions",			"0",		0 },
	{ &g_userConfig,		"g_userConfig",			"parazit.db",	CVAR_ARCHIVE },
    { &g_parazitRandomEvents, "g_parazitRandomEvents", "0", CVAR_ARCHIVE },
    { &g_parazitRandomEventInterval, "g_parazitRandomEventInterval", "180", CVAR_ARCHIVE },
    { &g_parazitRandomEventDuration, "g_parazitRandomEventDuration", "30", CVAR_ARCHIVE },
    { &g_parazitRandomEventTypes, "g_parazitRandomEventTypes", "1023", CVAR_ARCHIVE },
    { &g_muteTime,          "g_muteTime",           "0",        0 },
    { &g_antiwarp,          "g_antiwarp",           "1",        0 },
    { &g_antirush,          "g_antirush",           "0",        CVAR_ARCHIVE },
    { &g_antirushTime,      "g_antirushTime",       "30",       CVAR_ARCHIVE },
    { &g_countryflags,      "g_countryflags",       "1",        CVAR_ARCHIVE },

    { &sv_maxRate,          "sv_maxRate",           "90000",    CVAR_SYSTEMINFO | CVAR_ARCHIVE },

	// Class specific
	{ &g_engineers,			"g_engineers",			"0",		CVAR_ARCHIVE },
	{ &g_soldiers,			"g_soldiers",			"0",		CVAR_ARCHIVE },

    { &g_medicSelfHealDelay, "g_medicSelfHealDelay", "0",       CVAR_ARCHIVE },
    { &g_medics,             "g_medics",             "0",       CVAR_ARCHIVE },
    { &g_classesMaxHP,       "g_classesMaxHP",       "0 0 0 0 0", CVAR_ARCHIVE },

	// Custom Levels
	{ &g_levels_battlesense,"g_levels_battlesense",	"",			CVAR_ARCHIVE },
	{ &g_levels_covertops,	"g_levels_covertops",	"",			CVAR_ARCHIVE },
	{ &g_levels_engineer,	"g_levels_engineer",	"",			CVAR_ARCHIVE },
	{ &g_levels_fieldops,	"g_levels_fieldops",	"",			CVAR_ARCHIVE },
	{ &g_levels_lightweapons,"g_levels_lightweapons","",		CVAR_ARCHIVE },
	{ &g_levels_medic,		"g_levels_medic",		"",			CVAR_ARCHIVE },
	{ &g_levels_soldier,	"g_levels_soldier",		"",			CVAR_ARCHIVE },
	{ &g_defaultSkills,		"g_defaultSkills",		"",			CVAR_ARCHIVE },

	// Killing Sprees
	{ &g_killingSpree,		"g_killingSpree",		"0",		CVAR_LATCH },
	{ &g_killSpreeLevels,	"g_killSpreeLevels",	"",			0 },
	{ &g_loseSpreeLevels,	"g_loseSpreeLevels",	"",			0 },

	// Banners
	{ &g_bannerTime,		"g_bannerTime",			"5",		CVAR_ARCHIVE },
	{ &g_bannerLocation,	"g_bannerLocation",		"0",		CVAR_ARCHIVE },
    { &g_hudMessageMode, "g_hudMessageMode", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedPosition, "g_hudKillFeedPosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedX, "g_hudKillFeedX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedY, "g_hudKillFeedY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedScale, "g_hudKillFeedScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedOpacity, "g_hudKillFeedOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedDuration, "g_hudKillFeedDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedMaxLines, "g_hudKillFeedMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedLineSpacing, "g_hudKillFeedLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedAlignment, "g_hudKillFeedAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudKillFeedEnabled, "g_hudKillFeedEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectivePosition, "g_hudObjectivePosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveX, "g_hudObjectiveX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveY, "g_hudObjectiveY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveScale, "g_hudObjectiveScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveOpacity, "g_hudObjectiveOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveDuration, "g_hudObjectiveDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveMaxLines, "g_hudObjectiveMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveLineSpacing, "g_hudObjectiveLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveAlignment, "g_hudObjectiveAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudObjectiveEnabled, "g_hudObjectiveEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintPosition, "g_hudCenterPrintPosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintX, "g_hudCenterPrintX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintY, "g_hudCenterPrintY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintScale, "g_hudCenterPrintScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintOpacity, "g_hudCenterPrintOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintDuration, "g_hudCenterPrintDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintMaxLines, "g_hudCenterPrintMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintLineSpacing, "g_hudCenterPrintLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintAlignment, "g_hudCenterPrintAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudCenterPrintEnabled, "g_hudCenterPrintEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationPosition, "g_hudGameNotificationPosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationX, "g_hudGameNotificationX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationY, "g_hudGameNotificationY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationScale, "g_hudGameNotificationScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationOpacity, "g_hudGameNotificationOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationDuration, "g_hudGameNotificationDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationMaxLines, "g_hudGameNotificationMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationLineSpacing, "g_hudGameNotificationLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationAlignment, "g_hudGameNotificationAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudGameNotificationEnabled, "g_hudGameNotificationEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatPosition, "g_hudChatPosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatX, "g_hudChatX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatY, "g_hudChatY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatScale, "g_hudChatScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatOpacity, "g_hudChatOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatDuration, "g_hudChatDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatMaxLines, "g_hudChatMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatLineSpacing, "g_hudChatLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatAlignment, "g_hudChatAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudChatEnabled, "g_hudChatEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementPosition, "g_hudAnnouncementPosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementX, "g_hudAnnouncementX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementY, "g_hudAnnouncementY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementScale, "g_hudAnnouncementScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementOpacity, "g_hudAnnouncementOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementDuration, "g_hudAnnouncementDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementMaxLines, "g_hudAnnouncementMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementLineSpacing, "g_hudAnnouncementLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementAlignment, "g_hudAnnouncementAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudAnnouncementEnabled, "g_hudAnnouncementEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillPosition, "g_hudPersonalKillPosition", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillX, "g_hudPersonalKillX", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillY, "g_hudPersonalKillY", "50", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillScale, "g_hudPersonalKillScale", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillOpacity, "g_hudPersonalKillOpacity", "100", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillDuration, "g_hudPersonalKillDuration", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillMaxLines, "g_hudPersonalKillMaxLines", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillLineSpacing, "g_hudPersonalKillLineSpacing", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillAlignment, "g_hudPersonalKillAlignment", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_hudPersonalKillEnabled, "g_hudPersonalKillEnabled", "1", CVAR_ARCHIVE | CVAR_PARAZITINFO },

	{ &g_banners,			"g_banners",			"0",		CVAR_ARCHIVE },

    // Warn
    { &g_warnDecay,         "g_warnDecay",          "1",        0 },
    { &g_warnMuteLevel,     "g_warnMuteLevel",      "50",       0 },
    { &g_warnBanLevel,      "g_warnBanLevel",       "100",      0 },

    // Canister kicking
    { &g_canisterKick,          "g_canisterKick",           "0",        CVAR_ARCHIVE },
    { &g_canisterKickOwner,     "g_canisterKickOwner",      "0",        CVAR_ARCHIVE },
    { &g_canisterKickDistance,  "g_canisterKickDistance",   "250",      CVAR_ARCHIVE },

    // Dual SMG
    { &g_dualSMG,           "g_dualSMG",            "0",        CVAR_ARCHIVE },

    // Pick any weapon
    { &g_pickAnyWeapon,     "g_pickAnyWeapon",      "0",        CVAR_ARCHIVE },

    // Damage weapons (shoot to destroy)
    { &g_damageweapons,     "g_damageweapons",      "0",        CVAR_ARCHIVE },
    { &g_missileSpeed,      "g_missileSpeed",       "0",        CVAR_ARCHIVE },
    { &g_rockets,           "g_rockets",            "0",        CVAR_ARCHIVE },

    // Clients need the directory in SERVERINFO to load matching weapon media.
    { &g_weaponScriptsDir,  "g_weaponScriptsDir",   "",         CVAR_ARCHIVE | CVAR_SERVERINFO | CVAR_LATCH },

    // New gameplay cvars
    { &g_noAttackInvul,     "g_noAttackInvul",      "0",        CVAR_ARCHIVE },
    { &g_spectatorNames,    "g_spectatorNames",     "1",        CVAR_ARCHIVE | CVAR_SERVERINFO },
    { &g_teamChangeDelay,   "g_teamChangeDelay",    "0",        CVAR_ARCHIVE },
    { &g_revenge,           "g_revenge",            "0",        CVAR_ARCHIVE },
    { &g_parazitBounty,     "g_parazitBounty",      "0",        CVAR_ARCHIVE },
    { &g_parazitBountyMinStreak, "g_parazitBountyMinStreak", "5", CVAR_ARCHIVE },
    { &g_parazitGrenadeKickCooldown, "g_parazitGrenadeKickCooldown", "500", CVAR_ARCHIVE },
    { &g_parazitGrenadeThrowback, "g_parazitGrenadeThrowback", "0", CVAR_ARCHIVE },
    { &g_parazitRevengeXP, "g_parazitRevengeXP", "1", CVAR_ARCHIVE },
    { &g_parazitBountyXP,   "g_parazitBountyXP",    "5",        CVAR_ARCHIVE },
    { &g_parazitNemesis,    "g_parazitNemesis",     "0",        CVAR_ARCHIVE },
    { &g_parazitNemesisKills, "g_parazitNemesisKills", "3",     CVAR_ARCHIVE },
    { &g_parazitNemesisXP,  "g_parazitNemesisXP",   "2",        CVAR_ARCHIVE },
    { &g_parazitMVP,        "g_parazitMVP",         "0",        CVAR_ARCHIVE },
    { &g_parazitPlayerReports, "g_parazitPlayerReports", "0", CVAR_ARCHIVE },
    { &g_parazitSuspiciousStats, "g_parazitSuspiciousStats", "0", CVAR_ARCHIVE },
    { &g_parazitEvidenceDashboard, "g_parazitEvidenceDashboard", "0", CVAR_ARCHIVE },
    { &g_parazitBestKill,   "g_parazitBestKill",    "0",        CVAR_ARCHIVE },
    { &g_parazitBestKillCriteria, "g_parazitBestKillCriteria", "3", CVAR_ARCHIVE },
    { &g_parazitFirstBlood, "g_parazitFirstBlood",  "0",        CVAR_ARCHIVE },
    { &g_parazitKillCam,    "g_parazitKillCam",     "1",        CVAR_ARCHIVE },
    { &g_parazitMultiView, "g_parazitMultiView", "0", CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_parazitMultiViewAuto, "g_parazitMultiViewAuto", "0", CVAR_ARCHIVE },
    { &g_parazitObjectiveCam, "g_parazitObjectiveCam", "1",     CVAR_ARCHIVE | CVAR_PARAZITINFO },
    // g_noReload/g_noCharge synced via PARAZITINFO - both gameCvarTable and static.cpp need CVAR_PARAZITINFO
    { &g_noReload,          "g_noReload",           "0",        CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_noCharge,          "g_noCharge",           "0",        CVAR_ARCHIVE | CVAR_PARAZITINFO },
    { &g_instantSpawn,      "g_instantSpawn",       "0",        CVAR_ARCHIVE },
    { &g_mapRecords,        "g_mapRecords",        "1",        CVAR_ARCHIVE },
    { &g_instantJoinTeam,   "g_instantJoinTeam",    "0",        CVAR_ARCHIVE },
    { &g_spawnInvulNoClip,  "g_spawnInvulNoClip",   "0",        CVAR_ARCHIVE | CVAR_PARAZITINFO },

    // Kill Assistance
    { &g_killAssistances,   "g_killAssistances",    "1",        CVAR_ARCHIVE },

    // Multi-Revive System
    { &g_reviveSpreeOptions,"g_reviveSpreeOptions", "1",        CVAR_ARCHIVE },
    { &g_multiReviveTime,   "g_multiReviveTime",    "2000",     CVAR_ARCHIVE },

    // Admin Chat
    { &g_adminChat,         "g_adminChat",          "1",        CVAR_ARCHIVE },

    // Missile Cameras
    { &g_missileCams,       "g_missileCams",        "47",       CVAR_ARCHIVE | CVAR_PARAZITINFO },

    // Drop Objective / Drop Weapon
    { &g_dropObj,           "g_dropObj",            "0",        CVAR_ARCHIVE },
    { &g_allowDropWeapon,   "g_allowDropWeapon",    "0",        CVAR_ARCHIVE },
    { &g_allowShareClip,    "g_allowShareClip",     "1",        CVAR_ARCHIVE },
    { &g_parazitAmmoDrop, "g_parazitAmmoDrop", "0", CVAR_ARCHIVE },
    { &g_parazitAmmoDropLifetime, "g_parazitAmmoDropLifetime", "15", CVAR_ARCHIVE },

    // PARAZIT 3.5.0 gameplay and performance (all disabled by default)
    { &g_parazitAssistXP, "g_parazitAssistXP", "0", CVAR_ARCHIVE },
    { &g_parazitKillstreakXP, "g_parazitKillstreakXP", "0", CVAR_ARCHIVE },
    { &g_parazitKillstreakEvery, "g_parazitKillstreakEvery", "5", CVAR_ARCHIVE },
    { &g_parazitSquadBonus, "g_parazitSquadBonus", "0", CVAR_ARCHIVE },
    { &g_parazitSquadRadius, "g_parazitSquadRadius", "512", CVAR_ARCHIVE },
    { &g_parazitSquadXP, "g_parazitSquadXP", "2", CVAR_ARCHIVE },
    { &g_parazitWeather, "g_parazitWeather", "0", CVAR_ARCHIVE },
    { &g_parazitLMSAnnounce, "g_parazitLMSAnnounce", "0", CVAR_ARCHIVE },
    { &g_parazitLMSRewardXP, "g_parazitLMSRewardXP", "5", CVAR_ARCHIVE },
    { &g_parazitDestructibles, "g_parazitDestructibles", "0", CVAR_ARCHIVE },
    { &g_parazitBalanceMinPlayers, "g_parazitBalanceMinPlayers", "2", CVAR_ARCHIVE },
    { &g_parazitBalanceUseElo, "g_parazitBalanceUseElo", "0", CVAR_ARCHIVE },
    { &g_parazitRotationUseRating, "g_parazitRotationUseRating", "0", CVAR_ARCHIVE },
    { &g_parazitMapRating, "g_parazitMapRating", "0", CVAR_ARCHIVE },
    { &g_parazitPerfStats, "g_parazitPerfStats", "0", CVAR_ARCHIVE },
    { &g_parazitFunnyBots, "g_parazitFunnyBots", "0", CVAR_ARCHIVE },
    { &g_parazitAIAssistant, "g_parazitAIAssistant", "0", CVAR_ARCHIVE | CVAR_LATCH },
    { &g_parazitAIOllama, "g_parazitAIOllama", "0", CVAR_ARCHIVE | CVAR_LATCH },
    { &g_parazitAIOllamaModel, "g_parazitAIOllamaModel", "", CVAR_ARCHIVE | CVAR_LATCH },
    { &g_parazitAIChat, "g_parazitAIChat", "0", CVAR_ARCHIVE | CVAR_LATCH },
    { &g_parazitAILlamaPort, "g_parazitAILlamaPort", "8089", CVAR_ARCHIVE | CVAR_LATCH },
    { &g_parazitFunnyBotAIChat, "g_parazitFunnyBotAIChat", "0", CVAR_ARCHIVE },
    { &g_parazitAIHud, "g_parazitAIHud", "0", CVAR_ARCHIVE },
    { &g_parazitAIHudDuration, "g_parazitAIHudDuration", "60", CVAR_ARCHIVE },
    { &g_parazitAIHudFadeTime, "g_parazitAIHudFadeTime", "1000", CVAR_ARCHIVE },
    { &g_parazitAIHudScale, "g_parazitAIHudScale", "0.70", CVAR_ARCHIVE },
    { &g_parazitAILanguageDetection, "g_parazitAILanguageDetection", "1", CVAR_ARCHIVE },
    { &g_parazitAILanguageFallback, "g_parazitAILanguageFallback", "2", CVAR_ARCHIVE },
    { &g_parazitAILanguageMemory, "g_parazitAILanguageMemory", "1", CVAR_ARCHIVE },
    { &g_parazitAIProfanityMode, "g_parazitAIProfanityMode", "0", CVAR_ARCHIVE },
    { &g_parazitAIProfanityChance, "g_parazitAIProfanityChance", "100", CVAR_ARCHIVE },
    { &g_parazitAIProfanityScope, "g_parazitAIProfanityScope", "127", CVAR_ARCHIVE },
    { &g_parazitAIProfanityLevel, "g_parazitAIProfanityLevel", "-1", CVAR_ARCHIVE },
    { &g_parazitAIFullWords, "g_parazitAIFullWords", "1", CVAR_ARCHIVE },
    { &g_parazitAIAntiRepeat, "g_parazitAIAntiRepeat", "1", CVAR_ARCHIVE },
    { &g_parazitAIAntiRepeatHistory, "g_parazitAIAntiRepeatHistory", "200", CVAR_ARCHIVE },
    { &g_parazitAIPlayerMemory, "g_parazitAIPlayerMemory", "1", CVAR_ARCHIVE },
    { &g_parazitAIPlayerMemoryDays, "g_parazitAIPlayerMemoryDays", "30", CVAR_ARCHIVE },
    { &g_parazitAIPlayerMemoryEvents, "g_parazitAIPlayerMemoryEvents", "16", CVAR_ARCHIVE },
    { &g_parazitAIRivalryMemory, "g_parazitAIRivalryMemory", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcome, "g_parazitAIWelcome", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeNewPlayer, "g_parazitAIWelcomeNewPlayer", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeReturningPlayer, "g_parazitAIWelcomeReturningPlayer", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeProfanity, "g_parazitAIWelcomeProfanity", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeUseMemory, "g_parazitAIWelcomeUseMemory", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeColoredName, "g_parazitAIWelcomeColoredName", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeAutoLanguage, "g_parazitAIWelcomeAutoLanguage", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeGeoIP, "g_parazitAIWelcomeGeoIP", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeLanguageFallback, "g_parazitAIWelcomeLanguageFallback", "1", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeCooldown, "g_parazitAIWelcomeCooldown", "120", CVAR_ARCHIVE },
    { &g_parazitAIWelcomeDelay, "g_parazitAIWelcomeDelay", "3000", CVAR_ARCHIVE },
    { &g_parazitAIStyle, "g_parazitAIStyle", "0", CVAR_ARCHIVE },
    { &g_parazitAIPersonalities, "g_parazitAIPersonalities", "0", CVAR_ARCHIVE },
    { &g_parazitAIPersonalityRandomizer, "g_parazitAIPersonalityRandomizer", "0", CVAR_ARCHIVE },
    { &g_parazitAIEmotionalVoice, "g_parazitAIEmotionalVoice", "0", CVAR_ARCHIVE },
    { &g_parazitAISarcasm, "g_parazitAISarcasm", "0", CVAR_ARCHIVE },
    { &g_parazitAIRageMode, "g_parazitAIRageMode", "0", CVAR_ARCHIVE },
    { &g_parazitAIFriendlyMode, "g_parazitAIFriendlyMode", "0", CVAR_ARCHIVE },
    { &g_parazitAILoadProtection, "g_parazitAILoadProtection", "1", CVAR_ARCHIVE },
    { &g_parazitAIInstantAnswers, "g_parazitAIInstantAnswers", "1", CVAR_ARCHIVE },
    { &g_parazitAIEventRevenge, "g_parazitAIEventRevenge", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventCamperHunter, "g_parazitAIEventCamperHunter", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventNoobDetector, "g_parazitAIEventNoobDetector", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventLuckyKill, "g_parazitAIEventLuckyKill", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventBetrayal, "g_parazitAIEventBetrayal", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventRageQuit, "g_parazitAIEventRageQuit", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventCelebration, "g_parazitAIEventCelebration", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventSoundReaction, "g_parazitAIEventSoundReaction", "0", CVAR_ARCHIVE },
    { &g_parazitAIEventChance, "g_parazitAIEventChance", "25", CVAR_ARCHIVE },
    { &g_parazitAIEventCooldown, "g_parazitAIEventCooldown", "15000", CVAR_ARCHIVE },
    { &g_parazitAICommentatorLive, "g_parazitAICommentatorLive", "0", CVAR_ARCHIVE },
    { &g_parazitAICommentatorHype, "g_parazitAICommentatorHype", "1", CVAR_ARCHIVE },
    { &g_parazitAICommentatorFails, "g_parazitAICommentatorFails", "1", CVAR_ARCHIVE },
    { &g_parazitAICommentatorComeback, "g_parazitAICommentatorComeback", "1", CVAR_ARCHIVE },
    { &g_parazitAICommentatorPotm, "g_parazitAICommentatorPotm", "1", CVAR_ARCHIVE },
    { &g_parazitAICommentatorSummary, "g_parazitAICommentatorSummary", "1", CVAR_ARCHIVE },
    { &g_parazitAICommentatorCooldown, "g_parazitAICommentatorCooldown", "8000", CVAR_ARCHIVE },
    { NULL, "parazit_aiAssistant", "0", CVAR_SERVERINFO | CVAR_ROM },
    { NULL, "parazit_aiHud", "0 0 0 -1 700", CVAR_SERVERINFO | CVAR_ROM },
    { &g_parazitAIHumanGameplay, "g_parazitAIHumanGameplay", "0", CVAR_ARCHIVE },
    { &g_parazitAITacticalCommander, "g_parazitAITacticalCommander", "0", CVAR_ARCHIVE },
    { &g_parazitAINaturalChat, "g_parazitAINaturalChat", "0", CVAR_ARCHIVE },
    { &g_parazitAIRecognition, "g_parazitAIRecognition", "0", CVAR_ARCHIVE },
    { &g_parazitAIArguments, "g_parazitAIArguments", "0", CVAR_ARCHIVE },
    { &g_parazitAIDynamicSound, "g_parazitAIDynamicSound", "0", CVAR_ARCHIVE },
    { &g_parazitAICommentator, "g_parazitAICommentator", "0", CVAR_ARCHIVE },
    { &g_parazitAIIntermission, "g_parazitAIIntermission", "0", CVAR_ARCHIVE },
    { &g_parazitAIHumanReactions, "g_parazitAIHumanReactions", "0", CVAR_ARCHIVE },
    { &g_parazitAILearning, "g_parazitAILearning", "0", CVAR_ARCHIVE },
    { &g_parazitAIChallenges, "g_parazitAIChallenges", "0", CVAR_ARCHIVE },
    { &g_parazitAIHabits, "g_parazitAIHabits", "0", CVAR_ARCHIVE },
    { &g_parazitAIPersonalityEvolution, "g_parazitAIPersonalityEvolution", "0", CVAR_ARCHIVE },
    { &g_parazitAIProfile, "g_parazitAIProfile", "0", CVAR_ARCHIVE },
    { &g_parazitAIAdmin, "g_parazitAIAdmin", "0", CVAR_ARCHIVE },
    { &g_parazitAIStory, "g_parazitAIStory", "0", CVAR_ARCHIVE },
    { &g_parazitFunnyBotChance, "g_parazitFunnyBotChance", "25", CVAR_ARCHIVE },
    { &g_parazitFunnyBotInterval, "g_parazitFunnyBotInterval", "20000", CVAR_ARCHIVE },
    { &g_parazitFunnyBotLanguage, "g_parazitFunnyBotLanguage", "5", CVAR_ARCHIVE },
    { &g_parazitFunnyBotProfanity, "g_parazitFunnyBotProfanity", "3", CVAR_ARCHIVE },
    { &g_parazitFunnyBotProfanityChance, "g_parazitFunnyBotProfanityChance", "50", CVAR_ARCHIVE },
    { &g_parazitFunnyBotRotation, "g_parazitFunnyBotRotation", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotNoRepeat, "g_parazitFunnyBotNoRepeat", "50", CVAR_ARCHIVE },
    { &g_parazitFunnyBotPersonality, "g_parazitFunnyBotPersonality", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotMemory, "g_parazitFunnyBotMemory", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotEmotions, "g_parazitFunnyBotEmotions", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotConversation, "g_parazitFunnyBotConversation", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotConversationChance, "g_parazitFunnyBotConversationChance", "15", CVAR_ARCHIVE },
    { &g_parazitFunnyBotConversationDelay, "g_parazitFunnyBotConversationDelay", "2500", CVAR_ARCHIVE },
    { &g_parazitFunnyBotNames, "g_parazitFunnyBotNames", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotChatColors, "g_parazitFunnyBotChatColors", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotCommands, "g_parazitFunnyBotCommands", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotCommandChance, "g_parazitFunnyBotCommandChance", "25", CVAR_ARCHIVE },
    { &g_parazitFunnyBotCommandInterval, "g_parazitFunnyBotCommandInterval", "15000", CVAR_ARCHIVE },
    { &g_parazitFunnyBotSounds, "g_parazitFunnyBotSounds", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotSoundChance, "g_parazitFunnyBotSoundChance", "30", CVAR_ARCHIVE },
    { &g_parazitFunnyBotSoundInterval, "g_parazitFunnyBotSoundInterval", "15000", CVAR_ARCHIVE },
    { &g_parazitFunnyBotPlayDead, "g_parazitFunnyBotPlayDead", "1", CVAR_ARCHIVE },
    { &g_parazitFunnyBotPlayDeadChance, "g_parazitFunnyBotPlayDeadChance", "15", CVAR_ARCHIVE },
    { &g_parazitFunnyBotGlobalInterval, "g_parazitFunnyBotGlobalInterval", "5000", CVAR_ARCHIVE },
    { &g_parazitFunnyBotMaxMessagesPerMinute, "g_parazitFunnyBotMaxMessagesPerMinute", "12", CVAR_ARCHIVE },
    { &g_parazitFunnyBotDebug, "g_parazitFunnyBotDebug", "0", CVAR_ARCHIVE },
    { &g_parazitFunnyBotState, "g_parazitFunnyBotState", "", 0 },

    // PARAZIT 3.6.0 competitive and progression (progression storage remains opt-in via g_parazitPersistentStats)
    { &g_parazitSeasonDays, "g_parazitSeasonDays", "30", CVAR_ARCHIVE },
    { &g_parazitRanked, "g_parazitRanked", "0", CVAR_ARCHIVE },
    { &g_parazitEloK, "g_parazitEloK", "32", CVAR_ARCHIVE },
    { &g_parazitClans, "g_parazitClans", "0", CVAR_ARCHIVE },
    { &g_parazitDailyReward, "g_parazitDailyReward", "0", CVAR_ARCHIVE },
    { &g_parazitWeeklyReward, "g_parazitWeeklyReward", "0", CVAR_ARCHIVE },

    // PARAZIT 3.7.0 online services (event and Discord export disabled by default)
    { &g_parazitEventLog, "g_parazitEventLog", "0", CVAR_ARCHIVE },
    { &g_parazitAuditLog, "g_parazitAuditLog", "0", CVAR_ARCHIVE },
    { &g_parazitDiscordEvents, "g_parazitDiscordEvents", "0", CVAR_ARCHIVE },
    { &g_parazitDiscordMaxRetries, "g_parazitDiscordMaxRetries", "3", CVAR_ARCHIVE },
    { &g_parazitDiscordRateLimitMs, "g_parazitDiscordRateLimitMs", "1200", CVAR_ARCHIVE },
    { &g_parazitDownloadFpsCap, "g_parazitDownloadFpsCap", "500", CVAR_ARCHIVE },
    { &g_parazitDiscordPrefix, "g_parazitDiscordPrefix", "", CVAR_ARCHIVE },
    { &g_parazitDiscordThreadName, "g_parazitDiscordThreadName", "", CVAR_ARCHIVE },
    { &g_parazitDiscordWebhook, "g_parazitDiscordWebhook", "", CVAR_ARCHIVE },

    // Some useful mod-info cvars.
    { NULL, "mod_binary",  PARAZIT_buildTarget, CVAR_SERVERINFO | CVAR_ROM },
    { NULL, "mod_url",     PARAZIT_website,     CVAR_SERVERINFO | CVAR_ROM },
    { NULL, "mod_version", PARAZIT_version,     CVAR_SERVERINFO | CVAR_ROM },
    { NULL, "parazit_syncAck", "1",              CVAR_SERVERINFO | CVAR_ROM },

    // OS/Architecture support for server browser
    { &g_oss, "g_oss", PARAZIT_OSS_DEFAULT, CVAR_SERVERINFO },

	// don't override the cheat state set by the system
	{ &g_cheats, "sv_cheats", "", 0, qfalse },

	// noset vars
	{ NULL, "gamename", PARAZIT_name , CVAR_SERVERINFO | CVAR_ROM, 0, qfalse  },
	{ NULL, "gamedate", __DATE__ , CVAR_ROM, 0, qfalse  },
	{ &g_restarted, "g_restarted", "0", CVAR_ROM, 0, qfalse  },
	{ NULL, "sv_mapname", "", CVAR_SERVERINFO | CVAR_ROM, 0, qfalse  },

	// latched vars
	{ &g_gametype, "g_gametype", "4", CVAR_SERVERINFO | CVAR_LATCH, 0, qfalse  },		// Arnout: default to GT_WOLF_CAMPAIGN

// JPW NERVE multiplayer stuffs
	{ &g_redlimbotime, "g_redlimbotime", "30000", CVAR_SERVERINFO | CVAR_LATCH, 0, qfalse },
	{ &g_bluelimbotime, "g_bluelimbotime", "30000", CVAR_SERVERINFO | CVAR_LATCH, 0, qfalse },
	{ &g_medicChargeTime, "g_medicChargeTime", "45000", CVAR_LATCH, 0, qfalse, qtrue },
	{ &g_parazitCPR, "g_parazitCPR", "0", CVAR_ARCHIVE, 0, qfalse, qtrue },
	{ &g_parazitSandbags, "g_parazitSandbags", "0", CVAR_ARCHIVE },
    { NULL, "g_parazitTacticalIcons", "1", CVAR_ARCHIVE | CVAR_SERVERINFO },
    { NULL, "g_parazitTacticalIconRange", "2048", CVAR_ARCHIVE },
    { NULL, "g_parazitTacticalIconWall", "1", CVAR_ARCHIVE },
    { NULL, "g_parazitTacticalIconDuration", "0", CVAR_ARCHIVE },
    { NULL, "g_parazitTacticalAutoStatus", "0", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerShove", "1", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerShoveRange", "96", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerShoveCooldown", "500", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerShoveForce", "80", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKick", "1", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickTeam", "1", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickEnemy", "1", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickDamage", "15", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickFriendlyDamage", "0", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickCooldown", "1500", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickForce", "100", CVAR_ARCHIVE },
    { NULL, "g_parazitPlayerKickRange", "72", CVAR_ARCHIVE },
	{ &g_parazitTacticalPing, "g_parazitTacticalPing", "0", CVAR_ARCHIVE },
	{ &g_parazitLastStand, "g_parazitLastStand", "0", CVAR_ARCHIVE },
	{ &g_parazitLastStandDuration, "g_parazitLastStandDuration", "4000", CVAR_ARCHIVE },
	{ &g_parazitBleeding, "g_parazitBleeding", "0", CVAR_ARCHIVE },
	{ &g_parazitBleedMinDamage, "g_parazitBleedMinDamage", "20", CVAR_ARCHIVE },
	{ &g_parazitBleedDamage, "g_parazitBleedDamage", "2", CVAR_ARCHIVE },
	{ &g_parazitBleedInterval, "g_parazitBleedInterval", "1500", CVAR_ARCHIVE },
	{ &g_parazitBleedDuration, "g_parazitBleedDuration", "6000", CVAR_ARCHIVE },
	{ &g_parazitBleedMaxDuration, "g_parazitBleedMaxDuration", "12000", CVAR_ARCHIVE },
	{ &g_parazitInjuries, "g_parazitInjuries", "0", CVAR_ARCHIVE },
	{ &g_parazitArmInjury, "g_parazitArmInjury", "0", CVAR_ARCHIVE },
	{ &g_parazitLegInjury, "g_parazitLegInjury", "0", CVAR_ARCHIVE },
	{ &g_parazitInjuryMinDamage, "g_parazitInjuryMinDamage", "20", CVAR_ARCHIVE },
	{ &g_parazitInjuryDuration, "g_parazitInjuryDuration", "10000", CVAR_ARCHIVE },
	{ &g_parazitInjuryMaxDuration, "g_parazitInjuryMaxDuration", "30000", CVAR_ARCHIVE },
	{ &g_parazitLegSpeedPenalty, "g_parazitLegSpeedPenalty", "15", CVAR_ARCHIVE },
	{ &g_parazitArmSpreadPenalty, "g_parazitArmSpreadPenalty", "15", CVAR_ARCHIVE },
	{ &g_parazitExplosionSlowdown, "g_parazitExplosionSlowdown", "0", CVAR_ARCHIVE },
	{ &g_parazitExplosionSlowMinDamage, "g_parazitExplosionSlowMinDamage", "20", CVAR_ARCHIVE },
	{ &g_parazitExplosionSlowDuration, "g_parazitExplosionSlowDuration", "4000", CVAR_ARCHIVE },
	{ &g_parazitExplosionSlowMaxDuration, "g_parazitExplosionSlowMaxDuration", "12000", CVAR_ARCHIVE },
	{ &g_parazitExplosionSlowPercent, "g_parazitExplosionSlowPercent", "20", CVAR_ARCHIVE },
	{ &g_parazitShellShock, "g_parazitShellShock", "0", CVAR_ARCHIVE },
	{ &g_parazitShellShockMinDamage, "g_parazitShellShockMinDamage", "20", CVAR_ARCHIVE },
	{ &g_parazitShellShockDuration, "g_parazitShellShockDuration", "3000", CVAR_ARCHIVE },
	{ &g_parazitShellShockMaxDuration, "g_parazitShellShockMaxDuration", "9000", CVAR_ARCHIVE },
	{ &g_parazitShellShockIntensity, "g_parazitShellShockIntensity", "100", CVAR_ARCHIVE },
	{ &g_parazitDynamicDeaths, "g_parazitDynamicDeaths", "0", CVAR_ARCHIVE },
	{ &g_parazitWeaponMelee, "g_parazitWeaponMelee", "0", CVAR_ARCHIVE },
	{ &g_engineerChargeTime, "g_engineerChargeTime", "30000", CVAR_LATCH, 0, qfalse, qtrue },
	{ &g_LTChargeTime, "g_LTChargeTime", "40000", CVAR_LATCH, 0, qfalse, qtrue },
	{ &g_soldierChargeTime, "g_soldierChargeTime", "20000", CVAR_LATCH, 0, qfalse, qtrue },
// jpw

	{ &g_covertopsChargeTime, "g_covertopsChargeTime", "30000", CVAR_LATCH, 0, qfalse, qtrue },
	{ &g_landminetimeout, "g_landminetimeout", "1", CVAR_ARCHIVE, 0, qfalse, qtrue },

	{ &g_maxclients, "sv_maxclients", "20", CVAR_SERVERINFO | CVAR_LATCH | CVAR_ARCHIVE, 0, qfalse  },			// NERVE - SMF - made 20 from 8
	{ &g_maxGameClients, "g_maxGameClients", "0", CVAR_LATCH | CVAR_ARCHIVE, 0, qfalse  },
	{ &g_minGameClients, "g_minGameClients", "8", CVAR_SERVERINFO, 0, qfalse  },								// NERVE - SMF

	// change anytime vars
	{ &g_fraglimit, "fraglimit", "0", /*CVAR_SERVERINFO |*/ CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue },
	{ &g_timelimit, "timelimit", "0", CVAR_SERVERINFO | CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue },

	{ &g_friendlyFire, "g_friendlyFire", "1", CVAR_SERVERINFO | CVAR_ARCHIVE, 0, qtrue, qtrue },

	{ &g_teamForceBalance, "g_teamForceBalance", "0", CVAR_ARCHIVE  },							// NERVE - SMF - merge from team arena

    { &g_doWarmup, "g_doWarmup", "0", CVAR_ARCHIVE, 0, qtrue  },

	// NERVE - SMF
	{ &g_nextTimeLimit, "g_nextTimeLimit", "0", CVAR_WOLFINFO, 0, qfalse  },
	{ &g_currentRound, "g_currentRound", "0", CVAR_WOLFINFO, 0, qfalse, qtrue },
	{ &g_altStopwatchMode, "g_altStopwatchMode", "0", CVAR_ARCHIVE, 0, qtrue, qtrue },

	{ &g_noTeamSwitching, "g_noTeamSwitching", "0", CVAR_ARCHIVE, 0, qtrue  },

	{ &g_userTimeLimit, "g_userTimeLimit", "0", 0, 0, qfalse, qtrue },
	{ &g_userAlliedRespawnTime, "g_userAlliedRespawnTime", "0", 0, 0, qfalse, qtrue },
	{ &g_userAxisRespawnTime, "g_userAxisRespawnTime", "0", 0, 0, qfalse, qtrue },
	
	{ &g_swapteams, "g_swapteams", "0", CVAR_ROM, 0, qfalse, qtrue },
	// -NERVE - SMF

	{ &g_log, "g_log", "", CVAR_ARCHIVE, 0, qfalse },
	{ &g_logSync, "g_logSync", "0", CVAR_ARCHIVE, 0, qfalse },

	{ &g_password, "g_password", "none", CVAR_TEMP, 0, qfalse },
	{ &sv_privatepassword, "sv_privatepassword", "", CVAR_TEMP, 0, qfalse },
	{ &g_banIPs, "g_banIPs", "", CVAR_ARCHIVE, 0, qfalse },
	// https://zerowing.idsoftware.com/bugzilla/show_bug.cgi?id=500
	{ &g_filterBan, "g_filterBan", "1", CVAR_ARCHIVE, 0, qfalse },

	{ &g_dedicated, "dedicated", "0", 0, 0, qfalse },

	{ &g_speed, "g_speed", "320", 0, 0, qtrue, qtrue },
	{ &g_gravity, "g_gravity", "800", 0, 0, qtrue, qtrue },
	{ &g_knockback, "g_knockback", "1000", 0, 0, qtrue, qtrue },
	
	{ &g_needpass, "g_needpass", "0", CVAR_SERVERINFO | CVAR_ROM, 0, qtrue },
	{ &g_balancedteams, "g_balancedteams", "0", CVAR_SERVERINFO | CVAR_ROM, 0, qtrue },
	{ &g_forcerespawn, "g_forcerespawn", "0", 0, 0, qtrue },
	{ &g_inactivity, "g_inactivity", "0", 0, 0, qtrue },
	{ &g_debugMove, "g_debugMove", "0", 0, 0, qfalse },
	{ &g_debugDamage, "g_debugDamage", "0", CVAR_CHEAT, 0, qfalse },
	{ &g_debugAlloc, "g_debugAlloc", "0", 0, 0, qfalse },

	{ &voteFlags, "voteFlags", "0", CVAR_TEMP|CVAR_ROM|CVAR_SERVERINFO, 0, qfalse },

	{ &g_complaintlimit, "g_complaintlimit", "6", CVAR_ARCHIVE, 0, qtrue },						// DHM - Nerve
	{ &g_ipcomplaintlimit, "g_ipcomplaintlimit", "3", CVAR_ARCHIVE, 0, qtrue },
	{ &g_filtercams, "g_filtercams", "0", CVAR_ARCHIVE, 0, qfalse },
	{ &g_maxlives, "g_maxlives", "0", CVAR_ARCHIVE|CVAR_LATCH|CVAR_SERVERINFO, 0, qtrue },		// DHM - Nerve
	{ &g_maxlivesRespawnPenalty, "g_maxlivesRespawnPenalty", "0", CVAR_ARCHIVE|CVAR_LATCH, 0, qtrue },
	{ &g_voiceChatsAllowed, "g_voiceChatsAllowed", "4", CVAR_ARCHIVE, 0, qfalse },				// DHM - Nerve

	{ &g_alliedmaxlives, "g_alliedmaxlives", "0", CVAR_LATCH|CVAR_SERVERINFO, 0, qtrue },		// Xian
	{ &g_axismaxlives, "g_axismaxlives", "0", CVAR_LATCH|CVAR_SERVERINFO, 0, qtrue },			// Xian
	{ &g_fastres, "g_fastres", "0", CVAR_ARCHIVE, 0, qtrue, qtrue },							// Xian - Fast Medic Resing
	{ &g_knifeonly, "g_knifeonly", "0", 0, 0, qtrue },											// Xian - Fast Medic Resing
	{ &g_enforcemaxlives, "g_enforcemaxlives", "1", CVAR_ARCHIVE, 0, qtrue },					// Xian - Gestapo enforce maxlives stuff by temp banning

	{ &g_developer, "developer", "0", CVAR_TEMP, 0, qfalse },

	{ &g_smoothClients, "g_smoothClients", "1", 0, 0, qfalse },
	{ &pmove_fixed, "pmove_fixed", "0", CVAR_SYSTEMINFO, 0, qfalse },
	{ &pmove_msec, "pmove_msec", "8", CVAR_SYSTEMINFO, 0, qfalse },

	{ &g_scriptName, "g_scriptName", "", CVAR_CHEAT, 0, qfalse },

	{ &g_antilag, "g_antilag", "1", CVAR_ROM | CVAR_SERVERINFO, 0, qfalse },

	{ NULL, "P", "", CVAR_SERVERINFO_NOUPDATE, 0, qfalse, qfalse },

	{ &refereePassword, "refereePassword", "none", 0, 0, qfalse},
	{ &g_spectatorInactivity, "g_spectatorInactivity", "0", 0, 0, qfalse, qfalse },
	{ &g_inactivityOptions, "g_inactivityOptions", "0", 0, 0, qfalse, qfalse },
	{ &match_latejoin,		"match_latejoin", "1", 0, 0, qfalse, qfalse },
	{ &match_minplayers,	"match_minplayers", MATCH_MINPLAYERS, 0, 0, qfalse, qfalse },
	{ &match_mutespecs,		"match_mutespecs", "0", 0, 0, qfalse, qtrue },
	{ &match_readypercent,	"match_readypercent", "100", 0, 0, qfalse, qtrue },
	{ &match_timeoutcount,	"match_timeoutcount", "3", 0, 0, qfalse, qtrue },
	{ &match_timeoutlength,	"match_timeoutlength", "180", 0, 0, qfalse, qtrue },
	{ &match_warmupDamage,	"match_warmupDamage", "1", 0, 0, qfalse },
	{ &server_autoconfig, "server_autoconfig", "0", 0, 0, qfalse, qfalse },
	{ &server_motd0,	"server_motd0", " ^NEnemy Territory ^7MOTD ", 0, 0, qfalse, qfalse },
	{ &server_motd1,	"server_motd1", "", 0, 0, qfalse, qfalse },
	{ &server_motd2,	"server_motd2", "", 0, 0, qfalse, qfalse },
	{ &server_motd3,	"server_motd3", "", 0, 0, qfalse, qfalse },
	{ &server_motd4,	"server_motd4", "", 0, 0, qfalse, qfalse },
	{ &server_motd5,	"server_motd5", "", 0, 0, qfalse, qfalse },
	{ &team_maxplayers, "team_maxplayers", "0", 0, 0, qfalse, qfalse },
	{ &team_nocontrols, "team_nocontrols", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_comp,			"vote_allow_comp", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_gametype,		"vote_allow_gametype", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_generic,		"vote_allow_generic", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_kick,			"vote_allow_kick", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_map,			"vote_allow_map", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_matchreset,	"vote_allow_matchreset", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_matchrestart,	"vote_allow_matchrestart", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_mutespecs,	"vote_allow_mutespecs", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_nextmap,		"vote_allow_nextmap", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_pub,			"vote_allow_pub", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_referee,		"vote_allow_referee", "0", 0, 0, qfalse, qfalse },
	{ &vote_allow_shuffleteamsxp,	"vote_allow_shuffleteamsxp", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_startmatch,	"vote_allow_startmatch", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_swapteams,	"vote_allow_swapteams", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_friendlyfire,	"vote_allow_friendlyfire", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_timelimit,	"vote_allow_timelimit", "0", 0, 0, qfalse, qfalse },
	{ &vote_allow_warmupdamage,	"vote_allow_warmupdamage", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_balancedteams,"vote_allow_balancedteams", "1", 0, 0, qfalse, qfalse },
	{ &vote_allow_muting,		"vote_allow_muting", "1", 0, 0, qfalse, qfalse },
	{ &vote_limit,		"vote_limit", "5", 0, 0, qfalse, qfalse },
	{ &vote_percent,	"vote_percent", "50", 0, 0, qfalse, qfalse },

	// state vars
	{ &z_serverflags, "z_serverflags", "0", 0, 0, qfalse, qfalse },

	{ &g_debugConstruct, "g_debugConstruct", "0", CVAR_CHEAT, 0, qfalse },

	{ &g_scriptDebug, "g_scriptDebug", "0", CVAR_CHEAT, 0, qfalse },

	// What level of detail do we want script printing to go to.
	{ &g_scriptDebugLevel, "g_scriptDebugLevel", "0", CVAR_CHEAT, 0, qfalse },

	// How fast do we want Allied single player movement?
//	{ &g_movespeed, "g_movespeed", "127", CVAR_CHEAT, 0, qfalse },
	{ &g_movespeed, "g_movespeed", "76", CVAR_CHEAT, 0, qfalse },

	// Arnout: LMS	
	{ &g_lms_teamForceBalance,	"g_lms_teamForceBalance",	"1",	CVAR_ARCHIVE },
	{ &g_lms_roundlimit,		"g_lms_roundlimit",			"3",	CVAR_ARCHIVE },
	{ &g_lms_matchlimit,		"g_lms_matchlimit",			"2",	CVAR_ARCHIVE },
	{ &g_lms_currentMatch,		"g_lms_currentMatch",		"0",	CVAR_ROM, 0, qfalse, qtrue },
	{ &g_lms_lockTeams,			"g_lms_lockTeams",			"0",	CVAR_ARCHIVE },
	{ &g_lms_followTeamOnly,	"g_lms_followTeamOnly",		"1",	CVAR_ARCHIVE },
	{ &g_axiswins,				"g_axiswins",				"0",	CVAR_ROM, 0, qfalse, qtrue },
	{ &g_alliedwins,			"g_alliedwins",				"0",	CVAR_ROM, 0, qfalse, qtrue },
	{ &g_axismapxp,				"g_axismapxp",				"0",	CVAR_ROM, 0, qfalse, qtrue },
	{ &g_alliedmapxp,			"g_alliedmapxp",			"0",	CVAR_ROM, 0, qfalse, qtrue },

	{ &g_oldCampaign,			"g_oldCampaign",			"",		CVAR_ROM, 0, },
	{ &g_currentCampaign,		"g_currentCampaign",		"",		CVAR_WOLFINFO | CVAR_ROM, 0, },
	{ &g_currentCampaignMap,	"g_currentCampaignMap",		"0",	CVAR_WOLFINFO | CVAR_ROM, 0, },
	
	// configured by the server admin, points to the web pages for the server
	{ &url, "URL", "", CVAR_ARCHIVE | CVAR_SERVERINFO, 0, qfalse },

	{ &g_letterbox, "cg_letterbox", "0", CVAR_TEMP	},
	{ &bot_enable,	"bot_enable",	"0", 0			},

	{ &g_debugSkills,	"g_debugSkills", "0", 0		},

	{ &g_heavyWeaponRestriction, "g_heavyWeaponRestriction", "100", CVAR_ARCHIVE|CVAR_SERVERINFO },
	{ &g_autoFireteams, "g_autoFireteams", "1", CVAR_ARCHIVE },

	{ &g_nextmap, "nextmap", "", CVAR_TEMP },
	{ &g_nextcampaign, "nextcampaign", "", CVAR_TEMP },

	{ &g_disableComplaints, "g_disableComplaints", "0", CVAR_ARCHIVE },
	
	// Omni-bot user defined path to load bot library from.
	{ &g_OmniBotPath, "omnibot_path", "", CVAR_ARCHIVE | CVAR_NORESTART, 0, qfalse },
	{ &g_OmniBotEnable, "omnibot_enable", "1", CVAR_ARCHIVE | CVAR_SERVERINFO_NOUPDATE | CVAR_NORESTART, 0, qfalse },
	{ &g_OmniBotPlaying, "omnibot_playing", "0", CVAR_SERVERINFO_NOUPDATE | CVAR_ROM, 0, qfalse },	
	{ &g_OmniBotFlags, "omnibot_flags", "0", CVAR_ARCHIVE | CVAR_NORESTART, 0, qfalse },
	{ &vpnblocker::g_vpnBlockerEnabled, "g_vpnBlockerEnabled", "0", CVAR_ARCHIVE },
	{ &vpnblocker::g_vpnBlockerApiKey1, "g_vpnBlockerApiKey1", "", CVAR_ARCHIVE },
	{ &vpnblocker::g_vpnBlockerApiKey2, "g_vpnBlockerApiKey2", "", CVAR_ARCHIVE },
	{ &vpnblocker::g_vpnBlockerMaxLevel, "g_vpnBlockerMaxLevel", "0", CVAR_ARCHIVE },
	{ &vpnblocker::g_vpnBlockerBanMessageVPN, "g_vpnBlockerBanMessageVPN", "VPN/proxy connections are not allowed on this server.", CVAR_ARCHIVE },
	{ &vpnblocker::g_vpnBlockerDBPath, "g_vpnBlockerDBPath", "vpnblocker.sqlite", CVAR_ARCHIVE },
	{ &vpnblocker::g_vpnBlockerBanMessageBlacklist, "g_vpnBlockerBanMessageBlacklist", "", CVAR_ARCHIVE },
};

// bk001129 - made static to avoid aliasing
static int gameCvarTableSize = sizeof( gameCvarTable ) / sizeof( gameCvarTable[0] );


void G_InitGame( int levelTime, int randomSeed, int restart );
void G_RunFrame( int levelTime );
void G_ShutdownGame( int restart );
void CheckExitRules( void );

qboolean G_SnapshotCallback( int entityNum, int clientNum ) {
	gentity_t* ent = &g_entities[ entityNum ];

	if( ent->s.eType == ET_MISSILE ) {
		switch (ent->s.weapon) {
			case WP_LANDMINE:
			case WP_LANDMINE_BBETTY:
			case WP_LANDMINE_PGAS:
				return G_LandmineSnapshotCallback( entityNum, clientNum );

			default:
				break;
		}
	}

	return qtrue;
}

/*
================
vmMain

This is the only way control passes into the module.
This must be the very first function compiled into the .q3vm file
================
*/
// NOTE: WebAssembly's call_indirect requires exact signature matching. The
// web engine calls vmMain through VM_EntryPoint_t which takes 13 arguments (command
// + arg0..arg11). On native platforms extra arguments are harmlessly ignored,
// but on wasm a mismatched arity traps with "indirect call signature mismatch".
// Keep this arity identical to cgame/ui and the web engine's VM_EntryPoint_t.
// Native arguments must retain the full pointer width (e.g. binary messages).
extern "C" LF_PUBLIC intptr_t
vmMain( int command, intptr_t arg0, intptr_t arg1, intptr_t arg2, intptr_t arg3, intptr_t arg4, intptr_t arg5, intptr_t arg6,
        intptr_t arg7, intptr_t arg8, intptr_t arg9, intptr_t arg10, intptr_t arg11 ) {
	switch ( command ) {
	case GAME_INIT:
        parazit::perf::Reset();
		Bot_Interface_InitHandles();
		G_InitGame( arg0, arg1, arg2 );
		if (!Bot_Interface_Init())
			G_Printf(S_COLOR_RED "Unable to Initialize Omni-Bot.^7\n");
		// NOTE: Bot re-registration for persistent bots (after warmup/map_restart) is now handled
		// in ClientBegin() - NOT here. At this point in GAME_INIT, the g_entities array has been
		// cleared by G_InitGame() and clients haven't reconnected yet. The sequence is:
		// 1. GAME_INIT -> entities cleared, this code runs (but no bots exist yet)
		// 2. GAME_CLIENT_CONNECT -> for each persisted client
		// 3. GAME_CLIENT_BEGIN -> ClientBegin() -> bot re-registration happens here
		return 0;
	case GAME_SHUTDOWN:
		// Disconnect all bots from Omni-bot BEFORE shutting down the game
		// This ensures clean state transition during warmup end / map restart
		if (IsOmnibotLoaded()) {
			for (int i = 0; i < level.maxclients; i++) {
				gentity_t *ent = &g_entities[i];
				if (ent->inuse && ent->client && IsBot(ent)) {
					Bot_Event_ClientDisConnected(i);
				}
			}
		}
		if (!Bot_Interface_Shutdown())
			G_Printf(S_COLOR_RED "Error shutting down Omni-Bot.^7\n");
		G_ShutdownGame( arg0 );
		return 0;
	case GAME_CLIENT_CONNECT:
		{
			static string msg;
            if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS))
                return reinterpret_cast<intptr_t>("Invalid client slot");
            parazit::perf::Data().clients[static_cast<size_t>(arg0)] = {};
			if (ClientConnect( msg, arg0, (qboolean)arg1, (qboolean)arg2 ))
				return reinterpret_cast<intptr_t>(msg.c_str());
			else
				return 0;
		}
	case GAME_CLIENT_THINK: {
        if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS)) return 0;
        const bool profiling = g_parazitPerfStats.integer != 0;
        if (profiling != parazit::perf::Data().clientSampling) {
            parazit::perf::Data().clients = {};
            parazit::perf::Data().clientSampling = profiling;
        }
        parazit::perf::Scope timing(parazit::perf::ClientThink, profiling);
        if (profiling && g_clients[arg0].pers.connected == CON_CONNECTED &&
            !(g_entities[arg0].r.svFlags & SVF_BOT)) {
            parazit::perf::Data().clients[static_cast<size_t>(arg0)].observe(
                parazit::perf::Clock::now(), g_clients[arg0].ps.ping);
        }
        g_clientObjects[arg0].think();
        return 0;
    }
	case GAME_CLIENT_USERINFO_CHANGED:
        if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS)) return 0;
		ClientUserinfoChanged( arg0 );
		return 0;
	case GAME_CLIENT_DISCONNECT:
        if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS)) return 0;
		ClientDisconnect( arg0 );
		return 0;
	case GAME_CLIENT_BEGIN:
        if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS)) return 0;
		ClientBegin( arg0 );
		return 0;
	case GAME_CLIENT_COMMAND:
        if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS)) return 0;
		ClientCommand( arg0 );
		return 0;
	case GAME_RUN_FRAME: {
        parazit::perf::Data().network.setEnabled(g_parazitPerfStats.integer != 0);
        const int fps = trap_Cvar_VariableIntegerValue("sv_fps");
        const uint64_t budget = 1000000ULL / (fps > 0 ? fps : 20);
        const auto frameStart = parazit::perf::Clock::now();
        parazit::perf::Data().beginFrame(frameStart, budget);
        parazit::perf::Scope frame(parazit::perf::Frame, true, budget);
        G_RunFrame(arg0);
        {
            parazit::perf::Scope bots(parazit::perf::Bots);
            Bot_Interface_Update();
        }
        if (cvars::gameState.ivalue == GS_PLAYING && !level.intermissiontime && !level.intermissionQueued) {
            parazit::perf::Data().gameplayFrame.add(parazit::perf::Micros(parazit::perf::Clock::now() - frameStart));
        }
        return 0;
    }
	case GAME_CONSOLE_COMMAND:
 		return ConsoleCommand();
	case BOTAI_START_FRAME:
		return qfalse;
	case BOT_VISIBLEFROMPOS:
		return qfalse;
	case BOT_CHECKATTACKATPOS:
		return qfalse;
	case GAME_SNAPSHOT_CALLBACK: {
        if (!parazit::runtime::validIndex(arg0, MAX_GENTITIES) ||
            !parazit::runtime::validClient(arg1, level.maxclients, MAX_CLIENTS) ||
            !g_entities[arg1].client) return qfalse;
        parazit::perf::Scope timing(parazit::perf::SnapshotCallback, g_parazitPerfStats.integer != 0);
        return G_SnapshotCallback(arg0, arg1);
    }
	case GAME_MESSAGERECEIVED:
		// PRZAC: Handle binary messages from clients
		// arg0 = clientNum, arg1 = buf, arg2 = buflen, arg3 = commandTime
        if (!parazit::runtime::validClient(arg0, level.maxclients, MAX_CLIENTS) ||
            !arg1 || arg2 < 0 || arg2 > (std::numeric_limits<int>::max)()) return 0;
		przac::Server::handleBinaryMessage( arg0, reinterpret_cast<const char*>(static_cast<intptr_t>(arg1)), arg2 );
		return 0;
	}

	return -1;
}

void QDECL G_Printf( const char *fmt, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, fmt);
	Q_vsnprintf (text, sizeof(text), fmt, argptr);
	va_end (argptr);

	trap_Printf( text );
}
//bani
void QDECL G_Printf( const char *fmt, ... )_attribute((format(printf,1,2)));

void QDECL G_DPrintf( const char *fmt, ... ) {
	va_list		argptr;
	char		text[1024];

	if (!g_developer.integer)
		return;

	va_start (argptr, fmt);
	Q_vsnprintf (text, sizeof(text), fmt, argptr);
	va_end (argptr);

	trap_Printf( text );
}
//bani
void QDECL G_DPrintf( const char *fmt, ... )_attribute((format(printf,1,2)));

void QDECL G_Error( const char *fmt, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, fmt);
	Q_vsnprintf (text, sizeof(text), fmt, argptr);
	va_end (argptr);

	trap_Error( text );
}
//bani
void QDECL G_Error( const char *fmt, ... )_attribute((format(printf,1,2)));

/*
==============
G_CursorHintIgnoreEnt: returns whether the ent should be ignored 
for cursor hint purpose (because the ent may have the designed content type
but nevertheless should not display any cursor hint)
==============
*/
static qboolean G_CursorHintIgnoreEnt(gentity_t *traceEnt, gentity_t *clientEnt) {
	return (traceEnt->s.eType == ET_OID_TRIGGER || traceEnt->s.eType == ET_TRIGGER_MULTIPLE) ? qtrue : qfalse;
}

/*
==============
G_CheckForCursorHints
	non-AI's check for cursor hint contacts

	server-side because there's info we want to show that the client
	just doesn't know about.  (health or other info of an explosive,invisible_users,items,etc.)

	traceEnt is the ent hit by the trace, checkEnt is the ent that is being
	checked against (in case the traceent was an invisible_user or something)
	
==============
*/

qboolean G_EmplacedGunIsMountable( gentity_t* ent, gentity_t* other ) {
	if( Q_stricmp( ent->classname, "misc_mg42" ) && Q_stricmp( ent->classname, "misc_aagun" ) ) {
		return qfalse;
	}

	if( !other->client ) {
		return qfalse;
	}

	if( BG_IsScopedWeapon( other->client->ps.weapon ) ) {
		return qfalse;
	}

	if( other->client->ps.pm_flags & PMF_DUCKED ) {
		return qfalse;
	}

	if( other->client->ps.persistant[PERS_HWEAPON_USE] ) {
		return qfalse;
	}

	if( ent->r.currentOrigin[2] - other->r.currentOrigin[2] >= 40 ) {
		return qfalse;
	}
	
	if( ent->r.currentOrigin[2] - other->r.currentOrigin[2] < 0 ) {
		return qfalse;
	}

	if( ent->s.frame != 0 ) {
		return qfalse;
	}

	if( ent->active ) {
		return qfalse;
	}

	if( other->client->ps.grenadeTimeLeft ) {
		return qfalse;
	}

	if( infront( ent, other ) ) {
		return qfalse;
	}

	return qtrue;
}

qboolean G_EmplacedGunIsRepairable( gentity_t* ent, gentity_t* other ) {
	if( Q_stricmp( ent->classname, "misc_mg42" ) && Q_stricmp( ent->classname, "misc_aagun" ) ) {
		return qfalse;
	}

	if( !other->client ) {
		return qfalse;
	}

	if( BG_IsScopedWeapon( other->client->ps.weapon ) ) {
		return qfalse;
	}

	if( other->client->ps.persistant[PERS_HWEAPON_USE] ) {
		return qfalse;
	}

	if( ent->s.frame == 0 ) {
		return qfalse;
	}

	return qtrue;
}

// This private, optional message identifies the exact objective that produced
// HINT_CONSTRUCTIBLE. Older clients never advertise the opt-in userinfo key.
static void G_UpdateConstructionHud(gentity_t *ent, const gentity_t *constructible) {
    auto &client = *ent->client;
    auto &last = client.constructionHud;
    if (!client.pers.constructionHudInfo || client.pers.connected != CON_CONNECTED) {
        last = {};
        return;
    }
    const auto &ps = client.ps;
    const auto *toi = client.touchingTOI;
    if (!constructible || !toi || ps.pm_type != PM_NORMAL || ps.stats[STAT_HEALTH] <= 0 ||
        (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
        (client.sess.sessionTeam != TEAM_AXIS && client.sess.sessionTeam != TEAM_ALLIES) ||
        toi->s.teamNum < 0 || toi->s.teamNum >= MAX_OID_TRIGGERS) {
        if (last.oidPlusOne) trap_SendServerCommand(ent->s.number, "xbuild -1 0 0");
        last = {};
        return;
    }
    static_assert(MAX_CONSTRUCT_STAGES <= PARAZIT_CONSTRUCTION_HUD_MAX_STAGES);
    const int oid = toi->s.teamNum;
    const int stages = Com_Clamp(1, MAX_CONSTRUCT_STAGES, constructible->count2);
    // grenadeFired records the started stage. At zero progress, the next
    // stage is active (or stage one on a fresh single-stage construction).
    const int current = constructible->grenadeFired + (constructible->s.angles2[0] <= 0.f ? 1 : 0);
    const int stage = Com_Clamp(1, stages, current);
    if (last.oidPlusOne == oid + 1 && last.stage == stage && last.stages == stages &&
        level.time >= last.sentTime && level.time - last.sentTime < PARAZIT_CONSTRUCTION_HUD_REFRESH_MS) return;
    trap_SendServerCommand(ent->s.number, va("xbuild %d %d %d", oid, stage, stages));
    last.oidPlusOne = oid + 1;
    last.stage = stage;
    last.stages = stages;
    last.sentTime = level.time;
}

void G_CheckForCursorHints( gentity_t *ent ) {
	vec3_t		forward, right, up, offset, end;
	trace_t		*tr;
	float		dist;
	float		chMaxDist = CH_MAX_DIST;
	gentity_t	*checkEnt, *traceEnt = 0;
  	playerState_t *ps;
	static int hintValMax = 255; // CHRUKER: b080 - Breakable damage indicator can wrap when the entity has a lot of health
	int			hintType, hintDist, hintVal;
	qboolean	zooming;
	int			trace_contents;			// DHM - Nerve
	int			numOfIgnoredEnts = 0;

	if( !ent->client ) {
		return;
	}

	ps = &ent->client->ps;

	zooming = (qboolean)(ps->eFlags & EF_ZOOMING);

	AngleVectors (ps->viewangles, forward, right, up);

	VectorCopy( ps->origin, offset );

	// Jaybird - adjust for custom hitboxes
	if (ps->viewangles[PITCH] > 30 && (ps->eFlags & EF_CROUCHING)) {
		offset[2] += 30;
	}
	else {
		offset[2] += ps->viewheight;
	}

	// lean
	if( ps->leanf ) {
		VectorMA( offset, ps->leanf, right, offset );
	}

	if( zooming ) {
		VectorMA( offset, CH_MAX_DIST_ZOOM, forward, end );
	} else {
		VectorMA( offset, chMaxDist, forward, end );
	}

	tr = &ps->serverCursorHintTrace;

	trace_contents = (CONTENTS_TRIGGER|CONTENTS_SOLID|CONTENTS_MISSILECLIP|CONTENTS_BODY|CONTENTS_CORPSE);
	trap_Trace( tr, offset, NULL, NULL, end, ps->clientNum, trace_contents );

	// reset all
	hintType	= ps->serverCursorHint		= HINT_NONE;
	hintVal		= ps->serverCursorHintVal	= 0;
	
	dist = VectorDistanceSquared( offset, tr->endpos );

	if( zooming ) {
		hintDist	= CH_MAX_DIST_ZOOM;
	} else {
		hintDist	= int( chMaxDist );
	}

	// Arnout: building something - add this here because we don't have anything solid to trace to - quite ugly-ish
	if( ent->client->touchingTOI && ps->stats[ STAT_PLAYER_CLASS ] == PC_ENGINEER ) {
		gentity_t* constructible;
		if ((constructible = G_IsConstructible( ent->client->sess.sessionTeam, ent->client->touchingTOI ))) {
			ps->serverCursorHint = HINT_CONSTRUCTIBLE;
			ps->serverCursorHintVal = (int)constructible->s.angles2[0];
			G_UpdateConstructionHud(ent, constructible);
			return;
		}
	}

	G_UpdateConstructionHud(ent, nullptr);

	if( ps->stats[ STAT_PLAYER_CLASS ] == PC_COVERTOPS ) {
		if(ent->client->landmineSpottedTime && level.time - ent->client->landmineSpottedTime < 500) {
			ps->serverCursorHint = HINT_LANDMINE;
			ps->serverCursorHintVal	= ent->client->landmineSpotted ? ent->client->landmineSpotted->count2 : 0;
			return;
		}
	}

	if( tr->fraction == 1 ) {
		return;
	}

	traceEnt = &g_entities[tr->entityNum];
	while( G_CursorHintIgnoreEnt(traceEnt, ent) && numOfIgnoredEnts < 10 ) {
		// xkan, 1/9/2003 - we may hit multiple invalid ents at the same point
		// count them to prevent too many loops
		numOfIgnoredEnts++;

		// xkan, 1/8/2003 - advance offset (start point) past the entity to ignore
		VectorMA( tr->endpos, 0.1, forward, offset );

		trap_Trace( tr, offset, NULL, NULL, end, traceEnt->s.number, trace_contents );

		// xkan, 1/8/2003 - (hintDist - dist) is the actual distance in the above
		// trap_Trace call. update dist accordingly.
		dist += VectorDistanceSquared( offset, tr->endpos );
		if(tr->fraction == 1) {
			return;
		}
		traceEnt = &g_entities[tr->entityNum];
	}

	if( tr->entityNum == ENTITYNUM_WORLD ) {
		if ((tr->contents & CONTENTS_WATER) && !(ps->powerups[PW_BREATHER])) {
			hintDist = CH_WATER_DIST;
			hintType = HINT_WATER;
		} else if( (tr->surfaceFlags & SURF_LADDER) && !(ps->pm_flags & PMF_LADDER) ) { // ladder
			hintDist = CH_LADDER_DIST;
			hintType = HINT_LADDER;
		}
	} else if( tr->entityNum < MAX_CLIENTS ) {
		// Show medics a syringe if they can revive someone

		if ( traceEnt->client && traceEnt->client->sess.sessionTeam == ent->client->sess.sessionTeam) {
			if(ps->stats[ STAT_PLAYER_CLASS ] == PC_MEDIC && 
				traceEnt->client->ps.pm_type == PM_DEAD &&
				!( traceEnt->client->ps.pm_flags & PMF_LIMBO)) {
					hintDist	= CH_REVIVE_DIST; // JPW NERVE matches weapon_syringe in g_weapon.c 
					hintType	= HINT_REVIVE;
			}
		} else if(traceEnt->client && traceEnt->client->isCivilian) {
			// xkan, 1/6/2003 - check for civilian, show neutral cursor (no matter which team)		
			hintType = HINT_PLYR_NEUTRAL;
			hintDist = CH_FRIENDLY_DIST;	// far, since this will be used to determine whether to shoot bullet weaps or not
		}

		// Jaybird - live uniform stealing
		if(( cvars::bg_covertops.ivalue & COPS_LIVEUNI) && traceEnt->client && ent->client->sess.playerType == PC_COVERTOPS && !G_HasJayFlag( traceEnt, 1, JF_LOSTPANTS ) && traceEnt->client->sess.sessionTeam != ent->client->sess.sessionTeam ) {
			vec3_t	pforward, eforward;
			AngleVectors (ent->client->ps.viewangles,		pforward, NULL, NULL);
			AngleVectors (traceEnt->client->ps.viewangles,	eforward, NULL, NULL);

			if( DotProduct( eforward, pforward ) > 0.6f ) {
				hintDist = 48;
				hintType = HINT_UNIFORM;
				hintVal = traceEnt->stealProgress;
				if( hintVal > 255 ) {
					hintVal = 255;
				}
			}
		}
	} else {
		checkEnt = traceEnt;

		// Arnout: invisible entities don't show hints
		if( traceEnt->entstate == STATE_INVISIBLE || traceEnt->entstate == STATE_UNDERCONSTRUCTION ) {
			return;
		}

		// check invisible_users first since you don't want to draw a hint based
		// on that ent, but rather on what they are targeting.
		// so find the target and set checkEnt to that to show the proper hint.
		if( traceEnt->s.eType == ET_GENERAL ) {

			// ignore trigger_aidoor.  can't just not trace for triggers, since I need invisible_users...
			// damn, I would like to ignore some of these triggers though.

			if( !Q_stricmp(traceEnt->classname, "trigger_aidoor") ) {
				return;
			}

			if(!Q_stricmp(traceEnt->classname, "func_invisible_user")) {

				// DHM - Nerve :: Put this back in only in multiplayer
				if(traceEnt->s.dmgFlags) {	// hint icon specified in entity
					hintType = traceEnt->s.dmgFlags;
					hintDist = CH_ACTIVATE_DIST;
					checkEnt = 0;
				} else { // use target for hint icon
					checkEnt = G_FindByTargetname( &g_entities[MAX_CLIENTS - 1], traceEnt->target);
					if(!checkEnt) {		// no target found
						hintType = HINT_BAD_USER;
						hintDist = CH_MAX_DIST_ZOOM;	// show this one from super far for debugging
					}
				}
			}
		}


		if(checkEnt) {

			// TDF This entire function could be the poster boy for converting to OO programming!!!
			// I'm making this into a switch in a vain attempt to make this readable so I can find which
			// brackets don't match!!!

			switch (checkEnt->s.eType) {
				case ET_CORPSE:
					if( !ent->client->ps.powerups[PW_BLUEFLAG] && !ent->client->ps.powerups[PW_REDFLAG] && !ent->client->ps.powerups[PW_OPS_DISGUISED]) {
						if( BODY_TEAM(traceEnt) < 4 && BODY_TEAM(traceEnt) != ent->client->sess.sessionTeam && traceEnt->nextthink == traceEnt->timestamp + BODY_TIME(BODY_TEAM(traceEnt))) {
							if( ent->client->ps.stats[STAT_PLAYER_CLASS] == PC_COVERTOPS ) {
								hintDist	= 48;
								hintType	= HINT_UNIFORM;
								hintVal		= BODY_VALUE(traceEnt);
								if( hintVal > 255 ) {
									hintVal = 255;
								}
							}
						}
					}

					if(( cvars::bg_covertops.ivalue & COPS_LIVEUNI ) && G_HasJayFlag( ent, 1, JF_LOSTPANTS ) && BODY_TEAM(traceEnt) == ent->client->sess.sessionTeam ) {
						// Jaybird - live uni stealing
						hintDist	= 48;
						hintType	= HINT_UNIFORM;
						hintVal		= BODY_VALUE(traceEnt);
						if( hintVal > 255 ) {
							hintVal = 255;
						}
					}
					else if( g_classChange.integer && BODY_TEAM(traceEnt) == ent->client->sess.sessionTeam ) {
						// Jaybird - class stealing
						hintDist	= 48;
						hintType	= HINT_UNIFORM;
						hintVal		= BODY_VALUE(traceEnt);
						if( hintVal > 255 ) {
							hintVal = 255;
						}
					}
					break;
				case ET_GENERAL:
				case ET_MG42_BARREL:
				case ET_AAGUN:
					hintType = HINT_FORCENONE;

					if( G_EmplacedGunIsMountable( traceEnt, ent) ) {
						hintDist = CH_ACTIVATE_DIST;
						hintType = HINT_MG42;	
						hintVal = 0;
					} else {
						if( ps->stats[ STAT_PLAYER_CLASS ] == PC_ENGINEER && G_EmplacedGunIsRepairable( traceEnt, ent)) {
							hintType = HINT_BUILD;
							hintDist = CH_BREAKABLE_DIST;
							hintVal = traceEnt->health;
							if( hintVal > 255 ) {
								hintVal = 255;
							}
						} else {
							hintDist = 0;
							hintType = ps->serverCursorHint = HINT_FORCENONE;
							hintVal = ps->serverCursorHintVal = 0;
						}
					}
					break;
				case ET_EXPLOSIVE:
				{
					if( checkEnt->spawnflags & EXPLOSIVE_TANK ) {
						hintDist = CH_BREAKABLE_DIST * 2;
						hintType = HINT_TANK;
						hintVal	 = ps->serverCursorHintVal	= 0;	// no health for tank destructibles
					} else {
						switch( checkEnt->constructibleStats.weaponclass ) {
						case 0:
							hintDist = CH_BREAKABLE_DIST;
							hintType = HINT_BREAKABLE;
							hintVal  = checkEnt->health;		// also send health to client for visualization

							// CHRUKER: b080 - Breakable damage indicator can wrap when the entity has a lot of health
							if ( hintVal > hintValMax ) hintValMax = hintVal;
							hintVal = (hintVal * 255) / hintValMax;

							break;
						case 1:
							hintDist = CH_BREAKABLE_DIST * 2;
							hintType = HINT_SATCHELCHARGE;
							hintVal	 = ps->serverCursorHintVal = 0;	// no health for satchel charges
							break;
						case 2:
							hintDist = 0;
							hintType = ps->serverCursorHint = HINT_FORCENONE;
							hintVal = ps->serverCursorHintVal = 0;

							if( checkEnt->parent && checkEnt->parent->s.eType == ET_OID_TRIGGER ) {
								if( ( (ent->client->sess.sessionTeam == TEAM_AXIS) && (checkEnt->parent->spawnflags & ALLIED_OBJECTIVE) ) ||
									( (ent->client->sess.sessionTeam == TEAM_ALLIES) && (checkEnt->parent->spawnflags & AXIS_OBJECTIVE) ) ) {
									hintDist = CH_BREAKABLE_DIST * 2;
									hintType = HINT_BREAKABLE_DYNAMITE;
									hintVal	 = ps->serverCursorHintVal	= 0;	// no health for dynamite
								}
							}
							break;
						default:
							if( checkEnt->health > 0 ) {
								hintDist = CH_BREAKABLE_DIST;
								hintType = HINT_BREAKABLE;
								hintVal  = checkEnt->health;		// also send health to client for visualization

								// CHRUKER: b080 - Breakable damage indicator can wrap when the entity has a lot of health
								if ( hintVal > hintValMax ) hintValMax = hintVal;
								hintVal = (hintVal * 255) / hintValMax;
							} else {
								hintDist = 0;
								hintType = ps->serverCursorHint		= HINT_FORCENONE;
								hintVal	 = ps->serverCursorHintVal	= 0;
							}
							break;
						}
					}

					break;
				}
				case ET_CONSTRUCTIBLE:					
					if( G_ConstructionIsPartlyBuilt( checkEnt ) && !(checkEnt->spawnflags & CONSTRUCTIBLE_INVULNERABLE) ) {
						// only show hint for players who can blow it up
						if( checkEnt->s.teamNum != ent->client->sess.sessionTeam ) {
							switch( checkEnt->constructibleStats.weaponclass ) {
							case 0:
								hintDist = CH_BREAKABLE_DIST;
								hintType = HINT_BREAKABLE;
								hintVal  = checkEnt->health;		// also send health to client for visualization

								// CHRUKER: b080 - Breakable damage indicator can wrap when the entity has a lot of health
								if ( hintVal > hintValMax ) hintValMax = hintVal;
								hintVal = (hintVal * 255) / hintValMax;

								break;
							case 1:
								hintDist = CH_BREAKABLE_DIST * 2;
								hintType = HINT_SATCHELCHARGE;
								hintVal	 = ps->serverCursorHintVal	= 0;	// no health for satchel charges
								break;
							case 2:
								hintDist = CH_BREAKABLE_DIST * 2;
								hintType = HINT_BREAKABLE_DYNAMITE;
								hintVal	 = ps->serverCursorHintVal	= 0;	// no health for dynamite
								break;
							default:
								hintDist = 0;
								hintType = ps->serverCursorHint		= HINT_FORCENONE;
								hintVal	 = ps->serverCursorHintVal	= 0;
								break;
							}
						} else {
							hintDist = 0;
							hintType = ps->serverCursorHint		= HINT_FORCENONE;
							hintVal	 = ps->serverCursorHintVal	= 0;
							return;
						}
					}

					break;
				case ET_ALARMBOX:
					if(checkEnt->health > 0) {
						hintType = HINT_ACTIVATE;
					}
					break;

				case ET_ITEM: 
				{
					gitem_t* it = &bg_itemlist[checkEnt->item - bg_itemlist];

					hintDist = CH_ACTIVATE_DIST;

					switch(it->giType) {
						case IT_HEALTH:
							hintType = HINT_HEALTH;
							break;
						case IT_TREASURE:
							hintType = HINT_TREASURE;
							break;
						case IT_WEAPON: {
								qboolean canPickup = COM_BitCheck( ent->client->ps.weapons, it->giTag );

								if( !canPickup ) {
									if( it->giTag == WP_AMMO ) {
										canPickup = qtrue;
									}
								}

								if( !canPickup ) {
									canPickup = G_CanPickupWeapon( (weapon_t)it->giTag, ent );
								}

								if( canPickup ) {
									hintType = HINT_WEAPON;
								}
								break;
							}
						case IT_AMMO:	
							hintType = HINT_AMMO;
							break;
						case IT_ARMOR:	
							hintType = HINT_ARMOR;
							break;
						case IT_HOLDABLE:
							hintType = HINT_HOLDABLE;
							break;
						case IT_KEY:
							hintType = HINT_INVENTORY;
							break;
						case IT_TEAM:
							if ( !Q_stricmp( traceEnt->classname, "team_CTF_redflag" ) && ent->client->sess.sessionTeam == TEAM_ALLIES )
								hintType = HINT_POWERUP;
							else if ( !Q_stricmp( traceEnt->classname, "team_CTF_blueflag" ) && ent->client->sess.sessionTeam == TEAM_AXIS )
								hintType = HINT_POWERUP;
							break;
						case IT_BAD:
						default:
							break;
					}

					break;
				}
				case ET_MOVER:
					if(!Q_stricmp( checkEnt->classname, "script_mover" ) ) {
						if( G_TankIsMountable( checkEnt, ent ) ) {
							hintDist = CH_ACTIVATE_DIST;
							hintType = HINT_ACTIVATE;
						}
					} else if( !Q_stricmp( checkEnt->classname, "func_door_rotating" ) ) {
						if( checkEnt->moverState == MOVER_POS1ROTATE ) { // stationary/closed
							hintDist = CH_DOOR_DIST;
							hintType = HINT_DOOR_ROTATING;
							if( checkEnt->key == -1 || !G_AllowTeamsAllowed( checkEnt, ent ) ) { // locked
								hintType = HINT_DOOR_ROTATING_LOCKED;
							}
						}
					} else if(!Q_stricmp(checkEnt->classname, "func_door")) {
						if(checkEnt->moverState == MOVER_POS1) { // stationary/closed
							hintDist = CH_DOOR_DIST;
							hintType = HINT_DOOR;

							if( checkEnt->key == -1 || !G_AllowTeamsAllowed( checkEnt, ent ) ) { // locked
								hintType = HINT_DOOR_LOCKED;
							}
						}
					} else if(!Q_stricmp(checkEnt->classname, "func_button")) {
						hintDist = CH_ACTIVATE_DIST;
						hintType = HINT_BUTTON;
					} else if(!Q_stricmp(checkEnt->classname, "props_flamebarrel")) {
						hintDist = CH_BREAKABLE_DIST*2;
						hintType = HINT_BREAKABLE;
					} else if(!Q_stricmp(checkEnt->classname, "props_statue")) {
						hintDist = CH_BREAKABLE_DIST*2;
						hintType = HINT_BREAKABLE;
					}
					
					break;
				case ET_MISSILE:
				case ET_BOMB:
					if ( ps->stats[ STAT_PLAYER_CLASS ] == PC_ENGINEER ) 
					{
						hintDist	= CH_BREAKABLE_DIST;
						hintType	= HINT_DISARM;
						hintVal		= checkEnt->health;		// also send health to client for visualization
						if ( hintVal > 255 )
							hintVal = 255;
					}
					

					// hint icon specified in entity (and proper contact was made, so hintType was set)
					// first try the checkent...
					if( checkEnt->s.dmgFlags && hintType ) {
						hintType = checkEnt->s.dmgFlags;
					}

					// then the traceent
					if( traceEnt->s.dmgFlags && hintType ) {
						hintType = traceEnt->s.dmgFlags;
					}

					break;
				default:
					break;
			}

			if(zooming) {
				hintDist = CH_MAX_DIST_ZOOM;

				// zooming can eat a lot of potential hints
				switch(hintType) {

					// allow while zooming
					case HINT_PLAYER:
					case HINT_TREASURE:
					case HINT_LADDER:
					case HINT_EXIT:
					case HINT_NOEXIT:
					case HINT_PLYR_FRIEND:
					case HINT_PLYR_NEUTRAL:
					case HINT_PLYR_ENEMY:
					case HINT_PLYR_UNKNOWN:
						break;

					default:
						return;
				}
			}
		}
	} 

	if( dist <= Square( hintDist )) {
		ps->serverCursorHint = hintType;
		ps->serverCursorHintVal = hintVal;
	}

}

void G_SetTargetName( gentity_t* ent, char* targetname ) {
	if( targetname && *targetname ) {
		ent->targetname = targetname;
		ent->targetnamehash = BG_StringHashValue(targetname);
	} else {
		ent->targetnamehash = -1;
	}
}

/*
================
G_FindTeams

Chain together all entities with a matching team field.
Entity teams are used for item groups and multi-entity mover groups.

All but the first will have the FL_TEAMSLAVE flag set and teammaster field set
All but the last will have the teamchain field set to the next one
================
*/
void G_FindTeams( void ) {
	gentity_t	*e, *e2;
	int		i, j;
	int		c, c2;

	c = 0;
	c2 = 0;
	for ( i=1, e=g_entities+i ; i < level.num_entities ; i++,e++ ){
		if (!e->inuse)
			continue;
		
		if (!e->team)
			continue;

		if (e->flags & FL_TEAMSLAVE)
			continue;
		
		if (!Q_stricmp (e->classname, "func_tramcar"))
		{
			if (e->spawnflags & 8) // leader
			{
				e->teammaster = e;
			}
			else 
			{
				continue;
			}
		}
		
		c++;
		c2++;
		for (j=i+1, e2=e+1 ; j < level.num_entities ; j++,e2++)
		{
			if (!e2->inuse)
				continue;
			if (!e2->team)
				continue;
			if (e2->flags & FL_TEAMSLAVE)
				continue;
			if (!strcmp(e->team, e2->team))
			{
				c2++;
				e2->teamchain = e->teamchain;
				e->teamchain = e2;
				e2->teammaster = e;
//				e2->key = e->key;	// (SA) I can't set the key here since the master door hasn't finished spawning yet and therefore has a key of -1
				e2->flags |= FL_TEAMSLAVE;

				if (!Q_stricmp (e2->classname, "func_tramcar"))
				{
					trap_UnlinkEntity (e2);
				}
		
				// make sure that targets only point at the master
				if ( e2->targetname ) {
					G_SetTargetName( e, e2->targetname );
					
					// Rafael
					// note to self: added this because of problems
					// pertaining to keys and double doors
					if (Q_stricmp (e2->classname, "func_door_rotating"))
						e2->targetname = NULL;
				}
			}
		}
	}

		G_Printf ("%i teams with %i entities\n", c, c2);
}


/*
==============
G_RemapTeamShaders
==============
*/
void G_RemapTeamShaders() {
}


/*
=================
G_RegisterCvars
=================
*/
void G_InitPrzacAliases();

static void ParazitPublishDownloadCap() {
    const int cap = g_parazitDownloadFpsCap.integer;
    trap_SetConfigstring(CS_PARAZIT_DOWNLOAD_FPS, va("przdl1:%d", cap < 0 ? 0 : cap > 500 ? 500 : cap));
}

void G_RegisterCvars( void )
{
    Cvar::init();
    G_InitPrzacAliases();

	int i;
	cvarTable_t	*cv;
	bool remapped = qfalse;

	level.server_settings = 0;

	for (i=0, cv=gameCvarTable; i<gameCvarTableSize; i++, cv++) {
		trap_Cvar_Register(cv->vmCvar, cv->cvarName, cv->defaultString, cv->cvarFlags);
		if(cv->vmCvar) {
			cv->modificationCount = cv->vmCvar->modificationCount;
			// OSP - Update vote info for clients, if necessary
			G_checkServerToggle(cv->vmCvar);
		}

		remapped = (remapped || cv->teamShader);
	}

	if(remapped) {
		G_RemapTeamShaders();
	}

	// check some things
	// DHM - Gametype is currently restricted to supported types only
	if((g_gametype.integer < GT_WOLF || g_gametype.integer >= GT_MAX_GAME_TYPE)) {
		G_Printf( "g_gametype %i is out of range, defaulting to GT_WOLF(%i)\n", g_gametype.integer, GT_WOLF );
		trap_Cvar_Set( "g_gametype", va("%i",GT_WOLF) );
		trap_Cvar_Update( &g_gametype );
	}

	// OSP
	trap_SetConfigstring(CS_SERVERTOGGLES, va("%d", level.server_settings));
    ParazitPublishDownloadCap();
	if(match_readypercent.integer < 1) trap_Cvar_Set("match_readypercent", "1");

	if(pmove_msec.integer < 8) {
		trap_Cvar_Set("pmove_msec", "8");
	} else if(pmove_msec.integer > 33) {
		trap_Cvar_Set("pmove_msec", "33");
	}

}

/*
=================
G_UpdateCvars
=================
*/
void G_UpdateCvars( void )
{
	int i;
	cvarTable_t	*cv;

	bool fToggles          = false;
	bool fVoteFlags        = false;
	bool remapped          = false;
	bool chargetimechanged = false;
	bool parazitChanged     = false;

    const int previousDownloadCap = g_parazitDownloadFpsCap.integer;
    trap_Cvar_Update(&g_parazitDownloadFpsCap);
    if (previousDownloadCap != g_parazitDownloadFpsCap.integer) ParazitPublishDownloadCap();
    Cvar::update();

    const list<Cvar*>& vars = Cvar::getUpdateList();
    const list<Cvar*>::const_iterator end = vars.end();

    for ( list<Cvar*>::const_iterator it = vars.begin(); it != end; it++ ) {
        Cvar& v = **it;

        if (v.lastModificationCount == v.modificationCount)
            continue;

        v.lastModificationCount = v.modificationCount;

        if (v.flags & CVAR_PARAZITINFO)
            parazitChanged = true;
    }

	for ( i = 0, cv = gameCvarTable ; i < gameCvarTableSize ; i++, cv++ ) {
		if ( cv->vmCvar ) {
			trap_Cvar_Update( cv->vmCvar );

			if(cv->modificationCount != cv->vmCvar->modificationCount) {
				cv->modificationCount = cv->vmCvar->modificationCount;
				if (cv->vmCvar == &g_parazitFunnyBots) {
					G_ParazitFunnyBotSyncModes();
					G_ParazitFunnyBotPrepareSounds();
				}
				if (cv->vmCvar == &g_parazitFunnyBotCommands || cv->vmCvar == &g_parazitFunnyBotSounds)
					G_ParazitFunnyBotPrepareSounds();
				if (cv->vmCvar == &g_parazitFunnyBotNames)
					G_ParazitFunnyBotUpdateNames();
				if (cv->vmCvar == &g_parazitFunnyBotMemory && !g_parazitFunnyBotMemory.integer)
					G_ParazitFunnyBotClearMemory();

				if ( cv->trackChange && !(cv->cvarFlags & CVAR_LATCH) ) {
					trap_SendServerCommand( -1, va("print \"Server:[lof] %s [lon]changed to[lof] %s\n\"", cv->cvarName, cv->vmCvar->string ) );
				}

				if (cv->teamShader) {
					remapped = qtrue;
				}

				if( cv->vmCvar == &g_filtercams ) {
					Q_strncpyz( level.rpcsFilterCams, va( "%i", g_filtercams.integer ), sizeof(level.rpcsFilterCams) );
					trap_SendServerCommand( -1, va("xcs f \"%s\"", level.rpcsFilterCams) );
				}

				if( cv->vmCvar == &g_soldierChargeTime ) {
					level.soldierChargeTime[0] = int( g_soldierChargeTime.value * level.soldierChargeTimeModifier[0] );
					level.soldierChargeTime[1] = int( g_soldierChargeTime.value * level.soldierChargeTimeModifier[1] );
					chargetimechanged = qtrue;
				} else if( cv->vmCvar == &g_medicChargeTime ) {
					level.medicChargeTime[0] = int( g_medicChargeTime.value * level.medicChargeTimeModifier[0] );
					level.medicChargeTime[1] = int( g_medicChargeTime.value * level.medicChargeTimeModifier[1] );
					chargetimechanged = qtrue;
				} else if( cv->vmCvar == &g_engineerChargeTime ) {
					level.engineerChargeTime[0] = int( g_engineerChargeTime.value * level.engineerChargeTimeModifier[0] );
					level.engineerChargeTime[1] = int( g_engineerChargeTime.value * level.engineerChargeTimeModifier[1] );
					chargetimechanged = qtrue;
				} else if( cv->vmCvar == &g_LTChargeTime ) {
					level.lieutenantChargeTime[0] = int( g_LTChargeTime.value * level.lieutenantChargeTimeModifier[0] );
					level.lieutenantChargeTime[1] = int( g_LTChargeTime.value * level.lieutenantChargeTimeModifier[1] );
					chargetimechanged = qtrue;
				}
				else if( cv->vmCvar == &g_covertopsChargeTime ) {
					level.covertopsChargeTime[0] = int( g_covertopsChargeTime.value * level.covertopsChargeTimeModifier[0] );
					level.covertopsChargeTime[1] = int( g_covertopsChargeTime.value * level.covertopsChargeTimeModifier[1] );
					chargetimechanged = qtrue;
				}
				else if(cv->vmCvar == &match_readypercent) {
					if(match_readypercent.integer < 1) trap_Cvar_Set(cv->cvarName, "1");
					else if(match_readypercent.integer > 100) trap_Cvar_Set(cv->cvarName, "100");
				}
				else if(cv->vmCvar == &g_gametype) {
				    // Moved this check out of the main world think loop
					int worldspawnflags = g_entities[ENTITYNUM_WORLD].spawnflags;
					int gt, gametype;
					char buffer[32];

					trap_Cvar_LatchedVariableStringBuffer( "g_gametype", buffer, sizeof( buffer ) );
					gametype = atoi( buffer );


					if( gametype == GT_WOLF_CAMPAIGN && gametype != g_gametype.integer ) {
						if( !G_MapIsValidCampaignStartMap() ) {
							gt = g_gametype.integer;
							if( gt != GT_WOLF_LMS ) {
								if( !(worldspawnflags & NO_GT_WOLF) ) {
									gt = GT_WOLF;	// Default wolf
								} else {
									gt = GT_WOLF_LMS;	// Last man standing
								}
							}

							G_Printf( "Map '%s' isn't a valid campaign start map, resetting game type to '%i'\n", level.rawmapname, gt );
							trap_Cvar_Set( "g_gametype", va( "%i", gt ) );
						}
						continue;
					}

					if(!level.latchGametype && cvars::gameState.ivalue == GS_PLAYING && 
					  ( ( ( g_gametype.integer == GT_WOLF || g_gametype.integer == GT_WOLF_CAMPAIGN ) && (worldspawnflags & NO_GT_WOLF)) ||	
					  (g_gametype.integer == GT_WOLF_STOPWATCH && (worldspawnflags & NO_STOPWATCH)) ||
					  (g_gametype.integer == GT_WOLF_LMS && (worldspawnflags & NO_LMS)) )
					  ) {

						if( !(worldspawnflags & NO_GT_WOLF) ) {
							gt = GT_WOLF;	// Default wolf
						} else {
							gt = GT_WOLF_LMS;	// Last man standing
						}

						level.latchGametype = qtrue;
						AP("print \"Invalid gametype was specified, Restarting\n\"");
						trap_SendConsoleCommand( EXEC_APPEND, va("wait 2 ; g_gametype %i ; map_restart 10 0\n", gt ) );
					}
				} else if(cv->vmCvar == &pmove_msec) {
					if(pmove_msec.integer < 8) {
						trap_Cvar_Set(cv->cvarName, "8");
					} else if(pmove_msec.integer > 33) {
						trap_Cvar_Set(cv->cvarName, "33");
					}
				}
				else {
					// OSP - Update vote info for clients, if necessary
					if(cv->vmCvar == &vote_allow_comp			|| cv->vmCvar == &vote_allow_gametype		||
						cv->vmCvar == &vote_allow_kick			|| cv->vmCvar == &vote_allow_map			||
						cv->vmCvar == &vote_allow_matchreset	||
						cv->vmCvar == &vote_allow_mutespecs		|| cv->vmCvar == &vote_allow_nextmap		||
						cv->vmCvar == &vote_allow_pub			|| cv->vmCvar == &vote_allow_referee		||
						cv->vmCvar == &vote_allow_shuffleteamsxp	|| cv->vmCvar == &vote_allow_swapteams		||
						cv->vmCvar == &vote_allow_friendlyfire	|| cv->vmCvar == &vote_allow_timelimit		||
						cv->vmCvar == &vote_allow_warmupdamage	|| 
						cv->vmCvar == &vote_allow_balancedteams	|| cv->vmCvar == &vote_allow_muting			||
						cv->vmCvar == &vote_allow_generic
					) {
						fVoteFlags = qtrue;
					} else {
						fToggles = (G_checkServerToggle(cv->vmCvar) || fToggles);
					}
				}
	
				if (cv->cvarFlags & CVAR_PARAZITINFO)
					parazitChanged = qtrue;
			}
		}
	}

	if(fVoteFlags) {
		G_voteFlags();
	}

	if(fToggles) {
		trap_SetConfigstring(CS_SERVERTOGGLES, va("%d", level.server_settings));
	}

	if (remapped) {
		G_RemapTeamShaders();
	}

	if( parazitChanged ) {
        ammoTableNeedsUpdate = true;
		G_UpdateParazitCS();
	}

	if( chargetimechanged ) {
		char cs[MAX_INFO_STRING];
		cs[0] = '\0';
		Info_SetValueForKey( cs, "axs_sld", va("%i", level.soldierChargeTime[0]) );
		Info_SetValueForKey( cs, "ald_sld", va("%i", level.soldierChargeTime[1]) );
		Info_SetValueForKey( cs, "axs_mdc", va("%i", level.medicChargeTime[0]) );
		Info_SetValueForKey( cs, "ald_mdc", va("%i", level.medicChargeTime[1]) );
		Info_SetValueForKey( cs, "axs_eng", va("%i", level.engineerChargeTime[0]) );
		Info_SetValueForKey( cs, "ald_eng", va("%i", level.engineerChargeTime[1]) );
		Info_SetValueForKey( cs, "axs_lnt", va("%i", level.lieutenantChargeTime[0]) );
		Info_SetValueForKey( cs, "ald_lnt", va("%i", level.lieutenantChargeTime[1]) );
		Info_SetValueForKey( cs, "axs_cvo", va("%i", level.covertopsChargeTime[0]) );
		Info_SetValueForKey( cs, "ald_cvo", va("%i", level.covertopsChargeTime[1]) );
		Q_strncpyz( level.rpcsChargeTimes, cs, sizeof(level.rpcsChargeTimes) );
		trap_SendServerCommand( -1, va("xcs c \"%s\"", cs) );
	}
}

// Reset particular server variables back to defaults if a config is voted in.
void G_wipeCvars(void)
{
	int			i;
	cvarTable_t	*pCvars;

	for(i=0, pCvars=gameCvarTable; i<gameCvarTableSize; i++, pCvars++) {
		if(pCvars->vmCvar && pCvars->fConfigReset) {
			G_Printf("set %s %s\n", pCvars->cvarName, pCvars->defaultString);
			trap_Cvar_Set(pCvars->cvarName, pCvars->defaultString);
		}
	}

	G_UpdateCvars();
}

//bani - #113
#define SNIPSIZE 250

//copies max num chars from beginning of dest into src and returns pointer to new src
char *strcut( char *dest, char *src, int num ) {
	int i;

	if( !dest || !src || !num )
		return NULL;
	for( i = 0 ; i < num ; i++ ) {
		if( (char)*src ) {
			*dest = *src;
			dest++;
			src++;
		} else { 
			break;
		}
	}
	*dest = (char)0;
	return src;
}

// Keep both legacy ROM cvars within the VM buffer. The numbered chunks
// remain authoritative. Drop whole maps in pairs, never individual skills.
static void publishMapXP( void ) {
	char axis[MAX_STRING_CHARS];
	char allies[MAX_STRING_CHARS];
	ParazitTrimMapXpHistory( level.axisMapsXP, axis, sizeof(axis), SK_NUM_SKILLS,
		MAX_CVAR_VALUE_STRING - 1 );
	ParazitTrimMapXpHistory( level.alliedMapsXP, allies, sizeof(allies), SK_NUM_SKILLS,
		MAX_CVAR_VALUE_STRING - 1 );
	trap_Cvar_Set( "g_axismapxp", axis[0] ? axis : "0" );
	trap_Cvar_Set( "g_alliedmapxp", allies[0] ? allies : "0" );
}

// g_{axies,allies}mapxp overflows and crashes the server
void bani_clearmapxp( void ) {
	level.axisMapsXP[0] = '\0';
	level.alliedMapsXP[0] = '\0';
	publishMapXP();

	for ( int index = 0; index <= (int)((sizeof(level.axisMapsXP) - 1) / SNIPSIZE); ++index ) {
		trap_Cvar_Set( va( "%s_axismapxp%i", GAMEVERSION, index ), "" );
		trap_Cvar_Set( va( "%s_alliedmapxp%i", GAMEVERSION, index ), "" );
	}

	// Only broadcast if we're past init (clients get XCS data via deferred sends during init)
	if ( level.numConnectedClients > 0 ) {
		trap_SendServerCommand( -1, "xcs a \"\"" );
		trap_SendServerCommand( -1, "xcs b \"\"" );
	}
}

void bani_storemapxp( void ) {
	char u[MAX_STRING_CHARS];
	char *k;
	char token[SK_NUM_SKILLS][16];
	const char *tokens[SK_NUM_SKILLS];
	int i, j;

	//axis
	for( i = 0; i < SK_NUM_SKILLS; i++ ) {
		Com_sprintf( token[i], sizeof(token[i]), "%i", (int)level.teamXP[ i ][ 0 ] );
		tokens[i] = token[i];
	}
	ParazitAppendMapXpHistory( level.axisMapsXP, tokens, SK_NUM_SKILLS,
		level.axisMapsXP, sizeof(level.axisMapsXP), MAX_STRING_CHARS - 24 );
	// Broadcast axis XP data to all clients
	trap_SendServerCommand( -1, va("xcs a \"%s\"", level.axisMapsXP) );

	j = 0;
	k = strcut( u, level.axisMapsXP, SNIPSIZE );
	while( strlen( u ) ) {
		//"to be continued..."
		if( *k ) {
			Q_strcat( u, sizeof(u), "+" );
		}
		trap_Cvar_Set( va( "%s_axismapxp%i", GAMEVERSION, j ), u );
		j++;
		k = strcut( u, k, SNIPSIZE );
	}

	//allies
	for( i = 0; i < SK_NUM_SKILLS; i++ ) {
		Com_sprintf( token[i], sizeof(token[i]), "%i", (int)level.teamXP[ i ][ 1 ] );
		tokens[i] = token[i];
	}
	ParazitAppendMapXpHistory( level.alliedMapsXP, tokens, SK_NUM_SKILLS,
		level.alliedMapsXP, sizeof(level.alliedMapsXP), MAX_STRING_CHARS - 24 );
	// Broadcast allied XP data to all clients
	trap_SendServerCommand( -1, va("xcs b \"%s\"", level.alliedMapsXP) );

	j = 0;
	k = strcut( u, level.alliedMapsXP, SNIPSIZE );
	while( strlen( u ) ) {
		//"to be continued..."
		if( *k ) {
			Q_strcat( u, sizeof(u), "+" );
		}
		trap_Cvar_Set( va( "%s_alliedmapxp%i", GAMEVERSION, j ), u );
		j++;
		k = strcut( u, k, SNIPSIZE );
	}
	publishMapXP();
}

static void readMapXP( const char *team, char *dest, size_t capacity ) {
	size_t used = 0;
	dest[0] = '\0';
	for ( int index = 0; index <= (int)((capacity - 1) / SNIPSIZE); ++index ) {
		char chunk[MAX_STRING_CHARS];
		trap_Cvar_VariableStringBuffer( va("%s_%smapxp%i", GAMEVERSION, team, index),
			chunk, sizeof(chunk) );
		size_t length = strlen( chunk );
		bool more = length == SNIPSIZE + 1 && chunk[SNIPSIZE] == '+';
		if ( more ) length--;
		if ( length > SNIPSIZE || length >= capacity - used ) {
			G_Printf("Invalid campaign XP history for %s\n", team);
			dest[0] = '\0';
			return;
		}
		memcpy( dest + used, chunk, length );
		used += length;
		dest[used] = '\0';
		if ( !more ) return;
	}
}

void bani_getmapxp( void ) {
	char trimmed[MAX_STRING_CHARS];
	readMapXP( "axis", level.axisMapsXP, sizeof(level.axisMapsXP) );
	readMapXP( "allied", level.alliedMapsXP, sizeof(level.alliedMapsXP) );
	ParazitTrimMapXpHistory( level.axisMapsXP, trimmed, sizeof(trimmed), SK_NUM_SKILLS,
		MAX_STRING_CHARS - 24 );
	Q_strncpyz( level.axisMapsXP, trimmed, sizeof(level.axisMapsXP) );
	ParazitTrimMapXpHistory( level.alliedMapsXP, trimmed, sizeof(trimmed), SK_NUM_SKILLS,
		MAX_STRING_CHARS - 24 );
	Q_strncpyz( level.alliedMapsXP, trimmed, sizeof(level.alliedMapsXP) );
	publishMapXP();
}

/*
============
G_InitGame

============
*/
#include "parazit_campaign_recovery.inc"

void G_InitGame( int levelTime, int randomSeed, int restart ) {
    G_420Reset();
	G_ParazitFunnyBotReset(randomSeed);
	parazitNextRandomEventTime = 0;
	parazitRandomEventEndTime = 0;
	parazitRandomEventType = 0;
	parazitRandomEventActive = qfalse;
	parazit::resetPlayerReconnects(restart != 0);
    BG_InitWeaponScriptState();

	int					i;
	char				cs[MAX_INFO_STRING];
	char				mapConfig[MAX_STRING_CHARS];

	G_Printf ("------- Game Initialization -------\n");
	G_Printf ("gamename: %s\n", GAMEVERSION);
	G_Printf ("gamedate: %s\n", __DATE__);

	srand( randomSeed );

	/*
     * Reference pak2.pk3 for pure-checks.
     */
	if (trap_FS_FOpenFile( "pak2.dat", &i, FS_READ ) != -1) {
	    trap_FS_FCloseFile( i );
    }
    else {
        G_Printf( "-------\n"); 
        G_Printf( "------- WARNING: unable to open %s .\n", "pak2.dat" );
        G_Printf( "------- Please verify you have installed %s correctly.\n", "pak2.pk3" );
        G_Printf( "-------\n");
    }

	/*
     * Reference parazit-X.Y.Z.pk3 for pure-checks.
     */
	if (trap_FS_FOpenFile( PARAZIT_packageBase ".dat", &i, FS_READ ) != -1) {
        trap_FS_FCloseFile( i );
    }
    else {
        G_Printf( "-------\n");
        G_Printf( "------- WARNING: unable to open %s .\n", PARAZIT_packageBase ".dat" );
        G_Printf( "------- Please verify you have installed %s correctly.\n", PARAZIT_pk3 );
        G_Printf( "-------\n");
    }

	G_RegisterCvars();
	G_ParazitFunnyBotSyncModes();
	G_ParazitFunnyBotLoadState();
    process.init();
    molotov::init();
	BG_cpuUpdate();
    adminLog.init();

    // Initialize GeoIP database for country flags
    GeoIP_open();

    // Load users databases
	levelDB.load();
	// userDB.load( false );  // Disabled: Using parazit SQLite database instead of legacy user.db

    // Load maps database
    mapDB.load();

    // Load censor word list
    censorDB.load();

    // Load custom admin commands
    customCommandDB.load();

	// Load weapon scripts
	G_InitWeaponScripts();

	// We guarantee that this array always points a user object.
	for (int i = 0; i < MAX_CLIENTS; i++)
		connectedUsers[i] = &User::BAD;

	// Xian enforcemaxlives stuff	
	/*
	we need to clear the list even if enforce maxlives is not active
	in case the g_maxlives was changed, and a map_restart happened
	*/
	ClearMaxLivesBans();
	
	// just for verbosity
	if( g_gametype.integer != GT_WOLF_LMS ) {
		if( g_enforcemaxlives.integer &&
			( g_maxlives.integer > 0 || g_axismaxlives.integer > 0 || g_alliedmaxlives.integer > 0 ) ) { 
			G_Printf ( "EnforceMaxLives-Cleared GUID List\n" );
		}
	}

	G_ProcessIPBans();
	G_InitMemory();

	// Reset static entity free list to prevent stale data from previous map loads
	G_ResetEntityFreeList();

	// NERVE - SMF - intialize gamestate
	if (cvars::gameState.ivalue == GS_INITIALIZE)
		cvars::gameState.set( cvars::g_warmup.ivalue ? GS_WARMUP : GS_PLAYING );

	// set some level globals
	i = level.server_settings;
	{
		qboolean oldspawning = level.spawning;
		voteInfo_t votedata;

		memcpy( &votedata, &level.voteInfo, sizeof( voteInfo_t ) );

		memset( &level, 0, sizeof( level ) );
		level.parazitBountyClient = -1;

		memcpy( &level.voteInfo, &votedata, sizeof( voteInfo_t ) );

		level.spawning = oldspawning;
	}
	level.time = levelTime;
	level.startTime = levelTime;
	level.server_settings = i;
    przac::Server::init();  // Timers use this map's initialized server time.
    vpnblocker::init();

	// Initialize per-client NCS/XCS pending state (no pending sends)
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		memset(&level.ncsClient[i], 0, sizeof(level.ncsClient[i]));
		level.xcsPendingPhase[i] = -1;
        SEngine::clearClientDrop(i);
	}

	for( i =0; i < level.numConnectedClients; i++ ) {
		level.clients[ level.sortedClients[ i ] ].sess.spawnObjectiveIndex = 0;
	}

	// RF, init the anim scripting
	level.animScriptData.soundIndex = G_SoundIndex;
	level.animScriptData.playSound = G_AnimScriptSound;

	level.warmupModificationCount = cvars::g_warmup.modificationCount;

	level.soldierChargeTime[0] = level.soldierChargeTime[1] = g_soldierChargeTime.integer;
	level.medicChargeTime[0] = level.medicChargeTime[1] = g_medicChargeTime.integer;
	level.engineerChargeTime[0] = level.engineerChargeTime[1] = g_engineerChargeTime.integer;
	level.lieutenantChargeTime[0] = level.lieutenantChargeTime[1] = g_LTChargeTime.integer;

	level.covertopsChargeTime[0] = level.covertopsChargeTime[1] = g_covertopsChargeTime.integer;

	level.soldierChargeTimeModifier[0] = level.soldierChargeTimeModifier[1] = 1.f;
	level.medicChargeTimeModifier[0] = level.medicChargeTimeModifier[1] = 1.f;
	level.engineerChargeTimeModifier[0] = level.engineerChargeTimeModifier[1] = 1.f;
	level.lieutenantChargeTimeModifier[0] = level.lieutenantChargeTimeModifier[1] = 1.f;
	level.covertopsChargeTimeModifier[0] = level.covertopsChargeTimeModifier[1] = 1.f;

	cs[0] = '\0';
	Info_SetValueForKey( cs, "axs_sld", va("%i", level.soldierChargeTime[0]) );
	Info_SetValueForKey( cs, "ald_sld", va("%i", level.soldierChargeTime[1]) );
	Info_SetValueForKey( cs, "axs_mdc", va("%i", level.medicChargeTime[0]) );
	Info_SetValueForKey( cs, "ald_mdc", va("%i", level.medicChargeTime[1]) );
	Info_SetValueForKey( cs, "axs_eng", va("%i", level.engineerChargeTime[0]) );
	Info_SetValueForKey( cs, "ald_eng", va("%i", level.engineerChargeTime[1]) );
	Info_SetValueForKey( cs, "axs_lnt", va("%i", level.lieutenantChargeTime[0]) );
	Info_SetValueForKey( cs, "ald_lnt", va("%i", level.lieutenantChargeTime[1]) );
	Info_SetValueForKey( cs, "axs_cvo", va("%i", level.covertopsChargeTime[0]) );
	Info_SetValueForKey( cs, "ald_cvo", va("%i", level.covertopsChargeTime[1]) );
	// RPCS: Store charge times for connecting clients (sent in G_SendParazitCS)
	Q_strncpyz( level.rpcsChargeTimes, cs, sizeof(level.rpcsChargeTimes) );

	// RPCS: Store filtercams for connecting clients (sent in G_SendParazitCS)
	Q_strncpyz( level.rpcsFilterCams, va( "%i", g_filtercams.integer ), sizeof(level.rpcsFilterCams) );

	// Parazit - Watermarking and XCS: Don't broadcast during init.
	// Clients get this data via deferred G_SendParazitCS during ClientBegin.
	// Broadcasting here during map_restart wastes reliable command buffer slots.

	G_SoundIndex( "sound/misc/referee.wav"	);
	G_SoundIndex( "sound/misc/vote.wav"		);
	G_SoundIndex( "sound/player/gurp1.wav"	);
	G_SoundIndex( "sound/player/gurp2.wav"	);

	if( g_gametype.integer == GT_WOLF_LMS ) {
		trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
		Info_SetValueForKey( cs, "winner", "-1" );
		trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );

		level.firstbloodTeam = -1;

		if( g_currentRound.integer == 0 ) {
			trap_Cvar_Set( "g_axiswins", "0" );
			trap_Cvar_Set( "g_alliedwins", "0" );

			trap_Cvar_Update( &g_axiswins );
			trap_Cvar_Update( &g_alliedwins );
		}

		trap_SetConfigstring( CS_ROUNDSCORES1, va("%i", g_axiswins.integer ) );
		trap_SetConfigstring( CS_ROUNDSCORES2, va("%i", g_alliedwins.integer ) );
	}

	if( g_gametype.integer == GT_WOLF ) {
		//bani - #113
		bani_clearmapxp();
	}

	if( g_gametype.integer == GT_WOLF_STOPWATCH ) {
		//bani - #113
		bani_clearmapxp();
	}


	trap_GetServerinfo( cs, sizeof( cs ) );
	Q_strncpyz( level.rawmapname, Info_ValueForKey( cs, "mapname" ), sizeof(level.rawmapname) );

	G_AntiRushInit();

	G_ParseCampaigns();
    const bool campaignRecoveryQueued = RestoreCampaignCheckpoint421();
	if( g_gametype.integer == GT_WOLF_CAMPAIGN && !campaignRecoveryQueued ) {
        if (level.currentCampaign < 0 || level.currentCampaign >= level.campaignCount ||
            level.currentCampaign >= MAX_CAMPAIGNS) {
            G_Printf("^3Campaign data unavailable for '%s'; falling back to Objective once.\n",
                level.rawmapname);
            level.currentCampaign = -1;
            level.parazitExitQueued = qtrue;
            trap_Cvar_Set("g_gametype", va("%i", GT_WOLF));
            // Fixed command, one queue only; do not replay arbitrary trap_Argv(0).
            if (G_CampaignMapAvailable(level.rawmapname))
                trap_SendConsoleCommand(EXEC_APPEND, va("map %s\n", level.rawmapname));
        } else if( g_campaigns[level.currentCampaign].current == 0 || level.newCampaign ) {
			trap_Cvar_Set( "g_axiswins", "0" );
			trap_Cvar_Set( "g_alliedwins", "0" );

			//bani - #113
			bani_clearmapxp();

			trap_Cvar_Update( &g_axiswins );
			trap_Cvar_Update( &g_alliedwins );
		} else {
			//bani - #113
			bani_getmapxp();
		}
	}

	trap_SetConfigstring( CS_SCRIPT_MOVER_NAMES, "" );	// clear out

	G_DebugOpenSkillLog();

	if ( g_log.string[0] ) {
		if ( g_logSync.integer ) {
			trap_FS_FOpenFile( g_log.string, &level.logFile, FS_APPEND_SYNC );
		} else {
			trap_FS_FOpenFile( g_log.string, &level.logFile, FS_APPEND );
		}
		if ( !level.logFile ) {
			G_Printf( "WARNING: Couldn't open logfile: %s\n", g_log.string );
		} else {
			G_LogPrintf("------------------------------------------------------------\n" );
			G_LogPrintf("InitGame: %s\n", cs );
		}
	} else {
			G_Printf( "Not logging to disk.\n" );
	}

	// Jaybird - print OSP style servertime
	{
		time_t t;
		struct tm *lt;
		char s[38];

		if(time(&t)) {
			lt = localtime(&t);
			strftime(s, sizeof(s), "%Y%m%d%H%M%S %H:%M:%S (%d %b %Y)", lt);
			G_LogPrintf("ServerTime: %s\n", s);
		}
	}

	// Jaybird - map-specific configs
	if(g_mapConfigs.string[0]) {
		Q_strncpyz(mapConfig, "exec ", sizeof(mapConfig));
		Q_strcat(mapConfig, sizeof(mapConfig), g_mapConfigs.string);
		Q_strcat(mapConfig, sizeof(mapConfig), "/default.cfg\n");
		trap_SendConsoleCommand(EXEC_APPEND, mapConfig);

		Q_strncpyz(mapConfig, "exec ", sizeof(mapConfig));
		Q_strcat(mapConfig, sizeof(mapConfig), g_mapConfigs.string);
		Q_strcat(mapConfig, sizeof(mapConfig), "/");
		Q_strcat(mapConfig, sizeof(mapConfig), level.rawmapname);
		Q_strcat(mapConfig, sizeof(mapConfig), ".cfg\n");
		trap_SendConsoleCommand(EXEC_APPEND, mapConfig);
	}

    // Jaybird - set up map object
    string err;
    currentMap = &mapDB.fetchByKey( level.rawmapname, err, true );
    if (cvars::gameState.ivalue != GS_WARMUP) {
        currentMap->timestamp = time(NULL);
        currentMap->count++;
    }

	G_InitWorldSession();

	Team_InitGame();

	// DHM - Nerve :: Clear out spawn target config strings
	trap_GetConfigstring( CS_MULTI_INFO, cs, sizeof(cs) );
	Info_SetValueForKey( cs, "numspawntargets", "0" );
	Info_SetValueForKey( cs, "numobjectives", "0" );
	trap_SetConfigstring( CS_MULTI_INFO, cs );

	for ( i=CS_MULTI_SPAWNTARGETS; i<CS_MULTI_SPAWNTARGETS + MAX_MULTI_SPAWNTARGETS; i++ ) {
		G_XSetConfigstring( i, "" );
	}

	G_ResetTeamMapData();

	// initialize all entities for this game
	memset( g_entities, 0, MAX_GENTITIES * sizeof(g_entities[0]) );
	level.gentities = g_entities;

	// initialize all clients for this game
	level.maxclients = g_maxclients.integer;
	level.clients = g_clients;
	
	// Preserve authentication state during map restart
	// Authentication is established once at connect and should persist through map changes
	for (i = 0; i < MAX_CLIENTS; i++) {
		// Save authentication state before init
		bool savedAuthenticated = g_clientObjects[i].authenticated;
		bool savedAuthWarningShown = g_clientObjects[i].authWarningShown;
		string savedAuthGuid = g_clientObjects[i].authGuid;
		string savedAuthHwid = g_clientObjects[i].authHwid;
		
		g_clientObjects[i].init();
		
		// Restore authentication state if client was authenticated
		if (savedAuthenticated) {
			g_clientObjects[i].authenticated = savedAuthenticated;
			g_clientObjects[i].authWarningShown = savedAuthWarningShown;
			g_clientObjects[i].authGuid = savedAuthGuid;
			g_clientObjects[i].authHwid = savedAuthHwid;
		}
	}

	for (i = 0; i < MAX_GENTITIES; i++)
		g_entityObjects[i].init();

	// set client fields on player ents
	for (i = 0; i < level.maxclients ; i++ )
		g_entities[i].client = level.clients + i;

	// always leave room for the max number of clients,
	// even if they aren't all used, so numbers inside that
	// range are NEVER anything but clients
	level.num_entities = MAX_CLIENTS;

	// let the server system know where the entites are
	trap_LocateGameData( level.gentities, level.num_entities, sizeof( gentity_t ), 
		&level.clients[0].ps, sizeof( level.clients[0] ) );

	// load level script
	G_Script_ScriptLoad();

	// reserve some spots for dead player bodies
	InitBodyQue();

	// Jaybird
	// If this is campaign mode and it's a new campaign with the reset xp flag set,
	// reset all XP in the SQLite database.
	if (g_gametype.integer == GT_WOLF_CAMPAIGN && level.newCampaign)
		if (g_xpSave.integer & XPSAVE_RESETCAMPAIGN)
			if (parazit::g_database && parazit::g_database->isOpened())
				parazit::g_database->resetAllXp();

	numSplinePaths = 0 ;
	numPathCorners = 0;

	// START	Mad Doctor I changes, 8/21/2002
	// This needs to be called before G_SpawnEntitiesFromString, or the 
	// bot entities get trashed.
	//initialize the bot game entities
//	BotInitBotGameEntities();
	// END		Mad Doctor I changes, 8/21/2002

	// TAT 11/13/2002
	//		similarly set up the Server entities
	InitServerEntities();

	// parse the key/value pairs and spawn gentities
	G_SpawnEntitiesFromString();



	// TAT 11/13/2002 - entities are spawned, so now we can do setup
	InitialServerEntitySetup();

	// Gordon: debris test
	G_LinkDebris();

	// Gordon: link up damage parents
	G_LinkDamageParents();

	BG_ClearScriptSpeakerPool();

	BG_LoadSpeakerScript( va( "sound/maps/%s.sps", level.rawmapname ) );

	// ===================

	if( !level.gameManager ) {
		G_Printf( "^1ERROR No 'script_multiplayer' found in map\n" );
	}

	level.tracemapLoaded = qfalse;
	if( !BG_LoadTraceMap( level.rawmapname, level.mapcoordsMins, level.mapcoordsMaxs ) ) {
		G_Printf( "^1ERROR No tracemap found for map\n" );
	} else {
		level.tracemapLoaded = qtrue;
	}

	// Link all the splines up
	BG_BuildSplinePaths();

	// create the camera entity that will communicate with the scripts
//	G_SpawnScriptCamera();

	// general initialization
	G_FindTeams();

	G_Printf ("-----------------------------------\n");

	trap_PbStat ( -1 , "INIT" , "GAME" ) ;

	G_RemapTeamShaders();

	BG_ClearAnimationPool();

	BG_ClearCharacterPool();

	BG_InitWeaponStrings();

	G_RegisterPlayerClasses();

	// Match init work
	G_loadMatchGame();

	// Reinstate any MV views for clients -- need to do this after all init is complete
	// --- maybe not the best place to do this... seems to be some race conditions on map_restart
	G_spawnPrintf(DP_MVSPAWN, level.time + 2000, NULL);

	// Custom Levels
	G_InitCustomLevels();

	// Kill Spree Init
	G_InitKillSpreeLevels();

	// Binoc War
	level.binocWarTime = level.time;
	
	// Banners
	level.bannerTime = level.time;
	level.iBanner = 1;

    BG_updateAmmoTable();

	// Initialize Lua
	G_LuaInit();

	// Call Lua et_InitGame callback
	G_LuaHook_InitGame(levelTime, randomSeed, restart);

	// Initialize parazit SQLite database and sessions
	parazit::initParazit();
    G_InitMapRecords();
    antirush::init();
    parazit::roadmap::onGameInit();
    parazit::assistant::Init();
    G_ParazitFunnyBotPrepareSounds();

	// Clear NCS dirty flags from init-time model/sound/shader registration.
	// Each connecting client receives full NCS data via deferred G_ProcessPendingCommands.
	// Without this, G_ProcessPendingCommands in the first G_RunFrame would re-send all
	// init-time NCS entries to all clients that connected during this init cycle.
	memset( level.ncsDirty, 0, sizeof(level.ncsDirty) );

	// Delay deferred sends for a few frames after init.
	// During map_restart, clients are loading the map and can't process server commands.
	// The ET engine buffers up to 128 reliable commands per client. If we start sending
	// deferred XCS/NCS immediately while init broadcasts (configstrings, "entered the game")
	// are still unacknowledged, we overflow the buffer. Wait for clients to finish loading
	// and acknowledge existing commands before starting deferred sends.
	level.deferredSendDelay = 20;	// ~1 second at 20fps
    level.parazitCampaignCheckpointPending = campaignRecoveryQueued ? qfalse : qtrue;
}



/*
=================
G_ShutdownGame
=================
*/
void G_ShutdownGame( int restart ) {
    parazit::assistant::Shutdown();
	G_ParazitFunnyBotSaveState();
	G_ParazitEndRandomEvent();
    parazit::roadmap::onGameShutdown();

    antirush::shutdown();

	// Arnout: gametype latching
	if	( 
		( ( g_gametype.integer == GT_WOLF || g_gametype.integer == GT_WOLF_CAMPAIGN ) && (g_entities[ENTITYNUM_WORLD].r.worldflags & NO_GT_WOLF)) ||
		(g_gametype.integer == GT_WOLF_STOPWATCH && (g_entities[ENTITYNUM_WORLD].r.worldflags & NO_STOPWATCH)) ||
		(g_gametype.integer == GT_WOLF_LMS && (g_entities[ENTITYNUM_WORLD].r.worldflags & NO_LMS))		
		) {

		if ( !(g_entities[ENTITYNUM_WORLD].r.worldflags & NO_GT_WOLF) )
			trap_Cvar_Set( "g_gametype", va("%i", GT_WOLF) );
		else
			trap_Cvar_Set( "g_gametype", va("%i", GT_WOLF_LMS) );

		trap_Cvar_Update( &g_gametype );
	}

	G_Printf ("==== ShutdownGame ====\n");

	// Call Lua et_ShutdownGame callback
	G_LuaHook_ShutdownGame(restart);

	// Shutdown Lua
	G_LuaShutdown();

    przac::Server::shutdown();
    vpnblocker::shutdown();

	// Shutdown parazit
    G_SaveMapRecords(qfalse);
	parazit::shutdownParazit();

    // Clear custom commands before further shutdown
    customCommandDB.clear();

    // Free any ghosts that still may be alive.
    AbstractHitModel::ghostCleanup();

	G_DebugCloseSkillLog();

	if ( level.logFile ) {
		G_LogPrintf("ShutdownGame:\n" );
		G_LogPrintf("------------------------------------------------------------\n" );
		trap_FS_FCloseFile( level.logFile );
		level.logFile = 0;
	}

	// write all the client session data so we can get it back
	G_WriteSessionData( (qboolean)restart );

    for (int i = 0; i < MAX_CLIENTS; i++) {
		g_clientObjects[i].shutdown();
    }

    for (int i = 0; i < MAX_GENTITIES; i++) {
        g_entityObjects[i].shutdown();
    }

	// zinx - realistic hitboxes
	mdx_cleanup();

	levelDB.save();
    // userDB.purge();  // Disabled: Using parazit SQLite database instead of legacy user.db
	// userDB.save();   // Disabled: Using parazit SQLite database instead of legacy user.db
    mapDB.save();

    // Close GeoIP database
    GeoIP_close();

    molotov::shutdown();
    process.shutdown();

    if (cvars::g_shutdownExit.ivalue)
        exit( cvars::g_shutdownExit.ivalue );
}



//===================================================================

#ifndef GAME_HARD_LINKED
// this is only here so the functions in q_shared.c and bg_*.c can link

void QDECL Com_Error ( int level, const char *error, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, error);
	Q_vsnprintf (text, sizeof(text), error, argptr);
	va_end (argptr);

	G_Error( "%s", text);
}
//bani
void QDECL Com_Error( int level, const char *error, ... )_attribute((format(printf,2,3)));

void QDECL Com_Printf( const char *msg, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, msg);
	Q_vsnprintf (text, sizeof(text), msg, argptr);
	va_end (argptr);

	G_Printf ("%s", text);
}
//bani  
void QDECL Com_Printf( const char *msg, ... )_attribute((format(printf,1,2)));

#endif

/*
========================================================================

PLAYER COUNTING / SCORE SORTING

========================================================================
*/

/*
=============
SortRanks

=============
*/
int QDECL SortRanks( const void *a, const void *b ) {
	gclient_t	*ca, *cb;

	ca = &level.clients[*(int *)a];
	cb = &level.clients[*(int *)b];

	// sort special clients last
	if ( /*ca->sess.spectatorState == SPECTATOR_SCOREBOARD ||*/ ca->sess.spectatorClient < 0 ) {
		return 1;
	}
	if ( /*cb->sess.spectatorState == SPECTATOR_SCOREBOARD ||*/ cb->sess.spectatorClient < 0  ) {
		return -1;
	}

	// then connecting clients
	if ( ca->pers.connected == CON_CONNECTING ) {
		return 1;
	}
	if ( cb->pers.connected == CON_CONNECTING ) {
		return -1;
	}


	// then spectators
	if ( ca->sess.sessionTeam == TEAM_SPECTATOR && cb->sess.sessionTeam == TEAM_SPECTATOR ) {
		if ( ca->sess.spectatorTime < cb->sess.spectatorTime ) {
			return -1;
		}
		if ( ca->sess.spectatorTime > cb->sess.spectatorTime ) {
			return 1;
		}
		return 0;
	}
	if ( ca->sess.sessionTeam == TEAM_SPECTATOR ) {
		return 1;
	}
	if ( cb->sess.sessionTeam == TEAM_SPECTATOR ) {
		return -1;
	}

	if( g_gametype.integer == GT_WOLF_LMS ) {
		// then sort by score
		if ( ca->ps.persistant[PERS_SCORE]
			> cb->ps.persistant[PERS_SCORE] ) {
			return -1;
		}
		if ( ca->ps.persistant[PERS_SCORE]
			< cb->ps.persistant[PERS_SCORE] ) {
			return 1;
		}
	} else {
		int i, totalXP[2];

		for( totalXP[0] = totalXP[1] = 0, i = 0; i < SK_NUM_SKILLS; i++ ) {
			totalXP[0] += int( ca->sess.skillpoints[i] );
			totalXP[1] += int( cb->sess.skillpoints[i] );
		}

		// then sort by xp
		if ( totalXP[0] > totalXP[1] ) {
			return -1;
		}
		if ( totalXP[0] < totalXP[1] ) {
			return 1;
		}
	}
	return 0;
}

//bani - #184
//(relatively) sane replacement for OSP's Players_Axis/Players_Allies
void etpro_PlayerInfo( void ) {
	//128 bits
	char playerinfo[MAX_CLIENTS + 1];
	gentity_t *e;
	team_t playerteam;
	int i;
	int lastclient;

	memset( playerinfo, 0, sizeof( playerinfo ) );

	lastclient = -1;
	e = &g_entities[0];
	for ( i = 0; i < MAX_CLIENTS; i++, e++ ) {
		if( e->client == NULL || e->client->pers.connected == CON_DISCONNECTED ) {
			playerinfo[i] = '-';
			continue;
		}

		//keep track of highest connected/connecting client
		lastclient = i;

		if( e->inuse == qfalse ) {
			playerteam = TEAM_FREE;
		} else {
			playerteam = e->client->sess.sessionTeam;
		}
		playerinfo[i] = (char)'0' + playerteam;
	}
	//terminate the string, if we have any non-0 clients
	if( lastclient != -1 ) {
		playerinfo[lastclient+1] = (char)0;
	} else {
		playerinfo[0] = (char)0;
	}

	trap_Cvar_Set( "P", playerinfo );
}

/*
============
CalculateRanks

Recalculates the score ranks of all players
This will be called on every client connect, begin, disconnect, death,
and team change.
============
*/
void CalculateRanks( void ) {
	int		i;
//	int		rank;
//	int		score;
//	int		newScore;
	char	teaminfo[TEAM_NUM_TEAMS][256];	// OSP

	level.follow1 = -1;
	level.follow2 = -1;
	level.numConnectedClients = 0;
	level.numNonSpectatorClients = 0;
	level.numPlayingClients = 0;
	level.voteInfo.numVotingClients = 0;		// don't count bots

	level.numFinalDead[0] = 0;		// NERVE - SMF
	level.numFinalDead[1] = 0;		// NERVE - SMF

	level.voteInfo.numVotingTeamClients[ 0 ] = 0;
	level.voteInfo.numVotingTeamClients[ 1 ] = 0;

	for ( i = 0; i < TEAM_NUM_TEAMS; i++ ) {
		if( i < 2 ) {
			level.numTeamClients[i] = 0;
		}
		teaminfo[i][0] = 0;			// OSP
	}

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected != CON_DISCONNECTED ) {
			int team = level.clients[i].sess.sessionTeam;

			level.sortedClients[level.numConnectedClients] = i;
			level.numConnectedClients++;

			if ( team != TEAM_SPECTATOR ) {
				level.numNonSpectatorClients++;
			
				// OSP
				Q_strcat(teaminfo[team], sizeof(teaminfo[team])-1, va("%d ", level.numConnectedClients));
			
				// decide if this should be auto-followed
				if ( level.clients[i].pers.connected == CON_CONNECTED ) {
					int teamIndex = level.clients[i].sess.sessionTeam == TEAM_AXIS ? 0 : 1;
					level.numPlayingClients++;
					if ( !(g_entities[i].r.svFlags & SVF_BOT) ) {
						level.voteInfo.numVotingClients++;
					}

					if( level.clients[i].sess.sessionTeam == TEAM_AXIS ||
						level.clients[i].sess.sessionTeam == TEAM_ALLIES ) {
						if( g_gametype.integer == GT_WOLF_LMS ) {
							if( g_entities[i].health <= 0 || level.clients[i].ps.pm_flags & PMF_LIMBO ) {
								level.numFinalDead[teamIndex]++;
							}
						} else {
							if( level.clients[i].ps.persistant[PERS_RESPAWNS_LEFT] == 0 && g_entities[i].health <= 0 ) {
								level.numFinalDead[teamIndex]++;
							}
						}

						level.numTeamClients[teamIndex]++;
						if ( !(g_entities[i].r.svFlags & SVF_BOT) ) {
							level.voteInfo.numVotingTeamClients[ teamIndex ]++;
						}
					}

					if ( level.follow1 == -1 ) {
						level.follow1 = i;
					} else if ( level.follow2 == -1 ) {
						level.follow2 = i;
					}
				}
			}
		}
	}

	// OSP
	for(i=0; i<TEAM_NUM_TEAMS; i++) {
		if(0 == teaminfo[i][0]) Q_strncpyz(teaminfo[i], "(None)", sizeof(teaminfo[i]));
	}

	qsort( level.sortedClients, level.numConnectedClients, 
		sizeof(level.sortedClients[0]), SortRanks );

	// set the CS_SCORES1/2 configstrings, which will be visible to everyone
//	trap_SetConfigstring( CS_SCORES1, va("%i", level.teamScores[TEAM_AXIS] ) );
//	trap_SetConfigstring( CS_SCORES2, va("%i", level.teamScores[TEAM_ALLIES] ) );

	trap_SetConfigstring( CS_FIRSTBLOOD, va("%i", level.firstbloodTeam ) );
	trap_SetConfigstring( CS_ROUNDSCORES1, va("%i", g_axiswins.integer ) );
	trap_SetConfigstring( CS_ROUNDSCORES2, va("%i", g_alliedwins.integer ) );

	//bani - #184
	etpro_PlayerInfo();

	// if we are at the intermission, send the new info to everyone
	if( cvars::gameState.ivalue == GS_INTERMISSION ) {
		SendScoreboardMessageToAllClients();
	} else {
		// see if it is time to end the level
		CheckExitRules();
	}
}


/*
========================================================================

MAP CHANGING

========================================================================
*/

/*
========================
SendScoreboardMessageToAllClients

Do this at BeginIntermission time and whenever ranks are recalculated
due to enters/exits/forced team changes
========================
*/
void SendScoreboardMessageToAllClients( void ) {
	int		i;

	for(i=0; i<level.numConnectedClients; i++) {
		if(level.clients[level.sortedClients[i]].pers.connected == CON_CONNECTED &&
            !(g_entities[level.sortedClients[i]].r.svFlags & SVF_BOT)) {
			level.clients[level.sortedClients[i]].wantsscore = qtrue;
		}
	}
}

/*
========================
MoveClientToIntermission

When the intermission starts, this will be called for all players.
If a new client connects, this will be called after the spawn function.
========================
*/
void MoveClientToIntermission( gentity_t *ent ) {
//	float			timeLived;

	// take out of follow mode if needed
	if ( ent->client->sess.spectatorState == SPECTATOR_FOLLOW ) {
		StopFollowing( ent );
	}

	/*if ( ent->client->sess.sessionTeam == TEAM_AXIS || ent->client->sess.sessionTeam == TEAM_ALLIES ) {
		timeLived = (level.time - ent->client->pers.lastSpawnTime) * 0.001f;
	
		G_AddExperience( ent, min((timeLived * timeLived) * 0.00005f, 5) );
	}*/

	// move to the spot
	VectorCopy( level.intermission_origin, ent->s.origin );
	VectorCopy( level.intermission_origin, ent->client->ps.origin );
	VectorCopy (level.intermission_angle, ent->client->ps.viewangles);
	ent->client->ps.pm_type = PM_INTERMISSION;

	// clean up powerup info
	// memset( ent->client->ps.powerups, 0, sizeof(ent->client->ps.powerups) );

	// Clear limbo and follow flags to prevent camera issues during intermission
	// Players who died before intermission have both PMF_LIMBO and PMF_FOLLOW set
	// These must be cleared to ensure proper camera positioning at end of map
	ent->client->ps.pm_flags &= ~PMF_LIMBO;
	ent->client->ps.pm_flags &= ~PMF_FOLLOW;

	ent->client->ps.eFlags = 0;
	ent->s.eFlags = 0;
	ent->s.eType = ET_GENERAL;
	ent->s.modelindex = 0;
	ent->s.loopSound = 0;
	ent->s.event = 0;
	ent->s.events[0] = ent->s.events[1] = ent->s.events[2] = ent->s.events[3] = 0;		// DHM - Nerve
	ent->r.contents = 0;
	
	// Clear limbo camera portal positioning flags and origin2
	// Without this, players in limbo remain stuck viewing limbo camera during intermission
	ent->r.svFlags &= ~(SVF_SELF_PORTAL | SVF_SELF_PORTAL_EXCLUSIVE);
	VectorClear( ent->s.origin2 );
}

/*
==================
FindIntermissionPoint

This is also used for spectator spawns
==================
*/
void FindIntermissionPoint( void ) {
	gentity_t	*ent = NULL, *target;
	vec3_t		dir;
	char		cs[MAX_STRING_CHARS];		// DHM - Nerve
	char		*buf;						// DHM - Nerve
	int			winner;						// DHM - Nerve

	// NERVE - SMF - if the match hasn't ended yet, and we're just a spectator
	if( !level.intermissiontime ) {
		// try to find the intermission spawnpoint with no team flags set
		ent = G_Find( NULL, FOFS(classname), "info_player_intermission" );

		for( ; ent; ent = G_Find (ent, FOFS(classname), "info_player_intermission") ) {
			if( !ent->spawnflags )
				break;
		}
	}

	trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
	buf = Info_ValueForKey( cs, "winner" );
	winner = atoi( buf );

	// Change from scripting value for winner (0==AXIS, 1==ALLIES) to spawnflag value
	if( winner == 0 ) {
		winner = TEAM_AXIS;
	} else {
		winner = TEAM_ALLIES;
	}


	if( !ent ) {
		ent = G_Find( NULL, FOFS(classname), "info_player_intermission" );
		while( ent ) {
			if( ent->spawnflags & winner ) {
				break;
			}

			ent = G_Find( ent, FOFS(classname), "info_player_intermission" );
		}
	}

	if( !ent ) {	// the map creator forgot to put in an intermission point...
		SelectSpawnPoint ( vec3_origin, level.intermission_origin, level.intermission_angle );
	} else {
		VectorCopy( ent->s.origin, level.intermission_origin );
		VectorCopy( ent->s.angles, level.intermission_angle );
		// if it has a target, look towards it
		if ( ent->target ) {
			target = G_PickTarget( ent->target );
			if ( target ) {
				VectorSubtract( target->s.origin, level.intermission_origin, dir );
				vectoangles( dir, level.intermission_angle );
			}
		}
	}

}

/*
==================
BeginIntermission
==================
*/

namespace {
constexpr int MV_MAX = 9;
int mvAge[MV_MAX];
int mvNextNotice = 0;
int mvWinner=-1, mvResultUntil=0, mvFinalCounts[MV_MAX]={};
char mvMaps[MV_MAX][64];
int mvCount = 0, mvDeadline = 0;
int mvBallot[MAX_CLIENTS], mvLast[MAX_CLIENTS];
bool mvActive = false;
bool MVEligible(int i) {
    return i >= 0 && i < level.maxclients && level.clients[i].pers.connected == CON_CONNECTED &&
        !(g_entities[i].r.svFlags & SVF_BOT) &&
        (level.clients[i].sess.sessionTeam == TEAM_AXIS || level.clients[i].sess.sessionTeam == TEAM_ALLIES);
}
bool MVSafe(const char* s) {
    if (!*s || strlen(s) >= sizeof(mvMaps[0])) return false;
    for (; *s; ++s) if (!((*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z') ||
        (*s >= '0' && *s <= '9') || *s == '_' || *s == '-')) return false;
    return true;
}
void MVList(int client) {
    trap_SendServerCommand(client, "print \"^3PARAZIT Map Voting: use /mapvote NUMBER\n\"");
    for (int i=0; i<mvCount; ++i)
        trap_SendServerCommand(client, va("print \"^7%d. %s\n\"", i+1, mvMaps[i]));
}
bool MVContains(const char* list, const char* name) {
    char copy[MAX_STRING_CHARS];
    Q_strncpyz(copy,list,sizeof(copy));
    char* p=copy;
    while (*p) {
        while (*p && *p <= ' ') ++p;
        if (!*p) break;
        char* start=p;
        while (*p && *p > ' ') ++p;
        if (*p) *p++=0;
        if (!Q_stricmp(start,name)) return true;
    }
    return false;
}

struct RotationPolicy {
    int humans = 0;
    int hour = 0;
    char maps[MAX_STRING_CHARS] = {};
    char limits[MAX_STRING_CHARS] = {};
    char hours[MAX_STRING_CHARS] = {};

    RotationPolicy() {
        for (int i = 0; i < level.maxclients; ++i) {
            if (MVEligible(i)) ++humans;
        }
        int threshold = trap_Cvar_VariableIntegerValue("g_parazitRotationThreshold");
        if (threshold < 1) threshold = 1;
        if (threshold > MAX_CLIENTS) threshold = MAX_CLIENTS;
        trap_Cvar_VariableStringBuffer(humans < threshold ? "g_parazitRotationSmallMaps" :
                                      "g_parazitRotationLargeMaps", maps, sizeof(maps));
        trap_Cvar_VariableStringBuffer("g_parazitRotationLimits", limits, sizeof(limits));
        trap_Cvar_VariableStringBuffer("g_parazitRotationHours", hours, sizeof(hours));
        if (*hours) {
            qtime_t now{};
            trap_RealTime(&now);
            hour = now.tm_hour;
        }
    }

    bool allowsRange(const char* rules, const char* map, int value, int bound, bool daily) const {
        std::istringstream input(rules);
        std::string entry;
        while (input >> entry) {
            const auto colon = entry.find(':');
            if (colon == std::string::npos || Q_stricmp(entry.substr(0, colon).c_str(), map)) continue;
            const auto dash = entry.find('-', colon + 1);
            if (dash == std::string::npos) continue;
            const auto lower = entry.substr(colon + 1, dash - colon - 1);
            const auto upper = entry.substr(dash + 1);
            if (lower.empty() || lower.size() > 2 || upper.empty() || upper.size() > 2 ||
                lower.find_first_not_of("0123456789") != std::string::npos ||
                upper.find_first_not_of("0123456789") != std::string::npos) continue;
            const int minimum = atoi(lower.c_str());
            const int maximum = atoi(upper.c_str());
            if (minimum > bound || maximum > bound) continue;
            if (daily) {
                if (minimum == maximum) return true;
                return minimum < maximum ? value >= minimum && value < maximum
                                         : value >= minimum || value < maximum;
            }
            if (minimum <= maximum) return value >= minimum && value <= maximum;
        }
        return true;
    }

    bool allows(const char* map) const {
        return allowsRange(limits, map, humans, MAX_CLIENTS, false) &&
               allowsRange(hours, map, hour, 23, true);
    }
};

constexpr char FILL_BOT_PREFIX[] = "PRZ-Fill-";

bool IsRotationFillBot(int slot) {
    const auto& client = level.clients[slot];
    if (!(g_entities[slot].r.svFlags & SVF_BOT)) return false;
    const std::string name = client.pers.netname;
    const size_t prefixLength = sizeof(FILL_BOT_PREFIX) - 1;
    return name.size() == prefixLength + 2 && name.compare(0, prefixLength, FILL_BOT_PREFIX) == 0 &&
        name.find_first_not_of("0123456789", prefixLength) == std::string::npos;
}

void PRZRosterFrame() {
    if (g_gametype.integer != GT_WOLF || level.match_pause != PAUSE_NONE ||
        level.time < level.parazitRosterCheckTime || level.time - level.startTime < 10000) return;
    level.parazitRosterCheckTime = level.time + 5000;

    const int state = cvars::gameState.ivalue;
    const bool warmup = state == GS_WARMUP || state == GS_WARMUP_COUNTDOWN ||
        state == GS_WAITING_FOR_PLAYERS;
    if (!warmup && state != GS_PLAYING) return;
    int botTarget = trap_Cvar_VariableIntegerValue("g_parazitBotTarget");
    int difficulty = trap_Cvar_VariableIntegerValue("g_parazitBotDifficulty");
    bool mapTarget = false;
    char mapSettings[MAX_STRING_CHARS];
    trap_Cvar_VariableStringBuffer("g_parazitBotMaps", mapSettings, sizeof(mapSettings));
    std::istringstream overrides(mapSettings);
    std::string override;
    while (overrides >> override) {
        const auto colon = override.find(':');
        if (colon == std::string::npos || Q_stricmp(override.substr(0,colon).c_str(), level.rawmapname)) continue;
        const auto second = override.find(':', colon + 1);
        const auto target = override.substr(colon + 1, second - colon - 1);
        if (target.empty() || target.size() > 2 || target.find_first_not_of("0123456789") != std::string::npos)
            continue;
        botTarget = atoi(target.c_str());
        mapTarget = true;
        if (second != std::string::npos && override.size() == second + 2 &&
            override[second + 1] >= '0' && override[second + 1] <= '6')
            difficulty = override[second + 1] - '0';
        break;
    }
    const int balanceMode = trap_Cvar_VariableIntegerValue("g_parazitTeamBalance");
    if (botTarget <= 0 && !mapTarget && balanceMode <= 0) return;

    int humans[TEAM_NUM_TEAMS] = {};
    int playing[TEAM_NUM_TEAMS] = {};
    int classes[TEAM_NUM_TEAMS][PC_COVERTOPS + 1] = {};
    int occupied = 0;
    int fillBot[TEAM_NUM_TEAMS] = {-1, -1, -1, -1};
    bool usedNames[100] = {};
    for (int i = 0; i < level.maxclients; ++i) {
        const auto& client = level.clients[i];
        if (client.pers.connected == CON_DISCONNECTED && !g_entities[i].inuse) continue;
        ++occupied;
        const auto team = client.sess.sessionTeam;
        if (IsRotationFillBot(i)) {
            usedNames[atoi(client.pers.netname + sizeof(FILL_BOT_PREFIX) - 1)] = true;
            if (team >= TEAM_FREE && team < TEAM_NUM_TEAMS) fillBot[team] = i;
        }
        if (client.pers.connected != CON_CONNECTED || (team != TEAM_AXIS && team != TEAM_ALLIES)) continue;
        ++playing[team];
        const int playerClass = client.sess.latchPlayerType;
        if (playerClass >= PC_SOLDIER && playerClass <= PC_COVERTOPS) ++classes[team][playerClass];
        if (MVEligible(i)) ++humans[team];
    }

    const int total = playing[TEAM_AXIS] + playing[TEAM_ALLIES];
    if (!g_OmniBotEnable.integer || !IsOmnibotLoaded()) {
        // Drop any managed fill bots if Omni-bot was disabled or unloaded
        // during the map; carried bots are also rejected in ClientConnect.
        for (int team = 0; team < TEAM_NUM_TEAMS; ++team) {
            if (fillBot[team] >= 0)
                trap_DropClient(fillBot[team], "Omni-bot disabled", 0);
        }
        level.parazitRosterDifficulty = 0;
    } else if (botTarget > 0 || mapTarget) {
        if (difficulty >= 1 && difficulty <= 6 && difficulty != level.parazitRosterDifficulty &&
            Bot_Interface_SetManagedDifficulty(difficulty)) level.parazitRosterDifficulty = difficulty;
        int reserve = trap_Cvar_VariableIntegerValue("g_parazitBotReserve");
        if (reserve < 1) reserve = 1;
        if (reserve > level.maxclients) reserve = level.maxclients;
        const int slots = level.maxclients - reserve;
        int target = std::clamp(botTarget, 0, slots);
        if (g_maxGameClients.integer > 0 && target > g_maxGameClients.integer) {
            target = g_maxGameClients.integer;
        }
        const team_t small = playing[TEAM_AXIS] <= playing[TEAM_ALLIES] ? TEAM_AXIS : TEAM_ALLIES;
        const team_t large = small == TEAM_AXIS ? TEAM_ALLIES : TEAM_AXIS;
        if (occupied > slots || total > target) {
            const int slot = fillBot[TEAM_SPECTATOR] >= 0 ? fillBot[TEAM_SPECTATOR] :
                fillBot[large] >= 0 ? fillBot[large] : fillBot[small];
            if (slot >= 0) {
                trap_DropClient(slot, "PARAZIT reserved player slot", 0);
                return;
            }
        } else if (occupied < slots && total < target &&
                   fillBot[TEAM_SPECTATOR] < 0 && !teamInfo[small].team_lock) {
            int playerClass = PC_SOLDIER;
            for (int type = PC_MEDIC; type <= PC_COVERTOPS; ++type) {
                if (classes[small][type] < classes[small][playerClass]) playerClass = type;
            }
            for (int id = 0; id < 100; ++id) {
                if (!usedNames[id]) {
                    if (Bot_Interface_AddManagedBot(small, playerClass, va("%s%02d", FILL_BOT_PREFIX, id))) return;
                    break;
                }
            }
        }
    }

    if (balanceMode <= 0 || (state == GS_PLAYING && balanceMode < 2) ||
        (g_maxGameClients.integer > 0 && total >= g_maxGameClients.integer)) return;
    const bool countBots = trap_Cvar_VariableIntegerValue("g_parazitBalanceCountBots") != 0;
    const int* population = countBots ? playing : humans;
    const int threshold = std::clamp(trap_Cvar_VariableIntegerValue("g_parazitBalanceThreshold"), 2, MAX_CLIENTS);
    const int skillThreshold = std::clamp(trap_Cvar_VariableIntegerValue("g_parazitBalanceSkill"), 0, 100);
    const int minPlayers = std::clamp(trap_Cvar_VariableIntegerValue("g_parazitBalanceMinPlayers"), 2, MAX_CLIENTS);
    if (humans[TEAM_AXIS] + humans[TEAM_ALLIES] < minPlayers) return;
    const bool useEloBalance = trap_Cvar_VariableIntegerValue("g_parazitBalanceUseElo") != 0;
    const team_t larger = population[TEAM_AXIS] >= population[TEAM_ALLIES] ? TEAM_AXIS : TEAM_ALLIES;
    const team_t smaller = larger == TEAM_AXIS ? TEAM_ALLIES : TEAM_AXIS;
    const auto canMove = [&](int slot) {
        return MVEligible(slot) && (warmup || (level.clients[slot].ps.pm_flags & PMF_LIMBO)) &&
               !cmd::entityHasPermission(&g_entities[slot], priv::base::balanceImmunity);
    };
    const auto move = [](int slot, team_t team) {
        if (!SetTeam(&g_entities[slot], team == TEAM_AXIS ? "axis" : "allies",
                     qtrue, WP_NONE, WP_NONE, qfalse)) return false;
        trap_SendServerCommand(slot, "print \"PARAZIT moved you to balance the teams.\n\"");
        G_LogPrintf("PARAZIT Team Balance: moved client %d to %s\n", slot, team == TEAM_AXIS ? "Axis" : "Allies");
        return true;
    };
    if (population[larger] - population[smaller] < threshold) {
        if (!warmup || skillThreshold == 0 || humans[TEAM_AXIS] != humans[TEAM_ALLIES] ||
            humans[TEAM_AXIS] < 2 || level.time < level.parazitSkillBalanceTime ||
            teamInfo[TEAM_AXIS].team_lock || teamInfo[TEAM_ALLIES].team_lock) return;
        int skill[MAX_CLIENTS] = {};
        int teamSkill[TEAM_NUM_TEAMS] = {};
        for (int i = 0; i < level.maxclients; ++i) {
            if (!MVEligible(i)) continue;
            const auto& session = level.clients[i].sess;
            int64_t kills = session.kills;
            int64_t deaths = session.deaths;
            const int user = parazit::authenticatedPlayerId(i);
            parazit::PlayerTotals totals;
            if (user && parazit::g_database && parazit::g_database->readPlayerTotals(user, totals) &&
                (totals.values[parazit::PlayerTotals::Kills] || totals.values[parazit::PlayerTotals::Deaths])) {
                kills = totals.values[parazit::PlayerTotals::Kills];
                deaths = totals.values[parazit::PlayerTotals::Deaths];
            }
            kills = std::clamp<int64_t>(kills, 0, 1000000000);
            deaths = std::clamp<int64_t>(deaths, 0, 1000000000);
            int computedSkill = static_cast<int>(100 * (kills + 2) / (kills + deaths + 4));
            if (useEloBalance && user && parazit::g_database) {
                int elo = 1000, eloMatches = 0;
                if (parazit::g_database->readPlayerElo(user, elo, eloMatches) && eloMatches > 0)
                    computedSkill = std::clamp((elo - 500) / 20, 0, 100);
            }
            skill[i] = computedSkill;
            teamSkill[session.sessionTeam] += skill[i];
        }
        const int difference = teamSkill[TEAM_AXIS] - teamSkill[TEAM_ALLIES];
        if (abs(difference) < skillThreshold * humans[TEAM_AXIS]) return;
        int axis = -1, allies = -1, best = abs(difference);
        for (int i = 0; i < level.maxclients; ++i) {
            if (!canMove(i) || level.clients[i].sess.sessionTeam != TEAM_AXIS) continue;
            for (int j = 0; j < level.maxclients; ++j) {
                if (!canMove(j) || level.clients[j].sess.sessionTeam != TEAM_ALLIES) continue;
                const int gap = abs(difference - 2 * (skill[i] - skill[j]));
                if (gap >= best) continue;
                axis = i;
                allies = j;
                best = gap;
            }
        }
        if (axis >= 0 && move(axis, TEAM_ALLIES)) {
            if (!move(allies, TEAM_AXIS)) move(axis, TEAM_AXIS);
            level.parazitSkillBalanceTime = level.time + 30000;
        }
        return;
    }
    if (teamInfo[smaller].team_lock) return;
    int candidate = -1;
    for (int i = 0; i < level.maxclients; ++i) {
        if (!canMove(i)) continue;
        const auto& client = level.clients[i];
        if (client.sess.sessionTeam != larger) continue;
        if (candidate == -1 || client.pers.joinedTeamTime > level.clients[candidate].pers.joinedTeamTime) {
            candidate = i;
        }
    }
    if (candidate >= 0) move(candidate, smaller);
}

int MVAge(const char* history, const char* name) {
    char copy[MAX_STRING_CHARS];
    Q_strncpyz(copy,history,sizeof(copy));
    char* p=copy; int age=0;
    while (*p) {
        while (*p && *p <= ' ') ++p;
        if (!*p) break;
        char* start=p;
        while (*p && *p > ' ') ++p;
        if (*p) *p++=0;
        ++age;
        if (!Q_stricmp(start,name)) return age;
    }
    return 1000;
}
void MVState() {
    int counts[MV_MAX]={};
    for(int i=0;i<level.maxclients;++i) if(MVEligible(i)&&mvBallot[i]>=0&&mvBallot[i]<mvCount) ++counts[mvBallot[i]];
    if(mvWinner>=0) for(int j=0;j<mvCount;++j) counts[j]=mvFinalCounts[j];
    for(int i=0;i<level.maxclients;++i) {
        if(!MVEligible(i)) continue;
        char data[MAX_STRING_CHARS];
        Com_sprintf(data,sizeof(data),"parazitmv %d %d %d %d",mvCount,mvWinner>=0?mvResultUntil:mvDeadline,mvBallot[i],mvWinner);
        for(int j=0;j<mvCount;++j) {
            char item[96];
            Com_sprintf(item,sizeof(item)," %s %d",mvMaps[j],counts[j]);
            strcat(data,item);
        }
        trap_SendServerCommand(i,data);
    }
}
// The engine filesystem keeps this file in the writable mod homepath.
void MVLoadHistory(char* history, int size) {
    if(!trap_Cvar_VariableIntegerValue("g_parazitMapVotePersistHistory")) return;
    fileHandle_t f=0;
    int len=trap_FS_FOpenFile("parazit-mapvote-history.txt",&f,FS_READ);
    if(!f) return;
    if(len>0 && len<size) {
        char data[MAX_STRING_CHARS]={};
        trap_FS_Read(data,len,f);
        data[len]=0;
        // Reject incomplete writes and unexpected bytes.
        if(data[len-1]=='\n' && !memchr(data,0,len)) {
            data[len-1]=0;
            Q_strncpyz(history,data,size);
        }
    }
    trap_FS_FCloseFile(f);
}
void MVSaveHistory(const char* history) {
    if(!trap_Cvar_VariableIntegerValue("g_parazitMapVotePersistHistory")) return;
    fileHandle_t f=0;
    trap_FS_FOpenFile("parazit-mapvote-history.txt",&f,FS_WRITE);
    if(!f) { G_LogPrintf("PARAZIT Map Voting: cannot write history\n"); return; }
    trap_FS_Write(history,strlen(history),f);
    trap_FS_Write("\n",1,f);
    trap_FS_FCloseFile(f);
}
void MVBegin() {
    mvActive = false; mvCount = 0; mvWinner=-1; mvResultUntil=0;
    for (int i=0; i<MAX_CLIENTS; ++i) { mvBallot[i]=-1; mvLast[i]=-1; }
    const bool voting = trap_Cvar_VariableIntegerValue("g_parazitMapVote") != 0;
    const bool rotating = trap_Cvar_VariableIntegerValue("g_parazitRotation") != 0;
    if (g_gametype.integer != GT_WOLF || (!voting && !rotating)) return;
    bool human=false;
    for (int i=0; i<level.maxclients; ++i) if (MVEligible(i)) human=true;
    if (!human) return;
    char list[MAX_STRING_CHARS], excluded[MAX_STRING_CHARS], history[MAX_STRING_CHARS], updated[MAX_STRING_CHARS];
    trap_Cvar_VariableStringBuffer("g_parazitMapVoteMaps", list, sizeof(list));
    trap_Cvar_VariableStringBuffer("g_parazitMapVoteExclude", excluded, sizeof(excluded));
    trap_Cvar_VariableStringBuffer("g_parazitMapVoteHistory", history, sizeof(history));
    if(!*history) MVLoadHistory(history,sizeof(history));
    updated[0]=0;
    if (MVSafe(level.rawmapname)) Q_strncpyz(updated,level.rawmapname,sizeof(updated));
    char* hp=history;
    int kept=0;
    while (*hp && kept<12) {
        while (*hp && *hp <= ' ') ++hp;
        if (!*hp) break;
        char* start=hp;
        while (*hp && *hp > ' ') ++hp;
        if (*hp) *hp++=0;
        if (!MVSafe(start) || MVContains(updated,start)) continue;
        if (strlen(updated)+strlen(start)+2>=sizeof(updated)) break;
        if (*updated) strcat(updated," ");
        strcat(updated,start); ++kept;
    }
    trap_Cvar_Set("g_parazitMapVoteHistory",updated);
    MVSaveHistory(updated);
    if (!voting) return;
    int maxMaps=trap_Cvar_VariableIntegerValue("g_parazitMapVoteMaxMaps");
    if (maxMaps<2) maxMaps=2;
    if (maxMaps>MV_MAX) maxMaps=MV_MAX;
    int minAge=trap_Cvar_VariableIntegerValue("g_parazitMapVoteMinAge");
    if (minAge<0) minAge=0;
    if (minAge>12) minAge=12;
    char seen[MAX_STRING_CHARS]={};
    int eligible=0;
    const bool shuffle=trap_Cvar_VariableIntegerValue("g_parazitMapVoteRandom")!=0;
    const bool populationFilter = trap_Cvar_VariableIntegerValue("g_parazitRotation") &&
        trap_Cvar_VariableIntegerValue("g_parazitRotationFilterVotes");
    const RotationPolicy rotation;
    char* p=list;
    while (*p && (shuffle || mvCount<maxMaps)) {
        while (*p && *p <= ' ') ++p;
        if (!*p) break;
        char* start=p;
        while (*p && *p > ' ') ++p;
        if (*p) *p++=0;
        if (!MVSafe(start) || !Q_stricmp(start,level.rawmapname)) continue;
        if (populationFilter && (!rotation.allows(start) ||
            (*rotation.maps && !MVContains(rotation.maps, start)))) continue;
        int age=MVAge(updated,start);
        if (MVContains(excluded,start) || age<=minAge) continue;
        if (MVContains(seen,start)) continue;
        if (strlen(seen)+strlen(start)+2>=sizeof(seen)) break;
        if (*seen) strcat(seen," ");
        strcat(seen,start);
        fileHandle_t f=0;
        int len=trap_FS_FOpenFile(va("maps/%s.bsp",start), &f, FS_READ);
        if (f) trap_FS_FCloseFile(f);
        if (len<=0 || !f) continue;
        ++eligible;
        int slot=mvCount<maxMaps?mvCount++:rand()%eligible;
        if(slot>=maxMaps) continue;
        mvAge[slot]=age;
        Q_strncpyz(mvMaps[slot],start,sizeof(mvMaps[0]));
    }
    if (mvCount<2) return;
    int seconds=trap_Cvar_VariableIntegerValue("g_parazitMapVoteTime");
    if (!seconds) seconds=25;
    if (seconds<10) seconds=10;
    if (seconds>60) seconds=60;
    mvDeadline=level.time+seconds*1000;
    mvActive=true;
    mvNextNotice=level.time;
    MVList(-1);
    MVState();
}
bool MVWait() {
    if (!mvActive) return false;
    for (int i=0;i<level.maxclients;++i) if (!MVEligible(i)) mvBallot[i]=-1;
    if (!trap_Cvar_VariableIntegerValue("g_parazitMapVote") || g_gametype.integer!=GT_WOLF || level.ref_allready) {
        mvActive=false; trap_SendServerCommand(-1,"parazitmv 0"); return false;
    }
    if (level.time<mvDeadline && level.time>=mvNextNotice) {
        trap_SendServerCommand(-1,va("cp \"^3Map Voting: ^7%d seconds left\nUse /mapvote NUMBER\"", (mvDeadline-level.time+999)/1000));
        mvNextNotice=level.time+5000;
        MVState();
    }
    if(level.time<mvDeadline) return true;
    if(mvWinner<0) {
        for(int j=0;j<mvCount;++j) mvFinalCounts[j]=0;
        for(int i=0;i<level.maxclients;++i) if(MVEligible(i)&&mvBallot[i]>=0&&mvBallot[i]<mvCount) ++mvFinalCounts[mvBallot[i]];
        for(int j=0;j<mvCount;++j) if(mvFinalCounts[j]>0&&(mvWinner<0||mvFinalCounts[j]>mvFinalCounts[mvWinner]||(mvFinalCounts[j]==mvFinalCounts[mvWinner]&&mvAge[j]>mvAge[mvWinner]))) mvWinner=j;
        if(mvWinner<0) return false;
        int seconds=trap_Cvar_VariableIntegerValue("g_parazitMapVoteResultTime");
        if(seconds<=0) seconds=4;
        if(seconds>15) seconds=15;
        mvResultUntil=level.time+seconds*1000;
        MVState();
    }
    return level.time<mvResultUntil;
}
// Population-aware fallback rotation; a valid map vote takes precedence.
bool PRZRotationExit() {
    if(g_gametype.integer!=GT_WOLF || !trap_Cvar_VariableIntegerValue("g_parazitRotation")) return false;
    RotationPolicy rotation;
    char excluded[MAX_STRING_CHARS], history[MAX_STRING_CHARS], weights[MAX_STRING_CHARS];
    trap_Cvar_VariableStringBuffer("g_parazitMapVoteExclude",excluded,sizeof(excluded));
    trap_Cvar_VariableStringBuffer("g_parazitMapVoteHistory",history,sizeof(history));
    if (!*history) MVLoadHistory(history,sizeof(history));
    trap_Cvar_VariableStringBuffer("g_parazitRotationWeights",weights,sizeof(weights));
    const int minimumAge = std::clamp(trap_Cvar_VariableIntegerValue("g_parazitRotationMinAge"), 0, 12);
    const int historyCutoff = minimumAge + (MVContains(history, level.rawmapname) ? 1 : 0);
    const bool popularity = trap_Cvar_VariableIntegerValue("g_parazitRotationPopularity") != 0;
    const bool ratingWeight = trap_Cvar_VariableIntegerValue("g_parazitRotationUseRating") != 0;
    const bool weighted = *weights || popularity || ratingWeight;
    char first[MAX_QPATH]={}, next[MAX_QPATH]={};
    int cumulative = 0;
    std::set<std::string> weightedMaps;
    bool afterCurrent=false;
    char* p=rotation.maps;
    while(*p) {
        while(*p && *p<=' ') ++p;
        if(!*p) break;
        char* name=p;
        while(*p && *p>' ') ++p;
        if(*p) *p++=0;
        if(!MVSafe(name)) continue;
        if(!Q_stricmp(name,level.rawmapname)) { afterCurrent=true; continue; }
        if (MVContains(excluded,name) || !rotation.allows(name) ||
            (minimumAge && MVAge(history,name) <= historyCutoff)) continue;
        fileHandle_t f=0;
        int len=trap_FS_FOpenFile(va("maps/%s.bsp",name),&f,FS_READ);
        if(f) trap_FS_FCloseFile(f);
        if(len<=0 || !f) continue;
        if (weighted) {
            std::string key = name;
            str::toLower(key);
            if (!weightedMaps.insert(key).second) continue;
            int weight = 1;
            std::istringstream input(weights);
            std::string entry;
            while (input >> entry) {
                const auto colon = entry.find(':');
                if (colon == std::string::npos || Q_stricmp(entry.substr(0,colon).c_str(),name)) continue;
                const auto value = entry.substr(colon + 1);
                if (value.empty() || value.size() > 3 || value.find_first_not_of("0123456789") != std::string::npos)
                    continue;
                const int configured = atoi(value.c_str());
                if (configured < 1 || configured > 100) continue;
                weight = configured;
                break;
            }
            if (popularity && parazit::g_database)
                weight += std::clamp(parazit::g_database->mapPopularity(name), 0, 100);
            if (trap_Cvar_VariableIntegerValue("g_parazitRotationUseRating") && parazit::g_database) {
                double average = 0.0;
                int votes = 0;
                if (parazit::g_database->readMapRating(name, average, votes) && votes > 0)
                    weight += std::clamp(static_cast<int>(average * 10.0 + 0.5), 0, 50);
            }
            cumulative += weight;
            if (double(rand()) * cumulative < double(weight) * (RAND_MAX + 1.0))
                Q_strncpyz(first,name,sizeof(first));
        } else {
            if(!*first) Q_strncpyz(first,name,sizeof(first));
            if(afterCurrent) { Q_strncpyz(next,name,sizeof(next)); break; }
        }
    }
    const char* chosen=*next?next:first;
    if(!*chosen) return false;
    G_LogPrintf("PARAZIT Rotation: %d humans, next map %s\n",rotation.humans,chosen);
    trap_SendConsoleCommand(EXEC_APPEND,va("map %s\n",chosen));
    return true;
}
bool MVExit() {
    if (!mvActive) return false;
    mvActive=false;
    trap_SendServerCommand(-1,"parazitmv 0");
    if (g_gametype.integer!=GT_WOLF || !trap_Cvar_VariableIntegerValue("g_parazitMapVote") || level.time<mvDeadline) return false;
    int counts[MV_MAX]={};
    for (int i=0;i<level.maxclients;++i) if (MVEligible(i) && mvBallot[i]>=0 && mvBallot[i]<mvCount) ++counts[mvBallot[i]];
    int best=-1;
    for (int i=0;i<mvCount;++i) if (counts[i]>0 && (best<0 || counts[i]>counts[best] || (counts[i]==counts[best] && mvAge[i]>mvAge[best]))) best=i;
    if(mvWinner>=0) { best=mvWinner; for(int j=0;j<mvCount;++j) counts[j]=mvFinalCounts[j]; }
    if (best<0) return false;
    if (parazit::g_database && trap_Cvar_VariableIntegerValue("g_parazitRotationPopularity")) {
        for (int i = 0; i < mvCount; ++i) parazit::g_database->addMapVotes(mvMaps[i], counts[i]);
    }
    for (int i=0;i<mvCount;++i)
        trap_SendServerCommand(-1,va("print \"^7%s: %d votes\n\"",mvMaps[i],counts[i]));
    G_LogPrintf("PARAZIT Map Voting: %s won with %d votes\n",mvMaps[best],counts[best]);
    trap_SendConsoleCommand(EXEC_APPEND,va("map %s\n",mvMaps[best]));
    return true;
}
}
void G_ParazitMapVoteClear(int i) {
    if (i>=0 && i<MAX_CLIENTS) { mvBallot[i]=-1; mvLast[i]=-1; }
}
void G_ParazitMapVoteCommand(int i) {
    if (!mvActive || level.time>=mvDeadline || !MVEligible(i)) return;
    if (mvLast[i]>=0 && level.time-mvLast[i]<1000) return;
    mvLast[i]=level.time;
    char arg[16]; trap_Argv(1,arg,sizeof(arg));
    if (trap_Argc()!=2 || arg[0]<'1' || arg[0]>'9' || arg[1] || arg[0]-'1'>=mvCount) { MVList(i); return; }
    mvBallot[i]=arg[0]-'1';
    MVState();
    trap_SendServerCommand(i,va("print \"^2Vote recorded: %s\n\"",mvMaps[mvBallot[i]]));
}

void BeginIntermission( void ) {
	int			i;
	gentity_t	*client;

	if (level.parazitIntermissionStarted || level.parazitExitQueued ||
        cvars::gameState.ivalue == GS_INTERMISSION) return;
    level.parazitIntermissionStarted = qtrue;
    G_LogPrintf("PARAZIT intermission: begin\n");

	// Jaybird - Custom intermission time
	if (g_intermissionTime.integer >= 0) {
		level.intermissiontime = level.time - ((60 * 1000) - (g_intermissionTime.integer * 1000));
	}
	else {
		level.intermissiontime = level.time;
	}

	trap_SetConfigstring( CS_INTERMISSION_START_TIME, va( "%i", level.intermissiontime ) );
	char winnerInfo[MAX_STRING_CHARS];
	trap_GetConfigstring(CS_MULTI_MAPWINNER, winnerInfo, sizeof(winnerInfo));
	const char* winner = Info_ValueForKey(winnerInfo, "winner");
	const int winningTeam = !strcmp(winner, "0") ? TEAM_AXIS :
	                        !strcmp(winner, "1") ? TEAM_ALLIES : TEAM_FREE;
    G_LogPrintf("PARAZIT intermission: statistics\n");
    parazit::finishPlayerStatistics(winningTeam);
    parazit::roadmap::onMatchFinished(winningTeam);
    G_LogPrintf("PARAZIT intermission: game state\n");
    cvars::gameState.set(GS_INTERMISSION);

	FindIntermissionPoint();

	// move all clients to the intermission point
	for (i=0 ; i< level.maxclients ; i++) {
		client = g_entities + i;
		if (!client->inuse || !client->client || client->client->pers.connected != CON_CONNECTED)
			continue;
		MoveClientToIntermission( client );
	}

	// send the current scoring to all clients
	SendScoreboardMessageToAllClients();

	// Display some final statistics
	G_BinocWar( qtrue );		// Binocular War
	G_DisplayLastKill();		// Last kill of the map
	G_LSFinalizeMap();			// Killing spree record
	G_ParazitFunnyBotRoundEnd(winningTeam);
	G_ParazitFunnyBotRecap();
	MVBegin();
    G_LogPrintf("PARAZIT intermission: complete\n");
}


/*
=============
ExitLevel

When the intermission has been exited, the server is either killed
or moved to a new level based on the "nextmap" cvar 

=============
*/
void ExitLevel (void) {
    if (level.parazitExitQueued) return;
    level.parazitExitQueued = qtrue;
	int		i;
	gclient_t *cl;

	if (MVExit()) { /* winning map queued */ }
	else if (PRZRotationExit()) { /* population-aware map queued */ }
	else if( g_gametype.integer == GT_WOLF_CAMPAIGN ) {
        if (level.currentCampaign < 0 || level.currentCampaign >= level.campaignCount ||
            level.currentCampaign >= MAX_CAMPAIGNS) {
            G_LogPrintf("PARAZIT campaign: invalid campaign index; transition stopped\n");
            return;
        }
		g_campaignInfo_t *campaign = &g_campaigns[level.currentCampaign];

        if (campaign->mapCount < 1 || campaign->mapCount > MAX_MAPS_PER_CAMPAIGN ||
            campaign->current < 0 || campaign->current >= campaign->mapCount ||
            Q_stricmp(campaign->mapnames[campaign->current], level.rawmapname)) {
            G_LogPrintf("PARAZIT campaign: invalid current map; transition stopped\n");
            return;
        }
        const int next = G_CampaignPlayableMap(campaign, campaign->current + 1);
        if (next >= 0) {
            trap_Cvar_Set("g_currentCampaignMap", va("%i", next));
            G_LogPrintf("PARAZIT campaign: %s map %d -> %s\n", campaign->shortname, next + 1, campaign->mapnames[next]);
            trap_SendConsoleCommand(EXEC_APPEND, va("map %s\n", campaign->mapnames[next]));
        } else {
            char command[MAX_STRING_CHARS];
            trap_Cvar_VariableStringBuffer("nextcampaign", command, sizeof(command));
            if (*command) {
                G_LogPrintf("PARAZIT campaign: %s completed; next campaign\n", campaign->shortname);
                trap_SendConsoleCommand(EXEC_APPEND, "vstr nextcampaign\n");
            } else {
                const int first = G_CampaignPlayableMap(campaign, 0);
                if (first < 0) {
                    G_LogPrintf("PARAZIT campaign: no playable BSPs; transition stopped\n");
                    return;
                }
                // Stock ET single-campaign loop. Log it explicitly: a silent
                // wrap looks like a restart bug (e.g. Campaign I returning to
                // goldrush-gals when the remaining BSPs are missing and no
                // nextcampaign rotation chain is defined).
                G_LogPrintf("PARAZIT campaign: %s completed; no nextcampaign defined; restarting campaign at %s\n",
                    campaign->shortname, campaign->mapnames[first]);
                trap_Cvar_Set("g_currentCampaignMap", va("%i", first));
                trap_SendConsoleCommand(EXEC_APPEND, va("map %s\n", campaign->mapnames[first]));
            }
        }
	} else if( g_gametype.integer == GT_WOLF_LMS ) {
		if( level.lmsDoNextMap ) {
			trap_SendConsoleCommand( EXEC_APPEND, "vstr nextmap\n" );
		} else {
			trap_SendConsoleCommand( EXEC_APPEND, "map_restart 0\n" );
		}
	} else {
		trap_SendConsoleCommand( EXEC_APPEND, "vstr nextmap\n" );
	}
	level.changemap = NULL;
	level.intermissiontime = 0;

	// reset all the scores so we don't enter the intermission again
	level.teamScores[TEAM_AXIS] = 0;
	level.teamScores[TEAM_ALLIES] = 0;
	if( g_gametype.integer != GT_WOLF_CAMPAIGN ) {
		for ( i=0 ; i< g_maxclients.integer ; i++ ) {
			cl = level.clients + i;
			if ( cl->pers.connected != CON_CONNECTED ) {
				continue;
			}
			cl->ps.persistant[PERS_SCORE] = 0;
		}
	}

	// we need to do this here before chaning to CON_CONNECTING
	G_WriteSessionData( qfalse );

	// change all client states to connecting, so the early players into the
	// next level will know the others aren't done reconnecting
	for (i=0 ; i< g_maxclients.integer ; i++) {

		if ( level.clients[i].pers.connected == CON_CONNECTED ) {
			level.clients[i].pers.connected = CON_CONNECTING;
			trap_UnlinkEntity(&g_entities[i]);
		}
	}

	G_LogPrintf( "ExitLevel: executed\n" );
}

/*
=================
G_LogPrintf

Print to the logfile with a time stamp if it is open
=================
*/
void QDECL G_LogPrintf( const char *fmt, ... ) {
	va_list		argptr;
	char		string[4096];
	int			min, tens, sec, l;

	sec = level.time / 1000;

	min = sec / 60;
	sec -= min * 60;
	tens = sec / 10;
	sec -= tens * 10;

	// When LOGOPTS_REALTIME is set, prepend real-time timestamp
	if ( g_logOptions.integer & (LOGOPTS_REALTIME | LOGOPTS_REALTIME_LEGACY) ) {
		time_t now = time( NULL );
		struct tm* lt = localtime( &now );
		char stime[32];
		if (!lt || !strftime( stime, sizeof(stime), "%Y-%m-%d %H:%M:%S", lt ))
			Q_strncpyz(stime, "time unavailable", sizeof(stime));
		Com_sprintf( string, sizeof(string), "[%s] %i:%i%i ", stime, min, tens, sec );
	} else {
		Com_sprintf( string, sizeof(string), "%i:%i%i ", min, tens, sec );
	}

	l = strlen( string );

	va_start( argptr, fmt );
	Q_vsnprintf( string + l, sizeof( string ) - l, fmt, argptr );
	va_end( argptr );

	if ( g_dedicated.integer ) {
		G_Printf( "%s", string + l );
	}

	if ( !level.logFile ) {
		return;
	}

	trap_FS_Write( string, strlen( string ), level.logFile );
}
//bani
void QDECL G_LogPrintf( const char *fmt, ... )_attribute((format(printf,1,2)));

/*
================
LogExit

Append information about this game to the log file
================
*/
void LogExit( const char *string ) {
	int				i;
	gclient_t		*cl;
	char			cs[MAX_STRING_CHARS];

	// NERVE - SMF - do not allow LogExit to be called in non-playing gamestate
	if ( cvars::gameState.ivalue != GS_PLAYING )
		return;

	G_LogPrintf( "Exit: %s\n", string );
	G_ParazitAnnounceMVP();

	level.intermissionQueued = level.time;

	// this will keep the clients from playing any voice sounds
	// that will get cut off when the queued intermission starts
	trap_SetConfigstring( CS_INTERMISSION, "1" );

	for( i = 0; i < level.numConnectedClients; i++ ) {
		int		ping;

		cl = &level.clients[level.sortedClients[i]];

		// rain - #105 - use G_MakeUnready instead
		G_MakeUnready(&g_entities[level.sortedClients[i]]);

		if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		if ( cl->pers.connected == CON_CONNECTING ) {
			continue;
		}

		// CHRUKER: b016 - Make sure all the stats are recalculated and accurate
		G_CalcRank( cl );

		ping = cl->ps.ping < 999 ? cl->ps.ping : 999;

		G_LogPrintf( "score: %i  ping: %i  client: %i %s\n", cl->ps.persistant[PERS_SCORE], ping, level.sortedClients[i], cl->pers.netname );
	}

	// CHRUKER: b016 - Moved here because we needed the stats to be up-to-date before sending
	G_LogPrintf( "red:%i blue:%i\n", level.teamScores[TEAM_AXIS], level.teamScores[TEAM_ALLIES] );
	
	// NERVE - SMF - send gameCompleteStatus message to master servers
	trap_SendConsoleCommand( EXEC_APPEND, "gameCompleteStatus\n" ); // b016

	// NERVE - SMF
	if( g_gametype.integer == GT_WOLF_STOPWATCH ) {
		char	cs[MAX_STRING_CHARS];
		int		winner, defender;

		trap_GetConfigstring( CS_MULTI_INFO, cs, sizeof(cs) );
		defender = atoi( Info_ValueForKey( cs, "defender" ) );

		trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
		winner = atoi( Info_ValueForKey( cs, "winner" ) );

		// NERVE - SMF
		if ( !g_currentRound.integer ) {
			if ( winner == defender ) {
				// if the defenders won, use default timelimit
				char limit[MAX_CVAR_VALUE_STRING];
				trap_Cvar_VariableStringBuffer( "timelimit", limit, sizeof(limit) );
				trap_Cvar_Set( "g_nextTimeLimit", limit );
			}
			else {
				// use remaining time as next timer
				trap_Cvar_Set( "g_nextTimeLimit", va( "%f", (level.timeCurrent - level.startTime) / 60000.f ) );
			}
		}
		else {
			// reset timer
			trap_Cvar_Set( "g_nextTimeLimit", "0" );
		}

		trap_Cvar_Set( "g_currentRound", va( "%i", !g_currentRound.integer ) );

		//bani - #113
		bani_storemapxp();
	}
	// -NERVE - SMF

	else if( g_gametype.integer == GT_WOLF_CAMPAIGN ) {
		char	cs[MAX_STRING_CHARS];
		int		winner;
		int		highestskillpoints, highestskillpointsclient, j, teamNum;
		int highestskillpointsincrease; // CHRUKER: b017 - Preventing medals from being handed out left and right

		trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
		winner = atoi( Info_ValueForKey( cs, "winner" ) );

        const bool validCampaign = level.currentCampaign >= 0 &&
            level.currentCampaign < level.campaignCount &&
            level.currentCampaign < MAX_CAMPAIGNS;
		if( validCampaign && winner == 0 ) {
			g_axiswins.integer |= (1 << g_campaigns[level.currentCampaign].current);
			trap_Cvar_Set( "g_axiswins", va( "%i", g_axiswins.integer ) );
			trap_Cvar_Update( &g_axiswins );
		} else if( validCampaign && winner == 1 ) {
			g_alliedwins.integer |= (1 << g_campaigns[level.currentCampaign].current);
			trap_Cvar_Set( "g_alliedwins", va( "%i", g_alliedwins.integer ) );
			trap_Cvar_Update( &g_alliedwins );
		}

		trap_SetConfigstring( CS_ROUNDSCORES1, va("%i", g_axiswins.integer ) );
		trap_SetConfigstring( CS_ROUNDSCORES2, va("%i", g_alliedwins.integer ) );

		//bani - #113
		bani_storemapxp();

		// award medals
		for( teamNum = TEAM_AXIS; teamNum <= TEAM_ALLIES; teamNum++ ) {
			for( i = 0; i < SK_NUM_SKILLS; i++ ) {
				highestskillpoints = 0;
				highestskillpointsincrease = 0; // CHRUKER: b017 - Preventing medals from being handed out left and right
				highestskillpointsclient = -1;
				for( j = 0; j < level.numConnectedClients; j++ ) {
					cl = &level.clients[level.sortedClients[j]];

					if( cl->sess.sessionTeam != teamNum )
						continue;

					// CHRUKER: b017 - Make sure the player got some skills
					if( cl->sess.skill[i] < 1 )
						continue;
					
					// CHRUKER: b017 - Only battlesense and light weapons medals are awarded to the highest score
					// Class medals get awarded to best ones.
					if ( i == SK_BATTLE_SENSE || i == SK_LIGHT_WEAPONS ) {
						if( cl->sess.skillpoints[i] > highestskillpoints ) {
							highestskillpoints = int( cl->sess.skillpoints[i] );
							highestskillpointsclient = j;
						}
					} else {
						if( (cl->sess.skillpoints[i] - cl->sess.startskillpoints[i]) > highestskillpointsincrease ) {
							highestskillpointsincrease = int( cl->sess.skillpoints[i] - cl->sess.startskillpoints[i] );
							highestskillpointsclient = j;
						}
					} // b017
				}

				if( highestskillpointsclient >= 0 ) {
					// highestskillpointsclient is the first client that has this highest
					// score. See if there are more clients with this same score. If so,
					// give them medals too
					for( j = highestskillpointsclient; j < level.numConnectedClients; j++ ) {
						cl = &level.clients[level.sortedClients[j]];

						if( cl->sess.sessionTeam != teamNum )
							continue;

						// CHRUKER: b017 - Make sure the player got some skills
						if( cl->sess.skill[i] < 1 )
							continue;
						
						// CHRUKER: b017 - Only battlesense and light weapons medals are awarded to the highest score
						// Class medals get awarded to best ones.
						if ( i == SK_BATTLE_SENSE || i == SK_LIGHT_WEAPONS ) {
							if( cl->sess.skillpoints[i] == highestskillpoints ) {
								cl->sess.medals[i]++;

								ClientUserinfoChanged( level.sortedClients[j] );
							}
						} else {
							if( (cl->sess.skillpoints[i] - cl->sess.startskillpoints[i]) == highestskillpointsincrease ) {
								cl->sess.medals[i]++;
								ClientUserinfoChanged( level.sortedClients[j] );
							}
						} // b017
					}
				}
			}
		}
	} else if( g_gametype.integer == GT_WOLF_LMS ) {
		int		winner;
		int		roundLimit = g_lms_roundlimit.integer < 3 ? 3 : g_lms_roundlimit.integer;
		int		numWinningRounds = (roundLimit / 2) + 1;

		roundLimit -= 1;	// -1 as it starts at 0

		trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
		winner = atoi( Info_ValueForKey( cs, "winner" ) );

		if( winner == -1 ) {
			// who drew first blood?
			if( level.firstbloodTeam == TEAM_AXIS )
				winner = 0;
			else
				winner = 1;
		}

		if( winner == 0 ) {
			trap_Cvar_Set( "g_axiswins", va( "%i", g_axiswins.integer + 1 ) );
			trap_Cvar_Update( &g_axiswins );
		} else {
			trap_Cvar_Set( "g_alliedwins", va( "%i", g_alliedwins.integer + 1 ) );
			trap_Cvar_Update( &g_alliedwins );
		}

		if( g_currentRound.integer >= roundLimit || g_axiswins.integer == numWinningRounds || g_alliedwins.integer == numWinningRounds ) {
			trap_Cvar_Set( "g_currentRound", "0" );
			if( g_lms_currentMatch.integer + 1 >= g_lms_matchlimit.integer ) {
				trap_Cvar_Set( "g_lms_currentMatch", "0" );
				level.lmsDoNextMap = qtrue;
			} else {
				trap_Cvar_Set( "g_lms_currentMatch", va( "%i", g_lms_currentMatch.integer + 1 ) );
				level.lmsDoNextMap = qfalse;
			}
		} else {
			trap_Cvar_Set( "g_currentRound", va( "%i", g_currentRound.integer + 1 ) );
			trap_Cvar_Update( &g_currentRound );
		}
	} else if( g_gametype.integer == GT_WOLF ) {

		//bani - #113
		bani_storemapxp();
	}

	Bot_Util_SendTrigger(NULL, NULL, "Round End.", "roundend");
	G_BuildEndgameStats();
}


/*
=================
CheckIntermissionExit

The level will stay at the intermission for a minimum of 5 seconds
If all players wish to continue, the level will then exit.
If one or more players have not acknowledged the continue, the game will
wait 10 seconds before going on.
=================
*/
void CheckIntermissionExit( void ) {
    if (level.parazitExitQueued) return;
    int &fActions = level.parazitIntermissionActions;
	qboolean exit = qtrue;
	int i;
	// rain - for #105
	gclient_t *cl;
	int ready = 0, notReady = 0;

	// OSP - end-of-level auto-actions
	//		  maybe make the weapon stats dump available to single player?
	if(!(fActions & EOM_WEAPONSTATS) && level.time - level.intermissiontime > 300) {
		G_matchInfoDump(EOM_WEAPONSTATS);
		fActions |= EOM_WEAPONSTATS;
	}
	if(!(fActions & EOM_MATCHINFO) && level.time - level.intermissiontime > 800) {
		G_matchInfoDump(EOM_MATCHINFO);
		fActions |= EOM_MATCHINFO;
	}

	for( i = 0; i < level.numConnectedClients; i++ ) {
		// rain - #105 - spectators and people who are still loading
		// don't have to be ready at the end of the round.
		// additionally, make readypercent apply here.

		cl = level.clients + level.sortedClients[i];

		if ( cl->pers.connected != CON_CONNECTED || cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		} else if ( cl->pers.ready || ( g_entities[level.sortedClients[i]].r.svFlags & SVF_BOT ) ) {
			ready++;
		} else {
			notReady++;
		}
	}


	if (MVWait()) return;
	if (mvActive) { ExitLevel(); return; }

	// rain - #105 - use the same code as the beginning of round ready to
	// decide whether enough players are ready to exceed
	// match_readypercent
	// Jaybird - untied match_readypercent in favor of g_intermissionreadypercent
	if( level.ref_allready || ( ( ready + notReady > 0 ) && 100 * ready / ( ready + notReady ) >= g_intermissionReadyPercent.value ) ) {
		level.ref_allready = qfalse;
		exit = qtrue;
	} else {
		exit = qfalse;
	}

	// Gordon: changing this to a minute for now
	if( !exit && (level.time < level.intermissiontime + 60000) ) {
		return;
	}

	ExitLevel();
}

/*
=============
ScoreIsTied
=============
*/
qboolean ScoreIsTied( void ) {
	int		a;
	char	cs[MAX_STRING_CHARS];
	char	*buf;

	// DHM - Nerve :: GT_WOLF checks the current value of
		trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );

		buf = Info_ValueForKey( cs, "winner" );
		a = atoi( buf );

		return (a == -1) ? qtrue : qfalse;
}

qboolean G_ScriptAction_SetWinner( gentity_t *ent, char *params );

/*
=================
CheckExitRules

There will be a delay between the time the exit is qualified for
and the time everyone is moved to the intermission spot, so you
can see the last frag.
=================
*/
void CheckExitRules( void ) {
	char	cs[MAX_STRING_CHARS];

	// if at the intermission, wait for all non-bots to
	// signal ready, then go to next level
	if( cvars::gameState.ivalue == GS_INTERMISSION ) {
		CheckIntermissionExit ();
		return;
	}

	if ( level.intermissionQueued ) {
		level.intermissionQueued = 0;
		BeginIntermission();
		return;
	}

	if ( g_timelimit.value && !level.warmupEndTime ) {
		// OSP
		if((level.timeCurrent - level.startTime) >= (g_timelimit.value * 60000)) {
		// OSP

			// Check who has the most players alive
			if( g_gametype.integer == GT_WOLF_LMS ) {
				int axisSurvivors, alliedSurvivors;

				axisSurvivors = level.numTeamClients[0] - level.numFinalDead[0];
				alliedSurvivors = level.numTeamClients[1] - level.numFinalDead[1];

				//bani - if team was eliminated < 3 sec before round end, we _properly_ end it here
				if( level.teamEliminateTime ) {
					LogExit( va( "%s team eliminated.", level.lmsWinningTeam == TEAM_ALLIES ? "Axis" : "Allied" ) );
				}

				if( axisSurvivors == alliedSurvivors ) {
					// First blood wins
					if( level.firstbloodTeam == TEAM_AXIS ) {
						trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
						Info_SetValueForKey( cs, "winner", "0" );
						trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
						LogExit( "Axis team wins by drawing First Blood." );
						trap_SendServerCommand( -1, "print \"Axis team wins by drawing First Blood.\n\"");
					} else if( level.firstbloodTeam == TEAM_ALLIES ) {
						trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
						Info_SetValueForKey( cs, "winner", "1" );
						trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
						LogExit( "Allied team wins by drawing First Blood." );
						trap_SendServerCommand( -1, "print \"Allied team wins by drawing First Blood.\n\"");
					} else {
						// no winner yet - sudden death!
						return;
					}
				} else if( axisSurvivors > alliedSurvivors ) {
					trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
					Info_SetValueForKey( cs, "winner", "0" );
					trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
					LogExit( "Axis team has the most survivors." );
					trap_SendServerCommand( -1, "print \"Axis team has the most survivors.\n\"");
					return;
				} else {
					trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
					Info_SetValueForKey( cs, "winner", "1" );
					trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
					LogExit( "Allied team has the most survivors." );
					trap_SendServerCommand( -1, "print \"Allied team has the most survivors.\n\"");
					return;
				}
			} else {
				// check for sudden death 
				if ( ScoreIsTied() ) {
					// score is tied, so don't end the game
					return;
				}
			}

			if ( level.gameManager ) {
				G_Script_ScriptEvent( level.gameManager, "trigger", "timelimit_hit" );
			}

			// NERVE - SMF - do not allow LogExit to be called in non-playing gamestate
			// - This already happens in LogExit, but we need it for the print command
			if ( cvars::gameState.ivalue != GS_PLAYING )
				return;

			trap_SendServerCommand( -1, "print \"Timelimit hit.\n\"");
			LogExit( "Timelimit hit." );

			return;
		}
	}

	//bani - #444
	//i dont really get the point of the delay anyway, why not end it immediately like maxlives games?
	if( g_gametype.integer == GT_WOLF_LMS ) {
		if( !level.teamEliminateTime ) {
			if( level.numFinalDead[0] >= level.numTeamClients[0] && level.numTeamClients[0] > 0 ) {
				level.teamEliminateTime = level.time;
				level.lmsWinningTeam = TEAM_ALLIES;
				trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof( cs ) );
				Info_SetValueForKey( cs, "winner", "1" );
				trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
			} else if( level.numFinalDead[1] >= level.numTeamClients[1] && level.numTeamClients[1] > 0 ) {
				level.teamEliminateTime = level.time;
				level.lmsWinningTeam = TEAM_AXIS;
				trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof( cs ) );
				Info_SetValueForKey( cs, "winner", "0" );
				trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
			}
		} else if( level.teamEliminateTime + 3000 < level.time ) {
			LogExit( va( "%s team eliminated.", level.lmsWinningTeam == TEAM_ALLIES ? "Axis" : "Allied" ) );
		}
		return;
	}

	if ( level.numPlayingClients < 2 ) {
		return;
	}

	if( g_gametype.integer != GT_WOLF_LMS ) {
		if( g_maxlives.integer > 0 || g_axismaxlives.integer > 0 || g_alliedmaxlives.integer > 0 ) {
			if ( level.numFinalDead[0] >= level.numTeamClients[0] && level.numTeamClients[0] > 0 ) {
				trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
				Info_SetValueForKey( cs, "winner", "1" );
				trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
				LogExit( "Axis team eliminated." );
			}
			else if ( level.numFinalDead[1] >= level.numTeamClients[1] && level.numTeamClients[1] > 0 ) {
				trap_GetConfigstring( CS_MULTI_MAPWINNER, cs, sizeof(cs) );
				Info_SetValueForKey( cs, "winner", "0" );
				trap_SetConfigstring( CS_MULTI_MAPWINNER, cs );
				LogExit( "Allied team eliminated." );
			}
		}
	}
}



/*
========================================================================

FUNCTIONS CALLED EVERY FRAME

========================================================================
*/

void CheckWolfMP() {
    // check because we run 6 game frames before calling Connect and/or ClientBegin
    // for clients on a map_restart
    if(g_gametype.integer >= GT_WOLF) {
        if(cvars::gameState.ivalue == GS_PLAYING || cvars::gameState.ivalue == GS_INTERMISSION) {
            if(level.intermissiontime && cvars::gameState.ivalue != GS_INTERMISSION)
                cvars::gameState.set( GS_INTERMISSION );
            return;
        }

        // check warmup latch
        if(cvars::gameState.ivalue == GS_WARMUP) {
            if(!g_doWarmup.integer ||
              (level.numPlayingClients >= match_minplayers.integer &&
               level.lastRestartTime + 1000 < level.time && G_readyMatchState()))
            {
                level.warmupEndTime = 0;
                level.nextWarmupRestartTime = 0;
                cvars::gameState.set( GS_WARMUP_COUNTDOWN );
            }
        }

        // if the warmup time has counted down, restart
        if(cvars::gameState.ivalue == GS_WARMUP_COUNTDOWN) {
            if (!level.warmupEndTime ||
                level.warmupModificationCount != cvars::g_warmup.modificationCount) {
                level.warmupModificationCount = cvars::g_warmup.modificationCount;
                level.warmupEndTime = parazit::warmup::deadline(level.time, cvars::g_warmup.ivalue);
                level.nextWarmupRestartTime = 0;
                trap_SetConfigstring(CS_WARMUP, va("%i", level.warmupEndTime));
            }
            if (parazit::warmup::due(level.time, level.warmupEndTime, level.nextWarmupRestartTime)) {
                level.nextWarmupRestartTime = parazit::warmup::retry(level.time);
                trap_Cvar_Set("g_restarted", "1");
                trap_SendConsoleCommand(EXEC_APPEND, "map_restart 0\n");
                // Do not freeze G_RunFrame if the engine rejects this command.
            }
        }
    }
}

/*
==================
CheckVote
==================
*/
void CheckVote( void ) {
	if(!level.voteInfo.voteTime || level.voteInfo.vote_fn == NULL || level.time - level.voteInfo.voteTime < 1000) return;

	if(level.time - level.voteInfo.voteTime >= VOTE_TIME) {
		if( vote_voteBased.integer ) {
			// Voting percentage based
			int total;
			int pcnt = (level.voteInfo.vote_fn == G_StartMatch_v) ? 75 : vote_percent.integer;
            int voted = level.voteInfo.voteYes + level.voteInfo.voteNo;

			// Bounds check it
			if( pcnt > 99 )
				pcnt = 99;
			if( pcnt < 1 )
				pcnt = 1;

			if( level.voteInfo.vote_fn == G_Kick_v ) {
				gentity_t* other = &g_entities[ atoi( level.voteInfo.vote_value ) ];
				if( !other->client || other->client->sess.sessionTeam == TEAM_SPECTATOR ) {
					total = level.voteInfo.numVotingClients;
				} else {
					total = level.voteInfo.numVotingTeamClients[ other->client->sess.sessionTeam == TEAM_AXIS ? 0 : 1 ];
				}
			} else {
				total = level.voteInfo.numVotingClients;
			}

			if( voted >= vote_minPercent.integer * total / 100 && level.voteInfo.voteYes > pcnt * voted / 100 ) {
				// Do the action
				AP("cpm \"^5Vote passed!\n\"");
				G_LogPrintf("Vote Passed: %s\n", level.voteInfo.voteString);
				level.voteInfo.vote_fn(NULL, 0, NULL, NULL, qfalse);
			} else {
				// Vote failed
				AP(va("cpm \"^2Vote FAILED! ^3(%s)\n\"", level.voteInfo.voteString));
				G_LogPrintf("Vote Failed: %s\n", level.voteInfo.voteString);
			}
		} else {
			AP(va("cpm \"^2Vote FAILED! ^3(%s)\n\"", level.voteInfo.voteString));
			G_LogPrintf("Vote Failed: %s\n", level.voteInfo.voteString);
		}
	} else if( !vote_voteBased.integer ) {
		int pcnt = (level.voteInfo.vote_fn == G_StartMatch_v) ? 75 : vote_percent.integer;
		int total;

		if( pcnt > 99 ) {
			pcnt = 99;
		}
		if( pcnt < 1 ) {
			pcnt = 1;
		}

		if( level.voteInfo.vote_fn == G_Kick_v ) {
			gentity_t* other = &g_entities[ atoi( level.voteInfo.vote_value ) ];
			if( !other->client || other->client->sess.sessionTeam == TEAM_SPECTATOR ) {
				total = level.voteInfo.numVotingClients;
			} else {
				total = level.voteInfo.numVotingTeamClients[ other->client->sess.sessionTeam == TEAM_AXIS ? 0 : 1 ];
			}
		} else {
			total = level.voteInfo.numVotingClients;
		}

		if( level.voteInfo.voteYes > pcnt*total/100 ) {
			// execute the command, then remove the vote
			if(level.voteInfo.voteYes > total + 1) {
				// Don't announce some votes, as in comp mode, it is generally a ref
				// who is policing people who shouldn't be joining and players don't want
				// this sort of spam in the console
				if(level.voteInfo.vote_fn != G_Kick_v) {
					AP(va("cpm \"^5Referee changed setting! ^7(%s)\n\"", level.voteInfo.voteString));
				}
				G_LogPrintf("Referee Setting: %s\n", level.voteInfo.voteString);
			} else {
				AP("cpm \"^5Vote passed!\n\"");
				G_LogPrintf("Vote Passed: %s\n", level.voteInfo.voteString);
			}

			// Perform the passed vote
			level.voteInfo.vote_fn(NULL, 0, NULL, NULL, qfalse);

		} else if(level.voteInfo.voteNo && level.voteInfo.voteNo >= (100-pcnt)*total/100) {
			// same behavior as a no response vote
			AP(va("cpm \"^2Vote FAILED! ^3(%s)\n\"", level.voteInfo.voteString));
			G_LogPrintf("Vote Failed: %s\n", level.voteInfo.voteString);
		} else {
			// still waiting for a majority
			return;
		}
	}
	else {
		return;
	}

	level.voteInfo.voteTime = 0;
	trap_SetConfigstring(CS_VOTE_TIME, "");
}

/*
==================
CheckCvars
==================
*/
void CheckCvars( void ) {
	static int g_password_lastMod = -1;
	static int g_teamForceBalance_lastMod = -1;
	static int g_lms_teamForceBalance_lastMod = -1;

    if ( g_password.modificationCount != g_password_lastMod ) {
		g_password_lastMod = g_password.modificationCount;
		if ( *g_password.string && Q_stricmp( g_password.string, "none" ) ) {
			trap_Cvar_Set( "g_needpass", "1" );
		} else {
			trap_Cvar_Set( "g_needpass", "0" );
		}
	}

	if( g_gametype.integer == GT_WOLF_LMS ) {
		if( g_lms_teamForceBalance.modificationCount != g_lms_teamForceBalance_lastMod ) {
			g_lms_teamForceBalance_lastMod = g_lms_teamForceBalance.modificationCount;
			if ( g_lms_teamForceBalance.integer ) {
				trap_Cvar_Set( "g_balancedteams", "1" );
			} else {
				trap_Cvar_Set( "g_balancedteams", "0" );
			}
		}
	} else {
		if( g_teamForceBalance.modificationCount != g_teamForceBalance_lastMod ) {
			g_teamForceBalance_lastMod = g_teamForceBalance.modificationCount;
			if ( g_teamForceBalance.integer ) {
				trap_Cvar_Set( "g_balancedteams", "1" );
			} else {
				trap_Cvar_Set( "g_balancedteams", "0" );
			}
		}
	}
}

/*
=============
G_RunThink

Runs thinking code for this frame if necessary
=============
*/
void G_RunThink (gentity_t *ent) {
	int	thinktime;

	// OSP - If paused, push nextthink
	if(level.match_pause != PAUSE_NONE && (ent - g_entities) >= g_maxclients.integer &&
	  ent->nextthink > level.time && strstr(ent->classname, "DPRINTF_") == NULL) {
		ent->nextthink += level.time - level.previousTime;
	}

	// RF, run scripting
	if (ent->s.number >= MAX_CLIENTS) {
		G_Script_ScriptRun( ent );
	}

	thinktime = ent->nextthink;
	if (thinktime <= 0) {
		return;
	}
	if (thinktime > level.time) {
		return;
	}
	
	ent->nextthink = 0;
	if (!ent->think) {
		G_Error ( "NULL ent->think");
	}
	ent->think (ent);
}

void G_RunEntity( gentity_t* ent, int msec );

/*
======================
G_PositionEntityOnTag
======================
*/
qboolean G_PositionEntityOnTag( gentity_t *entity, gentity_t* parent, char *tagName ) {
	int				i;
	orientation_t	tag;
	vec3_t			axis[3];
	AnglesToAxis( parent->r.currentAngles, axis );

	VectorCopy( parent->r.currentOrigin, entity->r.currentOrigin );
	
	if(!trap_GetTag( -1, parent->tagNumber, tagName, &tag )) {
		return qfalse;
	}

	for ( i = 0 ; i < 3 ; i++ ) {
		VectorMA( entity->r.currentOrigin, tag.origin[i], axis[i], entity->r.currentOrigin );
	}

	if( entity->client && entity->s.eFlags & EF_MOUNTEDTANK ) {
		// zinx - moved tank hack to here
		// bani - fix tank bb
		// zinx - figured out real values, only tag_player is applied,
		// so there are two left:
		// mg42upper attaches to tag_mg42nest[mg42base] at:
		// 0.03125, -1.171875, 27.984375
		// player attaches to tag_playerpo[mg42upper] at:
		// 3.265625, -1.359375, 2.96875
		// this is a hack, by the way.
		entity->r.currentOrigin[0] += 0.03125 + 3.265625;
		entity->r.currentOrigin[1] += -1.171875 + -1.359375;
		entity->r.currentOrigin[2] += 27.984375 + 2.96875;
	}

	G_SetOrigin( entity, entity->r.currentOrigin );

	if( entity->r.linked && !entity->client ) {
		if( !VectorCompare( entity->oldOrigin, entity->r.currentOrigin ) ) {
			trap_LinkEntity( entity );
		}
	}

	return qtrue;
}

void G_TagLinkEntity( gentity_t* ent, int msec ) {
	gentity_t* parent = &g_entities[ent->s.torsoAnim];
	vec3_t move, amove;
	gentity_t* obstacle;
	vec3_t origin = { 0.0f, 0.0f, 0.0f };
	vec3_t angles;
	vec3_t v;

	if( ent->linkTagTime >= level.time ) {
		return;
	}

	G_RunEntity( parent, msec );

	if (!(parent->s.eFlags & EF_PATH_LINK)) {
		if( parent->s.pos.trType == TR_LINEAR_PATH ) {
			int pos;
			float frac;

			if((ent->backspline = BG_GetSplineData( parent->s.effect2Time, &ent->back )) == NULL) {
				return;
			}

			ent->backdelta = parent->s.pos.trDuration ? (level.time - parent->s.pos.trTime) / ((float)parent->s.pos.trDuration) : 0;

			if(ent->backdelta < 0.f) {
				ent->backdelta = 0.f;
			} else if(ent->backdelta > 1.f) {
				ent->backdelta = 1.f;
			}

			if(ent->back) {
				ent->backdelta = 1 - ent->backdelta;
			}

			pos = int(ent->backdelta * (MAX_SPLINE_SEGMENTS));
			if(pos >= MAX_SPLINE_SEGMENTS) {
				pos = MAX_SPLINE_SEGMENTS - 1;
				frac = ent->backspline->segments[pos].length;
			} else {
				frac = ((ent->backdelta * (MAX_SPLINE_SEGMENTS)) - pos) * ent->backspline->segments[pos].length;
			}
			

			VectorMA( ent->backspline->segments[pos].start, frac, ent->backspline->segments[pos].v_norm, v );
			if(parent->s.apos.trBase[0]) {
				BG_LinearPathOrigin2( parent->s.apos.trBase[0], &ent->backspline, &ent->backdelta, v, ent->back );
			}

			VectorCopy( v, origin );
			
			if(ent->s.angles2[0]) {
				BG_LinearPathOrigin2( ent->s.angles2[0], &ent->backspline, &ent->backdelta, v, ent->back );
			}

			VectorCopy( v, ent->backorigin );

			if(	ent->s.angles2[0] < 0 ) {
				VectorSubtract( v, origin, v );
				vectoangles( v, angles );
			} else if( ent->s.angles2[0] > 0 ){
				VectorSubtract( origin, v, v );
				vectoangles( v, angles );
			} else {
				VectorCopy( vec3_origin, origin );
			}

			ent->moving = qtrue;
		} else {
			ent->moving = qfalse;
		}
	} else {
		if(parent->moving) {
			VectorCopy( parent->backorigin, v );

			ent->back =			parent->back;
			ent->backdelta =	parent->backdelta;
			ent->backspline =	parent->backspline;

			VectorCopy( v, origin );
			
			if(ent->s.angles2[0]) {
				BG_LinearPathOrigin2( ent->s.angles2[0], &ent->backspline, &ent->backdelta, v, ent->back );
			}

			VectorCopy( v, ent->backorigin );

			if(	ent->s.angles2[0] < 0 ) {
				VectorSubtract( v, origin, v );
				vectoangles( v, angles );				
			} else if( ent->s.angles2[0] > 0 ){
				VectorSubtract( origin, v, v );
				vectoangles( v, angles );
			} else {
				VectorCopy( vec3_origin, origin );
			}

			ent->moving = qtrue;
		} else {
			ent->moving = qfalse;
		}
	}

	if( ent->moving ) {
		VectorSubtract( origin, ent->r.currentOrigin, move );
		VectorSubtract( angles, ent->r.currentAngles, amove );

		if(!G_MoverPush( ent, move, amove, &obstacle )) {
			script_mover_blocked( ent, obstacle );
		}

		VectorCopy( origin, ent->s.pos.trBase );
		VectorCopy( angles, ent->s.apos.trBase );
	} else {
		memset( &ent->s.pos, 0, sizeof( ent->s.pos ) );
		memset( &ent->s.apos, 0, sizeof( ent->s.apos ) );

		VectorCopy( ent->r.currentOrigin, ent->s.pos.trBase );
		VectorCopy( ent->r.currentAngles, ent->s.apos.trBase );
	}

	ent->linkTagTime = level.time;
}

void G_RunEntity( gentity_t* ent, int msec ) {
	if( ent->runthisframe ) {
		return;
	}

	ent->runthisframe = qtrue;

	if( !ent->inuse ) {
		return;
	}

	if( ent->tagParent ) {

		G_RunEntity( ent->tagParent, msec );

		if( ent->tagParent ) {
			if( G_PositionEntityOnTag( ent, ent->tagParent, ent->tagName ) ) {
				if( !ent->client ) {
					if( !ent->s.density) {
						BG_EvaluateTrajectory( &ent->s.apos, level.time, ent->r.currentAngles, qtrue, ent->s.effect2Time  );
						VectorAdd( ent->tagParent->r.currentAngles, ent->r.currentAngles, ent->r.currentAngles );
					} else {
						BG_EvaluateTrajectory( &ent->s.apos, level.time, ent->r.currentAngles, qtrue, ent->s.effect2Time  );
					}
				}
			}
		}
	} else if (ent->s.eFlags & EF_PATH_LINK ) {
		G_TagLinkEntity( ent, msec );
	}

	// ydnar: hack for instantaneous velocity
	VectorCopy( ent->r.currentOrigin, ent->oldOrigin );

	// check EF_NODRAW status for non-clients
	if( ent-g_entities > level.maxclients ) {
		if (ent->flags & FL_NODRAW) {
			ent->s.eFlags |= EF_NODRAW;
		} else {
			ent->s.eFlags &= ~EF_NODRAW;
		}
	}


	// clear events that are too old
	if ( level.time - ent->eventTime > EVENT_VALID_MSEC ) {
		if ( ent->s.event ) {
			ent->s.event = 0;
		}
		if ( ent->freeAfterEvent ) {
			// tempEntities or dropped items completely go away after their event
			G_FreeEntity( ent );
			return;
		} else if ( ent->unlinkAfterEvent ) {
			// items that will respawn will hide themselves after their pickup event
			ent->unlinkAfterEvent = qfalse;
			trap_UnlinkEntity( ent );
		}
	}

	// temporary entities don't think
	if( ent->freeAfterEvent ) {
		return;
	}

	// Arnout: invisible entities don't think
	// NOTE: hack - constructible one does
	if( ent->s.eType != ET_CONSTRUCTIBLE && ( ent->entstate == STATE_INVISIBLE || ent->entstate == STATE_UNDERCONSTRUCTION ) ) {
		// Gordon: we want them still to run scripts tho :p
		if (ent->s.number >= MAX_CLIENTS) {
			G_Script_ScriptRun( ent );
		}
		return;
	}

	if ( !ent->r.linked && ent->neverFree ) {
		return;
	}

	if ( ent->s.eType == ET_MISSILE 
		|| ent->s.eType == ET_FLAMEBARREL 
		|| ent->s.eType == ET_FP_PARTS
		|| ent->s.eType == ET_FIRE_COLUMN
		|| ent->s.eType == ET_FIRE_COLUMN_SMOKE
		|| ent->s.eType == ET_EXPLO_PART
		|| ent->s.eType == ET_RAMJET ) {

		// OSP - pausing
		if( level.match_pause == PAUSE_NONE ) {
			G_RunMissile( ent );
		} else {
			// During a pause, gotta keep track of stuff in the air
			ent->s.pos.trTime += level.time - level.previousTime;
			// Keep pulsing right for dynmamite
			if( ent->methodOfDeath == MOD_DYNAMITE ) {
				ent->s.effect1Time += level.time - level.previousTime;
			}
			G_RunThink(ent);
		}
		// OSP

		return;
	}

	// DHM - Nerve :: Server-side collision for flamethrower
	if( ent->s.eType == ET_FLAMETHROWER_CHUNK ) {
		G_RunFlamechunk( ent );
		
		// ydnar: hack for instantaneous velocity
		VectorSubtract( ent->r.currentOrigin, ent->oldOrigin, ent->instantVelocity );
		VectorScale( ent->instantVelocity, 1000.0f / msec, ent->instantVelocity );
		
		return;
	}

	if( ent->s.eType == ET_ITEM || ent->physicsObject ) {
		G_RunItem( ent );
		
		// ydnar: hack for instantaneous velocity
		VectorSubtract( ent->r.currentOrigin, ent->oldOrigin, ent->instantVelocity );
		VectorScale( ent->instantVelocity, 1000.0f / msec, ent->instantVelocity );
		
		return;
	}

	if ( ent->s.eType == ET_MOVER || ent->s.eType == ET_PROP)
	{
		G_RunMover( ent );
		
		// ydnar: hack for instantaneous velocity
		VectorSubtract( ent->r.currentOrigin, ent->oldOrigin, ent->instantVelocity );
		VectorScale( ent->instantVelocity, 1000.0f / msec, ent->instantVelocity );
		
		return;
	}
	
	if( ent-g_entities < MAX_CLIENTS ) {
		G_RunClient( ent );
		
		// ydnar: hack for instantaneous velocity
		VectorSubtract( ent->r.currentOrigin, ent->oldOrigin, ent->instantVelocity );
		VectorScale( ent->instantVelocity, 1000.0f / msec, ent->instantVelocity );
		
		return;
	}

	// OSP - multiview
	if( ent->s.eType == ET_PORTAL && G_smvRunCamera(ent) ) {
		return;
	}

	if((ent->s.eType == ET_HEALER || ent->s.eType == ET_SUPPLIER) && ent->target_ent) {
		ent->target_ent->s.onFireStart =	ent->health;
		ent->target_ent->s.onFireEnd =		ent->count;
	}

	G_RunThink( ent );
		
	// ydnar: hack for instantaneous velocity
	VectorSubtract( ent->r.currentOrigin, ent->oldOrigin, ent->instantVelocity );
	VectorScale( ent->instantVelocity, 1000.0f / msec, ent->instantVelocity );
}

/*
================
G_RunFrame

Advances the non-player objects in the world
================
*/
static void G_ParazitRandomEventsFrame( void ) {
	if (!g_parazitRandomEvents.integer || cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE) {
		parazitRandomEventEndTime = 0;
		if (parazitRandomEventActive || parazitEventSavedCvarCount || g_parazitDoubleXPActive)
			G_ParazitEndRandomEvent();
		parazitNextRandomEventTime = 0;
		return;
	}

	if (!parazitNextRandomEventTime)
		parazitNextRandomEventTime = level.time + parazit::clampRandomEventInterval(g_parazitRandomEventInterval.integer) * 1000;
	if (parazitRandomEventEndTime && level.time >= parazitRandomEventEndTime) {
		parazitRandomEventEndTime = 0;
		G_ParazitEndRandomEvent();
		parazitNextRandomEventTime = level.time + parazit::clampRandomEventInterval(g_parazitRandomEventInterval.integer) * 1000;
	}
	if (!parazitRandomEventEndTime && level.time >= parazitNextRandomEventTime) {
		const int mask = g_parazitRandomEventTypes.integer & ((1 << parazit::PARAZIT_EVENT_COUNT) - 1);
		parazitRandomEventType = parazit::randomEventTypeForChoice(mask, rand());
		if (parazitRandomEventType) {
			G_ParazitBeginRandomEvent( parazitRandomEventType );
			const int duration = parazit::clampRandomEventDuration(g_parazitRandomEventDuration.integer);
			parazitRandomEventEndTime = level.time + duration * 1000;
			trap_SendServerCommand(-1, va("print \"PARAZIT event: %s for %d seconds.\n\"",
				G_ParazitRandomEventName(parazitRandomEventType), duration));
		}
		parazitNextRandomEventTime = level.time + parazit::clampRandomEventInterval(g_parazitRandomEventInterval.integer) * 1000;
	}

	if (parazitRandomEventType) {
		for (int i = 0; i < level.maxclients; ++i) {
			gclient_t *client = &level.clients[i];
			if (client->pers.connected != CON_CONNECTED) continue;
			client->ps.gravity = (parazitRandomEventType == parazit::PARAZIT_EVENT_LOW_GRAVITY ||
				parazitRandomEventType == parazit::PARAZIT_EVENT_GRAVITY_AND_SPEED) ? g_gravity.integer / 2 : g_gravity.integer;
			client->ps.speed = (parazitRandomEventType == parazit::PARAZIT_EVENT_SPEED_MADNESS ||
				parazitRandomEventType == parazit::PARAZIT_EVENT_GRAVITY_AND_SPEED) ? g_speed.integer * 3 / 2 : g_speed.integer;
			if (parazitRandomEventType == parazit::PARAZIT_EVENT_RANDOM_WEAPON && client->ps.stats[STAT_HEALTH] > 0) {
				gentity_t *ent = &g_entities[i];
				if (client->pers.parazitEventWeapon <= WP_NONE)
					G_ParazitSelectEventWeapon( ent );
				if (client->pers.parazitEventWeapon > WP_NONE && client->ps.weapon != client->pers.parazitEventWeapon) {
					client->ps.weapon = (weapon_t)client->pers.parazitEventWeapon;
					client->ps.weaponstate = WEAPON_READY;
				}
			}
		}
		parazitRandomEventActive = qtrue;
	} else if (parazitRandomEventActive) {
		for (int i = 0; i < level.maxclients; ++i) {
			gclient_t *client = &level.clients[i];
			if (client->pers.connected != CON_CONNECTED) continue;
			client->ps.gravity = g_gravity.integer;
			client->ps.speed = g_speed.integer;
		}
		parazitRandomEventActive = qfalse;
	}
}

void G_RunFrame( int levelTime ) {
    stats::frame.sample( 1 );
    {
        parazit::perf::Scope timing(parazit::perf::Roadmap);
        parazit::roadmap::onFrame();
    }

    if (process.pendingReload) {
        // clear
        process.setPendingReload( false );

        time_t now = time( 0 );
        char fnow[32];
        strftime( fnow, sizeof(fnow), "%c", localtime( &now ));

        ostringstream msg;
        msg <<   "-------" 
            << "\n------- TIMESTAMP: " << fnow
            << "\n------- Action: RELOAD"
            << "\n------- Executing: !dbload"
            << "\n-------"
            << endl;
        trap_Print( msg.str().c_str() );

        G_DbLoad();
    }

    if (process.pendingShutdown) {
        // clear
        process.setPendingShutdown( false );

        time_t now = time( 0 );
        char fnow[32];
        strftime( fnow, sizeof(fnow), "%c", localtime( &now ));

        ostringstream msg;
        msg <<   "-------"
            << "\n------- TIMESTAMP: " << fnow
            << "\n------- Action: SHUTDOWN"
            << "\n------- Executing: killserver"
            << "\n------- Executing: quit"
            << "\n-------"
            << endl;
        trap_Print( msg.str().c_str() );

        trap_SendConsoleCommand( EXEC_APPEND, "killserver\n" );
        trap_SendConsoleCommand( EXEC_APPEND, "quit\n" );
    }

    BG_updateAmmoTable();

    int i, msec;

	G_UpdateUptime();

	// if we are waiting for the level to restart, do nothing
	if ( level.restarted ) {
		return;
	}

	// Handling of pause offsets
	if( level.match_pause == PAUSE_NONE ) {
		level.timeCurrent = levelTime - level.timeDelta;
	} else {
		level.timeDelta = levelTime - level.timeCurrent;
		if((level.time % 500) == 0) {
			// FIXME: set a PAUSE cs and let the client adjust their local starttimes
			//        instead of this spam
			trap_SetConfigstring(CS_LEVEL_START_TIME, va("%i", level.startTime + level.timeDelta));
		}
	}

	level.frameTime = trap_Milliseconds();

	level.framenum++;
	level.previousTime = level.time;
	level.time = levelTime;

	msec = level.time - level.previousTime;

    if (level.parazitCampaignCheckpointPending && !level.parazitExitQueued && level.time - level.startTime >= 1000) {
        SaveCampaignCheckpoint421();
        level.parazitCampaignCheckpointPending = qfalse;
    }

	level.axisBombCounter -= msec;
	level.alliedBombCounter -= msec;

	if( level.axisBombCounter < 0 ) {
		level.axisBombCounter = 0;
	}
	if( level.alliedBombCounter < 0 ) {
		level.alliedBombCounter = 0;
	}
	
	// get any cvar changes
	G_UpdateCvars();
    parazit::assistant::Frame();
    G_420Frame();
	G_ParazitRandomEventsFrame();
	vpnblocker::frame();
	antirush::frame();

	for( i = 0; i < level.num_entities; i++ ) {
		g_entities[i].runthisframe = qfalse;
	}

    parazit::perf::Scope entitiesTiming(parazit::perf::Entities);
    // process molotov chunks
    molotov::runChunks();

    // PRZAC: Run frame update for anticheat system
    przac::Server::frame();

	// go through all allocated objects
	for( i = 0; i < level.num_entities; i++ ) {
		G_RunEntity( &g_entities[ i ], msec );
	}

    entitiesTiming.finish();
    parazit::perf::Scope clientsTiming(parazit::perf::Clients);
    // Deliver queued client disconnects after reliable acknowledgement.
    SEngine::processClientDrops();

    // prune global ghosts.
    AbstractHitModel::ghostPrune();

	for (i = 0; i < level.numConnectedClients; i++)
        g_clientObjects[ level.sortedClients[i] ].run();

    clientsTiming.finish();
    parazit::perf::Scope maintenanceTiming(parazit::perf::Maintenance);
    // NERVE - SMF
    CheckWolfMP();

    // AntiRush: check if antirush timer has expired
    G_AntiRushCheck();

	// see if it is time to end the level
	CheckExitRules();

	// update to team status?
	CheckTeamStatus();
	G_smvAutoFillViews();
	PRZRosterFrame();
	G_ParazitFunnyBotTick();
	parazit::ReviewSync();
    {
        parazit::perf::Scope timing(parazit::perf::Statistics);
        parazit::samplePlayerStatistics();
    }

	// cancel vote if timed out
	CheckVote();

	// for tracking changes
	CheckCvars();

	G_UpdateTeamMapData();

	if(level.gameManager) {
		int landmines[4], tripmines[4];
		G_CountTeamExplosives(landmines, tripmines);
		level.gameManager->s.otherEntityNum = MAX_TEAM_LANDMINES - landmines[TEAM_AXIS];
		level.gameManager->s.otherEntityNum2 = MAX_TEAM_LANDMINES - landmines[TEAM_ALLIES];
		level.gameManager->s.effect1Time = MAX_TEAM_TRIPMINES - tripmines[TEAM_AXIS];
		level.gameManager->s.effect2Time = MAX_TEAM_TRIPMINES - tripmines[TEAM_ALLIES];
	}

	// Jaybird - Parazit per-server-frame stuff.
	G_Banners();
	G_BinocWar(qfalse);
    cmd::CrazyGravity::run();
	G_Update_CS_Airstrikes();

    maintenanceTiming.finish();
    {
        parazit::perf::Scope timing(parazit::perf::Sync);
        G_ProcessPendingCommands();
    }

	// Call Lua et_RunFrame callback
    {
        parazit::perf::Scope timing(parazit::perf::Lua);
        G_LuaHook_RunFrame(levelTime);
    }

	// record the time at the end of this frame - it should be about
	// the time the next frame begins - when the server starts
	// accepting commands from connected clients
	level.frameStartTime = trap_Milliseconds();
}
