// Included once by g_cmds.cpp. 4.2.0 server-authoritative gameplay.
#include <bgame/parazit_tactical_icon_rules.h>
#include <bgame/parazit_420_rules.h>
namespace p420 = parazit_tactical;
namespace p42 = parazit_420;
namespace {
struct Mark420 {
    int sender = -1, icon = -1, until = 0, connect = 0, team = 0, role = 0;
    int baseline = 0; // Health or primary ammo at request time for fulfilment clearing.
};
Mark420 markers420[MAX_CLIENTS][p42::TacticalMarkerMaxPerViewer];
int frame420, auto420;
int lastGrant420[MAX_CLIENTS][static_cast<unsigned>(p420::Icon::Count)];
bool sent420[MAX_CLIENTS];
int C420(const char* key, int lo, int hi) {
    return p42::ClampInt(trap_Cvar_VariableIntegerValue(key), lo, hi);
}
bool Match420() { return cvars::gameState.ivalue == GS_PLAYING && !level.intermissionQueued && level.match_pause == PAUSE_NONE; }
bool Alive420(const gentity_t* e) {
    return e && e->inuse && e->client && e->client->pers.connected == CON_CONNECTED && e->health > 0 &&
        (e->client->sess.sessionTeam == TEAM_AXIS || e->client->sess.sessionTeam == TEAM_ALLIES) &&
        e->client->ps.pm_type == PM_NORMAL && !(e->client->ps.pm_flags & (PMF_LIMBO|PMF_FOLLOW)) &&
        !(e->client->ps.eFlags & EF_PLAYDEAD) && !e->client->noclip;
}
p420::Role Role420(int n) {
    switch(n) {
    case PC_SOLDIER:return p420::Role::Soldier; case PC_MEDIC:return p420::Role::Medic;
    case PC_ENGINEER:return p420::Role::Engineer; case PC_FIELDOPS:return p420::Role::FieldOps;
    case PC_COVERTOPS:return p420::Role::CovertOps; default:return p420::Role::Invalid;
    }
}
p420::Player Player420(const gentity_t& ent) {
    const auto &c=*ent.client;
    return {c.sess.sessionTeam==TEAM_AXIS ? p420::Team::Axis : c.sess.sessionTeam==TEAM_ALLIES ? p420::Team::Allies : p420::Team::Spectator,
        Role420(c.sess.playerType),ent.inuse && c.pers.connected==CON_CONNECTED,ent.health>0,
        (c.ps.pm_flags&PMF_LIMBO)!=0,(c.ps.pm_flags&PMF_FOLLOW)!=0};
}
bool IsAid420(int id) { return id==0 || id==1 || id==22 || id==23; }
int PrimaryAmmo420(const gentity_t& e) {
    const weapon_t w=G_GetPrimaryWeaponForClient(e.client);
    if(w==WP_NONE) return 0;
    return e.client->ps.ammoclip[BG_FindClipForWeapon(w)] + e.client->ps.ammo[BG_FindAmmoForWeapon(w)];
}
bool Eligible420(int sender,int viewer,int id) {
    if(sender<0 || viewer<0 || sender>=level.maxclients || viewer>=level.maxclients || sender==viewer) return false;
    auto &s=g_entities[sender]; auto &v=g_entities[viewer];
    if(!s.client || !Alive420(&v) || (v.r.svFlags&SVF_BOT)) return false;
    auto &sc=*s.client; auto &vc=*v.client;
    if(sc.noclip || (sc.ps.eFlags&EF_PLAYDEAD)) return false;
    if(Distance(sc.ps.origin,vc.ps.origin)>C420("g_parazitTacticalIconRange",128,4096)) return false;
    bool visible=false;
    const auto *r=p420::rule(static_cast<p420::Icon>(id));
    if(!r) return false;
    const bool wall=r->throughWall && C420("g_parazitTacticalIconWall",0,1);
    if(!wall) {
        vec3_t eye,head;VectorCopy(vc.ps.origin,eye);eye[2]+=vc.ps.viewheight;
        VectorCopy(sc.ps.origin,head);head[2]+=sc.ps.viewheight;
        if(!trap_InPVS(eye,head)) return false;
        trace_t tr;trap_Trace(&tr,eye,nullptr,nullptr,head,viewer,MASK_SHOT);
        visible=tr.fraction==1.f || tr.entityNum==sender;
    }
    return p420::recipientAllowed(static_cast<p420::Icon>(id),Player420(s),Player420(v),false,
        COM_BitCheck(vc.sess.ignoreClients,sender),Match420(),true,visible,wall,
        s.health<=0 && !(sc.ps.pm_flags&PMF_LIMBO) && sc.ps.pm_type==PM_DEAD);
}
// Same-frame calls for one sender/icon share a single rate-limit burst so a
// team voice command reaches every eligible recipient.
bool BeginGrant420(int sender,int icon) {
    if(sender<0 || sender>=MAX_CLIENTS || icon<0 || icon>=static_cast<int>(p420::Icon::Count)) return false;
    int &last=lastGrant420[sender][icon];
    if(last==level.time) return true;
    if(!p420::markerRateAllowed(level.time,last,p42::TacticalMarkerRateMs)) return false;
    last=level.time;
    return true;
}
bool AddMarker420(int sender,int viewer,int id) {
    if(!C420("g_parazitTacticalIcons",0,1) || !Eligible420(sender,viewer,id)) return false;
    const auto *r=p420::rule(static_cast<p420::Icon>(id));
    auto &s=*g_entities[sender].client;
    Mark420* chosen=nullptr;
    for(auto &m:markers420[viewer]) {
        if(m.sender==sender && m.icon==id && m.until>level.time) return false;
        if(!chosen && m.until<=level.time) chosen=&m;
    }
    if(!chosen && IsAid420(id)) for(auto &m:markers420[viewer]) if(!IsAid420(m.icon)) { chosen=&m;break; }
    if(!chosen) return false;
    int duration=int(r->durationMs);
    const int durationOverride=C420("g_parazitTacticalIconDuration",0,60000);
    if(durationOverride>0) duration=durationOverride;
    *chosen={sender,id,level.time+duration,s.pers.connectTime,s.sess.sessionTeam,s.sess.playerType,
        id==0 ? g_entities[sender].health : id==1 ? PrimaryAmmo420(g_entities[sender]) : 0};
    return true;
}
bool Debug420() { return trap_Cvar_VariableIntegerValue("g_parazitFunnyBotDebug") != 0; }
void Grant420(int sender,int viewer,int id) {
    if(!C420("g_parazitTacticalIcons",0,1) || !Eligible420(sender,viewer,id)) return;
    if(!BeginGrant420(sender,id)) return;
    if(AddMarker420(sender,viewer,id)&&Debug420())
        G_LogPrintf("PARAZIT 4.2.0 tactical marker sender=%d viewer=%d icon=%d\n",sender,viewer,id);
}
gentity_t* Target420(gentity_t *ent,float range,trace_t &tr,vec3_t forward) {
    vec3_t eye,end;VectorCopy(ent->client->ps.origin,eye);eye[2]+=ent->client->ps.viewheight;
    AngleVectors(ent->client->ps.viewangles,forward,nullptr,nullptr);VectorMA(eye,range,forward,end);
    trap_Trace(&tr,eye,nullptr,nullptr,end,ent-g_entities,MASK_SHOT);
    if(tr.startsolid || tr.allsolid || tr.entityNum<0 || tr.entityNum>=level.maxclients) return nullptr;
    auto *v=&g_entities[tr.entityNum];return Alive420(v) ? v : nullptr;
}
void Push420(gentity_t *v,const vec3_t forward,int force) {
    vec3_t impulse;VectorScale(forward,float(force),impulse);impulse[2]=0;
    VectorAdd(v->client->ps.velocity,impulse,v->client->ps.velocity);
    VectorAdd(v->s.pos.trDelta,impulse,v->s.pos.trDelta);
    // Bound velocity to avoid repeated launch exploits.
    const float speed=VectorLength(v->client->ps.velocity);
    if(speed>700.f) VectorScale(v->client->ps.velocity,700.f/speed,v->client->ps.velocity);
}
bool CanAct420(gentity_t *ent) {return Match420() && Alive420(ent) && !BG_PlayerMounted(ent->client->ps.eFlags) && !ent->client->ps.viewlocked;}
bool ClassAllowsBat420(const gentity_t *e) {
    if(!e || !e->client) return false;
    const int cls=e->client->sess.playerType;
    if(cls<PC_SOLDIER || cls>PC_COVERTOPS) return false;
    const int mask=trap_Cvar_VariableIntegerValue("g_parazitBaseballBatClasses");
    return (mask & (1 << cls)) != 0;
}
void PlayBatImpact420(const vec3_t pos, const char *sound) {
    gentity_t *te = G_TempEntity(pos, EV_GENERAL_SOUND);
    if (te) te->s.eventParm = G_SoundIndex(sound);
}
void StrikeBat420(gentity_t *e);
void BatReset420();
} // namespace
void G_420Reset() {
    BatReset420();
    for(auto &row:markers420) for(auto &m:row) m={};
    memset(lastGrant420,0,sizeof(lastGrant420));
    memset(sent420,0,sizeof(sent420));
    frame420=auto420=0;
}
void G_420ClearClient(int slot) {
    if(slot<0||slot>=MAX_CLIENTS)return;
    for(auto &row:markers420) for(auto &m:row) if(m.sender==slot) m={};
    for(auto &m:markers420[slot])m={};
    memset(lastGrant420[slot],0,sizeof(lastGrant420[slot]));sent420[slot]=false;
}
// ---------------------------------------------------------------------------
// PARAZIT 4.2.0 Baseball Bat Throw (server-authoritative projectile/pickup)
// ---------------------------------------------------------------------------
namespace {
struct BatThrow420 {
    int entNum = -1;
    int owner = -1;
    int spawnAt = 0;
    int expireAt = 0;
    int lastThink = 0;
    int lastImpact = 0;
    int bounces = 0;
    bool flying = false;
    bool settled = false;
    bool playerHit = false;
    vec3_t vel = {0.f, 0.f, 0.f};
    vec3_t angVel = {0.f, 0.f, 0.f};
    vec3_t angles = {0.f, 0.f, 0.f};
};
BatThrow420 batThrows420[p42::BatThrowMaxActive];
int batCombatSlot = -1; // unused sentinel kept for layout clarity

void BatFree420(int slot);
void BatThink420(gentity_t *self);
void BatRelease420(gentity_t *e);

bool BatPickupSlot420(int slot, gentity_t *ent) {
    if (slot < 0 || slot >= p42::BatThrowMaxActive) return false;
    auto &b = batThrows420[slot];
    if (b.entNum < 0 || b.entNum >= level.num_entities || !b.settled) return false;
    if (!ent || !ent->client || !Alive420(ent)) return false;
    if (!C420("g_parazitBaseballBatThrowPickup", 0, 1)) return false;
    if (!C420("g_parazitBaseballBat", 0, 1) || !C420("g_parazitBaseballBatThrow", 0, 1) || !ClassAllowsBat420(ent)) return false;
    const int max = p42::BatThrowMaxNormalize((int)trap_Cvar_VariableIntegerValue("g_parazitBaseballBatThrowMax"));
    if (max == 0) return false;
    gentity_t *bat = &g_entities[b.entNum];
    if (!bat->inuse || !bat->classname || Q_stricmp(bat->classname, "parazit_bat_throw")) return false;
    auto &cl = *ent->client;
    if (max > 0 && cl.pers.parazitBatCharges >= max) return false;
    if (max == p42::BatChargesUnlimited) cl.pers.parazitBatCharges = p42::BatChargesUnlimited;
    else {
        if (cl.pers.parazitBatCharges == p42::BatChargesHidden || cl.pers.parazitBatCharges < 0) cl.pers.parazitBatCharges = 0;
        ++cl.pers.parazitBatCharges;
    }
    COM_BitSet(cl.ps.weapons, WP_PARAZIT_BAT);
    cl.ps.stats[STAT_PARAZIT_BAT_CHARGES] = cl.pers.parazitBatCharges;
    G_AddEvent(ent, EV_GENERAL_SOUND, G_SoundIndex("sound/parazit/baseball/pickup.wav"));
    G_LogPrintf("PARAZIT 4.2.0 bat throw pickup slot=%d player=%d charges=%d\n", slot, int(ent - g_entities), cl.pers.parazitBatCharges);
    BatFree420(slot);
    return true;
}

void BatReset420() {
    for (auto &b : batThrows420) b = BatThrow420{};
}

int BatActiveCount420() {
    int count = 0;
    for (const auto &b : batThrows420) if (b.entNum >= 0) ++count;
    return count;
}

void BatFree420(int slot) {
    if (slot < 0 || slot >= p42::BatThrowMaxActive) return;
    auto &b = batThrows420[slot];
    if (b.entNum >= 0 && b.entNum < level.num_entities) {
        gentity_t *ent = &g_entities[b.entNum];
        if (ent->inuse && ent->classname && !Q_stricmp(ent->classname, "parazit_bat_throw")) {
            ent->think = 0;
            ent->nextthink = 0;
            G_FreeEntity(ent);
        }
    }
    b = BatThrow420{};
}

weapon_t BatWeaponPick420(gclient_t *cl) {
    static const weapon_t preferred[] = {
        WP_THOMPSON, WP_MP40, WP_STEN, WP_KAR98, WP_GARAND, WP_CARBINE, WP_K43,
        WP_FG42, WP_M97, WP_PANZERFAUST, WP_FLAMETHROWER, WP_MOBILE_MG42, WP_MORTAR,
        WP_COLT, WP_LUGER, WP_AKIMBO_COLT, WP_AKIMBO_LUGER, WP_SILENCED_COLT, WP_SILENCER,
        WP_KNIFE
    };
    if (!cl) return WP_NONE;
    for (weapon_t w : preferred) {
        if (w == WP_PARAZIT_BAT) continue;
        if (COM_BitCheck(cl->ps.weapons, w)) return w;
    }
    return WP_NONE;
}

void BatThink420(gentity_t *self) {
    if (!self || !self->inuse) return;
    const int slot = self->s.otherEntityNum2;
    if (slot < 0 || slot >= p42::BatThrowMaxActive) { G_FreeEntity(self); return; }
    auto &b = batThrows420[slot];
    if (b.entNum != self - g_entities) { G_FreeEntity(self); return; }
    if (level.time >= b.expireAt) {
        G_LogPrintf("PARAZIT 4.2.0 bat throw expire slot=%d owner=%d\n", slot, b.owner);
        BatFree420(slot);
        return;
    }
    if (b.settled) {
        self->nextthink = level.time + 250;
        return;
    }

    int dtMs = b.lastThink ? level.time - b.lastThink : 50;
    if (dtMs < 1) dtMs = 1;
    if (dtMs > 100) dtMs = 100;
    b.lastThink = level.time;
    const float dt = float(dtMs) * 0.001f;
    const float gravity = (g_gravity.value > 0.f) ? g_gravity.value : 800.f;

    b.vel[2] -= gravity * dt;
    vec3_t start, end;
    VectorCopy(self->r.currentOrigin, start);
    VectorMA(start, dt, b.vel, end);

    trace_t tr;
    trap_Trace(&tr, start, nullptr, nullptr, end, self->s.number, MASK_SHOT);

    bool consumed = false;
    const int hitEnt = tr.entityNum;
    const bool hitWorld = (tr.fraction < 1.f) && (hitEnt == ENTITYNUM_WORLD || hitEnt < 0 || hitEnt >= level.num_entities);
    const bool hitOwner = (tr.fraction < 1.f) && hitEnt >= 0 && hitEnt == b.owner;
    const bool hitPlayer = (tr.fraction < 1.f) && !hitOwner && hitEnt >= 0 && hitEnt < level.maxclients &&
        g_entities[hitEnt].client && g_entities[hitEnt].inuse && g_entities[hitEnt].health > 0;

    if (tr.fraction >= 1.f || hitOwner) {
        VectorCopy(end, self->r.currentOrigin);
    } else {
        gentity_t *ownerEnt = (b.owner >= 0 && b.owner < level.maxclients) ? &g_entities[b.owner] : nullptr;
        if (hitPlayer) {
            gentity_t *victim = &g_entities[hitEnt];
            const bool friendly = ownerEnt && OnSameTeam(ownerEnt, victim);
            if (!b.playerHit) {
                b.playerHit = true;
                G_AddEvent(victim, EV_GENERAL_SOUND, G_SoundIndex("sound/parazit/baseball/hit_player.wav"));
                if (victim->takedamage && (!friendly || C420("g_parazitBaseballBatThrowFriendlyFire", 0, 1))) {
                    const int dmg = C420("g_parazitBaseballBatThrowDamage", 0, 200);
                    if (dmg > 0) {
                        vec3_t dir;
                        VectorNormalize2(b.vel, dir);
                        const int before = victim->health;
                        gentity_t *attacker = ownerEnt ? ownerEnt : victim;
                        G_Damage(victim, attacker, attacker, dir, tr.endpos, dmg, DAMAGE_NO_KNOCKBACK, MOD_PARAZIT_BAT_THROW);
                        const bool damaged = victim->health < before;
                        if (damaged && C420("g_parazitBaseballBatBlood", 0, 1)) {
                            if (auto *fx = G_TryTempEntity(tr.endpos, EV_MISSILE_HIT)) {
                                fx->s.otherEntityNum = victim - g_entities;
                                fx->s.eventParm = DirToByte(tr.plane.normal);
                                fx->s.weapon = WP_PARAZIT_BAT;
                                fx->s.clientNum = ownerEnt ? ownerEnt->r.ownerNum : 0;
                            }
                        }
                        G_LogPrintf("PARAZIT 4.2.0 bat throw damage attacker=%d target=%d dmg=%d health_before=%d health_after=%d blood=%d friendly=%d\n",
                            b.owner, int(victim - g_entities), dmg, before, int(victim->health), damaged ? 1 : 0, friendly ? 1 : 0);
                    }
                }
            }
        } else {
            const bool objectHit = !hitWorld && hitEnt >= 0 && hitEnt < ENTITYNUM_WORLD;
            if (level.time - b.lastImpact > 120) {
                b.lastImpact = level.time;
                const bool groundHit = tr.plane.normal[2] > 0.55f;
                G_AddEvent(self, EV_GENERAL_SOUND, G_SoundIndex(groundHit ? "sound/parazit/baseball/hit_ground.wav" : "sound/parazit/baseball/hit_wall.wav"));
            }
        }

        // Reflect with energy loss, then settle on low-energy or repeated contacts.
        const float vn = DotProduct(b.vel, tr.plane.normal);
        if (vn < 0.f) VectorMA(b.vel, -1.32f * vn, tr.plane.normal, b.vel);
        VectorScale(b.vel, 0.62f, b.vel);
        b.angVel[0] *= 0.55f; b.angVel[1] *= 0.55f; b.angVel[2] *= 0.55f;
        const float speed = VectorLength(b.vel);
        const bool groundContact = tr.plane.normal[2] > 0.55f;
        if (hitPlayer) { b.vel[2] -= 30.f; }
        VectorMA(tr.endpos, 2.6f, tr.plane.normal, self->r.currentOrigin);
        ++b.bounces;
        if (b.bounces >= 3 || (groundContact && b.vel[2] > -95.f && speed < 175.f)) {
            b.settled = true;
            b.flying = false;
            VectorClear(b.vel);
            VectorClear(b.angVel);
            VectorCopy(self->r.currentOrigin, self->s.pos.trBase);
            self->s.pos.trType = TR_INTERPOLATE;
            self->s.apos.trBase[PITCH] = 0.f;
            self->s.apos.trBase[ROLL] = 0.f;
            if (!b.angles[1]) b.angles[1] = self->s.apos.trBase[YAW];
            self->s.apos.trBase[YAW] = b.angles[1];
            VectorCopy(self->s.apos.trBase, self->s.angles);
            self->nextthink = level.time + 250;
            G_LogPrintf("PARAZIT 4.2.0 bat throw settle slot=%d owner=%d bounces=%d at=%.0f %.0f %.0f\n", slot, b.owner, b.bounces, self->r.currentOrigin[0], self->r.currentOrigin[1], self->r.currentOrigin[2]);
            consumed = true;
        }
    }
    if (!consumed) {
        // Integrate spin angles for the airborne bat.
        for (int i = 0; i < 3; ++i) {
            b.angles[i] += b.angVel[i] * dt;
            if (b.angles[i] > 360.f || b.angles[i] < -360.f) b.angles[i] = AngleMod(b.angles[i]);
        }
        VectorCopy(self->r.currentOrigin, self->s.pos.trBase);
        VectorCopy(self->r.currentOrigin, self->r.currentOrigin);
        VectorCopy(b.angles, self->s.apos.trBase);
        VectorCopy(b.angles, self->s.angles);
        self->nextthink = level.time + 50;
    }
    VectorCopy(self->s.pos.trBase, self->r.currentOrigin);
    trap_LinkEntity(self);
}

void BatRelease420(gentity_t *e) {
    if (!e || !e->client) return;
    auto &cl = *e->client;
    if (!Match420() || !Alive420(e) || cl.ps.weapon != WP_PARAZIT_BAT ||
        !COM_BitCheck(cl.ps.weapons, WP_PARAZIT_BAT) ||
        !C420("g_parazitBaseballBat", 0, 1) || !ClassAllowsBat420(e) ||
        !C420("g_parazitBaseballBatThrow", 0, 1)) return;
    const int max = p42::BatThrowMaxNormalize((int)trap_Cvar_VariableIntegerValue("g_parazitBaseballBatThrowMax"));
    if (max == 0) return;
    if (cl.pers.parazitBatCharges == p42::BatChargesHidden) cl.pers.parazitBatCharges = max;
    if (cl.pers.parazitBatCharges == 0) return;
    if (BatActiveCount420() >= p42::BatThrowMaxActive) {
        trap_SendServerCommand(e - g_entities, "print \"Too many thrown baseball bats on the field.\\n\"");
        return;
    }
    int slot = -1;
    for (int i = 0; i < p42::BatThrowMaxActive; ++i) if (batThrows420[i].entNum < 0) { slot = i; break; }
    if (slot < 0) return;

    const float rangeMeters = float(C420("g_parazitBaseballBatThrowRange", 1, 50));
    const float rangeUnits = rangeMeters * p42::UnitsPerMeter;
    const float gravity = (g_gravity.value > 0.f) ? g_gravity.value : 800.f;
    const float launchAngle = 15.f * 3.14159265358979323846f / 180.f;
    float speed = sqrtf((rangeUnits * gravity) / (sinf(2.f * launchAngle) + 0.0001f));
    if (speed < 250.f) speed = 250.f;
    if (speed > 2600.f) speed = 2600.f;

    vec3_t fwd, right, up;
    AngleVectors(cl.ps.viewangles, fwd, right, up);
    vec3_t dir = {fwd[0], fwd[1], 0.f};
    if (VectorNormalize(dir) < 0.01f) { dir[0] = 1.f; dir[1] = 0.f; }
    const float hSpeed = speed * cosf(launchAngle);
    const float vSpeed = speed * sinf(launchAngle);

    vec3_t start, eye;
    VectorCopy(cl.ps.origin, eye);
    eye[2] += cl.ps.viewheight;
    VectorMA(eye, 18.f, dir, start);
    VectorMA(start, 5.f, right, start);
    start[2] -= 4.f;
    trace_t clear;
    trap_Trace(&clear, eye, nullptr, nullptr, start, e - g_entities, MASK_SHOT);
    if (clear.fraction < 1.f) VectorCopy(eye, start);

    gentity_t *ent = G_Spawn();
    if (!ent) return;
    ent->classname = (char *)"parazit_bat_throw";
    ent->s.eType = ET_GENERAL;
    // Explicit weapon identity: thrown bats are ET_GENERAL objects and must
    // never be classified as grenades/missiles by camera tracking or HUD.
    ent->s.weapon = WP_PARAZIT_BAT;
    ent->s.modelindex = G_ModelIndex("models/parazit/baseball/bat.md3");
    ent->s.modelindex2 = 0;
    ent->s.otherEntityNum = e - g_entities;
    ent->s.otherEntityNum2 = slot;
    ent->s.teamNum = 0;
    ent->s.pos.trType = TR_INTERPOLATE;
    ent->s.apos.trType = TR_INTERPOLATE;
    ent->s.pos.trTime = ent->s.apos.trTime = level.time;
    ent->s.pos.trDuration = 0;
    VectorCopy(start, ent->s.pos.trBase);
    VectorCopy(start, ent->r.currentOrigin);
    VectorClear(ent->s.pos.trDelta);
    VectorClear(ent->s.angles);
    auto &b = batThrows420[slot];
    b = BatThrow420{};
    b.entNum = ent - g_entities;
    b.owner = e - g_entities;
    b.spawnAt = level.time;
    b.expireAt = level.time + C420("g_parazitBaseballBatThrowLifetime", p42::BatThrowMinLifetimeS, p42::BatThrowMaxLifetimeS) * 1000;
    b.lastThink = level.time;
    b.lastImpact = level.time - 1000;
    b.flying = true;
    b.vel[0] = dir[0] * hSpeed; b.vel[1] = dir[1] * hSpeed; b.vel[2] = vSpeed;
    // End-over-end tumble around the lateral axis, with slight roll/yaw drift.
    const float spin = 840.f;
    const float yaw = atan2f(dir[1], dir[0]) * 180.f / 3.14159265358979323846f;
    b.angVel[PITCH] = -spin;
    b.angVel[YAW] = 140.f;
    b.angVel[ROLL] = 260.f;
    b.angles[PITCH] = -18.f; b.angles[YAW] = yaw; b.angles[ROLL] = 22.f;
    ent->s.apos.trBase[PITCH] = b.angles[PITCH];
    ent->s.apos.trBase[YAW] = b.angles[YAW];
    ent->s.apos.trBase[ROLL] = b.angles[ROLL];
    VectorCopy(b.angles, ent->s.angles);
    ent->r.contents = 0;
    ent->r.ownerNum = e->s.number;
    ent->clipmask = 0;
    ent->think = BatThink420;
    ent->nextthink = level.time + 50;
    trap_LinkEntity(ent);

    if (cl.pers.parazitBatCharges > 0) --cl.pers.parazitBatCharges;
    if (cl.pers.parazitBatCharges == 0) COM_BitClear(cl.ps.weapons, WP_PARAZIT_BAT);
    if (cl.pers.parazitBatCharges == p42::BatChargesHidden) cl.pers.parazitBatCharges = p42::BatChargesHidden;
    cl.ps.stats[STAT_PARAZIT_BAT_CHARGES] = cl.pers.parazitBatCharges;
    const weapon_t next = BatWeaponPick420(&cl);
    if (next != WP_NONE) {
        cl.ps.weapon = next;
        cl.ps.nextWeapon = next;
        cl.ps.weaponstate = WEAPON_RAISING;
        cl.ps.weaponTime = 250;
        cl.pers.cmd.weapon = next;
        cl.ps.pm_flags &= ~PMF_RESPAWNED;
    } else {
        cl.ps.weapon = WP_NONE;
        cl.ps.weaponstate = WEAPON_READY;
        cl.ps.weaponTime = 0;
    }
    trap_SendServerCommand(-1, va("xprzbatthrow %d", int(e - g_entities)));
    trap_SendServerCommand(e - g_entities, va("xprzbatswitch %d", int(next)));
    G_AddEvent(e, EV_GENERAL_SOUND, G_SoundIndex("sound/parazit/baseball/throw.wav"));
    G_LogPrintf("PARAZIT 4.2.0 bat throw release slot=%d owner=%d batEnt=%d charges=%d next=%d speed=%.1f rangeM=%.2f\n",
        slot, int(e - g_entities), int(ent - g_entities), cl.pers.parazitBatCharges, int(next), double(speed), double(rangeMeters));
}
} // namespace

static void G_420BatReleasePending(gentity_t *e) {
    if (!e || !e->client) return;
    BatRelease420(e);
}

static void G_420Voice(gentity_t *s,gentity_t *v,int mode,const char* id) {
    if(mode!=SAY_TEAM && mode!=SAY_BUDDY)return;
    const int icon=p420::voiceIcon(id);if(icon<0)return;
    if(Debug420())G_LogPrintf("PARAZIT 4.2.0 tactical voice sender=%d viewer=%d mode=%d id=%s icon=%d\n",
        int(s-g_entities),int(v-g_entities),mode,id?id:"",icon);
    Grant420(s-g_entities,v-g_entities,icon);
}
void G_420Marker(gentity_t *e,int icon) {
    if(!e || !e->client || icon<0 || icon>=static_cast<int>(p420::Icon::Count) || !C420("g_parazitTacticalIcons",0,1))return;
    int slot=e-g_entities;if(slot<0 || slot>=level.maxclients)return;
    if(!BeginGrant420(slot,icon))return;
    for(int v=0;v<level.maxclients;++v)if(AddMarker420(slot,v,icon)&&Debug420())
        G_LogPrintf("PARAZIT 4.2.0 tactical state sender=%d viewer=%d icon=%d\n",slot,v,icon);
}
void G_420Frame() {
    // Server-authoritative bat throw windup/release validation and HUD sync.
    for(int s=0;s<level.maxclients;++s) {
        auto &e=g_entities[s]; if(!e.inuse||!e.client)continue;
        auto &cl=*e.client;
        cl.ps.stats[STAT_PARAZIT_BAT_CHARGES]=cl.pers.parazitBatCharges;
        if(cl.pers.parazitBatThrowAt) {
            if(level.time>=cl.pers.parazitBatThrowAt) {
                cl.pers.parazitBatThrowAt=0;
                if(Match420() && Alive420(&e) && cl.ps.weapon==WP_PARAZIT_BAT &&
                   COM_BitCheck(cl.ps.weapons,WP_PARAZIT_BAT) && C420("g_parazitBaseballBat",0,1) &&
                   ClassAllowsBat420(&e) && C420("g_parazitBaseballBatThrow",0,1))
                    BatRelease420(&e);
                else
                    trap_SendServerCommand(s,"xprzbatthrowcancel");
            }
        }
    }
    // Delayed contact aligns with the downward swing. Cancel on death, weapon switch or pause.
    for(int s=0;s<level.maxclients;++s) {
        auto &e=g_entities[s]; if(!e.inuse||!e.client)continue;
        auto &cl=*e.client; if(!cl.pers.parazitBatStrikeAt && !cl.pers.parazitBatWhooshAt)continue;
        const bool enabled=C420("g_parazitBaseballBat",0,1) && ClassAllowsBat420(&e);
        if(!p42::BatStrikePendingValid(Match420(),Alive420(&e),COM_BitCheck(cl.ps.weapons,WP_PARAZIT_BAT),
            cl.ps.weapon==WP_PARAZIT_BAT,enabled)) {
            cl.pers.parazitBatStrikeAt=0;cl.pers.parazitBatWhooshAt=0;continue;
        }
        if(cl.pers.parazitBatWhooshAt && level.time>=cl.pers.parazitBatWhooshAt) {
            cl.pers.parazitBatWhooshAt=0;
            const bool heavy = ((level.time + s) % 2) != 0;
            G_AddEvent(&e,EV_GENERAL_SOUND,G_SoundIndex(heavy?"sound/parazit/baseball/swing_heavy.wav":"sound/parazit/baseball/swing_light.wav"));
        }
        if(cl.pers.parazitBatStrikeAt && level.time>=cl.pers.parazitBatStrikeAt) {cl.pers.parazitBatStrikeAt=0;StrikeBat420(&e);}
    }
    if(level.time<frame420)return;
    frame420=level.time+p42::TacticalRefreshMs;
    // Auto-recover a nearby settled thrown bat; Activate still allows a longer reach.
    for(int s=0;s<level.maxclients;++s) {
        auto &e=g_entities[s]; if(!e.inuse||!e.client||!Alive420(&e))continue;
        for(int i=0;i<p42::BatThrowMaxActive;++i) {
            auto &b=batThrows420[i]; if(b.entNum<0||!b.settled)continue;
            vec3_t delta; VectorSubtract(e.client->ps.origin,g_entities[b.entNum].r.currentOrigin,delta);
            if(DotProduct(delta,delta)<=72.f*72.f && BatPickupSlot420(i,&e)) break;
        }
    }
    const bool enabled=C420("g_parazitTacticalIcons",0,1)&&Match420();
    if(enabled && C420("g_parazitTacticalAutoStatus",0,1) && level.time>=auto420) {
        auto420=level.time+2000;
        int best=-1,score=0;
        for(int s=0;s<level.maxclients;++s) if(Alive420(&g_entities[s]) && g_entities[s].client->ps.persistant[PERS_SCORE]>score) {
            best=s;score=g_entities[s].client->ps.persistant[PERS_SCORE];
        }
        if(best>=0)G_420Marker(&g_entities[best],27);
        for(int s=0;s<level.maxclients;++s) {
            auto &e=g_entities[s];if(!e.inuse||!e.client)continue;
            if(Alive420(&e)) {
                if(e.health<=25)G_420Marker(&e,22);
                if(e.s.onFireEnd>level.time)G_420Marker(&e,25);
                auto w=G_GetPrimaryWeaponForClient(e.client);
                if(w!=WP_NONE && e.client->ps.ammo[BG_FindAmmoForWeapon(w)]<=0 && e.client->ps.ammoclip[BG_FindClipForWeapon(w)]<=2)G_420Marker(&e,24);
            } else if(e.health<=0 && e.client->ps.pm_type==PM_DEAD && !(e.client->ps.pm_flags&PMF_LIMBO) && !(e.client->ps.eFlags&EF_PLAYDEAD))G_420Marker(&e,23);
        }
    }
    for(int v=0;v<level.maxclients;++v) {
        if(!g_entities[v].inuse || !g_entities[v].client || g_entities[v].client->pers.connected!=CON_CONNECTED || (g_entities[v].r.svFlags&SVF_BOT))continue;
        char packet[768]="xprzicon";int count=0;
        for(auto &m:markers420[v]) {
            if(m.sender<0)continue;
            const auto &s=g_entities[m.sender];
            if(!enabled || m.until<=level.time || !s.client || s.client->pers.connectTime!=m.connect ||
               s.client->sess.sessionTeam!=m.team || s.client->sess.playerType!=m.role || !Eligible420(m.sender,v,m.icon) ||
               (m.icon==0 && (s.health>m.baseline || p420::needMedicFulfilled(s.health,s.client->ps.stats[STAT_MAX_HEALTH]))) ||
               (m.icon==1 && PrimaryAmmo420(s)>m.baseline) ||
               (m.icon==22 && s.health>25) ||
               (m.icon==23 && s.health>0)) {m={};continue;}
            const auto &ps=s.client->ps;
            Q_strcat(packet,sizeof(packet),va(" %d %d %d %d %d %d",m.sender,m.icon,m.team,
                int(ps.origin[0]),int(ps.origin[1]),int(ps.origin[2]+ps.viewheight+12)));
            ++count;
        }
        if(count||sent420[v]) trap_SendServerCommand(v,packet);
        if(count&&Debug420()) G_LogPrintf("PARAZIT 4.2.0 tactical packet viewer=%d count=%d data=%s\n",v,count,packet);
        sent420[v]=count>0;
    }
}
bool G_420Command(gentity_t *e,const char *cmd) {
    auto &cl=*e->client;
    if(!Q_stricmp(cmd,"parazit_melee") || !Q_stricmp(cmd,"parazit_bat")) {
        char arg[16]={};
        if(trap_Argc()==2) trap_Argv(1,arg,sizeof(arg));
        if(cl.pers.connected==CON_CONNECTED && arg[0]) {
            const bool on=!Q_stricmp(arg,"1")||!Q_stricmp(arg,"on")||!Q_stricmp(arg,"enable")||!Q_stricmp(arg,"enabled");
            const bool off=!Q_stricmp(arg,"0")||!Q_stricmp(arg,"off")||!Q_stricmp(arg,"disable")||!Q_stricmp(arg,"disabled");
            if(on||off) {
                if(on && (!C420("g_parazitBaseballBat",0,1) || !ClassAllowsBat420(e))) {
                    cl.pers.parazitBatSelected=false;
                } else {
                    cl.pers.parazitBatSelected=on;
                    if(on) {
                        cl.sess.latchPlayerWeapon=WP_PARAZIT_BAT;
                        cl.sess.playerWeapon=WP_PARAZIT_BAT;
                    } else if(cl.sess.latchPlayerWeapon==WP_PARAZIT_BAT || cl.sess.playerWeapon==WP_PARAZIT_BAT) {
                        const weapon_t fallback=(cl.sess.sessionTeam==TEAM_AXIS)?WP_MP40:WP_THOMPSON;
                        cl.sess.latchPlayerWeapon=fallback;
                        cl.sess.playerWeapon=fallback;
                    }
                }
                G_LogPrintf("PARAZIT 4.2.0 bat loadout slot=%d selected=%d primary=%d\n",int(e-g_entities),int(cl.pers.parazitBatSelected),int(cl.sess.latchPlayerWeapon));
            }
        }
        return true;
    }
    if(!Q_stricmp(cmd,"parazit_bat_throw")) {
        if(trap_Argc()!=1) return true;
        G_420BatThrow(e);
        return true;
    }
    const bool shove=!Q_stricmp(cmd,"parazit_playershove"), kick=!Q_stricmp(cmd,"parazit_playerkick");
    if(!shove&&!kick)return false;
    if(!CanAct420(e)||trap_Argc()!=1 || (cl.ps.pm_flags&PMF_LADDER) || (cl.ps.eFlags&(EF_PRONE|EF_ZOOMING|EF_VIEWING_CAMERA)))return true;
    if(shove && !C420("g_parazitPlayerShove",0,1))return true;
    if(kick && !C420("g_parazitPlayerKick",0,1))return true;
    int &next=shove ? cl.pers.parazitShoveNext : cl.pers.parazitKickNext;
    const int cooldown=shove ? C420("g_parazitPlayerShoveCooldown",200,5000)
        : C420("g_parazitPlayerKickCooldown",p42::KickCooldownMinMs,p42::KickCooldownMaxMs);
    if(!p42::CooldownReady(level.time,next))return true;
    next=level.time+cooldown;
    const float range=float(shove ? C420("g_parazitPlayerShoveRange",32,160) : C420("g_parazitPlayerKickRange",32,160));
    trace_t tr;vec3_t forward;auto *v=Target420(e,range,tr,forward);
    if(kick) trap_SendServerCommand(-1,va("xprzkick %d",int(e-g_entities)));
    if(!v || !v->takedamage)return true;
    const bool team=OnSameTeam(e,v);
    G_LogPrintf("PARAZIT 4.2.0 %s slot=%d target=%d team=%d\n",shove?"shove":"kick",int(e-g_entities),int(v-g_entities),int(team));
    G_ParazitAI420Interaction(e,v,shove?1:2);
    if(shove) {
        if(!team) return true;
        int force=C420("g_shove",0,150);
        force=force>0 ? force*5 : C420("g_parazitPlayerShoveForce",0,200)*5;
        if(force>0) Push420(v,forward,force);
        v->client->pmext.wasShoved=qtrue;
        return true;
    }
    const int force=C420("g_parazitPlayerKickForce",0,200);
    const int friendlyDamage=C420("g_parazitPlayerKickFriendlyDamage",0,50);
    if(team) {
        if(!C420("g_parazitPlayerKickTeam",0,1)) return true;
        if(force) Push420(v,forward,force);
        G_AddEvent(v,EV_GENERAL_SOUND,G_SoundIndex("sound/parazit/baseball/kick.wav"));
        if(g_friendlyFire.integer && friendlyDamage>0) {
            const int dmg=p42::KickDamage(true,false,0,true,friendlyDamage);
            if(dmg) G_Damage(v,e,e,forward,tr.endpos,dmg,0,MOD_KICKED);
            G_LogPrintf("PARAZIT 4.2.0 kick friendly damage attacker=%d target=%d dmg=%d health=%d\n",
                int(e-g_entities),int(v-g_entities),dmg,int(v->health));
        }
        return true;
    }
    if(!C420("g_parazitPlayerKickEnemy",0,1))return true;
    if(force) Push420(v,forward,force);
    G_AddEvent(v,EV_GENERAL_SOUND,G_SoundIndex("sound/parazit/baseball/kick.wav"));
    const int dmg=p42::KickDamage(false,true,C420("g_parazitPlayerKickDamage",0,50),false,0);
    if(dmg)G_Damage(v,e,e,forward,tr.endpos,dmg,0,MOD_KICKED);
    G_LogPrintf("PARAZIT 4.2.0 kick damage attacker=%d target=%d dmg=%d health=%d\n",
        int(e-g_entities),int(v-g_entities),dmg,int(v->health));
    return true;
}
void G_420BatHit(gentity_t *e) {
    if(!e || !e->client) return;
    auto &cl=*e->client;
    if(!CanAct420(e) || cl.ps.weapon!=WP_PARAZIT_BAT || !COM_BitCheck(cl.ps.weapons,WP_PARAZIT_BAT)) return;
    if(cl.pers.parazitBatThrowAt) return;
    if(!C420("g_parazitBaseballBat",0,1) || !ClassAllowsBat420(e)) return;
    if(!p42::CooldownReady(level.time,cl.pers.parazitBatNext))return;
    const int configured=C420("g_parazitBaseballBatCooldown",p42::BatCooldownMinMs,p42::BatCooldownMaxMs);
    const int speed=C420("g_parazitBaseballBatAttackSpeed",50,200);
    const int cooldown=p42::ClampInt(configured*100/speed,p42::BatCooldownMinMs,p42::BatCooldownMaxMs);
    cl.pers.parazitBatNext=level.time+cooldown;
    cl.ps.weaponTime=(cl.ps.weaponTime>cooldown?cl.ps.weaponTime:cooldown);
    cl.pers.parazitBatStrikeAt=level.time+p42::BatContactMs;
    cl.pers.parazitBatWhooshAt=level.time+p42::BatWindupMs;
    cl.ps.powerups[PW_OPS_DISGUISED]=0;
    if(cl.pers.character && cl.pers.character->animModelInfo)
        BG_AnimScriptEvent(&cl.ps,cl.pers.character->animModelInfo,ANIM_ET_FIREWEAPON,qfalse,qfalse);
    G_LogPrintf("PARAZIT 4.2.0 bat swing slot=%d whoosh=%d contact=%d cooldown=%d speed=%d\n",
        int(e-g_entities),cl.pers.parazitBatWhooshAt,cl.pers.parazitBatStrikeAt,cooldown,speed);
    trap_SendServerCommand(-1,va("xprzbat %d",int(e-g_entities)));
}
namespace {
void StrikeBat420(gentity_t *e) {
    trace_t tr;vec3_t forward;
    const float range=float(C420("g_parazitBaseballBatRange",32,160));
    auto *v=Target420(e,range,tr,forward);
    if(!v) {
        if(tr.fraction<1.f && !(tr.surfaceFlags&SURF_NOIMPACT)) {
            const bool objectHit=tr.entityNum>=0 && tr.entityNum<ENTITYNUM_WORLD;
            const bool groundHit=tr.plane.normal[2]>0.6f;
            PlayBatImpact420(tr.endpos,groundHit?"sound/parazit/baseball/hit_ground.wav":"sound/parazit/baseball/hit_wall.wav");
            G_LogPrintf("PARAZIT 4.2.0 bat %s slot=%d fraction=%.2f\n",objectHit?"object":(groundHit?"ground":"wall"),
                int(e-g_entities),double(tr.fraction));
        }
        return;
    }
    const bool friendly=OnSameTeam(e,v);
    G_LogPrintf("PARAZIT 4.2.0 bat contact slot=%d target=%d friendly=%d\n",
        int(e-g_entities),int(v-g_entities),int(friendly));
    G_AddEvent(v,EV_GENERAL_SOUND,G_SoundIndex("sound/parazit/baseball/hit_player.wav"));
    if(!v->takedamage || (friendly&&!C420("g_parazitBaseballBatFriendlyDamage",0,1)))return;
    const bool head=tr.endpos[2]>=v->client->ps.origin[2]+v->client->ps.viewheight-4.f;
    const int dmg=p42::BatDamage(head,C420("g_parazitBaseballBatDamage",0,100),C420("g_parazitBaseballBatHeadshotDamage",0,100));
    const int knockback=C420("g_parazitBaseballBatKnockback",0,200);
    if(knockback) Push420(v,forward,knockback);
    if(dmg) {
        const int before=v->health;
        G_Damage(v,e,e,forward,tr.endpos,dmg,DAMAGE_NO_KNOCKBACK,MOD_PARAZIT_BAT);
        // Reuse ET's normal configurable blood/wound effect only on actual damage.
        const bool damaged=v->health<before;
        if(damaged && C420("g_parazitBaseballBatBlood",0,1)) if(auto *fx=G_TryTempEntity(tr.endpos,EV_MISSILE_HIT)) {
            fx->s.otherEntityNum=v-g_entities;fx->s.eventParm=DirToByte(tr.plane.normal);fx->s.weapon=WP_PARAZIT_BAT;
            fx->s.clientNum=e->r.ownerNum;
        }
        G_LogPrintf("PARAZIT 4.2.0 bat damage attacker=%d target=%d head=%d dmg=%d health_before=%d health_after=%d blood=%d\n",
            int(e-g_entities),int(v-g_entities),int(head),dmg,before,int(v->health),damaged?1:0);
    }
}
} // namespace

void G_420BatThrow(gentity_t *e) {
    if(!e || !e->client) return;
    auto &cl=*e->client;
    if(!CanAct420(e) || cl.ps.weapon!=WP_PARAZIT_BAT || !COM_BitCheck(cl.ps.weapons,WP_PARAZIT_BAT)) return;
    if(!C420("g_parazitBaseballBat",0,1) || !ClassAllowsBat420(e)) return;
    if(!C420("g_parazitBaseballBatThrow",0,1)) return;
    const int max=p42::BatThrowMaxNormalize((int)trap_Cvar_VariableIntegerValue("g_parazitBaseballBatThrowMax"));
    if(max==0) return;
    if(cl.pers.parazitBatStrikeAt || cl.pers.parazitBatWhooshAt || cl.pers.parazitBatThrowAt || cl.ps.weaponTime>0) return;
    if(!p42::CooldownReady(level.time,cl.pers.parazitBatThrowNext)) return;
    if(cl.pers.parazitBatCharges==p42::BatChargesHidden) cl.pers.parazitBatCharges=max;
    if(cl.pers.parazitBatCharges==0) return;
    if(BatActiveCount420()>=p42::BatThrowMaxActive) {
        trap_SendServerCommand(e-g_entities,"print \"Too many thrown baseball bats on the field.\\n\"");
        return;
    }
    const int cooldown=C420("g_parazitBaseballBatThrowCooldown",p42::BatThrowMinCooldownMs,p42::BatThrowMaxCooldownMs);
    cl.pers.parazitBatThrowNext=level.time+cooldown;
    cl.pers.parazitBatThrowAt=level.time+p42::BatThrowWindupMs;
    cl.ps.weaponTime=(cl.ps.weaponTime>p42::BatThrowWindupMs?cl.ps.weaponTime:p42::BatThrowWindupMs);
    cl.ps.powerups[PW_OPS_DISGUISED]=0;
    if(cl.pers.character && cl.pers.character->animModelInfo)
        BG_AnimScriptEvent(&cl.ps,cl.pers.character->animModelInfo,ANIM_ET_DROPWEAPON,qfalse,qtrue);
    cl.ps.stats[STAT_PARAZIT_BAT_CHARGES]=cl.pers.parazitBatCharges;
    trap_SendServerCommand(-1,va("xprzbatthrowwind %d",int(e-g_entities)));
    G_LogPrintf("PARAZIT 4.2.0 bat throw windup slot=%d release=%d cooldown=%d max=%d charges=%d\n",
        int(e-g_entities),cl.pers.parazitBatThrowAt,cooldown,max,cl.pers.parazitBatCharges);
}

bool G_420BatTryPickupNear(gentity_t *ent) {
    if(!ent || !ent->client || !Alive420(ent)) return false;
    if(!C420("g_parazitBaseballBatThrowPickup",0,1)) return false;
    if(!C420("g_parazitBaseballBat",0,1) || !C420("g_parazitBaseballBatThrow",0,1) || !ClassAllowsBat420(ent)) return false;
    const int max=p42::BatThrowMaxNormalize((int)trap_Cvar_VariableIntegerValue("g_parazitBaseballBatThrowMax"));
    if(max==0) return false;
    auto &cl=*ent->client;
    int best=-1; float bestDist=112.f*112.f;
    for(int i=0;i<p42::BatThrowMaxActive;++i) {
        auto &b=batThrows420[i];
        if(b.entNum<0 || !b.settled) continue;
        if(b.entNum<0 || b.entNum>=level.num_entities) continue;
        gentity_t *bat=&g_entities[b.entNum];
        if(!bat->inuse || !bat->classname || Q_stricmp(bat->classname,"parazit_bat_throw")) continue;
        if(max>0 && cl.pers.parazitBatCharges>=max) continue;
        vec3_t delta; VectorSubtract(ent->client->ps.origin,bat->r.currentOrigin,delta);
        const float d2=DotProduct(delta,delta);
        if(d2<bestDist) { bestDist=d2; best=i; }
    }
    return best>=0 && BatPickupSlot420(best,ent);
}
