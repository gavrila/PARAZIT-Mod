#include <bgame/parazit_compat.h>
#include <bgame/parazit_chat_shortcuts.h>
#include <bgame/ncs_transport.h>
#include <bgame/impl.h>
#include <game/parazit_database.h>
#include <game/parazit_globals.h>
#include <game/parazit_projectile_rules.h>
#include <game/parazit_funny_bot_rules.h>
#include <game/cmd/CustomCommand.h>
#include <game/g_weaponscripts.h>
#include <game/przac/przac_server.h>
#include <bgame/chat_text.h>
#include <omnibot/et/g_etbot_interface.h>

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
	for( i = 0; i < level.numConnectedClients; i++ ) {
		sortedClients[i] = level.sortedClients[i];
	}

	// Sort the players by count
	qsort( sortedClients, level.numConnectedClients, sizeof( int ), G_SortBinocs );

	// Check to make sure stats exist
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
	if (!ent->client)
        return;

	if (!g_playDead.integer)
        return;

	if(G_IsPoisoned( ent ))
		return;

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
                trap_SendServerCommand(c, va("ncsblock %d %d", level.startTime, sync.awaiting));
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
            trap_SendServerCommand(c, va("ncsblock %d %d", level.startTime, sync.awaiting));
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
struct FunnySoundEntry { std::string name, path; int index = 0; };
std::array<FunnySoundEntry, 16> funnySounds;
unsigned int funnySoundCount = 0;
int funnyDada = -1;
std::string FunnyPublicSound(const std::string& name) {
    auto* entry = cmd::commandForName(name);
    if (!entry || entry->_privilege._type != Privilege::TYPE_CUSTOM) return {};
    return static_cast<cmd::CustomCommand*>(entry)->publicFunnySoundPath();
}
void FunnyRegisterSound(const std::string& name) {
    if (funnySoundCount >= funnySounds.size() || name.size() > 32) return;
    const auto path = FunnyPublicSound(name);
    if (path.empty()) return;
    for (unsigned int i = 0; i < funnySoundCount; ++i)
        if (funnySounds[i].path == path) return;
    fileHandle_t file = 0;
    const int size = trap_FS_FOpenFile(path.c_str(), &file, FS_READ);
    if (file) trap_FS_FCloseFile(file);
    if (size <= 0 || !file || size > 2 * 1024 * 1024) return;
    int index = G_FindConfigstringIndex(path.c_str(), CS_SOUNDS, MAX_SOUNDS, qfalse);
    if (!index) {
        // Leave map/weapon sounds room; G_SoundIndex otherwise errors at capacity.
        int freeIndex = 1;
        while (freeIndex < MAX_SOUNDS && level.ncs[NCS_SOUNDS + freeIndex][0]) ++freeIndex;
        if (freeIndex >= MAX_SOUNDS - 32) return;
        index = G_SoundIndex(path.c_str());
    }
    if (!index) return;
    if (name == "dada") funnyDada = static_cast<int>(funnySoundCount);
    funnySounds[funnySoundCount++] = {name, path, index};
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
    return (funny::Modes(g_parazitFunnyBots.integer) & funny::Personalities) &&
        slot >= 0 && slot < level.maxclients && slot < MAX_CLIENTS && FunnyIsBot(&g_entities[slot]) ?
        funny::PersonalityChance(FunnyPersonality(&g_entities[slot]), g_parazitFunnyBotChance.integer) :
        g_parazitFunnyBotChance.integer;
}
void FunnyPlaySound(int botSlot, gentity_t* human, bool preferDada) {
    if (!(funny::Modes(g_parazitFunnyBots.integer) & funny::CustomSounds) || !funnySoundCount ||
        !FunnyCanSpeak(botSlot) || !FunnyCanHear(human, botSlot)) return;
    if (!funnyRound.AllowSound(botSlot, level.time, g_parazitFunnyBotChance.integer)) return;
    const auto selected = preferDada && funnyDada >= 0 ? static_cast<unsigned int>(funnyDada) :
        funnyRound.Next() % funnySoundCount;
    const auto& sound = funnySounds[selected];
    // Reloaded/deleted custom commands cannot leave a stale permission or sound mapping.
    if (FunnyPublicSound(sound.name) != sound.path) return;
    auto* event = G_TempEntity(human->r.currentOrigin, EV_GLOBAL_CLIENT_SOUND);
    event->s.teamNum = human->s.number;
    event->s.eventParm = sound.index;
    event->r.svFlags |= SVF_SINGLECLIENT;
    event->r.singleClient = human->s.number;
}
void FunnySay(funny::Moment moment, bool recap, gentity_t* recipient = nullptr) {
    if (moment.reaction == funny::Reaction::None || !FunnyCanSpeak(moment.bot)) return;
    auto* bot = &g_entities[moment.bot];
    const std::string name = std::string(recap ? "^3[Bot Moment]^7 " : "^3[BOT]^7 ") +
        bot->client->pers.netname + "^7: ";
    const char* message = (funny::Modes(g_parazitFunnyBots.integer) & funny::Personalities)
        ? funny::PersonalityText(FunnyPersonality(bot), moment.reaction, moment.variant)
        : funny::Text(moment.reaction, moment.variant);
    // Support reactions are private to the human teammate who participated.
    // Never reveal a revive to the opposing team or send a command to a bot.
    if (recipient) {
        if (FunnyCanHear(recipient, moment.bot))
            G_SayTo(bot, recipient, OnSameTeam(bot, recipient) ? SAY_TEAM : SAY_ALL, COLOR_GREEN, name, message, false);
        return;
    }
    // Reuse the normal safe chat serializer and each recipient's ignore list.
    // Do not feed generated chat back into Omni-Bot or admin command parsing.
    for (int i = 0; i < level.numConnectedClients; ++i) {
        const int slot = level.sortedClients[i];
        if (slot < 0 || slot >= MAX_CLIENTS || slot >= level.maxclients) continue;
        auto* other = &g_entities[slot];
        if (!FunnyCanHear(other, moment.bot)) continue;
        G_SayTo(bot, other, SAY_ALL, COLOR_GREEN, name, message, false);
    }
}
} // namespace

void G_ParazitFunnyBotReset(int seed) {
    funnyRound.Reset(static_cast<std::uint32_t>(seed));
    funnySoundCount = 0; funnyDada = -1;
}
void G_ParazitFunnyBotPrepareSounds() {
    if (!(funny::Modes(g_parazitFunnyBots.integer) & funny::CustomSounds)) return;
    FunnyRegisterSound("dada");
    for (const auto& entry : cmd::registry) {
        if (funnySoundCount >= funnySounds.size()) break;
        if (entry.first != "dada") FunnyRegisterSound(entry.first);
    }
}
void G_ParazitFunnyBotSyncModes() { funnyRound.SetModes(g_parazitFunnyBots.integer); }
void G_ParazitFunnyBotResetSlot(int slot) { funnyRound.ResetSlot(slot); }
void G_ParazitFunnyBotCancelHop(int slot) { funnyRound.CancelHop(slot); }

void G_ParazitFunnyBotDeath(gentity_t* attacker, gentity_t* victim, int mod, bool headshot) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!modes || !FunnyPlaying(victim)) return;
    const bool victimBot = FunnyIsBot(victim);
    if (victimBot) funnyRound.CancelHop(victim->s.number);
    if (cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE) return;
    const bool killerBot = FunnyIsBot(attacker);
    if (!victimBot && !killerBot) return;

    const bool enemy = FunnyPlaying(attacker) && attacker != victim && !OnSameTeam(attacker, victim) &&
        mod != MOD_SWITCHTEAM && mod != MOD_SUICIDE;
    funny::Moment moment{};
    if (enemy) {
        moment = funnyRound.EnemyKill(attacker->s.number, victim->s.number, killerBot, victimBot,
            mod == MOD_KNIFE || mod == MOD_THROWING_KNIFE, headshot);
        if (killerBot && !victimBot && attacker->health > 0) {
            if (modes & funny::Gestures) {
                const auto p = FunnyPersonality(attacker);
                const auto gesture = (modes & funny::Personalities) && g_playDead.integer &&
                    (p == funny::Personality::Chicken || p == funny::Personality::Clumsy)
                    ? funny::Gesture::FakeDeath : funny::Gesture::Dance;
                funnyRound.QueueGesture(attacker->s.number, gesture, level.time, g_parazitFunnyBotChance.integer);
            } else if (modes & funny::CelebrationHop)
                funnyRound.QueueHop(attacker->s.number, level.time, g_parazitFunnyBotChance.integer);
            FunnyPlaySound(attacker->s.number, victim, false);
        } else if (victimBot && !killerBot)
            FunnyPlaySound(victim->s.number, attacker, true);
    } else if (victimBot) {
        const bool epicFail = (!FunnyPlaying(attacker) || attacker == victim) &&
            (mod == MOD_FALLING || mod == MOD_WATER || mod == MOD_LAVA || mod == MOD_SLIME);
        moment = funnyRound.OtherDeath(victim->s.number, epicFail);
    }
    // Bot-vs-bot moments are collected for intermission, not live spam.
    if ((modes & funny::LiveChat) && !(killerBot && victimBot) &&
        moment.reaction != funny::Reaction::None && (enemy || FunnyHasHuman()) &&
        funnyRound.AllowChat(moment, level.time, g_parazitFunnyBotInterval.integer,
                             FunnyChatChance(moment.bot)))
        FunnySay(moment, false);
}

void G_ParazitFunnyBotGrenadeHit(gentity_t* attacker, gentity_t* victim) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & funny::Gestures) || !(modes & funny::LiveChat) ||
        cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE ||
        !FunnyIsBot(victim) || !FunnyPlaying(victim) || !FunnyPlaying(attacker) ||
        FunnyIsBot(attacker) || OnSameTeam(attacker, victim) || attacker == victim) return;
    const funny::Moment moment{victim->s.number, funny::Reaction::Panic, funnyRound.Next() % 3};
    if (FunnyCanSpeak(moment.bot) && FunnyCanHear(attacker, moment.bot) &&
        funnyRound.AllowChat(moment, level.time, g_parazitFunnyBotInterval.integer, FunnyChatChance(moment.bot)))
        FunnySay(moment, false, attacker);
}
void G_ParazitFunnyBotRevive(gentity_t* medic, gentity_t* patient) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!(modes & (funny::Recap | funny::LiveChat | funny::Gestures)) ||
        cvars::gameState.ivalue != GS_PLAYING || level.match_pause != PAUSE_NONE ||
        !FunnyPlaying(medic) || !FunnyPlaying(patient) || medic == patient ||
        !OnSameTeam(medic, patient) || patient->health <= 0) return;
    const bool medicBot = FunnyIsBot(medic), patientBot = FunnyIsBot(patient);
    if (!medicBot && !patientBot) return;
    const auto moment = funnyRound.Revive(medic->s.number, patient->s.number, medicBot, patientBot);
    if (medicBot != patientBot && (modes & funny::Gestures))
        funnyRound.QueueGesture(moment.bot, funny::Gesture::Salute, level.time, g_parazitFunnyBotChance.integer);
    if (!(modes & funny::LiveChat) || medicBot == patientBot) return;
    auto* teammate = medicBot ? patient : medic;
    if (FunnyCanSpeak(moment.bot) && FunnyCanHear(teammate, moment.bot) &&
        funnyRound.AllowChat(moment, level.time, g_parazitFunnyBotInterval.integer,
                             FunnyChatChance(moment.bot)))
        FunnySay(moment, false, teammate);
}

void G_ParazitFunnyBotInput(gentity_t* bot, usercmd_t& cmd) {
    const int modes = funny::Modes(g_parazitFunnyBots.integer);
    if (!FunnyIsBot(bot)) return;
    auto& state = funnyRound.slots[bot->s.number];
    if (!(modes & (funny::CelebrationHop | funny::Gestures)) && !state.funnyFeign) return;
    if (!state.funnyFeign && !funnyRound.HasHop(bot->s.number) && state.gesture == funny::Gesture::None) return;
    auto& ps = bot->client->ps;
    if (!FunnyPlaying(bot) || bot->health <= 0 || (ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW))) {
        funnyRound.CancelHop(bot->s.number);
        return;
    }
    const bool playing = cvars::gameState.ivalue == GS_PLAYING && level.match_pause == PAUSE_NONE;
    const bool idle = cmd.buttons == 0 && cmd.wbuttons == 0 && cmd.forwardmove == 0 &&
        cmd.rightmove == 0 && cmd.upmove == 0 && cmd.weapon == ps.weapon;
    if (state.funnyFeign) {
        if (!(ps.eFlags & EF_PLAYDEAD) && ps.pm_type != PM_PLAYDEAD) state.funnyFeign = false;
        else if (playing && ps.pm_type == PM_NORMAL && (!idle || !(modes & funny::Gestures) ||
            !g_playDead.integer || static_cast<std::uint32_t>(level.time) - state.feignTime >= 650u ||
            static_cast<std::int64_t>(level.time) - bot->client->lasthurt_time < 2000)) {
            // Existing PM_CheckPlayDead validates clearance on exit. Never overwrite
            // EF_PLAYDEAD, hitboxes or weapon timing; retry if clearance is blocked.
            ps.pm_type = PM_PLAYDEAD;
        }
        return;
    }
    if (!playing || ps.pm_type != PM_NORMAL || (ps.pm_flags & PMF_TIME_LOCKPLAYER)) {
        funnyRound.CancelHop(bot->s.number);
        return;
    }
    const bool safe = idle && ps.weaponstate == WEAPON_READY && ps.groundEntityNum != ENTITYNUM_NONE &&
        !(ps.pm_flags & (PMF_DUCKED | PMF_LADDER)) && !(ps.eFlags & (EF_PRONE | EF_PLAYDEAD | EF_ZOOMING)) &&
        !BG_PlayerMounted(ps.eFlags) && !bot->active && bot->waterlevel == 0 &&
        !ps.powerups[PW_REDFLAG] && !ps.powerups[PW_BLUEFLAG] &&
        static_cast<std::int64_t>(level.time) - bot->client->lasthurt_time >= 2000;
    const auto step = funnyRound.TakeGesture(bot->s.number, level.time, safe);
    switch (step) {
        case funny::GestureStep::LeanLeft: cmd.wbuttons |= WBUTTON_LEANLEFT; return;
        case funny::GestureStep::LeanRight: cmd.wbuttons |= WBUTTON_LEANRIGHT; return;
        case funny::GestureStep::Jump: cmd.upmove = 127; return;
        case funny::GestureStep::Crouch: cmd.upmove = -127; return;
        case funny::GestureStep::PlayDead:
            if (g_playDead.integer && !G_IsPoisoned(bot)) {
                G_PlayDead(bot);
                state.funnyFeign = ps.pm_type == PM_PLAYDEAD;
                state.feignTime = level.time;
            }
            return;
        default: break;
    }
    if ((modes & funny::CelebrationHop) && funnyRound.TakeHop(bot->s.number, level.time, safe))
        cmd.upmove = 127;
}

void G_ParazitFunnyBotRecap() {
    const auto moment = funnyRound.Finish(
        (funny::Modes(g_parazitFunnyBots.integer) & funny::Recap) != 0, FunnyCanSpeak);
    if (moment.reaction != funny::Reaction::None && FunnyHasHuman()) FunnySay(moment, true);
}
