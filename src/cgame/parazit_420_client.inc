#include <bgame/parazit_tactical_icon_rules.h>
#include <bgame/parazit_420_rules.h>
#include <cstdlib>
namespace p420 = parazit_tactical;
namespace p42 = parazit_420;
namespace {
struct ClientMarker420 {int sender,icon,team;vec3_t pos;};
ClientMarker420 cm420[p42::TacticalMarkerMaxPerViewer];
int count420, until420;
qhandle_t shader420[static_cast<unsigned>(p420::Icon::Count)], boot420;
int kickStart420[MAX_CLIENTS], batStart420[MAX_CLIENTS], batThrowWind420[MAX_CLIENTS], batThrowRelease420[MAX_CLIENTS];
bool Int420(int arg,int &out) {
    char buf[32];Q_strncpyz(buf,CG_Argv(arg),sizeof(buf));
    if(!buf[0])return false;
    char *end=nullptr; long n=strtol(buf,&end,10);
    if(*end || n< -131072 || n>131072)return false;
    out=int(n);return true;
}
int Role420(p420::Role role) {
    switch(role){case p420::Role::Medic:return PC_MEDIC;case p420::Role::Engineer:return PC_ENGINEER;
    case p420::Role::FieldOps:return PC_FIELDOPS;case p420::Role::Soldier:return PC_SOLDIER;
    case p420::Role::CovertOps:return PC_COVERTOPS;default:return -1;}
}
}
bool CG_420Enabled(const char *key) {return !strcmp(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO),key),"1");}
void CG_420Reset(){
    count420=until420=0;boot420=0;memset(shader420,0,sizeof(shader420));
    for(int i=0;i<MAX_CLIENTS;++i) kickStart420[i]=batStart420[i]=batThrowWind420[i]=batThrowRelease420[i]=-1000;
}
bool CG_420SuppressVoice(const char *id) {
    if(!CG_420Enabled("g_parazitTacticalIcons"))return false;
    return p420::voiceIcon(id)>=0;
}
void CG_420Parse() {
    const int argc=trap_Argc();count420=0;
    if(argc<1 || argc>1+6*p42::TacticalMarkerMaxPerViewer || (argc-1)%6 || !CG_420Enabled("g_parazitTacticalIcons"))return;
    for(int i=1;i<argc;i+=6) {
        int n[6];bool valid=true;for(int j=0;j<6;++j)if(!Int420(i+j,n[j]))valid=false;
        if(!valid || n[0]<0 || n[0]>=MAX_CLIENTS || n[1]<0 || n[1]>=static_cast<int>(p420::Icon::Count) ||
           (n[2]!=TEAM_AXIS&&n[2]!=TEAM_ALLIES))continue;
        auto &m=cm420[count420++];m.sender=n[0];m.icon=n[1];m.team=n[2];VectorSet(m.pos,n[3],n[4],n[5]);
    }
    if(count420) until420=cg.time+p42::MarkerPacketResultMs;
}
void CG_420Draw() {
    if(!cg.snap||!cg_parazitTacticalIcons.integer||!CG_420Enabled("g_parazitTacticalIcons")||cg.time>=until420||cg.intermissionStarted||cg.showGameView||cg.cameraMode||cg.demoPlayback||cg.mvTotalClients)return;
    const auto &ps=cg.snap->ps;
    if(ps.clientNum!=cg.clientNum||ps.pm_type!=PM_NORMAL||ps.stats[STAT_HEALTH]<=0||(ps.pm_flags&(PMF_LIMBO|PMF_FOLLOW)))return;
    const int sizeInt=cg_parazitTacticalIconSize.integer<16?16:(cg_parazitTacticalIconSize.integer>48?48:cg_parazitTacticalIconSize.integer);
    const float size=float(sizeInt);
    const float sw=Ccg_WideX(SCREEN_WIDTH);
    float usedX[p42::TacticalMarkerMaxPerViewer],usedY[p42::TacticalMarkerMaxPerViewer];int used=0;
    int drawnSender[p42::TacticalMarkerMaxPerViewer],drawnIcon[p42::TacticalMarkerMaxPerViewer],drawn=0;
    for(int i=0;i<count420;++i) {
        auto &m=cm420[i];const auto *r=p420::rule(static_cast<p420::Icon>(m.icon));
        if(!r||m.sender==cg.clientNum||ps.persistant[PERS_TEAM]!=m.team||!cgs.clientinfo[m.sender].infoValid||cgs.clientinfo[m.sender].team!=m.team)continue;
        if(r->receiver!=p420::Role::Any && Role420(r->receiver)!=ps.stats[STAT_PLAYER_CLASS])continue;
        bool duplicate=false;for(int d=0;d<drawn;++d) if(drawnSender[d]==m.sender && drawnIcon[d]==m.icon) duplicate=true;
        if(duplicate)continue;
        vec3_t pos;VectorCopy(m.pos,pos);
        // No client-side position extrapolation for hidden entities.
        if(!r->throughWall) {
            const auto &ce=cg_entities[m.sender];if(!ce.currentValid||ce.currentState.eType!=ET_PLAYER)continue;
            trace_t tr;CG_Trace(&tr,cg.refdef.vieworg,nullptr,nullptr,pos,cg.clientNum,MASK_SHOT);
            if(tr.fraction<1.f && tr.entityNum!=m.sender)continue;
        }
        vec2_t point;if(!WorldToScreen(pos,point)||cg.refdef.width<=0||cg.refdef.height<=0)continue;
        float x=point[0]*sw/cg.refdef.width,y=point[1]*SCREEN_HEIGHT/cg.refdef.height;
        if(x<size*.5f||x>sw-size*.5f||y<size*.5f||y>SCREEN_HEIGHT-size*.5f)continue;
        // Stack overlapping markers (same sender or shared screen anchor) instead of drawing on top.
        for(int attempt=0;attempt<p42::TacticalMarkerMaxPerViewer;++attempt) {
            bool overlap=false;
            for(int u=0;u<used;++u) if(p420::markerRectsOverlap(x-size*.5f,y-size*.5f,size,usedX[u],usedY[u],size)) {overlap=true;break;}
            if(!overlap) break;
            y-=size+2.f;
            if(y<size*.5f) y=size*.5f+attempt*(size+2.f);
        }
        if(!shader420[m.icon])shader420[m.icon]=trap_R_RegisterShaderNoMip(r->shader);
        if(shader420[m.icon]){
            trap_R_SetColor(nullptr);CG_DrawPic(x-size*.5f,y-size*.5f,size,size,shader420[m.icon]);
            if(used<p42::TacticalMarkerMaxPerViewer){usedX[used]=x-size*.5f;usedY[used]=y-size*.5f;++used;}
            if(drawn<p42::TacticalMarkerMaxPerViewer){drawnSender[drawn]=m.sender;drawnIcon[drawn]=m.icon;++drawn;}
        }
    }
}
void CG_420KickStart() {
    int id=cg.clientNum;
    if(trap_Argc()>=2 && (!Int420(1,id)||id<0||id>=MAX_CLIENTS))return;
    if(id>=0&&id<MAX_CLIENTS)kickStart420[id]=cg.time;
}
void CG_420BatStart() {
    int id=cg.clientNum;
    if(trap_Argc()>=2 && (!Int420(1,id)||id<0||id>=MAX_CLIENTS))return;
    if(id>=0&&id<MAX_CLIENTS)batStart420[id]=cg.time;
}
qboolean CG_420BatAnim(int clientNum, int now, int *frame, int *oldframe, float *backlerp) {
    if(frame)*frame=0;if(oldframe)*oldframe=0;if(backlerp)*backlerp=0.f;
    if(clientNum<0||clientNum>=MAX_CLIENTS)return qfalse;
    const int t=now-batStart420[clientNum];
    if(t<0)return qfalse;
    const float f=float(t)*float(p42::BatFrameRate)/1000.f;
    const int f0=int(f);
    if(f0>=p42::BatFrameCount-1)return qfalse;
    if(oldframe)*oldframe=f0;
    if(frame)*frame=f0+1;
    if(backlerp)*backlerp=1.f-(f-float(f0));
    return qtrue;
}
void CG_420BatCancel(int clientNum) {
    if(clientNum>=0&&clientNum<MAX_CLIENTS)batStart420[clientNum]=-10000;
}
void CG_420BatWindStart() {
    int id=cg.clientNum;
    if(trap_Argc()>=2 && (!Int420(1,id)||id<0||id>=MAX_CLIENTS))return;
    if(id>=0&&id<MAX_CLIENTS) { batThrowWind420[id]=cg.time; batThrowRelease420[id]=-1000; }
}
void CG_420BatThrowStart() {
    int id=cg.clientNum;
    if(trap_Argc()>=2 && (!Int420(1,id)||id<0||id>=MAX_CLIENTS))return;
    if(id>=0&&id<MAX_CLIENTS) { batThrowRelease420[id]=cg.time; batThrowWind420[id]=-1000; batStart420[id]=-10000; }
}
void CG_420BatWindCancel() {
    int id=cg.clientNum;
    if(trap_Argc()>=2 && (!Int420(1,id)||id<0||id>=MAX_CLIENTS))return;
    if(id>=0&&id<MAX_CLIENTS)batThrowWind420[id]=-1000;
}
void CG_420BatSwitch() {
    int weapon=-1;
    if(trap_Argc()<2||!Int420(1,weapon)||weapon<0||weapon>=WP_NUM_WEAPONS)return;
    cg.weaponSelect=weapon;
    cg.weaponSelectTime=cg.time;
}
bool CG_420BatWindActive(int clientNum, int now, float *phase) {
    if(phase)*phase=0.f;
    if(clientNum<0||clientNum>=MAX_CLIENTS)return false;
    const int t=now-batThrowWind420[clientNum];
    if(t<0||t>=p42::BatThrowWindupMs)return false;
    if(phase)*phase=float(t)/float(p42::BatThrowWindupMs);
    return true;
}
bool CG_420BatReleaseHide(int clientNum, int now) {
    if(clientNum<0||clientNum>=MAX_CLIENTS)return false;
    const int t=now-batThrowRelease420[clientNum];
    return t>=0 && t<170;
}
void CG_420DrawKick() {
    int t=cg.time-kickStart420[cg.clientNum];
    if(t<0||t>=p42::KickAnimationMs||!cg.snap||cg.renderingThirdPerson||cg.cameraMode||cg.showGameView||cg.snap->ps.pm_type!=PM_NORMAL||cg.snap->ps.clientNum!=cg.clientNum)return;
    if(!boot420)boot420=trap_R_RegisterModel("models/parazit/baseball/boot.md3");
    if(!boot420)return;
    const float phase=1.f-fabsf(float(t)-190.f)/190.f;
    refEntity_t boot={};boot.hModel=boot420;boot.reType=RT_MODEL;boot.renderfx=RF_FIRST_PERSON|RF_DEPTHHACK|RF_MINLIGHT;
    VectorCopy(cg.refdef.vieworg,boot.origin);
    VectorMA(boot.origin,12.f+18.f*phase,cg.refdef.viewaxis[0],boot.origin);
    VectorMA(boot.origin,-9.f,cg.refdef.viewaxis[1],boot.origin);
    VectorMA(boot.origin,-22.f+11.f*phase,cg.refdef.viewaxis[2],boot.origin);
    AxisCopy(cg.refdef.viewaxis,boot.axis);
    // Tilt the boot upward during the extension so the kick reads from first person.
    vec3_t tmp0,tmp2;
    RotatePointAroundVector(tmp0,cg.refdef.viewaxis[1],boot.axis[0],-12.f*phase);
    VectorCopy(tmp0,boot.axis[0]);
    RotatePointAroundVector(tmp2,cg.refdef.viewaxis[1],boot.axis[2],-12.f*phase);
    VectorCopy(tmp2,boot.axis[2]);
    trap_R_AddRefEntityToScene(&boot);
}
void CG_420DrawTPKick(centity_t *cent, const refEntity_t *parent) {
    if(!cent||!parent||!cg.snap||cg.cameraMode||cg.showGameView)return;
    int id=cent->currentState.clientNum;
    if(id<0||id>=MAX_CLIENTS)return;
    if(id==cg.clientNum && !cg.renderingThirdPerson)return;
    const int t=cg.time-kickStart420[id];
    if(t<0||t>=p42::KickAnimationMs)return;
    if(!boot420)boot420=trap_R_RegisterModel("models/parazit/baseball/boot.md3");
    if(!boot420)return;
    const float phase=1.f-fabsf(float(t)-190.f)/190.f;
    refEntity_t boot={};boot.hModel=boot420;boot.reType=RT_MODEL;boot.renderfx=(parent->renderfx|RF_MINLIGHT)&~RF_FIRST_PERSON;
    VectorCopy(parent->origin,boot.origin);
    VectorMA(boot.origin,10.f+24.f*phase,parent->axis[0],boot.origin);
    VectorMA(boot.origin,1.f+8.f*phase,parent->axis[2],boot.origin);
    VectorMA(boot.origin,-5.f,parent->axis[1],boot.origin);
    AxisCopy(parent->axis,boot.axis);
    vec3_t tmp0,tmp2;
    RotatePointAroundVector(tmp0,parent->axis[1],boot.axis[0],-20.f*phase);
    VectorCopy(tmp0,boot.axis[0]);
    RotatePointAroundVector(tmp2,parent->axis[1],boot.axis[2],-20.f*phase);
    VectorCopy(tmp2,boot.axis[2]);
    trap_R_AddRefEntityToScene(&boot);
}
void CG_420BatPoseTP(centity_t *cent, refEntity_t *gun, const refEntity_t *parent) {
    // PARAZIT 4.2.0 SkeletalRework: the dedicated torso clips
    // (parazit_bat_idle/walk/run/crouch/attack/throw) already animate both
    // hands and the bat grip on the human skeleton. On entry "gun" is already
    // positioned on tag_weapon (CG_PositionEntityOnTag); apply the measured
    // constant hand-to-bat local correction from bat_stance_integration.json.
    // No procedural rotation, no reflection and no double transform.
    (void)cent;
    if(!gun||!parent||!parent->hModel)return;
    static const float kBatOffset[3]={0.5199575384f,0.2171241307f,-0.5373593099f};
    static const float kBatAxes[3][3]={
        {0.26738399f,-0.02468300f,0.96327400f},
        {0.36230170f,-0.92374317f,-0.12423695f},
        {0.89288457f,0.38221550f,-0.23805175f}};
    vec3_t tagOrigin,tagAxis[3],axis[3];
    VectorCopy(gun->origin,tagOrigin);
    AxisCopy(gun->axis,tagAxis);
    VectorCopy(tagOrigin,gun->origin);
    for(int k=0;k<3;++k)VectorMA(gun->origin,kBatOffset[k],tagAxis[k],gun->origin);
    for(int a=0;a<3;++a){
        VectorClear(axis[a]);
        for(int k=0;k<3;++k)VectorMA(axis[a],kBatAxes[a][k],tagAxis[k],axis[a]);
        VectorNormalize(axis[a]);
    }
    AxisCopy(axis,gun->axis);
    // Visual bat size reduced to 90% about its local origin; the MDX grip
    // targets are recalibrated to the scaled handle positions.
    for(int a=0;a<3;++a)VectorScale(gun->axis[a],0.90f,gun->axis[a]);
}
