#include <bgame/impl.h>
#include <game/parazit_globals.h>
#include "parazit_combat_rewards.h"
#include "parazit_best_kill_rules.h"
#include "parazit_roadmap_rules.h"
#include <game/g_parazit.h>

static void ParazitFormatCombatName(char *output, size_t outputSize, const char *input) {
	Q_strncpyz(output, input ? input : "", outputSize);
	for (unsigned char *character = reinterpret_cast<unsigned char *>(output); *character; ++character) {
		if (*character < 32 || *character == 127 || *character == '"' ||
		    *character == '\\' || *character == ';') *character = ' ';
	}
}

/************************************************************
*                                                           *
*   File: g_killingspree.c                                  *
*   Description: Functions that facilitate killing sprees   *
*   Author: Jaybird                                         *
*                                                           *
************************************************************/

/*
================================
Notes on the new 'ksmsg' command
--------------------------------
Usage: ksmsg "player name" "kills" "message"

This sends the command to client, and displays
the pulsing killing spree counter.  If it is
a losing spree, kills must be a negative number.
================================
*/

// Jaybird - Custom killing sprees
int		killspreeLevels[6] = { 5,	10,	15,	20,	25,	30 };
int		losespreeLevels[6] = { 10,	20,	30,	0,	0,	0 };

/*
===============
G_SendKillSpree
===============
*/
static void G_SendKillSpree( gentity_t *client, ks_t ksLevel, int kills ) {
	gentity_t* tent = G_TempEntity( vec3_origin, EV_KILLSPREE );
	tent->s.density = ksLevel;
	tent->s.eventParms[0] = client - g_entities;
	tent->s.eventParms[1] = kills;
	tent->r.svFlags = SVF_BROADCAST;
}

/*
===============
G_SendLoseSpree
===============
*/
static void G_SendLoseSpree( gentity_t *client, ks_t ksLevel, int kills ) {
	gentity_t* tent = G_TempEntity( vec3_origin, EV_LOSESPREE );
	tent->s.density = ksLevel;
	tent->s.eventParms[0] = client - g_entities;
	tent->s.eventParms[1] = kills;
	tent->r.svFlags = SVF_BROADCAST;
}

/*
=====================
G_InitKillSpreeLevels
Called on server load, so you cannot
change this mid-map
=====================
*/
void G_InitKillSpreeLevels() {
	int i, temp, scanned;
	int levels[6];
	qboolean valid = qtrue;

	if( *g_killSpreeLevels.string ) {
		scanned = sscanf(g_killSpreeLevels.string, "%i %i %i %i %i %i",
			&levels[0],
			&levels[1],
			&levels[2],
			&levels[3],
			&levels[4],
			&levels[5]
		);

		if( scanned == 6 ) {
			temp = 0;
			for( i = 0; i < 6; i++ ) {
				if( levels[i] < temp )
					valid = qfalse;
			}
			if( valid ) {
				for( i = 0; i < 6; i++ ) {
					killspreeLevels[i] = levels[i];
				}
			}
		}
	}

	if( *g_loseSpreeLevels.string ) {
		scanned = sscanf(g_loseSpreeLevels.string, "%i %i %i %i %i %i",
			&levels[0],
			&levels[1],
			&levels[2],
			&levels[3],
			&levels[4],
			&levels[5]
		);

		if( scanned == 6 ) {
			temp = 0;
			for( i = 0; i < 6; i++ ) {
				if( levels[i] < temp )
					valid = qfalse;
			}
			if( valid ) {
				for( i = 0; i < 6; i++ ) {
					losespreeLevels[i] = levels[i];
				}
			}
		}
	}
}

/*
============
G_FirstBlood
============
*/
void G_FirstBlood( gentity_t *ent ) {
	gentity_t *tent;

	if (!g_killingSpree.integer && !g_parazitFirstBlood.integer)
		return;
	if ( *level.firstBloodPlayer )
		return;

	Q_strncpyz(level.firstBloodPlayer,ent->client->pers.netname, sizeof(level.firstBloodPlayer));
	if (trap_Cvar_VariableIntegerValue("g_parazitNotifyFirstBlood") == 0)
		return;

	AP(va("cp \"%s ^fhad ^ffirst ^fblood!\n\" 2", ent->client->pers.netname));

	// Send sound
	tent = G_TempEntity( vec3_origin, EV_FIRSTBLOOD );
	tent->r.svFlags = SVF_BROADCAST;
}

// PARAZIT combat rewards are intentionally map-local and human-versus-human.
// This prevents bots, suicides and team kills from manufacturing rewards.
void G_ParazitCombatKill(gentity_t *attacker, gentity_t *victim) {
	if (!attacker || !attacker->client || !victim || !victim->client ||
	    cvars::gameState.ivalue != GS_PLAYING || OnSameTeam(attacker, victim) ||
	    (attacker->r.svFlags & SVF_BOT) || (victim->r.svFlags & SVF_BOT)) return;

	const int attackerSlot = attacker - g_entities;
	const int victimSlot = victim - g_entities;
	if (attackerSlot < 0 || attackerSlot >= MAX_CLIENTS || victimSlot < 0 || victimSlot >= MAX_CLIENTS) return;
	char attackerName[MAX_NETNAME], victimName[MAX_NETNAME];
	ParazitFormatCombatName(attackerName, sizeof(attackerName), attacker->client->pers.netname);
	ParazitFormatCombatName(victimName, sizeof(victimName), victim->client->pers.netname);

	if (g_parazitBounty.integer) {
		const int minimum = ParazitClampCombatSetting(g_parazitBountyMinStreak.integer, 1, 100);
		const parazitBountyUpdate_t update = ParazitUpdateBounty(
			level.parazitBountyClient, level.parazitBountyStreak, attackerSlot, victimSlot,
			attacker->client->pers.killspreekills, minimum);
		if (update.claimed) {
			const int reward = ParazitClampCombatSetting(g_parazitBountyXP.integer, 0, 100);
			if (reward) G_AddSkillPoints(attacker, SK_BATTLE_SENSE, static_cast<float>(reward));
			AP(va("cp \"^3BOUNTY CLAIMED!^7 %s ended %s's %d-kill streak.\n\" 2",
			      attackerName, victimName,
			      update.claimedStreak));
		}
		if (update.promoted) {
			AP(va("cp \"^3BOUNTY: ^7%s is now wanted (%d-kill streak).\n\" 2",
			      attackerName, attacker->client->pers.killspreekills));
		}
	}

	if (g_parazitNemesis.integer) {
		const int threshold = ParazitClampCombatSetting(g_parazitNemesisKills.integer, 2, 100);
		if (ParazitRecordNemesisKill(level.parazitNemesisKills[attackerSlot][victimSlot], threshold)) {
			const int reward = ParazitClampCombatSetting(g_parazitNemesisXP.integer, 0, 100);
			if (reward) G_AddSkillPoints(attacker, SK_BATTLE_SENSE, static_cast<float>(reward));
			AP(va("cp \"^1NEMESIS!^7 %s has defeated %s %d times.\n\" 2",
			      attackerName, victimName, threshold));
		}
	}
}

// Explicit supported direct-weapon MODs, independent of the attacker's
// currently selected weapon. Delayed damage and indirect projectiles are excluded.
static const char* G_BestKillWeapon(int mod) {
    switch (mod) {
    case MOD_LUGER: case MOD_SILENCER: case MOD_AKIMBO_LUGER:
    case MOD_AKIMBO_SILENCEDLUGER: return "Luger";
    case MOD_COLT: case MOD_SILENCED_COLT: case MOD_AKIMBO_COLT:
    case MOD_AKIMBO_SILENCEDCOLT: return "Colt";
    case MOD_MP40: return "MP40";
    case MOD_THOMPSON: return "Thompson";
    case MOD_STEN: return "Sten";
    case MOD_KAR98: return "Kar98";
    case MOD_CARBINE: return "Carbine";
    case MOD_K43: case MOD_K43_SCOPE: return "K43";
    case MOD_GARAND: case MOD_GARAND_SCOPE: return "Garand";
    case MOD_FG42: case MOD_FG42SCOPE: return "FG42";
    case MOD_MOBILE_MG42: return "MG42";
    default: return NULL;
    }
}

static void G_BestKillCheckSettings() {
    auto& best = level.parazitBestKill;
    if (best.enabledModification != g_parazitBestKill.modificationCount ||
        best.criteriaModification != g_parazitBestKillCriteria.modificationCount) {
        memset(&best, 0, sizeof(best));
        best.enabledModification = g_parazitBestKill.modificationCount;
        best.criteriaModification = g_parazitBestKillCriteria.modificationCount;
    }
}

void G_ParazitRecordBestKill(gentity_t* attacker, gentity_t* victim,
                            gentity_t* inflictor, int mod, qboolean headshot) {
    if (!g_parazitBestKill.integer || cvars::gameState.ivalue != GS_PLAYING ||
        level.intermissionQueued || level.match_pause != PAUSE_NONE ||
        !attacker || !victim || attacker == victim || attacker != inflictor ||
        !attacker->client || !victim->client || attacker->health <= 0 ||
        victim->client->suppressDamageStats ||
        ((attacker->r.svFlags | victim->r.svFlags) & SVF_BOT) ||
        attacker->client->pers.connected != CON_CONNECTED ||
        victim->client->pers.connected != CON_CONNECTED ||
        OnSameTeam(attacker, victim)) return;
    const int team = attacker->client->sess.sessionTeam;
    const int victimTeam = victim->client->sess.sessionTeam;
    if ((team != TEAM_AXIS && team != TEAM_ALLIES) ||
        (victimTeam != TEAM_AXIS && victimTeam != TEAM_ALLIES)) return;
    const char* weapon = G_BestKillWeapon(mod);
    if (!weapon) return;
    const int a = attacker - g_entities;
    const int v = victim - g_entities;
    if (a < 0 || a >= level.maxclients || a >= MAX_CLIENTS ||
        v < 0 || v >= level.maxclients || v >= MAX_CLIENTS) return;

    G_BestKillCheckSettings();
    auto& best = level.parazitBestKill;
    const bool eligible = ParazitBestKillEligibleTime(level.time,
        victim->client->pers.lastSpawnTime, best.pairTime[a][v]);
    // Count even rejected quick repeats, in either direction, to discourage
    // farming by alternating kills. No XP or permanent statistics are awarded.
    best.pairTime[a][v] = best.pairTime[v][a] = level.time;
    if (!eligible) return;
    const int metres = ParazitBestKillDistance(Distance(attacker->r.currentOrigin, victim->r.currentOrigin));
    const int score = ParazitBestKillScore(g_parazitBestKillCriteria.integer, metres, headshot != qfalse);
    if (score <= best.score) return; // earliest equal score wins
    best.score = score;
    best.metres = metres;
    best.elapsedSeconds = level.time >= level.startTime ? (level.time - level.startTime) / 1000 : 0;
    best.team = team;
    best.headshot = headshot != qfalse;
    ParazitFormatCombatName(best.player, sizeof(best.player), attacker->client->pers.netname);
    Q_strncpyz(best.weapon, weapon, sizeof(best.weapon));
}

bool G_ParazitBestKillRow(char* row, size_t size) {
    G_BestKillCheckSettings();
    const auto& best = level.parazitBestKill;
    if (!g_parazitBestKill.integer || best.score <= 0 || !best.player[0]) return false;
    // Fixed existing performance row: <=63 display bytes, even with color codes.
    // Avoid ending a truncated colored name with a dangling color prefix.
    char name[25];
    Q_strncpyz(name, best.player, sizeof(name));
    const size_t length = strlen(name);
    if (length && name[length - 1] == '^') name[length - 1] = 0;
    const int elapsed = ParazitClampCombatSetting(best.elapsedSeconds, 0, 59999);
    Com_sprintf(row, size, ";%s ^7[%s %dm%s @%d:%02d]; %d ", name, best.weapon,
        best.metres, best.headshot ? " HS" : "", elapsed / 60, elapsed % 60, best.team);
    return true;
}

void G_ParazitAnnounceMVP(void) {
	if (!g_parazitMVP.integer || cvars::gameState.ivalue != GS_PLAYING) return;

	int scores[MAX_CLIENTS] = { 0 };
	bool eligible[MAX_CLIENTS] = { false };
	for (int slot = 0; slot < level.maxclients; ++slot) {
		gclient_t* client = &level.clients[slot];
		if (client->pers.connected != CON_CONNECTED || client->sess.sessionTeam == TEAM_SPECTATOR ||
		    (g_entities[slot].r.svFlags & SVF_BOT)) continue;
		scores[slot] = client->sess.game_points;
		eligible[slot] = true;
	}
	const int winnerSlot = ParazitSelectMVP(scores, eligible, level.maxclients);
	if (winnerSlot >= 0) {
		gentity_t* winner = &g_entities[winnerSlot];
		char winnerName[MAX_NETNAME];
		ParazitFormatCombatName(winnerName, sizeof(winnerName), winner->client->pers.netname);
		AP(va("cp \"^3MATCH MVP: ^7%s (%d points)\n\" 3",
		      winnerName, scores[winnerSlot]));
	}
}

/*
================
G_UpdateLastKill
================
*/
void G_UpdateLastKill(gentity_t *ent) {
	Q_strncpyz(level.lastBloodPlayer,ent->client->pers.netname, sizeof(level.lastBloodPlayer));
}

/*
=================
G_DisplayLastKill
=================
*/
void G_DisplayLastKill() {
	// Enabled?
	if( !g_killingSpree.integer )
		return;

	// Exists?
	if( !*level.lastBloodPlayer )
		return;

	AP( va( "chat \"^3*** ^fLast kill of the match goes to ^7%s^f!\"\n", level.lastBloodPlayer ));
}

/*
==============
G_AddLoseSpree
==============
*/
void G_AddLoseSpree(gentity_t *ent) {
	int kills, i;

	if(!( ent && ent->client ))
		return;

	kills = ++ent->client->pers.losespreekills;

	// Check exit now, so that the spree still gets recorded
	if( !g_killingSpree.integer )
		return;

	// See if an announcement needs to be made
	for (i = 0; i < KS_NUMLEVELS; i++) {
		if (kills == losespreeLevels[i]) {
			G_SendLoseSpree(ent, (ks_t)i, kills);
		}
	}
}

/*
==============
G_EndLoseSpree
==============
*/
void G_EndLoseSpree(gentity_t *self) {

	// Not a player
	if (!self->client)
		return;

	// Reset the counter
	self->client->pers.losespreekills = 0;
}

/*
==============
G_AddKillSpree
==============
*/
void G_AddKillSpree(gentity_t *ent) {
	int kills, i;

	// Not a player
	if (!ent || !ent->client)
		return;

	// Increment kills
	kills = ++ent->client->pers.killspreekills;
    if (cvars::gameState.ivalue == GS_PLAYING && kills > ent->client->pers.roundAwards.bestSpree)
        ent->client->pers.roundAwards.bestSpree = kills;
    G_TrackMapRecords(ent);

	// Also update the map's longest spree
	if( kills > level.longestSpree ) {
		level.longestSpree = kills;
        Q_strncpyz(level.longestSpreeName, ent->client->pers.netname, sizeof(level.longestSpreeName));
	}

	// Not in use
	if( !g_killingSpree.integer )
		return;
	if (trap_Cvar_VariableIntegerValue("g_parazitNotifyStreak") == 0)
		return;

	// See if an announcement needs to be made
	for (i = 0; i < KS_NUMLEVELS; i++) {
		if (kills == killspreeLevels[i]) {
			G_SendKillSpree(ent, (ks_t)i, kills);
		}
	}
}

void G_LSFinalizeMap( void ) {
    G_SaveMapRecords(qtrue);
}

void G_AddMultiKill( gentity_t *ent ) {
	gentity_t* tent;

	if (!g_killingSpree.integer)
		return;

	if (ent->client->pers.multikilltime < level.time - 3000) {
		ent->client->pers.multikills = 0;
	}

	ent->client->pers.multikills++;
	if (cvars::gameState.ivalue == GS_PLAYING && !(ent->r.svFlags & SVF_BOT) &&
	    ent->client->pers.multikills >= 2) {
		int& best = ent->client->pers.roundAwards.combatKills[ROUNDAWARD_MULTIKILL];
		if (ent->client->pers.multikills > best)
			best = ent->client->pers.multikills;
	}
	ent->client->pers.multikilltime = level.time;

	if (ent->client->pers.multikills > MK_NUMLEVELS + 1 || ent->client->pers.multikills < 2)
		return;
	if (trap_Cvar_VariableIntegerValue("g_parazitNotifyMultikill") == 0)
		return;

	tent = G_TempEntity( vec3_origin, EV_MULTIKILL );
	tent->r.singleClient = ent - g_entities;
	tent->s.density = ent->client->pers.multikills - 2;
	tent->s.eventParm = ent - g_entities;
	tent->r.svFlags = SVF_SINGLECLIENT | SVF_BROADCAST;
}

/*
====================
G_ResetDamageTracking
Reset damage tracking for a player (called on spawn)
====================
*/
void G_ResetDamageTracking( gentity_t *ent ) {
	if (!ent || !ent->client)
		return;

	memset(ent->client->damageReceivedFrom, 0, sizeof(ent->client->damageReceivedFrom));
}

/*
====================
G_ProcessKillAssistance
Process kill assistances when a player dies
Awards XP and sends notification to assistants
====================
*/
void G_ProcessKillAssistance( gentity_t *victim, gentity_t *killer, int meansOfDeath ) {
	int i;
	int killerSlot = -1;
	qboolean isSuicide = qfalse;
	qboolean isTeamKill = qfalse;

	if (!victim || !victim->client)
		return;

	// Check if kill assistance is enabled
	if (!g_killAssistances.integer)
		goto cleanup;

	// Not during warmup
	if (cvars::gameState.ivalue != GS_PLAYING)
		goto cleanup;

	// Determine kill type
	if (killer && killer->client) {
		killerSlot = killer->s.number;
		if (killer == victim) {
			isSuicide = qtrue;
		} else if (OnSameTeam(victim, killer)) {
			isTeamKill = qtrue;
		}
	}

	// Check if the appropriate bitflag is set
	if (isSuicide && !(g_killAssistances.integer & KILLASSIST_SUICIDE))
		goto cleanup;
	if (isTeamKill && !(g_killAssistances.integer & KILLASSIST_TEAMKILL))
		goto cleanup;
	if (!isSuicide && !isTeamKill && !(g_killAssistances.integer & KILLASSIST_ENABLE))
		goto cleanup;

	// Process each client's damage contribution
	for (i = 0; i < MAX_CLIENTS; i++) {
		int damage = victim->client->damageReceivedFrom[i];
		gentity_t *assistant;
		float xpAward;

		// Skip if no damage
		if (damage <= 0)
			continue;

		// Skip if this is the killer
		if (i == killerSlot)
			continue;

		// Get assistant entity
		assistant = &g_entities[i];
		if (!assistant->client || !assistant->inuse)
			continue;

		// For normal kills (not teamkill, not suicide), only award assists to enemies
		// Skip if assistant is on the same team as the victim
		if (!isTeamKill && !isSuicide && OnSameTeam(victim, assistant))
			continue;

		// Configurable assist XP: 0 keeps legacy +1 (<50 damage) / +2 (>=50);
		// a positive g_parazitAssistXP configures a fixed 1-50 reward.
		const int configuredAssistXp = trap_Cvar_VariableIntegerValue("g_parazitAssistXP");
		xpAward = static_cast<float>(parazit::roadmap::AssistXp(damage, configuredAssistXp));

		// For teamkill assistances, XP is lost instead of gained
		if (isTeamKill) {
			// Only award negative XP to assistants on the same team as killer
			if (killer && killer->client && OnSameTeam(assistant, killer)) {
				xpAward = -xpAward;
			} else {
				continue;  // Skip non-teamkill assistants
			}
		}

		// Award XP (use battle sense skill)
		G_AddSkillPoints(assistant, SK_BATTLE_SENSE, xpAward);

		if (xpAward > 0) {
			parazit::recordPlayerAssist(i);
			G_ParazitCompetitiveOnAssist(i);
		}

		// Send notification to the assistant (using xassist command for top notification area)
		if (trap_Cvar_VariableIntegerValue("g_parazitNotifyAssist") == 0) {
			continue;
		}
		if (xpAward > 0) {
			trap_SendServerCommand(i, va("xassist \"^2Kill Assist! ^7(+%.0fXP)\"", xpAward));
		} else {
			trap_SendServerCommand(i, va("xassist \"^1TK Assist! ^7(%.0fXP)\"", xpAward));
		}

	}

cleanup:
	// Reset damage tracking
	G_ResetDamageTracking(victim);
}

/*
====================
G_ProcessRevive
Process revive for multi-revive tracking and announcements
====================
*/
void G_ProcessRevive( gentity_t *medic, gentity_t *patient ) {
	int multiReviveLevel;
	char *soundPath = NULL;

	if (!medic || !medic->client || !patient || !patient->client)
		return;

	// Check if revive spree options are enabled
	if (!(g_reviveSpreeOptions.integer & REVIVESPREE_ENABLE))
		return;

	// Check for multi-revive timing
	if (level.time - medic->client->lastReviveTime <= g_multiReviveTime.integer) {
		medic->client->multiReviveCount++;
	} else {
		// Announce spree end if enabled and count was high (2+ revives in quick succession)
		if ((g_reviveSpreeOptions.integer & REVIVESPREE_ANNOUNCE_END) && medic->client->multiReviveCount >= 1) {
			// Display the actual count (multiReviveCount represents consecutive revives after the first)
			trap_SendServerCommand(medic - g_entities, va("cp \"Revive spree ended! (%d revives)\" 2", medic->client->multiReviveCount + 1));
		}
		medic->client->multiReviveCount = 0;
	}

	medic->client->lastReviveTime = level.time;

	// multiReviveCount is the number of consecutive revives after the first one
	// So 1 = double revive, 2 = triple revive, etc.
	multiReviveLevel = medic->client->multiReviveCount;

	// Cap at 4 levels (mr1.wav through mr4.wav)
	if (multiReviveLevel > 4)
		multiReviveLevel = 4;

	// Announce revives if enabled (1 = double, 2 = triple, 3 = multi, 4+ = monster)
	// Use ksmsg command to display in the same location/style as killing sprees
	if ((g_reviveSpreeOptions.integer & REVIVESPREE_ANNOUNCE) && multiReviveLevel >= 1) {
		const char *multiNames[] = { "^2DOUBLE REVIVE!", "^2TRIPLE REVIVE!", "^2MULTI REVIVE!", "^2MONSTER REVIVE!" };
		int nameIndex = multiReviveLevel - 1;
		if (nameIndex > 3) nameIndex = 3;
		// Send ksmsg command to all clients (broadcasts to everyone)
		// Format: ksmsg "player name" "revive count" "message"
		// The revive count is passed as positive to display on right side (kill spree style)
		trap_SendServerCommand(-1, va("ksmsg \"%s\" \"%i\" \"%s\"", 
			medic->client->pers.netname, multiReviveLevel + 1, multiNames[nameIndex]));
	}

	// Play sound - paths: sound/multirevive/mr1.wav through mr4.wav
	// These sounds are included in the parazit pk3
	if (multiReviveLevel >= 1) {
		switch (multiReviveLevel) {
			case 1: soundPath = "sound/multirevive/mr1.wav"; break;
			case 2: soundPath = "sound/multirevive/mr2.wav"; break;
			case 3: soundPath = "sound/multirevive/mr3.wav"; break;
			default: soundPath = "sound/multirevive/mr4.wav"; break;
		}

		// Send sound event to medic's team
		G_ClientSound(medic, soundPath);
	}
}
