// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
// Original PARAZIT dossier layout, with live data only. Incorporated once by cg_loadpanel.cpp.
#include <bgame/parazit_briefing_intel.h>
namespace {
qhandle_t dossierFrame, dossierClassStrip, dossierLogo, dossierClasses[5], dossierPreview, dossierCommand;
char dossierMap[MAX_QPATH];
bool dossierModern, dossierGeneric;
const char *const dossierClassNames[] = {"SOLDIER", "MEDIC", "ENGINEER", "FIELD OPS", "COVERT OPS"};
const char *const dossierClassPaths[] = {"soldier", "medic", "engineer", "field_ops", "covert_ops"};

void BriefLine(float x,float y,float width,float scale,vec4_t color,const char *value,fontInfo_t *font) {
    if (!value || !*value || width <= 0.f) return;
    char buf[1024];
    Q_strncpyz(buf,value,sizeof(buf)); parazit_briefing::CleanText(buf);
    for(char *p=buf; *p; ++p) if(*p=='\n'||*p=='\r'||*p=='\t') *p=' ';
    if(CG_Text_Width_Ext(buf,scale,0,font)>width) {
        size_t n=strlen(buf);
        while(n && CG_Text_Width_Ext(buf,scale,0,font)>width-8.f) buf[--n]=0;
        if(n) Q_strcat(buf,sizeof(buf),"...");
    }
    CG_Text_Paint_Ext(x,y,scale,scale,color,buf,0,0,0,font);
}
int BriefParagraph(float x,float y,float width,float scale,int lines,vec4_t color,const char *text) {
    if (!text || !*text || lines<=0) return 0;
    char buffer[2048];
    Q_strncpyz(buffer,text,sizeof(buffer)); parazit_briefing::CleanText(buffer);
    BG_FitTextToWidth_Ext(buffer,scale,width,sizeof(buffer),&bg_loadscreenfont2);
    char *start=buffer;
    int row=0;
    for(; row<lines && *start; ++row) {
        char *end=strchr(start,'\n');
        if(end) *end=0;
        if(row==lines-1 && end && end[1]) {
            char last[256];
            Q_strncpyz(last,start,sizeof(last));
            Q_strcat(last,sizeof(last),"..."); 
            BriefLine(x,y+row*10.f,width,scale,color,last,&bg_loadscreenfont2);
        } else BriefLine(x,y+row*10.f,width,scale,color,start,&bg_loadscreenfont2);
        if(!end) return row+1;
        start=end+1;
    }
    return row;
}
void BriefRegister() {
    dossierFrame=DC->registerShaderNoMip("gfx/parazit/briefing/dossier.jpg");
    dossierClassStrip=DC->registerShaderNoMip("gfx/parazit/briefing/classes.jpg");
    dossierLogo=DC->registerShaderNoMip("ui/przclean/logo");
    for(int i=0;i<5;++i)
        dossierClasses[i]=DC->registerShaderNoMip(va("gfx/parazit/tactical/%s",dossierClassPaths[i]));
    dossierMap[0]=0; dossierPreview=dossierCommand=0; dossierModern=dossierGeneric=false;
}
void BriefMap(const char *map) {
    if(!parazit_briefing::SafeMap(map)) return;
    if(!strcmp(dossierMap,map)) return;
    Q_strncpyz(dossierMap,map,sizeof(dossierMap));
    dossierPreview=parazit_briefing::RegisterPreview(map,[](const char *path){return DC->registerShaderNoMip(path);},&dossierModern);
    dossierGeneric=!dossierPreview;
    if(dossierGeneric) dossierPreview=parazit_briefing::RegisterUnknownPreview([](const char *path){return DC->registerShaderNoMip(path);});
    if(!dossierPreview) dossierPreview=DC->registerShaderNoMip("levelshots/unknownmap");
    // Command map is separate from the photographic preview; never put
    // hypothetical objectives/spawn points over the illustrative image.
    dossierCommand=DC->registerShaderNoMip(va("levelshots/%s_cc.tga",map));
}
void BriefCrop(float x,float y,float w,float h,qhandle_t shader) {
    if(!shader||w<=0||h<=0) return;
    float s=0.f,t=0.f;
    if(w>h)t=(1.f-h/w)*.5f; else s=(1.f-w/h)*.5f;
    CG_DrawPicST(x,y,w,h,s,t,1.f-s,1.f-t,shader);
}
void BriefDraw() {
    const float screen=Ccg_WideX(SCREEN_WIDTH);
    if(screen<480.f) return;
    const auto box=parazit_briefing::Fit(screen);
    const float x=box.x, left=box.leftWidth, right=box.rightX, rw=box.rightWidth;
    const float r=parazit_briefing::PaperX(box), content=parazit_briefing::PaperW(box);
    vec4_t cream={.88f,.83f,.68f,1}, muted={.65f,.62f,.50f,1},
        ink={.17f,.13f,.08f,1}, red={.45f,.12f,.09f,1}, gold={.71f,.55f,.29f,1},
        border={.34f,.29f,.19f,1}, dark={.12f,.13f,.09f,1}, paper={.77f,.68f,.49f,1},
        track={.19f,.17f,.12f,1}, shade={0,0,0,.72f};
    char server[MAX_STRING_CHARS]={}, map[MAX_QPATH], campaign[128], hostname[128], url[128];
    DC->getConfigString(CS_SERVERINFO,server,sizeof(server));
    Q_strncpyz(map,cgs.rawmapname,sizeof(map));
    if(!*map) Q_strncpyz(map,Info_ValueForKey(server,"mapname"),sizeof(map));
    const bool valid=parazit_briefing::SafeMap(map);
    if(valid) BriefMap(map);
    const int slot=cgs.currentCampaignMap,count=cgs.campaignData.mapCount;
    const bool campaignMode=cgs.gametype==GT_WOLF_CAMPAIGN;
    const bool slotValid=campaignMode && valid && parazit_briefing::CampaignSlot(slot,count,MAX_MAPS_PER_CAMPAIGN)
        && !Q_stricmp(cgs.campaignData.mapnames[slot],map);
    const arenaInfo_t *arena=cgs.arenaInfoLoaded?&cgs.arenaData:
        (slotValid?&cgs.campaignData.arenas[slot]:nullptr);
    const auto *intel=valid?parazit_briefing::FindIntel(map):nullptr;
    const char *mapTitle=arena&&arena->longname[0]?arena->longname:(valid?map:"Awaiting map");
    Q_strncpyz(campaign,slotValid?cgs.campaignData.campaignName:"",sizeof(campaign));
    if(campaignMode && !*campaign) Q_strncpyz(campaign,Info_ValueForKey(CG_ConfigString(CS_WOLFINFO),"g_currentCampaign"),sizeof(campaign));
    Q_strncpyz(hostname,Info_ValueForKey(server,"sv_hostname"),sizeof(hostname));
    Q_strncpyz(url,Info_ValueForKey(server,"URL"),sizeof(url));
    trap_R_SetColor(nullptr);
    CG_FillRect(0,0,Ccg_WideX(SCREEN_WIDTH),480,dark);
    if(dossierFrame) CG_DrawPic(x,0,box.width,480,dossierFrame);
    else {
        CG_FillRect(right,0,rw,480,paper);
        BriefLine(r,40,content,.30f,red,"MAP BRIEFING",&bg_loadscreenfont1);
    }
    if(dossierLogo) CG_DrawPic(x+9,7,90,45,dossierLogo);
    BriefLine(x+101,28,left-116,.34f,cream,"PARAZIT-MOD",&bg_loadscreenfont1);
    BriefLine(x+101,44,left-116,.19f,cream,"ENEMY TERRITORY",&bg_loadscreenfont2);
    BriefLine(x+19,91,left-36,.42f,cream,"MISSION BRIEFING",&bg_loadscreenfont1);
    const float px=parazit_briefing::PhotoX(box),py=parazit_briefing::PhotoY,pw=parazit_briefing::PhotoW(box),ph=parazit_briefing::PhotoH;
    CG_FillRect(px,py,pw,ph,dark);
    if(valid&&dossierPreview) BriefCrop(px,py,pw,ph,dossierPreview);
    if(valid&&dossierCommand&&pw>=216.f) {
        const float side=83.f;
        CG_FillRect(px+8,py+ph-side-22,side+10,side+18,paper);
        CG_DrawPic(px+13,py+ph-side-17,side,side,dossierCommand);
        BriefLine(px+13,py+ph-5,side,.135f,ink,"COMMAND MAP",&bg_loadscreenfont2);
    }
    BriefLine(px+3,452,pw-6,.15f,ink,dossierModern?mapTitle:va("%s / %s",mapTitle,dossierGeneric?"NO MAP PREVIEW":"ORIGINAL MAP PREVIEW"),&bg_loadscreenfont2);

    BriefLine(r,75,content,.16f,ink,"MAP:",&bg_loadscreenfont2);
    BriefLine(r,94,content,.30f,ink,mapTitle,&bg_loadscreenfont1);
    BriefLine(r,107,content,.15f,ink,valid?map:"",&bg_loadscreenfont2);
    BriefLine(r,119,content,.16f,ink,campaignMode?va("Campaign: %s",*campaign?campaign:"Unknown"):CG_LoadPanel_GameTypeName(cgs.gametype),&bg_loadscreenfont2);
    BriefLine(r,130,content,.15f,ink,slotValid?va("MAP %d / %d",slot+1,count):campaignMode?"Campaign rotation":"",&bg_loadscreenfont2);
    CG_FillRect(r,135,content,.65f,border);
    const char *description=nullptr;
    if(cgs.gametype==GT_WOLF_LMS) description=arena?arena->lmsdescription:nullptr;
    else if(intel) description=intel->description;
    else if(*cg.objMapDescription_Neutral) description=cg.objMapDescription_Neutral;
    else if(arena) description=arena->description;
    BriefParagraph(r,146,content,.165f,5,ink,description&&*description?description:
        "No scenario text supplied by this map. Use the command map to coordinate with your team.");
    CG_FillRect(r,201,content,.65f,border);
    BriefLine(r,215,content,.20f,ink,"MISSION OBJECTIVES",&bg_loadscreenfont1);
    int rows=0;
    if(cgs.gametype==GT_WOLF_LMS) {
        rows=BriefParagraph(r,228,content,.16f,4,ink,"Eliminate the opposing team and survive the round.");
    } else if(intel && *intel->objectives) {
        char entries[512]; Q_strncpyz(entries,intel->objectives,sizeof(entries));
        for(char *entry=entries; *entry && rows<4;) {
            char *end=strchr(entry,';'); if(end) *end=0;
            rows+=BriefParagraph(r,228+rows*10.f,content,.16f,4-rows,ink,va("- %s",entry));
            if(!end) break;
            entry=end+1;
        }
    } else {
        // Objective configstrings are delivered late by NCS. The local objdata
        // is available before world/model registration and includes both teams.
        for(int i=0;i<MAX_OBJECTIVES && rows<4;++i) {
            for(int team=0;team<2 && rows<4;++team) {
                const char *item=team?cg.objDescription_Axis[i]:cg.objDescription_Allied[i];
                if(!*item) continue;
                char clean[256]; Q_strncpyz(clean,item,sizeof(clean)); parazit_briefing::CleanText(clean);
                const char *value=clean;
                if(!Q_stricmpn(value,"Primary Objective:",18)) value+=18;
                else if(!Q_stricmpn(value,"Secondary Objective:",20)) value+=20;
                else if(!Q_stricmpn(value,"Objective:",10)) value+=10;
                while(*value==' ') ++value;
                if(*value) rows+=BriefParagraph(r,228+rows*10.f,content,.15f,4-rows,ink,
                    va("%s: %s",team?"Axis":"Allies",value));
            }
        }
    }
    if(!rows) BriefParagraph(r,228,content,.16f,3,ink,"Detailed objectives are not supplied in the briefing. Check the mission panel in Limbo.");
    else BriefLine(r,270,content,.135f,ink,"Full objectives: Limbo menu",&bg_loadscreenfont2);
    CG_FillRect(r,276,content,44,paper);
    CG_DrawRect(r,276,content,44,.65f,border);
    BriefLine(r+5,288,content-10,.16f,ink,"INTEL / NOTES",&bg_loadscreenfont1);
    BriefLine(r+5,301,content-10,.15f,ink,"Medics revive; Engineers repair.",&bg_loadscreenfont2);
    BriefLine(r+5,312,content-10,.15f,ink,"Coordinate with your team.",&bg_loadscreenfont2);
    BriefLine(r,334,content,.19f,ink,"CLASS GUIDE",&bg_loadscreenfont1);
    const float tile=(content-12.f)/5.f;
    if(dossierClassStrip) CG_DrawPic(r,340,content,32,dossierClassStrip);
    for(int i=0;i<5;++i) {
        const float tx=r+i*(tile+3.f);
        if(!dossierClassStrip) {
            CG_FillRect(tx,340,tile,42,dark);
            if(dossierClasses[i]) CG_DrawPic(tx+(tile-24.f)*.5f,342,24,24,dossierClasses[i]);
        }
        CG_FillRect(tx,372,tile,10,dark);
        BriefLine(tx+2,379,tile-4,.105f,cream,dossierClassNames[i],&bg_loadscreenfont2);
    }
    int used=0,expected=0;trap_GetHunkData(&used,&expected);
    const float progress=parazit_briefing::Progress(used,expected);
    BriefLine(r,397,content-40,.17f,ink,"LOADING MAP...",&bg_loadscreenfont2);
    if(expected>0) BriefLine(r+content-36,397,36,.17f,ink,va("%d%%",int(progress*100.f)),&bg_loadscreenfont2);
    CG_FillRect(r,402,content,13,track);
    if(expected>0&&progress>0) CG_FillRect(r+2,404,(content-4)*progress,9,gold);
    CG_DrawRect(r,402,content,13,1,border);
    CG_FillRect(r,422,content,20,paper);
    CG_DrawRect(r,422,content,20,.65f,border);
    BriefLine(r+4,435,content-8,.15f,ink,*cg.infoScreenText?cg.infoScreenText:"Preparing game resources",&bg_loadscreenfont2);
    BriefLine(r,451,content,.14f,ink,*hostname?hostname:"Connecting to server",&bg_loadscreenfont2);
    CG_FillRect(r,455,content,.65f,border);
    BriefLine(r,469,content,.28f,ink,PARAZIT_title,&bg_loadscreenfont1);
    trap_R_SetColor(nullptr);
}
}
