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

/*
 * name:	g_utils.c
 *
 * desc:	misc utility functions for game module
 *
*/

#include <game/parazit_equipment_rules.h>
#include <bgame/impl.h>
#include <bgame/ncs_transport.h>
#include <bgame/parazit_stability_rules.h>
#include <omnibot/et/g_etbot_interface.h>

namespace {

///////////////////////////////////////////////////////////////////////////////

list<gentity_t*>            __entitiesFree;
list<gentity_t*>::size_type __entitiesFreeSize = 0;

///////////////////////////////////////////////////////////////////////////////

} // namespace STATIC

typedef struct {
  char oldShader[MAX_QPATH];
  char newShader[MAX_QPATH];
  float timeOffset;
} shaderRemap_t;

#define MAX_SHADER_REMAPS 128

int remapCount = 0;
shaderRemap_t remappedShaders[MAX_SHADER_REMAPS];

/*
 * Reset the entity free list and shader remapping state.
 * This must be called during map initialization to clear stale data from
 * previous map loads, since the .so/.dll is not reloaded between map changes.
 */
void G_ResetEntityFreeList() {
    __entitiesFree.clear();
    __entitiesFreeSize = 0;
    remapCount = 0;
}

void AddRemap(const char *oldShader, const char *newShader, float timeOffset) {
	int i;

	for (i = 0; i < remapCount; i++) {
		if (Q_stricmp(oldShader, remappedShaders[i].oldShader) == 0) {
			// found it, just update this one
			strcpy(remappedShaders[i].newShader,newShader);
			remappedShaders[i].timeOffset = timeOffset;
			return;
		}
	}
	if (remapCount < MAX_SHADER_REMAPS) {
		strcpy(remappedShaders[remapCount].newShader,newShader);
		strcpy(remappedShaders[remapCount].oldShader,oldShader);
		remappedShaders[remapCount].timeOffset = timeOffset;
		remapCount++;
	}
}

const char *BuildShaderStateConfig() {
	static char	buff[MAX_STRING_CHARS*4];
	char out[(MAX_QPATH * 2) + 5];
	int i;
  
	memset(buff, 0, MAX_STRING_CHARS);
	for (i = 0; i < remapCount; i++) {
		int i1, i2;

		i1 = G_ShaderIndex(remappedShaders[i].oldShader);
		i2 = G_ShaderIndex(remappedShaders[i].newShader);

		Com_sprintf(out, (MAX_QPATH * 2) + 5, "%i=%i:%5.2f@", i1, i2, remappedShaders[i].timeOffset);
		Q_strcat( buff, sizeof( buff ), out);
	}
	return buff;
}

/*
=========================================================================

model / sound configstring indexes

NCS (NitMod ConfigStrings): models, sounds, shaders, shaderstate,
skins, and characters are stored in private mod-side buffers and
synced to clients via "ncs" server commands. This eliminates these
entries from the engine gamestate, preventing MAX_GAMESTATE_CHARS
overflow even with hundreds of maps.

=========================================================================
*/

/*
================
G_NcsIndex
Returns the NCS buffer index for a given configstring range start,
or -1 if the range is not NCS-managed.
================
*/
static int G_NcsIndex( int csStart ) {
	if ( csStart == CS_MODELS )				return NCS_MODELS;
	if ( csStart == CS_SOUNDS )				return NCS_SOUNDS;
	if ( csStart == CS_SHADERS )			return NCS_SHADERS;
	if ( csStart == CS_SKINS )				return NCS_SKINS;
	if ( csStart == CS_CHARACTERS )			return NCS_CHARACTERS;
	if ( csStart == CS_MULTI_SPAWNTARGETS )	return NCS_MULTI_SPAWNTARGETS;
	if ( csStart == CS_OID_TRIGGERS )		return NCS_OID_TRIGGERS;
	if ( csStart == CS_OID_DATA )			return NCS_OID_DATA;
	if ( csStart == CS_FIRETEAMS )			return NCS_FIRETEAMS;
	return -1;
}

/*
================
G_NcsSetConfigstring
Sets an NCS entry and broadcasts it to all connected clients.
================
*/
void G_NcsSetConfigstring( int ncsIndex, const char *value ) {
	if ( ncsIndex < 0 || ncsIndex >= NCS_MAX ) {
		G_Error( "G_NcsSetConfigstring: bad index %i\n", ncsIndex );
	}
	if ( !value ) {
		value = "";
	}

    // Reject invalid transport data before replacing the last usable value.
    if (!ParazitNcsValueFits(ncsIndex, value)) {
        G_Printf("^3NCS entry %d rejected: invalid quoting or command exceeds 1022 bytes.\n", ncsIndex);
        return;
    }

	// Only update if the value changed
	if ( strcmp( level.ncs[ncsIndex], value ) == 0 ) {
		return;
	}

	Q_strncpyz( level.ncs[ncsIndex], value, NCS_STRING_SIZE );

	// Mark as dirty for deferred broadcast in G_ProcessPendingCommands()
	level.ncsDirty[ncsIndex] = qtrue;
}

/*
================
G_NcsGetConfigstring
Reads an NCS entry into a buffer.
================
*/
void G_NcsGetConfigstring( int ncsIndex, char *buffer, int bufferSize ) {
	if ( ncsIndex < 0 || ncsIndex >= NCS_MAX ) {
		G_Error( "G_NcsGetConfigstring: bad index %i\n", ncsIndex );
	}
	Q_strncpyz( buffer, level.ncs[ncsIndex], bufferSize );
}

/*
================
G_XSetConfigstring
NCS-aware configstring set: routes NCS-managed virtual indices (CS_MULTI_SPAWNTARGETS,
CS_OID_TRIGGERS, CS_OID_DATA, CS_FIRETEAMS, CS_MODELS, etc.) to the NCS system,
and all other indices to engine trap_SetConfigstring.
================
*/
void G_XSetConfigstring( int csIndex, const char *value ) {
	int ncsBase;
	// Check if this is an NCS-managed range by trying to map the base
	if ( csIndex >= CS_MULTI_SPAWNTARGETS && csIndex < CS_MULTI_SPAWNTARGETS + MAX_MULTI_SPAWNTARGETS ) {
		ncsBase = NCS_MULTI_SPAWNTARGETS + (csIndex - CS_MULTI_SPAWNTARGETS);
	} else if ( csIndex >= CS_OID_TRIGGERS && csIndex < CS_OID_TRIGGERS + MAX_OID_TRIGGERS ) {
		ncsBase = NCS_OID_TRIGGERS + (csIndex - CS_OID_TRIGGERS);
	} else if ( csIndex >= CS_OID_DATA && csIndex < CS_OID_DATA + MAX_OID_TRIGGERS ) {
		ncsBase = NCS_OID_DATA + (csIndex - CS_OID_DATA);
	} else if ( csIndex >= CS_FIRETEAMS && csIndex < CS_FIRETEAMS + MAX_FIRETEAMS ) {
		ncsBase = NCS_FIRETEAMS + (csIndex - CS_FIRETEAMS);
	} else {
		// Not NCS-managed, use engine
		trap_SetConfigstring( csIndex, value );
		return;
	}
	G_NcsSetConfigstring( ncsBase, value );
}

/*
================
G_XGetConfigstring
NCS-aware configstring get: routes NCS-managed virtual indices to the NCS buffer,
and all other indices to engine trap_GetConfigstring.
================
*/
void G_XGetConfigstring( int csIndex, char *buffer, int bufferSize ) {
	int ncsBase;
	if ( csIndex >= CS_MULTI_SPAWNTARGETS && csIndex < CS_MULTI_SPAWNTARGETS + MAX_MULTI_SPAWNTARGETS ) {
		ncsBase = NCS_MULTI_SPAWNTARGETS + (csIndex - CS_MULTI_SPAWNTARGETS);
	} else if ( csIndex >= CS_OID_TRIGGERS && csIndex < CS_OID_TRIGGERS + MAX_OID_TRIGGERS ) {
		ncsBase = NCS_OID_TRIGGERS + (csIndex - CS_OID_TRIGGERS);
	} else if ( csIndex >= CS_OID_DATA && csIndex < CS_OID_DATA + MAX_OID_TRIGGERS ) {
		ncsBase = NCS_OID_DATA + (csIndex - CS_OID_DATA);
	} else if ( csIndex >= CS_FIRETEAMS && csIndex < CS_FIRETEAMS + MAX_FIRETEAMS ) {
		ncsBase = NCS_FIRETEAMS + (csIndex - CS_FIRETEAMS);
	} else {
		// Not NCS-managed, use engine
		trap_GetConfigstring( csIndex, buffer, bufferSize );
		return;
	}
	G_NcsGetConfigstring( ncsBase, buffer, bufferSize );
}

/*
================
G_FindConfigstringIndex

Uses NCS (private mod storage) for models/sounds/shaders/skins/characters/spawntargets/OID/fireteams.
Uses engine configstrings for all other ranges.
================
*/
int G_FindConfigstringIndex( const char *name, int start, int max, qboolean create ) {
	int		i;
	int		ncsBase;

	if ( !name || !name[0] ) {
		return 0;
	}

	// Check if this range is NCS-managed
	ncsBase = G_NcsIndex( start );
	if ( ncsBase >= 0 ) {
		// NCS path: search private buffer
		for ( i = 1; i < max; i++ ) {
			if ( !level.ncs[ncsBase + i][0] ) {
				break;
			}
			if ( !strcmp( level.ncs[ncsBase + i], name ) ) {
				return i;
			}
		}

		if ( !create ) {
			return 0;
		}

		if ( i == max ) {
			G_Error( "G_FindConfigstringIndex: overflow" );
		}

		G_NcsSetConfigstring( ncsBase + i, name );
		return i;
	}

	// Standard engine configstring path
	char	s[MAX_STRING_CHARS];
	for ( i = 1; i < max; i++ ) {
		trap_GetConfigstring( start + i, s, sizeof( s ) );
		if ( !s[0] ) {
			break;
		}
		if ( !strcmp( s, name ) ) {
			return i;
		}
	}

	if ( !create ) {
		return 0;
	}

	if ( i == max ) {
		G_Error( "G_FindConfigstringIndex: overflow" );
	}

	trap_SetConfigstring( start + i, name );

	return i;
}

int G_ModelIndex( char *name ) {
	return G_FindConfigstringIndex (name, CS_MODELS, MAX_MODELS, qtrue);
}

int G_SoundIndex( const char *name ) {
	return G_FindConfigstringIndex (name, CS_SOUNDS, MAX_SOUNDS, qtrue);
}

int G_SkinIndex( const char *name ) {
	return G_FindConfigstringIndex (name, CS_SKINS, MAX_CS_SKINS, qtrue);
}

int G_ShaderIndex( char *name ) {
	return G_FindConfigstringIndex (name, CS_SHADERS, MAX_CS_SHADERS, qtrue);
}

int G_CharacterIndex( const char *name ) {
	return G_FindConfigstringIndex (name, CS_CHARACTERS, MAX_CHARACTERS, qtrue);
}

int G_StringIndex( const char* string ) {
	return G_FindConfigstringIndex( string, CS_STRINGS, MAX_CSSTRINGS, qtrue );
}

//=====================================================================


/*
================
G_TeamCommand

Broadcasts a command to only a specific team
================
*/
void G_TeamCommand( team_t team, char *cmd ) {
	int		i;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected == CON_CONNECTED ) {
			if ( level.clients[i].sess.sessionTeam == team ) {
				trap_SendServerCommand( i, va("%s", cmd ));
			}
		}
	}
}


/*
=============
G_Find

Searches all active entities for the next one that holds
the matching string at fieldofs (use the FOFS() macro) in the structure.

Searches beginning at the entity after from, or the beginning if NULL
NULL will be returned if the end of the list is reached.

=============
*/
gentity_t *G_Find (gentity_t *from, int fieldofs, const char *match)
{
	char	*s;
	gentity_t *max = &g_entities[level.num_entities];

	if (!from)
		from = g_entities;
	else
		from++;


	for ( ; from < max ; from++) {
		if (!from->inuse)
			continue;
		s = *(char **) ((byte *)from + fieldofs);
		if (!s)
			continue;
		if (!Q_stricmp (s, match))
			return from;
	}

	return NULL;
}

/*
=============
G_FindByTargetname
=============
*/
gentity_t* G_FindByTargetname(gentity_t *from, const char* match) {
	gentity_t* max = &g_entities[level.num_entities];
	int hash = BG_StringHashValue( match );

	if (!from) {
		from = g_entities;
	} else {
		from++;
	}

	for ( ; from < max ; from++) {
		if( !from->inuse ) {
			continue;
		}

		if( from->targetnamehash == hash && !Q_stricmp( from->targetname, match ) ) {
			return from;
		}
	}

	return NULL;
}

// digibob: this version should be used for loops, saves the constant hash building
gentity_t* G_FindByTargetnameFast(gentity_t *from, const char* match, int hash) {
	gentity_t* max = &g_entities[level.num_entities];

	if (!from) {
		from = g_entities;
	} else {
		from++;
	}

	for ( ; from < max ; from++) {
		if( !from->inuse ) {
			continue;
		}

		if( from->targetnamehash == hash && !Q_stricmp( from->targetname, match ) ) {
			return from;
		}
	}

	return NULL;
}
/*
=============
G_PickTarget

Selects a random entity from among the targets
=============
*/
#define MAXCHOICES	32

gentity_t *G_PickTarget (char *targetname)
{
	gentity_t	*ent = NULL;
	int		num_choices = 0;
	gentity_t	*choice[MAXCHOICES];

	if (!targetname)
	{
		//G_Printf("G_PickTarget called with NULL targetname\n");
		return NULL;
	}

	while(1)
	{
		ent = G_FindByTargetname (ent, targetname);
		if (!ent)
			break;
		choice[num_choices++] = ent;
		if (num_choices == MAXCHOICES)
			break;
	}

	if (!num_choices)
	{
		G_Printf("G_PickTarget: target %s not found\n", targetname);
		return NULL;
	}

	return choice[rand() % num_choices];
}

qboolean G_AllowTeamsAllowed( gentity_t *ent, gentity_t *activator ) {
	if( ent->allowteams && activator && activator->client ) {
		if( activator->client->sess.sessionTeam != TEAM_SPECTATOR ) {
			int checkTeam = activator->client->sess.sessionTeam;

			if( !(ent->allowteams & checkTeam) ) {
				if( (ent->allowteams & ALLOW_DISGUISED_CVOPS) && activator->client->ps.powerups[PW_OPS_DISGUISED] ) {
					if( checkTeam == TEAM_AXIS )
						checkTeam = TEAM_ALLIES;
					else if( checkTeam == TEAM_ALLIES )
						checkTeam = TEAM_AXIS;
				}

				if( !(ent->allowteams & checkTeam) )
					return qfalse;
			}
		}
	}

	return qtrue;
}

/*
=============
G_UseEntity

Added to allow more checking on what uses what
=============
*/
void G_UseEntity( gentity_t *ent, gentity_t *other, gentity_t *activator ) {

	// check for allowteams
	if( !G_AllowTeamsAllowed( ent, activator ) ) {
		return;
	}

	// Woop we got through, let's use the entity
	ent->use( ent, other, activator );
}

/*
==============================
G_UseTargets

"activator" should be set to the entity that initiated the firing.

Search for (string)targetname in all entities that
match (string)self.target and call their .use function

==============================
*/
void G_UseTargets( gentity_t *ent, gentity_t *activator ) {
	gentity_t		*t;
	int				hash;
	
	if ( !ent ) {
		return;
	}

	if ( !ent->target ) {
		return;
	}

	t = NULL;
	hash = BG_StringHashValue( ent->target );
	while ( (t = G_FindByTargetnameFast( t, ent->target, hash )) != NULL ) {
		if ( t == ent ) {
			G_Printf ("WARNING: Entity used itself.\n");
		} else {
			if ( t->use ) {
				//G_Printf ("ent->classname %s ent->targetname %s t->targetname %s t->s.number %d\n", ent->classname, ent->targetname, t->targetname, t->s.number);

				t->flags |= (ent->flags & FL_KICKACTIVATE);	// (SA) If 'ent' was kicked to activate, pass this along to it's targets.
															//		It may become handy to put a "KICKABLE" flag in ents so that it knows whether to pass this along or not
															//		Right now, the only situation where it would be weird would be an invisible_user that is a 'button' near
															//		a rotating door that it triggers.  Kick the switch and the door next to it flies open.

				t->flags |= (ent->flags & FL_SOFTACTIVATE);	// (SA) likewise for soft activation

				if (	activator &&
						(	(Q_stricmp (t->classname, "func_door") == 0) ||
							(Q_stricmp (t->classname, "func_door_rotating") == 0)
						)
					) {
					// check door usage rules before allowing any entity to trigger a door open
					G_TryDoor(t, ent, activator);		// (door,other,activator)
				} else {
					G_UseEntity( t, ent, activator );
				}
			}
		}
		if ( !ent->inuse ) {
			G_Printf("entity was removed while using targets\n");
			return;
		}
	}
}


/*
=============
TempVector

This is just a convenience function
for making temporary vectors for function calls
=============
*/
/*
float	*tv( float x, float y, float z ) {
	static	int		index;
	static	vec3_t	vecs[8];
	float	*v;

	// use an array so that multiple tempvectors won't collide
	// for a while
	v = vecs[index];
	index = (index + 1)&7;

	v[0] = x;
	v[1] = y;
	v[2] = z;

	return v;
}
*/

/*
=============
VectorToString

This is just a convenience function
for printing vectors
=============
*/
char	*vtos( const vec3_t v ) {
	static	int		index;
	static	char	str[8][32];
	char	*s;

	// use an array so that multiple vtos won't collide
	s = str[index];
	index = (index + 1)&7;

	Com_sprintf (s, 32, "(%i %i %i)", (int)v[0], (int)v[1], (int)v[2]);

	return s;
}
char	*vtosf( const vec3_t v ) {
	static	int		index;
	static	char	str[8][64];
	char	*s;

	// use an array so that multiple vtos won't collide
	s = str[index];
	index = (index + 1)&7;

	Com_sprintf (s, 64, "(%f %f %f)", v[0], v[1], v[2]);

	return s;
}


/*
===============
G_SetMovedir

The editor only specifies a single value for angles (yaw),
but we have special constants to generate an up or down direction.
Angles will be cleared, because it is being used to represent a direction
instead of an orientation.
===============
*/
void G_SetMovedir( vec3_t angles, vec3_t movedir ) {
	static vec3_t VEC_UP		= {0, -1, 0};
	static vec3_t MOVEDIR_UP	= {0, 0, 1};
	static vec3_t VEC_DOWN		= {0, -2, 0};
	static vec3_t MOVEDIR_DOWN	= {0, 0, -1};

	if ( VectorCompare (angles, VEC_UP) ) {
		VectorCopy (MOVEDIR_UP, movedir);
	} else if ( VectorCompare (angles, VEC_DOWN) ) {
		VectorCopy (MOVEDIR_DOWN, movedir);
	} else {
		AngleVectors (angles, movedir, NULL, NULL);
	}
	VectorClear( angles );
}

void G_InitGentity( gentity_t *e ) {
	e->inuse = qtrue;
	e->classname = "noclass";
	e->s.number = e - g_entities;
	e->r.ownerNum = ENTITYNUM_NONE;
	e->aiInactive = 0xffffffff;
	e->nextthink = 0;
	memset(e->goalPriority, 0, sizeof(e->goalPriority));
	e->free = NULL;

	// RF, init scripting
	e->scriptStatus.scriptEventIndex = -1;
	// inc the spawncount
	e->spawnCount++;
	// mark the time
	e->spawnTime = level.time;

	// Notify omni-bot
	Bot_Queue_EntityCreated(e);
}

/*
 * Spawn a new game entity.
 * Either finds a free entity or expands the level's current high watermark
 * and uses that one.
 *
 * The slots from 0 to MAX_CLIENTS-1 are always reserved for clients, and will
 * never be used by anything else.
 *
 * We now use a linked-list and avoid re-using an entity as long as possible
 * since we add free entities to back of list, and pull from front.
 */
int G_AvailableEntitySlots() {
    return static_cast<int>(__entitiesFreeSize) + ENTITYNUM_MAX_NORMAL - level.num_entities;
}

bool G_CanSpawnOptionalEntity() {
    // Leave slots for map scripts, projectiles, and their events.
    return ParazitHasOptionalEntityCapacity( G_AvailableEntitySlots() );
}

namespace {
void ReclaimExpiredEvents() {
    static bool reclaiming = false;
    if (reclaiming) return;
    reclaiming = true;
    // These events are already invalid for snapshots. Never evict a live
    // projectile, objective, dropped weapon, or an event from this frame.
    for (int i = MAX_CLIENTS; i < level.num_entities; ++i) {
        gentity_t* ent = &g_entities[i];
        if (ent->inuse && ent->s.eType >= ET_EVENTS && !ent->free &&
            ent->freeAfterEvent && !ent->neverFree &&
            ent->eventTime < level.time && level.time - ent->eventTime > EVENT_VALID_MSEC)
            G_FreeEntity(ent);
    }
    reclaiming = false;
}
} // namespace

bool G_ReserveEntitySlots(int reserve, const char* purpose) {
    if (G_AvailableEntitySlots() <= reserve) ReclaimExpiredEvents();
    if (G_AvailableEntitySlots() > reserve) return true;
    static int nextNotice = 0;
    if (g_debugAlloc.integer && (level.time >= nextNotice || nextNotice > level.time + 5000)) {
        G_LogPrintf("Entity budget: suppressing %s, %d free slots (reserve %d)\n",
            purpose, G_AvailableEntitySlots(), reserve);
        nextNotice = level.time + 5000;
    }
    return false;
}

gentity_t* G_TryTempEntity(const vec3_t origin, int event) {
    // Keep room for a full client frame of gameplay and critical events.
    if (!G_ReserveEntitySlots(MAX_CLIENTS * 2, "impact effect")) return NULL;
    return G_TempEntity(origin, event);
}

gentity_t*
G_Spawn()
{
    stats::entitySpawn.sample( 1 );

    if (G_AvailableEntitySlots() == 0) ReclaimExpiredEvents();

    gentity_t* e;

    if (__entitiesFreeSize) {
         e = __entitiesFree.front();
         __entitiesFree.pop_front();
         __entitiesFreeSize--;
         G_InitGentity( e );
         return e;
    }

    if (level.num_entities >= ENTITYNUM_MAX_NORMAL) {
		for (int i = 0; i < MAX_GENTITIES; i++)
            G_Printf( "%4d: %s\n", i, g_entities[i].classname );
		G_Error( "G_Spawn: no free entities" );
        return 0; // never reached
    }

    e = &g_entities[ level.num_entities++ ];
    G_InitGentity( e );

    // let the server system know that there are more entities
    trap_LocateGameData( g_entities, level.num_entities, sizeof( gentity_t ), 
        &level.clients[0].ps, sizeof( level.clients[0] ) );

    return e;
}

/*
 * Free an entity and place it on the free list.
 */
void
G_FreeEntity( gentity_t* e )
{
    stats::entityFree.sample( 1 );

	Bot_Event_EntityDeleted(e);

    if (e->free)
        e->free( e );

    trap_UnlinkEntity( e );  // unlink from world

    if (e->neverFree)
        return;

    int oldsc = e->spawnCount;

    memset(e, 0, sizeof(*e) );

    e->classname  = "freed";
    e->freetime   = level.time;
    e->inuse      = qfalse;
    e->spawnCount = oldsc;

    __entitiesFree.push_back( e );
    __entitiesFreeSize++;
}

/*
=================
G_TempEntity

Spawns an event entity that will be auto-removed
The origin will be snapped to save net bandwidth, so care
must be taken if the origin is right on a surface (snap towards start vector first)
=================
*/
gentity_t *G_TempEntity( const vec3_t origin, int event ) {
	gentity_t		*e;
	vec3_t		snapped;

	e = G_Spawn();
	e->s.eType = (entityType_t)( ET_EVENTS + event );

	e->classname = "tempEntity";
	e->eventTime = level.time;
	e->r.eventTime = level.time;
	e->freeAfterEvent = qtrue;

	VectorCopy( origin, snapped );
	SnapVector( snapped );		// save network bandwidth
	G_SetOrigin( e, snapped );

	// find cluster for PVS
	trap_LinkEntity( e );

	return e;
}

gentity_t* G_PopupMessage( popupMessageType_t type ) {
	gentity_t* e;

	e = G_Spawn();
	e->s.eType = (entityType_t)( ET_EVENTS + EV_POPUPMESSAGE );
	e->classname = "messageent";
	e->eventTime = level.time;
	e->r.eventTime = level.time;
	e->freeAfterEvent = qtrue;
	e->r.svFlags = SVF_BROADCAST;
	e->s.effect1Time = type;

	// find cluster for PVS
	trap_LinkEntity( e );

	return e;
}




/*
==============================================================================

Kill box

==============================================================================
*/

/*
=================
G_KillBox

Kills all entities that would touch the proposed new positioning
of ent.  Ent should be unlinked before calling this!
=================
*/
void G_KillBox (gentity_t *ent) {
	int			i, num;
	int			touch[MAX_GENTITIES];
	gentity_t	*hit;
	vec3_t		mins, maxs;

	VectorAdd( ent->client->ps.origin, ent->r.mins, mins );
	VectorAdd( ent->client->ps.origin, ent->r.maxs, maxs );
	num = trap_EntitiesInBox( mins, maxs, touch, MAX_GENTITIES );

	for (i=0 ; i<num ; i++) {
		hit = &g_entities[touch[i]];
		if ( !hit->client ) {
			continue;
		}
		if ( !hit->r.linked ) {	// RF, inactive AI shouldn't be gibbed
			continue;
		}

		// nail it
		G_Damage ( hit, ent, ent, NULL, NULL,
			100000, DAMAGE_NO_PROTECTION, MOD_TELEFRAG);
	}

}

//==============================================================================

/*
===============
G_AddPredictableEvent

Use for non-pmove events that would also be predicted on the
client side: jumppads and item pickups
Adds an event+parm and twiddles the event counter
===============
*/
void G_AddPredictableEvent( gentity_t *ent, int event, int eventParm ) {
	if ( !ent->client ) {
		return;
	}
	BG_AddPredictableEventToPlayerstate( event, eventParm, &ent->client->ps );
}


/*
===============
G_AddEvent

Adds an event+parm and twiddles the event counter
===============
*/
void G_AddEvent( gentity_t *ent, int event, int eventParm ) {
//	int		bits;

	if ( !event ) {
		G_Printf( "G_AddEvent: zero event added for entity %i\n", ent->s.number );
		return;
	}

	// Ridah, use the sequential event list
	if ( ent->client ) {
		// NERVE - SMF - commented in - externalEvents not being handled properly in Wolf right now
		ent->client->ps.events[ent->client->ps.eventSequence & (MAX_EVENTS-1)] = event;
		ent->client->ps.eventParms[ent->client->ps.eventSequence & (MAX_EVENTS-1)] = eventParm;
		ent->client->ps.eventSequence++;
		// -NERVE - SMF

		// NERVE - SMF - commented out
//		bits = ent->client->ps.externalEvent & EV_EVENT_BITS;
//		bits = ( bits + EV_EVENT_BIT1 ) & EV_EVENT_BITS;
//		ent->client->ps.externalEvent = event | bits;
//		ent->client->ps.externalEventParm = eventParm;
//		ent->client->ps.externalEventTime = level.time;
		// -NERVE - SMF
	} else {
		// NERVE - SMF - commented in - externalEvents not being handled properly in Wolf right now
		ent->s.events[ent->s.eventSequence & (MAX_EVENTS-1)] = event;
		ent->s.eventParms[ent->s.eventSequence & (MAX_EVENTS-1)] = eventParm;
		ent->s.eventSequence++;
		// -NERVE - SMF

		// NERVE - SMF - commented out
//		bits = ent->s.event & EV_EVENT_BITS;
//		bits = ( bits + EV_EVENT_BIT1 ) & EV_EVENT_BITS;
//		ent->s.event = event | bits;
//		ent->s.eventParm = eventParm;
		// -NERVE - SMF
	}
	ent->eventTime = level.time;
	ent->r.eventTime = level.time;
}


/*
=============
G_Sound

  Ridah, removed channel parm, since it wasn't used, and could cause confusion
=============
*/
void G_Sound( gentity_t *ent, int soundIndex ) {
	gentity_t	*te;

	te = G_TempEntity( ent->r.currentOrigin, EV_GENERAL_SOUND );
	te->s.eventParm = soundIndex;
}

/*
=============
G_AnimScriptSound
=============
*/
void G_AnimScriptSound( int soundIndex, vec3_t org, int client ) {
	gentity_t *e;
	e = &g_entities[client];
	G_AddEvent( e, EV_GENERAL_SOUND, soundIndex );
}

//==============================================================================


/*
================
G_SetOrigin

Sets the pos trajectory for a fixed position
================
*/
void G_SetOrigin( gentity_t *ent, vec3_t origin, bool snap ) {
	VectorCopy( origin, ent->s.pos.trBase );
	ent->s.pos.trType = TR_STATIONARY;
	ent->s.pos.trTime = 0;
	ent->s.pos.trDuration = 0;
	VectorClear( ent->s.pos.trDelta );

	VectorCopy( origin, ent->r.currentOrigin );

	if( ent->client ) {
		VectorCopy( origin, ent->client->ps.origin );
	}

    if (snap && cvars::g_snap.ivalue & G_SNAP_ITEMS_POS) {
        SnapVector(ent->s.pos.trBase);
        SnapVector(ent->s.pos.trDelta);
    }
}


/*
==============
G_SetAngle
==============
*/
void G_SetAngle( gentity_t *ent, const vec3_t angle, bool snap ) {

	VectorCopy (angle, ent->s.apos.trBase);
	ent->s.apos.trType = TR_STATIONARY;
	ent->s.apos.trTime = 0;
	ent->s.apos.trDuration = 0;
	VectorClear( ent->s.apos.trDelta );

	VectorCopy (angle, ent->r.currentAngles); 

    if (snap && cvars::g_snap.ivalue & G_SNAP_ITEMS_APOS) {
        SnapVector(ent->s.apos.trBase);
        SnapVector(ent->s.apos.trDelta);
    }
}

/*
====================
infront
====================
*/

qboolean infront (gentity_t *self, gentity_t *other)
{
	vec3_t	vec;
	float	dot;
	vec3_t	forward;
	
	AngleVectors (self->s.angles, forward, NULL, NULL);
	VectorSubtract (other->r.currentOrigin, self->r.currentOrigin, vec);
	VectorNormalize (vec);
	dot = DotProduct (vec, forward);
	// G_Printf( "other %5.2f\n",	dot);
	if (dot > 0.0)
		return qtrue;
	return qfalse;
}

//RF, tag connections
/*
==================
G_ProcessTagConnect
==================
*/
void G_ProcessTagConnect( gentity_t *ent, qboolean clearAngles ) {
	if (!*ent->tagName) {
		G_Error("G_ProcessTagConnect: NULL ent->tagName\n");
	}
	if (!ent->tagParent) {
		G_Error("G_ProcessTagConnect: NULL ent->tagParent\n");
	}
	G_FindConfigstringIndex( va("%i %i %s", ent->s.number, ent->tagParent->s.number, ent->tagName), CS_TAGCONNECTS, MAX_TAGCONNECTS, qtrue );
	ent->s.eFlags |= EF_TAGCONNECT;

	if(ent->client) {
		ent->client->ps.eFlags |= EF_TAGCONNECT;
		ent->client->ps.eFlags &= ~EF_PRONE_MOVING;
		ent->client->ps.eFlags &= ~EF_PRONE;
		ent->s.eFlags &= ~EF_PRONE_MOVING;
		ent->s.eFlags &= ~EF_PRONE;

	}

	if (clearAngles) {
		// clear out the angles so it always starts out facing the tag direction
		VectorClear( ent->s.angles );
		VectorCopy( ent->s.angles, ent->s.apos.trBase );
		ent->s.apos.trTime = level.time;
		ent->s.apos.trDuration = 0;
		ent->s.apos.trType = TR_STATIONARY;
		VectorClear( ent->s.apos.trDelta );
		VectorClear( ent->r.currentAngles );
	}
}

/*
================
DebugLine

  debug polygons only work when running a local game
  with r_debugSurface set to 2
================
*/
int DebugLine(vec3_t start, vec3_t end, int color) {
	vec3_t points[4], dir, cross, up = {0, 0, 1};
	float dot;

	VectorCopy(start, points[0]);
	VectorCopy(start, points[1]);
	//points[1][2] -= 2;
	VectorCopy(end, points[2]);
	//points[2][2] -= 2;
	VectorCopy(end, points[3]);


	VectorSubtract(end, start, dir);
	VectorNormalize(dir);
	dot = DotProduct(dir, up);
	if (dot > 0.99 || dot < -0.99) {
		VectorSet(cross, 1, 0, 0);
	} else {
		CrossProduct(dir, up, cross);
	}

	VectorNormalize(cross);

	VectorMA(points[0], 2, cross, points[0]);
	VectorMA(points[1], -2, cross, points[1]);
	VectorMA(points[2], -2, cross, points[2]);
	VectorMA(points[3], 2, cross, points[3]);

	return trap_DebugPolygonCreate(color, 4, points);
}

/*
================
G_SetEntState

  sets the entstate of an entity.
================
*/
void G_SetEntState( gentity_t *ent, entState_t state ) {
	if( ent->entstate == state ) {
		G_DPrintf( "entity %i already in desired state [%i]\n", ent->s.number, state );
		return;
	}

	switch( state ) {
	case STATE_DEFAULT:				if( ent->entstate == STATE_UNDERCONSTRUCTION ) {
										ent->clipmask = ent->realClipmask;
										ent->r.contents = ent->realContents;
										if( !ent->realNonSolidBModel )
											ent->s.eFlags &= ~EF_NONSOLID_BMODEL;
									}

									ent->entstate = STATE_DEFAULT;
									ent->s.powerups = STATE_DEFAULT;

									if( ent->s.eType == ET_WOLF_OBJECTIVE) {
										char cs[MAX_STRING_CHARS];
										G_XGetConfigstring( ent->count, cs, sizeof(cs) );
										ent->count2 &= ~256;
										Info_SetValueForKey( cs, "t", va( "%i", ent->count2 ) );
										G_XSetConfigstring( ent->count, cs );
									}

									if( ent->s.eType != ET_COMMANDMAP_MARKER )
										trap_LinkEntity( ent );

									// deal with any entities in the solid
									{
										int listedEntities, e;
										int entityList[MAX_GENTITIES];
										gentity_t *check, *block;

										listedEntities = trap_EntitiesInBox( ent->r.absmin, ent->r.absmax, entityList, MAX_GENTITIES );

										for( e = 0; e < listedEntities; e++ ) {
											check = &g_entities[entityList[e]];

											// ignore everything but items, players and missiles (grenades too)
											if( check->s.eType != ET_MISSILE && check->s.eType != ET_ITEM && check->s.eType != ET_PLAYER && !check->physicsObject ) {
												continue;
											}

											if( (block = G_TestEntityPosition(check)) == NULL )
												continue;

											if( block != ent )
												// the entity is blocked by another entity - that block this should take care of this itself
												continue;

											if( check->client || check->s.eType == ET_CORPSE ) {
												// gibs anything player like
												G_Damage( check, ent, ent, NULL, NULL, 9999, DAMAGE_NO_PROTECTION, MOD_CRUSH_CONSTRUCTIONDEATH_NOATTACKER );
											} else if( check->s.eType == ET_ITEM && check->item->giType == IT_TEAM ) {
												// see if it's a critical entity, one that we can't just simply kill (basically flags)
												Team_DroppedFlagThink( check );
											} else {
												// remove the landmine from both teamlists
												if ( check->s.eType == ET_MISSILE && (check->methodOfDeath == MOD_LANDMINE || check->methodOfDeath == MOD_POISON_GAS)) {
													mapEntityData_t	*mEnt;

													if((mEnt = G_FindMapEntityData(&mapEntityData[0], check-g_entities)) != NULL) {
														G_FreeMapEntityData( &mapEntityData[0], mEnt );
													}

													if((mEnt = G_FindMapEntityData(&mapEntityData[1], check-g_entities)) != NULL) {
														G_FreeMapEntityData( &mapEntityData[1], mEnt );
													}
												}

												// just get rid of it
												G_TempEntity( check->s.origin, EV_ITEM_POP );
												G_FreeEntity( check );
											}
										}
									}
									break;
	case STATE_UNDERCONSTRUCTION:	ent->entstate = STATE_UNDERCONSTRUCTION;
									ent->s.powerups = STATE_UNDERCONSTRUCTION;
									ent->realClipmask = ent->clipmask;
									if( ent->s.eType != ET_CONSTRUCTIBLE )	// don't make nonsolid as we want to make them partially solid for staged construction
									ent->clipmask = 0;
									ent->realContents = ent->r.contents;
									if( ent->s.eType != ET_CONSTRUCTIBLE )
									ent->r.contents = 0;
									if( ent->s.eFlags & EF_NONSOLID_BMODEL )
										ent->realNonSolidBModel = qtrue;
									else
										if( ent->s.eType != ET_CONSTRUCTIBLE )
										ent->s.eFlags |= EF_NONSOLID_BMODEL;

									if( !Q_stricmp( ent->classname, "misc_mg42" ) ) {
										// stop using the mg42
										mg42_stopusing( ent );
									}

									if( ent->s.eType == ET_COMMANDMAP_MARKER ) {
										mapEntityData_t	*mEnt;

										if((mEnt = G_FindMapEntityData(&mapEntityData[0], ent-g_entities)) != NULL) {
											G_FreeMapEntityData( &mapEntityData[0], mEnt );
										}
										if((mEnt = G_FindMapEntityData(&mapEntityData[1], ent-g_entities)) != NULL ) {
											G_FreeMapEntityData( &mapEntityData[1], mEnt );
										}
									}

									trap_LinkEntity( ent );
									break;
	case STATE_INVISIBLE:			if( ent->entstate == STATE_UNDERCONSTRUCTION ) {
										ent->clipmask = ent->realClipmask;
										ent->r.contents = ent->realContents;
										if( !ent->realNonSolidBModel )
											ent->s.eFlags &= ~EF_NONSOLID_BMODEL;
									}

									ent->entstate = STATE_INVISIBLE;
									ent->s.powerups = STATE_INVISIBLE;

									if( !Q_stricmp( ent->classname, "misc_mg42" ) ) {
										mg42_stopusing( ent );
									} else if( ent->s.eType == ET_WOLF_OBJECTIVE ) {
										char cs[MAX_STRING_CHARS];
										G_XGetConfigstring( ent->count, cs, sizeof(cs) );
										ent->count2 |= 256;
										Info_SetValueForKey( cs, "t", va( "%i", ent->count2 ) );
										G_XSetConfigstring( ent->count, cs );
									}

									if( ent->s.eType == ET_COMMANDMAP_MARKER ) {
										mapEntityData_t	*mEnt;

										if((mEnt = G_FindMapEntityData(&mapEntityData[0], ent-g_entities)) != NULL) {
											G_FreeMapEntityData( &mapEntityData[0], mEnt );
										}
										if((mEnt = G_FindMapEntityData(&mapEntityData[1], ent-g_entities)) != NULL ) {
											G_FreeMapEntityData( &mapEntityData[1], mEnt );
										}
									}

									trap_UnlinkEntity( ent );
									break;
	}
}

bool G_CampaignMapAvailable(const char *map) {
    if (!map || !*map || strlen(map) >= MAX_QPATH || strstr(map, "..")) return false;
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(map); *p; ++p)
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
              (*p >= '0' && *p <= '9') || *p == '_' || *p == '-' || *p == '.')) return false;
    fileHandle_t file = 0;
    const int size = trap_FS_FOpenFile(va("maps/%s.bsp", map), &file, FS_READ);
    if (file) trap_FS_FCloseFile(file);
    return size > 0;
}

int G_CampaignPlayableMap(const g_campaignInfo_t *campaign, int start) {
    if (!campaign || campaign->mapCount < 1 || campaign->mapCount > MAX_MAPS_PER_CAMPAIGN ||
        start < 0 || start >= campaign->mapCount) return -1;
    for (int i = start; i < campaign->mapCount; ++i)
        if (G_CampaignMapAvailable(campaign->mapnames[i])) return i;
        else G_Printf("PARAZIT campaign: missing or invalid BSP '%s' (slot %d)\n", campaign->mapnames[i], i);
    return -1;
}

// Parse into a temporary entry and commit only a complete validated block.
// No malformed entry may decrement or advance the live campaign index.
static bool CampaignMapToken421(const char *map) {
    if (!map || !*map || strlen(map) >= MAX_QPATH || strstr(map, "..")) return false;
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(map); *p; ++p)
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
              (*p >= '0' && *p <= '9') || *p == '_' || *p == '-' || *p == '.')) return false;
    return true;
}
static bool G_LoadCampaignsFromFile(const char *filename) {
    const int handle = trap_PC_LoadSource(filename);
    if (!handle) return false;
    pc_token_t token;
    bool accepted = false, inBlock = false, invalid = false;
    g_campaignInfo_t candidate{};
    while (level.campaignCount < MAX_CAMPAIGNS && trap_PC_ReadToken(handle, &token)) {
        if (!inBlock) {
            if (strcmp(token.string, "{")) break;
            candidate = {};
            inBlock = true;
            invalid = false;
            continue;
        }
        if (!strcmp(token.string, "}")) {
            bool duplicate = false;
            for (int i = 0; i < level.campaignCount; ++i)
                if (!Q_stricmp(candidate.shortname, g_campaigns[i].shortname)) duplicate = true;
            if (!invalid && !duplicate && candidate.shortname[0] && candidate.mapCount > 0) {
                g_campaigns[level.campaignCount++] = candidate;
                accepted = true;
            } else if (!duplicate) G_Printf("^3PARAZIT: ignoring invalid campaign in %s\n", filename);
            inBlock = false;
            continue;
        }
        if (!strcmp(token.string, "{")) break; // malformed nested block
        if (!Q_stricmp(token.string,"mapTC")) {
            // Known two-number field, unused by server.
            if (!trap_PC_ReadToken(handle,&token) || !strcmp(token.string,"}") || !strcmp(token.string,"{") ||
                !trap_PC_ReadToken(handle,&token) || !strcmp(token.string,"}") || !strcmp(token.string,"{")) break;
            continue;
        }
        if (!Q_stricmp(token.string,"shortname") || !Q_stricmp(token.string,"next") ||
            !Q_stricmp(token.string,"name") || !Q_stricmp(token.string,"description") ||
            !Q_stricmp(token.string,"image") || !Q_stricmp(token.string,"type") ||
            !Q_stricmp(token.string,"maps")) {
            char key[MAX_TOKEN_CHARS];
            Q_strncpyz(key,token.string,sizeof(key));
            if (!trap_PC_ReadToken(handle,&token) || !strcmp(token.string,"}") || !strcmp(token.string,"{")) break;
            if (!Q_stricmp(key,"shortname")) {
                if (!*token.string || strlen(token.string) >= sizeof(candidate.shortname)) invalid=true;
                else Q_strncpyz(candidate.shortname,token.string,sizeof(candidate.shortname));
            } else if (!Q_stricmp(key,"next")) {
                Q_strncpyz(candidate.next,token.string,sizeof(candidate.next));
            } else if (!Q_stricmp(key,"type")) {
                if (strstr(token.string,"wolfsp")) candidate.typeBits |= 1 << GT_SINGLE_PLAYER;
                if (strstr(token.string,"wolfcoop")) candidate.typeBits |= 1 << GT_COOP;
                if (strstr(token.string,"wolfmp")) candidate.typeBits |= 1 << GT_WOLF;
                if (strstr(token.string,"wolfsw")) candidate.typeBits |= 1 << GT_WOLF_STOPWATCH;
                if (strstr(token.string,"wolflms")) candidate.typeBits |= 1 << GT_WOLF_LMS;
            } else if (!Q_stricmp(key,"maps")) {
                char *next=token.string;
                while (*next) {
                    char *map=next;
                    while (*next && *next!=';') ++next;
                    if (*next) *next++=0;
                    if (candidate.mapCount>=MAX_MAPS_PER_CAMPAIGN || !CampaignMapToken421(map)) {
                        invalid=true;
                        break;
                    }
                    Q_strncpyz(candidate.mapnames[candidate.mapCount++],map,MAX_QPATH);
                }
            }
        }
    }
    trap_PC_FreeSource(handle);
    return accepted;
}

qboolean G_MapIsValidCampaignStartMap(void) {
    for (int i=0; i<level.campaignCount && i<MAX_CAMPAIGNS; ++i) {
        const auto &c=g_campaigns[i];
        if ((c.typeBits & (1<<GT_WOLF)) && c.mapCount>0 &&
            !Q_stricmp(c.mapnames[0],level.rawmapname)) return qtrue;
    }
    return qfalse;
}

// Resolve after parsing the complete set: field order is irrelevant, and a
// stale map index within the explicitly named campaign can be repaired.
static int G_ResolveCampaignSlot421(const g_campaignInfo_t &c, const char *map, int requested) {
    if (c.mapCount<1 || c.mapCount>MAX_MAPS_PER_CAMPAIGN || !(c.typeBits & (1<<GT_WOLF))) return -1;
    if (requested>=0 && requested<c.mapCount && !Q_stricmp(c.mapnames[requested],map)) return requested;
    int found=-1;
    for (int i=0;i<c.mapCount;++i) {
        if (Q_stricmp(c.mapnames[i],map)) continue;
        if (found>=0) return -1; // ambiguous duplicate: never guess
        found=i;
    }
    return found;
}

extern char bigTextBuffer[100000];
void G_ParseCampaigns(void) {
    level.campaignCount=0;
    level.currentCampaign=-1;
    memset(g_campaigns,0,sizeof(g_campaignInfo_t)*MAX_CAMPAIGNS);
    char filename[MAX_STRING_CHARS];
    if (*g_campaignFile.string) {
        Com_sprintf(filename,sizeof(filename),"scripts/%s",g_campaignFile.string);
        G_LoadCampaignsFromFile(filename);
    }
    // Always load the other definitions, including the next nine campaigns.
    const int count=trap_FS_GetFileList("scripts",".campaign",bigTextBuffer,sizeof(bigTextBuffer));
    const char *entry=bigTextBuffer;
    for(int i=0;i<count && level.campaignCount<MAX_CAMPAIGNS;++i) {
        const size_t remaining=sizeof(bigTextBuffer)-static_cast<size_t>(entry-bigTextBuffer);
        if (!remaining) break;
        const char *end=static_cast<const char *>(memchr(entry,0,remaining));
        if (!end || end==entry) break;
        if (Q_stricmp(entry,g_campaignFile.string)) {
            Com_sprintf(filename,sizeof(filename),"scripts/%s",entry);
            G_LoadCampaignsFromFile(filename);
        }
        entry=end+1;
    }
    if(g_gametype.integer!=GT_WOLF_CAMPAIGN) {
        trap_Cvar_Set("g_oldCampaign","");
        trap_Cvar_Set("g_currentCampaign","");
        trap_Cvar_Set("g_currentCampaignMap","0");
        return;
    }
    for(int i=0;i<level.campaignCount;++i) {
        auto &c=g_campaigns[i];
        if(Q_stricmp(c.shortname,g_currentCampaign.string)) continue;
        const int idx=G_ResolveCampaignSlot421(c,level.rawmapname,g_currentCampaignMap.integer);
        if(idx<0) break;
        c.current=idx; level.currentCampaign=i;
        level.newCampaign=(idx==0 || (idx>0 && G_CampaignPlayableMap(&c,0)==idx)) ? qtrue : qfalse;
        if(idx!=g_currentCampaignMap.integer) {
            G_Printf("PARAZIT campaign: corrected stale map index to %d\n",idx);
            trap_Cvar_Set("g_currentCampaignMap",va("%i",idx));
            trap_Cvar_Update(&g_currentCampaignMap);
        }
        return;
    }
    for(int i=0;i<level.campaignCount;++i) {
        auto &c=g_campaigns[i];
        if(c.mapCount<=0 || !(c.typeBits&(1<<GT_WOLF)) || Q_stricmp(c.mapnames[0],level.rawmapname)) continue;
        trap_Cvar_Set("g_oldCampaign",g_currentCampaign.string);
        trap_Cvar_Set("g_currentCampaign",c.shortname);
        trap_Cvar_Set("g_currentCampaignMap","0");
        c.current=0; level.currentCampaign=i; level.newCampaign=qtrue;
        return;
    }
    // Startup recovery is attempted by G_InitGame before any gametype fallback.
}

void G_PrintClientSpammyCenterPrint(int entityNum, char* text) {
	if(!g_entities[entityNum].client) {
		return;
	}

	if(level.time - g_entities[entityNum].client->lastSpammyCentrePrintTime < 1000) {
		return;
	}

	trap_SendServerCommand(entityNum, va("cp \"%s\" 1", text));
	g_entities[entityNum].client->lastSpammyCentrePrintTime = level.time;
}

team_t G_GetTeamFromEntity( gentity_t *ent ) {
	switch( ent->s.eType ) {
		case ET_PLAYER:		if( ent->client ) {
								return( ent->client->sess.sessionTeam );
							} else {
								return( TEAM_FREE );
							}
							break;
		case ET_MISSILE:
		case ET_GENERAL:	switch( ent->methodOfDeath ) {
								// Jaybird - throwing knives
								case MOD_AIRSTRIKE:
								case MOD_ARTY:
								case MOD_GPG40:
								case MOD_GRENADE_LAUNCHER:
								case MOD_GRENADE_PINEAPPLE:
								case MOD_M7:
								case MOD_MOLOTOV:
								case MOD_MORTAR:
								case MOD_PANZERFAUST:
								case MOD_SMOKEGRENADE:
								case MOD_THROWING_KNIFE:
									return (team_t)ent->s.teamNum;
								case MOD_DYNAMITE:
								case MOD_LANDMINE:
								case MOD_SATCHEL:
									return (team_t)( ent->s.teamNum % 4 );
							}
							break;
		case ET_MOVER:		if( !Q_stricmp( ent->classname, "script_mover" ) ) {
								return (team_t)ent->s.teamNum;
							}
							break;
		case ET_CONSTRUCTIBLE:	return (team_t)ent->s.teamNum;
								break;
		case ET_MG42_BARREL: // zinx - fix for #470
			return G_GetTeamFromEntity( &g_entities[ent->r.ownerNum] );

		default:
			break;
	}

	return TEAM_FREE;
}
