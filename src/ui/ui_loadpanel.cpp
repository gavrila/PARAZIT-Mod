#include <bgame/impl.h>
#include <bgame/parazit_briefing_intel.h>

qboolean	bg_loadscreeninited = qfalse;
fontInfo_t	bg_loadscreenfont1;
fontInfo_t	bg_loadscreenfont2;

void UI_LoadPanel_RenderHeaderText( panel_button_t* button );
void UI_LoadPanel_RenderLoadingText( panel_button_t* button );
void UI_LoadPanel_RenderPercentageMeter( panel_button_t* button );

// panel_button_text_t FONTNAME = { SCALEX, SCALEY, COLOUR, STYLE, FONT };

panel_button_text_t missiondescriptionTxt = {
	0.2f, 0.2f,
	{ 0.0f, 0.0f, 0.0f, 1.f },
	0, 0,
	&bg_loadscreenfont2,
};

panel_button_text_t missiondescriptionHeaderTxt = {
	0.2f, 0.2f,
	{ 0.0f, 0.0f, 0.0f, 0.8f },
	 0,ITEM_ALIGN_CENTER,
	&bg_loadscreenfont2,
};

panel_button_text_t campaignpheaderTxt = {
	0.2f, 0.2f,
	{ 1.0f, 1.0f, 1.0f, 0.6f },
	0, 0,
	&bg_loadscreenfont2,
};

panel_button_text_t campaignpTxt = {
	0.30f, 0.30f,
	{ 0.45f, 0.12f, 0.09f, 1.f },
	0, 0,
	&bg_loadscreenfont2,
};

panel_button_t loadScreenMap = {
	"gfx/parazit/briefing/dossier.jpg",
	NULL,
	{ 0, 0, 400, 480 },	// shouldn't this be square??
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	NULL,	/* font		*/
	NULL,	/* keyDown	*/
	NULL,	/* keyUp	*/	
	BG_PanelButtonsRender_Img,
	NULL,
};

panel_button_t loadScreenBack = {
	"gfx/parazit/briefing/dossier.jpg",
	NULL,
	{ 400, 0, 240, 480 },
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	NULL,	/* font		*/
	NULL,	/* keyDown	*/
	NULL,	/* keyUp	*/	
	BG_PanelButtonsRender_Img,
	NULL,
};

/*panel_button_t loadingPanelHeaderText = {
	NULL,
	"***TOP SECRET***",
	{ 440, 72, 200, 32 },
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	&missiondescriptionHeaderTxt,
	NULL,
	NULL,
	BG_PanelButtonsRender_Text,
	NULL,
};*/

panel_button_t loadingPanelText = {
	NULL,
	NULL,
	{ 415, 72, 210, 244 },
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	&missiondescriptionTxt,	/* font		*/
	NULL,					/* keyDown	*/
	NULL,					/* keyUp	*/
	UI_LoadPanel_RenderLoadingText,
	NULL,
};

/*panel_button_t campaignheaderPanelText = {
	NULL,
	"Connecting to:",
	{ 456, 24, 152, 232 },
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	&campaignpheaderTxt,
	NULL,
	NULL,
	BG_PanelButtonsRender_Text,
	NULL,
};
*/
panel_button_t campaignPanelText = {
	NULL,
	NULL, //"CONNECTING...",
	{ 415, 33, 210, 232 },
	{ 0, 0, 0, 0, 0, 0, 0, 0 },
	&campaignpTxt,			/* font		*/
	NULL,					/* keyDown	*/
	NULL,					/* keyUp	*/
	UI_LoadPanel_RenderHeaderText,
	NULL,
};

panel_button_t* loadpanelButtons[] = {
	&loadScreenMap, &loadScreenBack,


	&loadingPanelText, /*&loadingPanelHeaderText,*/

	/*&campaignheaderPanelText,*/ &campaignPanelText,

	NULL,
};

/*
================
CG_DrawConnectScreen
================
*/
static qboolean connect_ownerdraw;
extern int Text_Width_Ext(const char *,float,int,fontInfo_t *);
static qhandle_t uiBriefLogo,uiBriefPreview,uiBriefFrame;
static char uiBriefMap[MAX_QPATH];
static bool uiBriefModern, uiBriefGeneric;
static void UI_BriefLine(float x,float y,float width,float scale,vec4_t color,const char *value,fontInfo_t *font) {
    char text[1024]; Q_strncpyz(text,value?value:"",sizeof(text)); parazit_briefing::CleanText(text);
    size_t n=strlen(text);
    while(n && Text_Width_Ext(text,scale,0,font)>width) text[--n]=0;
    Text_Paint_Ext(x,y,scale,scale,color,text,0,0,0,font);
}
static int UI_BriefParagraph(float x,float y,float width,float scale,int lines,vec4_t color,const char *value) {
    char text[1024]; Q_strncpyz(text,value?value:"",sizeof(text)); parazit_briefing::CleanText(text);
    BG_FitTextToWidth_Ext(text,scale,width,sizeof(text),&bg_loadscreenfont2);
    int row=0;
    for(char *line=text; *line && row<lines; ++row) {
        char *end=strchr(line,'\n');
        if(end) *end=0;
        UI_BriefLine(x,y+row*10.f,width,scale,color,line,&bg_loadscreenfont2);
        if(!end) return row+1;
        line=end+1;
    }
    return row;
}
static void UI_BriefingDraw() {
    const float screen=Cui_WideX(SCREEN_WIDTH);
    if(screen<480.f) return;
    const auto box=parazit_briefing::Fit(screen);
    const float x=box.x, left=box.leftWidth,r=parazit_briefing::PaperX(box),content=parazit_briefing::PaperW(box);
    vec4_t cream={.88f,.83f,.68f,1}, gold={.71f,.55f,.29f,1}, dark={.12f,.13f,.09f,1},
        ink={.17f,.13f,.08f,1},paper={.77f,.68f,.49f,1},border={.34f,.29f,.19f,1};
    uiClientState_t state={}; trap_GetClientState(&state);
    char server[MAX_STRING_CHARS]={}, map[MAX_QPATH]={}, download[MAX_QPATH]={};
    if(state.connState>=CA_CONNECTED) trap_GetConfigString(CS_SERVERINFO,server,sizeof(server));
    Q_strncpyz(map,Info_ValueForKey(server,"mapname"),sizeof(map));
    const bool valid=parazit_briefing::SafeMap(map);
    if(valid&&strcmp(uiBriefMap,map)) {
        Q_strncpyz(uiBriefMap,map,sizeof(uiBriefMap));
        uiBriefPreview=parazit_briefing::RegisterPreview(map,[](const char *path){return trap_R_RegisterShaderNoMip(path);},&uiBriefModern);
        uiBriefGeneric=!uiBriefPreview;
        if(uiBriefGeneric) uiBriefPreview=parazit_briefing::RegisterUnknownPreview([](const char *path){return trap_R_RegisterShaderNoMip(path);});
    }
    if(!valid) { uiBriefMap[0]=0; uiBriefPreview=0; uiBriefModern=uiBriefGeneric=false; }
    trap_R_SetColor(nullptr);
    UI_FillRect(0,0,screen,480,dark);
    if(uiBriefFrame) UI_DrawHandlePic(x,0,box.width,480,uiBriefFrame);
    else {
        UI_FillRect(box.rightX,0,box.rightWidth,480,paper);
        UI_BriefLine(r,40,content,.30f,ink,"MAP BRIEFING",&bg_loadscreenfont1);
    }
    if(uiBriefLogo) UI_DrawHandlePic(x+9,7,90,45,uiBriefLogo);
    UI_BriefLine(x+101,28,left-116,.34f,cream,"PARAZIT-MOD",&bg_loadscreenfont1);
    UI_BriefLine(x+101,44,left-116,.19f,cream,"ENEMY TERRITORY",&bg_loadscreenfont2);
    UI_BriefLine(x+19,91,left-36,.42f,cream,"MISSION BRIEFING",&bg_loadscreenfont1);
    const float px=parazit_briefing::PhotoX(box),pw=parazit_briefing::PhotoW(box);
    UI_FillRect(px,parazit_briefing::PhotoY,pw,parazit_briefing::PhotoH,dark);
    if(valid&&uiBriefPreview) {
        float dx=px,dy=parazit_briefing::PhotoY,dw=pw,dh=parazit_briefing::PhotoH;
        float s=0,t=0;
        if(dw>dh)t=(1.f-dh/dw)*.5f;else s=(1.f-dw/dh)*.5f;
        UI_AdjustFrom640(&dx,&dy,&dw,&dh);
        trap_R_DrawStretchPic(dx,dy,dw,dh,s,t,1-s,1-t,uiBriefPreview);
    } else if(uiBriefLogo) UI_DrawHandlePic(px+pw*.2f,190,pw*.6f,pw*.3f,uiBriefLogo);
    if(valid&&!uiBriefModern) UI_BriefLine(px+3,452,pw-6,.15f,ink,uiBriefGeneric?"NO MAP PREVIEW":"ORIGINAL MAP PREVIEW",&bg_loadscreenfont2);
    UI_BriefLine(r,75,content,.20f,ink,"CONNECTING",&bg_loadscreenfont1);
    UI_BriefLine(r,94,content,.26f,ink,valid?map:"Awaiting map",&bg_loadscreenfont1);
    UI_BriefLine(r,110,content,.165f,ink,state.servername,&bg_loadscreenfont2);
    // Only current connection state and transfer details, no MOTD or menu overlays.
    trap_Cvar_VariableStringBuffer("cl_downloadName",download,sizeof(download));
    const int size=static_cast<int>(trap_Cvar_VariableValue("cl_downloadSize"));
    const int done=static_cast<int>(trap_Cvar_VariableValue("cl_downloadCount"));
    const bool downloading=*download!=0;
    const char *status=downloading?"Downloading required files":
        state.connState==CA_CONNECTING?"Awaiting connection":
        state.connState==CA_CHALLENGING?"Awaiting challenge":"Awaiting game resources";
    UI_BriefLine(r,146,content,.17f,ink,status,&bg_loadscreenfont2);
    if(downloading) UI_BriefLine(r,160,content,.16f,ink,download,&bg_loadscreenfont2);
    if(*state.messageString && state.connState<CA_CONNECTED)
        UI_BriefLine(r,175,content,.15f,ink,state.messageString,&bg_loadscreenfont2);
    if(valid && atoi(Info_ValueForKey(server,"g_gametype"))!=GT_WOLF_LMS) {
        const auto *intel=parazit_briefing::FindIntel(map);
        if(intel) {
            UI_BriefParagraph(r,195,content,.16f,4,ink,intel->description);
            UI_BriefLine(r,243,content,.20f,ink,"MISSION OBJECTIVES",&bg_loadscreenfont1);
            char entries[512]; Q_strncpyz(entries,intel->objectives,sizeof(entries));
            int row=0;
            for(char *entry=entries; *entry && row<4;) {
                char *end=strchr(entry,';'); if(end) *end=0;
                row+=UI_BriefParagraph(r,258+row*10.f,content,.15f,4-row,ink,entry);
                if(!end) break;
                entry=end+1;
            }
            if(!row) UI_BriefParagraph(r,258,content,.16f,3,ink,"Full objectives available when mission data loads.");
        }
    }
    UI_BriefLine(r,397,content-40,.17f,ink,downloading?"DOWNLOADING...":"LOADING MAP...",&bg_loadscreenfont2);
    UI_FillRect(r,402,content,13,dark);
    if(downloading&&size>0) {
        const float frac=parazit_briefing::Progress(done,size);
        UI_FillRect(r+2,404,(content-4)*frac,9,gold);
        UI_BriefLine(r+content-36,397,36,.17f,ink,va("%d%%",int(frac*100)),&bg_loadscreenfont2);
    }
    UI_FillRect(r,455,content,.65f,border);
    UI_BriefLine(r,469,content,.28f,ink,PARAZIT_title,&bg_loadscreenfont1);
    trap_R_SetColor(nullptr);
}

void UI_DrawLoadPanel( qboolean forcerefresh, qboolean ownerdraw, qboolean uihack ) {
	static qboolean inside = qfalse;

	if( inside ) {
		if( !uihack && trap_Cvar_VariableValue( "ui_connecting" ) ) {
			trap_Cvar_Set( "ui_connecting", "0" );
		}
		return;
	}

	connect_ownerdraw = ownerdraw;

	inside = qtrue;

	if( !bg_loadscreeninited ) {
		trap_R_RegisterFont( "ariblk", 27, &bg_loadscreenfont1 );
		trap_R_RegisterFont( "courbd", 30, &bg_loadscreenfont2 );

        uiBriefFrame=trap_R_RegisterShaderNoMip("gfx/parazit/briefing/dossier.jpg");
        uiBriefLogo=trap_R_RegisterShaderNoMip("ui/przclean/logo");

		bg_loadscreeninited = qtrue;
	}

    UI_BriefingDraw();

	if( forcerefresh ) {
		//trap_UpdateScreen();
	}

	if( !uihack && trap_Cvar_VariableValue( "ui_connecting" ) ) {
		trap_Cvar_Set( "ui_connecting", "0" );
	}

	inside = qfalse;
}

#define STARTANGLE 40
void UI_LoadPanel_RenderPercentageMeter( panel_button_t* button ) {
	float hunkfrac;
	float w, h;
	vec2_t org;
	polyVert_t verts[4];

	org[0] =	button->rect.x;
	org[1] =	button->rect.y;
	w =			button->rect.w;
	h =			button->rect.h;

	hunkfrac = 0.f;
	AdjustFrom640( &org[0], &org[1], &w, &h );
	SetupRotatedThing( verts, org, w, h, DEG2RAD((180-STARTANGLE) - ((180-(2*STARTANGLE)) * hunkfrac)) );

	trap_R_Add2dPolys( verts, 4, button->hShaderNormal );
}
/*
void UI_LoadPanel_RenderCampaignNameText( panel_button_t* button ) {
	uiClientState_t	cstate;
	char *s;

	trap_GetClientState( &cstate );

	s = Q_strupr( cstate.servername );

	Text_Paint_Ext( button->rect.x, button->rect.y, button->font->scalex, button->font->scaley, button->font->colour, s, 0, 14, 0, button->font->font );
}*/

void MiniAngleToAxis( vec_t angle, vec2_t axes[2] ) {
	axes[0][0] = (vec_t)sin( -angle );
	axes[0][1] = -(vec_t)cos( -angle );

	axes[1][0] = -axes[0][1];
	axes[1][1] = axes[0][0];
}

void SetupRotatedThing( polyVert_t* verts, vec2_t org, float w, float h, vec_t angle ) {
	vec2_t axes[2];

	MiniAngleToAxis( angle, axes );

	verts[0].xyz[0] = org[0] - (w * 0.5f) * axes[0][0];
	verts[0].xyz[1] = org[1] - (w * 0.5f) * axes[0][1];
	verts[0].xyz[2] = 0;
	verts[0].st[0] = 0;
	verts[0].st[1] = 1;
	verts[0].modulate[0] = 255;
	verts[0].modulate[1] = 255;
	verts[0].modulate[2] = 255;
	verts[0].modulate[3] = 255;

	verts[1].xyz[0] = verts[0].xyz[0] + w * axes[0][0];
	verts[1].xyz[1] = verts[0].xyz[1] + w * axes[0][1];
	verts[1].xyz[2] = 0;
	verts[1].st[0] = 1;
	verts[1].st[1] = 1;
	verts[1].modulate[0] = 255;
	verts[1].modulate[1] = 255;
	verts[1].modulate[2] = 255;
	verts[1].modulate[3] = 255;

	verts[2].xyz[0] = verts[1].xyz[0] + h * axes[1][0];
	verts[2].xyz[1] = verts[1].xyz[1] + h * axes[1][1];
	verts[2].xyz[2] = 0;
	verts[2].st[0] = 1;
	verts[2].st[1] = 0;
	verts[2].modulate[0] = 255;
	verts[2].modulate[1] = 255;
	verts[2].modulate[2] = 255;
	verts[2].modulate[3] = 255;

	verts[3].xyz[0] = verts[2].xyz[0] - w * axes[0][0];
	verts[3].xyz[1] = verts[2].xyz[1] - w * axes[0][1];
	verts[3].xyz[2] = 0;
	verts[3].st[0] = 0;
	verts[3].st[1] = 0;
	verts[3].modulate[0] = 255;
	verts[3].modulate[1] = 255;
	verts[3].modulate[2] = 255;
	verts[3].modulate[3] = 255;
}

void UI_LoadPanel_RenderHeaderText( panel_button_t* button ) {
	uiClientState_t	cstate;
	char			downloadName[MAX_INFO_VALUE];

	trap_GetClientState( &cstate );

	trap_Cvar_VariableStringBuffer( "cl_downloadName", downloadName, sizeof(downloadName) );

	if( ( cstate.connState == CA_DISCONNECTED || cstate.connState == CA_CONNECTED ) && *downloadName ) {
		button->text = "DOWNLOADING...";
	} else {
		button->text = "CONNECTING...";
	}

	BG_PanelButtonsRender_Text( button );
}

#define ESTIMATES 80
const char *UI_DownloadInfo( const char *downloadName )
{
	static char dlText[]	= "Downloading:";
	static char etaText[]	= "Estimated time left:";
	static char xferText[]	= "Transfer rate:";
	static int	tleEstimates[ESTIMATES] = { 60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,
											60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,
											60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,
											60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60,60 };
	static int	tleIndex = 0;

	char dlSizeBuf[64], totalSizeBuf[64], xferRateBuf[64], dlTimeBuf[64];
	int downloadSize, downloadCount, downloadTime;
	int xferRate;
	const char *s, *ds;

	downloadSize  = int( trap_Cvar_VariableValue( "cl_downloadSize" ) );
	downloadCount = int( trap_Cvar_VariableValue( "cl_downloadCount" ) );
	downloadTime  = int( trap_Cvar_VariableValue( "cl_downloadTime" ) );

	if( downloadSize > 0 ) {
		ds = va( "%s (%d%%)", downloadName, (int)( (float)downloadCount * 100.0f / (float)downloadSize ) );
	} else {
		ds = downloadName;
	}

	UI_ReadableSize( dlSizeBuf,		sizeof dlSizeBuf,		downloadCount );
	UI_ReadableSize( totalSizeBuf,	sizeof totalSizeBuf,	downloadSize );

	if( downloadCount < 4096 || !downloadTime ) {
		s = va( "%s\n %s\n%s\n\n%s\n estimating...\n\n%s\n\n%s copied", dlText, ds, totalSizeBuf,
												etaText,
												xferText,
												dlSizeBuf );
		return s;
	} else {
		if( ( uiInfo.uiDC.realTime - downloadTime ) / 1000 ) {
			xferRate = downloadCount / ( ( uiInfo.uiDC.realTime - downloadTime ) / 1000 );
		} else {
			xferRate = 0;
		}
		UI_ReadableSize( xferRateBuf, sizeof xferRateBuf, xferRate );

		// Extrapolate estimated completion time
		if( downloadSize && xferRate ) {
			int n = downloadSize / xferRate; // estimated time for entire d/l in secs
			int timeleft = 0, i;

			// We do it in K (/1024) because we'd overflow around 4MB
			tleEstimates[ tleIndex ] = (n - (((downloadCount/1024) * n) / (downloadSize/1024)));
			tleIndex++;
			if( tleIndex >= ESTIMATES )
				tleIndex = 0;

			for( i = 0; i<ESTIMATES; i++ )
				timeleft += tleEstimates[ i ];

			timeleft /= ESTIMATES;

			UI_PrintTime( dlTimeBuf, sizeof dlTimeBuf, timeleft );
		} else {
			dlTimeBuf[0] = '\0';
		}

		if( xferRate ) {
			s = va( "%s\n %s\n%s\n\n%s\n %s\n\n%s\n %s/sec\n\n%s copied", dlText, ds, totalSizeBuf,
													etaText, dlTimeBuf,
													xferText, xferRateBuf,
													dlSizeBuf );
		} else {
			if( downloadSize ) {
				s = va( "%s\n %s\n%s\n\n%s\n estimating...\n\n%s\n\n%s copied", dlText, ds, totalSizeBuf,
																	   etaText,
																	   xferText,
																	   dlSizeBuf );
			} else {
				s = va( "%s\n %s\n\n%s\n estimating...\n\n%s\n\n%s copied", dlText, ds,
																 etaText,
																 xferText,
																 dlSizeBuf );
			}
		}

		return s;
	}

    return "";
}

void UI_LoadPanel_RenderLoadingText( panel_button_t* button )
{
	uiClientState_t	cstate;
	char			downloadName[MAX_INFO_VALUE];
	char			buff[2560];
	static connstate_t	lastConnState;
	char			*p, *s = "";
	float			y;

	trap_GetClientState( &cstate );

	Com_sprintf( buff, sizeof(buff), "Connecting to:\n %s^*\n\n%s", cstate.servername, Info_ValueForKey( cstate.updateInfoString, "motd" ) );

	//Com_sprintf( buff, sizeof(buff), "%s^*", cstate.servername, Info_ValueForKey( cstate.updateInfoString, "motd" ) );

	trap_Cvar_VariableStringBuffer( "cl_downloadName", downloadName, sizeof(downloadName) );

	if ( lastConnState > cstate.connState ) {
		// connection state reset
	}
	lastConnState = cstate.connState;

	if( !connect_ownerdraw ) {
		if( !trap_Cvar_VariableValue( "ui_connecting" ) ) {
			switch( cstate.connState ) {
			case CA_CONNECTING:
				s = va( trap_TranslateString( "Awaiting connection...%i" ), cstate.connectPacketCount );
				break; 
			case CA_CHALLENGING:
				s = va( trap_TranslateString( "Awaiting challenge...%i" ), cstate.connectPacketCount );
				break;
			case CA_DISCONNECTED:
			case CA_CONNECTED:
				if( *downloadName || cstate.connState == CA_DISCONNECTED ) {
					s = (char *)UI_DownloadInfo( downloadName );
				} else {
					s = trap_TranslateString( "Awaiting gamestate..." );
				}
				break;
			case CA_LOADING:
			case CA_PRIMED:
			default:
				break;
			}
		} else if ( trap_Cvar_VariableValue( "ui_dl_running" ) ) {
			// only toggle during a disconnected download
			s = (char *)UI_DownloadInfo( downloadName );
		}

		Q_strcat( buff, sizeof(buff), va( "\n\n%s^*", s ) );

		if( cstate.connState < CA_CONNECTED && *cstate.messageString ) {
			Q_strcat( buff, sizeof(buff), va( "\n\n%s^*", cstate.messageString ) );
		}
	}

	BG_FitTextToWidth_Ext( buff, button->font->scalex, button->rect.w, sizeof(buff), button->font->font );

	//UI_DrawRect( button->rect.x, button->rect.y, button->rect.w, button->rect.h, colorRed );

	y = button->rect.y + 12;

	s = p = buff;

	while( *p && y < 460.f ) {
		if( *p == '\n' ) {
			*p++ = '\0';
			Text_Paint_Ext( button->rect.x + 4, y, button->font->scalex, button->font->scaley, button->font->colour, s, 0, 0, 0, button->font->font );
			y += 10;
			s = p;
		} else {
			p++; 
		}
	}
    if (*s && !*p && y < 460.f) {
        Text_Paint_Ext(button->rect.x+4,y,button->font->scalex,button->font->scaley,button->font->colour,s,0,0,0,button->font->font);
    }
}
