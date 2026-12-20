#include <bgame/impl.h>
#include "parazit_sandbag_rules.h"

namespace {
const char* const SandbagClass = "parazit_sandbags";
const char* const SandbagModel = "models/parazit/sandbags/sandbags.md3";

bool IsSandbag(const gentity_t &ent) {
    return ent.inuse && ent.classname && !Q_stricmp(ent.classname, SandbagClass);
}

void SandbagFeedback(gentity_t *ent, const char* message) {
    trap_SendServerCommand(ent - g_entities, va("cp \"%s\\n\"", message));
}

int SandbagModelIndex() {
    // Model configstrings use the NCS-managed table. Never overflow a map
    // that has exhausted its model slots.
    const int existing = G_FindConfigstringIndex(SandbagModel, CS_MODELS, MAX_MODELS, qfalse);
    if (existing) return existing;
    for (int i = 1; i < MAX_MODELS; ++i) {
        if (!level.ncs[NCS_MODELS + i][0])
            return G_FindConfigstringIndex(SandbagModel, CS_MODELS, MAX_MODELS, qtrue);
    }
    return 0;
}

void SandbagThink(gentity_t *bag) {
    const int slot = bag->s.otherEntityNum;
    if (!g_parazitSandbags.integer || cvars::gameState.ivalue != GS_PLAYING ||
        level.timeCurrent >= bag->timestamp || slot < 0 || slot >= level.maxclients ||
        !g_entities[slot].inuse || !g_entities[slot].client ||
        level.clients[slot].pers.connected != CON_CONNECTED ||
        level.clients[slot].pers.connectTime != bag->count ||
        level.clients[slot].sess.sessionTeam != bag->s.teamNum) {
        G_FreeEntity(bag);
        return;
    }
    bag->nextthink = level.time + 1000;
}

void SandbagDie(gentity_t *bag, gentity_t *, gentity_t *, int, int) {
    G_FreeEntity(bag);
}

void SandbagPain(gentity_t *, gentity_t *, int, vec3_t) {}

bool ProtectedPosition(const vec3_t origin) {
    vec3_t mins, maxs;
    for (int i = 0; i < 3; ++i) {
        mins[i] = origin[i] - 112.f;
        maxs[i] = origin[i] + 112.f;
    }
    int nearby[MAX_GENTITIES];
    const int count = trap_EntitiesInBox(mins, maxs, nearby, MAX_GENTITIES);
    for (int i = 0; i < count; ++i) {
        const int n = nearby[i];
        if (n < MAX_CLIENTS || n >= level.num_entities) continue;
        const gentity_t &e = g_entities[n];
        if (!e.inuse) continue;
        if ((e.r.contents & CONTENTS_TRIGGER) || e.s.eType == ET_MOVER ||
            e.s.eType == ET_MOVERSCALED || e.s.eType == ET_CONSTRUCTIBLE ||
            e.s.eType == ET_EXPLOSIVE || e.s.eType == ET_OID_TRIGGER ||
            e.s.eType == ET_ITEM || IsSandbag(e)) return true;
    }
    // Spawn points are often unlinked and therefore missed by EntitiesInBox.
    for (int i = MAX_CLIENTS; i < level.num_entities; ++i) {
        const gentity_t &e = g_entities[i];
        if (!e.inuse || !e.classname) continue;
        if (Q_stricmpn(e.classname, "info_player_", 12) &&
            Q_stricmpn(e.classname, "team_CTF_", 9) &&
            Q_stricmpn(e.classname, "team_WOLF_", 10)) continue;
        vec3_t delta;
        VectorSubtract(e.r.currentOrigin, origin, delta);
        if (VectorLengthSquared(delta) < 160.f * 160.f) return true;
    }
    return false;
}
}

void G_PlaceSandbags(gentity_t *ent) {
    gclient_t *cl = ent->client;
    if (!cl || cl->pers.connected != CON_CONNECTED) return;
    if (cl->nextSandbagAttemptTime > level.timeCurrent) return;
    cl->nextSandbagAttemptTime = level.timeCurrent + 1000;
    const playerState_t &ps = cl->ps;
    const int team = cl->sess.sessionTeam;
    if (!g_parazitSandbags.integer || cvars::gameState.ivalue != GS_PLAYING ||
        level.intermissionQueued || level.match_pause != PAUSE_NONE ||
        g_gametype.integer == GT_WOLF_LMS || ent->health <= 0 ||
        cl->sess.playerType != PC_ENGINEER || (team != TEAM_AXIS && team != TEAM_ALLIES) ||
        ps.pm_type != PM_NORMAL || (ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) ||
        (ps.eFlags & (EF_PLAYDEAD | EF_PRONE)) || BG_PlayerMounted(ps.eFlags) ||
        cl->noclip || ps.groundEntityNum != ENTITYNUM_WORLD) {
        SandbagFeedback(ent, "Sandbags require a living Engineer on solid ground in an enabled match.");
        return;
    }
    const int slot = ent - g_entities;
    int owned = 0, teamCount = 0, global = 0;
    for (int i = MAX_CLIENTS; i < level.num_entities; ++i) {
        const gentity_t &bag = g_entities[i];
        if (!IsSandbag(bag)) continue;
        ++global;
        if (bag.s.teamNum == team) ++teamCount;
        if (bag.s.otherEntityNum == slot && bag.count == cl->pers.connectTime) ++owned;
    }
    if (!parazit::SandbagCapacity(G_CanSpawnOptionalEntity(), owned, teamCount, global)) {
        SandbagFeedback(ent, "Sandbag limit reached.");
        return;
    }

    vec3_t angles = {0, ps.viewangles[YAW], 0};
    vec3_t forward, start, end, origin;
    AngleVectors(angles, forward, nullptr, nullptr);
    VectorMA(ps.origin, 96.f, forward, start);
    start[2] += 28.f;
    VectorCopy(start, end);
    end[2] -= 76.f;
    trace_t tr;
    trap_Trace(&tr, start, nullptr, nullptr, end, slot, MASK_PLAYERSOLID);
    if (!parazit::SandbagGround(tr.entityNum == ENTITYNUM_WORLD,
            tr.startsolid || tr.allsolid || tr.fraction == 1.f, tr.plane.normal[2])) {
        SandbagFeedback(ent, "Choose flat, open ground in front of you.");
        return;
    }
    VectorCopy(tr.endpos, origin);
    origin[2] += 1.f;
    // Keep the square footprint consistent with ET's packed solid radius.
    // Probe its corners so it cannot bridge gaps or balance over ledges.
    for (int x = -1; x <= 1; x += 2) {
        for (int y = -1; y <= 1; y += 2) {
            VectorCopy(origin, start);
            start[0] += x * (parazit::SandbagRadius - 2);
            start[1] += y * (parazit::SandbagRadius - 2);
            start[2] += 3.f;
            VectorCopy(start, end);
            end[2] -= 8.f;
            trap_Trace(&tr, start, nullptr, nullptr, end, slot, MASK_PLAYERSOLID);
            if (!parazit::SandbagGround(tr.entityNum == ENTITYNUM_WORLD,
                    tr.startsolid || tr.allsolid || tr.fraction == 1.f, tr.plane.normal[2])) {
                SandbagFeedback(ent, "Sandbags need full ground support.");
                return;
            }
        }
    }
    VectorCopy(ps.origin, start);
    start[2] += ps.viewheight;
    VectorCopy(origin, end);
    end[2] += 16.f;
    trap_Trace(&tr, start, nullptr, nullptr, end, slot, MASK_SHOT);
    if (tr.startsolid || tr.allsolid || tr.fraction != 1.f) {
        SandbagFeedback(ent, "Sandbags must be in line of sight.");
        return;
    }

    // Conservative clearance: additional open space on all sides. This
    // deliberately rejects narrow corridors and locations near map objectives.
    vec3_t clearanceMin = {-55.f,-55.f,0.f}, clearanceMax = {55.f,55.f,36.f};
    trap_Trace(&tr, origin, clearanceMin, clearanceMax, origin, slot, MASK_PLAYERSOLID);
    if (tr.startsolid || tr.allsolid || tr.fraction != 1.f ||
        (trap_PointContents(origin, slot) & (CONTENTS_NODROP | CONTENTS_WATER | CONTENTS_LAVA | CONTENTS_SLIME)) ||
        ProtectedPosition(origin)) {
        SandbagFeedback(ent, "Not enough open space or too close to a protected map entity.");
        return;
    }
    const int modelIndex = SandbagModelIndex();
    if (!modelIndex) {
        SandbagFeedback(ent, "No model slots available.");
        return;
    }
    gentity_t *bag = G_Spawn();
    bag->classname = const_cast<char*>(SandbagClass);
    bag->s.eType = ET_GENERAL;
    bag->s.modelindex = modelIndex;
    bag->s.teamNum = team;
    bag->s.otherEntityNum = slot;
    bag->count = cl->pers.connectTime;
    bag->timestamp = level.timeCurrent + parazit::SandbagLifetime;
    bag->r.contents = CONTENTS_SOLID;
    VectorSet(bag->r.mins, -parazit::SandbagRadius, -parazit::SandbagRadius, 0);
    VectorSet(bag->r.maxs, parazit::SandbagRadius, parazit::SandbagRadius, parazit::SandbagHeight);
    angles[YAW] = 90.f * int((AngleNormalize360(angles[YAW]) + 45.f) / 90.f);
    G_SetOrigin(bag, origin);
    G_SetAngle(bag, angles);
    bag->health = parazit::SandbagHealth;
    bag->takedamage = qtrue;
    bag->think = SandbagThink;
    bag->nextthink = level.time + 1000;
    bag->die = SandbagDie;
    bag->pain = SandbagPain;
    trap_LinkEntity(bag);
    SandbagFeedback(ent, "Sandbags deployed for 30 seconds.");
}
