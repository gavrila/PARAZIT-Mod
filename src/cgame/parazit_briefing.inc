// Original PARAZIT dossier layout, with live data only. Incorporated once by cg_loadpanel.cpp.
#include <bgame/parazit_briefing_layout.h>
namespace {
qhandle_t dossierOlive, dossierPaper, dossierLogo, dossierClasses[5], dossierPreview, dossierCommand;
char dossierMap[MAX_QPATH];
const char *const dossierClassNames[] = {"SOLDIER", "MEDIC", "ENGINEER", "FIELD OPS", "COVERT OPS"};
const char *const dossierClassPaths[] = {"soldier", "medic", "engineer", "field_ops", "covert_ops"};

void BriefLine(float x,float y,float width,float scale,vec4_t color,const char *value,fontInfo_t *font) {
    if (!value || !*value || width <= 0.f) return;
    char buf[1024];
    Q_strncpyz(buf,value,sizeof(buf)); Q_CleanStr(buf);
    for(char *p=buf; *p; ++p) if(*p=='\n'||*p=='\r'||*p=='\t') *p=' ';
    if(CG_Text_Width_Ext(buf,scale,0,font)>width) {
        size_t n=strlen(buf);
        while(n && CG_Text_Width_Ext(buf,scale,0,font)>width-8.f) buf[--n]=0;
        if(n) Q_strcat(buf,sizeof(buf),"...");
    }
    CG_Text_Paint_Ext(x,y,scale,scale,color,buf,0,0,0,font);
}
void BriefParagraph(float x,float y,float width,float scale,int lines,vec4_t color,const char *text) {
    if (!text || !*text) return;
    char buffer[2048];
    Q_strncpyz(buffer,text,sizeof(buffer)); Q_CleanStr(buffer);
    for(char *p=buffer; *p; ++p) if(*p=='*'||*p=='\r') *p='\n';
    BG_FitTextToWidth_Ext(buffer,scale,width,sizeof(buffer),&bg_loadscreenfont2);
    char *start=buffer;
    for(int row=0; row<lines && *start; ++row) {
        char *end=strchr(start,'\n');
        if(end) *end=0;
        BriefLine(x,y+row*11.f,width,scale,color,start,&bg_loadscreenfont2);
        if(!end) break;
        start=end+1;
    }
}
void BriefRegister() {
    dossierOlive=DC->registerShaderNoMip("gfx/parazit/briefing/olive.jpg");
    dossierPaper=DC->registerShaderNoMip("gfx/parazit/briefing/paper.jpg");
    dossierLogo=DC->registerShaderNoMip("ui/przclean/logo");
    for(int i=0;i<5;++i)
        dossierClasses[i]=DC->registerShaderNoMip(va("gfx/parazit/tactical/%s",dossierClassPaths[i]));
    dossierMap[0]=0; dossierPreview=dossierCommand=0;
}
void BriefMap(const char *map) {
    if(!parazit_briefing::SafeMap(map)) return;
    if(!strcmp(dossierMap,map)) return;
    Q_strncpyz(dossierMap,map,sizeof(dossierMap));
    dossierPreview=DC->registerShaderNoMip(va("levelshots/%s.jpg",map));
    if(!dossierPreview) dossierPreview=DC->registerShaderNoMip(va("levelshots/%s",map));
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
    const auto box=parazit_briefing::Fit(Ccg_WideX(SCREEN_WIDTH));
    const float x=box.x, left=box.leftWidth, right=box.rightX, rw=box.rightWidth;
    const float r=right+15.f, content=rw-30.f;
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
    const char *mapTitle=arena&&arena->longname[0]?arena->longname:(valid?map:"Awaiting map");
    Q_strncpyz(campaign,slotValid?cgs.campaignData.campaignName:"",sizeof(campaign));
    if(campaignMode && !*campaign) Q_strncpyz(campaign,Info_ValueForKey(CG_ConfigString(CS_WOLFINFO),"g_currentCampaign"),sizeof(campaign));
    Q_strncpyz(hostname,Info_ValueForKey(server,"sv_hostname"),sizeof(hostname));
    Q_strncpyz(url,Info_ValueForKey(server,"URL"),sizeof(url));
    trap_R_SetColor(nullptr);
    CG_FillRect(0,0,Ccg_WideX(SCREEN_WIDTH),480,dark);
    if(dossierOlive) CG_DrawPic(x,0,left,480,dossierOlive);
    if(dossierPaper) CG_DrawPic(right,0,rw,480,dossierPaper);
    else CG_FillRect(right,0,rw,480,paper);
    CG_DrawRect(x+4,4,left-8,472,1,border);
    CG_DrawRect(right+4,4,rw-8,472,1,border);
    if(dossierLogo) CG_DrawPic(x+7,7,112,56,dossierLogo);
    BriefLine(x+113,25,left-126,.30f,cream,"PARAZIT-MOD",&bg_loadscreenfont1);
    BriefLine(x+113,42,left-126,.17f,muted,"ENEMY TERRITORY",&bg_loadscreenfont2);
    BriefLine(x+14,81,left-28,.38f,cream,"MISSION BRIEFING",&bg_loadscreenfont1);
    CG_FillRect(x+14,88,left-28,1,gold);
    int motdCount=0;
    for(int i=0;i<MAX_MOTDLINES;++i) if(*CG_ConfigString(CS_CUSTMOTD+i)) ++motdCount;
    const float px=x+15,py=96,pw=left-30,ph=338.f-10.f*motdCount;
    CG_FillRect(px-3,py-3,pw+6,ph+6,border);
    CG_FillRect(px,py,pw,ph,dark);
    if(valid&&dossierPreview) BriefCrop(px,py,pw,ph,dossierPreview);
    if(valid&&dossierCommand&&pw>=216.f) {
        const float side=88.f;
        CG_FillRect(px+8,py+ph-side-25,side+8,side+20,shade);
        CG_DrawPic(px+12,py+ph-side-21,side,side,dossierCommand);
        BriefLine(px+12,py+ph-8,side,.14f,cream,"COMMAND MAP",&bg_loadscreenfont2);
    }
    CG_FillRect(px,py+ph-1,pw,1,gold);
    BriefLine(x+15,py+ph+16,left-28,.20f,cream,mapTitle,&bg_loadscreenfont1);
    int line=0;
    for(int i=0;i<MAX_MOTDLINES;++i) {
        const char *motd=CG_ConfigString(CS_CUSTMOTD+i);
        if(*motd) BriefLine(x+15,py+ph+28+10.f*line++,left-28,.16f,muted,motd,&bg_loadscreenfont2);
    }
    const bool flags[]={atoi(Info_ValueForKey(server,"g_friendlyfire"))!=0,
        cgs.gametype!=GT_WOLF_LMS&&(atoi(Info_ValueForKey(server,"g_alliedmaxlives"))||atoi(Info_ValueForKey(server,"g_axismaxlives"))||atoi(Info_ValueForKey(server,"g_maxlives"))),
        atoi(Info_ValueForKey(server,"sv_punkbuster"))!=0,
        *Info_ValueForKey(server,"g_heavyWeaponRestriction")&&atoi(Info_ValueForKey(server,"g_heavyWeaponRestriction"))!=100,
        atoi(Info_ValueForKey(server,"g_antilag"))!=0,
        atoi(Info_ValueForKey(server,"g_balancedteams"))!=0};
    const qhandle_t ruleIcons[]={bg_filter_ff,bg_filter_lv,bg_filter_pb,bg_filter_hw,bg_filter_al,bg_filter_bt};
    int icons=0;
    for(int i=0;i<6;++i) if(flags[i]&&ruleIcons[i]) CG_DrawPic(x+left-20-18.f*icons++,47,14,14,ruleIcons[i]);

    BriefLine(r,31,content,.38f,red,"MAP BRIEFING",&bg_loadscreenfont1);
    CG_FillRect(r,39,content,1,border);
    BriefLine(r,54,content,.16f,ink,"MAP",&bg_loadscreenfont2);
    BriefLine(r,74,content,.30f,ink,mapTitle,&bg_loadscreenfont1);
    BriefLine(r,88,content,.17f,ink,valid?map:"",&bg_loadscreenfont2);
    BriefLine(r,103,content,.17f,ink,campaignMode?va("Campaign: %s",*campaign?campaign:"Unknown"):CG_LoadPanel_GameTypeName(cgs.gametype),&bg_loadscreenfont2);
    BriefLine(r,116,content,.16f,ink,slotValid?va("MAP %d / %d",slot+1,count):campaignMode?"Campaign rotation":"",&bg_loadscreenfont2);
    CG_FillRect(r,124,content,1,border);
    BriefLine(r,139,content,.22f,red,"MISSION INTEL",&bg_loadscreenfont1);
    const char *description=arena?(cgs.gametype==GT_WOLF_LMS?arena->lmsdescription:arena->description):nullptr;
    BriefParagraph(r,151,content,.175f,6,ink,description&&*description?description:"Map briefing will be available when mission data loads.");
    CG_FillRect(r,220,content,1,border);
    BriefLine(r,235,content,.22f,red,"OBJECTIVE LOCATIONS",&bg_loadscreenfont1);
    int shown=0; char prior[4][128]={};
    for(int i=0; i<MAX_OID_TRIGGERS&&shown<4; ++i) {
        char item[128]; Q_strncpyz(item,CG_ConfigString(CS_OID_TRIGGERS+i),sizeof(item));
        Q_CleanStr(item);
        if(!*item) continue;
        bool duplicate=false;for(int j=0;j<shown;++j)if(!Q_stricmp(item,prior[j]))duplicate=true;
        if(duplicate)continue;
        Q_strncpyz(prior[shown],item,sizeof(prior[shown]));
        BriefLine(r,248+shown*11,content,.17f,ink,va("- %s",item),&bg_loadscreenfont2); ++shown;
    }
    if(!shown) BriefLine(r,248,content,.17f,ink,"See mission objectives after deployment.",&bg_loadscreenfont2);
    CG_FillRect(r,294,content,1,border);
    BriefLine(r,309,content,.20f,red,"CLASS GUIDE",&bg_loadscreenfont1);
    const float tile=(content-12.f)/5.f;
    for(int i=0;i<5;++i) {
        const float tx=r+i*(tile+3.f);
        CG_FillRect(tx,315,tile,44,dark);
        if(dossierClasses[i]) CG_DrawPic(tx+(tile-24.f)*.5f,318,24,24,dossierClasses[i]);
        BriefLine(tx+2,353,tile-4,.11f,cream,dossierClassNames[i],&bg_loadscreenfont2);
    }
    BriefLine(r,372,content,.16f,ink,"Choose class in Limbo after loading.",&bg_loadscreenfont2);
    CG_FillRect(r,381,content,1,border);
    int used=0,expected=0;trap_GetHunkData(&used,&expected);
    const float progress=parazit_briefing::Progress(used,expected);
    BriefLine(r,394,content-40,.20f,ink,"LOADING MAP",&bg_loadscreenfont1);
    if(expected>0) BriefLine(r+content-36,394,36,.19f,ink,va("%d%%",int(progress*100.f)),&bg_loadscreenfont2);
    CG_FillRect(r,400,content,12,track);
    if(expected>0&&progress>0) CG_FillRect(r+2,402,(content-4)*progress,8,gold);
    CG_DrawRect(r,400,content,12,1,border);
    BriefLine(r,425,content,.16f,ink,*cg.infoScreenText?cg.infoScreenText:"Preparing game resources",&bg_loadscreenfont2);
    BriefLine(r,439,content,.16f,ink,"TIP: Medics revive; Engineers repair.",&bg_loadscreenfont2);
    CG_FillRect(r,445,content,1,border);
    BriefLine(r,457,content,.15f,ink,*hostname?hostname:"Connecting to server",&bg_loadscreenfont2);
    if(*url) BriefLine(r,469,content,.15f,ink,url,&bg_loadscreenfont2);
    trap_R_SetColor(nullptr);
}
}
