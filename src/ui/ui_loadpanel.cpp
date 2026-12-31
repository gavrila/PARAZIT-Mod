#include <bgame/impl.h>
#include <bgame/parazit_briefing_layout.h>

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
	"gfx/parazit/briefing/olive.jpg",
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
	"gfx/parazit/briefing/paper.jpg",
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
static qhandle_t uiBriefLogo,uiBriefPreview;
static char uiBriefMap[MAX_QPATH];
static void UI_BriefingLeft() {
    const float x=Cui_WideXoffset(), left=400.f;
    vec4_t cream={.88f,.83f,.68f,1}, gold={.71f,.55f,.29f,1}, dark={.12f,.13f,.09f,1};
    char server[MAX_STRING_CHARS]={}, map[MAX_QPATH]={};
    trap_GetConfigString(CS_SERVERINFO,server,sizeof(server));
    Q_strncpyz(map,Info_ValueForKey(server,"mapname"),sizeof(map));
    const bool valid=parazit_briefing::SafeMap(map);
    if(valid&&strcmp(uiBriefMap,map)) {
        Q_strncpyz(uiBriefMap,map,sizeof(uiBriefMap));
        uiBriefPreview=trap_R_RegisterShaderNoMip(va("levelshots/%s.jpg",map));
        if(!uiBriefPreview) uiBriefPreview=trap_R_RegisterShaderNoMip(va("levelshots/%s",map));
    }
    trap_R_SetColor(nullptr);
    if(uiBriefLogo) UI_DrawHandlePic(x+7,7,112,56,uiBriefLogo);
    Text_Paint_Ext(x+113,25,.30f,.30f,cream,"PARAZIT-MOD",0,0,0,&bg_loadscreenfont1);
    Text_Paint_Ext(x+113,42,.17f,.17f,cream,"ENEMY TERRITORY",0,0,0,&bg_loadscreenfont2);
    Text_Paint_Ext(x+14,81,.38f,.38f,cream,"MISSION BRIEFING",0,0,0,&bg_loadscreenfont1);
    UI_FillRect(x+14,88,left-28,1,gold);
    UI_FillRect(x+14,96,left-28,338,dark);
    if(valid&&uiBriefPreview) {
        float px=x+14,py=96,pw=left-28,ph=338;
        const float t=(1.f-ph/pw)*.5f;
        UI_AdjustFrom640(&px,&py,&pw,&ph);
        trap_R_DrawStretchPic(px,py,pw,ph,0,t,1,1-t,uiBriefPreview);
    } else if(uiBriefLogo) UI_DrawHandlePic(x+50,165,300,150,uiBriefLogo);
    UI_FillRect(x+14,434,left-28,1,gold);
    Text_Paint_Ext(x+14,451,.20f,.20f,cream,valid?map:"ESTABLISHING CONNECTION",0,40,0,&bg_loadscreenfont1);
    Text_Paint_Ext(x+14,466,.15f,.15f,cream,"WAIT FOR DEPLOYMENT",0,0,0,&bg_loadscreenfont2);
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

		BG_PanelButtonsSetup( loadpanelButtons );
		C_PanelButtonsSetup( loadpanelButtons, Cui_WideXoffset() );  // widescreen offset
        if(!loadScreenMap.hShaderNormal) loadScreenMap.hShaderNormal=trap_R_RegisterShaderNoMip("gfx/loading/camp_map");
        if(!loadScreenBack.hShaderNormal) loadScreenBack.hShaderNormal=trap_R_RegisterShaderNoMip("gfx/loading/camp_side");
        uiBriefLogo=trap_R_RegisterShaderNoMip("ui/przclean/logo");

		bg_loadscreeninited = qtrue;
	}

	BG_PanelButtonsRender( loadpanelButtons );
    UI_BriefingLeft();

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
