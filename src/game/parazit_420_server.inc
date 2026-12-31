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
char lastMembership420[MAX_CLIENTS][128];
int lastPacketTime420[MAX_CLIENTS];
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
} // namespace
void G_420Reset() {
    for(auto &row:markers420) for(auto &m:row) m={};
    memset(lastGrant420,0,sizeof(lastGrant420));
    memset(sent420,0,sizeof(sent420));
    memset(lastMembership420,0,sizeof(lastMembership420));
    memset(lastPacketTime420,0,sizeof(lastPacketTime420));
    frame420=auto420=0;
}
void G_420ClearClient(int slot) {
    if(slot<0||slot>=MAX_CLIENTS)return;
    for(auto &row:markers420) for(auto &m:row) if(m.sender==slot) m={};
    for(auto &m:markers420[slot])m={};
    memset(lastGrant420[slot],0,sizeof(lastGrant420[slot]));sent420[slot]=false;
    lastMembership420[slot][0]=0;lastPacketTime420[slot]=0;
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
    if(level.time<frame420)return;
    frame420=level.time+p42::TacticalRefreshMs;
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
        char packet[768]="xprzicon", membership[128]="";int count=0;
        for(auto &m:markers420[v]) {
            if(m.sender<0)continue;
            const auto &s=g_entities[m.sender];
            if(!enabled || m.until<=level.time || !s.client || s.client->pers.connectTime!=m.connect ||
               s.client->sess.sessionTeam!=m.team || s.client->sess.playerType!=m.role || !Eligible420(m.sender,v,m.icon) ||
               (m.icon==0 && (s.health>m.baseline || p420::needMedicFulfilled(s.health,s.client->ps.stats[STAT_MAX_HEALTH]))) ||
               (m.icon==1 && PrimaryAmmo420(s)>m.baseline) ||
               (m.icon==22 && s.health>25) ||
               (m.icon==23 && s.health>0) ||
               (m.icon==24 && PrimaryAmmo420(s)>2) ||
               (m.icon==25 && s.s.onFireEnd<=level.time)) {m={};continue;}
            const auto &ps=s.client->ps;
            Q_strcat(packet,sizeof(packet),va(" %d %d %d %d %d %d",m.sender,m.icon,m.team,
                int(ps.origin[0]),int(ps.origin[1]),int(ps.origin[2]+ps.viewheight+12)));
            Q_strcat(membership,sizeof(membership),va(" %d %d %d",m.sender,m.icon,m.team));
            ++count;
        }
        const bool changed=strcmp(lastMembership420[v],membership)!=0;
        if((count||sent420[v]) && p42::TacticalSendDue(changed,level.time,lastPacketTime420[v])) {
            trap_SendServerCommand(v,packet);
            Q_strncpyz(lastMembership420[v],membership,sizeof(lastMembership420[v]));
            lastPacketTime420[v]=level.time;
            if(count&&Debug420()) G_LogPrintf("PARAZIT 4.2.0 tactical packet viewer=%d count=%d data=%s\n",v,count,packet);
        }
        sent420[v]=count>0;
    }
}
bool G_420Command(gentity_t *e,const char *cmd) {
    auto &cl=*e->client;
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
        G_AddEvent(v,EV_GENERAL_SOUND,G_SoundIndex("sound/parazit/kick/kick.wav"));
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
    G_AddEvent(v,EV_GENERAL_SOUND,G_SoundIndex("sound/parazit/kick/kick.wav"));
    const int dmg=p42::KickDamage(false,true,C420("g_parazitPlayerKickDamage",0,50),false,0);
    if(dmg)G_Damage(v,e,e,forward,tr.endpos,dmg,0,MOD_KICKED);
    G_LogPrintf("PARAZIT 4.2.0 kick damage attacker=%d target=%d dmg=%d health=%d\n",
        int(e-g_entities),int(v-g_entities),dmg,int(v->health));
    return true;
}
