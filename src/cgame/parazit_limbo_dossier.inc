// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright PARAZIT-Mod contributors.
// PARAZIT-Mod: original dossier presentation. Gameplay, team/class permissions,
// spawn map transforms and setup messages are shared with the classic Limbo.
static vmCvar_t przLimboStyle;
static qhandle_t przLimboCanvas, przLimboLogo, przLimboPaper;
static vec4_t przInk = { .16f, .14f, .09f, 1.f };
static vec4_t przPaper = { .78f, .70f, .53f, 1.f };
static vec4_t przCream = { .95f, .87f, .67f, 1.f };
static vec4_t przOlive = { .17f, .20f, .12f, .98f };
static vec4_t przGold = { .64f, .52f, .29f, 1.f };
static vec4_t przSelected = { .32f, .39f, .19f, 1.f };

struct PrzLimboSaved { panel_button_t *button; rectDef_t rect; };
static PrzLimboSaved przLimboSaved[sizeof(limboPanelButtons)/sizeof(limboPanelButtons[0])];
static panel_button_t przPrimary, przSecondary;
static panel_button_t *przButtons[sizeof(limboPanelButtons)/sizeof(limboPanelButtons[0]) + 2];
static bool przLimboReady;
static bool przLimboActive;
static float przRightX, przRightW;
static void PrzText(float x, float y, float scale, const char *s, vec4_t color, float maxWidth = 0.f) {
    const float w = CG_Text_Width_Ext(s, scale, 0, &cgs.media.limboFont1);
    if (maxWidth > 0.f && w > maxWidth) scale *= maxWidth / w;
    CG_Text_Paint_Ext(x, y, scale, scale, color, s, 0, 0, 0, &cgs.media.limboFont1);
}
static void PrzBox(float x,float y,float w,float h,const float *fill) {
    CG_FillRect(x,y,w,h,fill);
    CG_DrawRect(x,y,w,h,1.f,przGold);
}
static void PrzPaperBox(float x,float y,float w,float h) {
    CG_FillRect(x,y,w,h,przPaper);
    if(przLimboPaper) CG_DrawPicST(x,y,w,h,.68f,.20f,.97f,.92f,przLimboPaper);
    CG_DrawRect(x,y,w,h,1.f,przGold);
}
static void PrzCenter(const rectDef_t &r, float y, float scale, const char *s, vec4_t color) {
    float w = CG_Text_Width_Ext(s,scale,0,&cgs.media.limboFont1);
    if (w > r.w-4.f) { scale *= (r.w-4.f)/w; w=r.w-4.f; }
    PrzText(r.x+(r.w-w)*.5f,y,scale,s,color);
}
static void PrzDossierCounter(panel_button_t *b) {
    if (b->data[0] == 4) { CG_LimboPanel_RenderCounter(b); return; }
    const int value = CG_LimboPanel_RenderCounter_ValueForButton(b);
    PrzCenter(b->rect,b->rect.y+b->rect.h-2,.22f,va("%d",value),przCream);
}
static void PrzDossierWeapon(panel_button_t *b) {
    const rectDef_t &r=b->rect;
    const int slot=b->data[0];
    const bool spectator=CG_LimboPanel_GetTeam()==TEAM_SPECTATOR;
    const int count=spectator?0:CG_LimboPanel_WeaponCount_ForSlot(slot);
    int index=slot?cgs.ccSelectedWeapon:cgs.ccSelectedWeapon2;
    if (count>0 && (index<0 || index>=count || (slot && CG_LimboPanel_WeaponIsDisabled(index)))) {
        index=0;
        CG_LimboPanel_SetSelectedWeaponNumForSlot(slot?0:1,index);
    }
    PrzPaperBox(r.x,r.y,r.w,r.h);
    if(BG_CursorInRect(&b->rect)) CG_DrawRect(r.x,r.y,r.w,r.h,2.f,przGold);
    PrzText(r.x+5,r.y+10,.17f,slot?"1  PRIMARY":"2  SECONDARY",przInk,r.w-10);
    if (!count) { PrzText(r.x+5,r.y+24,.19f,"NOT AVAILABLE",przInk,r.w-10); return; }
    weapon_t weap=CG_LimboPanel_GetSelectedWeaponForSlot(slot);
    const int variant=CG_LimboPanel_ArsenalForCard(index,slot);
    const auto *definition=BG_ArsenalDefinition(variant);
    const auto *wt=WM_FindWeaponTypeForWeapon(weap);
    const char *name=definition?CG_LimboPanel_ArsenalCardName(*definition):(wt?wt->desc:"");
    PrzText(r.x+5,r.y+22,.23f,name,przInk,r.w-52);
    qhandle_t shader=0;
    float w,h,s0,t0,s1,t1;
    CG_LimboPanel_GetWeaponCardIconData(weap,&shader,&w,&h,&s0,&t0,&s1,&t1);
    if (definition) {
        const auto *media=CG_ArsenalWeaponMedia(variant);
        if (media && (media->arsenalLimboCard || media->weaponIcon[0])) {
            shader=media->arsenalLimboCard?media->arsenalLimboCard:media->weaponIcon[0];
            s0=t0=0.f;s1=t1=w=h=1.f;
        }
    }
    if (shader) CG_DrawPicST(r.x+5,r.y+23,(r.w-43)*w,(r.h-25)*h,s0,t0,s1,t1,shader);
    PrzText(r.x+r.w-36,r.y+22,.18f,va("%d/%d",index+1,count),przInk,31);
    if (count>1) PrzText(r.x+r.w-35,r.y+r.h-5,.20f,"<  >",przInk);
    if (CG_LimboPanel_RealWeaponIsDisabled(weap)) PrzText(r.x+5,r.y+r.h-5,.18f,"UNAVAILABLE",przInk);
    if (cgs.ccSelectedWeaponNumber==slot) CG_DrawRect(r.x,r.y,r.w,r.h,2.f,przSelected);
}
static qboolean PrzDossierWeaponClick(panel_button_t *b,int key) {
    if ((key!=K_MOUSE1 && key!=K_MOUSE2) || CG_LimboPanel_GetTeam()==TEAM_SPECTATOR) return qfalse;
    const int slot=b->data[0], count=CG_LimboPanel_WeaponCount_ForSlot(slot);
    if (count<=0) return qtrue;
    cgs.ccSelectedWeaponNumber=slot;
    int start=CG_LimboPanel_GetSelectedWeaponNum();
    if (start<0 || start>=count) start=0;
    const int delta=(key==K_MOUSE2 || cgDC.cursorx<b->rect.x+b->rect.w*.5f)?-1:1;
    for (int step=1;step<=count;++step) {
        const int n=(start+count+delta*step)%count;
        if (slot && CG_LimboPanel_WeaponIsDisabled(n)) continue;
        CG_LimboPanel_SetSelectedWeaponNum(n);
        CG_LimboPanel_SendSetupMsg(qfalse);
        break;
    }
    CG_LimboPanel_RequestWeaponStats();
    SOUND_SELECT;
    return qtrue;
}
static void PrzDossierAction(panel_button_t *b) {
    PrzBox(b->rect.x,b->rect.y,b->rect.w,b->rect.h,
        BG_CursorInRect(&b->rect)?przSelected:przOlive);
    PrzCenter(b->rect,b->rect.y+b->rect.h-5,.25f,b==&okButton?"DEPLOY":"CANCEL",przCream);
}
static void PrzDossierTeam(panel_button_t *b) {
    const rectDef_t &r=b->rect;
    const int n=b->data[0];
    const char *names[]={"ALLIES","AXIS","SPECTATOR"};
    const qhandle_t icons[]={cgs.media.limboTeamButtonAllies,cgs.media.limboTeamButtonAxis,cgs.media.limboTeamButtonSpec};
    PrzBox(r.x,r.y,r.w,r.h,CG_LimboPanel_GetTeam()==teamOrder[n] || BG_CursorInRect(&b->rect)?przSelected:przOlive);
    CG_DrawPic(r.x+(r.w-25)*.5f,r.y+3,25,17,icons[n]);
    PrzCenter(r,r.y+r.h-3,.17f,names[n],przCream);
}
static void PrzDossierClass(panel_button_t *b) {
    const rectDef_t &r=b->rect;
    const int n=b->data[1];
    const char *names[]={"SOLDIER","MEDIC","ENGINEER","FIELD OPS","COVERT OPS"};
    const bool disabled=CG_IsClassDisabled(n);
    const bool selected=!disabled && n==CG_LimboPanel_GetClass();
    PrzBox(r.x,r.y,r.w,r.h,selected||(!disabled&&BG_CursorInRect(&b->rect))?przSelected:przOlive);
    vec4_t dim={1,1,1,.32f};
    if(disabled) trap_R_SetColor(dim);
    CG_DrawPic(r.x+(r.w-21)*.5f,r.y+2,21,21,cgs.media.limboClassButtons2[n]);
    trap_R_SetColor(NULL);
    PrzCenter(r,r.y+r.h-3,.16f,names[n],przCream);
}
static void PrzDossierObjective(panel_button_t *b) {
    const rectDef_t &r=b->rect;
    PrzPaperBox(r.x,r.y,r.w,r.h);
    const team_t team=CG_LimboPanel_GetTeam();
    const int max=CG_LimboPanel_GetMaxObjectives(), n=cgs.ccSelectedObjective;
    const bool page=team!=TEAM_SPECTATOR && cg_gameType.integer!=GT_WOLF_LMS && n>=0 && n<max && n<MAX_OBJECTIVES;
    const char *s=page?(team==TEAM_AXIS?cg.objDescription_Axis[n]:cg.objDescription_Allied[n]):
        (team==TEAM_AXIS?cg.objMapDescription_Axis:team==TEAM_ALLIES?cg.objMapDescription_Allied:cg.objMapDescription_Neutral);
    char buffer[1024];
    Q_strncpyz(buffer,s&&*s?s:"No mission briefing available.",sizeof(buffer));
    // Remove ET inline colour sequences without dropping paragraph breaks.
    char *dst=buffer;
    for(const char *src=buffer;*src;++src) {
        if(Q_IsColorString(src)) { ++src; continue; }
        if(*src=='*') *dst++='\n';
        else if(*src=='\n' || (unsigned char)*src>=32) *dst++=*src;
    }
    *dst=0;
    CG_FitTextToWidth_Ext(buffer,.20f,r.w-12,sizeof(buffer),&cgs.media.limboFont2);
    float y=r.y+12;
    char *line=buffer;
    while(line && y<r.y+r.h-10) {
        char *next=strchr(line,'\n');
        if(next) *next++=0;
        CG_Text_Paint_Ext(r.x+5,y,.20f,.20f,przInk,line,0,0,0,&cgs.media.limboFont2);
        y+=8; line=next;
    }
    if(line && *line) PrzText(r.x+5,r.y+r.h-4,.15f,"...",przInk);
    if(page) {
        int status=atoi(Info_ValueForKey(CG_ConfigString(CS_MULTI_OBJECTIVE),va("%c%i",team==TEAM_AXIS?'x':'a',n+1)));
        PrzText(r.x+r.w-92,r.y+r.h-4,.16f,status==1?"COMPLETED":status==2?"FAILED":"IN PROGRESS",przInk,88);
    }
    PrzText(r.x+r.w-36,r.y+8,.15f,va("%d/%d",page?n+2:1,max+1),przInk,30);
}
static void PrzDossierRect(panel_button_t *b,float x,float y,float w,float h) { b->rect={x,y,w,h}; }
static void PrzDossierInit() {
    przLimboReady=true;
    trap_Cvar_Register(&przLimboStyle,"cg_parazitLimboStyle","1",CVAR_ARCHIVE);
    przLimboCanvas=trap_R_RegisterShaderNoMip("gfx/parazit/limbo/canvas.jpg");
    przLimboLogo=trap_R_RegisterShaderNoMip("ui/przclean/logo");
    przLimboPaper=trap_R_RegisterShaderNoMip("gfx/parazit/briefing/dossier.jpg");
    for(int i=0;limboPanelButtons[i];++i) przLimboSaved[i]={limboPanelButtons[i],limboPanelButtons[i]->rect};
    przPrimary=weaponPanel; przSecondary=weaponPanel;
    przPrimary.data[0]=1; przSecondary.data[0]=0;
    przPrimary.onDraw=przSecondary.onDraw=PrzDossierWeapon;
    przPrimary.onKeyDown=przSecondary.onKeyDown=PrzDossierWeaponClick;
    przPrimary.onKeyUp=przSecondary.onKeyUp=NULL;
}
static panel_button_t **PrzDossierLayout() {
    if(!przLimboReady) return limboPanelButtons;
    trap_Cvar_Update(&przLimboStyle);
    const bool active=przLimboStyle.integer!=0 && przLimboCanvas!=0 && Ccg_WideX(640)>=640.f;
    if(active!=przLimboActive) {
        BG_PanelButtons_SetFocusButton(NULL);
        przLimboActive=active;
    }
    for(int i=0;limboPanelButtons[i];++i) przLimboSaved[i].button->rect=przLimboSaved[i].rect;
    if(!active) return limboPanelButtons;
    const float o=cgs.wideXoffset;
    const float cameraRight=LIMBO_3D_X+o+LIMBO_3D_W*(Ccg_Is43Screen()?1.f:cgs.r43da);
    przRightX=max(426+o*.68f,cameraRight+12.f);
    przRightW=640+2*o-przRightX-12;
    const float x=przRightX+8,w=przRightW-16;
    PrzDossierRect(&playerLimboHead,x,42,62,70);
    PrzDossierRect(&playerSkillIcon0,x+68,45,14,14);
    PrzDossierRect(&playerSkillIcon1,x+68,63,14,14);
    PrzDossierRect(&playerSkillIcon2,x+68,81,14,14);
    PrzDossierRect(&playerSkillCounter0,x+85,45,w-87,14);
    PrzDossierRect(&playerSkillCounter1,x+85,63,w-87,14);
    PrzDossierRect(&playerSkillCounter2,x+85,81,w-87,14);
    PrzDossierRect(&nameEdit,x+3,133,w-6,17);
    panel_button_t *teams[]={&teamButton0,&teamButton1,&teamButton2};
    panel_button_t *teamsN[]={&teamCounter0,&teamCounter1,&teamCounter2};
    panel_button_t *classes[]={&classButton0,&classButton1,&classButton2,&classButton3,&classButton4};
    panel_button_t *classesN[]={&classCounter0,&classCounter1,&classCounter2,&classCounter3,&classCounter4};
    panel_button_t *medals[]={&medalPic0,&medalPic1,&medalPic2,&medalPic3,&medalPic4,&medalPic5,&medalPic6};
    for(int i=0;i<7;++i) PrzDossierRect(medals[i],x+i*w/7,113,w/7-2,16);
    for(int i=0;i<3;++i) {
        PrzDossierRect(teams[i],x+i*w/3,164,w/3-3,32);
        PrzDossierRect(teamsN[i],x+i*w/3,197,w/3-3,12);
    }
    for(int i=0;i<5;++i) {
        PrzDossierRect(classes[i],x+i*w/5,222,w/5-2,38);
        PrzDossierRect(classesN[i],x+i*w/5,261,w/5-2,12);
    }
    PrzDossierRect(&przPrimary,x,292,w,50);
    PrzDossierRect(&przSecondary,x,347,w,50);
    PrzDossierRect(&okButton,x,425,w*.5f-3,22);
    PrzDossierRect(&cancelButton,x+w*.5f+2,425,w*.5f-2,22);
    // Map and marker hit-testing share this rectangle (see cg_commandmap.cpp).
    PrzDossierRect(&commandmapPanel,15,37,przRightX-28,288);
    panel_button_t *filters[]={&filterButton0,&filterButton1,&filterButton2,&filterButton3,&filterButton4,&filterButton5,&filterButton6,&filterButton7};
    const float filterStep=(przRightX-108)/8.f;
    for(int i=0;i<8;++i) PrzDossierRect(filters[i],52+i*filterStep,332,24,24);
    PrzDossierRect(&plusButton,przRightX-51,336,18,16);
    PrzDossierRect(&minusButton,przRightX-30,336,18,16);
    const float cameraX=LIMBO_3D_X+o;
    PrzDossierRect(&objectivePanelText,14,380,cameraX-47,92);
    PrzDossierRect(&briefingButton,cameraX-28,385,22,22);
    PrzDossierRect(&objectivePanelButtonUp,cameraX-28,414,22,22);
    PrzDossierRect(&objectivePanelButtonDown,cameraX-28,442,22,22);
    int n=0;
    panel_button_t *list[]={&commandmapPanel,&filterButton0,&filterButton1,&filterButton2,&filterButton3,&filterButton4,&filterButton5,&filterButton6,&filterButton7,&plusButton,&minusButton,&objectivePanelText,&objectivePanelButtonUp,&objectivePanelButtonDown,&briefingButton,&playerLimboHead,&playerSkillIcon0,&playerSkillIcon1,&playerSkillIcon2,&playerSkillCounter0,&playerSkillCounter1,&playerSkillCounter2,&nameEdit};
    for(auto *b:list) przButtons[n++]=b;
    for(auto *b:medals) przButtons[n++]=b;
    for(auto *b:teams) przButtons[n++]=b;
    for(auto *b:teamsN) przButtons[n++]=b;
    for(auto *b:classes) przButtons[n++]=b;
    for(auto *b:classesN) przButtons[n++]=b;
    przButtons[n++]=&przPrimary; przButtons[n++]=&przSecondary;
    przButtons[n++]=&okButton; przButtons[n++]=&cancelButton; przButtons[n]=NULL;
    return przButtons;
}
static void PrzDossierDraw(panel_button_t **buttons) {
    const float o=cgs.wideXoffset, x=przRightX+8,w=przRightW-16;
    trap_R_SetColor(NULL);
    // The objective world camera has already been rendered. Leave its viewport
    // open, rather than painting an opaque full-screen texture over the scene.
    const float screen=640+2*o;
    const float cx=LIMBO_3D_X+o, cy=LIMBO_3D_Y;
    const float cw=LIMBO_3D_W*(Ccg_Is43Screen()?1.f:cgs.r43da), ch=LIMBO_3D_H;
    const float cr=cx+cw, cb=cy+ch;
    CG_DrawPicST(0,0,screen,cy,0,0,1,cy/480,przLimboCanvas);
    CG_DrawPicST(0,cy,cx,ch,0,cy/480,cx/screen,cb/480,przLimboCanvas);
    CG_DrawPicST(cr,cy,screen-cr,ch,cr/screen,cy/480,1,cb/480,przLimboCanvas);
    if(cb<480) CG_DrawPicST(0,cb,screen,480-cb,0,cb/480,1,1,przLimboCanvas);
    if(cg.limboEndCinematicTime>cg.time)
        CG_DrawPic(cx,cy,cw,ch,cgs.media.limboRadioBroadcast);
    CG_DrawRect(cx-1,cy-1,cw+2,ch+2,1.5f,przGold);
    PrzPaperBox(przRightX,22,przRightW,432);
    PrzBox(x,39,w,113,przOlive);
    PrzBox(x,195,w,15,przOlive);
    PrzBox(x,260,w,15,przOlive);
    PrzBox(commandmapPanel.rect.x-3,commandmapPanel.rect.y-3,commandmapPanel.rect.w+6,commandmapPanel.rect.h+6,przPaper);
    if(przLimboLogo) CG_DrawPic(12,2,24,24,przLimboLogo);
    PrzText(41,16,.26f,"PARAZIT-MOD / DEPLOYMENT",przCream,przRightX-45);
    PrzText(15,32,.23f,cgs.arenaInfoLoaded?cgs.arenaData.longname:cgs.rawmapname,przCream,przRightX-30);
    PrzText(przRightX+8,15,.20f,va("MISSION %02d:%02d  |  REINFORCEMENTS %d",
        CG_LimboPanel_RenderCounter_ValueForButton(&mapTimeCounter2),CG_LimboPanel_RenderCounter_ValueForButton(&mapTimeCounter),
        CG_LimboPanel_RenderCounter_ValueForButton(&respawnCounter)),przCream,przRightW-16);
    PrzText(x,35,.27f,"PERSONNEL FILE",przInk,w);
    PrzText(x+68,110,.20f,va("XP %d",cg.xp),przCream,w-68);
    PrzText(x,160,.17f,"SELECT TEAM",przInk);
    PrzText(x,218,.17f,"SELECT CLASS",przInk);
    PrzText(x,286,.17f,"LOADOUT",przInk);
    PrzText(x,412,.17f,va("SHOTS %d   HITS %d   ACC %d%%",cgs.ccWeaponShots,cgs.ccWeaponHits,
        CG_LimboPanel_RenderCounter_ValueForButton(&weaponStatsAccCounter)),przInk,w);
    PrzText(14,374,.24f,"MISSION OBJECTIVES",przCream);
    PrzText(14,346,.15f,"FILTERS",przCream);
    PrzText(x,464,.18f,"PARAZIT-MOD",przCream,w);
    for(;*buttons;++buttons) {
        panel_button_t *b=*buttons;
        if(b==&commandmapPanel) {
            CG_DrawMap(b->rect.x,b->rect.y,b->rect.w,b->rect.h,cgs.ccFilter,NULL,qtrue,1.f,qfalse);
            CG_CommandMap_DrawHighlightText();
        }
        else if(b==&objectivePanelText) PrzDossierObjective(b);
        else if(b==&okButton || b==&cancelButton) PrzDossierAction(b);
        else if(b->onDraw==CG_LimboPanel_RenderTeamButton) PrzDossierTeam(b);
        else if(b->onDraw==CG_LimboPanel_RenderClassButton) PrzDossierClass(b);
        else if(b==&plusButton || b==&minusButton) {
            PrzBox(b->rect.x,b->rect.y,b->rect.w,b->rect.h,przOlive);
            PrzCenter(b->rect,b->rect.y+b->rect.h-3,.23f,b==&plusButton?"+":"-",przCream);
        }
        else if(b->onDraw==CG_LimboPanel_RenderCounter) PrzDossierCounter(b);
        else if(b->onDraw) b->onDraw(b);
    }
    trap_R_SetColor(NULL);
}
