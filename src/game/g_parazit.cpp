#include <bgame/parazit_compat.h>
#include <bgame/parazit_chat_shortcuts.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <bgame/ncs_transport.h>
#include <bgame/impl.h>
#include <game/parazit_database.h>
#include <game/parazit_globals.h>
#include <game/parazit_globals.h>
#include <game/parazit_projectile_rules.h>
#include <game/parazit_funny_bot_rules.h>
#include <game/parazit_funny_names.h>
#include <game/parazit_ai_human.h>
#include <game/parazit_ai_assistant.h>
#include <game/parazit_ai_profanity.h>
#include <game/parazit_ai_personality.h>
#include <game/parazit_ai_events.h>
#include <game/parazit_ai_commentator.h>
#include <game/parazit_progression_rules.h>
#include <game/parazit_competitive_rules.h>
#include <game/parazit_perf_rules.h>
#include <game/parazit_sysinfo.h>
#include <cgame/parazit_objective_rules.h>
#include <game/cmd/CustomCommand.h>
#include <game/g_weaponscripts.h>
#include <game/przac/przac_server.h>
#include <bgame/chat_text.h>
#include <omnibot/et/g_etbot_interface.h>
bool FunnyAIAuxSend(int slot, const std::string& text, const char* tag, bool priority = false);
void FunnyAIEmitCommentary(const parazit::ai::Commentary& c);

std::string G_HudMessagePolicy();
bool G_CustomHudAnnouncement();

/*
====================
G_TeamMaxLandMines
====================
*/
int G_TeamMaxLandMines() {
	if (cvars::g_maxLandmines.ivalue < 0)
		return 10;
	return cvars::g_maxLandmines.ivalue;
}

/*
====================
G_TeamMaxTripmines
====================
*/
int G_TeamMaxTripmines() {
	if (cvars::g_maxTripmines.ivalue < 0)
		return 3;
	return cvars::g_maxTripmines.ivalue;
}

/*
====================
G_TeamMaxArtillery
====================
*/
int G_TeamMaxArtillery() {
	if (team_maxArtillery.integer < 0 || team_maxArtillery.integer > 6)
		return 6;
	return team_maxArtillery.integer;
}

/*
=============================
CG_SortBinocs
=============================
*/
int QDECL G_SortBinocs( const void *a, const void *b ) {
	int A = *((int*)a);
	int B = *((int*)b);

	gentity_t *entA = &g_entities[A];
	gentity_t *entB = &g_entities[B];

	if( entA->client->pers.binocCount < entB->client->pers.binocCount ) {
		return 1;
	}
	else {
		return -1;
	}
}

/*
====================
Binoc War
Printing function
====================
*/
#define MAX_BINOC_STATS 3
void G_BinocWar( qboolean endOfMatch ) {
	int i;
	gentity_t *ent;
	char str[MAX_STRING_CHARS];
	int sortedClients[MAX_CLIENTS];
	int numDisplay = min( MAX_BINOC_STATS, level.numConnectedClients );

	// Don't run if not turned on.
	if(!( cvars::bg_misc.ivalue & MISC_BINOCWAR ))
		return;

	// Do not run regular stats if in intermission
	if( !endOfMatch && cvars::gameState.ivalue == GS_INTERMISSION )
		return;

	// Don't run if no one's on.
	if ( !level.numConnectedClients )
		return;

	// Don't display if not time.
	if( level.time - level.binocWarTime < 60 * 1000 && !endOfMatch ) {
		return;
	}

	// Time to display!
	level.binocWarTime = level.time;

	// Populate the array
	const int connected = min( level.numConnectedClients, MAX_CLIENTS );
	for( i = 0; i < connected; i++ ) {
		const int slot = level.sortedClients[i];
		sortedClients[i] = (slot >= 0 && slot < MAX_CLIENTS) ? slot : -1;
	}

	// Sort the players by count
	qsort( sortedClients, connected, sizeof( int ), G_SortBinocs );

	// Check to make sure stats exist
	if ( sortedClients[0] < 0 ) return;
	ent = g_entities + sortedClients[0];
	if( !ent || !ent->client || !ent->client->pers.binocCount )
		return;

	*str = 0;
	Q_strncpyz( str, "^3*** ", sizeof( str ));
	if( endOfMatch )
		Q_strcat( str, sizeof( str ), "^xFinal " );
	Q_strcat( str, sizeof(str), "^xBinoc War Stats:" );

	AP( va( "chat \"%s\"\n", str ));

	// Get the top 3
	for( i = 0; i < numDisplay; i++ ) {
		ent = g_entities + sortedClients[i];
		if( !ent->client->pers.binocCount )
			break;
		AP( va( "chat \"^3*** ^f%2i. ^7%s^f (^x%i^f)\"\n", i + 1, ent->client->pers.netname, ent->client->pers.binocCount ));
	}
}

/*
====================
G_InitCustomLevels
Called on server load, so you cannot
change this mid-map
====================
*/
void G_InitCustomLevels() {
	int i,j,scanned,temp;
	char *str;
	char info[MAX_INFO_STRING];

	info[0] = 0;
	for (i = 0; i < SK_NUM_SKILLS; i++) {
		switch(i) {
			case SK_LIGHT_WEAPONS:
				str = va("%s", g_levels_lightweapons.string);
				break;
			case SK_EXPLOSIVES_AND_CONSTRUCTION:
				str = va("%s", g_levels_engineer.string);
				break;
			case SK_BATTLE_SENSE:
				str = va("%s", g_levels_battlesense.string);
				break;
			case SK_FIRST_AID:
				str = va("%s", g_levels_medic.string);
				break;
			case SK_SIGNALS:
				str = va("%s", g_levels_fieldops.string);
				break;
			case SK_MILITARY_INTELLIGENCE_AND_SCOPED_WEAPONS:
				str = va("%s", g_levels_covertops.string);
				break;
			default:
			case SK_HEAVY_WEAPONS:
				str = va("%s", g_levels_soldier.string);
				break;
		}

		// Set up for failure.
		// That way, if a value is omitted, it defaults to disabled.
		skillLevels[i][1] = -1;
		skillLevels[i][2] = -1;
		skillLevels[i][3] = -1;
		skillLevels[i][4] = -1;
		skillLevels[i][5] = -1;

		// Grab what they gave us...
		scanned = sscanf(str, "%i %i %i %i %i",
			&skillLevels[i][1],
			&skillLevels[i][2],
			&skillLevels[i][3],
			&skillLevels[i][4],
			&skillLevels[i][5] );

		// ... and error check it.
		if (!*str || scanned == 0) {
			skillLevels[i][1] = 20;
			skillLevels[i][2] = 50;
			skillLevels[i][3] = 90;
			skillLevels[i][4] = 140;
			skillLevels[i][5] = 200;
		}

		temp = 0;
		// The point here is to set it up so that it conforms to this:
		// -1 means skill is disabled.  If < 0, just set to -1.
		// skill[i-1] < skill[i], unless skill[i] is -1, or set defaults
        for (j = 1; j < NUM_SKILL_LEVELS; j++) {
			if (skillLevels[i][j] < 0)
				skillLevels[i][j] = -1;
			else if (skillLevels[i][j] < temp) {
				skillLevels[i][1] = 20;
				skillLevels[i][2] = 50;
				skillLevels[i][3] = 90;
				skillLevels[i][4] = 140;
				skillLevels[i][5] = 200;
				break;
			}
		}

		// Now construct the config string
		Info_SetValueForKey(info, va("skill_%i",i),va("%i %i %i %i %i",
			skillLevels[i][1],
			skillLevels[i][2],
			skillLevels[i][3],
			skillLevels[i][4],
			skillLevels[i][5] ));
	}
	trap_SendServerCommand( -1, va("xcs s \"%s\"", info) );
}

/*
====================
G_ApplyCustomRanks
Jaybird
Use custom ranks instead of default 20 50 90 140 200
====================
*/
void G_ApplyCustomRanks( gclient_t *client ) {
	int levels[SK_NUM_SKILLS];
	int numScanned = 0;
	int i;

	if (!g_defaultSkills.string[0])
		return;

	numScanned = sscanf(g_defaultSkills.string, "%i %i %i %i %i %i %i",
		&levels[0],
		&levels[1],
		&levels[2],
		&levels[3],
		&levels[4],
		&levels[5],
		&levels[6]);

	if (numScanned != SK_NUM_SKILLS)
		return;

	// Properly scanned string.
	// Now find out what the values for that specific level are,
	// and compare them to the existing (assuming it does) skills
	// of the individual player.
	for (i = 0; i < SK_NUM_SKILLS; i++) {
		if (levels[i] < 0)
			levels[i] = 0;
		else if (levels[i] > NUM_SKILL_LEVELS - 1)
			levels[i] = NUM_SKILL_LEVELS - 1;

		if (skillLevels[i][levels[i]] > 0 &&
			client->sess.skillpoints[i] < skillLevels[i][levels[i]]) {
			client->sess.skillpoints[i] = skillLevels[i][levels[i]];
		}
	}
	G_CalcRank(client);
}

/*
====================
G_Banners
Banner support
====================
*/
void G_Banners(void)
{
	char banner[BANNER_MAXLEN]; // use multiple banners if you want it longer!
	char *bannercmd;

	// No banners
	if( !g_banners.integer )
		return;

	// spam bad, mmmkaaay!
    if( g_bannerTime.integer < BANNER_MINTIME ) {
        trap_Cvar_Set("g_bannerTime", va("%d", BANNER_MINTIME));
    }

	// check if it is time to display a banner
	if( level.time - level.bannerTime < g_bannerTime.integer * 1000 ) {
		return;
	}

	// we are displaying, reset time
	level.bannerTime = level.time;
   
	// get banner value
	memset( banner, 0, sizeof( banner ));
	trap_Cvar_VariableStringBuffer( va( "g_banner%d", level.iBanner ), banner, sizeof( banner ));

	// move on to the next one
	level.iBanner = ( level.iBanner < g_banners.integer ) ? level.iBanner + 1 : 1;

	// empty banner... we are done
	if( !*banner )
		return;
   
	// set up banner destination
	switch( G_CustomHudAnnouncement() && g_bannerLocation.integer != 3 ? 4 : g_bannerLocation.integer ) {
	case 1:
		bannercmd = "cpm \"%s\"";
		break;
	case 2:
		bannercmd = "cp \"%s\"";
		break;
	case 3:
		bannercmd = "print \"%s\n\"";
		break;
	case 4:
		bannercmd = "bp \"%s\"";
		break;
	default:
		bannercmd = "chat \"%s\"";
	}

	// do it
	AP( va( bannercmd, banner ));
} 

/*
====================
G_PrivateMessage
====================
*/
void G_PrivateMessage( gentity_t *ent ) 
{
	// Just for good measure
	if (!ent || !ent->client)
		return;

	// No private messages
	if (!g_privateMessages.integer)
		return;

	int clientIndex = ent - g_entities;
    
    // Get sender info using session helpers
    int senderLevel = ::parazit::getClientLevel(clientIndex);
    const std::string& senderNamex = ::parazit::getClientNamex(clientIndex);
    const std::string& senderName = ::parazit::getClientName(clientIndex);
    Client& actor = g_clientObjects[clientIndex];

	// Disallow when muted - use session helper
	if (::parazit::isClientMuted(clientIndex))
		return;

	// Get the arguments (this part sucks)
    vector<string> args;
    Engine::args( args );

    // Chop off first arg if say
    string s = args[0];
    str::toLower( s );
    if (s.find( "say" ) != string::npos)
        args.erase( args.begin() );

    using namespace text;
    Buffer ebuf;
    ebuf << xfail( args[0] + " error: " );

    // At this point, we can enforce usage
	if (args.size() < 3) {
		ebuf << ' ' << xvalue( "PLAYER_FILTER" ) << ' ' << xvalue( "MESSAGE..." );
        cmd::printChat( &actor, ebuf );
		return;
	}

    // Find matching clients
    vector<Client*> clients;
    if (cmd::matchClients( args[1], clients, ebuf )) {
        cmd::printChat( &actor, ebuf );
        return;
    }

    // Build subscriber list
    set<int> subscribers;

    const size_t cmax = clients.size();
    for ( size_t i = 0; i < cmax; i++ ) {
        Client& c = *clients[i];

        // skip if bot
        if (c.gentity.r.svFlags & SVF_BOT)
            continue;

        // skip if self
        if (actor.slot == c.slot)
            continue;

        subscribers.insert( c.slot );
    }

    // bail if no subscribers
    const size_t nsubs = subscribers.size();
    if (!nsubs)
        return;

    // Build admin list
    set<int> admins;

    for (int i = 0; i < level.numConnectedClients; i++) {
        Client& c = g_clientObjects[level.sortedClients[i]];

        // skip if bot
        if (c.gentity.r.svFlags & SVF_BOT)
            continue;

        // skip if self
        if (actor.slot == c.slot)
            continue;

        // skip if on team
        const int team = c.gclient.sess.sessionTeam;
        if (team == TEAM_AXIS || team == TEAM_ALLIES)
            continue;

        // skip if already in subscriber list
        if (subscribers.find( c.slot ) != subscribers.end())
            continue;

        // skip if no privilege
        if (!::parazit::hasClientPrivilege(c.slot, priv::base::specChat))
            continue;

        admins.insert( c.slot );
    }

	// Message
    string message;
    str::concatArgs( args, message, 2 );
    if (message.empty() || !::parazit::checkClientNospam(clientIndex)) return;

	// Send to subscribers
    {
        const set<int>::iterator max = subscribers.end();
        for ( set<int>::iterator it = subscribers.begin(); it != max; it++ ) {
            Client& c = g_clientObjects[*it];
            int recipientLevel = ::parazit::getClientLevel(*it);
            const std::string& recipientNamex = ::parazit::getClientNamex(*it);

            // skip if pm-blocked and actor is not higher level
            if (c.gclient.pers.pmblock && senderLevel <= recipientLevel) {
                ebuf << xvalue( recipientNamex ) << " is blocking private messages.";
                cmd::printChat( &actor, ebuf );
                continue;
            }

		    // Send message
            {
                trap_SendServerCommand(c.slot,
                    ParazitPrivateCommand(senderNamex, recipientNamex, (int)nsubs, message, true).c_str());

		    trap_SendServerCommand(c.slot, ParazitChatCommand("cp", "^3Private message from ^7",
                    senderNamex + "^3.", "").c_str());

                // Store in recipient's PM history
                c.addPmHistory( senderName, message );
            }

            // bcc: self
            {
                trap_SendServerCommand(actor.slot, ParazitChatCommand("tchat",
                    "PM -> ^7" + recipientNamex + "^7: ", message, " -1 0 0").c_str());
            }
        }

	}

	// Send to  admins
    {
        const set<int>::iterator max = admins.end();
        for ( set<int>::iterator it = admins.begin(); it != max; it++ ) {
            Client& c = g_clientObjects[*it];

            trap_SendServerCommand(c.slot,
                ParazitPrivateCommand(senderNamex, args[1], (int)nsubs, message, false).c_str());
        }
    }

    // Also log the chat
	G_LogPrintf( "pm: %s -> %s: %s\n", senderName.c_str(), args[1].c_str(), message.c_str() );
}

/*
====================
G_AdminChat

Admin-only chat command (/ma)
Sends a message to all admins with the adminChat privilege
====================
*/
void G_AdminChat( gentity_t *ent ) 
{
	// Just for good measure
	if (!ent || !ent->client)
		return;

	// Admin chat disabled
	if (!g_adminChat.integer)
		return;

	int clientIndex = ent - g_entities;
    
    // Check if sender has admin chat privilege
    if (!::parazit::hasClientPrivilege(clientIndex, priv::base::adminChat)) {
        trap_SendServerCommand( clientIndex, "chat \"^1You do not have permission to use admin chat.\"" );
        return;
    }
    
    // Get sender info using session helpers
    const std::string& senderNamex = ::parazit::getClientNamex(clientIndex);
    const std::string& senderName = ::parazit::getClientName(clientIndex);
    Client& actor = g_clientObjects[clientIndex];

	// Disallow when muted - use session helper
	if (::parazit::isClientMuted(clientIndex))
		return;

	// Get the arguments
    vector<string> args;
    Engine::args( args );

    // Chop off first arg if say
    string s = args[0];
    str::toLower( s );
    if (s.find( "say" ) != string::npos)
        args.erase( args.begin() );

    using namespace text;
    Buffer ebuf;
    ebuf << xfail( args[0] + " error: " );

    // At this point, we can enforce usage
	if (args.size() < 2) {
		ebuf << ' ' << xvalue( "MESSAGE..." );
        cmd::printChat( &actor, ebuf );
		return;
	}

	// Message
    string message;
    str::concatArgs( args, message, 1 );
    if (message.empty() || !::parazit::checkClientNospam(clientIndex)) return;

    // Build admin list
    set<int> admins;

    for (int i = 0; i < level.numConnectedClients; i++) {
        Client& c = g_clientObjects[level.sortedClients[i]];

        // skip if bot
        if (c.gentity.r.svFlags & SVF_BOT)
            continue;

        // skip if no privilege
        if (!::parazit::hasClientPrivilege(c.slot, priv::base::adminChat))
            continue;

        admins.insert( c.slot );
    }

    // bail if no admins
    if (admins.empty())
        return;

	// Send to all admins
    {
        const set<int>::iterator max = admins.end();
        for ( set<int>::iterator it = admins.begin(); it != max; it++ ) {
            Client& c = g_clientObjects[*it];

            // Raw chat preserves ET/UTF-8 bytes that the legacy formatting
            // buffer treats as internal control codes.
            trap_SendServerCommand(c.slot, ParazitChatCommand("tchat",
                "^3[AdminChat] ^7" + senderNamex + "^3: ", message, " -1 0 0").c_str());
        }
    }

    // Also log the admin chat
	G_LogPrintf( "adminchat: %s: %s\n", senderName.c_str(), message.c_str() );
}

/*
====================
G_PlayDead
====================
*/
void G_PlayDead(gentity_t *ent) 
{
	if (!ent || !ent->client)
        return;

	if (!g_playDead.integer)
        return;

	if (ent->client->sess.sessionTeam != TEAM_AXIS &&
	    ent->client->sess.sessionTeam != TEAM_ALLIES)
		return;

	if (ent->health <= 0 || ent->client->ps.stats[STAT_HEALTH] <= 0)
		return;

	if (ent->client->ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW))
		return;

	if (ent->client->ps.eFlags & EF_DEAD)
		return;

	if (ent->client->ps.pm_type == PM_DEAD ||
	    ent->client->ps.pm_type == PM_SPECTATOR ||
	    ent->client->ps.pm_type == PM_INTERMISSION ||
	    ent->client->ps.pm_type == PM_FREEZE)
		return;

	if (ent->client->ps.pm_flags & PMF_TIME_LOCKPLAYER)
		return;

	if (ent->waterlevel > 0 || BG_PlayerMounted(ent->client->ps.eFlags))
		return;

	if (ent->client->ps.powerups[PW_REDFLAG] ||
	    ent->client->ps.powerups[PW_BLUEFLAG])
		return;

	if(G_IsPoisoned( ent ))
		return;

	// One-shot request consumed by PM_CheckPlayDead; pressing the command
	// again (or using movement/attack input) exits after a clearance check.
	ent->client->ps.pm_type = PM_PLAYDEAD;
}

/*
====================
Cmd_DropObj_f
Drop the carried objective (flag). Controlled by g_dropObj cvar.
g_dropObj value+1 = max drops per life.
====================
*/
void Cmd_DropObj_f(gentity_t *ent)
{
	if (!ent->client)
		return;

	if (g_dropObj.integer <= 0)
		return;

	if (ent->client->sess.sessionTeam != TEAM_AXIS && ent->client->sess.sessionTeam != TEAM_ALLIES)
		return;

	if (ent->client->ps.stats[STAT_HEALTH] <= 0)
		return;

	// Check if player is carrying an objective
	if (!ent->client->ps.powerups[PW_REDFLAG] && !ent->client->ps.powerups[PW_BLUEFLAG])
	{
		CPx(ent - g_entities, "cp \"You are not carrying an objective.\n\"");
		return;
	}

	// Check drop limit (g_dropObj value + 1 = max drops per life)
	if (ent->client->dropObjCount >= g_dropObj.integer + 1)
	{
		CPx(ent - g_entities, "cp \"You cannot drop the objective any more this life.\n\"");
		return;
	}

	// Drop the objective
	gitem_t *item = NULL;

	if (ent->client->ps.powerups[PW_REDFLAG]) {
		item = BG_FindItem("Red Flag");
		if (!item)
			item = BG_FindItem("Objective");
		ent->client->ps.powerups[PW_REDFLAG] = 0;
	} else if (ent->client->ps.powerups[PW_BLUEFLAG]) {
		item = BG_FindItem("Blue Flag");
		if (!item)
			item = BG_FindItem("Objective");
		ent->client->ps.powerups[PW_BLUEFLAG] = 0;
	}

	if (item) {
		vec3_t angles, velocity, org, offset, mins, maxs;
		trace_t tr;

		VectorCopy( ent->client->ps.viewangles, angles );

		// clamp pitch
		if ( angles[PITCH] < -30 )
			angles[PITCH] = -30;
		else if ( angles[PITCH] > 30 )
			angles[PITCH] = 30;

		AngleVectors( angles, velocity, NULL, NULL );
		VectorScale( velocity, 64, offset );
		offset[2] += ent->client->ps.viewheight / 2.f;
		VectorScale( velocity, 75, velocity );
		velocity[2] += 50 + random() * 35;

		VectorAdd( ent->client->ps.origin, offset, org );

		VectorSet( mins, -ITEM_RADIUS, -ITEM_RADIUS, 0 );
		VectorSet( maxs, ITEM_RADIUS, ITEM_RADIUS, 2*ITEM_RADIUS );

		trap_Trace( &tr, ent->client->ps.origin, mins, maxs, org, ent->s.number, MASK_SOLID );
		VectorCopy( tr.endpos, org );

		gentity_t *flag = LaunchItem(item, org, velocity, ent->s.number);

		flag->s.modelindex2 = ent->s.otherEntityNum2;
		flag->message = ent->message;

		// Clear out player's temp copies
		ent->s.otherEntityNum2 = 0;
		ent->message = NULL;

		ent->client->dropObjCount++;

		CPx(ent - g_entities, "cp \"Objective dropped.\n\"");
	}
}

/*
====================
Cmd_DropWeapon_f
Drop the primary weapon. Controlled by g_allowDropWeapon cvar.
====================
*/
void Cmd_DropWeapon_f(gentity_t *ent)
{
	if (!ent->client)
		return;

	if (!g_allowDropWeapon.integer)
		return;

	if (ent->client->sess.sessionTeam != TEAM_AXIS && ent->client->sess.sessionTeam != TEAM_ALLIES)
		return;

	const auto &ps = ent->client->ps;
	if (ps.stats[STAT_HEALTH] <= 0 || ps.pm_type != PM_NORMAL ||
		(ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) || ps.persistant[PERS_HWEAPON_USE] ||
		(ps.eFlags & EF_MOUNTEDTANK) || ps.weapon == WP_MORTAR_SET || ps.weapon == WP_MOBILE_MG42_SET)
		return;

	weapon_t primaryWeapon = G_GetPrimaryWeaponForClient(ent->client);

	if (primaryWeapon == WP_NONE) {
		CPx(ent - g_entities, "cp \"No weapon to drop.\n\"");
		return;
	}

	ent->client->dropWeaponTime = level.time;
	G_DropWeapon(ent, primaryWeapon);
}

/*
====================
G_DragCorpse
====================
*/
qboolean G_DragCorpse(gentity_t *dragger, gentity_t *corpse) 
{
	vec3_t	dir, pull, res;
	float dist;

	if ( !g_dragCorpse.integer || !dragger->client || !corpse->client ||
		dragger->health <= 0 || dragger->client->ps.pm_type != PM_NORMAL ||
		(dragger->client->ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) || (dragger->client->ps.eFlags & EF_PLAYDEAD) ) {
		return qfalse;
	}

	const auto &target = corpse->client->ps;
	if ( corpse->health <= 0 || !(target.eFlags & EF_PLAYDEAD) ) {
		const auto team = dragger->client->sess.sessionTeam;
		if ( target.pm_type != PM_DEAD || corpse->health <= GIB_HEALTH ||
			(target.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) ||
			(team != TEAM_AXIS && team != TEAM_ALLIES) ||
			corpse->client->sess.sessionTeam != team ||
			target.powerups[PW_REDFLAG] || target.powerups[PW_BLUEFLAG] ||
			dragger->client->ps.powerups[PW_REDFLAG] || dragger->client->ps.powerups[PW_BLUEFLAG] ) {
			return qfalse;
		}
	}

	VectorSubtract(dragger->r.currentOrigin, corpse->r.currentOrigin, dir);
	if ( dir[2] < -32.0f || dir[2] > 32.0f ) {
		return qfalse;
	}
	dir[2] = 0;
	dist = VectorNormalize(dir);

	// Don't pull corpses past the dragger's head and don't start dragging
	// Until both players look like they're in contact
	if (dist > 85 || dist < 40)
        return qfalse;

	VectorScale(dir, 150, pull);

	// Prevent some zipping around when the corpse doesn't have much friction
	VectorSubtract(pull, corpse->client->ps.velocity, res);

	// No vertical component
	res[2] = 0;

    // Move the player
	VectorAdd(corpse->s.pos.trDelta, res, corpse->s.pos.trDelta );
	VectorAdd(corpse->client->ps.velocity, res, corpse->client->ps.velocity);

	return qtrue;
 }

/*
====================
G_PushPlayer
Mostly lifted from WolfRevivePushEnt
====================
*/
qboolean G_PushPlayer(gentity_t *ent, gentity_t *victim) 
{
	vec3_t	dir, push;

    // Feature disabled
	if (!g_shove.integer)
		return qfalse;

    // Bots cannot use shove unless OBF_SHOVING flag is set
    if ((ent->r.svFlags & SVF_BOT) && !(g_OmniBotFlags.integer & OBF_SHOVING))
        return qfalse;

    // No playdead or dead players
    if (ent->client->ps.eFlags & (EF_PLAYDEAD | EF_DEAD))
        return qfalse;

    // Pushed not too long ago
	if ((level.time - ent->client->pmext.shoveTime) < 500) {
		return qfalse;
	}

	ent->client->pmext.shoveTime = level.time;

	VectorSubtract(victim->r.currentOrigin, ent->r.currentOrigin, dir);

	VectorNormalizeFast(dir);

	VectorScale(dir, (g_shove.value * 5.0f), push);

	if ((fabs(push[2]) > fabs(push[0])) && (fabs(push[2]) > fabs(push[1]))) {
		// player is being boosted
		if(g_shoveNoZ.integer) {
			return qfalse;
		}
		push[2] = g_shove.value;
		push[0] = push[1] = 0;
	}
	else {
		// give them a little hop
		push[2] = 24;
	}

	VectorAdd(victim->s.pos.trDelta, push, victim->s.pos.trDelta);
	VectorAdd(victim->client->ps.velocity, push, victim->client->ps.velocity);

    victim->client->pmext.wasShoved = qtrue;
    victim->client->pmext.shover = ent - g_entities;

    G_AddEvent( victim, EV_GENERAL_SOUND, G_SoundIndex("sound/parazit/push.wav" ));

	return qtrue;
}

/*
====================
G_ClassStealFixWeapons()
A helper for handling weapons for G_ClassSteal
====================
*/
void G_ClassStealFixWeapons(gentity_t* stealer, gentity_t* deadguy) 
{
    // Class tools
	COM_BitClear(stealer->client->ps.weapons, WP_DYNAMITE);
	COM_BitClear(stealer->client->ps.weapons, WP_PLIERS);
	COM_BitClear(stealer->client->ps.weapons, WP_LANDMINE);
	COM_BitClear(stealer->client->ps.weapons, WP_LANDMINE_BBETTY);
	COM_BitClear(stealer->client->ps.weapons, WP_LANDMINE_PGAS);
	COM_BitClear(stealer->client->ps.weapons, WP_SMOKE_BOMB);
	COM_BitClear(stealer->client->ps.weapons, WP_SATCHEL);
	COM_BitClear(stealer->client->ps.weapons, WP_SATCHEL_DET);
	COM_BitClear(stealer->client->ps.weapons, WP_SMOKE_MARKER);
	COM_BitClear(stealer->client->ps.weapons, WP_AMMO);
	COM_BitClear(stealer->client->ps.weapons, WP_MEDKIT);
	COM_BitClear(stealer->client->ps.weapons, WP_MEDIC_SYRINGE);
	COM_BitClear(stealer->client->ps.weapons, WP_MEDIC_ADRENALINE);
	COM_BitClear(stealer->client->ps.weapons, WP_ADRENALINE_SHARE);
	COM_BitClear(stealer->client->ps.weapons, WP_POISON_SYRINGE);
	COM_BitClear(stealer->client->ps.weapons, WP_POISON_GAS);

	// Primary weapons
	COM_BitClear(stealer->client->ps.weapons, WP_FG42);
	COM_BitClear(stealer->client->ps.weapons, WP_FG42SCOPE);
	COM_BitClear(stealer->client->ps.weapons, WP_STEN);
	COM_BitClear(stealer->client->ps.weapons, WP_MP40);
	COM_BitClear(stealer->client->ps.weapons, WP_THOMPSON);
	COM_BitClear(stealer->client->ps.weapons, WP_M97);
	COM_BitClear(stealer->client->ps.weapons, WP_PPSH);
	
    // Heavy weapons
	COM_BitClear(stealer->client->ps.weapons, WP_PANZERFAUST);
	COM_BitClear(stealer->client->ps.weapons, WP_FLAMETHROWER);
	COM_BitClear(stealer->client->ps.weapons, WP_MOBILE_MG42);
	COM_BitClear(stealer->client->ps.weapons, WP_MOBILE_MG42_SET);
	COM_BitClear(stealer->client->ps.weapons, WP_MORTAR);
	COM_BitClear(stealer->client->ps.weapons, WP_MORTAR_SET);

    // Axis rifles
	COM_BitClear(stealer->client->ps.weapons, WP_KAR98);
	COM_BitClear(stealer->client->ps.weapons, WP_GPG40);
	COM_BitClear(stealer->client->ps.weapons, WP_K43);
	COM_BitClear(stealer->client->ps.weapons, WP_K43_SCOPE);

    // Allied rifles
	COM_BitClear(stealer->client->ps.weapons, WP_CARBINE);
	COM_BitClear(stealer->client->ps.weapons, WP_M7);
	COM_BitClear(stealer->client->ps.weapons, WP_GARAND);
	COM_BitClear(stealer->client->ps.weapons, WP_GARAND_SCOPE);

    // Silence pistols are different than regular pistols so swap them
	if (stealer->client->sess.playerType == PC_COVERTOPS) {
		stealer->client->pmext.silencedSideArm = 1;
		COM_BitSet(stealer->client->ps.weapons, WP_SILENCER);
		COM_BitSet(stealer->client->ps.weapons, WP_SILENCED_COLT);

        // Also check for akimbos
		if (COM_BitCheck(stealer->client->ps.weapons, WP_AKIMBO_LUGER)) {
			COM_BitClear(stealer->client->ps.weapons, WP_AKIMBO_LUGER);
			COM_BitSet(stealer->client->ps.weapons, WP_AKIMBO_SILENCEDLUGER);
		}
		else if (COM_BitCheck(stealer->client->ps.weapons, WP_AKIMBO_COLT)) {
			COM_BitClear(stealer->client->ps.weapons, WP_AKIMBO_COLT);
			COM_BitSet(stealer->client->ps.weapons, WP_AKIMBO_SILENCEDCOLT);
		}
	} else {
		stealer->client->pmext.silencedSideArm = 0;
		COM_BitClear(stealer->client->ps.weapons, WP_SILENCER);
		COM_BitClear(stealer->client->ps.weapons, WP_SILENCED_COLT);

        // Also check for akimbos
		if (COM_BitCheck(stealer->client->ps.weapons, WP_AKIMBO_SILENCEDLUGER)) {
			COM_BitClear(stealer->client->ps.weapons, WP_AKIMBO_SILENCEDLUGER);
			COM_BitSet(stealer->client->ps.weapons, WP_AKIMBO_LUGER);
		}
		else if (COM_BitCheck(stealer->client->ps.weapons, WP_AKIMBO_SILENCEDCOLT)) {
			COM_BitClear(stealer->client->ps.weapons, WP_AKIMBO_SILENCEDCOLT);
			COM_BitSet(stealer->client->ps.weapons, WP_AKIMBO_COLT);
 		}
 	}
 
	// Now give the primary weapon
	if (!G_IsWeaponDisabled(stealer, (weapon_t)BODY_WEAPON(deadguy), qtrue) && BG_CanUseWeapon(stealer->client->sess.playerType, stealer->client->sess.sessionTeam, (weapon_t)BODY_WEAPON(deadguy))) {
		COM_BitSet(stealer->client->ps.weapons, BODY_WEAPON(deadguy));
		stealer->client->ps.weapon = BODY_WEAPON(deadguy);
	}
	else if(BODY_TEAM(deadguy) == TEAM_AXIS) {
		COM_BitSet(stealer->client->ps.weapons, WP_MP40);
		stealer->client->ps.weapon = WP_MP40;
	}
	else {
		COM_BitSet(stealer->client->ps.weapons, WP_THOMPSON);
		stealer->client->ps.weapon = WP_THOMPSON;
	}

	// Give the weapon alt fires
	if (COM_BitCheck(stealer->client->ps.weapons, WP_CARBINE)) {
		COM_BitSet(stealer->client->ps.weapons, WP_M7);
	}
	else if (COM_BitCheck(stealer->client->ps.weapons, WP_KAR98)) {
		COM_BitSet(stealer->client->ps.weapons, WP_GPG40);
	}
    else if (COM_BitCheck(stealer->client->ps.weapons, WP_K43)) {
        COM_BitSet(stealer->client->ps.weapons, WP_K43_SCOPE);
    }
    else if (COM_BitCheck(stealer->client->ps.weapons, WP_GARAND)) {
        COM_BitSet(stealer->client->ps.weapons, WP_GARAND_SCOPE);
    }
    else if (COM_BitCheck(stealer->client->ps.weapons, WP_MORTAR)) {
        COM_BitSet(stealer->client->ps.weapons, WP_MORTAR_SET);
    }
    else if (COM_BitCheck(stealer->client->ps.weapons, WP_MOBILE_MG42)) {
        COM_BitSet(stealer->client->ps.weapons, WP_MOBILE_MG42_SET);
    }

    // In order to work right, the player must have ammo, so give them whatever the player had
    stealer->client->ps.ammo[stealer->client->ps.weapon] = BODY_AMMO(deadguy);

	// Give them all the tool-like weapons for the class
	G_AddClassSpecificTools(stealer->client);
}

/*
====================
G_ClassSteal
tjw
====================
*/
qboolean G_ClassSteal(gentity_t *stealer, gentity_t *deadguy) 
{
	if (!g_classChange.integer)
		return qfalse;
	if (BODY_CLASS(deadguy) == stealer->client->sess.playerType)
		return qfalse;
	if (deadguy->activator)
		return qfalse; // already used corpse
	if (BODY_TEAM(deadguy) >= 4)
		return qfalse;
	if (BODY_VALUE(deadguy) < 250) {
		if(BODY_VALUE(deadguy) == 0) {
			CPx(stealer->s.number, "cp \"Switching Classes\" 1");
		}
		BODY_VALUE(deadguy) += 5;
		return qtrue;
	}

	deadguy->nextthink = deadguy->timestamp + BODY_TIME(BODY_TEAM(deadguy));

	deadguy->activator = stealer;
	deadguy->s.time2 =	1;

	// sound effect
	G_AddEvent(stealer, EV_DISGUISE_SOUND, 0);

	stealer->client->sess.playerType = BODY_CLASS(deadguy);

	G_ClassStealFixWeapons(stealer, deadguy);

	// Jaybird - lose disguise unless specified to keep
	if (!(cvars::bg_covertops.ivalue & COPS_KEEPDISGUISE))
		stealer->client->ps.powerups[PW_OPS_DISGUISED] = 0;

	// I guess this disables future use of the corpse 
	BODY_TEAM(deadguy) += 4;

	ClientUserinfoChanged(stealer->s.clientNum);
    G_AddEvent( stealer, EV_WEAPONSWITCHED, 0 );

	return qtrue;
}

/*
==================
G_UniformSteal
==================
*/
qboolean G_UniformSteal(gentity_t *ent, gentity_t *traceEnt) {
	if (traceEnt->activator)
		return qfalse; //already used corpse
	if (ent->client->sess.playerType != PC_COVERTOPS)
		return qfalse;
	if(ent->health <= 0) 
		return qfalse;
	if (ent->client->ps.powerups[PW_OPS_DISGUISED])
		return qfalse;
	if (ent->client->ps.powerups[PW_BLUEFLAG] ||
		ent->client->ps.powerups[PW_REDFLAG])
		return qfalse;
	if (BODY_TEAM(traceEnt) >= 4)
		return qfalse;
	if (BODY_TEAM(traceEnt) == ent->client->sess.sessionTeam)
		return qfalse;
	if (BODY_VALUE(traceEnt) < 250 ) {
		BODY_VALUE(traceEnt) += 5;
		return qfalse;
	}

	traceEnt->nextthink = traceEnt->timestamp + BODY_TIME(BODY_TEAM(traceEnt));
			
	ent->client->ps.powerups[PW_OPS_DISGUISED] = 1;
	ent->client->ps.powerups[PW_OPS_CLASS_1] = BODY_CLASS(traceEnt) & 1;
	ent->client->ps.powerups[PW_OPS_CLASS_2] = BODY_CLASS(traceEnt) & 2;
	ent->client->ps.powerups[PW_OPS_CLASS_3] = BODY_CLASS(traceEnt) & 4;

	BODY_TEAM(traceEnt) += 4;
	traceEnt->activator = ent;

	traceEnt->s.time2 =	1;

	// sound effect
	G_AddEvent( ent, EV_DISGUISE_SOUND, 0 );

	G_AddSkillPoints( ent, SK_MILITARY_INTELLIGENCE_AND_SCOPED_WEAPONS, 5.f );
	G_DebugAddSkillPoints( ent, SK_MILITARY_INTELLIGENCE_AND_SCOPED_WEAPONS, 5, "stealing uniform" ); 

	Q_strncpyz( ent->client->disguiseNetname, g_entities[traceEnt->s.clientNum].client->pers.netname, sizeof(ent->client->disguiseNetname) );
	ent->client->disguiseRank = g_entities[traceEnt->s.clientNum].client ? g_entities[traceEnt->s.clientNum].client->sess.rank : 0;

	ClientUserinfoChanged( ent->s.clientNum );

	return qtrue;
}

static char* G_ChatShortcutStoredName(gclient_t* client, int kind) {
    if (!client || kind < 0 || kind >= CHAT_REF_COUNT) return NULL;
    switch (kind) {
        case CHAT_REF_AMMO: return client->pers.lastammo;
        case CHAT_REF_KILLED: return client->pers.lastkilled;
        case CHAT_REF_HEALTH: return client->pers.lasthealth;
        case CHAT_REF_KILL: return client->pers.lastkill;
        case CHAT_REF_REVIVE: return client->pers.lastrevive;
        default: return NULL;
    }
}

void G_RecordChatShortcutReference(gclient_t* owner, int kind, gentity_t* source) {
    if (!owner) return;
    char* stored = G_ChatShortcutStoredName(owner, kind);
    if (!stored) return;
    if (!source || !source->client || source->s.number < 0 || source->s.number >= MAX_CLIENTS) {
        Q_strncpyz(stored, "nobody", MAX_NETNAME);
        owner->pers.shortcutRefClient[kind] = -1;
        owner->pers.shortcutRefConnectTime[kind] = 0;
        return;
    }
    Q_strncpyz(stored, source->client->pers.netname, MAX_NETNAME);
    owner->pers.shortcutRefClient[kind] = source->s.number;
    owner->pers.shortcutRefConnectTime[kind] = source->client->pers.connectTime;
}

const char* G_ResolveChatShortcutReference(gclient_t* owner, int kind) {
    static const char* nobody = "nobody";
    if (!owner) return nobody;
    char* stored = G_ChatShortcutStoredName(owner, kind);
    if (!stored) return nobody;
    const int slot = owner->pers.shortcutRefClient[kind];
    const int connectTime = owner->pers.shortcutRefConnectTime[kind];
    if (slot >= 0 && slot < MAX_CLIENTS) {
        gentity_t* source = &g_entities[slot];
        if (source->inuse && source->client &&
            parazit::ValidChatShortcutReference(slot, connectTime, MAX_CLIENTS,
                source->client->pers.connected == CON_CONNECTED,
                source->client->pers.connectTime)) {
            Q_strncpyz(stored, source->client->pers.netname, MAX_NETNAME);
            return stored;
        }
        // Player disconnected or the slot was reused by a new connection.
        owner->pers.shortcutRefClient[kind] = -1;
        owner->pers.shortcutRefConnectTime[kind] = 0;
        Q_strncpyz(stored, nobody, MAX_NETNAME);
        return stored;
    }
    // Keep legacy world/special values such as "<world>" without rescanning.
    return stored;
}

/*
====================
G_FillChatShortcutValues
Collects the live invoking-player context shared by normal chat, voice chat and
commands.db custom command expansion.
====================
*/
void G_FillChatShortcutValues(gentity_t *ent, parazit::ChatShortcutValues &values) {
    values = parazit::ChatShortcutValues();
    if (!ent || !ent->client)
        return;

    values.lastAmmo = G_ResolveChatShortcutReference(ent->client, CHAT_REF_AMMO);
    values.lastKilled = G_ResolveChatShortcutReference(ent->client, CHAT_REF_KILLED);
    values.lastHealth = G_ResolveChatShortcutReference(ent->client, CHAT_REF_HEALTH);
    values.lastKill = G_ResolveChatShortcutReference(ent->client, CHAT_REF_KILL);
    values.lastRevive = G_ResolveChatShortcutReference(ent->client, CHAT_REF_REVIVE);
    values.name = ent->client->pers.netname;
    const char* location = BG_GetLocationString(ent->r.currentOrigin);
    values.location = location ? location : "";
    values.health = ent->health;

    const int weapon = ent->client->ps.weapon;
    if (weapon > WP_NONE && weapon < WP_NUM_WEAPONS) {
        values.ammo = ent->client->ps.ammoclip[weapon] + ent->client->ps.ammo[weapon];
        const char* weaponName = G_WeaponNumToStr((weapon_t)weapon);
        values.hasWeapon = weaponName != NULL;
        values.weapon = weaponName ? weaponName : "nothing";
    } else {
        values.weapon = "nothing";
    }

    // Player under cursor: team-only disclosure. Enemies and spectators
    // always resolve to "nobody", matching the historical privacy limit.
    values.target = "nobody";
    const int team = ent->client->sess.sessionTeam;
    if ((team == TEAM_AXIS || team == TEAM_ALLIES) && ent->health > 0) {
        vec3_t end, forward, right, up, offset;
        AngleVectors(ent->client->ps.viewangles, forward, right, up);
        CalcMuzzlePointForActivate(ent, forward, right, up, offset);
        VectorMA(offset, 8192, forward, end);
        TraceContext trx(*ent, *ent, MASK_PLAYERSOLID,
                         reinterpret_cast<vec_t(&)[3]>(*offset),
                         reinterpret_cast<vec_t(&)[3]>(*end));
        if (AbstractBulletModel::fireWorld(trx) && trx.resultIsPlayer()) {
            const int entityNum = trx.data.entityNum;
            if (entityNum >= 0 && entityNum < MAX_CLIENTS) {
                gentity_t* traceEnt = &g_entities[entityNum];
                if (traceEnt->inuse && traceEnt->client &&
                    traceEnt->client->pers.connected == CON_CONNECTED &&
                    traceEnt->client->sess.sessionTeam == team &&
                    (team == TEAM_AXIS || team == TEAM_ALLIES)) {
                    values.target = traceEnt->client->pers.netname;
                }
            }
        }
    }
}

/*
====================
G_ChatShortcuts
====================
*/
void G_ChatShortcuts(gentity_t *ent, string &buf, char initialColor) {

    if (!g_shortcuts.integer || !ent || !ent->client)
        return;

    parazit::ChatShortcutValues values;
    G_FillChatShortcutValues(ent, values);
    buf = parazit::ExpandChatShortcuts(buf, initialColor, values, 1000);
}

/*
====================
G_FallDamage
Facilitates goomba kills
From ETPub
====================
*/
void G_FallDamage( gentity_t *ent, int event ) {
	int damage = 0;
	int kb_time = 0;
	gentity_t *victim;

	if ( ent->s.eType != ET_PLAYER ) {
		return;		// not in the player model
	}

	victim = &level.gentities[ent->s.groundEntityNum];
	// groundEntityNum won't be set to the entity number
	// of a wounded player if you landed on one.
	// trace to see if we're on a wounded player.

	if( !victim->client ) {
		trace_t tr;
		vec3_t start, stop;

		VectorCopy( ent->r.currentOrigin, start );
		VectorCopy( ent->r.currentOrigin, stop );
		stop[2] -= 4;
		trap_Trace( &tr, start, NULL, NULL, stop, ent->s.number, MASK_SHOT );
		victim = &level.gentities[tr.entityNum];
		
	}

	switch( event ) {
	case EV_FALL_NDIE:
		damage = 500;
		break;
	case EV_FALL_DMG_50:
		damage = 50;
		kb_time = 1000;
		break;
	case EV_FALL_DMG_25:
		damage = 25;
		kb_time = 500;
		break;
	case EV_FALL_DMG_15:
		damage = 15;
		kb_time = 250;
		break;
	case EV_FALL_DMG_10:
		damage = 10;
		kb_time = 250;
		break;
	case EV_FALL_SHORT:
		break;
	default:
		return;
	}

	if( !g_goomba.integer || !victim || !victim->client || !victim->takedamage ) {
		if( damage ) {
			if( kb_time ) {
				ent->client->ps.pm_time = kb_time;
				ent->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
			}

			// no normal pain sound
			ent->pain_debounce_time = level.time + 200;
			G_Damage( ent, NULL, NULL, NULL, NULL, damage, 0, MOD_FALLING );
		}
		return;
	}

	// if we make it this far, do goomba damage to victim
	if( !damage )
		damage = 5;

	if( (g_friendlyFire.integer & FF_ENABLE) || !OnSameTeam( ent, victim )) {
		if( kb_time ) {
			victim->client->ps.pm_time = kb_time;
			victim->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
		}

		// no normal pain sound
		victim->pain_debounce_time = level.time + 200;	
		G_Damage( victim, ent, ent, NULL, NULL, (damage * g_goomba.integer), 0, MOD_GOOMBA );

		G_AddEvent( victim, EV_GENERAL_SOUND, G_SoundIndex("sound/parazit/goomba.wav" ));

        // Check if they died
        if (victim->client->ps.stats[STAT_HEALTH] < 0)
            G_AddSkillPoints( ent, SK_BATTLE_SENSE, 3.f );
	}

	if( damage > 5 ) {
		// faller has a soft landing
		damage = int( damage * 0.2f );
		G_Damage( ent, NULL, NULL, NULL, NULL, damage, 0, MOD_FALLING );
	}
}

/*
================
G_UpdateParazitCS
----------------
Jaybird
Sends Parazit's client side data via server commands (RPCS approach).
This avoids counting towards the 16000 byte MAX_GAMESTATE_CHARS limit.
Data is sent via "xcs" server command instead of configstrings.
If a cvar is here and is a game-tunable it should probably be flagged with CVAR_PARAZITINFO.
================
*/

/*
================
G_BuildParazitCS
Build the parazit configstring data into the provided buffers.
Used by both G_UpdateParazitCS (broadcast) and G_SendParazitCS (per-client).
================
*/
static void G_BuildParazitCS( char* cs, int csSize, char* cs2, int cs2Size ) {
    cs[0] = '\0';
    cs2[0] = '\0';

    // PARAZITINFO - Original CVARs
    Info_SetValueForKey( cs, "jver", PARAZIT_title );

    // CVARS
    Info_SetValueForKey( cs, "0", cvars::bg_bulletmode.svalue );
    Info_SetValueForKey( cs, "1", cvars::bg_hitmode.svalue );

    Info_SetValueForKey( cs, "2", cvars::bg_ammoUnlimited.svalue );
    Info_SetValueForKey( cs, "3", cvars::bg_ammoFireDelayNudge.svalue );
    Info_SetValueForKey( cs, "4", cvars::bg_ammoNextDelayNudge.svalue );

    Info_SetValueForKey( cs, "5", cvars::bg_dynamiteTime.svalue );
    Info_SetValueForKey( cs, "6", cvars::bg_glow.svalue );
    Info_SetValueForKey( cs, "7", cvars::bg_misc.svalue );
    Info_SetValueForKey( cs, "8", cvars::bg_panzerWar.svalue );
    Info_SetValueForKey( cs, "9", cvars::bg_poisonSyringes.svalue );
    Info_SetValueForKey( cs, "a", cvars::bg_skills.svalue );
    Info_SetValueForKey( cs, "b", cvars::bg_sniperWar.svalue );
    Info_SetValueForKey( cs, "c", cvars::bg_weapons.svalue );
    Info_SetValueForKey( cs, "d", cvars::bg_wolfrof.svalue );

    // Class Restrictions
    char val_buf[16];
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxEngineers.ivalue);
    Info_SetValueForKey( cs, "e", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxMedics.ivalue);
    Info_SetValueForKey( cs, "f", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxFieldOps.ivalue);
    Info_SetValueForKey( cs, "g", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxCovertOps.ivalue);
    Info_SetValueForKey( cs, "h", val_buf );

    // Weapon Restrictions
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxPanzers.ivalue);
    Info_SetValueForKey( cs, "i", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxMG42s.ivalue);
    Info_SetValueForKey( cs, "j", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxMortars.ivalue);
    Info_SetValueForKey( cs, "k", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxGrenLaunchers.ivalue);
    Info_SetValueForKey( cs, "l", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxFlamers.ivalue);
    Info_SetValueForKey( cs, "m", val_buf );
    Com_sprintf(val_buf, sizeof(val_buf), "%d", cvars::bg_maxM97s.ivalue);
	Info_SetValueForKey( cs, "n", val_buf );
	Info_SetValueForKey(cs, "K", "0"); // Reserved PPSh slot: disabled for old clients.

    // Skill-5 cvars
    Info_SetValueForKey( cs, "o", cvars::bg_sk5_battle.svalue );
    Info_SetValueForKey( cs, "p", cvars::bg_sk5_lightweap.svalue );
    Info_SetValueForKey( cs, "q", cvars::bg_sk5_cvops.svalue );
    Info_SetValueForKey( cs, "r", cvars::bg_sk5_eng.svalue );
    Info_SetValueForKey( cs, "s", cvars::bg_sk5_fdops.svalue );
    Info_SetValueForKey( cs, "t", cvars::bg_sk5_medic.svalue );
    Info_SetValueForKey( cs, "u", cvars::bg_sk5_soldier.svalue );

    // Skill Specific
    Info_SetValueForKey( cs, "v", cvars::bg_covertops.svalue );

    // Fixed physics
    // Force fixedphysicsfps range.  This is per etpub's implementation
    if (cvars::bg_fixedphysicsfps.ivalue < 60)
        cvars::bg_fixedphysicsfps.set("60");
    else if (cvars::bg_fixedphysicsfps.ivalue > 333)
        cvars::bg_fixedphysicsfps.set("333");

    Info_SetValueForKey( cs, "w", cvars::bg_fixedphysics.svalue );
    Info_SetValueForKey( cs, "x", cvars::bg_fixedphysicsfps.svalue );

    Info_SetValueForKey( cs, "z", cvars::bg_proneDelay.svalue );

    // PARAZITINFO2 - Newer CVARs
    const std::string hudPolicy = G_HudMessagePolicy();
    if (hudPolicy[0] != '0') Info_SetValueForKey(cs2, "S", hudPolicy.c_str());
    Info_SetValueForKey(cs2, "Q", g_parazitMultiView.integer ? "1" : "0");
    Info_SetValueForKey(cs2, "P", cvars::bg_sniperBreath.ivalue == 1 ? "1" : "0");
    Info_SetValueForKey( cs2, "A", cvars::bg_doubleJump.svalue );
    Info_SetValueForKey( cs2, "B", cvars::bg_djHeight.svalue );
    Info_SetValueForKey( cs2, "C", cvars::bg_weaponsenable.svalue );

    // g_noReload and g_noCharge for bgame
    Info_SetValueForKey( cs2, "D", cvars::g_noReload.svalue );
    Info_SetValueForKey( cs2, "E", cvars::g_noCharge.svalue );

    // g_spawnInvulNoClip for client-side prediction
    Info_SetValueForKey( cs2, "F", va("%i", g_spawnInvulNoClip.integer) );

    // PRZAC enabled status - so client knows whether to run anticheat
    Info_SetValueForKey( cs2, "G", cvars::g_przacEnable.svalue );
    
    // PRZAC feature flags - client checks these before sending data
    Info_SetValueForKey( cs2, "H", cvars::g_przacModuleScan.svalue );      // Module scan enabled
    Info_SetValueForKey( cs2, "N", cvars::g_przacMemoryScan.svalue );      // In-process memory fingerprints (opt-in)
    // Replicate the effective renderer-check gate so toggling either setting
    // also resets the client's one-report latch instead of discarding a report.
    Info_SetValueForKey( cs2, "I", (cvars::g_przacAntiTamper.ivalue && cvars::g_przacCheckWallhack.ivalue) ? "1" : "0" );
    Info_SetValueForKey( cs2, "J", cvars::g_przacCheckSpeedhack.svalue );  // Speedhack check enabled

    // Newer clients may send supplemental SHA-256 module digests and bounded
    // advisory Authenticode status. Legacy clients ignore this key.
    Info_SetValueForKey( cs2, "R", "1" );

	// "K" is taken!!! (shit code -> shit fixes)

    // Missile Cameras
    Info_SetValueForKey( cs2, "L", va("%i", g_missileCams.integer & 47) );
    // Engine Limbo objective camera authorization
    Info_SetValueForKey( cs2, "O", va("%i", g_parazitObjectiveCam.integer != 0) );

    // Custom class max HP active flag
    {
        int hasCustom = 0;
        if ( g_classesMaxHP.string[0] ) {
            int classHP[NUM_PLAYER_CLASSES] = {0};
            int n = sscanf( g_classesMaxHP.string, "%i %i %i %i %i",
                &classHP[PC_SOLDIER], &classHP[PC_MEDIC], &classHP[PC_ENGINEER],
                &classHP[PC_FIELDOPS], &classHP[PC_COVERTOPS] );
            if ( n == NUM_PLAYER_CLASSES ) {
                for ( int i = 0; i < NUM_PLAYER_CLASSES; i++ ) {
                    if ( classHP[i] > 0 ) { hasCustom = 1; break; }
                }
            }
        }
        Info_SetValueForKey( cs2, "M", va("%i", hasCustom) );
    }

}

// Sends an xcs command only when the quoted value fits the engine's reliable
// command limit and cannot inject a line break or quote. prefix includes the
// opening quote, e.g. "xcs 1 \"".
static bool G_SendXcsCommand( int clientNum, const char *prefix, const char *value ) {
    if ( !value ) value = "";
    char command[2048];
    Com_sprintf( command, sizeof(command), "%s%s\"", prefix, value );
    if ( !ParazitReliableValueFits( prefix, value ) ||
         !ParazitReliableCommandFits( command ) ) {
        G_Printf( "^3XCS command '%s' rejected for client %d: invalid quoting or exceeds 1022 bytes.\n",
            prefix, clientNum );
        return false;
    }
    trap_SendServerCommand( clientNum, command );
    return true;
}

void G_UpdateParazitCS() {
    char cs[MAX_INFO_STRING];
    char cs2[MAX_INFO_STRING];

    G_BuildParazitCS( cs, sizeof(cs), cs2, sizeof(cs2) );

    G_SendXcsCommand( -1, "xcs 1 \"", cs );
    G_SendXcsCommand( -1, "xcs 2 \"", cs2 );
}

/*
================
G_SendParazitCS
----------------
Marks a connecting client for deferred parazit data sends.
Called during ClientBegin. ALL sends are deferred to G_ProcessPendingCommands()
which runs each frame and throttles to CMDS_PER_CLIENT_PER_FRAME to prevent
"CL_GetServerCommand: a reliable command was cycled out".
================
*/
void G_SendParazitCS( int clientNum ) {
    if ( clientNum < 0 || clientNum >= MAX_CLIENTS ) {
        return;
    }

    // Mark this client for deferred XCS + NCS sends
    przac::Server::queueForcedCvars(clientNum);
    level.xcsPendingPhase[clientNum] = 0;
    auto &sync = level.ncsClient[clientNum];
    char info[MAX_INFO_STRING];
    trap_GetUserinfo(clientNum, info, sizeof(info));
    sync.supportsAck = !strcmp(Info_ValueForKey(info, "ncsproto"), "1") ? qtrue : qfalse;
    // Keep an outstanding block across resync requests; its ACK releases the new scan.
    if (!sync.supportsAck) sync.awaiting = 0;
    sync.cursor = 0;
    sync.remaining = 0;
    for (int i = 0; i < NCS_MAX; ++i) {
        sync.pending[i] = sync.pending[i] || level.ncs[i][0];
        sync.remaining += sync.pending[i];
    }
}

// XCS phases for per-frame incremental sending.
// Phases 0-3 are fixed commands; phases 4+ are weapon scripts (one per weapon index);
// after all weapons, remaining fixed commands are sent.
#define XCS_PHASE_CS1       0
#define XCS_PHASE_CS2       1
#define XCS_PHASE_SKILLS    2
#define XCS_PHASE_WATERMARK 3
#define XCS_PHASE_WEAPONS   4  // phases 4 through 4+WP_NUM_WEAPONS-1
#define XCS_PHASE_MAPXP_A   (XCS_PHASE_WEAPONS + WP_NUM_WEAPONS)
#define XCS_PHASE_MAPXP_B   (XCS_PHASE_MAPXP_A + 1)
#define XCS_PHASE_CHARGE    (XCS_PHASE_MAPXP_B + 1)
#define XCS_PHASE_FILTER    (XCS_PHASE_CHARGE + 1)
#define XCS_PHASE_ENDGAME   (XCS_PHASE_FILTER + 1)
#define XCS_PHASE_AWARDS    (XCS_PHASE_ENDGAME + 1)
#define XCS_PHASE_DONE      (XCS_PHASE_AWARDS + 1)

/*
================
G_SendXcsPhased
----------------
Sends one XCS command per call based on the current phase.
Returns 1 if a command was sent, 0 if the phase was skipped (no data).
Advances xcsPendingPhase. Sets to -1 when all phases complete.
================
*/
static int G_SendXcsPhased( int clientNum ) {
    int phase = level.xcsPendingPhase[clientNum];

    if ( phase < 0 || phase >= XCS_PHASE_DONE ) {
        level.xcsPendingPhase[clientNum] = -1;
        return 0;
    }

    int sent = 0;

    switch ( phase ) {
    case XCS_PHASE_CS1: {
        char cs[MAX_INFO_STRING], cs2[MAX_INFO_STRING];
        G_BuildParazitCS( cs, sizeof(cs), cs2, sizeof(cs2) );
        sent = G_SendXcsCommand( clientNum, "xcs 1 \"", cs ) ? 1 : 0;
        break;
    }
    case XCS_PHASE_CS2: {
        char cs[MAX_INFO_STRING], cs2[MAX_INFO_STRING];
        G_BuildParazitCS( cs, sizeof(cs), cs2, sizeof(cs2) );
        sent = G_SendXcsCommand( clientNum, "xcs 2 \"", cs2 ) ? 1 : 0;
        break;
    }
    case XCS_PHASE_SKILLS: {
        char info[MAX_INFO_STRING] = { '\0' };
        for (int i = 0; i < SK_NUM_SKILLS; i++) {
            Info_SetValueForKey(info, va("skill_%i",i), va("%i %i %i %i %i",
                skillLevels[i][1], skillLevels[i][2], skillLevels[i][3],
                skillLevels[i][4], skillLevels[i][5]));
        }
        sent = G_SendXcsCommand( clientNum, "xcs s \"", info ) ? 1 : 0;
        break;
    }
    case XCS_PHASE_WATERMARK: {
        char wm[MAX_INFO_STRING] = { '\0' };
        Info_SetValueForKey( wm, "wmFA", va("%i", g_watermarkFadeAfter.integer));
        Info_SetValueForKey( wm, "wmFT", va("%i", g_watermarkFadeTime.integer));
        Info_SetValueForKey( wm, "wmFN", g_watermark.string );
        sent = G_SendXcsCommand( clientNum, "xcs m \"", wm ) ? 1 : 0;
        break;
    }
    case XCS_PHASE_MAPXP_A:
        if ( level.axisMapsXP[0] ) {
            sent = G_SendXcsCommand( clientNum, "xcs a \"", level.axisMapsXP ) ? 1 : 0;
        }
        break;
    case XCS_PHASE_MAPXP_B:
        if ( level.alliedMapsXP[0] ) {
            sent = G_SendXcsCommand( clientNum, "xcs b \"", level.alliedMapsXP ) ? 1 : 0;
        }
        break;
    case XCS_PHASE_CHARGE:
        if ( level.rpcsChargeTimes[0] ) {
            sent = G_SendXcsCommand( clientNum, "xcs c \"", level.rpcsChargeTimes ) ? 1 : 0;
        }
        break;
    case XCS_PHASE_FILTER:
        if ( level.rpcsFilterCams[0] ) {
            sent = G_SendXcsCommand( clientNum, "xcs f \"", level.rpcsFilterCams ) ? 1 : 0;
        }
        break;
    case XCS_PHASE_AWARDS:
        if (level.rpcsRoundAwards[0]) {
            sent = G_SendXcsCommand(clientNum, "xcs awards \"", level.rpcsRoundAwards) ? 1 : 0;
        }
        break;
    case XCS_PHASE_ENDGAME:
        if (level.rpcsPerformanceAwards[0]) {
            if (G_SendXcsCommand(clientNum, "xcs performanceawards \"", level.rpcsPerformanceAwards)) sent++;
        }
        if (level.rpcsCombatAwards[0]) {
            if (G_SendXcsCommand(clientNum, "xcs combatawards \"", level.rpcsCombatAwards)) sent++;
        }
        if ( level.rpcsEndgameStats[0] ) {
            if (G_SendXcsCommand( clientNum, "xcs e \"", level.rpcsEndgameStats )) sent++;
        }
        break;
    default:
        // Weapon script phases (XCS_PHASE_WEAPONS + weaponIndex)
        if ( phase >= XCS_PHASE_WEAPONS && phase < XCS_PHASE_MAPXP_A ) {
            int wpIdx = phase - XCS_PHASE_WEAPONS;
            weaponScriptDef_t *script = G_GetWeaponScript( wpIdx );
            if ( script && script->hasScript ) {
                char wcs[MAX_INFO_STRING];
                char prefix[32];
                G_BuildWeaponScriptInfo(wpIdx, wcs, sizeof(wcs));
                Com_sprintf(prefix, sizeof(prefix), "xcs w %i \"", wpIdx);
                sent = G_SendXcsCommand( clientNum, prefix, wcs ) ? 1 : 0;
            }
        }
        break;
    }

    level.xcsPendingPhase[clientNum] = phase + 1;
    if ( phase + 1 >= XCS_PHASE_DONE ) {
        level.xcsPendingPhase[clientNum] = -1;
    }

    return sent;
}

/*
================
G_ProcessPendingCommands
----------------
Called every server frame from G_RunFrame.
Processes all deferred reliable commands with per-client throttling:
1. CS_PLAYERS dirty flags → trap_SetConfigstring (max 4 per frame total)
2. Per-client XCS pending → sends xcs commands when throttle allows
3. Per-client NCS pending → sends ncs entries when throttle allows
4. NCS dirty flags → broadcasts runtime changes to completed clients

Limited to CMDS_PER_CLIENT_PER_FRAME reliable commands per client per frame
to prevent "CL_GetServerCommand: a reliable command was cycled out".
================
*/
void G_ProcessPendingCommands( void ) {
    // Wait for clients to finish loading after map_restart before sending deferred commands.
    // During loading, clients can't acknowledge reliable commands, so the engine's 128-slot
    // buffer accumulates. Init broadcasts (configstrings, mapconfigs) must be acknowledged
    // first before we add XCS/NCS/CS_PLAYERS to the buffer.
    if ( level.deferredSendDelay > 0 ) {
        level.deferredSendDelay--;
        return;
    }

    // Part 1: Process CS_PLAYERS dirty flags (throttled to 2 per frame total)
    // Each trap_SetConfigstring broadcasts to ALL clients, consuming one reliable
    // command slot per client. With 33+ clients, we keep this very low.
    {
        int csProcessed = 0;
        for ( int i = 0; i < level.maxclients && csProcessed < 2; i++ ) {
            if ( level.csPlayersDirty[i] ) {
                level.csPlayersDirty[i] = qfalse;
                trap_SetConfigstring( CS_PLAYERS + i, level.csPlayersData[i] );
                csProcessed++;
            }
        }
    }

    // Mark current NCS values per recipient, even while an earlier block awaits
    // its ACK. Changes made while awaiting are coalesced into one pending entry.
    for ( int i = 0; i < NCS_MAX; ++i ) {
        if ( !level.ncsDirty[i] ) continue;
        level.ncsDirty[i] = qfalse;
        for ( int c = 0; c < level.maxclients; ++c ) {
            auto &sync = level.ncsClient[c];
            if ( level.clients[c].pers.connected == CON_CONNECTED &&
                !(g_entities[c].r.svFlags & SVF_BOT) && !sync.pending[i] ) {
                sync.pending[i] = 1;
                ++sync.remaining;
            }
        }
    }

    // Part 2: Process per-client deferred sends (XCS + NCS).
    // Compatible clients (ncsproto=1) receive a bounded window of at most four
    // data commands plus one ncsblock marker and confirm it with ncsack.
    // Legacy clients keep a paced fallback of one command per 100 ms.
    for ( int c = 0; c < level.maxclients; c++ ) {
        if ( level.clients[c].pers.connected != CON_CONNECTED ) {
            level.xcsPendingPhase[c] = -1;
            memset( &level.ncsClient[c], 0, sizeof(level.ncsClient[c]) );
            continue;
        }

        int budget = CMDS_PER_CLIENT_PER_FRAME;
        budget -= przac::Server::sendPendingForcedCvar(c);

        auto &sync = level.ncsClient[c];
        if ( budget <= 0 || (g_entities[c].r.svFlags & SVF_BOT) ) continue;
        if ( sync.awaiting ) {
            // Engine flood protection can discard a client command. Repeat only
            // the marker, never the resources. The ACK confirms this block.
            if ( sync.markerRetries < 2 && level.time >= sync.nextSendTime ) {
                ++sync.markerRetries;
                trap_SendServerCommand(c, va("ncsblock %d %d", ParazitNcsEpoch(level.startTime), sync.awaiting));
                sync.nextSendTime = level.time + 2000;
            }
            continue;
        }
        if ( (!sync.remaining && level.xcsPendingPhase[c] < 0) ||
             (!sync.supportsAck && level.time < sync.nextSendTime) ) continue;

        // Bound the combined XCS/NCS window. At most four 1022-byte data
        // commands may await acknowledgement, leaving room for snapshots and chat.
        const int blockSize = 4;
        while ( level.xcsPendingPhase[c] >= 0 && budget > 1 && sync.blockEntries < blockSize ) {
            const int used = G_SendXcsPhased( c );
            budget -= used;
            sync.blockEntries += used;
            if ( used && !sync.supportsAck ) break;
        }
        if ( !sync.supportsAck && sync.blockEntries ) {
            sync.blockEntries = 0;
            sync.nextSendTime = level.time + 100;
            continue;
        }

        int sent = 0;
        while ( sync.remaining && sent < budget - (sync.supportsAck ? 1 : 0) &&
                sync.blockEntries < blockSize ) {
            int i = sync.cursor;
            sync.cursor = (i + 1) % NCS_MAX;
            if ( !sync.pending[i] ) continue;
            sync.pending[i] = 0;
            --sync.remaining;
            if ( !level.ncs[i][0] ) continue;	// entry was cleared while pending
            char command[MAX_STRING_CHARS];
            Com_sprintf( command, sizeof(command), "ncs %i \"%s\"", i, level.ncs[i] );
            if ( !ParazitReliableCommandFits(command) ) {
                G_Printf("^3NCS entry %d skipped: command exceeds 1022 bytes.\n", i);
                continue;
            }
            trap_SendServerCommand(c, command);
            ++sent;
            if ( !sync.supportsAck ) break;
            ++sync.blockEntries;
        }
        if ( sync.supportsAck ) {
            // Reliable ordering ensures resource registration precedes the ACK.
            if ( (sync.remaining || level.xcsPendingPhase[c] >= 0) &&
                 sync.blockEntries < blockSize ) continue;
            if ( !sync.blockEntries ) continue;
            sync.blockEntries = 0;
            sync.awaiting = ++level.ncsSequence;
            sync.markerRetries = 0;
            sync.nextSendTime = level.time + 2000;
            trap_SendServerCommand(c, va("ncsblock %d %d", ParazitNcsEpoch(level.startTime), sync.awaiting));
        } else {
            sync.nextSendTime = level.time + 100;
        }
    }
}

/*************************************************
				Poison Syringes
*************************************************/
void G_ResetPoisonEvent( gentity_t *ent, int eventNum ) {
	if (eventNum < MAX_POISONEVENTS && eventNum >= 0) {
		ent->client->pmext.poisonEvents[eventNum].fireTime = 0;
		ent->client->pmext.poisonEvents[eventNum].poisoner = 0;
	}
}

void G_ResetPoisonEvents( gentity_t *ent ) {
	int i;
	if (!ent || !ent->client)
		return;

	for( i = 0; i < MAX_POISONEVENTS; i++ ){
		G_ResetPoisonEvent( ent, i );
	}
}

void G_AddPoisonEvent( gentity_t *ent, gentity_t *attacker ) {
	int best = -1;
	int besttime = 0;
	int i;

	if (!ent || !ent->client || !attacker || !attacker->client)
		return;

	for( i = 0; i < MAX_POISONEVENTS; i++ ) {
		if( !ent->client->pmext.poisonEvents[i].fireTime ) {
			best = i;
			break;
		}

		if( best == -1 || ent->client->pmext.poisonEvents[i].fireTime < besttime ) {
			besttime = ent->client->pmext.poisonEvents[i].fireTime;
			best = i;
			continue;
		}
	}

	ent->client->pmext.poisonEvents[best].fireTime = level.time;
	ent->client->pmext.poisonEvents[best].poisoner = attacker-g_entities;
}

void G_RunPoisonEvents( gentity_t *ent ) {
	gentity_t *attacker;
	int i;

	if( !ent || !ent->client )
		return;

	for( i = 0; i < MAX_POISONEVENTS; i++ ) {
		if( ent->client->pmext.poisonEvents[i].fireTime && ent->client->pmext.poisonEvents[i].fireTime < level.time ) {

			// Error check the attacker
			attacker = g_entities + ent->client->pmext.poisonEvents[i].poisoner;
			if( !attacker || !attacker->client || !ISONTEAM(attacker) ) {
				G_ResetPoisonEvent( ent, i );
				continue;
			}

			// Set next interval
			ent->client->pmext.poisonEvents[i].fireTime = level.time + POISONINTERVAL;

			// Damage
			if ((g_friendlyFire.integer & FF_ENABLE) || !OnSameTeam( ent, attacker )) {
				G_Damage( ent, attacker, attacker, 0, 0, (int)BG_WeaponScriptValue(WP_POISON_SYRINGE, WSF_DAMAGE, POISONDAMAGE), 0, MOD_POISON_SYRINGE );
				// XP
				if( !OnSameTeam( ent, attacker ) ) {
					G_AddSkillPoints( attacker, SK_BATTLE_SENSE, 0.5f );
				} else {
					G_LoseSkillPoints( attacker, SK_BATTLE_SENSE, 0.5f );
				}
			}
		}
	}
}

qboolean G_IsPoisoned( gentity_t *ent ) {
	int i;

	if (!ent || !ent->client)
		return qfalse;

	for( i = 0; i < MAX_POISONEVENTS; i++ ) {
		if( ent->client->pmext.poisonEvents[i].fireTime )
			return qtrue;
	}

	return qfalse;
}

void G_ResetOnePoisonEvent( gentity_t *ent ) {
	int i;

	if (!ent || !ent->client)
		return;

	if (!G_IsPoisoned( ent ))
		return;

	do {
		i = rand() % MAX_POISONEVENTS;
	} while (!ent->client->pmext.poisonEvents[i].fireTime);

	G_ResetPoisonEvent( ent, i );
}

/*
===============
G_PlaySound_Cmd
---------------
Jaybird
Plays a full volume sound for a given player
===============
*/
void G_PlaySound_Cmd( void )
{
    vector<string> args;
    Engine::args(args);

    if (args.size() < 2 || args.size() > 3) {
        G_Printf("usage: playsound [name|#] <sound>\n");
        return;
    }

    if (args.size() == 3) {
        Client* client;
        text::Buffer ebuf;
        if (cmd::matchClient(args[1].c_str(), client, ebuf)) {
            text::Buffer buf;
            buf << "playsound: " << ebuf;
            cmd::print(NULL, buf, false);
            return;
        }

    	int index = G_SoundIndex(args[2].c_str());
        gentity_t* ent = G_TempEntity(client->gentity.r.currentAngles, EV_GLOBAL_CLIENT_SOUND);
        ent->s.teamNum = client->slot;
        ent->s.eventParm = index;
    } else {
		G_globalSound(args[1].c_str());
	}
}

/*
==================
G_PlaySoundEnv_Cmd
------------------
Jaybird
Plays a sound in relative to a player's position
==================
*/
void G_PlaySoundEnv_Cmd(void)
{
    vector<string> args;
    Engine::args(args);

    if (args.size() != 3) {
		G_Printf("usage: playsound_env <name|#> <sound>\n");
		return;
	}

    Client* client;
    text::Buffer ebuf;
    if (cmd::matchClient(args[1], client, ebuf)) {
        text::Buffer buf;
        buf << "playsound_env: " << ebuf;
        cmd::print(NULL, buf, false);
        return;
    }

	int index = G_SoundIndex(args[2].c_str());
	G_Sound(&client->gentity, index);
}

/*
=====================
Shoutcaster Functions
---------------------
The following functions handle the logging in/assignment
of players to be designated as shoutcasters
=====================
*/
void G_ShoutcasterLogin(gentity_t *ent)
{
    if (!ent) {
        G_Printf("Console cannot login to shoutcaster.\n");
        return;
    }

	if (ent->client->sess.shoutcaster) {
		CP("print \"You are already a shoutcaster.\n\"");
		return;
	}

	if (!*g_shoutcastpassword.string) {
		CP("print \"Sorry, shoutcasters are disabled on this server.\n\"");
		return;
	}

    vector<string> args;
    Engine::args(args);

    if (args.size() != 2) {
		CP(va("print \"Usage: %s <password>\n\"", args[0].c_str()));
		return;
	}

	if (args[1] != g_shoutcastpassword.string) {
		CP("print \"Invalid shoutcaster password!\n\"");
		return;
	}

	ent->client->sess.shoutcaster = 1;
	ClientUserinfoChanged(ent-g_entities);
}

void G_ShoutcasterLogout(gentity_t *ent)
{
    if (!ent) {
        G_Printf("Console cannot logout of shoutcaster\n");
        return;
    }

	if (!ent->client->sess.shoutcaster) {
		CP("print \"You are not a shoutcaster.\n\"");
		return;
	}

	ent->client->sess.shoutcaster = 0;
	ClientUserinfoChanged(ent-g_entities);
}

void G_MakeShoutcaster()
{
    vector<string> args;
    Engine::args(args);

    if (args.size() != 2) {
		G_Printf("print \"Usage: %s <name|#>\n\"", args[0].c_str());
		return;
	}

    text::Buffer ebuf;
    Client* client;
    if (cmd::matchClient(args[1], client, ebuf)) {
        text::Buffer buf;
        buf << args[0] << ": " << ebuf;
        cmd::print(NULL, buf);
        return;
    }

    client->gclient.sess.shoutcaster = 1;
    ClientUserinfoChanged(client->slot);
}

void G_RemoveShoutcaster()
{
    vector<string> args;
    Engine::args(args);

    if (args.size() != 2) {
		G_Printf("print \"Usage: %s <name|#>\n\"", args[0].c_str());
		return;
	}

    text::Buffer ebuf;
    Client* client;
    if (cmd::matchClient(args[1], client, ebuf)) {
        text::Buffer buf;
        buf << args[0] << ": " << ebuf;
        cmd::print(NULL, buf);
        return;
    }

    client->gclient.sess.shoutcaster = 0;
    ClientUserinfoChanged(client->slot);
}

/*
==================
G_LiveUniformSteal
==================
*/
qboolean G_LiveUniformSteal(gentity_t *ent, gentity_t *traceEnt) {

	if (!(cvars::bg_covertops.ivalue & COPS_LIVEUNI))
		return qfalse;
	if ( G_HasJayFlag( traceEnt, 1, JF_LOSTPANTS ))
		return qfalse; //already lost uniform
	if (ent->client->sess.playerType != PC_COVERTOPS)
		return qfalse;
	if (ent->health <= 0) 
		return qfalse;
	if (ent->client->ps.powerups[PW_OPS_DISGUISED])
		return qfalse;
	if (ent->client->ps.powerups[PW_BLUEFLAG] || ent->client->ps.powerups[PW_REDFLAG])
		return qfalse;
	if (traceEnt->stealProgress < 250 ) {
		traceEnt->stealProgress += 5;
		traceEnt->stealTime = level.time;
		return qfalse;
	}

	// Reset steal time in case they lose their uni again :X
	traceEnt->stealProgress = 0;

	ent->client->ps.powerups[PW_OPS_DISGUISED] = 1;
	ent->client->ps.powerups[PW_OPS_CLASS_1] = traceEnt->client->sess.playerType & 1;
	ent->client->ps.powerups[PW_OPS_CLASS_2] = traceEnt->client->sess.playerType & 2;
	ent->client->ps.powerups[PW_OPS_CLASS_3] = traceEnt->client->sess.playerType & 4;

	// Take away their uniform
	G_SetJayFlag( traceEnt, 1, JF_LOSTPANTS );
	traceEnt->client->ps.powerups[PW_OPS_DISGUISED] = 0;

	// And give stealer's back
	G_RemoveJayFlag( ent, 1, JF_LOSTPANTS );

	// sound effect
	G_AddEvent( ent, EV_DISGUISE_SOUND, 0 );

	G_AddSkillPoints( ent, SK_MILITARY_INTELLIGENCE_AND_SCOPED_WEAPONS, 5.f );
	G_DebugAddSkillPoints( ent, SK_MILITARY_INTELLIGENCE_AND_SCOPED_WEAPONS, 5, "stealing uniform of a live player" ); 

	Q_strncpyz( ent->client->disguiseNetname, g_entities[traceEnt->s.clientNum].client->pers.netname, sizeof(ent->client->disguiseNetname) );
	ent->client->disguiseRank = g_entities[traceEnt->s.clientNum].client ? g_entities[traceEnt->s.clientNum].client->sess.rank : 0;

	ClientUserinfoChanged( ent->s.clientNum );

	return qtrue;
}

/*
====================
G_UniformRestore
Jaybird
====================
*/
qboolean G_UniformRestore(gentity_t *stealer, gentity_t *deadguy) 
{
	if ( !G_HasJayFlag( stealer, 1, JF_LOSTPANTS ))
		return qfalse;
	if (deadguy->activator)
		return qfalse; // already used corpse
	if (BODY_TEAM(deadguy) >= 4)
		return qfalse;
	if (BODY_VALUE(deadguy) < 250) {
		BODY_VALUE(deadguy) += 5;
		return qtrue;
	}

	deadguy->nextthink = deadguy->timestamp + BODY_TIME(BODY_TEAM(deadguy));

	deadguy->activator = stealer;
	deadguy->s.time2 =	1;

	// sound effect
	G_AddEvent(stealer, EV_DISGUISE_SOUND, 0);

	// I guess this disables future use of the corpse 
	BODY_TEAM(deadguy) += 4;

	G_RemoveJayFlag( stealer, 1, JF_LOSTPANTS );

	return qtrue;
}

/*
===================
JayFlags functions
===================
*/
void G_SetJayFlag( gentity_t *ent, int set, int flag ) {
	if( !ent || !ent->client )
		return;

	if( set == 1 ) {
		ent->client->ps.persistant[PERS_JAYFLAGS1] |= flag;
		ent->s.effect1Time |= flag;
	}
	else if( set == 2 ) {
		ent->client->ps.persistant[PERS_JAYFLAGS2] |= flag;
		ent->s.effect2Time |= flag;
	}
}

void G_RemoveJayFlag( gentity_t *ent, int set, int flag ) {
	if( !ent || !ent->client )
		return;

	if( set == 1 ) {
		ent->client->ps.persistant[PERS_JAYFLAGS1] &= ~flag;
		ent->s.effect1Time &= ~flag;
	}
	else if( set == 2 ) {
		ent->client->ps.persistant[PERS_JAYFLAGS2] &= ~flag;
		ent->s.effect2Time &= ~flag;
	}
}

qboolean G_HasJayFlag( gentity_t *ent, int set, int flag ) {
	if( !ent || !ent->client )
		return qfalse;
	if( set == 1 ) {
		if( ent->client->ps.persistant[PERS_JAYFLAGS1] & flag )
			return qtrue;
		if( ent->s.effect1Time & flag )
			return qtrue;
	}
	else if( set == 2 ) {
		if( ent->client->ps.persistant[PERS_JAYFLAGS2] & flag )
			return qtrue;
		if( ent->s.effect2Time & flag )
			return qtrue;
	}
	return qfalse;
}

/*
=============
G_SkillForMod
-------------
Jaybird
Returns a skill for a given method of death
=============
*/
int G_SkillForMOD( int wp ) {
	switch( wp ) {
		case MOD_KNIFE:
		case MOD_THROWING_KNIFE:
		case MOD_LUGER:
		case MOD_COLT:
		case MOD_MP40:
		case MOD_THOMPSON:
		case MOD_STEN:
		case MOD_GARAND:
		case MOD_SILENCER:
		case MOD_FG42:
		case MOD_CARBINE:
		case MOD_KAR98:
		case MOD_SILENCED_COLT:
		case MOD_K43:
		case MOD_AKIMBO_COLT:
		case MOD_AKIMBO_LUGER:
		case MOD_AKIMBO_SILENCEDCOLT:
		case MOD_AKIMBO_SILENCEDLUGER:
		case MOD_GRENADE_LAUNCHER:
		case MOD_GRENADE_PINEAPPLE:
		case MOD_SMOKEGRENADE:
		case MOD_PPSH:
		case MOD_M97:
			return SK_LIGHT_WEAPONS;
		case MOD_MOBILE_MG42:
		case MOD_MACHINEGUN:
		case MOD_BROWNING:
		case MOD_MG42:
		case MOD_PANZERFAUST:
		case MOD_FLAMETHROWER:
		case MOD_MORTAR:
			return SK_HEAVY_WEAPONS;
		case MOD_GARAND_SCOPE:
		case MOD_K43_SCOPE:
		case MOD_FG42SCOPE:
		case MOD_SATCHEL:
		case MOD_POISON_GAS:
			return SK_MILITARY_INTELLIGENCE_AND_SCOPED_WEAPONS;
		case MOD_DYNAMITE:
		case MOD_LANDMINE:
		case MOD_GPG40:
		case MOD_M7:
			return SK_EXPLOSIVES_AND_CONSTRUCTION;
		case MOD_ARTY:
		case MOD_AIRSTRIKE:
			return SK_SIGNALS;
		case MOD_POISON_SYRINGE:
        case MOD_GOOMBA:
            return SK_BATTLE_SENSE;
		default:
			return -1;
	}
}

/*
==================
G_CanisterKickTouch
------------------
Touch handler for kicking canisters (grenades, airstrikes, smokegrenades)
when g_canisterKick is enabled.
==================
*/
static void G_RedirectCanister( gentity_t *ent, gentity_t *other, bool throwback ) {
	vec3_t kickDir, kickVel;
	float kickDistance;
	float velocitySq;

	// Debug output
	if( g_developer.integer ) {
		G_Printf("G_CanisterKickTouch called: ent=%d, other=%d\n", 
			ent ? (int)(ent - g_entities) : -1, 
			other ? (int)(other - g_entities) : -1);
	}

	// Validate both entities before touching their client and trajectory state.
	if( !ent || !ent->inuse || ent->s.eType != ET_MISSILE ||
		!G_IsKickableCanister( ent->s.weapon ) ) {
		if( g_developer.integer ) G_Printf("  -> Failed: invalid or non-kickable projectile\n");
		return;
	}
	if( !other || !other->client ) {
		if( g_developer.integer ) G_Printf("  -> Failed: other is not a client\n");
		return;
	}
	if( ent->s.weapon == WP_DYNAMITE && !ParazitCanKickDynamite(ent->s.teamNum) ) {
		if( g_developer.integer ) G_Printf("  -> Failed: armed dynamite cannot be kicked\n");
		return;
	}

	// Must be enabled
	if( !g_canisterKick.integer ) {
		if( g_developer.integer ) G_Printf("  -> Failed: g_canisterKick is disabled\n");
		return;
	}

	// Don't kick if the canister is moving very fast (airborne at high speed)
	// Grenades can be kicked when they've slowed down to reasonable speeds
	velocitySq = VectorLengthSquared( ent->s.pos.trDelta );
	if( velocitySq > SQR(300) ) {
		if( g_developer.integer ) G_Printf("  -> Failed: velocity too high (%.0f > %d)\n", sqrt(velocitySq), 300);
		return;
	}

	const bool handGrenade = ent->s.weapon == WP_GRENADE_LAUNCHER ||
	                         ent->s.weapon == WP_GRENADE_PINEAPPLE;
	if (handGrenade && level.time < ent->grenadeKickReadyTime) return;

	// Get the kick direction based on player's facing direction
	VectorCopy( other->client->ps.viewangles, kickDir );
	if ( !throwback ) kickDir[PITCH] = 0;
	AngleVectors( kickDir, kickVel, NULL, NULL );

	// Get kick distance from cvar (default 250)
	kickDistance = g_canisterKickDistance.value;
	if( kickDistance < 50 ) {
		kickDistance = 50;  // Minimum kick
	} else if( kickDistance > 1000 ) {
		kickDistance = 1000;  // Maximum kick
	}

	// Apply kick velocity
	VectorScale( kickVel, kickDistance, kickVel );
	kickVel[2] += kickDistance * 0.4f;

	// Update the trajectory
	VectorCopy( ent->r.currentOrigin, ent->s.pos.trBase );
	VectorCopy( kickVel, ent->s.pos.trDelta );
	ent->s.pos.trType = TR_GRAVITY;
	ent->s.pos.trTime = level.time;

	if (handGrenade) {
		const int cooldown = ParazitGrenadeKickCooldown(g_parazitGrenadeKickCooldown.integer);
		ent->grenadeKickReadyTime = level.time + cooldown;
	}

	// Hand grenades retain damage attribution and their original camera owner.
	if( g_canisterKickOwner.integer && !handGrenade ) {
		ent->r.ownerNum = other->s.number;
		ent->parent = other;
		// Dynamite uses teamNum + 4 to distinguish an unarmed charge. Keep that
		// state when ownership changes so kicking it cannot arm the objective.
		if( ent->s.weapon != WP_DYNAMITE ) {
			ent->s.teamNum = other->client->sess.sessionTeam;
		}
	}

	// Debug: Kick succeeded!
	if( g_developer.integer ) {
		G_Printf("  -> SUCCESS! Kicked canister with distance=%.0f, velocity=(%.0f, %.0f, %.0f)\n",
			kickDistance, kickVel[0], kickVel[1], kickVel[2]);
	}

	// Play kick sound
	G_AddEvent( ent, EV_GENERAL_SOUND, G_SoundIndex("sound/parazit/push.wav" ));
}

void G_CanisterKickTouch( gentity_t *ent, gentity_t *other, trace_t * ) {
	G_RedirectCanister( ent, other, false );
}

void G_ThrowBackGrenade( gentity_t *player ) {
	gclient_t &client = *player->client;
	if ( level.time < client.nextGrenadeThrowback || !g_canisterKick.integer || !g_parazitGrenadeThrowback.integer ||
		level.intermissiontime || player->health <= 0 || player->active ||
		(client.sess.sessionTeam != TEAM_AXIS && client.sess.sessionTeam != TEAM_ALLIES) ||
		client.ps.pm_type != PM_NORMAL ||
		(client.ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) ||
		(client.ps.eFlags & EF_MOUNTEDTANK) ) {
		return;
	}

	client.nextGrenadeThrowback = level.time + 200;
	constexpr float reach = 96.0f;
	vec3_t eye, forward, mins, maxs;
	VectorCopy( client.ps.origin, eye );
	eye[2] += client.ps.viewheight;
	AngleVectors( client.ps.viewangles, forward, nullptr, nullptr );
	for ( int i = 0; i < 3; ++i ) {
		mins[i] = eye[i] - reach;
		maxs[i] = eye[i] + reach;
	}

	int candidates[MAX_GENTITIES];
	const int count = trap_EntitiesInBox( mins, maxs, candidates, MAX_GENTITIES );
	gentity_t *target = nullptr;
	float closest = reach;
	for ( int i = 0; i < count; ++i ) {
		gentity_t &grenade = g_entities[candidates[i]];
		if ( !grenade.inuse || grenade.s.eType != ET_MISSILE ||
			(grenade.s.weapon != WP_GRENADE_LAUNCHER && grenade.s.weapon != WP_GRENADE_PINEAPPLE) ||
			!ParazitCanThrowBackGrenade( level.time, grenade.nextthink, grenade.grenadeKickReadyTime,
				VectorLengthSquared(grenade.s.pos.trDelta) ) ) {
			continue;
		}

		vec3_t direction;
		VectorSubtract( grenade.r.currentOrigin, eye, direction );
		const float distance = VectorNormalize( direction );
		if ( distance >= closest || DotProduct( direction, forward ) < 0.75f ) {
			continue;
		}

		trace_t trace;
		trap_Trace( &trace, eye, nullptr, nullptr, grenade.r.currentOrigin, player->s.number, MASK_SHOT );
		if ( trace.startsolid || (trace.fraction < 1.0f && trace.entityNum != grenade.s.number) ) {
			continue;
		}

		target = &grenade;
		closest = distance;
	}
	if ( target ) {
		G_RedirectCanister( target, player, true );
	}
}

/*
==================
G_IsKickableCanister
------------------
Check if a weapon type is a kickable canister
==================
*/
qboolean G_IsKickableCanister( int weapon ) {
	switch( weapon ) {
		case WP_GRENADE_LAUNCHER:
		case WP_GRENADE_PINEAPPLE:
		case WP_DYNAMITE:
		case WP_SMOKE_MARKER:
		case WP_SMOKE_BOMB:
		case WP_POISON_GAS:
		case WP_BOMB_ALLIES:
		case WP_BOMB:
			return qtrue;
		default:
			return qfalse;
	}
}

/*
==================
ThrowingKnifeTouch
------------------
Jaybird - handle ammo pickup of idle
throwing knives.
==================
*/
void ThrowingKnifeTouch( gentity_t *ent, gentity_t *other, trace_t *trace) {
	ent->active = qfalse;

	// Only clients can pick knives up.
	if( !other->client ) {
		return;
   }

	// Give ammo if they can.
	if( other->client->ps.ammo[BG_FindClipForWeapon(WP_KNIFE)] < BG_MaxAmmoForWeapon( WP_KNIFE, 0 ))
		other->client->ps.ammo[BG_FindClipForWeapon(WP_KNIFE)]++;
	else
		return;

	// Pickup Sound
	if( ent->noise_index )
		G_AddEvent( other, EV_GENERAL_SOUND, ent->noise_index );

	// Item Pickup event
	if( other->client->pers.predictItemPickup )
		G_AddPredictableEvent( other, EV_ITEM_PICKUP, ent->s.modelindex );
	else
		G_AddEvent( other, EV_ITEM_PICKUP, ent->s.modelindex );

	// Cleanup
	ent->freeAfterEvent =	qtrue;
	ent->flags |=			FL_NODRAW;
	ent->r.svFlags |=		SVF_NOCLIENT;
	ent->s.eFlags |=		EF_NODRAW;
	ent->r.contents =		0;
	ent->nextthink =		0;
	ent->think =			0;
}

qboolean IsReflectable( int mod ) {
	switch( mod ) {
	case MOD_MACHINEGUN:
	case MOD_BROWNING:
	case MOD_MG42:
	case MOD_GRENADE:
	case MOD_ROCKET:
	case MOD_KNIFE:
	case MOD_LUGER:
	case MOD_COLT:
	case MOD_MP40:
	case MOD_THOMPSON:
	case MOD_STEN:
	case MOD_GARAND:
	case MOD_SNOOPERSCOPE:
	case MOD_SILENCER:
	case MOD_FG42:
	case MOD_FG42SCOPE:
	case MOD_PANZERFAUST:
	case MOD_GRENADE_LAUNCHER:
	case MOD_FLAMETHROWER:
	case MOD_GRENADE_PINEAPPLE:
	case MOD_MAPMORTAR:
	case MOD_MAPMORTAR_SPLASH:
	case MOD_CARBINE:
	case MOD_KAR98:
	case MOD_GPG40:
	case MOD_M7:
	case MOD_SATCHEL:
	case MOD_MOBILE_MG42:
	case MOD_SILENCED_COLT:
	case MOD_GARAND_SCOPE:
	case MOD_K43:
	case MOD_K43_SCOPE:
	case MOD_MORTAR:
	case MOD_AKIMBO_COLT:
	case MOD_AKIMBO_LUGER:
	case MOD_AKIMBO_SILENCEDCOLT:
	case MOD_AKIMBO_SILENCEDLUGER:
	case MOD_SMOKEGRENADE:
	case MOD_POISON_SYRINGE:
	case MOD_THROWING_KNIFE:
	case MOD_PPSH:
	case MOD_PARAZIT_STG44:
	case MOD_PARAZIT_MP34:
	case MOD_PARAZIT_BAR:
	case MOD_PARAZIT_DP27:
	case MOD_PARAZIT_MP38:
	case MOD_PARAZIT_MP41:
	case MOD_PARAZIT_BERETTA:
	case MOD_PARAZIT_RIFLE:
	case MOD_PARAZIT_ENFIELD:
	case MOD_PARAZIT_BAZOOKA:
    case MOD_M97:
		return qtrue;
	}
	return qfalse;
}

void G_TeamDamageRestriction( gentity_t *ent ) {
	int friendly = 0;
	int hits = 0;
	int i;
	unsigned int j;
	float percent;

	if( g_teamDamageRestriction.integer <= 0 )
		return;

	// Get totals
	for( i = 0; i < MOD_NUM_MODS; i++ ) {
		if( !IsReflectable( i ))
			continue;

		if (const int variant = BG_ArsenalIdForMod(i)) {
			const auto &stats = ent->client->pers.arsenalStats[variant - 1];
			hits += stats.totalHits;
			friendly += stats.friendlyHits;
			continue;
		}

		if(( j = G_weapStatIndex_MOD( i )) == WS_MAX )
			continue;

		hits += ent->client->sess.aWeaponStats[j].totalHits;
		friendly += ent->client->sess.aWeaponStats[j].friendlyHits;
	}

	// No hits yet!
	if( !hits )
		return;

	// Percentage
	percent = (float)friendly / (float)hits * 100.f;

	// Do nothing if below minimum hits
	if( friendly < g_teamDamageMinHits.integer )
		return;

	if( cmd::entityHasPermission( ent, priv::base::voteImmunity ))
		return;

	// Kick 'em?
	if( (int)percent > g_teamDamageRestriction.integer ) {
		trap_DropClient( ent-g_entities, va( "You have been automatically kicked because %.0f percent of your shots were friendly fire shots.", percent ), cache::kickTime );
	}
}

void G_AuthCheck( gentity_t *ent, char *version ) {
	char userinfo[MAX_INFO_STRING];

	if( !ent || !ent->client )
		return;

	if( !ent->clientCheckAlarm )
		return;

	trap_GetUserinfo( ent-g_entities, userinfo, sizeof( userinfo ));

	// Check Parazit version
	if( !version || !*version ) {
		version = Info_ValueForKey( userinfo, PARAZIT_WIRE_CLIENT_TITLE );
	}

	if( !*version )
		version = "[MISSING INFO]";
	else if( !Q_stricmp( version, PARAZIT_title ))
		version = "";

	// Jaybird - just warn them.  ET Client is too buggy.
	if( *version ) {
		CP( "cpm \"\n^1IMPORTANT: ^3See your console for a game warning!\"" );
		CP( "print \"^3*** ^1Invalid client detected ^3***^7\n\"" );
		CP( va( "print \"^xDetected: ^1%s\n^xRequired: ^2%s\n\"", version, PARAZIT_title));
		CP( "print \"^3This server requires the ^2" PARAZIT_title " ^3client.\n\"" );
		CP( "print \"^3This might be fixed by closing and restarting your game.\n\"" );
		CP( "print \"^3If a restart fails, please notify a server admin for possible server misconfiguration.^7\n\n\"" );
	}

	// They pass the server checks
	ent->clientCheckAlarm = 0;
}

void G_UpdateUptime() {
    static int lastUpdate = 0;

    char buffer[32];
    time_t now;
    time_t delta;

    now = time(0);

    if ((now - lastUpdate) < 60)
        return;

    lastUpdate = now;

    if (sv_uptimeStamp.integer < 0) {
        trap_Cvar_Set("sv_uptimeStamp", va("%ld", now));
        delta = 0;
    }
    else {
        delta = now - sv_uptimeStamp.integer;
    }

    if (delta < 0)
        delta = 0;

    Com_sprintf(buffer, sizeof(buffer), "%02dd%02dh%02dm",
        (int)( delta         / 86400 ),
        (int)( delta % 86400 /  3600 ),
        (int)( delta %  3600 /    60 ));

    trap_Cvar_Set("sv_uptime", buffer);
}

bool G_MutePlayer(gentity_t* ent, string muter, string reason, int duration)
{
    int clientNum = ent - g_entities;
    
    // Check if already muted using session helper
    if (::parazit::isClientMuted(clientNum)) {
        return false;
    }

    // Set mute on both session and User
    ::parazit::setClientMuted(clientNum, true);
    
    // Set additional mute info using global helper
    time_t muteTime = time(NULL);
    if (duration < 0) duration = str::toSeconds(g_muteTime.string);
    const time_t muteExpiry = duration > 0 ? muteTime + duration : 0;
    ::parazit::setClientMuteData(clientNum, muteTime, reason, SanitizeString(muter, false), muter, muteExpiry);

    // Sync to SQLite database
    if (parazit::g_database && parazit::g_database->isOpened() &&
        parazit::g_sessions[clientNum] && parazit::g_sessions[clientNum]->isAuthenticated()) {
        int userId = parazit::g_sessions[clientNum]->getUserId();
        if (userId > 0) {
            if (!parazit::g_database->setMuteData(userId, true, muteTime, muteExpiry, reason,
                                                 SanitizeString(muter, false))) {
                G_Printf("^1G_MutePlayer: Failed to update muted status in SQLite for user %d\n", userId);
            }
        }
    }

    ClientUserinfoChanged(ent->s.number);

    return true;
}

bool G_UnmutePlayer(gentity_t* ent)
{
    int clientNum = ent - g_entities;
    
    // Check if not muted using session helper
    if (!::parazit::isClientMuted(clientNum)) {
        return false;
    }

    // Set unmute on both session and User
    ::parazit::setClientMuted(clientNum, false);
    
    // Clear additional mute info using global helper
    ::parazit::clearClientMuteData(clientNum);

    // Sync to SQLite database
    if (parazit::g_database && parazit::g_database->isOpened() &&
        parazit::g_sessions[clientNum] && parazit::g_sessions[clientNum]->isAuthenticated()) {
        int userId = parazit::g_sessions[clientNum]->getUserId();
        if (userId > 0) {
            if (!parazit::g_database->setMuteData(userId, false, 0, 0, "", "")) {
                G_Printf("^1G_UnmutePlayer: Failed to update muted status in SQLite for user %d\n", userId);
            }
        }
    }

    ClientUserinfoChanged(ent->s.number);

    return true;
}

bool G_NospamPlayer(gentity_t* ent, time_t expiry)
{
    int clientNum = ent - g_entities;
    
    if (::parazit::isClientNospammed(clientNum)) {
        return false;
    }

    if (!::parazit::saveClientNospam(clientNum, expiry ? expiry : (time_t)-1)) return false;
    ::parazit::setClientNospammed(clientNum, true);
    ::parazit::setClientNospamExpiry(clientNum, expiry);
    ::parazit::setClientNospamLastChat(clientNum, 0);

    return true;
}

bool G_UnnospamPlayer(gentity_t* ent)
{
    int clientNum = ent - g_entities;
    
    if (!::parazit::isClientNospammed(clientNum)) {
        return false;
    }

    // An expired database row also restores as inactive. A cleanup write error
    // must not keep retrying/notifying every user command after expiration.
    const time_t expiry = ::parazit::getClientNospamExpiry(clientNum);
    if (!::parazit::saveClientNospam(clientNum, 0) && !(expiry > 0 && expiry <= time(NULL))) return false;
    ::parazit::setClientNospammed(clientNum, false);
    ::parazit::setClientNospamExpiry(clientNum, 0);
    ::parazit::setClientNospamLastChat(clientNum, 0);

    return true;
}

void G_BanPlayer(gentity_t* ent, string banner, string reason, int duration)
{
    int clientNum = ent - g_entities;
    time_t expires = duration ? time(NULL) + duration : 0; // 0 is a permanent ban
    
    // Get user info using session helpers
    string guid = ::parazit::getClientGuid(clientNum);
    string name = ::parazit::getClientName(clientNum);
    string hwid = "";  // Get HWID from authenticated session if available
    string ip = ::parazit::getClientIp(clientNum);
    
    // Check if this is a fake GUID using global helper
    bool isFakeGuid = ::parazit::isClientFakeGuid(clientNum);
    
    // If this is a fake GUID, we need to generate a permanent fake GUID
    if (isFakeGuid) {
        // Construct GUID - exactly 40 characters to match parazitguid format
        // BANLOC(6) + timestamp(10) + random hex(24) = 40 chars
        stringstream guidstream;
        guidstream << "BANLOC"
            << setw(10) << setfill('0') << dec << time(NULL)
            << hex << setfill('0')
            << setw(6) << ((rand() & 0xFFFFFF))   // 6 hex digits (000000-FFFFFF)
            << setw(6) << ((rand() & 0xFFFFFF))   // 6 hex digits
            << setw(6) << ((rand() & 0xFFFFFF))   // 6 hex digits
            << setw(6) << ((rand() & 0xFFFFFF));  // 6 hex digits
        guid = guidstream.str();

        // Ensure exactly 40 characters (should be guaranteed by above)
        if (guid.length() != 40) {
            if (guid.length() > 40) {
                guid.resize(40);
            } else {
                guid.append(40 - guid.length(), '0');
            }
        }
    }

    // Get HWID from parazit session if available
    if (parazit::g_sessions[clientNum] && parazit::g_sessions[clientNum]->isAuthenticated()) {
        hwid = parazit::g_sessions[clientNum]->getHwid();
    }
    
    // Add ban to SQLite database
    if (parazit::g_database && parazit::g_database->isOpened()) {
        parazit::g_database->banUser(guid, hwid, ip, name, banner, reason, expires);
    }
}

///////////////////////////////////////////////////////////////////////////////

namespace cache {
    string kickDuration;
    string kickMessage;
    int    kickTime;
} // namespace cache

///////////////////////////////////////////////////////////////////////////////
// AntiRush System
///////////////////////////////////////////////////////////////////////////////

// Per-map list of protected objective names loaded from antirush_objectives.cfg.
// Only objectives explicitly listed are protected. If empty, antirush is inactive for this map.
static vector<string> antirushProtectedObjectives;

/*
===================
G_AntiRushLoadConfig

Reads antirush_objectives.cfg and populates antirushProtectedObjectives
with the objective names configured for the current map.
Only maps listed in the config file will have antirush protection.
Multiple objectives per map are supported (one entry per line).

File format (one entry per line):
  mapname;objectivename

Lines starting with // or # are comments. Empty lines are ignored.
Example:
  oasis;Old City Wall
  oasis;Water Pump
  goldrush;Gold Crates
===================
*/
static void G_AntiRushLoadConfig( void ) {
    fileHandle_t f;
    int len;

    antirushProtectedObjectives.clear();

    len = trap_FS_FOpenFile( "antirush_objectives.cfg", &f, FS_READ );
    if ( len < 0 ) {
        // No config file - no objectives protected
        return;
    }

    if ( len == 0 ) {
        trap_FS_FCloseFile( f );
        return;
    }

    char *buf = (char *)malloc( len + 1 );
    if ( !buf ) {
        trap_FS_FCloseFile( f );
        return;
    }

    trap_FS_Read( buf, len, f );
    trap_FS_FCloseFile( f );
    buf[len] = '\0';

    // Parse line by line
    char *p = buf;
    while ( *p ) {
        // Find end of line
        char *lineStart = p;
        while ( *p && *p != '\n' && *p != '\r' )
            p++;

        // Null-terminate this line
        char saved = *p;
        if ( *p )
            *p++ = '\0';
        // Skip \r\n pairs
        while ( *p == '\n' || *p == '\r' )
            p++;

        // Skip leading whitespace
        char *line = lineStart;
        while ( *line == ' ' || *line == '\t' )
            line++;

        // Skip empty lines and comments
        if ( !*line || line[0] == '#' || ( line[0] == '/' && line[1] == '/' ) )
            continue;

        // Find the semicolon separator
        char *sep = strchr( line, ';' );
        if ( !sep )
            continue;

        *sep = '\0';
        char *mapname = line;
        char *objname = sep + 1;

        // Trim trailing whitespace from mapname
        char *end = mapname + strlen( mapname ) - 1;
        while ( end > mapname && ( *end == ' ' || *end == '\t' ) )
            *end-- = '\0';

        // Trim leading whitespace from objname
        while ( *objname == ' ' || *objname == '\t' )
            objname++;

        // Trim trailing whitespace from objname
        if ( *objname ) {
            end = objname + strlen( objname ) - 1;
            while ( end > objname && ( *end == ' ' || *end == '\t' ) )
                *end-- = '\0';
        }

        // Match against current map
        if ( Q_stricmp( mapname, level.rawmapname ) == 0 && *objname ) {
            antirushProtectedObjectives.push_back( string( objname ) );
        }
    }

    free( buf );

    if ( !antirushProtectedObjectives.empty() ) {
        G_Printf( "AntiRush: loaded %d protected objective(s) for map '%s'\n",
                   (int)antirushProtectedObjectives.size(), level.rawmapname );
    }
}

/*
===================
G_AntiRushInit

Called when a game round starts. Sets up the antirush timer if enabled.
Must be called after level.rawmapname is set.
===================
*/
void G_AntiRushInit( void ) {
    level.antirushEndTime = 0;
    antirushProtectedObjectives.clear();

    if ( g_antirush.integer != 1 )
        return;

    if ( g_antirushTime.integer <= 0 )
        return;

    G_AntiRushLoadConfig();

    // Only activate if objectives are configured for this map
    if ( antirushProtectedObjectives.empty() ) {
        G_Printf( "AntiRush: no objectives configured for map '%s', antirush disabled\n", level.rawmapname );
        return;
    }

    level.antirushEndTime = level.startTime + ( g_antirushTime.integer * 1000 );
}

/*
===================
G_AntiRushIsProtectedObjective

Returns qtrue if the given objective name is protected by antirush.
Only objectives explicitly listed in antirush_objectives.cfg are protected.
If no objectives are configured for the current map, nothing is protected.
===================
*/
qboolean G_AntiRushIsProtectedObjective( const char *objectiveName ) {
    // No config entries for this map - nothing is protected
    if ( antirushProtectedObjectives.empty() )
        return qfalse;

    if ( !objectiveName || !*objectiveName )
        return qfalse;

    for ( size_t i = 0; i < antirushProtectedObjectives.size(); i++ ) {
        if ( Q_stricmp( antirushProtectedObjectives[i].c_str(), objectiveName ) == 0 )
            return qtrue;
    }

    return qfalse;
}

/*
===================
G_AntiRushActive

Returns qtrue if the antirush timer is still active.
===================
*/
qboolean G_AntiRushActive( void ) {
    if ( g_antirush.integer != 1 )
        return qfalse;

    if ( !level.antirushEndTime )
        return qfalse;

    if ( level.time >= level.antirushEndTime )
        return qfalse;

    return qtrue;
}

/*
===================
G_AntiRushCheck

Called each frame from G_RunFrame. When the antirush period ends,
announces to all clients and unfreezes antirush-frozen players.
===================
*/
void G_AntiRushCheck( void ) {
    if ( g_antirush.integer != 1 )
        return;

    if ( !level.antirushEndTime )
        return;

    // Timer hasn't expired yet
    if ( level.time < level.antirushEndTime )
        return;

    // Timer just expired - announce
    trap_SendServerCommand( -1, "cp \"^3AntiRush: ^8Objective can now be taken!\n\"" );
    trap_SendServerCommand( -1, "chat \"^3AntiRush: ^7Objective can now be taken!\"" );

    // Disable timer so this only runs once
    level.antirushEndTime = 0;
}

/*
===================
G_AntiRushNotify

Sends antirush status message to a connecting client.
===================
*/
void G_AntiRushNotify( int clientNum ) {
    if ( g_antirush.integer != 1 )
        return;

    if ( !G_AntiRushActive() )
        return;

    int remaining = ( level.antirushEndTime - level.time ) / 1000;
    trap_SendServerCommand( clientNum, va( "cp \"^8AntiRush ^7enabled! (%d seconds remaining)\n\"", remaining ) );
}

/*
===================
G_AntiRushPenalty

Splats a player and removes their dynamite for rushing the objective.
===================
*/
void G_AntiRushPenalty( gentity_t *ent ) {
    int clientNum = (int)(ent - g_entities);

    // Remove all dynamite entities owned by this player
    for ( int i = MAX_CLIENTS; i < level.num_entities; i++ ) {
        gentity_t *check = &g_entities[i];
        if ( !check->inuse )
            continue;
        if ( !check->classname || Q_stricmp( check->classname, "dynamite" ) != 0 )
            continue;
        if ( check->r.ownerNum == clientNum ) {
            G_FreeEntity( check );
        }
    }

    // Splat the player (instant kill)
    G_Damage( ent, NULL, NULL, NULL, NULL, 10000, DAMAGE_JAY_NO_PROTECTION, MOD_UNKNOWN );

    trap_SendServerCommand( clientNum, "cp \"^1You tried to Rush the Objective!\n\"" );
    trap_SendServerCommand( clientNum, "chat \"^1AntiRush: ^7You tried to Rush the Objective!\"" );
}

// Funny Bot AI: fixed-size, map-local state, no extra packets to bot clients.
namespace {
namespace funny = parazit::funnybot;
funny::Round<MAX_CLIENTS> funnyRound;
parazit::aihuman::State aiHuman;
funny::Stamp aiHumanGlobalStamp;
std::uint32_t aiHumanChallengeStamp = 0;
struct FunnySoundEntry { std::string name, path; int index = 0; };
struct FunnySoundAsset { std::string path; int index = 0; };
constexpr unsigned int kFunnyMaxSounds = 256;
constexpr unsigned int kFunnyMaxSoundAssets = 224;
std::array<FunnySoundEntry, kFunnyMaxSounds> funnySounds;
unsigned int funnySoundCount = 0;
std::array<FunnySoundAsset, kFunnyMaxSoundAssets> funnySoundAssets;
unsigned int funnySoundAssetCount = 0;
int funnyDada = -1;
bool funnySoundsLoaded = false;
struct FunnyCounters {
    std::uint32_t eventsDeaths = 0;
    std::uint32_t eventsKills = 0;
    std::uint32_t revenge = 0;
    std::uint32_t streaks = 0;
    std::uint32_t headshots = 0;
    std::uint32_t knife = 0;
    std::uint32_t serialVictims = 0;
    std::uint32_t epicFails = 0;
    std::uint32_t revives = 0;
    std::uint32_t grenadePanics = 0;
    std::uint32_t chats = 0;
    std::uint32_t sounds = 0;
    std::uint32_t commands = 0;
    std::uint32_t commandChats = 0;
    std::uint32_t voiceSounds = 0;
    std::uint32_t gestureQueues = 0;
    std::uint32_t gestureSteps = 0;
    std::uint32_t gestureCompleted = 0;
    std::uint32_t hopQueues = 0;
    std::uint32_t hopExecuted = 0;
    std::uint32_t playDeads = 0;
    std::uint32_t recaps = 0;
    std::uint32_t skipDisabled = 0;
    std::uint32_t skipChance = 0;
    std::uint32_t skipInterval = 0;
    std::uint32_t skipCooldown = 0;
    std::uint32_t skipBusy = 0;
    std::uint32_t skipUnsafe = 0;
    std::uint32_t skipNoHuman = 0;
    std::uint32_t skipNoTarget = 0;
    std::uint32_t skipMissingSound = 0;
    std::uint32_t skipStale = 0;
    std::uint32_t skipSyncPending = 0;
    std::uint32_t skipIntermission = 0;
    std::uint32_t skipLanguage = 0;
    std::uint32_t skipGlobalAction = 0;
    std::uint32_t skipMinuteQuota = 0;
    std::uint32_t skipPlayDead = 0;
    std::uint32_t messages = 0;
    std::uint32_t conversations = 0;
    std::uint32_t conversationLines = 0;
    std::uint32_t soundEvents = 0;
    std::uint32_t eventSounds = 0;
    std::uint32_t playDeadExits = 0;
    std::uint32_t namesAssigned = 0;
    std::uint32_t firstBloods = 0;
    std::uint32_t roundEvents = 0;
    std::uint32_t memoryUpdates = 0;
    std::uint32_t rivalries = 0;
    std::uint32_t rivalKills = 0;
    std::uint32_t emotionShifts = 0;
} funnyCounters;

funny::FunnyMessageSelector funnySelector;
void FunnyPersistState() {
    const std::string state = funnySelector.SerializeState();
    if (state.size() < static_cast<std::size_t>(MAX_CVAR_VALUE_STRING))
        trap_Cvar_Set("g_parazitFunnyBotState", state.c_str());
}
std::array<funny::Stamp, MAX_CLIENTS> funnyCommandStamps;
std::array<funny::Stamp, MAX_CLIENTS> funnySoundStamps;
std::array<funny::Stamp, MAX_CLIENTS> funnyPlayDeadStamps;
funny::Stamp funnyGlobalActionStamp;
funny::Stamp funnyGlobalCommandStamp;
funny::Stamp funnyGlobalSoundStamp;
std::array<std::uint32_t, 128> funnyMinuteTimes{};
unsigned int funnyMinuteCount = 0;
unsigned int funnyMinuteNext = 0;
unsigned int funnyVoiceStep = 0;
std::array<std::uint32_t, static_cast<std::size_t>(funny::FunnyEvent::Count)> funnyEventCounts{};
std::array<std::uint32_t, 4> funnyLanguageCounts{};
std::array<std::uint32_t, 3> funnyProfanityCounts{};
namespace {
struct CompetitiveRuntime {
    parazit::comp::PlayOfGameState play;
    std::array<parazit::progression::AntiFarmState, MAX_CLIENTS> farm{};
    std::array<std::array<parazit::progression::ClassAntiFarm, 5>, MAX_CLIENTS> classFarm{};
    std::array<parazit::progression::MasteryUpdate, MAX_CLIENTS> weaponDelta{};
    std::array<std::array<parazit::progression::ClassMasteryStats, 5>, MAX_CLIENTS> classDelta{};
    std::array<int, MAX_CLIENTS> lastWeaponMod{};
    std::array<int, MAX_CLIENTS> lastHitLocation{};
    std::array<int, MAX_CLIENTS> lastAttackerHealth{};
    std::array<int, MAX_CLIENTS> lastDistanceM{};
    std::array<int, MAX_CLIENTS> joinTimeMs{};
    std::array<std::uint32_t, MAX_CLIENTS> lastMasteryCredit{};
    std::array<std::string, MAX_CLIENTS> lastWeaponName{};
    std::array<int, MAX_CLIENTS> lastMedicRequest{};
    std::array<int, MAX_CLIENTS> matchAssists{};
    std::array<bool, MAX_CLIENTS> medicIndSent{};
    std::array<int, MAX_CLIENTS> lastCinematicTarget{};
    std::array<int, MAX_CLIENTS> cinematicManualUntil{};
    std::array<std::uint32_t, MAX_CLIENTS> lastCinematicChangeMs{};
    parazit::comp::PerfMonitor perf;
    parazit::comp::NetworkPolicy net;
    int reliableInWindow = 0;
    std::uint32_t reliableWindowMs = 0;
    int effectUsed = 0;
    std::uint32_t effectWindowMs = 0;
    std::uint32_t nextPerfMs = 0;
    std::uint32_t nextBattlefieldMs = 0;
    std::uint32_t nextCinematicMs = 0;
    std::uint32_t nextMedicIndMs = 0;
    std::uint32_t nextWeaponHudMs = 0;
    std::uint32_t nextWebStatsMs = 0;
    std::uint32_t cinematicSeed = 1;
    int lastObjectiveSlot = -1;
    std::uint32_t lastObjectiveMs = 0;
    std::uint32_t lastBattlefieldSig = 0xffffffffu;
    std::uint32_t lastBattlefieldSentMs = 0;
    bool battlefieldDisabledSent = false;
    struct WebMatchSummary { std::string map; int winner = 0; int allies = 0; int axis = 0; int players = 0; int64_t endedAt = 0; };
    std::array<WebMatchSummary, 10> webHistory{};
    int webHistoryCount = 0;
    int webHistoryNext = 0;
};
CompetitiveRuntime compRt;
const char* CompetitiveWeaponName(int mod) {
    switch (mod) {
        case MOD_LUGER: case MOD_SILENCER: return "Luger";
        case MOD_COLT: case MOD_SILENCED_COLT: return "Colt";
        case MOD_AKIMBO_LUGER: case MOD_AKIMBO_SILENCEDLUGER: return "Akimbo Luger";
        case MOD_AKIMBO_COLT: case MOD_AKIMBO_SILENCEDCOLT: return "Akimbo Colt";
        case MOD_MP40: return "MP40";
        case MOD_THOMPSON: return "Thompson";
        case MOD_STEN: return "Sten";
        case MOD_KAR98: return "Kar98";
        case MOD_CARBINE: return "Carbine";
        case MOD_K43: case MOD_K43_SCOPE: return "K43";
        case MOD_GARAND: case MOD_GARAND_SCOPE: return "Garand";
        case MOD_FG42: case MOD_FG42SCOPE: return "FG42";
        case MOD_MOBILE_MG42: return "MG42";
        case MOD_PANZERFAUST: return "Panzerfaust";
        case MOD_GRENADE: case MOD_GRENADE_LAUNCHER: return "Grenade";
        case MOD_DYNAMITE: return "Dynamite";
        case MOD_MORTAR: return "Mortar";
        case MOD_ARTY: return "Artillery";
        default: return "Battlefield";
    }
}
std::string CompSafe(const std::string& input, size_t maxLen = 200) {
    std::string out;
    for (char c : input) {
        if (out.size() >= maxLen) break;
        if (c == '"' || c == '\\' || c == ';' || c == '\n' || c == '\r' || static_cast<unsigned char>(c) < 32) out += ' ';
        else out += c;
    }
    return out;
}
bool CompReliableAllowed() {
    if (!g_parazitNetworkOptimization.integer) return true;
    return parazit::comp::AllowReliableCommand(compRt.net, compRt.reliableInWindow,
        static_cast<std::uint32_t>(trap_Milliseconds()), compRt.reliableWindowMs);
}
void CompPrint(int slot, const std::string& text) {
    if (!CompReliableAllowed()) return;
    // ET Legacy sanitizes percent signs in server-to-client command text to
    // dots before client display; spell out "pct" for readable percentages.
    std::string escaped = CompSafe(text, 230);
    for (size_t pos = 0; (pos = escaped.find('%', pos)) != std::string::npos; ) {
        escaped.replace(pos, 1, " pct");
        pos += 4;
    }
    trap_SendServerCommand(slot, va("print \"^3[PARAZIT] ^7%s\n\"", escaped.c_str()));
}
void CompBroadcast(const std::string& text) {
    if (!CompReliableAllowed()) return;
    const std::string safe = CompSafe(text, 220);
    trap_SendServerCommand(-1, va("chat \"^3[PARAZIT] ^7%s\"", safe.c_str()));
}
int CompClassId(int slot) {
    if (slot < 0 || slot >= level.maxclients || !level.clients[slot].sess.sessionTeam) return 0;
    return (std::clamp)(static_cast<int>(g_entities[slot].client ? g_entities[slot].client->sess.playerType : 0), 0, 4);
}
void CompTimelinePush(parazit::comp::TimelineType type, int slot, int victim, int value, int value2, const std::string& detail) {
    if (!g_parazitMatchTimeline.integer) return;
    parazit::comp::TimelineEvent ev;
    ev.timeMs = static_cast<std::uint32_t>(level.time > 0 ? level.time : 0);
    ev.type = type; ev.slot = slot; ev.victim = victim; ev.value = value; ev.value2 = value2;
    if (slot >= 0 && slot < MAX_CLIENTS && g_entities[slot].client) {
        ev.actor = g_entities[slot].client->pers.netname;
        ev.team = g_entities[slot].client->sess.sessionTeam;
    }
    ev.detail = detail.substr(0, 80);
    compRt.play.timeline.Push(ev);
}
parazit::progression::MasteryThresholds CompThresholds() {
    parazit::progression::MasteryThresholds out;
    char raw[128] = {};
    trap_Cvar_VariableStringBuffer("g_parazitMasteryThresholds", raw, sizeof(raw));
    std::array<int64_t, 6> parsed{{250, 1000, 3000, 8000, 18000, 40000}};
    const char* cursor = raw;
    for (int i = 0; i < 6 && cursor && *cursor; ++i) {
        char* end = nullptr;
        const long long value = strtoll(cursor, &end, 10);
        if (end == cursor) break;
        parsed[static_cast<std::size_t>(i)] = value;
        cursor = end;
        while (*cursor == ',' || *cursor == ' ') ++cursor;
    }
    return parazit::progression::ClampThresholds(parsed);
}
std::string CompToken(const std::string& input, size_t maxLen = 40) {
    std::string out;
    for (char c : input) {
        if (out.size() >= maxLen) break;
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '"' || c == ';' || c == '\\') out += '_';
        else if (static_cast<unsigned char>(c) >= 32 && static_cast<unsigned char>(c) < 127) out += c;
    }
    return out.empty() ? "na" : out;
}
}
bool CompAllowEffectInternal(bool highPriority) {
    if (!g_parazitNetworkOptimization.integer) return true;
    compRt.net.effectBudgetPerSecond = g_parazitNetworkEffectBudget.integer;
    return parazit::comp::AllowNonEssentialEffect(compRt.net, compRt.effectUsed, compRt.net.effectBudgetPerSecond,
        static_cast<std::uint32_t>(trap_Milliseconds()), compRt.effectWindowMs, highPriority,
        level.numConnectedClients > 16);
}
parazit::ai::FunnyEventState funnyAiEventState;
parazit::ai::CommentatorState aiCommentatorState;
funny::Stamp funnyAuxGlobalStamp;

struct FunnyConversationState {
    bool active = false;
    int speaker[2] = {-1, -1};
    int lineCount = 0;
    int nextLine = 0;
    std::uint32_t nextTime = 0;
    std::array<int, 3> messages{{-1, -1, -1}};
    funny::Language language = funny::Language::English;
    funny::Profanity profanity = funny::Profanity::Clean;
    funny::ConversationContext context = funny::ConversationContext::General;
} funnyConversation;

struct FunnyPendingEvent {
    bool active = false;
    std::uint32_t due = 0;
    std::uint32_t expires = 0;
    int bot = -1;
    int recipient = -1;
    funny::FunnyEvent event = funny::FunnyEvent::NormalKill;
};
std::array<FunnyPendingEvent, 8> funnyPendingEvents{};

bool funnyFirstBloodDone = false;
bool funnyMapStartSent = false;
bool funnyMapEnded = false;
std::uint32_t funnyMapEndNextTry = 0;

std::array<std::string, MAX_CLIENTS> funnyAssignedNames;
std::array<std::string, MAX_CLIENTS> funnyOriginalNames;
std::array<bool, MAX_CLIENTS> funnyHasAssignedName{};

bool FunnyClient(const gentity_t* ent);
bool FunnyPlaying(const gentity_t* ent);
bool FunnyIsBot(const gentity_t* ent);
funny::Personality FunnyPersonality(const gentity_t* bot);

int FunnyDebug() {
    return funny::DebugLevel(g_parazitFunnyBotDebug.integer);
}
void FunnyLog(int level, const char* fmt, ...) {
    if (FunnyDebug() < level) return;
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    Q_vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    G_Printf("[PARAZIT-FUNNY] %s\n", buf);
}

std::string FunnyStripColors(const std::string& value) {
    std::string out;
    out.reserve(value.size());
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '^' && i + 1 < value.size()) { ++i; continue; }
        out.push_back(value[i]);
    }
    return out;
}
bool FunnyChatColorsEnabled() {
    return g_parazitFunnyBotChatColors.integer != 0;
}
const char* FunnyPersonalityPrefix() {
    return "^3[BOT]^7 ";
}
std::string FunnyPersonalityNameOf(const gentity_t* bot) {
    return bot && bot->client ? std::string(bot->client->pers.netname) : std::string();
}
bool FunnyPersonalitySystemEnabled() {
    return g_parazitFunnyBotPersonality.integer != 0 &&
        (funny::Modes(g_parazitFunnyBots.integer) & funny::Personalities) != 0;
}
bool FunnyMemorySystemEnabled() {
    return g_parazitFunnyBotMemory.integer != 0 &&
        (funny::Modes(g_parazitFunnyBots.integer) & funny::LiveChat) != 0;
}
bool FunnyEmotionSystemEnabled() {
    return g_parazitFunnyBotEmotions.integer != 0 && FunnyMemorySystemEnabled();
}
int FunnyApplyPersonalityChance(int slot, int chance) {
    int c = funny::Chance(chance);
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return c;
    const auto* bot = &g_entities[slot];
    if (!FunnyIsBot(bot)) return c;
    if (FunnyPersonalitySystemEnabled()) c = funny::PersonalityChance(FunnyPersonality(bot), c);
    if (FunnyEmotionSystemEnabled())
        c = funny::Chance((c * funny::EmotionChancePercent(funnyRound.EmotionOf(slot)) + 50) / 100);
    if (aiHuman.initialized) c = funny::Chance(c + parazit::aihuman::ChanceModifier(aiHuman, slot));
    return c;
}
void FunnyLogMemory(int botSlot, const char* event, int other) {
    if (!FunnyMemorySystemEnabled() || FunnyDebug() < 2) return;
    if (botSlot < 0 || botSlot >= MAX_CLIENTS || botSlot >= level.maxclients) return;
    const auto& s = funnyRound.slots[botSlot];
    const auto* rival = other >= 0 ? funnyRound.FindRival(botSlot, other) : nullptr;
    FunnyLog(2, "MEMORY BOT=%d EVENT=%s OTHER=%d EMOTION=%s EMOTION_SHIFTS=%u NEMESIS=%d RIVAL=%d HOSTILITY=%d ENCOUNTERS=%d MEMORY_EVENTS=%u RIVAL_ACTIVE=%d",
        botSlot, event, other, funny::EmotionName(s.emotion), s.emotionShifts,
        funnyRound.Nemesis(botSlot), other, rival ? rival->hostility : 0,
        rival ? rival->encounters : 0, s.memoryEvents,
        (other >= 0 && funnyRound.IsRival(botSlot, other)) ? 1 : 0);
}
void FunnyNoteEmotionShift(int slot, funny::Emotion before, const char* reason) {
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return;
    if (!FunnyIsBot(&g_entities[slot])) return;
    const auto after = funnyRound.EmotionOf(slot);
    if (after == before) return;
    if (FunnyEmotionSystemEnabled()) {
        ++funnyCounters.emotionShifts;
        FunnyLog(2, "EMOTION BOT=%d FROM=%s TO=%s REASON=%s", slot,
            funny::EmotionName(before), funny::EmotionName(after), reason);
    }
    FunnyLogMemory(slot, reason, -1);
}
void FunnySetBotEmotion(int slot, funny::Emotion emotion, const char* reason) {
    if (!FunnyMemorySystemEnabled()) return;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return;
    const auto before = funnyRound.EmotionOf(slot);
    funnyRound.SetEmotion(slot, emotion, static_cast<std::uint32_t>(level.time));
    FunnyNoteEmotionShift(slot, before, reason);
    FunnyLogMemory(slot, reason, -1);
}
bool FunnyRoll(int chance) {
    const int c = funny::Chance(chance);
    if (c <= 0) return false;
    if (c >= 100) return true;
    return static_cast<int>(funnySelector.Next() % 100u) < c;
}
parazit::ai::Language FunnyAILanguage(unsigned variant) {
    // Correct CVAR mapping: 0 disabled, 1 English, 2 Romanian, 3 Hungarian,
    // 4 Polish, 5 mixed selection cycling deterministically.
    switch (funny::ClampLanguage(g_parazitFunnyBotLanguage.integer)) {
        case 1: return parazit::ai::Language::English;
        case 2: return parazit::ai::Language::Romanian;
        case 3: return parazit::ai::Language::Hungarian;
        case 4: return parazit::ai::Language::Polish;
        case 5: return static_cast<parazit::ai::Language>(variant % 4u);
        default: return parazit::ai::Language::English;
    }
}
parazit::ai::ProfanityTier FunnyAITierFor(int scopeBit) {
    return parazit::ai::PickScopedProfanity(g_parazitAIProfanityMode.integer,
        g_parazitAIProfanityChance.integer, g_parazitAIProfanityScope.integer, scopeBit,
        funnySelector.Next(), funnySelector.Next());
}
parazit::ai::Persona FunnyAIPersonaForSlot(int slot, unsigned variant) {
    return parazit::ai::PersonaForBot(slot, static_cast<std::uint32_t>(variant),
        g_parazitAIPersonalityRandomizer.integer != 0);
}
int FunnyAIStyleForSlot(int slot, unsigned variant) {
    if (!g_parazitAIPersonalities.integer) return 0;
    int style = static_cast<int>(parazit::ai::StyleForPersona(FunnyAIPersonaForSlot(slot, variant)));
    const std::uint32_t roll = funnySelector.Next() % 100u;
    if (g_parazitAIRageMode.integer > 0 && static_cast<int>(roll) < parazit::ai::ClampStyle(g_parazitAIRageMode.integer))
        style = static_cast<int>(parazit::ai::Style::Aggressive);
    else if (g_parazitAISarcasm.integer > 0 && static_cast<int>(funnySelector.Next() % 100u) < g_parazitAISarcasm.integer)
        style = static_cast<int>(parazit::ai::Style::Sarcastic);
    else if (g_parazitAIFriendlyMode.integer > 0 && static_cast<int>(funnySelector.Next() % 100u) < g_parazitAIFriendlyMode.integer)
        style = static_cast<int>(parazit::ai::Style::Friendly);
    return style;
}
std::string FunnyAIDecorate(int slot, parazit::ai::Language lang, const std::string& text, int scopeBit, bool applyStyle) {
    std::string out = text;
    const int style = applyStyle ? FunnyAIStyleForSlot(slot, static_cast<unsigned>(level.time / 1000)) : 0;
    if (style != 0) out = parazit::ai::ApplyStyle(out, style, lang);
    const auto tier = FunnyAITierFor(scopeBit);
    if (tier != parazit::ai::ProfanityTier::Clean)
        out = parazit::ai::ApplyProfanity(out, lang, tier, funnySelector.Next());
    return out;
}
parazit::ai::FunnyEventConfig FunnyAIEventConfig() {
    parazit::ai::FunnyEventConfig cfg;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::RevengeTalk)] = g_parazitAIEventRevenge.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::CamperHunter)] = g_parazitAIEventCamperHunter.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::NoobDetector)] = g_parazitAIEventNoobDetector.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::LuckyKill)] = g_parazitAIEventLuckyKill.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::Betrayal)] = g_parazitAIEventBetrayal.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::RageQuit)] = g_parazitAIEventRageQuit.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::Celebration)] = g_parazitAIEventCelebration.integer != 0;
    cfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::SoundReaction)] = g_parazitAIEventSoundReaction.integer != 0;
    cfg.chance = g_parazitAIEventChance.integer;
    cfg.cooldownMs = g_parazitAIEventCooldown.integer;
    return cfg;
}
parazit::ai::CommentatorConfig FunnyAICommentatorConfig() {
    parazit::ai::CommentatorConfig cfg;
    cfg.live = g_parazitAICommentator.integer != 0 && g_parazitAICommentatorLive.integer != 0;
    cfg.hype = g_parazitAICommentatorHype.integer != 0;
    cfg.fails = g_parazitAICommentatorFails.integer != 0;
    cfg.comeback = g_parazitAICommentatorComeback.integer != 0;
    cfg.potm = g_parazitAICommentatorPotm.integer != 0;
    cfg.summary = g_parazitAICommentatorSummary.integer != 0;
    cfg.cooldownMs = g_parazitAICommentatorCooldown.integer;
    return cfg;
}
int FunnyAIHumanScope(parazit::aihuman::System system) {
    using parazit::aihuman::System;
    switch (system) {
        case System::MatchCommentator: return parazit::ai::ScopeCommentator;
        case System::TacticalCommander: return parazit::ai::ScopeTactical;
        case System::IntermissionShow:
        case System::MatchStory: return parazit::ai::ScopeIntermission;
        case System::NaturalConversation: return parazit::ai::ScopeConversations;
        default: return parazit::ai::ScopeReactions;
    }
}
int FunnyAICommentaryScope(parazit::ai::CommentaryEvent event) {
    using parazit::ai::CommentaryEvent;
    switch (event) {
        case CommentaryEvent::ObjectiveCapture:
        case CommentaryEvent::DynamitePlant:
        case CommentaryEvent::DynamiteDefuse:
        case CommentaryEvent::FailedObjective: return parazit::ai::ScopeTactical;
        case CommentaryEvent::PlayerOfMatch:
        case CommentaryEvent::Summary:
        case CommentaryEvent::MatchResult:
        case CommentaryEvent::Comeback:
        case CommentaryEvent::LastMinuteWin:
        case CommentaryEvent::CloseMatch: return parazit::ai::ScopeIntermission;
        default: return parazit::ai::ScopeReactions;
    }
}
int FunnyGlobalInterval() {
    int value = g_parazitFunnyBotGlobalInterval.integer;
    if (value < 0) value = 0;
    if (value > 60000) value = 60000;
    return value;
}
int FunnyMaxMessagesPerMinute() {
    int value = g_parazitFunnyBotMaxMessagesPerMinute.integer;
    if (value < 0) value = 0;
    if (value > 120) value = 120;
    return value;
}
int FunnyCommandInterval() {
    int value = g_parazitFunnyBotCommandInterval.integer;
    if (value < 1000) value = 1000;
    if (value > 120000) value = 120000;
    return value;
}
int FunnySoundInterval() {
    int value = g_parazitFunnyBotSoundInterval.integer;
    if (value < 1000) value = 1000;
    if (value > 120000) value = 120000;
    return value;
}
int FunnyConversationDelay() {
    int value = g_parazitFunnyBotConversationDelay.integer;
    if (value < 500) value = 500;
    if (value > 30000) value = 30000;
    return value;
}
int FunnyMinuteQuotaRemaining(std::uint32_t now) {
    const int limit = FunnyMaxMessagesPerMinute();
    if (limit <= 0) return 1000000;
    unsigned int recent = 0;
    for (unsigned int i = 0; i < funnyMinuteCount; ++i)
        if (now - funnyMinuteTimes[i] < 60000u) ++recent;
    return recent < static_cast<unsigned int>(limit) ? limit - static_cast<int>(recent) : 0;
}
bool FunnyMinuteQuotaAvailable(std::uint32_t now, unsigned int& limitOut) {
    limitOut = static_cast<unsigned int>(FunnyMaxMessagesPerMinute());
    return FunnyMinuteQuotaRemaining(now) > 0;
}
void FunnyRecordMinute(std::uint32_t now) {
    funnyMinuteTimes[funnyMinuteNext] = now;
    funnyMinuteNext = (funnyMinuteNext + 1) % funnyMinuteTimes.size();
    if (funnyMinuteCount < funnyMinuteTimes.size()) ++funnyMinuteCount;
}
bool FunnyIsRoundEvent(funny::FunnyEvent event) {
    switch (event) {
        case funny::FunnyEvent::MapStart:
        case funny::FunnyEvent::MapEnd:
        case funny::FunnyEvent::Victory:
        case funny::FunnyEvent::Defeat:
        case funny::FunnyEvent::Intermission:
            return true;
        default:
            return false;
    }
}
funny::FunnyEvent FunnyEventForReaction(funny::Reaction reaction) {
    switch (reaction) {
        case funny::Reaction::Win: return funny::FunnyEvent::NormalKill;
        case funny::Reaction::Headshot: return funny::FunnyEvent::HeadshotKill;
        case funny::Reaction::Knife: return funny::FunnyEvent::KnifeKill;
        case funny::Reaction::Streak: return funny::FunnyEvent::KillingSpree;
        case funny::Reaction::SerialVictim: return funny::FunnyEvent::SerialVictim;
        case funny::Reaction::Revenge: return funny::FunnyEvent::RevengeKill;
        case funny::Reaction::EpicFail: return funny::FunnyEvent::EpicFail;
        case funny::Reaction::Medic:
        case funny::Reaction::Thanks: return funny::FunnyEvent::MedicRevive;
        case funny::Reaction::Panic: return funny::FunnyEvent::HandGrenadeKill;
        case funny::Reaction::Rage: return funny::FunnyEvent::RevengeKill;
        case funny::Reaction::Surrender: return funny::FunnyEvent::BotDeath;
        case funny::Reaction::None:
        default: return funny::FunnyEvent::NormalKill;
    }
}
std::string FunnyDisplayedName(int botSlot) {
    if (botSlot < 0 || botSlot >= MAX_CLIENTS || botSlot >= level.maxclients ||
        !g_entities[botSlot].client) return std::string();
    const std::string raw = g_entities[botSlot].client->pers.netname;
    return FunnyChatColorsEnabled() ? raw : FunnyStripColors(raw);
}
const char* FunnyPersonalityTextForLog(int botSlot) {
    if (botSlot < 0 || botSlot >= MAX_CLIENTS || botSlot >= level.maxclients ||
        !g_entities[botSlot].client) return "Unknown";
    return funny::PersonalityName(funny::PersonalityForName(g_entities[botSlot].client->pers.netname));
}
cmd::CustomCommand* FunnyCommand(const std::string& name) {
    auto* entry = cmd::commandForName(name);
    if (!entry || entry->_privilege._type != Privilege::TYPE_CUSTOM) return nullptr;
    return static_cast<cmd::CustomCommand*>(entry);
}
int FunnyEnsureSoundAsset(const std::string& path) {
    if (path.empty()) return 0;
    for (unsigned int i = 0; i < funnySoundAssetCount; ++i) {
        if (funnySoundAssets[i].path == path) return funnySoundAssets[i].index;
    }
    if (funnySoundAssetCount >= funnySoundAssets.size()) return 0;
    fileHandle_t file = 0;
    const int size = trap_FS_FOpenFile(path.c_str(), &file, FS_READ);
    if (file) trap_FS_FCloseFile(file);
    if (size <= 0 || !file || size > 2 * 1024 * 1024) return 0;
    int index = G_FindConfigstringIndex(path.c_str(), CS_SOUNDS, MAX_SOUNDS, qfalse);
    if (!index) {
        // Leave map/weapon sounds room; G_SoundIndex otherwise errors at capacity.
        int freeIndex = 1;
        while (freeIndex < MAX_SOUNDS && level.ncs[NCS_SOUNDS + freeIndex][0]) ++freeIndex;
        if (freeIndex >= MAX_SOUNDS - 32) return 0;
        index = G_SoundIndex(path.c_str());
    }
    if (!index) return 0;
    funnySoundAssets[funnySoundAssetCount++] = {path, index};
    return index;
}
int FunnySoundIndexForPath(const std::string& path) {
    for (unsigned int i = 0; i < funnySoundAssetCount; ++i) {
        if (funnySoundAssets[i].path == path) return funnySoundAssets[i].index;
    }
    return 0;
}
void FunnyRegisterSound(const std::string& name) {
    if (funnySoundCount >= funnySounds.size() || name.size() > 32) return;
    auto* command = FunnyCommand(name);
    if (!command) return;
    std::vector<cmd::FunnyCommandInstruction> instructions;
    if (!command->publicFunnyInstructions(instructions) || instructions.empty()) return;
    // Every sound in the command must be present and registerable before the
    // command becomes selectable; chat-only commands keep a zero sound index.
    std::string firstPath;
    int firstIndex = 0;
    for (const auto& instruction : instructions) {
        if (instruction.kind != cmd::FunnyCommandInstruction::Sound) continue;
        const int index = FunnyEnsureSoundAsset(instruction.value);
        if (!index) return;
        if (firstPath.empty()) {
            firstPath = instruction.value;
            firstIndex = index;
        }
    }
    if (name == "dada") funnyDada = static_cast<int>(funnySoundCount);
    funnySounds[funnySoundCount++] = {name, firstPath, firstIndex};
}
bool FunnyClient(const gentity_t* ent) {
    return ent && ent->inuse && ent->client && ent->client->pers.connected == CON_CONNECTED &&
        ent->s.number >= 0 && ent->s.number < level.maxclients && ent->s.number < MAX_CLIENTS;
}
bool FunnyPlaying(const gentity_t* ent) {
    return FunnyClient(ent) && (ent->client->sess.sessionTeam == TEAM_AXIS ||
        ent->client->sess.sessionTeam == TEAM_ALLIES);
}
bool FunnyIsBot(const gentity_t* ent) {
    return FunnyClient(ent) && (ent->r.svFlags & SVF_BOT);
}
bool FunnyHasHuman() {
    for (int i = 0; i < level.numConnectedClients; ++i) {
        const int slot = level.sortedClients[i];
        if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
        const auto* ent = &g_entities[slot];
        if (FunnyClient(ent) && !FunnyIsBot(ent)) return true;
    }
    return false;
}
bool FunnyCanSpeak(int slot) {
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return false;
    const auto* bot = &g_entities[slot];
    return FunnyPlaying(bot) && FunnyIsBot(bot) && !parazit::isClientMuted(slot);
}
bool FunnyCanHear(const gentity_t* other, int botSlot) {
    return FunnyClient(other) && !FunnyIsBot(other) &&
        !COM_BitCheck(other->client->sess.ignoreClients, botSlot);
}
funny::Personality FunnyPersonality(const gentity_t* bot) {
    return funny::PersonalityForName(bot->client->pers.netname);
}
int FunnyChatChance(int slot) {
    return FunnyApplyPersonalityChance(slot, g_parazitFunnyBotChance.integer);
}
void FunnySendChat(int botSlot, const std::string& message, const std::string& namePrefix = std::string(), gentity_t* recipient = nullptr) {
    if (message.empty() || !FunnyCanSpeak(botSlot)) return;
    auto* bot = &g_entities[botSlot];
    std::string prefix = namePrefix;
    if (!FunnyChatColorsEnabled()) prefix = FunnyStripColors(prefix);
    const std::string name = prefix + FunnyDisplayedName(botSlot) + "^7: ";
    const int color = FunnyChatColorsEnabled() ? COLOR_GREEN : COLOR_WHITE;
    if (recipient) {
        if (FunnyCanHear(recipient, botSlot))
            G_SayTo(bot, recipient, OnSameTeam(bot, recipient) ? SAY_TEAM : SAY_ALL, color, name, message, false);
        return;
    }
    // Reuse the normal safe chat serializer and each recipient's ignore list.
    // Do not feed generated chat back into Omni-Bot or admin command parsing.
    for (int i = 0; i < level.numConnectedClients; ++i) {
        const int slot = level.sortedClients[i];
        if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
        auto* other = &g_entities[slot];
        if (!FunnyCanHear(other, botSlot)) continue;
        G_SayTo(bot, other, SAY_ALL, color, name, message, false);
    }
}
bool FunnyEmitEvent(funny::FunnyEvent event, int botSlot, gentity_t* recipient, const char* context,
                    bool ignoreChance = false, bool forceGlobalBypass = false) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::LiveChat)) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=CHAT_MODE BOT=%d EVENT=%s CONTEXT=%s REASON=live_chat_disabled",
                botSlot, funny::EventCode(event), context);
        return false;
    }
    if ((cvars::gameState.ivalue != GS_PLAYING && !FunnyIsRoundEvent(event)) ||
        level.match_pause != PAUSE_NONE) {
        ++funnyCounters.skipIntermission;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=INTERMISSION BOT=%d EVENT=%s CONTEXT=%s STATE=%d PAUSE=%d",
                botSlot, funny::EventCode(event), context, cvars::gameState.ivalue, level.match_pause);
        return false;
    }
    const int languageMode = funny::ClampLanguage(g_parazitFunnyBotLanguage.integer);
    if (languageMode == 0) {
        ++funnyCounters.skipLanguage;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=LANGUAGE_DISABLED BOT=%d EVENT=%s CONTEXT=%s LANGUAGE=0",
                botSlot, funny::EventCode(event), context);
        return false;
    }
    if (!FunnyCanSpeak(botSlot)) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=BOT_SILENT BOT=%d EVENT=%s CONTEXT=%s MUTED=%d PLAYING=%d",
                botSlot, funny::EventCode(event), context,
                (botSlot >= 0 && botSlot < MAX_CLIENTS && parazit::isClientMuted(botSlot)) ? 1 : 0,
                (botSlot >= 0 && botSlot < MAX_CLIENTS && FunnyPlaying(&g_entities[botSlot])) ? 1 : 0);
        return false;
    }
    if (recipient) {
        if (!FunnyCanHear(recipient, botSlot)) {
            if (FunnyDebug() >= 2)
                FunnyLog(2, "BLOCK=RECIPIENT_IGNORED BOT=%d EVENT=%s CONTEXT=%s TARGET=%d",
                    botSlot, funny::EventCode(event), context, recipient->s.number);
            return false;
        }
    } else if (!FunnyHasHuman()) {
        ++funnyCounters.skipNoHuman;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=NO_HUMAN BOT=%d EVENT=%s CONTEXT=%s", botSlot, funny::EventCode(event), context);
        return false;
    }
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    const int chatInterval = funny::Interval(g_parazitFunnyBotInterval.integer);
    auto& state = funnyRound.slots[botSlot];
    const bool gestureFollowUp = event == funny::FunnyEvent::PlayDead ||
        event == funny::FunnyEvent::DanceMode;
    if (!gestureFollowUp && !state.chat.Ready(now, chatInterval)) {
        ++funnyCounters.skipCooldown;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=BOT_CHAT_COOLDOWN BOT=%d EVENT=%s CONTEXT=%s COOLDOWN=%d ELAPSED=%u",
                botSlot, funny::EventCode(event), context, chatInterval, now - state.chat.time);
        return false;
    }
    const bool highPriority = funny::EventPriority(event) >= 8;
    const int globalInterval = FunnyGlobalInterval();
    const bool bypassGlobal = forceGlobalBypass || highPriority;
    if (!bypassGlobal && globalInterval > 0 && !funnyGlobalActionStamp.Ready(now, globalInterval)) {
        ++funnyCounters.skipGlobalAction;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GLOBAL_ACTION_INTERVAL BOT=%d EVENT=%s CONTEXT=%s INTERVAL=%d ELAPSED=%u",
                botSlot, funny::EventCode(event), context, globalInterval, now - funnyGlobalActionStamp.time);
        return false;
    }
    unsigned int quota = 0;
    if (!FunnyMinuteQuotaAvailable(now, quota)) {
        ++funnyCounters.skipMinuteQuota;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=MAX_MESSAGES_PER_MINUTE BOT=%d EVENT=%s CONTEXT=%s LIMIT=%u",
                botSlot, funny::EventCode(event), context, quota);
        return false;
    }
    const int chance = FunnyApplyPersonalityChance(botSlot, g_parazitFunnyBotChance.integer);
    if (!ignoreChance && !FunnyRoll(chance)) {
        ++funnyCounters.skipChance;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=CHANCE BOT=%d EVENT=%s CONTEXT=%s CHANCE=%d", botSlot,
                funny::EventCode(event), context, chance);
        return false;
    }
    int forcedTier = -1;
    if (g_parazitAIProfanityMode.integer > 0 &&
        parazit::ai::ScopeEnabled(g_parazitAIProfanityScope.integer, parazit::ai::ScopeClassic))
        forcedTier = static_cast<int>(FunnyAITierFor(parazit::ai::ScopeClassic));
    const auto selection = funnySelector.Select(event, g_parazitFunnyBotLanguage.integer,
        g_parazitFunnyBotProfanity.integer, g_parazitFunnyBotProfanityChance.integer,
        g_parazitFunnyBotRotation.integer, g_parazitFunnyBotNoRepeat.integer,
        FunnyPersonality(&g_entities[botSlot]), FunnyPersonalitySystemEnabled(),
        funnyRound.EmotionOf(botSlot), FunnyEmotionSystemEnabled(), forcedTier);
    if (!selection.message) {
        ++funnyCounters.skipLanguage;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=NO_MESSAGE BOT=%d EVENT=%s CONTEXT=%s LANGUAGE=%d",
                botSlot, funny::EventCode(event), context, languageMode);
        return false;
    }
    state.chat.Mark(now);
    funnyGlobalActionStamp.Mark(now);
    FunnyRecordMinute(now);
    FunnySendChat(botSlot, selection.message->text, std::string(), recipient);
    ++funnyCounters.chats;
    ++funnyCounters.messages;
    ++funnyEventCounts[static_cast<std::size_t>(event)];
    ++funnyLanguageCounts[static_cast<std::size_t>(selection.message->language) - 1];
    ++funnyProfanityCounts[static_cast<std::size_t>(selection.message->profanity)];
    FunnyPersistState();
    FunnyLog(1, "BOT=\"%s\" PERSONALITY=%s EMOTION=%s NEMESIS=%d EVENT=%s LANG=%s MESSAGE_ID=%s PROFANITY=%s ROTATION=%s DUPLICATE=%s CHANCE=%d COOLDOWN=%d PLAYDEAD=%d CONVERSATION=%d COMMAND=- SOUND=- CONTEXT=%s MESSAGE=\"%s\"",
        FunnyDisplayedName(botSlot).c_str(), FunnyPersonalityTextForLog(botSlot),
        funny::EmotionName(funnyRound.EmotionOf(botSlot)), funnyRound.Nemesis(botSlot),
        funny::EventCode(event), funny::LanguageCode(selection.message->language),
        selection.message->code.c_str(), funny::ProfanityName(selection.message->profanity),
        selection.rotationActive ? "OK" : "OFF", selection.duplicate ? "YES" : "NO",
        chance, chatInterval, state.funnyFeign ? 1 : 0, funnyConversation.active ? 1 : 0,
        context, selection.message->text);
    return true;
}
bool FunnyTryChat(funny::Moment moment, gentity_t* recipient, const char* context) {
    if (moment.reaction == funny::Reaction::None) return false;
    return FunnyEmitEvent(FunnyEventForReaction(moment.reaction), moment.bot, recipient, context);
}
void FunnySay(funny::Moment moment, bool recap, gentity_t* recipient = nullptr) {
    if (moment.reaction == funny::Reaction::None) return;
    if (recap) {
        // Recap is emitted directly by G_ParazitFunnyBotRecap.
        return;
    }
    FunnyEmitEvent(FunnyEventForReaction(moment.reaction), moment.bot, recipient, "legacy");
}

bool FunnyTryQueueGesture(int slot, funny::Gesture gesture, const char* context, int chanceOverride = -1) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::Gestures) || gesture == funny::Gesture::None) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return false;
    auto* bot = &g_entities[slot];
    if (!FunnyPlaying(bot) || !FunnyIsBot(bot) || bot->health <= 0) {
        FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d REASON=bot_not_alive HEALTH=%d CONTEXT=%s", slot, bot ? bot->health : -1, context);
        return false;
    }
    auto& state = funnyRound.slots[slot];
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    if (state.funnyFeign) {
        ++funnyCounters.skipBusy;
        FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d REASON=already_playdead CONTEXT=%s", slot, context);
        return false;
    }
    if (!state.gestureCooldown.Ready(now, 30000)) {
        ++funnyCounters.skipCooldown;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d REASON=cooldown ELAPSED=%u COOLDOWN=30000 CONTEXT=%s", slot, now - state.gestureCooldown.time, context);
        return false;
    }
    const int chance = chanceOverride >= 0 ? funny::Chance(chanceOverride) :
        FunnyApplyPersonalityChance(slot, g_parazitFunnyBotChance.integer);
    if (chance <= 0) {
        ++funnyCounters.skipChance;
        FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d REASON=chance_zero CHANCE=0 CONTEXT=%s", slot, context);
        return false;
    }
    funnyRound.QueueGesture(slot, gesture, now, chance);
    if (state.gesture != gesture || state.gestureTime != now) {
        ++funnyCounters.skipChance;
        FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d REASON=chance CHANCE=%d GESTURE=%s CONTEXT=%s", slot, chance, funny::GestureName(gesture), context);
        return false;
    }
    ++funnyCounters.gestureQueues;
    FunnyLog(1, "ACTION=GESTURE_QUEUE BOT_SLOT=%d GESTURE=%s CHANCE=%d CONTEXT=%s", slot, funny::GestureName(gesture), chance, context);
    return true;
}
bool FunnyTryQueueHop(int slot, const char* context) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::CelebrationHop)) return false;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return false;
    auto* bot = &g_entities[slot];
    if (!FunnyPlaying(bot) || !FunnyIsBot(bot) || bot->health <= 0) {
        FunnyLog(2, "BLOCK=HOP BOT_SLOT=%d REASON=bot_not_alive HEALTH=%d CONTEXT=%s", slot, bot ? bot->health : -1, context);
        return false;
    }
    auto& state = funnyRound.slots[slot];
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    if (!state.hop.Ready(now, 30000)) {
        ++funnyCounters.skipCooldown;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=HOP BOT_SLOT=%d REASON=cooldown ELAPSED=%u COOLDOWN=30000 CONTEXT=%s", slot, now - state.hop.time, context);
        return false;
    }
    const int chance = FunnyApplyPersonalityChance(slot, g_parazitFunnyBotChance.integer);
    if (chance <= 0) {
        ++funnyCounters.skipChance;
        FunnyLog(2, "BLOCK=HOP BOT_SLOT=%d REASON=chance_zero CHANCE=0 CONTEXT=%s", slot, context);
        return false;
    }
    funnyRound.QueueHop(slot, now, chance);
    if (!state.pendingHop || state.hopTime != now) {
        ++funnyCounters.skipChance;
        FunnyLog(2, "BLOCK=HOP BOT_SLOT=%d REASON=chance CHANCE=%d CONTEXT=%s", slot, chance, context);
        return false;
    }
    ++funnyCounters.hopQueues;
    FunnyLog(1, "ACTION=HOP_QUEUE BOT_SLOT=%d CHANCE=%d CONTEXT=%s", slot, chance, context);
    return true;
}
bool FunnyClientNcsReady(const gentity_t* ent) {
    if (!ent || !ent->inuse || !ent->client) return false;
    const int slot = ent->s.number;
    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) return false;
    if (ent->r.svFlags & SVF_BOT) return true;
    if (ent->client->pers.connected != CON_CONNECTED) return false;
    if (level.xcsPendingPhase[slot] >= 0) return false;
    const auto& sync = level.ncsClient[slot];
    if (sync.remaining > 0) return false;
    if (sync.supportsAck) return sync.awaiting == 0;
    return level.time >= sync.nextSendTime;
}
void FunnySendSoundToClient(gentity_t* human, int soundIndex) {
    if (!human) return;
    auto* event = G_TempEntity(human->r.currentOrigin, EV_GLOBAL_CLIENT_SOUND);
    event->s.teamNum = human->s.number;
    event->s.eventParm = soundIndex;
    event->r.svFlags |= SVF_SINGLECLIENT;
    event->r.singleClient = human->s.number;
}
bool FunnyPlayEventSound(int botSlot, gentity_t* human, const char* context) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (g_parazitFunnyBotCommands.integer) {
        // A public command carries an associated chat instruction; sound-only
        // playback is forbidden while command execution is enabled.
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=commands_require_full_execution CONTEXT=%s", botSlot, context);
        return false;
    }
    if (!(modes & funny::CustomSounds) || !g_parazitFunnyBotSounds.integer) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=sound_mode_disabled CONTEXT=%s", botSlot, context);
        return false;
    }
    if (!funnySoundsLoaded || !funnySoundCount) {
        ++funnyCounters.skipMissingSound;
        FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=no_sounds COUNT=%u CONTEXT=%s", botSlot, funnySoundCount, context);
        return false;
    }
    if (!FunnyCanSpeak(botSlot)) {
        FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=bot_silent CONTEXT=%s", botSlot, context);
        return false;
    }
    if (human) {
        if (!FunnyCanHear(human, botSlot)) {
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=recipient_ignored TARGET=%d CONTEXT=%s", botSlot, human->s.number, context);
            return false;
        }
    } else if (!FunnyHasHuman()) {
        ++funnyCounters.skipNoHuman;
        FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=no_human CONTEXT=%s", botSlot, context);
        return false;
    }
    if (human) {
        if (!FunnyClientNcsReady(human)) {
            ++funnyCounters.skipSyncPending;
            if (FunnyDebug() >= 2)
                FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=client_sync_pending TARGET=%d CONTEXT=%s",
                    botSlot, human->s.number, context);
            return false;
        }
    } else {
        int eligible = 0, notReady = 0;
        for (int i = 0; i < level.numConnectedClients; ++i) {
            const int slot = level.sortedClients[i];
            if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
            const auto* other = &g_entities[slot];
            if (!FunnyCanHear(other, botSlot)) continue;
            ++eligible;
            if (!FunnyClientNcsReady(other)) ++notReady;
        }
        if (!eligible) {
            ++funnyCounters.skipNoTarget;
            return false;
        }
        if (notReady) {
            ++funnyCounters.skipSyncPending;
            if (FunnyDebug() >= 2)
                FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=client_sync_pending TARGETS=%d NOT_READY=%d CONTEXT=%s",
                    botSlot, eligible, notReady, context);
            return false;
        }
    }
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    const int interval = FunnySoundInterval();
    if (!funnyGlobalSoundStamp.Ready(now, interval)) {
        ++funnyCounters.skipInterval;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=global_sound_cooldown ELAPSED=%u COOLDOWN=%d CONTEXT=%s",
                botSlot, now - funnyGlobalSoundStamp.time, interval, context);
        return false;
    }
    if (!funnySoundStamps[botSlot].Ready(now, 60000)) {
        ++funnyCounters.skipCooldown;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=bot_sound_cooldown ELAPSED=%u COOLDOWN=60000 CONTEXT=%s",
                botSlot, now - funnySoundStamps[botSlot].time, context);
        return false;
    }
    const int chance = FunnyApplyPersonalityChance(botSlot, g_parazitFunnyBotSoundChance.integer);
    if (!FunnyRoll(chance)) {
        ++funnyCounters.skipChance;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=chance CHANCE=%d CONTEXT=%s", botSlot, chance, context);
        return false;
    }
    unsigned int soundCandidates = 0;
    for (unsigned int i = 0; i < funnySoundCount; ++i)
        if (funnySounds[i].index) ++soundCandidates;
    if (!soundCandidates) {
        ++funnyCounters.skipMissingSound;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=no_sound_entries CONTEXT=%s", botSlot, context);
        return false;
    }
    unsigned int selected = funnySelector.Next() % funnySoundCount;
    if (aiHuman.initialized && parazit::aihuman::Enabled(aiHuman, parazit::aihuman::System::DynamicSound))
        selected = parazit::aihuman::AdjustIndex(aiHuman, botSlot, selected, funnySoundCount);
    while (!funnySounds[selected].index)
        selected = (selected + 1) % funnySoundCount;
    const auto entry = funnySounds[selected];
    auto* soundCommand = FunnyCommand(entry.name);
    if (!soundCommand || soundCommand->publicFunnySoundPath() != entry.path) {
        ++funnyCounters.skipStale;
        FunnyLog(2, "BLOCK=SOUND BOT=%d REASON=stale_or_unsafe SOUND=%s CONTEXT=%s", botSlot, entry.path.c_str(), context);
        return false;
    }
    int targets = 0;
    if (human) {
        FunnySendSoundToClient(human, entry.index);
        targets = 1;
    } else {
        for (int i = 0; i < level.numConnectedClients; ++i) {
            const int slot = level.sortedClients[i];
            if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
            auto* other = &g_entities[slot];
            if (!FunnyCanHear(other, botSlot)) continue;
            FunnySendSoundToClient(other, entry.index);
            ++targets;
        }
    }
    if (!targets) {
        ++funnyCounters.skipNoTarget;
        return false;
    }
    funnyGlobalSoundStamp.Mark(now);
    funnySoundStamps[botSlot].Mark(now);
    ++funnyCounters.sounds;
    ++funnyCounters.soundEvents;
    ++funnyCounters.eventSounds;
    FunnyLog(1, "BOT=\"%s\" PERSONALITY=%s EVENT_SOUND=%s SOUND=%s STATUS=TRIGGERED CHANCE=%d TARGETS=%d CONTEXT=%s",
        FunnyDisplayedName(botSlot).c_str(), FunnyPersonalityTextForLog(botSlot), entry.name.c_str(),
        entry.path.c_str(), chance, targets, context);
    return true;
}
bool FunnyUsePublicCommand(int botSlot, gentity_t* human, bool preferDada, const char* context) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::CustomSounds) || !g_parazitFunnyBotCommands.integer) {
        ++funnyCounters.skipDisabled;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=commands_disabled CONTEXT=%s", botSlot, context);
        return false;
    }
    if (!funnySoundsLoaded || !funnySoundCount) {
        ++funnyCounters.skipMissingSound;
        FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=no_sounds COUNT=%u CONTEXT=%s", botSlot, funnySoundCount, context);
        return false;
    }
    if (!FunnyCanSpeak(botSlot)) {
        FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=bot_silent CONTEXT=%s", botSlot, context);
        return false;
    }
    int targetCount = 0;
    int readyTargetCount = 0;
    if (human) {
        if (FunnyCanHear(human, botSlot)) {
            targetCount = 1;
            if (FunnyClientNcsReady(human)) readyTargetCount = 1;
        }
    } else {
        // Bot-vs-bot reactions broadcast to every eligible human that can hear
        // the speaking bot, matching the previous event-sound recipient set.
        for (int i = 0; i < level.numConnectedClients; ++i) {
            const int slot = level.sortedClients[i];
            if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
            if (FunnyCanHear(&g_entities[slot], botSlot)) {
                ++targetCount;
                if (FunnyClientNcsReady(&g_entities[slot])) ++readyTargetCount;
            }
        }
    }
    if (!targetCount) {
        ++funnyCounters.skipNoTarget;
        FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=no_target CONTEXT=%s", botSlot, context);
        return false;
    }
    if (readyTargetCount < targetCount) {
        ++funnyCounters.skipSyncPending;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=client_sync_pending TARGETS=%d READY=%d CONTEXT=%s",
                botSlot, targetCount, readyTargetCount, context);
        return false;
    }
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    const int interval = FunnyCommandInterval();
    if (!funnyGlobalCommandStamp.Ready(now, interval)) {
        ++funnyCounters.skipInterval;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=global_command_cooldown ELAPSED=%u COOLDOWN=%d CONTEXT=%s",
                botSlot, now - funnyGlobalCommandStamp.time, interval, context);
        return false;
    }
    if (!funnyCommandStamps[botSlot].Ready(now, 30000)) {
        ++funnyCounters.skipCooldown;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=bot_command_cooldown ELAPSED=%u COOLDOWN=30000 CONTEXT=%s",
                botSlot, now - funnyCommandStamps[botSlot].time, context);
        return false;
    }
    const int chance = FunnyApplyPersonalityChance(botSlot, g_parazitFunnyBotCommandChance.integer);
    if (!FunnyRoll(chance)) {
        ++funnyCounters.skipChance;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=chance CHANCE=%d CONTEXT=%s", botSlot, chance, context);
        return false;
    }
    unsigned int selected = preferDada && funnyDada >= 0 ? static_cast<unsigned int>(funnyDada) :
        funnySelector.Next() % funnySoundCount;
    if (aiHuman.initialized && parazit::aihuman::Enabled(aiHuman, parazit::aihuman::System::DynamicSound))
        selected = parazit::aihuman::AdjustIndex(aiHuman, botSlot, selected, funnySoundCount);
    const auto entry = funnySounds[selected];
    auto* command = FunnyCommand(entry.name);
    std::vector<cmd::FunnyCommandInstruction> instructions;
    if (!command || !command->funnyInstructions(&g_clientObjects[botSlot], instructions) || instructions.empty()) {
        ++funnyCounters.skipStale;
        FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=stale_or_unsafe COMMAND=!%s CONTEXT=%s", botSlot, entry.name.c_str(), context);
        return false;
    }
    std::string firstSound;
    for (const auto& instruction : instructions) {
        if (instruction.kind == cmd::FunnyCommandInstruction::Sound) {
            firstSound = instruction.value;
            break;
        }
    }
    if (firstSound != entry.path) {
        ++funnyCounters.skipStale;
        FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=stale_command_sound COMMAND=!%s EXPECTED=%s ACTUAL=%s CONTEXT=%s",
            botSlot, entry.name.c_str(), entry.path.c_str(), firstSound.c_str(), context);
        return false;
    }

    // Preflight the complete reaction before executing any instruction. Once
    // a command is authorized, every enabled instruction is executed in order;
    // chat anti-spam never blocks only the message half of a sound+message
    // command because the quota is reserved for the whole reaction here.
    const bool soundEnabled = g_parazitFunnyBotSounds.integer != 0;
    const bool chatEnabled = (modes & funny::LiveChat) != 0;
    unsigned int soundCount = 0;
    unsigned int chatCount = 0;
    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto& instruction = instructions[i];
        if (instruction.kind == cmd::FunnyCommandInstruction::Sound) {
            if (!soundEnabled || instruction.value.empty()) continue;
            if (!FunnySoundIndexForPath(instruction.value)) {
                ++funnyCounters.skipMissingSound;
                FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=missing_sound_asset COMMAND=!%s INSTRUCTION=%u PATH=%s CONTEXT=%s",
                    botSlot, entry.name.c_str(), static_cast<unsigned int>(i + 1), instruction.value.c_str(), context);
                return false;
            }
            ++soundCount;
        } else {
            if (!chatEnabled || instruction.value.empty()) continue;
            ++chatCount;
        }
    }
    if (!soundCount && !chatCount) {
        ++funnyCounters.skipDisabled;
        FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=no_enabled_instructions COMMAND=!%s SOUNDS=%d LIVE_CHAT=%d CONTEXT=%s",
            botSlot, entry.name.c_str(), soundEnabled ? 1 : 0, chatEnabled ? 1 : 0, context);
        return false;
    }
    if (chatCount) {
        const int remaining = FunnyMinuteQuotaRemaining(now);
        if (remaining < static_cast<int>(chatCount)) {
            ++funnyCounters.skipMinuteQuota;
            FunnyLog(2, "BLOCK=COMMAND BOT=%d REASON=max_messages_per_minute COMMAND=!%s NEED=%u REMAINING=%d LIMIT=%d CONTEXT=%s",
                botSlot, entry.name.c_str(), chatCount, remaining, FunnyMaxMessagesPerMinute(), context);
            return false;
        }
    }

    funnyGlobalCommandStamp.Mark(now);
    funnyCommandStamps[botSlot].Mark(now);
    bool playedSound = false;
    bool sentChat = false;
    unsigned int executed = 0;
    std::string firstChat;
    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto& instruction = instructions[i];
        if (instruction.kind == cmd::FunnyCommandInstruction::Sound) {
            if (!soundEnabled) {
                if (FunnyDebug() >= 1)
                    FunnyLog(1, "BOT=\"%s\" EVENT=COMMAND_INSTRUCTION COMMAND=!%s INSTRUCTION=%u TYPE=SOUND STATUS=SKIPPED REASON=sounds_disabled",
                        FunnyDisplayedName(botSlot).c_str(), entry.name.c_str(), static_cast<unsigned int>(i + 1));
                continue;
            }
            if (instruction.value.empty()) {
                if (FunnyDebug() >= 1)
                    FunnyLog(1, "BOT=\"%s\" EVENT=COMMAND_INSTRUCTION COMMAND=!%s INSTRUCTION=%u TYPE=SOUND STATUS=SKIPPED REASON=empty_sound_path",
                        FunnyDisplayedName(botSlot).c_str(), entry.name.c_str(), static_cast<unsigned int>(i + 1));
                continue;
            }
            const int soundIndex = FunnySoundIndexForPath(instruction.value);
            if (human) {
                FunnySendSoundToClient(human, soundIndex);
            } else {
                for (int c = 0; c < level.numConnectedClients; ++c) {
                    const int slot = level.sortedClients[c];
                    if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
                    auto* listener = &g_entities[slot];
                    if (FunnyCanHear(listener, botSlot)) FunnySendSoundToClient(listener, soundIndex);
                }
            }
            funnyGlobalSoundStamp.Mark(now);
            funnySoundStamps[botSlot].Mark(now);
            ++funnyCounters.sounds;
            ++funnyCounters.soundEvents;
            ++executed;
            playedSound = true;
            FunnyLog(1, "BOT=\"%s\" EVENT=COMMAND_INSTRUCTION COMMAND=!%s INSTRUCTION=%u TYPE=SOUND STATUS=EXECUTED VALUE=\"%s\" TARGET=%d TARGETS=%d",
                FunnyDisplayedName(botSlot).c_str(), entry.name.c_str(), static_cast<unsigned int>(i + 1),
                instruction.value.c_str(), human ? human->s.number : -1, targetCount);
        } else {
            if (!chatEnabled) {
                if (FunnyDebug() >= 1)
                    FunnyLog(1, "BOT=\"%s\" EVENT=COMMAND_INSTRUCTION COMMAND=!%s INSTRUCTION=%u TYPE=CHAT STATUS=SKIPPED REASON=live_chat_disabled",
                        FunnyDisplayedName(botSlot).c_str(), entry.name.c_str(), static_cast<unsigned int>(i + 1));
                continue;
            }
            if (instruction.value.empty()) {
                if (FunnyDebug() >= 1)
                    FunnyLog(1, "BOT=\"%s\" EVENT=COMMAND_INSTRUCTION COMMAND=!%s INSTRUCTION=%u TYPE=CHAT STATUS=SKIPPED REASON=empty_chat_text",
                        FunnyDisplayedName(botSlot).c_str(), entry.name.c_str(), static_cast<unsigned int>(i + 1));
                continue;
            }
            FunnySendChat(botSlot, instruction.value, std::string(), nullptr);
            funnyRound.slots[botSlot].chat.Mark(now);
            funnyGlobalActionStamp.Mark(now);
            FunnyRecordMinute(now);
            ++funnyCounters.commandChats;
            ++funnyCounters.messages;
            ++executed;
            if (!sentChat) firstChat = instruction.value;
            sentChat = true;
            FunnyLog(1, "BOT=\"%s\" EVENT=COMMAND_INSTRUCTION COMMAND=!%s INSTRUCTION=%u TYPE=CHAT STATUS=EXECUTED MESSAGE=\"%s\"",
                FunnyDisplayedName(botSlot).c_str(), entry.name.c_str(), static_cast<unsigned int>(i + 1),
                instruction.value.c_str());
        }
    }
    ++funnyCounters.commands;
    FunnyLog(1, "BOT=\"%s\" PERSONALITY=%s EVENT=COMMAND COMMAND=!%s STATUS=EXECUTED INSTRUCTIONS=%u EXECUTED=%u SOUND=%s SOUND_STATUS=%s CHAT=%d CHAT_BLOCKED=0 CHANCE=%d TARGET=%d TARGETS=%d CONTEXT=%s",
        FunnyDisplayedName(botSlot).c_str(), FunnyPersonalityTextForLog(botSlot), entry.name.c_str(),
        static_cast<unsigned int>(instructions.size()), executed, entry.path.c_str(),
        playedSound ? "TRIGGERED" : "DISABLED", sentChat ? 1 : 0, chance, human ? human->s.number : -1,
        targetCount, context);
    if (sentChat && FunnyDebug() >= 1)
        FunnyLog(1, "COMMAND_CHAT=!%s MESSAGE=\"%s\"", entry.name.c_str(), firstChat.c_str());
    return true;
}
bool FunnyTryGavrilaVoice(int botSlot, gentity_t* human, const char* context) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::CustomSounds) || !g_parazitFunnyBotSounds.integer) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=sound_mode_disabled CONTEXT=%s", botSlot, context);
        return false;
    }
    if (!g_voiceChatsAllowed.integer) {
        ++funnyCounters.skipDisabled;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=voice_chats_disabled CONTEXT=%s", botSlot, context);
        return false;
    }
    if (!FunnyCanSpeak(botSlot)) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=bot_silent CONTEXT=%s", botSlot, context);
        return false;
    }
    int targetCount = 0;
    if (human) {
        if (FunnyCanHear(human, botSlot)) targetCount = 1;
    } else {
        for (int i = 0; i < level.numConnectedClients; ++i) {
            const int slot = level.sortedClients[i];
            if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
            if (FunnyCanHear(&g_entities[slot], botSlot)) ++targetCount;
        }
    }
    if (!targetCount) {
        ++funnyCounters.skipNoTarget;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=no_target CONTEXT=%s", botSlot, context);
        return false;
    }
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    const int interval = FunnySoundInterval();
    if (!funnyGlobalSoundStamp.Ready(now, interval)) {
        ++funnyCounters.skipInterval;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=global_sound_cooldown ELAPSED=%u COOLDOWN=%d CONTEXT=%s",
                botSlot, now - funnyGlobalSoundStamp.time, interval, context);
        return false;
    }
    if (!funnySoundStamps[botSlot].Ready(now, 60000)) {
        ++funnyCounters.skipCooldown;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=bot_sound_cooldown ELAPSED=%u COOLDOWN=60000 CONTEXT=%s",
                botSlot, now - funnySoundStamps[botSlot].time, context);
        return false;
    }
    const int chance = FunnyApplyPersonalityChance(botSlot, g_parazitFunnyBotSoundChance.integer);
    if (!FunnyRoll(chance)) {
        ++funnyCounters.skipChance;
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=GAVRILA_VOICE BOT=%d REASON=chance CHANCE=%d CONTEXT=%s", botSlot, chance, context);
        return false;
    }
    // Round-robin categories first (#1 -> #2 -> #3), then every entry of
    // both submenus in each category. All 57 original Gavrila voice macros
    // remain reachable with their original global/team voice mode.
    const unsigned int step = funnyVoiceStep++;
    unsigned int category = step % 3u;
    if (g_parazitAIEmotionalVoice.integer) {
        const auto persona = FunnyAIPersonaForSlot(botSlot, static_cast<unsigned>(level.time / 1000));
        category = (category + static_cast<unsigned int>(persona)) % 3u;
    }
    const unsigned int item = (step / 3u) % static_cast<unsigned int>(funny::kGavrilaVoicesPerCategory);
    const auto& entry = funny::kGavrilaVoices[category * funny::kGavrilaVoicesPerCategory + item];
    const int voiceMode = entry.mode == funny::GavrilaVoiceMode::Team ? SAY_TEAM : SAY_ALL;
    G_Voice(&g_entities[botSlot], NULL, voiceMode, entry.id, qfalse, string());
    funnyGlobalSoundStamp.Mark(now);
    funnySoundStamps[botSlot].Mark(now);
    ++funnyCounters.sounds;
    ++funnyCounters.voiceSounds;
    FunnyLog(1, "BOT=\"%s\" PERSONALITY=%s EVENT=GAVRILA_VOICE CATEGORY=%s SUBMENU=%s VOICE_ID=%s MODE=%s STATUS=TRIGGERED CHANCE=%d TARGETS=%d CONTEXT=%s",
        FunnyDisplayedName(botSlot).c_str(), FunnyPersonalityTextForLog(botSlot), entry.category, entry.submenu,
        entry.id, entry.mode == funny::GavrilaVoiceMode::Team ? "TEAM" : "ALL", chance, targetCount, context);
    return true;
}
bool FunnyTryPublicReaction(int botSlot, gentity_t* human, bool preferDada, const char* context) {
    // While public commands are enabled every command reaction uses the
    // complete ordered instruction path; never fall back to sound-only.
    if (g_parazitFunnyBotCommands.integer && FunnyUsePublicCommand(botSlot, human, preferDada, context))
        return true;
    if (FunnyTryGavrilaVoice(botSlot, human, context))
        return true;
    if (!g_parazitFunnyBotCommands.integer)
        return FunnyPlayEventSound(botSlot, human, context);
    return false;
}
std::uint32_t FunnyRemaining(const funny::Stamp& stamp, std::uint32_t now, std::uint32_t cooldown) {
    if (!stamp.valid) return 0;
    const std::uint32_t age = now - stamp.time;
    return age < cooldown ? cooldown - age : 0;
}

int FunnyCountPlayingBots(int* axisBots = nullptr, int* alliedBots = nullptr, int* aliveBots = nullptr) {
    int total = 0, axis = 0, allied = 0, alive = 0;
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
        const auto* ent = &g_entities[i];
        if (!FunnyIsBot(ent) || !FunnyPlaying(ent)) continue;
        ++total;
        if (ent->client->sess.sessionTeam == TEAM_AXIS) ++axis;
        else if (ent->client->sess.sessionTeam == TEAM_ALLIES) ++allied;
        if (ent->health > 0) ++alive;
    }
    if (axisBots) *axisBots = axis;
    if (alliedBots) *alliedBots = allied;
    if (aliveBots) *aliveBots = alive;
    return total;
}
int FunnyRandomSpeakingBot(int preferred = -1, int exclude = -1, int team = -1) {
    if (preferred >= 0 && preferred < MAX_CLIENTS && preferred != exclude && FunnyCanSpeak(preferred) &&
        (team < 0 || g_entities[preferred].client->sess.sessionTeam == team)) return preferred;
    int candidates[MAX_CLIENTS];
    int count = 0;
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
        if (i == exclude || !FunnyCanSpeak(i)) continue;
        if (team >= 0 && g_entities[i].client->sess.sessionTeam != team) continue;
        candidates[count++] = i;
    }
    if (!count) return -1;
    return candidates[funnySelector.Next() % static_cast<unsigned int>(count)];
}
bool FunnyHasUtf8OrAscii(const std::string&) { return true; }

void FunnyConversationCancel(const char* reason) {
    if (!funnyConversation.active) return;
    FunnyLog(1, "CONVERSATION=END REASON=%s LINES=%d LANG=%s", reason, funnyConversation.nextLine,
        funny::LanguageCode(funnyConversation.language));
    funnyConversation = FunnyConversationState{};
}
bool FunnyTryStartConversation(int triggerBot, const char* context) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!g_parazitFunnyBotConversation.integer || funnyConversation.active) return false;
    if (!(modes & funny::LiveChat)) return false;
    if (cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE) return false;
    if (!FunnyHasHuman()) return false;
    if (FunnyCountPlayingBots() < 2) return false;
    const int chance = funny::Chance(g_parazitFunnyBotConversationChance.integer);
    if (!FunnyRoll(chance)) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=CONVERSATION BOT=%d REASON=chance CHANCE=%d CONTEXT=%s", triggerBot, chance, context);
        return false;
    }
    int first = FunnyRandomSpeakingBot(triggerBot);
    if (first < 0) return false;
    int second = FunnyRandomSpeakingBot(-1, first);
    if (second < 0) return false;
    // Avoid starting a conversation with the same pair in reverse too often.
    const auto contextType = funny::ConversationContextFromName(context ? context : "");
    int forcedTier = -1;
    if (g_parazitAIProfanityMode.integer > 0 &&
        parazit::ai::ScopeEnabled(g_parazitAIProfanityScope.integer, parazit::ai::ScopeConversations))
        forcedTier = static_cast<int>(FunnyAITierFor(parazit::ai::ScopeConversations));
    const auto choice = funnySelector.SelectConversation(g_parazitFunnyBotLanguage.integer,
        g_parazitFunnyBotProfanity.integer, g_parazitFunnyBotProfanityChance.integer,
        g_parazitFunnyBotRotation.integer, g_parazitFunnyBotNoRepeat.integer,
        FunnyPersonality(&g_entities[first]), FunnyPersonalitySystemEnabled(), contextType, forcedTier);
    if (!choice.script) {
        if (FunnyDebug() >= 2)
            FunnyLog(2, "BLOCK=CONVERSATION BOT=%d REASON=language_or_profanity CONTEXT=%s", triggerBot, context);
        return false;
    }
    funnyConversation = FunnyConversationState{};
    funnyConversation.active = true;
    funnyConversation.speaker[0] = first;
    funnyConversation.speaker[1] = second;
    funnyConversation.lineCount = choice.script->lines;
    funnyConversation.nextLine = 0;
    funnyConversation.nextTime = static_cast<std::uint32_t>(level.time);
    funnyConversation.messages = choice.script->messageIds;
    funnyConversation.language = choice.script->language;
    funnyConversation.profanity = choice.script->profanity;
    funnyConversation.context = choice.script->context;
    ++funnyCounters.conversations;
    FunnyPersistState();
    FunnyLog(1, "CONVERSATION=START BOT_A=%d BOT_B=%d LANG=%s PROFANITY=%s LINES=%d DELAY=%d ROTATION=%s CONTEXT=%s CONTEXT_TYPE=%s",
        first, second, funny::LanguageCode(funnyConversation.language), funny::ProfanityName(funnyConversation.profanity),
        funnyConversation.lineCount, FunnyConversationDelay(), choice.rotationActive ? "OK" : "OFF", context,
        funny::ConversationContextName(funnyConversation.context));
    return true;
}
void FunnyTickConversation() {
    if (!funnyConversation.active) return;
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!g_parazitFunnyBotConversation.integer || !(modes & funny::LiveChat)) {
        FunnyConversationCancel("disabled");
        return;
    }
    if (cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE) {
        FunnyConversationCancel("not_playing");
        return;
    }
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    if (now < funnyConversation.nextTime) return;
    if (funnyConversation.nextLine >= funnyConversation.lineCount) {
        FunnyConversationCancel("complete");
        return;
    }
    const int slot = funnyConversation.speaker[funnyConversation.nextLine & 1];
    if (!FunnyCanSpeak(slot)) {
        FunnyConversationCancel("speaker_unavailable");
        return;
    }
    if (!FunnyHasHuman()) {
        FunnyConversationCancel("no_human");
        return;
    }
    const int globalInterval = FunnyGlobalInterval();
    if (globalInterval > 0 && !funnyGlobalActionStamp.Ready(now, globalInterval)) {
        funnyConversation.nextTime = funnyGlobalActionStamp.time + static_cast<std::uint32_t>(globalInterval);
        return;
    }
    unsigned int quota = 0;
    if (!FunnyMinuteQuotaAvailable(now, quota)) {
        ++funnyCounters.skipMinuteQuota;
        FunnyConversationCancel("max_messages_per_minute");
        return;
    }
    const int index = funnyConversation.messages[static_cast<std::size_t>(funnyConversation.nextLine)];
    if (index < 0 || index >= static_cast<int>(funny::Messages().messages.size())) {
        FunnyConversationCancel("invalid_message");
        return;
    }
    const auto& message = funny::Messages().messages[static_cast<std::size_t>(index)];
    if (message.language != funnyConversation.language) {
        FunnyConversationCancel("language_mismatch");
        return;
    }
    FunnySendChat(slot, message.text, std::string(), nullptr);
    funnyRound.slots[slot].chat.Mark(now);
    funnyGlobalActionStamp.Mark(now);
    FunnyRecordMinute(now);
    funnySelector.NoteSpoken(index, funny::ClampNoRepeat(g_parazitFunnyBotNoRepeat.integer));
    ++funnyCounters.chats;
    ++funnyCounters.messages;
    ++funnyCounters.conversationLines;
    ++funnyEventCounts[static_cast<std::size_t>(funny::FunnyEvent::BotToBotConversation)];
    ++funnyLanguageCounts[static_cast<std::size_t>(message.language) - 1];
    ++funnyProfanityCounts[static_cast<std::size_t>(message.profanity)];
    FunnyPersistState();
    FunnyLog(1, "BOT=\"%s\" PERSONALITY=%s EMOTION=%s EVENT=BOT_TO_BOT_CONVERSATION LANG=%s MESSAGE_ID=%s PROFANITY=%s CONTEXT_TYPE=%s MESSAGE=\"%s\" LINE=%d/%d",
        FunnyDisplayedName(slot).c_str(), FunnyPersonalityTextForLog(slot),
        funny::EmotionName(funnyRound.EmotionOf(slot)),
        funny::LanguageCode(message.language), message.code.c_str(), funny::ProfanityName(message.profanity),
        funny::ConversationContextName(funnyConversation.context),
        message.text, funnyConversation.nextLine + 1, funnyConversation.lineCount);
    ++funnyConversation.nextLine;
    if (funnyConversation.nextLine >= funnyConversation.lineCount) {
        FunnyConversationCancel("complete");
    } else {
        funnyConversation.nextTime = now + static_cast<std::uint32_t>(FunnyConversationDelay());
    }
}

bool FunnyNameInUse(const std::string& candidate, int exceptSlot) {
    const std::string clean = FunnyStripColors(candidate);
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
        if (i == exceptSlot) continue;
        const auto* ent = &g_entities[i];
        if (!ent->inuse || !ent->client || ent->client->pers.connected == CON_DISCONNECTED) continue;
        if (FunnyStripColors(ent->client->pers.netname) == clean) return true;
    }
    return false;
}
std::string FunnyStoredOriginalName(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) return std::string();
    char userinfo[MAX_INFO_STRING];
    userinfo[0] = '\0';
    trap_GetUserinfo(clientNum, userinfo, sizeof(userinfo));
    const char* stored = Info_ValueForKey(userinfo, "parazit_funnyorig");
    return (stored && *stored) ? std::string(stored) : std::string();
}
void FunnySetClientName(int clientNum, const std::string& name, const std::string* original = nullptr) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS || !g_entities[clientNum].client) return;
    char userinfo[MAX_INFO_STRING];
    userinfo[0] = '\0';
    trap_GetUserinfo(clientNum, userinfo, sizeof(userinfo));
    if (!name.empty()) Info_SetValueForKey(userinfo, "name", name.c_str());
    if (original && !original->empty()) Info_SetValueForKey(userinfo, "parazit_funnyorig", original->c_str());
    trap_SetUserinfo(clientNum, userinfo);
    if (!name.empty()) {
        Q_strncpyz(g_entities[clientNum].client->pers.netname, name.c_str(),
            sizeof(g_entities[clientNum].client->pers.netname));
    }
    ClientUserinfoChanged(clientNum);
}
std::array<bool, MAX_CLIENTS> funnyApplyingName{};
} // namespace

bool G_ParazitCompetitiveAllowEffect(bool highPriority) { return CompAllowEffectInternal(highPriority); }

// 4.1.0 deterministic human-like AI extension hooks (defined later in this
// translation unit; forward declarations keep event hooks readable).
void FunnyHumanStartMap(int seed);
void FunnyHumanClearAll();
void FunnyHumanResetSlot(int slot);
void FunnyHumanOnCombat(gentity_t* attacker, gentity_t* victim, bool enemy, bool headshot);
void FunnyHumanOnRevive(gentity_t* medic, gentity_t* patient);
void FunnyHumanOnVoice(gentity_t* ent, bool medicRequest);
void FunnyHumanOnObjective(gentity_t* actor);
void FunnyHumanOnRoundEnd(int winningTeam);
void G_ParazitAIHumanStatus();

void G_ParazitFunnyBotEnsureName(int clientNum) {
    if (clientNum < 0 || clientNum >= MAX_CLIENTS || clientNum >= level.maxclients) return;
    if (funnyApplyingName[clientNum]) return;
    gentity_t* ent = &g_entities[clientNum];
    if (!ent->inuse || !ent->client || !(ent->r.svFlags & SVF_BOT)) return;
    const std::string storedOriginal = FunnyStoredOriginalName(clientNum);
    if (FunnyDebug() >= 2)
        FunnyLog(2, "NAMES BOT_SLOT=%d STATE=CHECK CURRENT=\"%s\" ASSIGNED=\"%s\" HAS=%d ORIGINAL=\"%s\" STORED=\"%s\" MODE=%d",
            clientNum, ent->client->pers.netname,
            funnyHasAssignedName[clientNum] ? funnyAssignedNames[clientNum].c_str() : "",
            funnyHasAssignedName[clientNum] ? 1 : 0, funnyOriginalNames[clientNum].c_str(),
            storedOriginal.c_str(), g_parazitFunnyBotNames.integer);
    if (!g_parazitFunnyBotNames.integer) {
        const std::string currentName = ent->client->pers.netname;
        if (funnyHasAssignedName[clientNum] || (!storedOriginal.empty() && currentName != storedOriginal)) {
            std::string original = storedOriginal.empty() ? funnyOriginalNames[clientNum] : storedOriginal;
            if (original.empty() || original == currentName) {
                funnyHasAssignedName[clientNum] = false;
                funnyAssignedNames[clientNum].clear();
                return;
            }
            funnyHasAssignedName[clientNum] = false;
            funnyAssignedNames[clientNum].clear();
            funnyOriginalNames[clientNum] = original;
            funnyApplyingName[clientNum] = true;
            FunnySetClientName(clientNum, original, nullptr);
            funnyApplyingName[clientNum] = false;
            if (FunnyDebug() >= 1)
                FunnyLog(1, "NAMES BOT_SLOT=%d ACTION=RESTORE NAME=\"%s\"", clientNum, FunnyDisplayedName(clientNum).c_str());
        }
        return;
    }
    const std::string current = ent->client->pers.netname;
    if (funnyHasAssignedName[clientNum] && current == funnyAssignedNames[clientNum]) {
        if (!storedOriginal.empty()) funnyOriginalNames[clientNum] = storedOriginal;
        return;
    }
    for (const char* raw : funny::kFunnyBotNames) {
        if (current == raw) {
            if (!storedOriginal.empty()) funnyOriginalNames[clientNum] = storedOriginal;
            else if (!funnyHasAssignedName[clientNum] || funnyOriginalNames[clientNum].empty())
                funnyOriginalNames[clientNum] = current;
            funnyAssignedNames[clientNum] = current;
            funnyHasAssignedName[clientNum] = true;
            return;
        }
    }
    const int count = funny::FunnyBotNameCount;
    if (count <= 0) return;
    const unsigned int start = funnySelector.Next() % static_cast<unsigned int>(count);
    for (int i = 0; i < count; ++i) {
        const char* candidate = funny::kFunnyBotNames[static_cast<std::size_t>((start + static_cast<unsigned int>(i)) % count)];
        if (!candidate || !*candidate) continue;
        if (FunnyNameInUse(candidate, clientNum)) continue;
        std::string original = storedOriginal;
        if (original.empty()) original = funnyOriginalNames[clientNum].empty() ? current : funnyOriginalNames[clientNum];
        funnyOriginalNames[clientNum] = original;
        funnyAssignedNames[clientNum] = candidate;
        funnyHasAssignedName[clientNum] = true;
        funnyApplyingName[clientNum] = true;
        FunnySetClientName(clientNum, candidate, &original);
        funnyApplyingName[clientNum] = false;
        ++funnyCounters.namesAssigned;
        if (FunnyDebug() >= 1)
            FunnyLog(1, "NAMES BOT_SLOT=%d ACTION=ASSIGN NAME=\"%s\" ORIGINAL=\"%s\"",
                clientNum, FunnyDisplayedName(clientNum).c_str(), FunnyStripColors(original).c_str());
        return;
    }
}
void G_ParazitFunnyBotUpdateNames() {
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i)
        if (FunnyIsBot(&g_entities[i]) || (g_entities[i].inuse && g_entities[i].client &&
            (g_entities[i].r.svFlags & SVF_BOT)))
            G_ParazitFunnyBotEnsureName(i);
}

void G_ParazitFunnyBotLoadState() {
    const std::string state = g_parazitFunnyBotState.string;
    if (!state.empty() && funnySelector.RestoreState(state)) {
        FunnyLog(1, "SELECTOR_STATE RESTORED BYTES=%u HISTORY=%u", static_cast<unsigned int>(state.size()),
            static_cast<unsigned int>(state.size() > 20 ? (state.size() - 20) / 2 : 0));
    }
}
void G_ParazitFunnyBotSaveState() {
    FunnyPersistState();
}

void G_ParazitFunnyBotReset(int seed) {
    funnyRound.Reset(static_cast<std::uint32_t>(seed));
    funnySoundCount = 0;
    funnySoundAssetCount = 0;
    funnyDada = -1;
    funnySoundsLoaded = false;
    funnyCounters = FunnyCounters{};
    funnyCommandStamps.fill(funny::Stamp{});
    funnySoundStamps.fill(funny::Stamp{});
    funnyPlayDeadStamps.fill(funny::Stamp{});
    funnyGlobalActionStamp = funny::Stamp{};
    funnyGlobalCommandStamp = funny::Stamp{};
    funnyGlobalSoundStamp = funny::Stamp{};
    funnyMinuteTimes.fill(0);
    funnyMinuteCount = 0;
    funnyMinuteNext = 0;
    funnyVoiceStep = 0;
    funnyEventCounts.fill(0);
    funnyLanguageCounts.fill(0);
    funnyProfanityCounts.fill(0);
    funnyConversation = FunnyConversationState{};
    funnyPendingEvents.fill(FunnyPendingEvent{});
    funnyFirstBloodDone = false;
    funnyMapStartSent = false;
    funnyMapEnded = false;
    funnyMapEndNextTry = 0;
    aiHumanGlobalStamp = funny::Stamp{};
    G_ParazitCompetitiveInit();
    funnyAiEventState.Reset();
    aiCommentatorState.Reset();
    funnyAuxGlobalStamp = funny::Stamp{};
    FunnyHumanStartMap(seed);
    if (FunnyDebug() >= 1) FunnyLog(1, "RESET SEED=%d", seed);
}
void G_ParazitFunnyBotPrepareSounds() {
    funnySoundCount = 0;
    funnySoundAssetCount = 0;
    funnyDada = -1;
    funnySoundsLoaded = true;
    if (!(funny::Modes(g_parazitFunnyBots.integer) & funny::CustomSounds)) return;
    FunnyRegisterSound("dada");
    for (const auto& entry : cmd::registry) {
        if (funnySoundCount >= funnySounds.size()) break;
        if (entry.first != "dada") FunnyRegisterSound(entry.first);
    }
    FunnyLog(1, "SOUNDS_PREPARED COUNT=%u ASSETS=%u DADA=%d LIMIT=%u", funnySoundCount,
        funnySoundAssetCount, funnyDada >= 0 ? 1 : 0, static_cast<unsigned int>(funnySounds.size()));
}
void G_ParazitFunnyBotClearMemory() {
    funnyRound.ClearAllMemory();
    FunnyHumanClearAll();
    if (FunnyDebug() >= 1) FunnyLog(1, "MEMORY_CLEARED REASON=memory_cvar_disabled");
}
void G_ParazitFunnyBotSyncModes() {
    const int before = funnyRound.modes;
    funnyRound.SetModes(g_parazitFunnyBots.integer);
    if (before != funnyRound.modes)
        FunnyLog(1, "MODES_CHANGED OLD=%d NEW=%d RAW=%d", before, funnyRound.modes, g_parazitFunnyBots.integer);
    if (!funnyRound.modes) FunnyConversationCancel("modes_disabled");
}
void G_ParazitFunnyBotResetSlot(int slot) {
    if (slot < 0 || slot >= MAX_CLIENTS) return;
    funnyRound.ResetSlot(slot);
    FunnyHumanResetSlot(slot);
    funnyCommandStamps[slot] = funny::Stamp{};
    funnySoundStamps[slot] = funny::Stamp{};
    funnyPlayDeadStamps[slot] = funny::Stamp{};
    funnyApplyingName[slot] = false;
    if (funnyConversation.active && (funnyConversation.speaker[0] == slot || funnyConversation.speaker[1] == slot))
        FunnyConversationCancel("speaker_disconnected");
}
void G_ParazitFunnyBotCancelHop(int slot) {
    if (slot < 0 || slot >= MAX_CLIENTS) return;
    if (funnyRound.slots[slot].funnyFeign)
        FunnyLog(1, "PLAYDEAD BOT_SLOT=%d STATUS=DEACTIVATED REASON=respawn_or_pause", slot);
    funnyRound.CancelHop(slot);
}
funny::FunnyEvent FunnyWeaponEvent(int mod) {
    switch (mod) {
        case MOD_PANZERFAUST: return funny::FunnyEvent::PanzerfaustKill;
        case MOD_PARAZIT_PANZERSCHRECK: return funny::FunnyEvent::PanzerschreckKill;
        case MOD_PARAZIT_BAZOOKA: return funny::FunnyEvent::BazookaKill;
        case MOD_MORTAR: return funny::FunnyEvent::MortarKill;
        case MOD_GPG40:
        case MOD_M7: return funny::FunnyEvent::RifleGrenadeKill;
        case MOD_GRENADE:
        case MOD_GRENADE_LAUNCHER:
        case MOD_GRENADE_PINEAPPLE: return funny::FunnyEvent::HandGrenadeKill;
        case MOD_LANDMINE: return funny::FunnyEvent::LandmineDeath;
        case MOD_DYNAMITE: return funny::FunnyEvent::DynamiteExplosion;
        case MOD_MOLOTOV: return funny::FunnyEvent::MolotovKill;
        case MOD_ARTY: return funny::FunnyEvent::ArtilleryKill;
        case MOD_AIRSTRIKE: return funny::FunnyEvent::AirstrikeKill;
        default: return funny::FunnyEvent::NormalKill;
    }
}
bool FunnyExplosiveMod(int mod) {
    switch (mod) {
        case MOD_GRENADE:
        case MOD_GRENADE_LAUNCHER:
        case MOD_GRENADE_PINEAPPLE:
        case MOD_GPG40:
        case MOD_M7:
        case MOD_LANDMINE:
        case MOD_DYNAMITE:
        case MOD_MOLOTOV:
        case MOD_ARTY:
        case MOD_AIRSTRIKE:
        case MOD_MORTAR:
        case MOD_PANZERFAUST:
        case MOD_PARAZIT_PANZERSCHRECK:
        case MOD_PARAZIT_BAZOOKA:
        case MOD_EXPLOSIVE:
        case MOD_SATCHEL:
        case MOD_MAPMORTAR:
            return true;
        default:
            return false;
    }
}
void G_ParazitFunnyBotDeath(gentity_t* attacker, gentity_t* victim, int mod, bool headshot) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!modes) return;
    if (!victim || !FunnyPlaying(victim)) return;
    const bool victimBot = FunnyIsBot(victim);
    const bool killerBot = FunnyIsBot(attacker);
    if (!victimBot && !killerBot) return;
    ++funnyCounters.eventsDeaths;
    if (victimBot) funnyRound.CancelHop(victim->s.number);
    if (cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE) {
        ++funnyCounters.skipIntermission;
        FunnyLog(2, "BLOCK=DEATH VICTIM=%d ATTACKER=%d MOD=%d REASON=not_playing STATE=%d PAUSE=%d",
            victim->s.number, attacker ? attacker->s.number : -1, mod, cvars::gameState.ivalue, level.match_pause);
        return;
    }
    const bool enemy = FunnyPlaying(attacker) && attacker != victim && !OnSameTeam(attacker, victim) &&
        mod != MOD_SWITCHTEAM && mod != MOD_SUICIDE;
    funny::Moment moment{};
    funny::FunnyEvent primaryEvent = funny::FunnyEvent::BotDeath;
    int speaker = -1;
    if (enemy) {
        const int attackerSlot = attacker->s.number;
        const int victimSlot = victim->s.number;
        const funny::Emotion attackerBefore = funnyRound.EmotionOf(attackerSlot);
        const funny::Emotion victimBefore = funnyRound.EmotionOf(victimSlot);
        ++funnyCounters.eventsKills;
        moment = funnyRound.EnemyKill(attackerSlot, victimSlot, killerBot, victimBot,
            mod == MOD_KNIFE || mod == MOD_THROWING_KNIFE, headshot,
            static_cast<std::uint32_t>(level.time));
        if (FunnyMemorySystemEnabled()) {
            ++funnyCounters.memoryUpdates;
            if (moment.newRivalry) ++funnyCounters.rivalries;
            if (moment.killedRival) ++funnyCounters.rivalKills;
            FunnyNoteEmotionShift(attackerSlot, attackerBefore, "enemy_kill");
            FunnyLogMemory(attackerSlot, "enemy_kill", victimSlot);
            if (victimBot) {
                FunnyNoteEmotionShift(victimSlot, victimBefore, "killed");
                FunnyLogMemory(victimSlot, "killed", attackerSlot);
            }
        }
        if (moment.reaction == funny::Reaction::Revenge) ++funnyCounters.revenge;
        else if (moment.reaction == funny::Reaction::Streak) ++funnyCounters.streaks;
        else if (moment.reaction == funny::Reaction::Headshot) ++funnyCounters.headshots;
        else if (moment.reaction == funny::Reaction::Knife) ++funnyCounters.knife;
        else if (moment.reaction == funny::Reaction::SerialVictim) ++funnyCounters.serialVictims;
        speaker = (moment.bot >= 0 && moment.bot < MAX_CLIENTS && FunnyIsBot(&g_entities[moment.bot]))
            ? moment.bot : (killerBot ? attackerSlot : victimSlot);
        const bool wasFirstBlood = !funnyFirstBloodDone;
        funnyFirstBloodDone = true;
        if (wasFirstBlood) ++funnyCounters.firstBloods;
        primaryEvent = killerBot ? FunnyWeaponEvent(mod) : funny::FunnyEvent::BotDeath;
        if (moment.reaction == funny::Reaction::Revenge) primaryEvent = funny::FunnyEvent::RevengeKill;
        else if (killerBot && FunnyMemorySystemEnabled() && moment.killedRival)
            primaryEvent = funny::FunnyEvent::RivalKill;
        else if (moment.reaction == funny::Reaction::SerialVictim) primaryEvent = funny::FunnyEvent::SerialVictim;
        else if (killerBot && (mod == MOD_KNIFE || mod == MOD_THROWING_KNIFE)) primaryEvent = funny::FunnyEvent::KnifeKill;
        else if (killerBot && primaryEvent == funny::FunnyEvent::NormalKill && moment.reaction == funny::Reaction::Streak)
            primaryEvent = funny::FunnyEvent::KillingSpree;
        else if (killerBot && primaryEvent == funny::FunnyEvent::NormalKill && headshot)
            primaryEvent = funny::FunnyEvent::HeadshotKill;
        else if (killerBot && primaryEvent == funny::FunnyEvent::NormalKill && wasFirstBlood)
            primaryEvent = funny::FunnyEvent::FirstBlood;
        else if (killerBot && primaryEvent == funny::FunnyEvent::NormalKill && level.parazitBountyClient == victimSlot)
            primaryEvent = funny::FunnyEvent::BountyKill;
        else if (killerBot && primaryEvent == funny::FunnyEvent::NormalKill && attacker->client &&
                 attacker->client->pers.multikills >= 2)
            primaryEvent = funny::FunnyEvent::Multikill;
        else if (killerBot && primaryEvent == funny::FunnyEvent::NormalKill &&
                 Distance(attacker->r.currentOrigin, victim->r.currentOrigin) >= 800.0f)
            primaryEvent = funny::FunnyEvent::FromDowntown;
        if (killerBot && attacker && attacker->health > 0) {
            const char* gestureContext = victimBot ? "bot_kill_bot" : "bot_kill_human";
            if (modes & funny::Gestures) {
                bool fakeDeath = false;
                if (g_parazitFunnyBotPlayDead.integer && g_playDead.integer) {
                    const int pdChance = FunnyApplyPersonalityChance(attackerSlot, g_parazitFunnyBotPlayDeadChance.integer);
                    fakeDeath = FunnyRoll(pdChance);
                }
                if (fakeDeath) {
                    if (!FunnyTryQueueGesture(attackerSlot, funny::Gesture::FakeDeath, gestureContext, 100)) {
                        ++funnyCounters.skipPlayDead;
                        FunnyLog(2, "BLOCK=PLAYDEAD BOT=%d REASON=queue_rejected CONTEXT=%s", attackerSlot, gestureContext);
                    }
                } else {
                    FunnyTryQueueGesture(attackerSlot, funny::Gesture::Dance, gestureContext);
                }
            } else if (modes & funny::CelebrationHop) {
                FunnyTryQueueHop(attackerSlot, gestureContext);
            }
            if (!victimBot) {
                FunnyTryPublicReaction(attackerSlot, victim, false, "bot_kill_human");
            } else {
                FunnyTryPublicReaction(attackerSlot, nullptr, false, "bot_kill_bot");
            }
        } else if (victimBot && !killerBot) {
            FunnyTryPublicReaction(victimSlot, attacker, true, "human_kill_bot");
        }
    } else if (victimBot) {
        const bool epicFail = (!FunnyPlaying(attacker) || attacker == victim) &&
            (mod == MOD_FALLING || mod == MOD_WATER || mod == MOD_LAVA || mod == MOD_SLIME);
        const funny::Emotion victimBefore = funnyRound.EmotionOf(victim->s.number);
        moment = funnyRound.OtherDeath(victim->s.number, epicFail,
            static_cast<std::uint32_t>(level.time));
        if (FunnyMemorySystemEnabled()) {
            ++funnyCounters.memoryUpdates;
            FunnyNoteEmotionShift(victim->s.number, victimBefore, epicFail ? "epic_fail" : "bot_death");
            FunnyLogMemory(victim->s.number, epicFail ? "epic_fail" : "bot_death", -1);
        }
        if (moment.reaction == funny::Reaction::EpicFail) ++funnyCounters.epicFails;
        speaker = victim->s.number;
        if (epicFail) primaryEvent = funny::FunnyEvent::EpicFail;
        else if (attacker && attacker != victim && attacker->client && OnSameTeam(attacker, victim))
            primaryEvent = funny::FunnyEvent::TeamKill;
        else if (FunnyExplosiveMod(mod))
            primaryEvent = funny::FunnyEvent::KarmaKill;
        else if (mod == MOD_SUICIDE) primaryEvent = funny::FunnyEvent::Suicide;
        else primaryEvent = funny::FunnyEvent::BotDeath;
    }
    FunnyLog(1, "EVENT=DEATH ENEMY=%d ATTACKER=%d KILLER_BOT=%d VICTIM=%d VICTIM_BOT=%d MOD=%d HEADSHOT=%d MOMENT=%s SPEAKER=%d PRIMARY_EVENT=%s",
        enemy ? 1 : 0, attacker ? attacker->s.number : -1, killerBot ? 1 : 0, victim->s.number,
        victimBot ? 1 : 0, mod, headshot ? 1 : 0, funny::ReactionName(moment.reaction), speaker,
        funny::EventCode(primaryEvent));
    if (speaker >= 0) {
        FunnyEmitEvent(primaryEvent, speaker, nullptr, "death");
        // Short conversations are independent, chance-limited follow-ups to any
        // enemy or bot death; artillery kills use the artillery conversation pool.
        const char* conversationContext =
            (primaryEvent == funny::FunnyEvent::ArtilleryKill || mod == MOD_ARTY) ? "artillery" : "death";
        if (!funnyConversation.active && FunnyHasHuman())
            FunnyTryStartConversation(speaker, conversationContext);
    }
    FunnyHumanOnCombat(attacker, victim, enemy, headshot);
}

void G_ParazitFunnyBotGrenadeHit(gentity_t* attacker, gentity_t* victim) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::Gestures) || !(modes & funny::LiveChat) ||
        cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE ||
        !FunnyIsBot(victim) || !FunnyPlaying(victim) || !FunnyPlaying(attacker) ||
        FunnyIsBot(attacker) || OnSameTeam(attacker, victim) || attacker == victim) return;
    ++funnyCounters.grenadePanics;
    FunnySetBotEmotion(victim->s.number, funny::Emotion::Scared, "grenade_panic");
    FunnyLog(1, "EVENT=GRENADE_PANIC BOT=%d ATTACKER=%d EMOTION=%s", victim->s.number, attacker->s.number,
        funny::EmotionName(funnyRound.EmotionOf(victim->s.number)));
    FunnyEmitEvent(funny::FunnyEvent::HandGrenadeKill, victim->s.number, attacker, "grenade_panic");
}
void G_ParazitFunnyBotRevive(gentity_t* medic, gentity_t* patient) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & (funny::Recap | funny::LiveChat | funny::Gestures)) ||
        cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE ||
        !FunnyPlaying(medic) || !FunnyPlaying(patient) || medic == patient ||
        !OnSameTeam(medic, patient) || patient->health <= 0) return;
    const bool medicBot = FunnyIsBot(medic), patientBot = FunnyIsBot(patient);
    if (!medicBot && !patientBot) return;
    ++funnyCounters.revives;
    const funny::Emotion medicBefore = funnyRound.EmotionOf(medic->s.number);
    const funny::Emotion patientBefore = funnyRound.EmotionOf(patient->s.number);
    const auto moment = funnyRound.Revive(medic->s.number, patient->s.number, medicBot, patientBot,
        static_cast<std::uint32_t>(level.time));
    if (FunnyMemorySystemEnabled()) {
        ++funnyCounters.memoryUpdates;
        FunnyNoteEmotionShift(medic->s.number, medicBefore, "revive_medic");
        FunnyNoteEmotionShift(patient->s.number, patientBefore, "revive_patient");
        FunnyLogMemory(medic->s.number, "revive_medic", patient->s.number);
        if (patientBot) FunnyLogMemory(patient->s.number, "revive_patient", medic->s.number);
    }
    FunnyLog(1, "EVENT=REVIVE MEDIC=%d MEDIC_BOT=%d PATIENT=%d PATIENT_BOT=%d SPEAKER=%d MOMENT=%s",
        medic->s.number, medicBot ? 1 : 0, patient->s.number, patientBot ? 1 : 0, moment.bot,
        funny::ReactionName(moment.reaction));
    if (medicBot != patientBot && (modes & funny::Gestures))
        FunnyTryQueueGesture(moment.bot, funny::Gesture::Salute, "revive");
    FunnyHumanOnRevive(medic, patient);
    if (!(modes & funny::LiveChat) || medicBot == patientBot) return;
    auto* teammate = medicBot ? patient : medic;
    FunnyEmitEvent(funny::FunnyEvent::MedicRevive, moment.bot, teammate, "revive");
}

void G_ParazitFunnyBotVoiceRequest(gentity_t* ent, const char* id) {
    if (!ent || !id || !FunnyPlaying(ent) || ent->health <= 0) return;
    if (cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE) return;
    const bool medic = !Q_stricmp(id, "Medic") || !Q_stricmp(id, "NeedMedic") ||
        !Q_stricmp(id, "SYS_NeedMedic");
    const bool ammo = !Q_stricmp(id, "NeedAmmo") || !Q_stricmp(id, "Ammo") ||
        !Q_stricmp(id, "SYS_NeedAmmo");
    if (!medic && !ammo) return;
    // Human support requests reach the verified deterministic reaction pool.
    // Requests are not support provided; real revives, healing and ammo pack
    // pickups are credited from their authoritative game hooks instead.
    FunnyHumanOnVoice(ent, medic);
    if (!FunnyIsBot(ent)) return;
    FunnySetBotEmotion(ent->s.number, medic ? funny::Emotion::Scared : funny::Emotion::Angry,
        medic ? "voice_medic" : "voice_ammo");
    FunnyEmitEvent(medic ? funny::FunnyEvent::MedicRequest : funny::FunnyEvent::AmmoRequest,
        ent->s.number, nullptr, medic ? "voice_medic" : "voice_ammo");
    if (!funnyConversation.active && FunnyHasHuman())
        FunnyTryStartConversation(ent->s.number, medic ? "medic" : "ammo");
}

void G_ParazitFunnyBotObjective(gentity_t* actor, int objectiveEvent, const char* context) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::LiveChat) || cvars::gameState.ivalue != GS_PLAYING ||
        level.match_pause != PAUSE_NONE) return;
    funny::FunnyEvent event;
    if (objectiveEvent == PARAZIT_FUNNY_OBJECTIVE_PICKUP)
        event = funny::FunnyEvent::ObjectivePickup;
    else if (objectiveEvent == PARAZIT_FUNNY_OBJECTIVE_CAPTURE)
        event = funny::FunnyEvent::ObjectiveCapture;
    else if (objectiveEvent == PARAZIT_FUNNY_OBJECTIVE_DESTROYED)
        event = funny::FunnyEvent::ObjectiveDestruction;
    else
        return;
    const int speaker = actor && FunnyIsBot(actor) && FunnyPlaying(actor) && actor->health > 0
        ? actor->s.number : FunnyRandomSpeakingBot();
    if (speaker < 0) return;
    FunnySetBotEmotion(speaker, funny::Emotion::Happy, "objective");
    FunnyEmitEvent(event, speaker, nullptr, context ? context : "objective");
    if (!funnyConversation.active && FunnyHasHuman())
        FunnyTryStartConversation(speaker, "objective");
    FunnyHumanOnObjective(actor);
    G_ParazitCompetitiveOnObjective(actor, objectiveEvent);
}

void G_ParazitAICommentatorDynamite(gentity_t* actor, int action) {
    auto cfg = FunnyAICommentatorConfig();
    const int slot = actor ? actor->s.number : -1;
    FunnyAIEmitCommentary(parazit::ai::OnCommentatorDynamite(aiCommentatorState, cfg, slot, action));
    if (action == 0 || action == 1) {
        parazit::ai::FunnyEventContext ctx;
        ctx.killerSlot = slot; ctx.objective = true; ctx.killerBot = actor && FunnyIsBot(actor);
        const auto lang = FunnyAILanguage(static_cast<unsigned>(level.time / 1000));
        const auto ev = parazit::ai::TryFunnyAIEvent(funnyAiEventState, FunnyAIEventConfig(), ctx,
            static_cast<std::uint32_t>(level.time), lang);
        if (ev.fired) FunnyAIAuxSend(ev.slot, FunnyAIDecorate(ev.slot, lang, ev.text, parazit::ai::ScopeTactical, true), "AI_EVENT");
    }
}
void G_ParazitFunnyBotInput(gentity_t* bot, usercmd_t& cmd) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!FunnyIsBot(bot)) return;
    auto& state = funnyRound.slots[bot->s.number];
    if (!(modes & (funny::CelebrationHop | funny::Gestures)) && !state.funnyFeign) return;
    if (!state.funnyFeign && !funnyRound.HasHop(bot->s.number) && state.gesture == funny::Gesture::None) return;
    auto& ps = bot->client->ps;
    if (!FunnyPlaying(bot) || bot->health <= 0 || (ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW))) {
        if (state.gesture != funny::Gesture::None || funnyRound.HasHop(bot->s.number) || state.funnyFeign)
            FunnyLog(2, "BLOCK=INPUT BOT_SLOT=%d REASON=not_alive_or_limbo HEALTH=%d FLAGS=%d",
                bot->s.number, bot->health, ps.pm_flags);
        funnyRound.CancelHop(bot->s.number);
        return;
    }
    const bool playing = cvars::gameState.ivalue == GS_PLAYING && level.match_pause == PAUSE_NONE;
    const bool idle = cmd.buttons == 0 && cmd.wbuttons == 0 && cmd.forwardmove == 0 &&
        cmd.rightmove == 0 && cmd.upmove == 0 && cmd.weapon == ps.weapon;
    if (state.funnyFeign) {
        if (!(ps.eFlags & EF_PLAYDEAD) && ps.pm_type != PM_PLAYDEAD) {
            state.funnyFeign = false;
            ++funnyCounters.playDeadExits;
            FunnyLog(1, "PLAYDEAD BOT_SLOT=%d STATUS=DEACTIVATED REASON=normalized", bot->s.number);
            return;
        }
        const std::uint32_t now = static_cast<std::uint32_t>(level.time);
        const bool timeUp = now - state.feignTime >= 650u;
        const bool hurt = static_cast<std::int64_t>(level.time) - bot->client->lasthurt_time < 2000;
        const bool enabled = (modes & funny::Gestures) && g_playDead.integer && g_parazitFunnyBotPlayDead.integer;
        if (playing && ps.pm_type == PM_NORMAL && (!enabled || timeUp || hurt)) {
            ps.pm_type = PM_PLAYDEAD;
            ++funnyCounters.playDeadExits;
            FunnyLog(1, "PLAYDEAD BOT_SLOT=%d STATUS=EXIT_REQUESTED REASON=%s", bot->s.number,
                !(modes & funny::Gestures) ? "mode_disabled" :
                !g_playDead.integer ? "g_playDead_disabled" : !g_parazitFunnyBotPlayDead.integer ? "funny_playdead_disabled" :
                timeUp ? "timeout" : "damage");
        } else if (playing && enabled && !timeUp && !hurt) {
            // Hold the bounded emote for its full 650 ms even while the
            // navigation layer keeps proposing movement. No combat input is
            // stored or replayed; Omni-Bot resumes normally on the next frame.
            cmd.buttons = 0;
            cmd.wbuttons = 0;
            cmd.forwardmove = 0;
            cmd.rightmove = 0;
            cmd.upmove = 0;
            cmd.weapon = ps.weapon;
        }
        return;
    }
    if (!playing || ps.pm_type != PM_NORMAL || (ps.pm_flags & PMF_TIME_LOCKPLAYER)) {
        if (state.gesture != funny::Gesture::None || funnyRound.HasHop(bot->s.number)) {
            ++funnyCounters.skipBusy;
            FunnyLog(2, "BLOCK=INPUT BOT_SLOT=%d REASON=not_normal PLAYING=%d PM_TYPE=%d PM_FLAGS=%d",
                bot->s.number, playing ? 1 : 0, ps.pm_type, ps.pm_flags);
            funnyRound.CancelHop(bot->s.number);
        }
        return;
    }
    const bool available = ps.groundEntityNum != ENTITYNUM_NONE &&
        !(ps.pm_flags & (PMF_DUCKED | PMF_LADDER)) && !(ps.eFlags & (EF_PRONE | EF_PLAYDEAD | EF_ZOOMING)) &&
        !BG_PlayerMounted(ps.eFlags) && !bot->active && bot->waterlevel == 0 &&
        !ps.powerups[PW_REDFLAG] && !ps.powerups[PW_BLUEFLAG] &&
        (cmd.buttons & BUTTON_ATTACK) == 0 && (cmd.wbuttons & WBUTTON_ATTACK2) == 0 &&
        static_cast<std::int64_t>(level.time) - bot->client->lasthurt_time >= 2000;
    if (state.gesture != funny::Gesture::None) {
        const auto gestureBefore = state.gesture;
        const std::uint32_t elapsed = static_cast<std::uint32_t>(level.time) - state.gestureTime;
        const bool gestureSafe = gestureBefore == funny::Gesture::FakeDeath
            ? (available && ps.weaponstate == WEAPON_READY)
            : available;
        const auto lastStep = state.lastStep;
        const auto step = funnyRound.TakeGesture(bot->s.number, level.time, gestureSafe);
        if (step != funny::GestureStep::None) {
            const bool newStep = step != lastStep;
            if (newStep) {
                ++funnyCounters.gestureSteps;
                FunnyLog(1, "ACTION=GESTURE BOT_SLOT=%d GESTURE=%s STEP=%s ELAPSED=%u",
                    bot->s.number, funny::GestureName(gestureBefore), funny::GestureStepName(step), elapsed);
            }
            switch (step) {
                case funny::GestureStep::LeanLeft: cmd.wbuttons |= WBUTTON_LEANLEFT; return;
                case funny::GestureStep::LeanRight: cmd.wbuttons |= WBUTTON_LEANRIGHT; return;
                case funny::GestureStep::Jump: cmd.upmove = 127; return;
                case funny::GestureStep::Crouch: cmd.upmove = -127; return;
                case funny::GestureStep::PlayDead:
                    ++funnyCounters.gestureCompleted;
                    if (g_parazitFunnyBotPlayDead.integer && g_playDead.integer && !G_IsPoisoned(bot)) {
                        G_PlayDead(bot);
                        state.funnyFeign = ps.pm_type == PM_PLAYDEAD;
                        state.feignTime = level.time;
                        if (state.funnyFeign) {
                            ++funnyCounters.playDeads;
                            funnyPlayDeadStamps[bot->s.number].Mark(static_cast<std::uint32_t>(level.time));
                            FunnyLog(1, "PLAYDEAD BOT_SLOT=%d STATUS=ACTIVATED", bot->s.number);
                            FunnyEmitEvent(funny::FunnyEvent::PlayDead, bot->s.number, nullptr, "playdead");
                        } else {
                            ++funnyCounters.skipPlayDead;
                            FunnyLog(2, "BLOCK=PLAYDEAD BOT_SLOT=%d REASON=entry_rejected", bot->s.number);
                        }
                    } else {
                        ++funnyCounters.skipPlayDead;
                        FunnyLog(2, "BLOCK=PLAYDEAD BOT_SLOT=%d REASON=%s", bot->s.number,
                            !g_playDead.integer ? "g_playDead_disabled" :
                            !g_parazitFunnyBotPlayDead.integer ? "funny_playdead_disabled" : "poisoned");
                    }
                    return;
                default: break;
            }
        }
        if (state.gesture != funny::Gesture::None) {
            if (!gestureSafe && !state.debugDeniedLogged) {
                state.debugDeniedLogged = true;
                ++funnyCounters.skipUnsafe;
                FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d GESTURE=%s REASON=unsafe ELAPSED=%u IDLE=%d WEAPONSTATE=%d GROUND=%d PM_FLAGS=%d EFLAGS=%d MOUNTED=%d ACTIVE=%d WATER=%d LASTHURT_AGE=%lld",
                    bot->s.number, funny::GestureName(gestureBefore), elapsed, idle ? 1 : 0,
                    ps.weaponstate, ps.groundEntityNum, ps.pm_flags, ps.eFlags,
                    BG_PlayerMounted(ps.eFlags) ? 1 : 0, bot->active ? 1 : 0, bot->waterlevel,
                    static_cast<long long>(level.time) - bot->client->lasthurt_time);
            }
            return;
        }
        if (elapsed > 2000) {
            ++funnyCounters.skipBusy;
            ++funnyCounters.skipInterval;
            FunnyLog(2, "BLOCK=GESTURE BOT_SLOT=%d GESTURE=%s REASON=expired ELAPSED=%u",
                bot->s.number, funny::GestureName(gestureBefore), elapsed);
        } else {
            ++funnyCounters.gestureCompleted;
            FunnyLog(1, "ACTION=GESTURE BOT_SLOT=%d GESTURE=%s STATUS=COMPLETE ELAPSED=%u",
                bot->s.number, funny::GestureName(gestureBefore), elapsed);
            if (gestureBefore == funny::Gesture::Dance)
                FunnyEmitEvent(funny::FunnyEvent::DanceMode, bot->s.number, nullptr, "dance");
        }
        return;
    }
    if (funnyRound.HasHop(bot->s.number)) {
        const std::uint32_t elapsed = static_cast<std::uint32_t>(level.time) - state.hopTime;
        const bool hopSafe = available && cmd.upmove <= 0;
        if (funnyRound.TakeHop(bot->s.number, level.time, hopSafe)) {
            cmd.upmove = 127;
            ++funnyCounters.hopExecuted;
            FunnyLog(1, "ACTION=HOP BOT_SLOT=%d STATUS=EXECUTED ELAPSED=%u", bot->s.number, elapsed);
            return;
        }
        if (!funnyRound.HasHop(bot->s.number)) {
            ++funnyCounters.skipBusy;
            ++funnyCounters.skipInterval;
            if (FunnyDebug() >= 2)
                FunnyLog(2, "BLOCK=HOP BOT_SLOT=%d REASON=expired ELAPSED=%u", bot->s.number, elapsed);
        } else if (!hopSafe && !state.debugDeniedLogged) {
            state.debugDeniedLogged = true;
            ++funnyCounters.skipUnsafe;
            FunnyLog(2, "BLOCK=HOP BOT_SLOT=%d REASON=unsafe ELAPSED=%u IDLE=%d WEAPONSTATE=%d GROUND=%d PM_FLAGS=%d EFLAGS=%d MOUNTED=%d ACTIVE=%d WATER=%d LASTHURT_AGE=%lld",
                bot->s.number, elapsed, idle ? 1 : 0, ps.weaponstate, ps.groundEntityNum,
                ps.pm_flags, ps.eFlags, BG_PlayerMounted(ps.eFlags) ? 1 : 0,
                bot->active ? 1 : 0, bot->waterlevel,
                static_cast<long long>(level.time) - bot->client->lasthurt_time);
        }
    }
}

bool FunnyHumanSystemEnabled(parazit::aihuman::System system) {
    using parazit::aihuman::System;
    switch (system) {
    case System::Personalities: return FunnyPersonalitySystemEnabled();
    case System::DynamicEmotions: return FunnyEmotionSystemEnabled();
    case System::MemoryRivalry: return FunnyMemorySystemEnabled();
    case System::NaturalConversation:
        return g_parazitFunnyBotConversation.integer != 0 && g_parazitAINaturalChat.integer != 0;
    case System::DynamicSound:
        return g_parazitAIDynamicSound.integer != 0 &&
            (funny::Modes(g_parazitFunnyBots.integer) & (funny::CustomSounds | funny::LiveChat)) != 0;
    case System::GameAssistant: return g_parazitAIAssistant.integer != 0;
    case System::HumanGameplay: return g_parazitAIHumanGameplay.integer != 0;
    case System::TacticalCommander: return g_parazitAITacticalCommander.integer != 0;
    case System::PlayerRecognition: return g_parazitAIRecognition.integer != 0;
    case System::ArgumentsDrama: return g_parazitAIArguments.integer != 0;
    case System::MatchCommentator: return g_parazitAICommentator.integer != 0;
    case System::IntermissionShow: return g_parazitAIIntermission.integer != 0;
    case System::HumanReactions: return g_parazitAIHumanReactions.integer != 0;
    case System::LearningAdaptation: return g_parazitAILearning.integer != 0;
    case System::DynamicChallenges: return g_parazitAIChallenges.integer != 0;
    case System::HumanHabits: return g_parazitAIHabits.integer != 0;
    case System::PersonalityEvolution: return g_parazitAIPersonalityEvolution.integer != 0;
    case System::PlayerProfile: return g_parazitAIProfile.integer != 0;
    case System::AdminControls: return g_parazitAIAdmin.integer != 0;
    case System::MatchStory: return g_parazitAIStory.integer != 0;
    default: return false;
    }
}
std::uint32_t FunnyHumanSystems() {
    std::uint32_t mask = 0;
    for (int i = 0; i < parazit::aihuman::SystemCount; ++i) {
        const auto system = static_cast<parazit::aihuman::System>(i);
        if (FunnyHumanSystemEnabled(system)) mask |= parazit::aihuman::Bit(system);
    }
    return mask;
}
void FunnyHumanRefresh() {
    const std::uint32_t mask = FunnyHumanSystems();
    if (!aiHuman.initialized || aiHuman.systems != mask) {
        if (!aiHuman.initialized) aiHuman.rng = static_cast<std::uint32_t>(level.time) ^ 0x41a7u;
        aiHuman.systems = mask;
        aiHuman.initialized = true;
        aiHuman.enabledCount = 0;
        for (int i = 0; i < parazit::aihuman::SystemCount; ++i)
            if (mask & (1u << i)) ++aiHuman.enabledCount;
    }
}
void FunnyHumanEnsureBots() {
    using parazit::aihuman::MaxSlots;
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS && i < MaxSlots; ++i) {
        if (!FunnyIsBot(&g_entities[i])) continue;
        parazit::aihuman::InitBot(aiHuman, i, static_cast<int>(FunnyPersonality(&g_entities[i])),
            static_cast<std::uint32_t>(level.time));
    }
}
int FunnyHumanSpeaker(int preferred) {
    using parazit::aihuman::MaxSlots;
    if (preferred >= 0 && preferred < level.maxclients && preferred < MAX_CLIENTS &&
        preferred < MaxSlots && FunnyCanSpeak(preferred) && FunnyIsBot(&g_entities[preferred]))
        return preferred;
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS && i < MaxSlots; ++i)
        if (FunnyCanSpeak(i) && FunnyIsBot(&g_entities[i])) return i;
    return -1;
}
std::uint32_t FunnyHumanCooldown(parazit::aihuman::System system) {
    using parazit::aihuman::System;
    switch (system) {
    case System::TacticalCommander: return 40000u;
    case System::MatchCommentator: return 12000u;
    case System::ArgumentsDrama: return 18000u;
    case System::HumanReactions: return 15000u;
    case System::NaturalConversation: return 14000u;
    case System::DynamicChallenges: return 16000u;
    case System::IntermissionShow: return 8000u;
    case System::MatchStory: return 8000u;
    case System::PlayerProfile: return 20000u;
    case System::PlayerRecognition: return 10000u;
    default: return 12000u;
    }
}
bool FunnyHumanSend(parazit::aihuman::System system, int preferredSlot, const std::string& text) {
    using parazit::aihuman::Enabled;
    if (!aiHuman.initialized || !Enabled(aiHuman, system) || text.empty() || text.size() > 230) return false;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    if (!parazit::aihuman::Ready(aiHuman, system, now, FunnyHumanCooldown(system))) return false;
    if (!FunnyHasHuman()) return false;
    if (!aiHumanGlobalStamp.Ready(now, 3000)) return false;
    if (FunnyMaxMessagesPerMinute() > 0 && FunnyMinuteQuotaRemaining(now) <= 0) return false;
    const int speaker = FunnyHumanSpeaker(preferredSlot);
    if (speaker < 0) return false;
    parazit::aihuman::Mark(aiHuman, system, now);
    aiHumanGlobalStamp.Mark(now);
    FunnyRecordMinute(now);
    ++aiHuman.bots[speaker].profile.chats;
    const auto lang = FunnyAILanguage(static_cast<unsigned>(level.time / 1000));
    std::string outText = text;
    if (g_parazitAIPersonalities.integer || g_parazitAIProfanityMode.integer > 0) {
        const int scopeBit = FunnyAIHumanScope(system);
        outText = FunnyAIDecorate(speaker, lang, outText, scopeBit, true);
    }
    if (outText.size() > 230) outText.resize(230);
    const std::string prefix = FunnyChatColorsEnabled() ? "^3[AI]^7 " : "[AI] ";
    FunnySendChat(speaker, outText, prefix, nullptr);
    FunnyLog(1, "AIHUMAN SYSTEM=%s SLOT=%d ENABLED=%d TEXT=\"%s\"",
        parazit::aihuman::SystemKey(system), speaker, aiHuman.enabledCount, outText.c_str());
    return true;
}
bool FunnyAIAuxSend(int slot, const std::string& text, const char* tag, bool priority) {
    if (text.empty() || text.size() > 230) return false;
    if (!FunnyHasHuman()) return false;
    const int speaker = FunnyHumanSpeaker(slot);
    if (speaker < 0) return false;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    // Events/commentary use their own 3 s delivery stamp so the always-busy
    // AIHuman systems cannot starve them; the shared minute quota still caps
    // total bot chat and the per-feature cooldowns prevent bursts.
    if (!funnyAuxGlobalStamp.Ready(now, 3000)) return false;
    if (!priority && FunnyMaxMessagesPerMinute() > 0 && FunnyMinuteQuotaRemaining(now) <= 0) return false;
    funnyAuxGlobalStamp.Mark(now);
    FunnyRecordMinute(now);
    ++aiHuman.bots[speaker].profile.chats;
    const std::string prefix = FunnyChatColorsEnabled() ? "^3[AI]^7 " : "[AI] ";
    FunnySendChat(speaker, text, prefix, nullptr);
    FunnyLog(1, "%s SLOT=%d TEXT=\"%s\"", tag, speaker, text.c_str());
    return true;
}
void FunnyAIEmitCommentary(const parazit::ai::Commentary& c) {
    if (!c.fire) return;
    auto cfg = FunnyAICommentatorConfig();
    if (!parazit::ai::CommentaryReady(aiCommentatorState, cfg, static_cast<std::uint32_t>(level.time))) return;
    const int speakerSlot = c.slot;
    const std::string name = (speakerSlot >= 0 && speakerSlot < MAX_CLIENTS && g_entities[speakerSlot].client)
        ? FunnyStripColors(g_entities[speakerSlot].client->pers.netname) : std::string();
    const auto lang = FunnyAILanguage(static_cast<unsigned>(level.time / 1000));
    std::string text = parazit::ai::CommentaryText(c.event, lang, name, c.value, c.value2);
    if (text.empty()) return;
    text = FunnyAIDecorate(speakerSlot, lang, text, FunnyAICommentaryScope(c.event), true);
    if (FunnyAIAuxSend(speakerSlot, text, "AI_COMMENTARY")) {
        parazit::ai::CommentaryMark(aiCommentatorState, cfg, static_cast<std::uint32_t>(level.time));
    }
}
void FunnyAIOnCombat(gentity_t* attacker, gentity_t* victim, bool enemy, bool headshot) {
    if (!attacker && !victim) return;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    const int a = attacker ? attacker->s.number : -1;
    const int v = victim ? victim->s.number : -1;
    const bool friendly = !enemy && attacker && victim && attacker != victim && OnSameTeam(attacker, victim);
    const bool killerBot = attacker && FunnyIsBot(attacker);
    const bool victimBot = victim && FunnyIsBot(victim);
    const bool rival = enemy && a >= 0 && v >= 0 && funnyRound.IsRival(a, v);
    const int victimPersonality = victimBot ? static_cast<int>(FunnyPersonality(victim)) : -1;
    const int killerPersonality = killerBot ? static_cast<int>(FunnyPersonality(attacker)) : -1;
    const auto lang = FunnyAILanguage(static_cast<unsigned>(level.time / 1000));
    if (funnyAiEventState.rng == 0) funnyAiEventState.rng = 0x41c64e6du;
    parazit::ai::FunnyEventContext ctx;
    ctx.killerSlot = a; ctx.victimSlot = v; ctx.headshot = headshot; ctx.revenge = rival;
    ctx.friendlyFire = friendly; ctx.botVictim = victimBot; ctx.killerBot = killerBot;
    ctx.victimFunnyPersonality = victimPersonality; ctx.killerFunnyPersonality = killerPersonality;
    ctx.streak = (v >= 0 && v < parazit::ai::CommentatorMaxSlots)
        ? aiCommentatorState.slots[static_cast<std::size_t>(v)].streak : 0;
    const auto eventCfg = FunnyAIEventConfig();
    auto ev = parazit::ai::TryFunnyAIEvent(funnyAiEventState, eventCfg, ctx, now, lang);
    if (ev.fired) {
        const int scope = ev.event == parazit::ai::FunnyAIEvent::Celebration
            ? parazit::ai::ScopeTactical : parazit::ai::ScopeReactions;
        const std::string text = FunnyAIDecorate(ev.slot, lang, ev.text, scope, true);
        const int speaker = FunnyHumanSpeaker(ev.slot);
        if (FunnyAIAuxSend(ev.slot, text, "AI_EVENT")) {
            if (FunnyDebug() >= 1)
                FunnyLog(1, "AI_EVENT NAME=%s ENABLED=%d TEXT=\"%s\"",
                    parazit::ai::FunnyAIEventName(ev.event), 1, text.c_str());
            if (ev.soundHint && eventCfg.enabled[static_cast<int>(parazit::ai::FunnyAIEvent::SoundReaction)] &&
                g_parazitFunnyBotSounds.integer && speaker >= 0)
                FunnyTryPublicReaction(speaker, attacker && !killerBot ? attacker : nullptr, false, "ai_event");
        }
    }
    auto ccfg = FunnyAICommentatorConfig();
    parazit::ai::CommentaryTrackScore(aiCommentatorState, level.teamScores[TEAM_ALLIES], level.teamScores[TEAM_AXIS]);
    parazit::ai::Commentary c;
    if (friendly) {
        c = parazit::ai::OnCommentatorFriendlyFire(aiCommentatorState, ccfg, a);
    } else {
        c = parazit::ai::OnCommentatorKill(aiCommentatorState, ccfg, a, v, killerBot, headshot, rival,
            victimPersonality, now);
    }
    FunnyAIEmitCommentary(c);
}
void FunnyAIOnObjective(gentity_t* actor) {
    const int slot = actor ? actor->s.number : -1;
    const bool bot = actor && FunnyIsBot(actor);
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    const auto lang = FunnyAILanguage(static_cast<unsigned>(level.time / 1000));
    parazit::ai::FunnyEventContext ctx;
    ctx.killerSlot = slot; ctx.victimSlot = slot; ctx.objective = true; ctx.killerBot = bot; ctx.botVictim = bot;
    auto ev = parazit::ai::TryFunnyAIEvent(funnyAiEventState, FunnyAIEventConfig(), ctx, now, lang);
    if (ev.fired) {
        const std::string text = FunnyAIDecorate(ev.slot, lang, ev.text, parazit::ai::ScopeTactical, true);
        FunnyAIAuxSend(ev.slot, text, "AI_EVENT");
    }
    auto ccfg = FunnyAICommentatorConfig();
    parazit::ai::CommentaryTrackScore(aiCommentatorState, level.teamScores[TEAM_ALLIES], level.teamScores[TEAM_AXIS]);
    FunnyAIEmitCommentary(parazit::ai::OnCommentatorObjective(aiCommentatorState, ccfg, slot, true));
}

std::string FunnyHumanCommanderText(int slot, parazit::aihuman::Lang lang) {
    char info[MAX_STRING_CHARS] = {}, status[MAX_STRING_CHARS] = {};
    trap_GetConfigstring(CS_MULTI_INFO, info, sizeof(info));
    trap_GetConfigstring(CS_MULTI_OBJECTIVE, status, sizeof(status));
    int team = TEAM_SPECTATOR;
    if (slot >= 0 && slot < level.maxclients && g_entities[slot].client)
        team = g_entities[slot].client->sess.sessionTeam;
    const int count = ParazitObjectiveCount(Info_ValueForKey(info, "numobjectives"), MAX_OBJECTIVES);
    int known = 0, complete = 0;
    if (team == TEAM_AXIS || team == TEAM_ALLIES) {
        for (int i = 1; i <= count; ++i) {
            char key[4];
            Com_sprintf(key, sizeof(key), "%c%d", team == TEAM_AXIS ? 'x' : 'a', i);
            const auto value = ParazitParseObjectiveState(Info_ValueForKey(status, key));
            if (value != ParazitObjectiveState::Unknown) ++known;
            if (value == ParazitObjectiveState::Complete) ++complete;
        }
    }
    return parazit::aihuman::CommanderText(lang, complete, count, known > 0);
}
void FunnyHumanOutcome(const parazit::aihuman::Outcome& outcome, const char* context) {
    using parazit::aihuman::System;
    if (!aiHuman.initialized) return;
    const auto lang = parazit::aihuman::PickLang(g_parazitFunnyBotLanguage.integer,
        static_cast<unsigned int>(level.time / 1000));
    const uint32_t bits = outcome.suggest & aiHuman.systems;
    // Completion is highest priority, then objective guidance and one
    // contextual reaction. The shared 3 s global stamp prevents chat bursts.
    if (outcome.challengeCompleted && (bits & parazit::aihuman::Bit(System::DynamicChallenges))) {
        if (FunnyHumanSend(System::DynamicChallenges, outcome.slot, parazit::aihuman::ChallengeCompleteText(aiHuman, lang))) return;
    }
    if (bits & parazit::aihuman::Bit(System::TacticalCommander))
        if (FunnyHumanSend(System::TacticalCommander, outcome.slot, FunnyHumanCommanderText(outcome.slot, lang))) return;
    if (bits & parazit::aihuman::Bit(System::MatchCommentator))
        if (FunnyHumanSend(System::MatchCommentator, outcome.slot, parazit::aihuman::CommentatorText(lang, outcome.variant))) return;
    if (bits & parazit::aihuman::Bit(System::HumanReactions))
        if (FunnyHumanSend(System::HumanReactions, outcome.slot, parazit::aihuman::ReactionText(lang, outcome.variant))) return;
    if (bits & parazit::aihuman::Bit(System::ArgumentsDrama))
        if (FunnyHumanSend(System::ArgumentsDrama, outcome.slot, parazit::aihuman::DramaText(lang, outcome.variant))) return;
    if (bits & parazit::aihuman::Bit(System::MemoryRivalry))
        if (FunnyHumanSend(System::MemoryRivalry, outcome.slot, parazit::aihuman::DramaText(lang, outcome.variant + 1))) return;
    if (bits & parazit::aihuman::Bit(System::NaturalConversation))
        if (FunnyHumanSend(System::NaturalConversation, outcome.slot, parazit::aihuman::NaturalText(lang, outcome.variant))) return;
    if (bits & parazit::aihuman::Bit(System::PlayerProfile))
        FunnyHumanSend(System::PlayerProfile, outcome.slot, parazit::aihuman::ProfileText(aiHuman, outcome.slot, lang));
    (void)context;
}
void FunnyHumanTick() {
    using parazit::aihuman::System;
    FunnyHumanRefresh();
    FunnyHumanEnsureBots();
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    if (aiHuman.storyReady && !aiHuman.storyShown && FunnyHasHuman()) {
        const auto lang = parazit::aihuman::PickLang(g_parazitFunnyBotLanguage.integer, now / 1000);
        const int speaker = FunnyHumanSpeaker(-1);
        if (speaker >= 0) {
            if (!aiHuman.intermissionShown &&
                FunnyHumanSend(System::IntermissionShow, speaker, parazit::aihuman::ProfileText(aiHuman, speaker, lang)))
                aiHuman.intermissionShown = true;
            if (aiHuman.intermissionShown &&
                FunnyHumanSend(System::MatchStory, speaker, parazit::aihuman::StoryText(aiHuman, lang)))
                aiHuman.storyShown = true;
        }
    }
    if (cvars::gameState.ivalue == GS_PLAYING && level.match_pause == PAUSE_NONE && FunnyHasHuman() &&
        parazit::aihuman::Enabled(aiHuman, System::DynamicChallenges) &&
        parazit::aihuman::Ready(aiHuman, System::DynamicChallenges, now, 16000u) &&
        aiHumanGlobalStamp.Ready(now, 3000)) {
        if (!aiHuman.challenge.active && parazit::aihuman::StartChallenge(aiHuman, now)) {
            const auto lang = parazit::aihuman::PickLang(g_parazitFunnyBotLanguage.integer, now / 1000);
            const int speaker = FunnyHumanSpeaker(aiHuman.challenge.speaker);
            if (speaker >= 0)
                FunnyHumanSend(System::DynamicChallenges, speaker, parazit::aihuman::ChallengeText(aiHuman, lang));
        }
    }
    if (cvars::gameState.ivalue == GS_PLAYING && FunnyHasHuman() && g_parazitAICommentator.integer) {
        const int elapsed = (level.time - level.startTime) / 1000;
        const int limitSeconds = g_timelimit.integer * 60;
        const int timeLeft = limitSeconds > 0 && limitSeconds > elapsed ? limitSeconds - elapsed : 0;
        auto ccfg = FunnyAICommentatorConfig();
        parazit::ai::CommentaryTrackScore(aiCommentatorState, level.teamScores[TEAM_ALLIES], level.teamScores[TEAM_AXIS]);
        FunnyAIEmitCommentary(parazit::ai::OnCommentatorComeback(aiCommentatorState, ccfg,
            level.teamScores[TEAM_ALLIES], level.teamScores[TEAM_AXIS], timeLeft));
    }
    if (cvars::gameState.ivalue == GS_INTERMISSION && FunnyHasHuman() && g_parazitAICommentator.integer) {
        auto ccfg = FunnyAICommentatorConfig();
        const auto c = parazit::ai::OnCommentatorIntermission(aiCommentatorState, ccfg,
            level.teamScores[TEAM_ALLIES], level.teamScores[TEAM_AXIS], now);
        if (c.fire) {
            const int speakerSlot = c.slot;
            const std::string name = (speakerSlot >= 0 && speakerSlot < MAX_CLIENTS && g_entities[speakerSlot].client)
                ? FunnyStripColors(g_entities[speakerSlot].client->pers.netname) : std::string();
            const auto lang = FunnyAILanguage(static_cast<unsigned>(level.time / 1000));
            std::string text = parazit::ai::CommentaryText(c.event, lang, name, c.value, c.value2);
            if (!text.empty()) {
                text = FunnyAIDecorate(speakerSlot, lang, text, FunnyAICommentaryScope(c.event), true);
                if (FunnyAIAuxSend(speakerSlot, text, "AI_COMMENTARY", true))
                    parazit::ai::CommitCommentatorIntermission(aiCommentatorState, ccfg, c, now);
            }
        }
    }
    if (cvars::gameState.ivalue == GS_PLAYING && level.match_pause == PAUSE_NONE && FunnyHasHuman() &&
        parazit::aihuman::Enabled(aiHuman, System::TacticalCommander) &&
        parazit::aihuman::Ready(aiHuman, System::TacticalCommander, now, 40000u)) {
        const int speaker = FunnyHumanSpeaker(-1);
        if (speaker >= 0) {
            const auto lang = parazit::aihuman::PickLang(g_parazitFunnyBotLanguage.integer, now / 1000);
            FunnyHumanSend(System::TacticalCommander, speaker, FunnyHumanCommanderText(speaker, lang));
        }
    }
    (void)aiHumanChallengeStamp;
}
void G_ParazitAIHumanClientConnect(int slot, bool bot) {
    if (bot || slot < 0 || slot >= MAX_CLIENTS) return;
    FunnyHumanRefresh();
    if (!parazit::aihuman::Enabled(aiHuman, parazit::aihuman::System::PlayerRecognition)) return;
    const auto outcome = parazit::aihuman::OnHumanConnect(aiHuman, slot, static_cast<std::uint32_t>(level.time));
    const auto lang = parazit::aihuman::PickLang(g_parazitFunnyBotLanguage.integer,
        static_cast<unsigned int>(level.time / 1000));
    FunnyHumanSend(parazit::aihuman::System::PlayerRecognition, -1,
        parazit::aihuman::RecognitionText(lang, outcome.variant != 0));
}
void FunnyHumanStartMap(int seed) {
    aiHuman.systems = FunnyHumanSystems();
    parazit::aihuman::StartMap(aiHuman, static_cast<std::uint32_t>(seed) ^ 0x5a17u, aiHuman.systems);
    aiHumanGlobalStamp = funny::Stamp{};
    FunnyHumanEnsureBots();
}
void FunnyHumanClearAll() {
    const std::uint32_t systems = FunnyHumanSystems();
    parazit::aihuman::ResetAll(aiHuman);
    aiHuman.systems = systems;
    aiHuman.enabledCount = 0;
    for (int i = 0; i < parazit::aihuman::SystemCount; ++i)
        if (systems & (1u << i)) ++aiHuman.enabledCount;
    aiHumanGlobalStamp = funny::Stamp{};
}
void FunnyHumanResetSlot(int slot) {
    parazit::aihuman::ResetSlot(aiHuman, slot);
}
void FunnyHumanOnCombat(gentity_t* attacker, gentity_t* victim, bool enemy, bool headshot) {
    if (!aiHuman.initialized && !FunnyHumanSystems()) return;
    FunnyHumanRefresh();
    FunnyHumanEnsureBots();
    const bool killerBot = attacker && FunnyIsBot(attacker);
    const bool victimBot = victim && FunnyIsBot(victim);
    if (!killerBot && !victimBot) return;
    const int a = attacker ? attacker->s.number : -1;
    const int v = victim ? victim->s.number : -1;
    parazit::aihuman::Outcome out;
    if (enemy) {
        const bool rival = a >= 0 && v >= 0 && funnyRound.IsRival(a, v);
        out = parazit::aihuman::OnKill(aiHuman, a, v, killerBot, victimBot, rival, headshot,
            static_cast<std::uint32_t>(level.time));
    } else {
        out = parazit::aihuman::OnDeath(aiHuman, v, victimBot, static_cast<std::uint32_t>(level.time));
    }
    FunnyHumanOutcome(out, enemy ? "combat" : "death");
    FunnyAIOnCombat(attacker, victim, enemy, headshot);
}
void FunnyHumanOnRevive(gentity_t* medic, gentity_t* patient) {
    if (!FunnyHumanSystems()) return;
    FunnyHumanRefresh();
    FunnyHumanEnsureBots();
    const int m = medic ? medic->s.number : -1;
    const int p = patient ? patient->s.number : -1;
    const auto out = parazit::aihuman::OnRevive(aiHuman, m, p, medic && FunnyIsBot(medic),
        static_cast<std::uint32_t>(level.time));
    FunnyHumanOutcome(out, "revive");
}
void FunnyHumanOnVoice(gentity_t* ent, bool medicRequest) {
    if (!FunnyHumanSystems() || !ent) return;
    FunnyHumanRefresh();
    FunnyHumanEnsureBots();
    const auto out = parazit::aihuman::OnVoiceRequest(aiHuman, ent->s.number, medicRequest,
        FunnyIsBot(ent), static_cast<std::uint32_t>(level.time));
    FunnyHumanOutcome(out, medicRequest ? "voice_medic" : "voice_ammo");
}
void FunnyHumanOnObjective(gentity_t* actor) {
    if (!FunnyHumanSystems()) return;
    FunnyHumanRefresh();
    FunnyHumanEnsureBots();
    const int slot = actor ? actor->s.number : -1;
    const auto out = parazit::aihuman::OnObjective(aiHuman, slot, actor && FunnyIsBot(actor),
        static_cast<std::uint32_t>(level.time));
    FunnyHumanOutcome(out, "objective");
    FunnyAIOnObjective(actor);
}
void FunnyHumanOnRoundEnd(int winningTeam) {
    if (!FunnyHumanSystems()) return;
    FunnyHumanRefresh();
    FunnyHumanEnsureBots();
    const auto out = parazit::aihuman::OnRoundEnd(aiHuman, winningTeam,
        static_cast<std::uint32_t>(level.time));
    FunnyHumanOutcome(out, "round_end");
    parazit::ai::CommentaryTrackScore(aiCommentatorState, level.teamScores[TEAM_ALLIES], level.teamScores[TEAM_AXIS]);
    aiCommentatorState.potmSlot = -1;
    aiCommentatorState.potmDone = false;
    aiCommentatorState.summaryDone = false;
    aiCommentatorState.resultDone = false;
}
void G_ParazitAIHumanResetProfiles() {
    FunnyHumanClearAll();
    G_Printf("PARAZIT AIHuman profiles reset; systems=%u\n", aiHuman.systems);
}
void G_ParazitAIHumanStatus() {
    if (!aiHuman.initialized) FunnyHumanRefresh();
    if (!aiHuman.initialized) return;
    G_Printf("AIHuman version=4.1.1 mask=%u enabled=%d/%d kills=%d deaths=%d revives=%d objectives=%d support=%d challenge_kind=%d challenge_progress=%d/%d challenge_active=%d story_ready=%d story_shown=%d\n",
        aiHuman.systems, aiHuman.enabledCount, parazit::aihuman::SystemCount, aiHuman.totalKills,
        aiHuman.totalDeaths, aiHuman.totalRevives, aiHuman.totalObjectives, aiHuman.totalSupport,
        aiHuman.challenge.kind, aiHuman.challenge.progress, aiHuman.challenge.target,
        aiHuman.challenge.active ? 1 : 0, aiHuman.storyReady ? 1 : 0, aiHuman.storyShown ? 1 : 0);
    char counters[600]; counters[0] = '\0';
    for (int i = 0; i < parazit::aihuman::SystemCount && i < 20; ++i) {
        const auto system = static_cast<parazit::aihuman::System>(i);
        if (!(aiHuman.systems & (1u << i))) continue;
        char item[64];
        Com_sprintf(item, sizeof(item), "%s%s=%u", counters[0] ? " " : "",
            parazit::aihuman::SystemKey(system), aiHuman.emitCount[static_cast<std::size_t>(i)]);
        if (std::strlen(counters) + std::strlen(item) < sizeof(counters)) std::strcat(counters, item);
    }
    G_Printf("AIHuman emits: %s\n", counters[0] ? counters : "none");
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS && i < parazit::aihuman::MaxSlots; ++i) {
        if (!FunnyIsBot(&g_entities[i]) || !aiHuman.bots[i].initialized) continue;
        const auto& bot = aiHuman.bots[i];
        G_Printf("AIHuman profile slot=%d kills=%d deaths=%d revives=%d objectives=%d ammo=%d medic=%d chats=%d rounds=%d evolution=%d adaptation=%d aggression=%d sociability=%d caution=%d loyalty=%d humor=%d focus=%d\n",
            i, bot.profile.kills, bot.profile.deaths, bot.profile.revives, bot.profile.objectives,
            bot.profile.ammo, bot.profile.medic, bot.profile.chats, bot.profile.rounds,
            bot.evolutionSteps, bot.adaptationSteps, bot.traits.aggression, bot.traits.sociability,
            bot.traits.caution, bot.traits.loyalty, bot.traits.humor, bot.traits.focus);
    }
}

void G_ParazitFunnyBotRecap() {
    funnyConversation = FunnyConversationState{};
    const bool recapEnabled = (funny::Modes(g_parazitFunnyBots.integer) & funny::Recap) != 0;
    const auto moment = funnyRound.Finish(recapEnabled, FunnyCanSpeak);
    if (moment.reaction == funny::Reaction::None || !FunnyHasHuman()) {
        if (FunnyDebug() >= 1)
            FunnyLog(1, "RECAP=NONE ENABLED=%d HUMAN=%d", recapEnabled ? 1 : 0, FunnyHasHuman() ? 1 : 0);
        return;
    }
    if (funny::ClampLanguage(g_parazitFunnyBotLanguage.integer) == 0) {
        ++funnyCounters.skipLanguage;
        FunnyLog(2, "BLOCK=RECAP BOT=%d REASON=language_disabled", moment.bot);
        return;
    }
    if (!FunnyCanSpeak(moment.bot)) return;
    const auto event = FunnyEventForReaction(moment.reaction);
    int forcedTier = -1;
    if (g_parazitAIProfanityMode.integer > 0 &&
        parazit::ai::ScopeEnabled(g_parazitAIProfanityScope.integer, parazit::ai::ScopeIntermission))
        forcedTier = static_cast<int>(FunnyAITierFor(parazit::ai::ScopeIntermission));
    const auto selection = funnySelector.Select(event, g_parazitFunnyBotLanguage.integer,
        g_parazitFunnyBotProfanity.integer, g_parazitFunnyBotProfanityChance.integer,
        g_parazitFunnyBotRotation.integer, g_parazitFunnyBotNoRepeat.integer,
        FunnyPersonality(&g_entities[moment.bot]), FunnyPersonalitySystemEnabled(),
        funnyRound.EmotionOf(moment.bot), FunnyEmotionSystemEnabled(), forcedTier);
    if (!selection.message) return;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    FunnyRecordMinute(now);
    ++funnyCounters.recaps;
    ++funnyCounters.messages;
    ++funnyEventCounts[static_cast<std::size_t>(event)];
    ++funnyLanguageCounts[static_cast<std::size_t>(selection.message->language) - 1];
    ++funnyProfanityCounts[static_cast<std::size_t>(selection.message->profanity)];
    const std::string prefix = FunnyChatColorsEnabled() ? "^3[Bot Moment]^7 " : "[Bot Moment] ";
    FunnySendChat(moment.bot, selection.message->text, prefix, nullptr);
    FunnyPersistState();
    FunnyLog(1, "BOT=\"%s\" PERSONALITY=%s EVENT=INTERMISSION_RECAP LANG=%s MESSAGE_ID=%s PROFANITY=%s ROTATION=%s DUPLICATE=%s MESSAGE=\"%s\"",
        FunnyDisplayedName(moment.bot).c_str(), FunnyPersonalityTextForLog(moment.bot),
        funny::LanguageCode(selection.message->language), selection.message->code.c_str(),
        funny::ProfanityName(selection.message->profanity), selection.rotationActive ? "OK" : "OFF",
        selection.duplicate ? "YES" : "NO", selection.message->text);
}

void G_ParazitFunnyBotRoundEnd(int winningTeam) {
    if (!(funny::Modes(g_parazitFunnyBots.integer) & funny::LiveChat)) {
        funnyConversation = FunnyConversationState{};
        return;
    }
    if (!FunnyHasHuman()) {
        funnyConversation = FunnyConversationState{};
        return;
    }
    funnyConversation = FunnyConversationState{};
    const int winnerBot = FunnyRandomSpeakingBot(-1, -1, winningTeam);
    const int loserTeam = winningTeam == TEAM_AXIS ? TEAM_ALLIES : (winningTeam == TEAM_ALLIES ? TEAM_AXIS : -1);
    const int loserBot = loserTeam >= 0 ? FunnyRandomSpeakingBot(-1, -1, loserTeam) : -1;
    const int anyBot = FunnyRandomSpeakingBot();
    ++funnyCounters.roundEvents;
    funnyMapEnded = true;
    funnyMapEndNextTry = static_cast<std::uint32_t>(level.time) + 4000u;
    if (winnerBot >= 0) FunnyEmitEvent(funny::FunnyEvent::Victory, winnerBot, nullptr, "round_end", true, true);
    if (loserBot >= 0) FunnyEmitEvent(funny::FunnyEvent::Defeat, loserBot, nullptr, "round_end", true, true);
    if (anyBot >= 0) FunnyEmitEvent(funny::FunnyEvent::Intermission, anyBot, nullptr, "intermission", true, true);
    FunnyHumanOnRoundEnd(winningTeam);
    FunnyLog(1, "EVENT=ROUND_END WINNING_TEAM=%d WINNER_BOT=%d LOSER_BOT=%d", winningTeam, winnerBot, loserBot);
}

void G_ParazitFunnyBotTick() {
    FunnyTickConversation();
    FunnyHumanTick();
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    extern vmCvar_t g_parazitAIChat;
    extern vmCvar_t g_parazitFunnyBotAIChat;
    static int funnyAiNextTime = 0;
    // Optional AI-generated Funny Bot chat: ambient priority, one pending
    // request per interval, sanitized plain chat only, deterministic fallback.
    for (auto& reply : parazit::assistant::PollBotChat()) {
        if (reply.slot < 0 || reply.slot >= MAX_CLIENTS || !FunnyCanSpeak(reply.slot)) continue;
        const int now = level.time;
        // Ambient generation is already bounded to one request per 18 s. Deliver
        // its sanitized reply even when deterministic bot chat used the global
        // stamp or minute quota meanwhile; otherwise the request was wasted.
        std::string outText = reply.text;
        if (outText.size() > 118) outText.resize(118);
        const auto convLang = FunnyAILanguage(static_cast<unsigned>(level.time / 18000));
        if (g_parazitAIPersonalities.integer) {
            const auto persona = FunnyAIPersonaForSlot(reply.slot, static_cast<unsigned>(level.time / 18000));
            outText = parazit::ai::ApplyStyle(outText, static_cast<int>(parazit::ai::StyleForPersona(persona)), convLang);
        }
        if (g_parazitAIProfanityMode.integer > 0) {
            const auto tier = FunnyAITierFor(parazit::ai::ScopeConversations);
            if (tier != parazit::ai::ProfanityTier::Clean)
                outText = parazit::ai::ApplyProfanity(outText, convLang, tier, funnySelector.Next());
        }
        FunnySendChat(reply.slot, outText, std::string(), nullptr);
        funnyRound.slots[reply.slot].chat.Mark(static_cast<std::uint32_t>(now));
        funnyGlobalActionStamp.Mark(static_cast<std::uint32_t>(now));
        FunnyRecordMinute(static_cast<std::uint32_t>(now));
        ++funnyCounters.chats;
        ++funnyCounters.messages;
        FunnyLog(1, "AI_CHAT BOT=%d TEXT=\"%s\"", reply.slot, outText.c_str());
    }
    if (g_parazitFunnyBotAIChat.integer && g_parazitAIAssistant.integer == 2 && g_parazitAIChat.integer &&
        (modes & funny::LiveChat) && g_parazitFunnyBotLanguage.integer != 0 &&
        cvars::gameState.ivalue == GS_PLAYING && level.match_pause == PAUSE_NONE &&
        FunnyHasHuman() && FunnyCountPlayingBots() >= 2 && level.time >= funnyAiNextTime &&
        !parazit::assistant::PlayerRecentlyActive(15000) &&
        !(g_parazitAILoadProtection.integer && g_parazitAICommentatorLive.integer && aiHumanGlobalStamp.time &&
          static_cast<std::uint32_t>(level.time) - aiHumanGlobalStamp.time < 3000u)) {
        funnyAiNextTime = level.time + 18000;
        const int bot = FunnyRandomSpeakingBot();
        if (bot >= 0 && FunnyCanSpeak(bot)) {
            static const char* contexts[] = {
                "after scoring a kill", "after dying in battle", "planning a tactic with teammates",
                "arguing with a rival", "telling a quick joke", "warning about the objective"
            };
            const unsigned variant = static_cast<unsigned>(level.time / 18000);
            const char* languageName = funny::LanguagePromptName(g_parazitFunnyBotLanguage.integer, variant);
            const char* context = contexts[variant % 6];
            if (languageName && *languageName) {
                std::string prompt = "You are WW2 game bot " + FunnyDisplayedName(bot) + " (" + context + "). " +
                    "One short chat line in " + languageName + ", max 12 words, ASCII, no commands or quotes.";
                if (g_parazitAIPersonalities.integer) {
                    const auto persona = FunnyAIPersonaForSlot(bot, variant);
                    prompt += " Persona: ";
                    prompt += parazit::ai::PersonaName(persona);
                    prompt += ".";
                }
                if (g_parazitAIProfanityMode.integer > 0) {
                    const auto tier = FunnyAITierFor(parazit::ai::ScopeConversations);
                    prompt += " ";
                    prompt += parazit::ai::ProfanityPrompt(FunnyAILanguage(variant), tier);
                }
                parazit::assistant::SubmitBotChat(bot, prompt);
            }
        }
    }
    if (funnyMapEnded && cvars::gameState.ivalue == GS_INTERMISSION &&
        static_cast<std::uint32_t>(level.time) >= funnyMapEndNextTry) {
        if (!(modes & funny::LiveChat)) {
            funnyMapEnded = false;
        } else if (!FunnyHasHuman()) {
            funnyMapEnded = false;
        } else {
            const int bot = FunnyRandomSpeakingBot();
            if (bot >= 0 && FunnyEmitEvent(funny::FunnyEvent::MapEnd, bot, nullptr, "map_end", true, true)) {
                funnyMapEnded = false;
            } else {
                funnyMapEndNextTry = static_cast<std::uint32_t>(level.time) + 5000u;
            }
        }
    }
    if (!funnyMapStartSent && modes && (modes & funny::LiveChat) &&
        cvars::gameState.ivalue == GS_PLAYING && level.match_pause == PAUSE_NONE &&
        level.time - level.startTime >= 5000 &&
        FunnyCountPlayingBots() >= 2 && FunnyHasHuman()) {
        const int bot = FunnyRandomSpeakingBot();
        if (bot >= 0 && FunnyEmitEvent(funny::FunnyEvent::MapStart, bot, nullptr, "map_start", true, false)) {
            funnyMapStartSent = true;
        }
    }
    if (funnyConversation.active) {
        for (int i = 0; i < 2; ++i) {
            const int slot = funnyConversation.speaker[i];
            if (slot < 0 || slot >= MAX_CLIENTS || !FunnyCanSpeak(slot)) {
                FunnyConversationCancel("speaker_unavailable");
                break;
            }
        }
    }
}

void G_ParazitFunnyBotStatus() {
    const int rawFlags = g_parazitFunnyBots.integer;
    const int modes = funny::Modes(rawFlags);
    const int rawChance = g_parazitFunnyBotChance.integer;
    const int effectiveChance = funny::Chance(rawChance);
    const int rawInterval = g_parazitFunnyBotInterval.integer;
    const int effectiveInterval = funny::Interval(rawInterval);
    int axisBots = 0, alliedBots = 0, aliveBots = 0, humans = 0, bots = 0;
    const int playingBots = FunnyCountPlayingBots(&axisBots, &alliedBots, &aliveBots);
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
        const auto* ent = &g_entities[i];
        if (!FunnyClient(ent)) continue;
        if (FunnyIsBot(ent)) ++bots; else ++humans;
    }
    G_Printf("FunnyBot version=4.1.1 flags=%d modes=%d recap=%d live_chat=%d hop=%d personalities=%d gestures=%d custom_sounds=%d\n",
        rawFlags, modes, (modes & funny::Recap) ? 1 : 0, (modes & funny::LiveChat) ? 1 : 0,
        (modes & funny::CelebrationHop) ? 1 : 0, (modes & funny::Personalities) ? 1 : 0,
        (modes & funny::Gestures) ? 1 : 0, (modes & funny::CustomSounds) ? 1 : 0);
    G_Printf("FunnyBot tuning: chance=%d/%d interval=%d/%d per_bot global_interval=%d max_per_minute=%d debug=%d play_dead=%d funny_playdead=%d/%d command=%d/%d/%d sound=%d/%d/%d conversation=%d/%d/%d personality=%d memory=%d emotions=%d names=%d colors=%d\n",
        rawChance, effectiveChance, rawInterval, effectiveInterval, FunnyGlobalInterval(),
        FunnyMaxMessagesPerMinute(), FunnyDebug(), g_playDead.integer,
        g_parazitFunnyBotPlayDead.integer, funny::Chance(g_parazitFunnyBotPlayDeadChance.integer),
        g_parazitFunnyBotCommands.integer, funny::Chance(g_parazitFunnyBotCommandChance.integer), FunnyCommandInterval(),
        g_parazitFunnyBotSounds.integer, funny::Chance(g_parazitFunnyBotSoundChance.integer), FunnySoundInterval(),
        g_parazitFunnyBotConversation.integer, funny::Chance(g_parazitFunnyBotConversationChance.integer), FunnyConversationDelay(),
        g_parazitFunnyBotPersonality.integer, g_parazitFunnyBotMemory.integer,
        g_parazitFunnyBotEmotions.integer, g_parazitFunnyBotNames.integer, g_parazitFunnyBotChatColors.integer);
    int obsceneMessages = 0;
    for (const auto& message : funny::Messages().messages)
        if (message.profanity != funny::Profanity::Clean) ++obsceneMessages;
    G_Printf("FunnyBot content: language=%d/5 profanity=%d/3 profanity_chance=%d/100 rotation=%d no_repeat=%d messages=%d obscene=%d conversations=%d languages=%d\n",
        funny::ClampLanguage(g_parazitFunnyBotLanguage.integer), funny::ClampProfanity(g_parazitFunnyBotProfanity.integer),
        funny::ClampChance(g_parazitFunnyBotProfanityChance.integer), g_parazitFunnyBotRotation.integer,
        funny::ClampNoRepeat(g_parazitFunnyBotNoRepeat.integer), static_cast<int>(funny::Messages().messages.size()),
        obsceneMessages, static_cast<int>(funny::ConversationScripts().size()), 4);
    G_Printf("FunnyBot audio: sounds_loaded=%d sounds_count=%u dada=%d names_count=%d\n",
        funnySoundsLoaded ? 1 : 0, funnySoundCount, funnyDada >= 0 ? 1 : 0, funny::FunnyBotNameCount);
    G_Printf("FunnyBot clients: bots=%d axis_bots=%d allied_bots=%d playing_bots=%d alive_bots=%d humans=%d\n",
        bots, axisBots, alliedBots, playingBots, aliveBots, humans);
    G_Printf("FunnyBot events: deaths=%u kills=%u revenge=%u streaks=%u headshots=%u knife=%u serial_victims=%u epic_fails=%u first_bloods=%u revives=%u grenade_panics=%u\n",
        funnyCounters.eventsDeaths, funnyCounters.eventsKills, funnyCounters.revenge, funnyCounters.streaks,
        funnyCounters.headshots, funnyCounters.knife, funnyCounters.serialVictims, funnyCounters.epicFails,
        funnyCounters.firstBloods, funnyCounters.revives, funnyCounters.grenadePanics);
    G_Printf("FunnyBot actions: messages=%u chats=%u sounds=%u voice_sounds=%u event_sounds=%u commands=%u command_chats=%u gesture_queues=%u gesture_steps=%u gestures_completed=%u hop_queues=%u hops=%u playdeads=%u playdead_exits=%u recaps=%u conversations=%u conversation_lines=%u round_events=%u names_assigned=%u\n",
        funnyCounters.messages, funnyCounters.chats, funnyCounters.sounds, funnyCounters.voiceSounds,
        funnyCounters.eventSounds, funnyCounters.commands, funnyCounters.commandChats, funnyCounters.gestureQueues,
        funnyCounters.gestureSteps, funnyCounters.gestureCompleted, funnyCounters.hopQueues,
        funnyCounters.hopExecuted, funnyCounters.playDeads, funnyCounters.playDeadExits,
        funnyCounters.recaps, funnyCounters.conversations, funnyCounters.conversationLines,
        funnyCounters.roundEvents, funnyCounters.namesAssigned);
    G_Printf("FunnyBot memory: memory_updates=%u rivalries=%u rival_kills=%u emotion_shifts=%u\n",
        funnyCounters.memoryUpdates, funnyCounters.rivalries, funnyCounters.rivalKills, funnyCounters.emotionShifts);
    G_Printf("FunnyBot skips: disabled=%u chance=%u interval=%u cooldown=%u global_action=%u max_per_minute=%u busy=%u unsafe=%u no_human=%u no_target=%u missing_sound=%u stale=%u sync_pending=%u intermission=%u language=%u playdead=%u\n",
        funnyCounters.skipDisabled, funnyCounters.skipChance, funnyCounters.skipInterval,
        funnyCounters.skipCooldown, funnyCounters.skipGlobalAction, funnyCounters.skipMinuteQuota,
        funnyCounters.skipBusy, funnyCounters.skipUnsafe, funnyCounters.skipNoHuman,
        funnyCounters.skipNoTarget, funnyCounters.skipMissingSound, funnyCounters.skipStale,
        funnyCounters.skipSyncPending, funnyCounters.skipIntermission, funnyCounters.skipLanguage, funnyCounters.skipPlayDead);
    G_Printf("FunnyBot distribution: lang_en=%u lang_ro=%u lang_hu=%u lang_pl=%u prof_clean=%u prof_mild=%u prof_strong=%u\n",
        funnyLanguageCounts[0], funnyLanguageCounts[1], funnyLanguageCounts[2], funnyLanguageCounts[3],
        funnyProfanityCounts[0], funnyProfanityCounts[1], funnyProfanityCounts[2]);
    {
        int aiEvents = 0;
        for (auto value : funnyAiEventState.fired) aiEvents += static_cast<int>(value);
        G_Printf("AI 4.1.1: language_detection=%d fallback=%d memory=%d profanity_mode=%d chance=%d scope=%d style=%d personas=%d randomizer=%d emotional_voice=%d load_protection=%d instant_answers=%d events_fired=%d commentator_live=%d commentary_events=%d\n",
            g_parazitAILanguageDetection.integer, g_parazitAILanguageFallback.integer, g_parazitAILanguageMemory.integer,
            parazit::ai::ClampProfanityMode(g_parazitAIProfanityMode.integer), parazit::ai::ClampProfanityChance(g_parazitAIProfanityChance.integer),
            parazit::ai::ClampProfanityScope(g_parazitAIProfanityScope.integer), parazit::ai::ClampStyle(g_parazitAIStyle.integer),
            g_parazitAIPersonalities.integer, g_parazitAIPersonalityRandomizer.integer, g_parazitAIEmotionalVoice.integer,
            g_parazitAILoadProtection.integer, g_parazitAIInstantAnswers.integer, aiEvents,
            g_parazitAICommentatorLive.integer, aiCommentatorState.totalKills + aiCommentatorState.totalObjectives + aiCommentatorState.friendlyFire);
    }
    G_Printf("FunnyBot round: recap_sent=%d map_start_sent=%d conversation_active=%d first_blood_done=%d\n",
        funnyRound.recapSent ? 1 : 0, funnyMapStartSent ? 1 : 0, funnyConversation.active ? 1 : 0,
        funnyFirstBloodDone ? 1 : 0);
    const std::uint32_t now = static_cast<std::uint32_t>(level.time);
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
        const auto* ent = &g_entities[i];
        if (!FunnyIsBot(ent)) continue;
        const auto& s = funnyRound.slots[i];
        int activeRivals = 0;
        for (const auto& rival : s.rivals)
            if (rival.bot >= 0 && rival.hostility >= 2) ++activeRivals;
        G_Printf("FunnyBot bot slot=%d name=\"%s\" team=%d personality=%s emotion=%s nemesis=%d rivalries=%d memory_events=%u emotion_shifts=%u kills=%d deaths=%d last_killer=%d pending_hop=%d gesture=%s gesture_elapsed=%u feign=%d chat_cd=%u command_cd=%u sound_cd=%u playdead_cd=%u\n",
            i, FunnyDisplayedName(i).c_str(), ent->client->sess.sessionTeam,
            FunnyPersonalityTextForLog(i), funny::EmotionName(s.emotion), funnyRound.Nemesis(i),
            activeRivals,
            s.memoryEvents, s.emotionShifts, s.kills, s.deaths, s.lastKiller,
            s.pendingHop ? 1 : 0, funny::GestureName(s.gesture),
            s.gesture != funny::Gesture::None ? now - s.gestureTime : 0u, s.funnyFeign ? 1 : 0,
            FunnyRemaining(s.chat, now, static_cast<std::uint32_t>(funny::Interval(g_parazitFunnyBotInterval.integer))),
            FunnyRemaining(funnyCommandStamps[static_cast<std::size_t>(i)], now, 30000),
            FunnyRemaining(funnySoundStamps[static_cast<std::size_t>(i)], now, 60000),
            FunnyRemaining(funnyPlayDeadStamps[static_cast<std::size_t>(i)], now, 30000));
    }
    G_ParazitCompetitiveStatus();
    G_ParazitAIHumanStatus();
}


// PARAZIT-Mod 4.2.0 competitive runtime (game thread only).
void G_ParazitCompetitiveInit() {
    // Reset members in place: never create a full CompetitiveRuntime temporary
    // on the stack (the 64x anti-farm pair matrices exceed the 1 MB Win32 stack).
    compRt.play.Reset();
    for (auto& farm : compRt.farm) farm = parazit::progression::AntiFarmState{};
    for (auto& perClient : compRt.classFarm)
        for (auto& entry : perClient) entry = parazit::progression::ClassAntiFarm{};
    for (auto& delta : compRt.weaponDelta) delta = parazit::progression::MasteryUpdate{};
    for (auto& perClient : compRt.classDelta)
        for (auto& entry : perClient) entry = parazit::progression::ClassMasteryStats{};
    compRt.joinTimeMs.fill(0);
    compRt.lastWeaponMod.fill(0);
    compRt.lastHitLocation.fill(0);
    compRt.lastAttackerHealth.fill(0);
    compRt.lastDistanceM.fill(0);
    compRt.lastMasteryCredit.fill(0);
    compRt.lastMedicRequest.fill(0);
    compRt.matchAssists.fill(0);
    compRt.medicIndSent.fill(false);
    compRt.lastCinematicTarget.fill(-2);
    compRt.cinematicManualUntil.fill(0);
    compRt.lastCinematicChangeMs.fill(0);
    compRt.perf.Reset();
    compRt.net = parazit::comp::NetworkPolicy{};
    compRt.reliableInWindow = 0; compRt.reliableWindowMs = 0;
    compRt.effectUsed = 0; compRt.effectWindowMs = 0;
    compRt.nextPerfMs = 0; compRt.nextBattlefieldMs = 0; compRt.nextCinematicMs = 0;
    compRt.nextMedicIndMs = 0;
    compRt.nextWeaponHudMs = 0; compRt.nextWebStatsMs = 0; compRt.cinematicSeed = 1;
    compRt.lastObjectiveSlot = -1; compRt.lastObjectiveMs = 0;
    compRt.lastBattlefieldSig = 0xffffffffu; compRt.lastBattlefieldSentMs = 0; compRt.battlefieldDisabledSent = false;
    compRt.webHistory = {}; compRt.webHistoryCount = 0; compRt.webHistoryNext = 0;
}
void G_ParazitCompetitiveOnKill(gentity_t* attacker, gentity_t* victim, int mod, bool headshot, int distanceUnits) {
    if (!attacker || !victim || !attacker->client || !victim->client) return;
    const int a = attacker - g_entities;
    const int v = victim - g_entities;
    if (a < 0 || a >= MAX_CLIENTS || v < 0 || v >= MAX_CLIENTS) return;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time > 0 ? level.time : 0);
    const int distanceM = (std::clamp)(distanceUnits / 39, 0, 999);
    const std::string weapon = CompetitiveWeaponName(mod);
    compRt.lastWeaponMod[a] = mod;
    compRt.lastHitLocation[a] = headshot ? 1 : 0;
    compRt.lastAttackerHealth[a] = (std::clamp)(attacker->health, 0, 1000);
    compRt.lastDistanceM[a] = distanceM;
    compRt.lastWeaponName[a] = weapon;
    if (!g_parazitPlayOfTheGame.integer && !g_parazitMatchTimeline.integer &&
        !g_parazitWeaponMastery.integer && !g_parazitClassMastery.integer) return;
    const bool sameTeam = OnSameTeam(attacker, victim);
    const bool killerBot = (attacker->r.svFlags & SVF_BOT) != 0;
    const bool victimBot = (victim->r.svFlags & SVF_BOT) != 0;
    const bool eligibleMastery = parazit::progression::MasteryKillEligible(
        compRt.farm[a], a, v, attacker->client->sess.sessionTeam, killerBot, victimBot,
        g_parazitMasteryBotProgress.integer != 0, cvars::gameState.ivalue != GS_PLAYING,
        false, sameTeam, level.time - level.startTime, level.time);
    int streak = 0;
    if (compRt.play.killTimes[a] && now >= compRt.play.killTimes[a] && now - compRt.play.killTimes[a] <= 5000u)
        streak = (std::min)(15, compRt.play.recentKills[a] + 1);
    else
        streak = 1;
    compRt.play.killTimes[a] = now ? now : 1u;
    compRt.play.recentKills[a] = streak;
    const int multikill = streak;
    const bool revenge = funnyRound.IsRival(a, v);
    if (g_parazitPlayOfTheGame.integer && cvars::gameState.ivalue == GS_PLAYING && !sameTeam) {
        parazit::comp::Highlight h;
        h.timeMs = now; h.slot = a; h.team = attacker->client->sess.sessionTeam;
        h.classId = CompClassId(a); h.mod = mod; h.distanceM = distanceM;
        h.attackerHealth = compRt.lastAttackerHealth[a]; h.hitLocation = headshot ? 1 : 0;
        h.headshot = headshot; h.revenge = revenge; h.kills = multikill;
        h.headshots = headshot ? 1 : 0;
        VectorCopy(attacker->r.currentOrigin, h.attackerOrigin);
        VectorCopy(victim->r.currentOrigin, h.victimOrigin);
        h.attackerYaw = attacker->client->ps.viewangles[YAW];
        h.attackerPitch = attacker->client->ps.viewangles[PITCH];
        h.lastMinute = false;
        h.player = attacker->client->pers.netname; h.weapon = weapon;
        h.points = parazit::comp::PlayOfGameScore(multikill, distanceM, headshot, false, false, revenge, streak, false, false, h.classId);
        h.reason = parazit::comp::PlayOfGameReason(h);
        if (h.points > 0) compRt.play.Add(h);
        CompTimelinePush(multikill >= 2 ? parazit::comp::TimelineType::Multikill : parazit::comp::TimelineType::Kill,
            a, v, distanceM, headshot ? 1 : 0, weapon);
        if (revenge) CompTimelinePush(parazit::comp::TimelineType::Revenge, a, v, 0, 0, weapon);
        if (streak >= 3) CompTimelinePush(parazit::comp::TimelineType::Streak, a, v, streak, 0, weapon);
        if (h.points > 0 && compRt.play.Best() == &compRt.play.highlights[static_cast<std::size_t>(compRt.play.bestIndex)])
            CompTimelinePush(parazit::comp::TimelineType::PlayOfGame, a, v, h.points, 0, h.reason);
    }
    if (eligibleMastery && g_parazitWeaponMastery.integer && !killerBot) {
        auto& d = compRt.weaponDelta[a];
        if (d.weapon != weapon) { if (!d.weapon.empty()) { /* prior weapon recorded below on next flush */ } d = {}; d.weapon = weapon; }
        d.kills += 1; if (headshot) d.headshots += 1; if (distanceM >= 40) d.longshots += 1;
        const uint32_t last = compRt.lastMasteryCredit[a];
        d.usageMs += (last && now > last && now - last < 5000u) ? (now - last) : 1000;
        compRt.lastMasteryCredit[a] = now;
    }
    if (eligibleMastery && g_parazitClassMastery.integer && !killerBot) {
        const int c = CompClassId(a);
        const int64_t pts = parazit::progression::ClassMasteryCredit(compRt.classFarm[a][c],
            static_cast<parazit::progression::PlayerClass>(c), {0, 1}, now, true, false);
        if (pts > 0) ++compRt.classDelta[a][c].combat;
    }
}
void G_ParazitCompetitiveOnObjective(gentity_t* actor, int objectiveEvent) {
    if (!actor || !actor->client) return;
    const int slot = actor - g_entities;
    if (slot < 0 || slot >= MAX_CLIENTS) return;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time > 0 ? level.time : 0);
    const bool bot = (actor->r.svFlags & SVF_BOT) != 0;
    (void)bot;
    compRt.lastObjectiveSlot = slot;
    compRt.lastObjectiveMs = now ? now : 1u;
    const bool defense = objectiveEvent == PARAZIT_FUNNY_OBJECTIVE_CAPTURE;
    const bool lastMinuteObjective = g_timelimit.integer > 0 &&
        (level.time - level.startTime) / 1000 >= g_timelimit.integer * 60 - 60;
    if (g_parazitPlayOfTheGame.integer && cvars::gameState.ivalue == GS_PLAYING) {
        parazit::comp::Highlight h;
        h.timeMs = now; h.slot = slot; h.team = actor->client->sess.sessionTeam;
        h.classId = CompClassId(slot); h.objectives = 1; h.defense = defense;
        h.lastMinute = lastMinuteObjective; h.objective = true;
        VectorCopy(actor->r.currentOrigin, h.attackerOrigin);
        VectorCopy(actor->r.currentOrigin, h.victimOrigin);
        h.attackerYaw = actor->client->ps.viewangles[YAW];
        h.attackerPitch = actor->client->ps.viewangles[PITCH];
        h.player = actor->client->pers.netname; h.action = objectiveEvent == PARAZIT_FUNNY_OBJECTIVE_DESTROYED ? "objective destruction" :
            objectiveEvent == PARAZIT_FUNNY_OBJECTIVE_CAPTURE ? "objective capture" : "objective pickup";
        h.weapon = h.action;
        h.points = parazit::comp::PlayOfGameScore(0, 0, false, true, defense, false, 0, false, lastMinuteObjective, h.classId);
        h.reason = parazit::comp::PlayOfGameReason(h);
        if (h.points > 0) compRt.play.Add(h);
        CompTimelinePush(lastMinuteObjective ? parazit::comp::TimelineType::LastMinuteObjective :
            parazit::comp::TimelineType::Objective, slot, -1, h.points, objectiveEvent, h.action);
    }
    if (g_parazitClassMastery.integer && !bot) {
        const int c = CompClassId(slot);
        const int64_t pts = parazit::progression::ClassMasteryCredit(compRt.classFarm[slot][c],
            static_cast<parazit::progression::PlayerClass>(c), {4, 1}, now, true, false);
        if (pts > 0) ++compRt.classDelta[slot][c].objectives;
    }
}
void G_ParazitCompetitiveOnSupport(gentity_t* actor, int kind, int amount) {
    if (!actor || !actor->client) return;
    const int slot = actor - g_entities;
    if (slot < 0 || slot >= MAX_CLIENTS || amount <= 0) return;
    const std::uint32_t now = static_cast<std::uint32_t>(level.time > 0 ? level.time : 0);
    if (g_parazitMatchTimeline.integer)
        CompTimelinePush(parazit::comp::TimelineType::Support, slot, -1, kind, amount,
            kind == 1 ? "revive" : kind == 2 ? "healing" : "support");
    if ((g_parazitClassMastery.integer || g_parazitAdvancedMedic.integer || g_parazitMatchReport.integer) &&
        !(actor->r.svFlags & SVF_BOT)) {
        const int c = CompClassId(slot);
        bool credit = true;
        if (g_parazitClassMastery.integer) {
            const int64_t pts = parazit::progression::ClassMasteryCredit(compRt.classFarm[slot][c],
                static_cast<parazit::progression::PlayerClass>(c), {kind, amount}, now, true, false);
            credit = pts > 0;
        }
        if (credit) {
            if (kind == 1) compRt.classDelta[slot][c].revives += amount;
            else if (kind == 2) compRt.classDelta[slot][c].healing += amount;
            else compRt.classDelta[slot][c].ammoSupport += amount;
        }
    }
}
void G_ParazitCompetitiveOnAssist(int slot) {
    if (slot < 0 || slot >= MAX_CLIENTS) return;
    if (cvars::gameState.ivalue != GS_PLAYING) return;
    if (compRt.matchAssists[slot] < 1000000) ++compRt.matchAssists[slot];
    if (g_parazitMatchTimeline.integer)
        CompTimelinePush(parazit::comp::TimelineType::Support, slot, -1, 4, 1, "assist");
}

void G_ParazitCompetitiveRoundEnd(int winningTeam, int status) {
    if (winningTeam == parazit::progression::TeamAxis || winningTeam == parazit::progression::TeamAllies) {
        auto& h = compRt.webHistory[static_cast<std::size_t>(compRt.webHistoryNext)];
        h.map = level.rawmapname ? level.rawmapname : "unknown";
        h.winner = winningTeam; h.allies = level.teamScores[TEAM_ALLIES]; h.axis = level.teamScores[TEAM_AXIS];
        h.players = level.numConnectedClients; h.endedAt = static_cast<int64_t>(time(nullptr));
        compRt.webHistoryNext = (compRt.webHistoryNext + 1) % static_cast<int>(compRt.webHistory.size());
        if (compRt.webHistoryCount < static_cast<int>(compRt.webHistory.size())) ++compRt.webHistoryCount;
    }
    (void)status;
    if (parazit::g_database && parazit::g_database->isOpened() && trap_Cvar_VariableIntegerValue("g_parazitPersistentStats")) {
        for (int slot = 0; slot < level.maxclients && slot < MAX_CLIENTS; ++slot) {
            const int user = parazit::authenticatedPlayerId(slot);
            if (!user) continue;
            auto& wd = compRt.weaponDelta[slot];
            if (g_parazitWeaponMastery.integer && !wd.weapon.empty() &&
                (wd.kills || wd.deaths || wd.headshots || wd.longshots || wd.usageMs)) {
                parazit::progression::MasteryUpdate update;
                update.weapon = wd.weapon; update.kills = wd.kills; update.deaths = wd.deaths;
                update.headshots = wd.headshots; update.longshots = wd.longshots; update.usageMs = wd.usageMs;
                parazit::g_database->recordWeaponMastery(user, update);
            }
            if (g_parazitClassMastery.integer) {
                for (int c = 0; c < 5; ++c) {
                    const auto& cd = compRt.classDelta[slot][c];
                    if (cd.combat || cd.revives || cd.healing || cd.ammoSupport || cd.objectives || cd.defense || cd.recon)
                        parazit::g_database->recordClassMastery(user, static_cast<parazit::progression::PlayerClass>(c), cd);
                }
            }
            if (g_parazitMatchReport.integer) {
                const auto* cl = g_entities[slot].client;
                if (cl) {
                    int shots = 0, hits = 0, revTotal = 0, healTotal = 0, masteryPoints = wd.kills * 10 + wd.headshots * 5 + wd.longshots * 4;
                    for (int w = 0; w < WS_MAX; ++w) { shots += cl->sess.aWeaponStats[w].atts; hits += cl->sess.aWeaponStats[w].hits; }
                    for (int c = 0; c < 5; ++c) {
                        const auto& cd = compRt.classDelta[slot][c];
                        revTotal += static_cast<int>((std::min)(cd.revives, static_cast<int64_t>(1000000)));
                        healTotal += static_cast<int>((std::min)(cd.healing + cd.ammoSupport, static_cast<int64_t>(1000000)));
                        masteryPoints += static_cast<int>((std::min)(cd.combat * 8 + cd.revives * 18 + cd.healing * 2 +
                            cd.ammoSupport * 10 + cd.objectives * 25 + cd.defense * 12 + cd.recon * 8,
                            static_cast<int64_t>(1000000)));
                    }
                    const int reportXp = (std::clamp)(cl->ps.persistant[PERS_SCORE], 0, 1000000);
                    parazit::g_database->recordPersonalReport(user, level.rawmapname ? level.rawmapname : "",
                        cl->sess.sessionTeam, cl->sess.kills, cl->sess.deaths,
                        (std::clamp)(compRt.matchAssists[slot], 0, 1000000), cl->sess.headshots,
                        shots, hits, cl->pers.roundAwards.engineerObjectives, revTotal, healTotal, reportXp,
                        masteryPoints, static_cast<int64_t>(time(nullptr)));
                }
            }
        }
    }
    if (g_parazitMatchTimeline.integer) CompTimelinePush(parazit::comp::TimelineType::MatchFinish, -1, -1, 0, 0, level.rawmapname ? level.rawmapname : "");
    if (g_parazitPlayOfTheGame.integer) {
        const auto* best = compRt.play.Best();
        if (best) {
            const int replay = parazit::comp::ClampReplayDuration(g_parazitReplayDuration.integer);
            const std::string text = parazit::comp::PlayOfGameText(*best, replay);
            G_Printf("[PARAZIT-4.2] %s\n", text.c_str());
            CompBroadcast(text);
            CompTimelinePush(parazit::comp::TimelineType::PlayOfGame, best->slot, -1, best->points, 0, parazit::comp::PlayOfGameReason(*best));
            const std::string reasonToken = CompToken(parazit::comp::PlayOfGameReason(*best), 44);
            const std::string weaponToken = CompToken(best->weapon.empty() ? best->action : best->weapon, 28);
            trap_SendServerCommand(-1, va(
                "parazitPotg %d %d %d %d %d %d %d %d %d %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %s %s",
                best->slot, best->classId, best->mod, best->distanceM, best->points, best->kills,
                best->headshots, best->objectives, replay,
                best->attackerOrigin[0], best->attackerOrigin[1], best->attackerOrigin[2],
                best->victimOrigin[0], best->victimOrigin[1], best->victimOrigin[2],
                best->attackerYaw, best->attackerPitch,
                reasonToken.c_str(), weaponToken.c_str()));
        }
    }
    if (g_parazitMatchReport.integer) {
        for (int slot = 0; slot < level.maxclients && slot < MAX_CLIENTS; ++slot) {
            if (!g_entities[slot].client || (g_entities[slot].r.svFlags & SVF_BOT)) continue;
            const int user = parazit::authenticatedPlayerId(slot);
            if (!user || !parazit::g_database) continue;
            std::string report;
            if (parazit::g_database->readRecentReport(user, report)) CompPrint(slot, report);
        }
    }
}
void G_ParazitCompetitiveStatus() {
    const auto* best = compRt.play.Best();
    G_Printf("[PARAZIT-4.2] features POTG=%d replay=%d mode=%d wm=%d cm=%d timeline=%d events=%d potg=%s report=%d perf=%d web=%d battlefield=%d\n",
        g_parazitPlayOfTheGame.integer, parazit::comp::ClampReplayDuration(g_parazitReplayDuration.integer),
        g_parazitKillCamMode.integer, g_parazitWeaponMastery.integer, g_parazitClassMastery.integer,
        g_parazitMatchTimeline.integer, compRt.play.timeline.count,
        best ? parazit::comp::PlayOfGameReason(*best).c_str() : "none",
        g_parazitMatchReport.integer, g_parazitPerformanceMonitor.integer, g_parazitWebStatsAdvanced.integer,
        g_parazitDynamicBattlefield.integer);
}


bool G_ParazitScoreExtraForSlot(int slot, int& accuracy, int& headshots, int& objectives,
                                  int& revives, int& support, int& prestige,
                                  int& assists, int& rank, std::string& title) {
    accuracy = headshots = objectives = revives = support = prestige = assists = rank = 0;
    title.clear();
    if (slot < 0 || slot >= level.maxclients || slot >= MAX_CLIENTS) return false;
    const auto* cl = g_entities[slot].client;
    if (!cl || !g_entities[slot].inuse) return false;
    const int team = cl->sess.sessionTeam;
    if (team != parazit::progression::TeamAxis && team != parazit::progression::TeamAllies) return false;
    int shots = 0, hits = 0;
    for (int w = 0; w < WS_MAX; ++w) { hits += cl->sess.aWeaponStats[w].hits; shots += cl->sess.aWeaponStats[w].atts; }
    accuracy = shots > 0 ? (std::clamp)(hits * 100 / shots, 0, 100) : 0;
    headshots = (std::clamp)(cl->sess.headshots, 0, 1000000);
    objectives = (std::clamp)(cl->pers.roundAwards.engineerObjectives, 0, 1000000);
    assists = (std::clamp)(compRt.matchAssists[slot], 0, 1000000);
    rank = (std::clamp)(cl->sess.rank, 0, 10);
    for (int k = 0; k < 5; ++k) {
        const auto& cd = compRt.classDelta[slot][k];
        revives += static_cast<int>((std::min)(cd.revives, static_cast<int64_t>(1000000)));
        support += static_cast<int>((std::min)(cd.healing + cd.ammoSupport, static_cast<int64_t>(1000000)));
    }
    const int user = parazit::authenticatedPlayerId(slot);
    if (user && parazit::g_database && parazit::g_database->isOpened()) {
        parazit::PlayerMeta meta;
        if (parazit::g_database->readPlayerMeta(user, meta)) prestige = meta.prestige;
        parazit::PlayerProgress progress;
        if (parazit::g_database->readPlayerProgress(user, static_cast<int64_t>(time(nullptr)), progress))
            title = progress.title;
    }
    return true;
}

bool G_ParazitCompetitiveChat(int slot, const char* text) {
    if (!text || slot < 0 || slot >= MAX_CLIENTS) return false;
    std::string cmd(text);
    while (!cmd.empty() && (cmd.front() == ' ' || cmd.front() == '\t')) cmd.erase(cmd.begin());
    if (cmd.empty() || cmd[0] != '!') return false;
    std::string name = cmd, args;
    const auto sp = cmd.find(' ');
    if (sp != std::string::npos) { name = cmd.substr(0, sp); args = cmd.substr(sp + 1); }
    for (char& c : name) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    const bool masteryCmd = name == "!mastery" || name == "!weaponmastery";
    const bool classCmd = name == "!classmastery";
    const bool prestigeCmd = name == "!prestige";
    const bool titlesCmd = name == "!titles";
    const bool dailyCmd = name == "!daily" || name == "!dailyreward";
    const bool timelineCmd = name == "!timeline" || name == "!matchtimeline";
    const bool reportCmd = name == "!matchreport" || name == "!report";
    const bool hudCmd = name == "!hudedit" || name == "!hud";
    const bool crossCmd = name == "!crosshair";
    const bool medicCmd = name == "!medic";
    const bool specAutoCmd = name == "!specauto" || name == "!cinematic";
    const bool scoreCmd = name == "!scoreboard" || name == "!sb";
    if (!masteryCmd && !classCmd && !prestigeCmd && !titlesCmd && !dailyCmd && !timelineCmd &&
        !reportCmd && !hudCmd && !crossCmd && !medicCmd && !scoreCmd && !specAutoCmd) return false;
    if (!g_entities[slot].client) return true;
    const int user = parazit::authenticatedPlayerId(slot);
    // Register first activity timestamp for daily active-play requirement.
    if (!compRt.joinTimeMs[slot]) compRt.joinTimeMs[slot] = level.time;
    if (cmd.empty()) return true;
    if (masteryCmd) {
        if (!g_parazitWeaponMastery.integer) { CompPrint(slot, "Weapon Mastery is disabled (g_parazitWeaponMastery)."); return true; }
        if (!user || !parazit::g_database) { CompPrint(slot, "Weapon Mastery needs an authenticated player and persistent statistics."); return true; }
        std::string weapon = args.empty() ? compRt.lastWeaponName[slot] : args;
        if (weapon.empty()) weapon = "MP40";
        parazit::progression::WeaponMasteryStats stats;
        parazit::g_database->readWeaponMastery(user, weapon, stats);
        std::vector<parazit::WeaponStatRow> rows;
        if (parazit::g_database->readWeaponStats(user, rows, 64)) {
            for (const auto& row : rows) if (!Q_stricmp(row.weapon.c_str(), weapon.c_str())) {
                stats.kills = (std::max)(stats.kills, row.kills);
                stats.headshots = (std::max)(stats.headshots, row.headshots);
                stats.hits = (std::max)(stats.hits, row.hits);
                stats.shots = (std::max)(stats.shots, row.shots);
            }
        }
        CompPrint(slot, parazit::progression::WeaponMasteryText(weapon, stats, CompThresholds()));
        return true;
    }
    if (classCmd) {
        if (!g_parazitClassMastery.integer) { CompPrint(slot, "Class Mastery is disabled (g_parazitClassMastery)."); return true; }
        if (!user || !parazit::g_database) { CompPrint(slot, "Class Mastery needs an authenticated player and persistent statistics."); return true; }
        std::vector<parazit::progression::ClassMasteryStats> all;
        parazit::g_database->readAllClassMastery(user, all);
        const int current = CompClassId(slot);
        for (int c = 0; c < static_cast<int>(parazit::progression::PlayerClass::Count); ++c)
            CompPrint(slot, parazit::progression::ClassMasteryText(static_cast<parazit::progression::PlayerClass>(c), all[static_cast<std::size_t>(c)]));
        CompPrint(slot, std::string("Current class: ") + parazit::progression::ClassName(static_cast<parazit::progression::PlayerClass>(current)));
        return true;
    }
    if (prestigeCmd) {
        if (!g_parazitPrestige.integer) { CompPrint(slot, "Prestige 2.0 display is disabled (g_parazitPrestige)."); return true; }
        if (!user || !parazit::g_database) { CompPrint(slot, "Prestige requires an authenticated player."); return true; }
        parazit::PlayerTotals totals; parazit::PlayerMeta meta;
        parazit::g_database->readPlayerTotals(user, totals); parazit::g_database->readPlayerMeta(user, meta);
        parazit::progression::PrestigeState state;
        state.current = meta.prestige;
        state.maxLevel = (std::clamp)(g_parazitPrestigeMaxLevel.integer, 1, 99);
        state.progressPoints = totals.values[parazit::PlayerTotals::Kills];
        int step = trap_Cvar_VariableIntegerValue("g_parazitRankStep");
        if (step <= 0) step = 100;
        CompPrint(slot, parazit::progression::PrestigeText(state, step));
        CompPrint(slot, "Claim with parazit_profile_prestige when a cycle is complete (cosmetic only).");
        return true;
    }
    if (titlesCmd) {
        if (!g_parazitPlayerTitles.integer) { CompPrint(slot, "Player Titles are disabled (g_parazitPlayerTitles)."); return true; }
        if (!user || !parazit::g_database) { CompPrint(slot, "Player Titles require an authenticated player."); return true; }
        parazit::PlayerTotals totals; parazit::PlayerMeta meta; parazit::PlayerRecords records;
        parazit::g_database->readPlayerTotals(user, totals); parazit::g_database->readPlayerMeta(user, meta);
        parazit::g_database->readPlayerRecords(user, records);
        parazit::progression::TitleUnlockFacts facts;
        facts.prestige = meta.prestige;
        facts.kills = totals.values[parazit::PlayerTotals::Kills];
        facts.headshots = totals.values[parazit::PlayerTotals::Headshots];
        facts.playMs = totals.values[parazit::PlayerTotals::PlayMs];
        facts.objectives = totals.values[parazit::PlayerTotals::Objectives];
        facts.revenges = records.bestKillstreak;
        std::vector<parazit::progression::ClassMasteryStats> cms;
        parazit::g_database->readAllClassMastery(user, cms);
        for (const auto& cm : cms) {
            facts.revives += cm.revives;
            facts.supportActions += cm.ammoSupport + cm.healing;
            facts.engineerObjectives += cm.objectives;
            facts.longshots += 0; (void)cm.recon;
        }
        if (!args.empty()) {
            std::string sub = args;
            while (!sub.empty() && sub.front() == ' ') sub.erase(sub.begin());
            if (sub == "clear") { parazit::g_database->selectTitle(user, ""); CompPrint(slot, "Title cleared."); return true; }
            if (sub.rfind("set ", 0) == 0) sub = sub.substr(4);
            const auto id = parazit::progression::TitleFromKey(sub);
            if (id == parazit::progression::TitleId::None) { CompPrint(slot, "Unknown title key. Use !titles list."); return true; }
            if (!parazit::progression::ValidateTitleSelection(id, facts)) { CompPrint(slot, "Title not earned or not allowed."); return true; }
            parazit::g_database->unlockTitle(user, parazit::progression::TitleKey(id), static_cast<int64_t>(time(nullptr)));
            parazit::g_database->selectTitle(user, parazit::progression::TitleText(id));
            CompPrint(slot, std::string("Selected title: ") + parazit::progression::TitleText(id));
            return true;
        }
        CompPrint(slot, "Player titles (earned only; select with !titles set <key> or !titles clear):");
        for (int i = 1; i < static_cast<int>(parazit::progression::TitleId::Count); ++i) {
            const auto id = static_cast<parazit::progression::TitleId>(i);
            CompPrint(slot, std::string(parazit::progression::TitleEarned(id, facts) ? "[EARNED] " : "[locked] ") +
                parazit::progression::TitleKey(id) + " - " + parazit::progression::TitleText(id));
        }
        return true;
    }
    if (scoreCmd) {
        if (!g_parazitAdvancedScoreboard.integer) { CompPrint(slot, "Advanced scoreboard is disabled (g_parazitAdvancedScoreboard)."); return true; }
        parazit::comp::ScoreboardPage page = parazit::comp::ScoreboardPage::Standard;
        std::string pageArg = args;
        while (!pageArg.empty() && pageArg.front() == ' ') pageArg.erase(pageArg.begin());
        for (int p = 0; p < static_cast<int>(parazit::comp::ScoreboardPage::Count); ++p) {
            const auto candidate = static_cast<parazit::comp::ScoreboardPage>(p);
            if (pageArg == parazit::comp::ScoreboardPageName(candidate)) { page = candidate; break; }
        }
        const int viewerTeam = g_entities[slot].client ? g_entities[slot].client->sess.sessionTeam : 0;
        std::vector<parazit::comp::ScoreboardRow> rows;
        for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
            const auto* cl = g_entities[i].client;
            if (!cl || !g_entities[i].inuse) continue;
            const int team = cl->sess.sessionTeam;
            if (team != parazit::progression::TeamAxis && team != parazit::progression::TeamAllies) continue;
            parazit::comp::ScoreboardRow row;
            row.slot = i; row.name = cl->pers.netname; row.kills = cl->sess.kills; row.deaths = cl->sess.deaths;
            row.headshots = cl->sess.headshots; row.classId = CompClassId(i);
            row.assists = (std::max)(0, compRt.matchAssists[i]);
            row.objectives = cl->pers.roundAwards.engineerObjectives;
            row.revives = compRt.classDelta[i][static_cast<std::size_t>(row.classId)].revives;
            int hits = 0, shots = 0;
            for (int w = 0; w < WS_MAX; ++w) { hits += cl->sess.aWeaponStats[w].hits; shots += cl->sess.aWeaponStats[w].atts; }
            row.accuracy = shots > 0 ? (std::clamp)(hits * 100 / shots, 0, 100) : 0;
            if (parazit::g_database && parazit::g_database->isOpened()) {
                const int user = parazit::authenticatedPlayerId(i);
                if (user) {
                    parazit::PlayerMeta meta;
                    if (parazit::g_database->readPlayerMeta(user, meta)) row.prestige = meta.prestige;
                }
            }
            rows.push_back(row);
        }
        parazit::comp::SortScoreboard(rows, viewerTeam, page);
        CompPrint(slot, std::string("Advanced scoreboard - page ") + parazit::comp::ScoreboardPageName(page) +
            " (" + std::to_string(rows.size()) + " players)");
        for (std::size_t i = 0; i < rows.size() && i < 10; ++i) {
            const auto& r = rows[i];
            char buf[220];
            std::snprintf(buf, sizeof(buf), "%d. %s^7  K %d D %d A %d  Acc %d pct  HS %d  Obj %d  Rev %d  Prestige %d",
                static_cast<int>(i + 1), CompSafe(r.name, 28).c_str(), r.kills, r.deaths, r.assists,
                r.accuracy, r.headshots, r.objectives, r.revives, r.prestige);
            CompPrint(slot, buf);
        }
        return true;
    }
    if (specAutoCmd) {
        if (!g_parazitCinematicSpectator.integer) { CompPrint(slot, "Cinematic spectator is disabled (g_parazitCinematicSpectator)."); return true; }
        const auto* cl = g_entities[slot].client;
        if (!cl || cl->sess.sessionTeam != TEAM_SPECTATOR) { CompPrint(slot, "Cinematic spectator controls are for spectators only."); return true; }
        compRt.cinematicManualUntil[slot] = 0;
        compRt.nextCinematicMs = 0;
        compRt.lastCinematicTarget[slot] = -2;
        CompPrint(slot, "Cinematic auto-follow resumed.");
        return true;
    }
    if (medicCmd) {
        if (!g_parazitAdvancedMedic.integer) { CompPrint(slot, "Advanced Medic indicators are disabled (g_parazitAdvancedMedic)."); return true; }
        auto* self = &g_entities[slot];
        const auto* cl = self->client;
        const int team = cl->sess.sessionTeam;
        if (cvars::gameState.ivalue != GS_PLAYING || (team != parazit::progression::TeamAxis && team != parazit::progression::TeamAllies) ||
            (self->r.svFlags & SVF_BOT) || self->health <= 0) {
            CompPrint(slot, "Medic request is available only to living human players in a live round.");
            return true;
        }
        if (compRt.lastMedicRequest[slot] > 0 && level.time - compRt.lastMedicRequest[slot] < 5000) {
            CompPrint(slot, "Medic request cooldown active (5s).");
            return true;
        }
        compRt.lastMedicRequest[slot] = level.time;
        const int maxHealth = 100;
        const int rangeUnits = (std::clamp)(g_parazitMedicIndicatorRange.integer, 200, 5000);
        int notified = 0;
        for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
            auto* other = &g_entities[i];
            if (!other->inuse || !other->client || i == slot) continue;
            if (other->client->sess.sessionTeam != team || other->client->sess.playerType != 1 || other->health <= 0) continue;
            const int dist = static_cast<int>(Distance(self->r.currentOrigin, other->r.currentOrigin));
            if (dist > rangeUnits) continue;
            const auto indicator = parazit::comp::EvaluateMedicIndicator(self->health, maxHealth, dist, true, true, false, true, true);
            if (!indicator.valid) continue;
            char buf[220];
            std::snprintf(buf, sizeof(buf), "MEDIC REQUEST: %s is %s (%d HP) at %dm", cl->pers.netname,
                parazit::comp::MedicSeverityName(indicator.severity), (std::clamp)(self->health, 0, 999),
                indicator.distanceM);
            CompPrint(i, buf);
            ++notified;
        }
        const int state = self->health <= 25 ? 2 : self->health <= 50 ? 1 : 0;
        CompPrint(slot, std::string("Medic request sent (") + parazit::comp::MedicSeverityName(state) + "), " +
            std::to_string(notified) + " nearby medic(s) notified.");
        return true;
    }
    if (dailyCmd) {
        if (!g_parazitDailyLoginRewards.integer) { CompPrint(slot, "Daily login rewards are disabled (g_parazitDailyLoginRewards)."); return true; }
        if (!user || !parazit::g_database) { CompPrint(slot, "Daily rewards require an authenticated player."); return true; }
        const int64_t now = static_cast<int64_t>(time(nullptr));
        const int minSeconds = (std::clamp)(g_parazitDailyMinPlaySeconds.integer, 0, 86400);
        const int played = (std::max)(0, (level.time - compRt.joinTimeMs[slot]) / 1000);
        parazit::progression::DailyClaimResult out;
        const bool ok = parazit::g_database->claimDailyLogin(user, now, played, out);
        if (!ok) { CompPrint(slot, "Daily reward claim unavailable."); return true; }
        if (out.claimed) {
            CompPrint(slot, "Daily reward claimed: " + out.rewardText + " | streak " + std::to_string(out.streak) +
                " | cycle day " + std::to_string(out.cycleDay) + "/7 (cosmetic only)");
        } else if (out.duplicate) {
            CompPrint(slot, "Daily reward already claimed today (UTC). Streak " + std::to_string(out.streak));
        } else if (out.rollbackRejected) {
            CompPrint(slot, "Daily reward rejected: clock rollback detected.");
        } else {
            CompPrint(slot, "Daily reward needs " + std::to_string(minSeconds) + "s active playtime today (current " + std::to_string(played) + "s).");
        }
        return true;
    }
    if (timelineCmd) {
        if (!g_parazitMatchTimeline.integer) { CompPrint(slot, "Match timeline is disabled (g_parazitMatchTimeline)."); return true; }
        const auto events = compRt.play.timeline.Ordered();
        CompPrint(slot, "Match timeline (" + std::to_string(events.size()) + " events, newest last; showing up to 8):");
        const size_t start = events.size() > 8 ? events.size() - 8 : 0;
        for (size_t i = start; i < events.size(); ++i) {
            const auto& e = events[i];
            char buf[220];
            std::snprintf(buf, sizeof(buf), "%u.%03u %s %s %s", e.timeMs / 1000, e.timeMs % 1000,
                parazit::comp::TimelineName(e.type), e.actor.c_str(), e.detail.c_str());
            CompPrint(slot, buf);
        }
        return true;
    }
    if (reportCmd) {
        if (!g_parazitMatchReport.integer) { CompPrint(slot, "Personal match reports are disabled (g_parazitMatchReport)."); return true; }
        if (!user || !parazit::g_database) { CompPrint(slot, "Match report requires an authenticated player."); return true; }
        std::string report;
        if (parazit::g_database->readRecentReport(user, report)) CompPrint(slot, report);
        else {
            const auto* cl = g_entities[slot].client;
            parazit::comp::PersonalMatchReport r;
            r.map = level.rawmapname ? level.rawmapname : "unknown";
            r.team = cl->sess.sessionTeam; r.kills = cl->sess.kills; r.deaths = cl->sess.deaths;
            r.headshots = cl->sess.headshots; r.classId = CompClassId(slot);
            for (int w = 0; w < WS_MAX; ++w) { r.shots += cl->sess.aWeaponStats[w].atts; r.hits += cl->sess.aWeaponStats[w].hits; }
            CompPrint(slot, parazit::comp::PersonalReportText(r));
        }
        return true;
    }
    if (hudCmd) {
        CompPrint(slot, "HUD Editor (optional, local): use client cvars cg_parazitHudEditor 1, existing g_hud* position/scale/opacity/alignment cvars, reset per element or all; client-side only, never forced by PRZAC.");
        CompPrint(slot, "Elements: health, xp, ammo, weaponstats, killfeed, chat, objectives, compass, notifications, damagedirection, aibanner, crosshair; safe bounds and grid snapping apply.");
        return true;
    }
    if (crossCmd) {
        CompPrint(slot, "Crosshair Editor (optional, local): cg_parazitCrosshairEditor 1 plus cg_crosshairSize/Alpha/Color/Health, cg_parazitCrosshairThickness/Outline/Gap/Dot; no aim assistance.");
        return true;
    }
    return true;
}


// PARAZIT-Mod 4.2.0 per-frame server systems: performance monitor, dynamic
// battlefield broadcasts, cinematic spectator rotation and weapon HUD updates.
void G_ParazitCompetitiveOnFrame() {
    const std::uint32_t now = static_cast<std::uint32_t>(level.time > 0 ? level.time : trap_Milliseconds());

    // Performance monitor: bounded ring, never allocates on the hot path.
    if (g_parazitPerformanceMonitor.integer && now >= compRt.nextPerfMs) {
        const int interval = (std::clamp)(g_parazitPerformanceIntervalMs.integer, 1000, 60000);
        compRt.nextPerfMs = now + static_cast<std::uint32_t>(interval);
        const auto metrics = parazit::ReadProcessMetrics();
        const auto& pd = parazit::perf::Data();
        parazit::comp::PerfSample sample;
        sample.timeMs = now;
        sample.frameTimeUs = static_cast<int>(pd.gameplayFrame.percentileMs(95) * 1000.0);
        sample.cpuPermille = static_cast<int>(metrics.cpuPercent * 10.0);
        sample.rssKb = static_cast<int>(metrics.rssMb * 1024.0);
        sample.snapshotBytes = static_cast<int>((std::min)(pd.network.intervalBytes, static_cast<uint64_t>(0x7fffffff)));
        sample.players = level.numConnectedClients;
        int bots = 0;
        for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i)
            if (g_entities[i].inuse && (g_entities[i].r.svFlags & SVF_BOT)) ++bots;
        sample.bots = bots;
        sample.entities = level.num_entities;
        sample.reliableQueued = compRt.reliableInWindow;
        sample.dbQueue = 0;
        sample.aiBusy = false;
        if (g_parazitPerformanceRetention.integer > 0 && g_parazitPerformanceRetention.integer < parazit::comp::PerfMonitor::Capacity) {
            // Bounded ring keeps the most recent Capacity samples regardless; smaller
            // retention is honoured by the summary command window.
            (void)g_parazitPerformanceRetention.integer;
        }
        compRt.perf.Add(sample);
        const std::string summary = compRt.perf.Summary();
        G_Printf("[PARAZIT-PERF] %s\n", summary.c_str());
        if (sample.frameTimeUs > g_parazitPerformanceWarnFrameUs.integer * 1000 ||
            sample.rssKb > g_parazitPerformanceWarnRssKb.integer)
            G_Printf("[PARAZIT-PERF] WARNING frame_p95=%dus rss=%dKB threshold frame=%dus rss=%dKB\n",
                sample.frameTimeUs, sample.rssKb, g_parazitPerformanceWarnFrameUs.integer * 1000,
                g_parazitPerformanceWarnRssKb.integer);
    }

    // Dynamic battlefield: deterministic plan clamped to map support and budget.
    if (g_parazitDynamicBattlefield.integer) {
        if (now >= compRt.nextBattlefieldMs) {
            compRt.nextBattlefieldMs = now + 5000;
            parazit::comp::BattlefieldConfig cfg;
            cfg.weatherMode = (std::clamp)(trap_Cvar_VariableIntegerValue("g_parazitWeather"), 0, 2);
            cfg.intensity = g_parazitWeatherIntensity.integer;
            cfg.fog = g_parazitBattlefieldFog.integer;
            cfg.smoke = g_parazitBattlefieldSmoke.integer;
            cfg.thunderChance = g_parazitBattlefieldThunder.integer;
            cfg.ambientSounds = g_parazitBattlefieldAmbientSounds.integer ? 1 : 0;
            cfg.lightTransitions = g_parazitBattlefieldLightTransitions.integer ? 1 : 0;
            cfg.quality = 1;
            const auto plan = parazit::comp::PlanBattlefield(cfg);
            const int weather = plan.rain ? 1 : plan.snow ? 2 : 0;
            const std::uint32_t sig = static_cast<std::uint32_t>(weather * 1000000 + plan.intensity * 10000 +
                plan.fog * 100 + plan.smoke) ^ (static_cast<std::uint32_t>(plan.thunderChance) << 24) ^
                (plan.lightTransitions ? 0x80000000u : 0u);
            if (sig != compRt.lastBattlefieldSig || compRt.lastBattlefieldSentMs == 0 ||
                now - compRt.lastBattlefieldSentMs >= 15000u || now < compRt.lastBattlefieldSentMs) {
                if (G_ParazitCompetitiveAllowEffect(true)) {
                    trap_SendServerCommand(-1, va("parazitBattlefield %d %d %d %d %d %d %d %d",
                        weather, plan.intensity, plan.fog, plan.smoke, cfg.quality, plan.thunderChance,
                        plan.ambientSounds ? 1 : 0, plan.lightTransitions ? 1 : 0));
                    compRt.lastBattlefieldSig = sig;
                    compRt.lastBattlefieldSentMs = now;
                    compRt.battlefieldDisabledSent = false;
                }
            }
        }
    } else if (!compRt.battlefieldDisabledSent) {
        trap_SendServerCommand(-1, "parazitBattlefield 0 0 0 0 1 0 0 0");
        compRt.lastBattlefieldSig = 0xffffffffu;
        compRt.battlefieldDisabledSent = true;
    }

    // Cinematic spectator: safe auto-follow rotation with objective focus,
    // manual override pause and smooth client fade handoff.
    if (g_parazitCinematicSpectator.integer) {
        const int interval = (std::clamp)(g_parazitCinematicInterval.integer, 5, 60);
        for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
            auto* cl = g_entities[i].client;
            if (!cl || !g_entities[i].inuse || (g_entities[i].r.svFlags & SVF_BOT)) continue;
            if (cl->sess.sessionTeam != TEAM_SPECTATOR) { compRt.lastCinematicTarget[i] = -2; continue; }
            const int current = cl->sess.spectatorState == SPECTATOR_FOLLOW ? cl->sess.spectatorClient : -1;
            if (compRt.lastCinematicTarget[i] == -2) {
                compRt.lastCinematicTarget[i] = current;
            } else if (current != compRt.lastCinematicTarget[i]) {
                // Manual follow change: respect user control for 30 seconds.
                compRt.cinematicManualUntil[i] = static_cast<int>(now + 30000u);
                compRt.lastCinematicTarget[i] = current;
                CompPrint(i, "Cinematic auto-follow paused for 30s (manual selection). Use !specauto to resume.");
            }
        }
        if (now >= compRt.nextCinematicMs) {
            compRt.nextCinematicMs = now + static_cast<std::uint32_t>(interval * 1000);
            std::array<int, 64> candidates{};
            int count = 0;
            for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
                const auto* cl = g_entities[i].client;
                if (!cl || !g_entities[i].inuse || g_entities[i].health <= 0) continue;
                const int team = cl->sess.sessionTeam;
                if (team != parazit::progression::TeamAxis && team != parazit::progression::TeamAllies) continue;
                if (count < 64) candidates[static_cast<std::size_t>(count++)] = i;
            }
            if (count > 0) {
                for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
                    auto* cl = g_entities[i].client;
                    if (!cl || !g_entities[i].inuse || (g_entities[i].r.svFlags & SVF_BOT)) continue;
                    if (cl->sess.sessionTeam != TEAM_SPECTATOR || cl->sess.referee) continue;
                    if (compRt.cinematicManualUntil[i] > static_cast<int>(now)) continue;
                    if (level.match_pause != PAUSE_NONE) continue;
                    const int current = cl->sess.spectatorState == SPECTATOR_FOLLOW ? cl->sess.spectatorClient : -1;
                    int target = -1;
                    const bool objectiveFocus = g_parazitCinematicObjectiveFocus.integer != 0;
                    if (objectiveFocus && compRt.lastObjectiveSlot >= 0 && compRt.lastObjectiveSlot < MAX_CLIENTS &&
                        compRt.lastObjectiveSlot != current && compRt.lastObjectiveMs > 0 &&
                        now >= compRt.lastObjectiveMs && now - compRt.lastObjectiveMs <=
                            static_cast<std::uint32_t>(interval * 2000) &&
                        g_entities[compRt.lastObjectiveSlot].inuse && g_entities[compRt.lastObjectiveSlot].client &&
                        g_entities[compRt.lastObjectiveSlot].health > 0) {
                        target = compRt.lastObjectiveSlot;
                    }
                    if (target < 0) {
                        target = parazit::comp::PickCinematicTarget(candidates, count, current,
                            compRt.cinematicSeed++, objectiveFocus);
                    }
                    if (target < 0 || target == current) continue;
                    const bool teamLocked = g_lms_lockTeams.integer != 0;
                    if (!parazit::comp::SpectatorTargetAllowed(i, target, g_entities[target].client->sess.sessionTeam,
                            TEAM_SPECTATOR, g_entities[target].health > 0, true, teamLocked, false, false)) continue;
                    cl->sess.spectatorState = SPECTATOR_FOLLOW;
                    cl->sess.spectatorClient = target;
                    compRt.lastCinematicTarget[i] = target;
                    trap_SendServerCommand(i, va("parazitSpecFollow %d", target));
                    CompPrint(i, std::string("Cinematic spectator: following ") + g_entities[target].client->pers.netname +
                        " (auto-rotate " + std::to_string(interval) + "s)");
                }
            }
        }
    } else {
        compRt.nextCinematicMs = 0;
    }

    // Advanced Medic 4.2.0: team-only wounded/revive-eligibility indicators.
    // Sent privately to human players at a bounded cadence; never exposes enemies.
    if (g_parazitAdvancedMedic.integer && now >= compRt.nextMedicIndMs) {
        compRt.nextMedicIndMs = now + 750u;
        const int rangeUnits = (std::clamp)(g_parazitMedicIndicatorRange.integer, 200, 5000);
        struct MedicEntry { int slot, health, maxHealth, distM, severity, canRevive, needsMedic; };
        for (int viewer = 0; viewer < level.maxclients && viewer < MAX_CLIENTS; ++viewer) {
            gentity_t* ve = &g_entities[viewer];
            if (!ve->inuse || !ve->client || (ve->r.svFlags & SVF_BOT)) continue;
            const int vteam = ve->client->sess.sessionTeam;
            if (vteam != parazit::progression::TeamAxis && vteam != parazit::progression::TeamAllies) {
                compRt.medicIndSent[viewer] = false;
                continue;
            }
            if (cvars::gameState.ivalue != GS_PLAYING || ve->health <= 0 ||
                ve->client->ps.pm_type != PM_NORMAL) {
                if (compRt.medicIndSent[viewer] && CompReliableAllowed()) {
                    trap_SendServerCommand(viewer, "parazitMedicInd 0");
                }
                compRt.medicIndSent[viewer] = false;
                continue;
            }
            MedicEntry entries[4] = {};
            int count = 0;
            for (int tslot = 0; tslot < level.maxclients && tslot < MAX_CLIENTS; ++tslot) {
                if (tslot == viewer) continue;
                gentity_t* te = &g_entities[tslot];
                if (!te->inuse || !te->client || te->client->pers.connected != CON_CONNECTED) continue;
                if (te->client->sess.sessionTeam != vteam) continue;
                const int distUnits = static_cast<int>(Distance(ve->r.currentOrigin, te->r.currentOrigin));
                if (distUnits > rangeUnits) continue;
                MedicEntry e{};
                e.slot = tslot;
                e.maxHealth = (std::clamp)(te->client->ps.stats[STAT_MAX_HEALTH], 1, 1000);
                e.distM = (std::clamp)(distUnits / 39, 0, 999);
                if (te->health > 0) {
                    if (te->health >= e.maxHealth || te->client->ps.pm_type != PM_NORMAL) continue;
                    const auto ind = parazit::comp::EvaluateMedicIndicator(te->health, e.maxHealth, distUnits,
                        true, true, false, false, true);
                    if (!ind.valid) continue;
                    e.health = (std::clamp)(te->health, 0, 999);
                    e.severity = ind.severity;
                    e.canRevive = 0;
                    e.needsMedic = ind.request ? 1 : 0;
                } else if (te->client->ps.pm_type == PM_DEAD &&
                           !(te->client->ps.pm_flags & PMF_LIMBO)) {
                    if ((cvars::bg_misc.ivalue & MISC_NODROWREVIVE) && te->deathType == MOD_WATER) continue;
                    e.health = 0;
                    e.severity = 2;
                    e.canRevive = 1;
                    e.needsMedic = 1;
                } else {
                    continue;
                }
                if (count < 4) {
                    entries[count++] = e;
                } else {
                    int worst = 0;
                    for (int k = 1; k < 4; ++k) {
                        if (entries[k].severity < entries[worst].severity ||
                            (entries[k].severity == entries[worst].severity && entries[k].distM > entries[worst].distM))
                            worst = k;
                    }
                    if (e.severity > entries[worst].severity ||
                        (e.severity == entries[worst].severity && e.distM < entries[worst].distM))
                        entries[worst] = e;
                }
            }
            if (count == 0) {
                if (compRt.medicIndSent[viewer]) {
                    if (CompReliableAllowed()) trap_SendServerCommand(viewer, "parazitMedicInd 0");
                    compRt.medicIndSent[viewer] = false;
                }
                continue;
            }
            if (!CompReliableAllowed()) continue;
            std::string msg = "parazitMedicInd " + std::to_string(count);
            for (int k = 0; k < count; ++k) {
                char part[96];
                Com_sprintf(part, sizeof(part), " %d %d %d %d %d %d %d", entries[k].slot,
                    entries[k].health, entries[k].maxHealth, entries[k].distM, entries[k].severity,
                    entries[k].canRevive, entries[k].needsMedic);
                msg += part;
            }
            trap_SendServerCommand(viewer, msg.c_str());
            compRt.medicIndSent[viewer] = true;
        }
    }

    // Weapon statistics HUD: server-authoritative values sent periodically.
    // Live Web Statistics 2.0: escaped HTML + JSON snapshots refreshed every 15s.
    // Live Web Statistics 2.0: rich escaped HTML + JSON snapshot every 15s.
    if (g_parazitWebStatsAdvanced.integer && now >= compRt.nextWebStatsMs) {
        compRt.nextWebStatsMs = now + 15000u;
        char home[512] = {};
        char game[128] = {};
        char hostname[128] = {};
        trap_Cvar_VariableStringBuffer("fs_homepath", home, sizeof(home));
        trap_Cvar_VariableStringBuffer("fs_game", game, sizeof(game));
        trap_Cvar_VariableStringBuffer("sv_hostname", hostname, sizeof(hostname));
        if (home[0]) {
            std::string dir = home;
            if (game[0]) dir += std::string("/") + game;
            auto fmtUtc = [](int64_t epoch) -> std::string {
                if (epoch <= 0) return "-";
                time_t tt = static_cast<time_t>(epoch);
                struct tm tmv{};
#ifdef _WIN32
                if (gmtime_s(&tmv, &tt) != 0) return std::to_string(static_cast<long long>(epoch));
#else
                if (!gmtime_r(&tt, &tmv)) return std::to_string(static_cast<long long>(epoch));
#endif
                char b[40];
                std::strftime(b, sizeof(b), "%Y-%m-%d %H:%M:%S UTC", &tmv);
                return b;
            };
            const std::string safeHost = CompSafe(hostname[0] ? hostname : "PARAZIT server", 80);
            const std::string mapName = level.rawmapname ? level.rawmapname : "unknown";
            const std::string mapJson = parazit::comp::EscapeJson(mapName);
            const char* stateName = cvars::gameState.ivalue == GS_PLAYING ? "live" :
                cvars::gameState.ivalue == GS_INTERMISSION ? "intermission" : "warmup";

            std::vector<std::vector<std::string>> playerRows;
            playerRows.push_back({"Player", "Team", "Class", "Kills", "Deaths", "Assists", "Accuracy", "Headshots", "Objectives", "Revives", "Support", "Prestige", "Title"});
            std::string playersJson = "[";
            bool firstPlayer = true;
            for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
                const auto* cl = g_entities[i].client;
                if (!cl || !g_entities[i].inuse) continue;
                const int team = cl->sess.sessionTeam;
                if (team != parazit::progression::TeamAxis && team != parazit::progression::TeamAllies) continue;
                int acc = 0, hs = 0, obj = 0, rev = 0, sup = 0, prestige = 0, assists = 0, rank = 0;
                std::string title;
                G_ParazitScoreExtraForSlot(i, acc, hs, obj, rev, sup, prestige, assists, rank, title);
                const std::string safeName = CompSafe(cl->pers.netname, 32);
                const std::string teamName = team == parazit::progression::TeamAxis ? "Axis" : "Allies";
                const std::string className = parazit::progression::ClassName(
                    static_cast<parazit::progression::PlayerClass>(CompClassId(i)));
                const std::string safeTitle = CompSafe(title, 40);
                playerRows.push_back({safeName, teamName, className, std::to_string(cl->sess.kills),
                    std::to_string(cl->sess.deaths), std::to_string(assists), std::to_string(acc) + "%",
                    std::to_string(hs), std::to_string(obj), std::to_string(rev), std::to_string(sup),
                    std::to_string(prestige), safeTitle.empty() ? "-" : safeTitle});
                playersJson += std::string(firstPlayer ? "" : ",") + "{\"slot\":" + std::to_string(i) +
                    ",\"name\":\"" + parazit::comp::EscapeJson(safeName) + "\",\"team\":\"" + teamName +
                    "\",\"class\":\"" + className + "\",\"kills\":" + std::to_string(cl->sess.kills) +
                    ",\"deaths\":" + std::to_string(cl->sess.deaths) + ",\"assists\":" + std::to_string(assists) +
                    ",\"accuracy\":" + std::to_string(acc) + ",\"headshots\":" + std::to_string(hs) +
                    ",\"objectives\":" + std::to_string(obj) + ",\"revives\":" + std::to_string(rev) +
                    ",\"support\":" + std::to_string(sup) + ",\"prestige\":" + std::to_string(prestige) +
                    ",\"rank\":" + std::to_string(rank) + ",\"title\":\"" + parazit::comp::EscapeJson(safeTitle) + "\"}";
                firstPlayer = false;
            }
            playersJson += "]";

            std::vector<std::vector<std::string>> leaderRows;
            leaderRows.push_back({"Rank", "Player", "Kills", "Progress"});
            std::string leadersJson = "[";
            if (parazit::g_database && parazit::g_database->isOpened()) {
                std::vector<std::pair<std::string, int64_t>> leaders;
                std::vector<int64_t> progress;
                if (parazit::g_database->readPlayerLeaders(leaders, &progress)) {
                    for (std::size_t i = 0; i < leaders.size() && i < 10; ++i) {
                        const std::string n = CompSafe(leaders[i].first, 32);
                        const int64_t pr = i < progress.size() ? progress[i] : 0;
                        leaderRows.push_back({std::to_string(i + 1), n, std::to_string(leaders[i].second), std::to_string(pr)});
                        if (i) leadersJson += ",";
                        leadersJson += "{\"rank\":" + std::to_string(i + 1) + ",\"name\":\"" +
                            parazit::comp::EscapeJson(n) + "\",\"score\":" + std::to_string(leaders[i].second) +
                            ",\"progress\":" + std::to_string(pr) + "}";
                    }
                }
            }
            leadersJson += "]";

            const auto thresholds = CompThresholds();
            std::vector<std::vector<std::string>> weaponRows;
            weaponRows.push_back({"Rank", "Player", "Weapon", "Mastery", "Points", "Kills", "Accuracy", "Headshots", "Longshots"});
            std::string weaponJson = "[";
            std::vector<std::vector<std::string>> classRows;
            classRows.push_back({"Rank", "Player", "Class", "Mastery", "Points", "Combat", "Revives", "Healing", "Support", "Objectives"});
            std::string classJson = "[";
            std::vector<std::vector<std::string>> profileRows;
            profileRows.push_back({"Player", "Level", "Prestige", "Kills", "Deaths", "K/D", "XP", "Play time", "Wins", "Losses", "Objectives", "Title"});
            std::string profileJson = "[";
            std::vector<std::vector<std::string>> recentRows;
            recentRows.push_back({"Ended (UTC)", "Player", "Map", "Winner", "Team", "Kills", "Deaths", "Headshots", "XP", "Objectives"});
            std::string recentJson = "[";
            if (parazit::g_database && parazit::g_database->isOpened()) {
                std::vector<parazit::WebWeaponMasteryRow> wrows;
                if (parazit::g_database->readWeaponMasteryLeaders(wrows, 10)) {
                    for (std::size_t i = 0; i < wrows.size(); ++i) {
                        parazit::progression::WeaponMasteryStats stats;
                        stats.kills = wrows[i].kills; stats.deaths = wrows[i].deaths; stats.shots = wrows[i].shots;
                        stats.hits = wrows[i].hits; stats.headshots = wrows[i].headshots;
                        stats.longshots = wrows[i].longshots; stats.usageMs = wrows[i].usageMs;
                        const int64_t pts = stats.points();
                        const auto level = parazit::progression::WeaponLevelForPoints(pts, thresholds);
                        const std::string n = CompSafe(wrows[i].name, 32);
                        const std::string w = CompSafe(wrows[i].weapon, 24);
                        weaponRows.push_back({std::to_string(i + 1), n, w, parazit::progression::MasteryName(level),
                            std::to_string(pts), std::to_string(wrows[i].kills), std::to_string(stats.accuracyPercent()) + "%",
                            std::to_string(wrows[i].headshots), std::to_string(wrows[i].longshots)});
                        if (i) weaponJson += ",";
                        weaponJson += "{\"rank\":" + std::to_string(i + 1) + ",\"player\":\"" + parazit::comp::EscapeJson(n) +
                            "\",\"weapon\":\"" + parazit::comp::EscapeJson(w) + "\",\"mastery\":\"" +
                            parazit::progression::MasteryName(level) + "\",\"points\":" + std::to_string(pts) +
                            ",\"kills\":" + std::to_string(wrows[i].kills) + ",\"accuracy\":" +
                            std::to_string(stats.accuracyPercent()) + ",\"headshots\":" + std::to_string(wrows[i].headshots) + "}";
                    }
                }
                std::vector<parazit::WebClassMasteryRow> crows;
                if (parazit::g_database->readClassMasteryLeaders(crows, 10)) {
                    for (std::size_t i = 0; i < crows.size(); ++i) {
                        parazit::progression::ClassMasteryStats stats;
                        stats.combat = crows[i].combat; stats.revives = crows[i].revives; stats.healing = crows[i].healing;
                        stats.ammoSupport = crows[i].ammoSupport; stats.objectives = crows[i].objectives;
                        stats.defense = crows[i].defense; stats.recon = crows[i].recon;
                        const int64_t pts = stats.points();
                        const auto level = parazit::progression::ClassLevelForPoints(pts, thresholds);
                        const std::string n = CompSafe(crows[i].name, 32);
                        const std::string cls = parazit::progression::ClassName(static_cast<parazit::progression::PlayerClass>(
                            (std::clamp)(crows[i].classId, 0, 4)));
                        classRows.push_back({std::to_string(i + 1), n, cls, parazit::progression::MasteryName(level),
                            std::to_string(pts), std::to_string(crows[i].combat), std::to_string(crows[i].revives),
                            std::to_string(crows[i].healing), std::to_string(crows[i].ammoSupport), std::to_string(crows[i].objectives)});
                        if (i) classJson += ",";
                        classJson += "{\"rank\":" + std::to_string(i + 1) + ",\"player\":\"" + parazit::comp::EscapeJson(n) +
                            "\",\"class\":\"" + cls + "\",\"mastery\":\"" + parazit::progression::MasteryName(level) +
                            "\",\"points\":" + std::to_string(pts) + ",\"combat\":" + std::to_string(crows[i].combat) +
                            ",\"revives\":" + std::to_string(crows[i].revives) + ",\"healing\":" + std::to_string(crows[i].healing) +
                            ",\"support\":" + std::to_string(crows[i].ammoSupport) + ",\"objectives\":" + std::to_string(crows[i].objectives) + "}";
                    }
                }
                std::vector<parazit::WebPlayerProfileRow> prows;
                if (parazit::g_database->readPlayerProfilesForWeb(prows, 10)) {
                    for (std::size_t i = 0; i < prows.size(); ++i) {
                        const std::string n = CompSafe(prows[i].name, 32);
                        const std::string title = CompSafe(prows[i].title, 40);
                        const int kd = prows[i].deaths > 0 ? static_cast<int>(prows[i].kills * 100 / prows[i].deaths) : static_cast<int>(prows[i].kills * 100);
                        char kdBuf[24], playBuf[32];
                        std::snprintf(kdBuf, sizeof(kdBuf), "%d.%02d", kd / 100, kd % 100);
                        std::snprintf(playBuf, sizeof(playBuf), "%.1fh", static_cast<double>(prows[i].playMs) / 3600000.0);
                        profileRows.push_back({n, std::to_string(prows[i].level), std::to_string(prows[i].prestige),
                            std::to_string(prows[i].kills), std::to_string(prows[i].deaths), kdBuf,
                            std::to_string(prows[i].xp), playBuf, std::to_string(prows[i].wins),
                            std::to_string(prows[i].losses), std::to_string(prows[i].objectives), title.empty() ? "-" : title});
                        if (i) profileJson += ",";
                        profileJson += "{\"player\":\"" + parazit::comp::EscapeJson(n) + "\",\"level\":" + std::to_string(prows[i].level) +
                            ",\"prestige\":" + std::to_string(prows[i].prestige) + ",\"kills\":" + std::to_string(prows[i].kills) +
                            ",\"deaths\":" + std::to_string(prows[i].deaths) + ",\"xp\":" + std::to_string(prows[i].xp) +
                            ",\"play_ms\":" + std::to_string(prows[i].playMs) + ",\"wins\":" + std::to_string(prows[i].wins) +
                            ",\"losses\":" + std::to_string(prows[i].losses) + ",\"objectives\":" + std::to_string(prows[i].objectives) +
                            ",\"title\":\"" + parazit::comp::EscapeJson(title) + "\"}";
                    }
                }
                std::vector<parazit::WebRecentMatchRow> mrows;
                if (parazit::g_database->readRecentMatchesForWeb(mrows, 10)) {
                    for (std::size_t i = 0; i < mrows.size(); ++i) {
                        const std::string when = fmtUtc(mrows[i].endedAt);
                        const std::string n = CompSafe(mrows[i].player, 32);
                        const std::string map = CompSafe(mrows[i].map, 40);
                        const std::string win = mrows[i].winningTeam == parazit::progression::TeamAxis ? "Axis" : "Allies";
                        const std::string team = mrows[i].playerTeam == parazit::progression::TeamAxis ? "Axis" : "Allies";
                        recentRows.push_back({when, n, map, win, team, std::to_string(mrows[i].kills),
                            std::to_string(mrows[i].deaths), std::to_string(mrows[i].headshots),
                            std::to_string(mrows[i].xp), std::to_string(mrows[i].objectives)});
                        if (i) recentJson += ",";
                        recentJson += "{\"ended_at\":" + std::to_string(static_cast<long long>(mrows[i].endedAt)) +
                            ",\"ended_utc\":\"" + parazit::comp::EscapeJson(when) + "\",\"player\":\"" +
                            parazit::comp::EscapeJson(n) + "\",\"map\":\"" + parazit::comp::EscapeJson(map) +
                            "\",\"winner\":\"" + win + "\",\"team\":\"" + team + "\",\"kills\":" + std::to_string(mrows[i].kills) +
                            ",\"deaths\":" + std::to_string(mrows[i].deaths) + ",\"headshots\":" + std::to_string(mrows[i].headshots) +
                            ",\"xp\":" + std::to_string(mrows[i].xp) + ",\"objectives\":" + std::to_string(mrows[i].objectives) + "}";
                    }
                }
            }
            weaponJson += "]";
            classJson += "]";
            profileJson += "]";
            recentJson += "]";

            std::vector<std::vector<std::string>> historyRows;
            historyRows.push_back({"Map", "Winner", "Allies", "Axis", "Players", "Ended (UTC)"});
            std::string historyJson = "[";
            for (int h = 0; h < compRt.webHistoryCount; ++h) {
                const int idx = (compRt.webHistoryNext - compRt.webHistoryCount + h + 20) % 10;
                const auto& item = compRt.webHistory[static_cast<std::size_t>(idx)];
                const std::string when = fmtUtc(item.endedAt);
                const std::string winnerName = item.winner == parazit::progression::TeamAxis ? "Axis" : "Allies";
                historyRows.push_back({item.map, winnerName, std::to_string(item.allies), std::to_string(item.axis), std::to_string(item.players), when});
                if (h) historyJson += ",";
                historyJson += "{\"map\":\"" + parazit::comp::EscapeJson(item.map) + "\",\"winner\":\"" + winnerName +
                    "\",\"allies\":" + std::to_string(item.allies) + ",\"axis\":" + std::to_string(item.axis) +
                    ",\"players\":" + std::to_string(item.players) + ",\"ended\":" + std::to_string(static_cast<long long>(item.endedAt)) +
                    ",\"ended_utc\":\"" + parazit::comp::EscapeJson(when) + "\"}";
            }
            historyJson += "]";

            const auto* latestPerf = compRt.perf.Latest();
            const std::string perfSummary = compRt.perf.Summary();
            const int maxClients = (std::clamp)(level.maxclients, 0, 64);
            char cardBuf[512];
            const std::string perfShort = latestPerf ?
                ("p95 " + std::to_string(latestPerf->frameTimeUs / 1000) + "ms | RSS " + std::to_string(latestPerf->rssKb / 1024) + "MB") : "no samples";
            std::string body = "<section class=\"cards\">";
            body += "<div class=\"card\"><span>Server</span><strong>" + parazit::comp::EscapeHtml(safeHost) + "</strong></div>";
            body += "<div class=\"card blue\"><span>Map / State</span><strong>" + parazit::comp::EscapeHtml(mapName) + " / " + stateName + "</strong></div>";
            body += "<div class=\"card\"><span>Connected</span><strong>" + std::to_string(level.numConnectedClients) + " / " + std::to_string(maxClients) + "</strong></div>";
            body += "<div class=\"card gold\"><span>Team scores</span><strong>Allies " + std::to_string(level.teamScores[TEAM_ALLIES]) + " - " + std::to_string(level.teamScores[TEAM_AXIS]) + " Axis</strong></div>";
            body += "<div class=\"card blue\"><span>Performance</span><strong>" + parazit::comp::EscapeHtml(perfShort) + "</strong></div>";
            body += "</section>";
            std::snprintf(cardBuf, sizeof(cardBuf), "Live server statistics / %s / %d connected / state %s",
                mapName.c_str(), level.numConnectedClients, stateName);
            body += "<p class=\"live\">" + parazit::comp::EscapeHtml(cardBuf) + " &middot; generated " + fmtUtc(static_cast<int64_t>(time(nullptr))) + "</p>";
            body += parazit::comp::WebStatsTable("Live players", playerRows);
            body += parazit::comp::WebStatsTable("Lifetime rankings", leaderRows);
            body += parazit::comp::WebStatsTable("Weapon mastery leaders", weaponRows);
            body += parazit::comp::WebStatsTable("Class mastery leaders", classRows);
            body += parazit::comp::WebStatsTable("Player profiles", profileRows);
            body += parazit::comp::WebStatsTable("Recent match reports", recentRows);
            body += parazit::comp::WebStatsTable("Completed matches (current server session)", historyRows);
            body += "<h2>Performance monitor</h2><pre>" + parazit::comp::EscapeHtml(perfSummary) + "</pre>";
            const std::string html = parazit::comp::WebStatsPage("PARAZIT-Mod 4.2.0 Live Statistics", body, false, 15);
            std::ofstream out(dir + "/parazit-webstats.html", std::ios::binary | std::ios::trunc);
            if (out) out << html;
            std::string perfJson = "{\"summary\":\"" + parazit::comp::EscapeJson(perfSummary) + "\",\"samples\":" +
                std::to_string(compRt.perf.count);
            if (latestPerf) {
                perfJson += ",\"frame_time_us\":" + std::to_string(latestPerf->frameTimeUs) +
                    ",\"cpu_permille\":" + std::to_string(latestPerf->cpuPermille) +
                    ",\"rss_kb\":" + std::to_string(latestPerf->rssKb) +
                    ",\"snapshot_bytes\":" + std::to_string(latestPerf->snapshotBytes) +
                    ",\"players\":" + std::to_string(latestPerf->players) +
                    ",\"bots\":" + std::to_string(latestPerf->bots) +
                    ",\"entities\":" + std::to_string(latestPerf->entities) +
                    ",\"reliable_queued\":" + std::to_string(latestPerf->reliableQueued);
            }
            perfJson += "}";
            const std::string json = "{\"generated_at\":" + std::to_string(static_cast<long long>(time(nullptr))) +
                ",\"version\":\"4.2.0\",\"server\":{\"name\":\"" + parazit::comp::EscapeJson(safeHost) +
                "\",\"map\":\"" + mapJson + "\",\"state\":\"" + stateName + "\",\"clients\":" + std::to_string(level.numConnectedClients) +
                ",\"maxclients\":" + std::to_string(maxClients) + ",\"allies\":" + std::to_string(level.teamScores[TEAM_ALLIES]) +
                ",\"axis\":" + std::to_string(level.teamScores[TEAM_AXIS]) + "},\"map\":\"" + mapJson +
                "\",\"state\":\"" + stateName + "\",\"clients\":" + std::to_string(level.numConnectedClients) +
                ",\"allies\":" + std::to_string(level.teamScores[TEAM_ALLIES]) +
                ",\"axis\":" + std::to_string(level.teamScores[TEAM_AXIS]) +
                ",\"players\":" + playersJson + ",\"leaders\":" + leadersJson +
                ",\"weapon_mastery\":" + weaponJson + ",\"class_mastery\":" + classJson +
                ",\"profiles\":" + profileJson + ",\"matches\":" + recentJson +
                ",\"history\":" + historyJson + ",\"performance\":" + perfJson + "}";
            std::ofstream jout(dir + "/parazit-webstats.json", std::ios::binary | std::ios::trunc);
            if (jout) jout << json;
        }
    }

    if (g_parazitWeaponStatsHUD.integer && now >= compRt.nextWeaponHudMs) {
        compRt.nextWeaponHudMs = now + 2000;
        if (parazit::g_database && parazit::g_database->isOpened()) {
            const auto thresholds = CompThresholds();
            for (int slot = 0; slot < level.maxclients && slot < MAX_CLIENTS; ++slot) {
                const auto* cl = g_entities[slot].client;
                if (!cl || !(g_entities[slot].inuse) || (g_entities[slot].r.svFlags & SVF_BOT)) continue;
                const int user = parazit::authenticatedPlayerId(slot);
                if (!user) continue;
                std::string weapon;
                parazit::progression::WeaponMasteryStats stats;
                if (!parazit::g_database->readBestWeaponMastery(user, weapon, stats)) {
                    std::vector<parazit::WeaponStatRow> rows;
                    if (!parazit::g_database->readWeaponStats(user, rows, 1) || rows.empty()) continue;
                    weapon = rows[0].weapon;
                    stats.kills = rows[0].kills; stats.headshots = rows[0].headshots;
                    stats.hits = rows[0].hits; stats.shots = rows[0].shots;
                }
                std::string text = parazit::comp::WeaponStatsHudText(weapon, stats, thresholds);
                for (char& c : text) if (c == ' ') c = '_';
                trap_SendServerCommand(slot, va("parazitWeaponHud \"%s\"", CompSafe(text, 180).c_str()));
            }
        }
    }
}
