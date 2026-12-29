#include <bgame/parazit_ai_hud.h>
// cg_draw.c -- draw all of the graphical elements during
// active (after loading) gameplay

#include <algorithm>
#include <array>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include "parazit_hud_values.h"
#include "parazit_objective_rules.h"
#include "parazit_suppression_rules.h"
#include <bgame/parazit_tactical_ping_rules.h>
#include "parazit_disguise_rules.h"
#include <bgame/parazit_artillery_warning_rules.h>
#include <bgame/parazit_multiview_rules.h>
#include <bgame/impl.h>
#include <game/parazit_camera_rules.h>
#include <cgame/parazit_client_perf.h>
#include <bgame/parazit_arsenal.h>

#define STATUSBARHEIGHT 452
char* BindingFromName(const char *cvar);
void Controls_GetConfig( void );
void SetHeadOrigin(clientInfo_t *ci, playerInfo_t *pi);
void CG_DrawOverlays();
int activeFont;

#define CHATLOC_X 155
#define CHATLOC_Y 478
#define CHATLOC_TEXT_X (CHATLOC_X + 0.25f * TINYCHAR_WIDTH)

#define TEAM_OVERLAY_TIME 1000

////////////////////////
////////////////////////
////// new hud stuff
///////////////////////
///////////////////////

/*
=================
CG_ParseHudColor

Parse a color cvar string "r g b a" into a vec4_t.
Applies cg_hudAlpha as a multiplier to the alpha component.
=================
*/
static void CG_ParseHudColor( vec4_t out, const char *cvarString, const float *fallback ) {
	float r, g, b, a;
	int numParsed = sscanf( cvarString, "%f %f %f %f", &r, &g, &b, &a );
	if ( numParsed >= 3 ) {
		out[0] = r;
		out[1] = g;
		out[2] = b;
		if ( numParsed < 4 ) {
			a = fallback[3];
		}
	} else {
		out[0] = fallback[0];
		out[1] = fallback[1];
		out[2] = fallback[2];
		a = fallback[3];
	}
	// Apply cg_hudAlpha as a multiplier
	float hudAlpha = cg_hudAlpha.value;
	if ( hudAlpha < 0.0f ) hudAlpha = 0.0f;
	if ( hudAlpha > 1.0f ) hudAlpha = 1.0f;
	out[3] = a * hudAlpha;
}

void CG_GetHudBackgroundColor( vec4_t out ) {
	static const vec4_t defaultBg = { 0.16f, 0.2f, 0.17f, 0.8f };
	CG_ParseHudColor( out, cg_hudBackgroundColor.string, defaultBg );
}

void CG_GetHudBorderColor( vec4_t out ) {
	static const vec4_t defaultBorder = { 0.5f, 0.5f, 0.5f, 0.5f };
	CG_ParseHudColor( out, cg_hudBorderColor.string, defaultBorder );
}

void CG_Text_SetActiveFont( int font ) {
	activeFont = font;
}

int CG_Text_Width_Ext( const char *text, float scale, int limit, fontInfo_t* font ) {
	int count, len;
	glyphInfo_t *glyph;
	const char *s = text;
	float out, useScale = scale * font->glyphScale;
	
	out = 0;
	if( text ) {
		len = strlen( text );
		if (limit > 0 && len > limit) {
			len = limit;
		}
		count = 0;
		while (s && *s && count < len) {
			if ( Q_IsColorString(s) ) {
				s += 2;
				continue;
			} else {
				glyph = &font->glyphs[(unsigned char)*s];
				out += glyph->xSkip;
				s++;
				count++;
			}
		}
	}

	return int(out * useScale);
}

int CG_Text_Width( const char *text, float scale, int limit ) {
	fontInfo_t *font = &cgDC.Assets.fonts[activeFont];

	return CG_Text_Width_Ext( text, scale, limit, font );
}

int CG_Text_Height_Ext( const char *text, float scale, int limit, fontInfo_t* font ) {
 int len, count;
	float max;
	glyphInfo_t *glyph;
	float useScale;
	const char *s = text;

	useScale = scale * font->glyphScale;
	max = 0;
	if (text) {
		len = strlen(text);
		if (limit > 0 && len > limit) {
			len = limit;
		}
		count = 0;
		while (s && *s && count < len) {
			if ( Q_IsColorString(s) ) {
				s += 2;
				continue;
			} else {
				glyph = &font->glyphs[(unsigned char)*s];
	      if (max < glyph->height) {
		      max = glyph->height;
			  }
				s++;
				count++;
			}
		}
	}
	return int(max * useScale);
}

int CG_Text_Height( const char *text, float scale, int limit ) {
	fontInfo_t *font = &cgDC.Assets.fonts[activeFont];

	return CG_Text_Height_Ext( text, scale, limit, font );
}

void CG_Text_PaintChar_Ext(float x, float y, float w, float h, float scalex, float scaley, float s, float t, float s2, float t2, qhandle_t hShader) {
	w *= scalex;
	h *= scaley;
	CG_AdjustFrom640( &x, &y, &w, &h );
	trap_R_DrawStretchPic( x, y, w, h, s, t, s2, t2, hShader );
}

void CG_Text_PaintChar(float x, float y, float width, float height, float scale, float s, float t, float s2, float t2, qhandle_t hShader) {
	float w, h;
	w = width * scale;
	h = height * scale;
	CG_AdjustFrom640( &x, &y, &w, &h );
	trap_R_DrawStretchPic( x, y, w, h, s, t, s2, t2, hShader );
}

void CG_Text_Paint_Centred_Ext( float x, float y, float scalex, float scaley, vec4_t color, const char *text, float adjust, int limit, int style, fontInfo_t* font ) {
	x -= CG_Text_Width_Ext( text, scalex, limit, font ) * 0.5f;

	CG_Text_Paint_Ext( x, y, scalex, scaley, color, text, adjust, limit, style, font );
}

void CG_Text_Paint_Ext( float x, float y, float scalex, float scaley, vec4_t color, const char *text, float adjust, int limit, int style, fontInfo_t* font ) {
	int len, count;
	vec4_t newColor;
	glyphInfo_t *glyph;

	scalex *= font->glyphScale;
	scaley *= font->glyphScale;

	if (text) {
		const char *s = text;
		trap_R_SetColor( color );
		memcpy(&newColor[0], &color[0], sizeof(vec4_t));
		len = strlen(text);
		if (limit > 0 && len > limit) {
			len = limit;
		}
		count = 0;
		while (s && *s && count < len) {
			glyph = &font->glyphs[(unsigned char)*s];
			if ( Q_IsColorString( s ) ) {
				if( *(s+1) == COLOR_NULL ) {
					memcpy( newColor, color, sizeof(newColor) );
				} else {
					memcpy( newColor, g_color_table[ColorIndex(*(s+1))], sizeof( newColor ) );
					newColor[3] = color[3];
				}
				trap_R_SetColor( newColor );
				s += 2;
				continue;
			} else {
				float yadj = scaley * glyph->top;
				if (style == ITEM_TEXTSTYLE_SHADOWED || style == ITEM_TEXTSTYLE_SHADOWEDMORE) {
					int ofs = style == ITEM_TEXTSTYLE_SHADOWED ? 1 : 2;
					colorBlack[3] = newColor[3];
					trap_R_SetColor( colorBlack );
					CG_Text_PaintChar_Ext(x + (glyph->pitch * scalex) + ofs, y - yadj + ofs, glyph->imageWidth, glyph->imageHeight, scalex, scaley, glyph->s, glyph->t, glyph->s2, glyph->t2, glyph->glyph);
					colorBlack[3] = 1.0;
					trap_R_SetColor( newColor );
				}
				CG_Text_PaintChar_Ext(x + (glyph->pitch * scalex), y - yadj, glyph->imageWidth, glyph->imageHeight, scalex, scaley, glyph->s, glyph->t, glyph->s2, glyph->t2, glyph->glyph);
				x += (glyph->xSkip * scalex) + adjust;
				s++;
				count++;
			}
		}
		trap_R_SetColor( NULL );
	}
}

void CG_Text_Paint(float x, float y, float scale, vec4_t color, const char *text, float adjust, int limit, int style) {
	fontInfo_t *font = &cgDC.Assets.fonts[activeFont];

	CG_Text_Paint_Ext( x, y, scale, scale, color, text, adjust, limit, style, font );
}

// NERVE - SMF - added back in
int CG_DrawFieldWidth (int x, int y, int width, int value, int charWidth, int charHeight ) {
	char	num[16], *ptr;
	int		l;
	int		frame;
	int		totalwidth = 0;

	if ( width < 1 ) {
		return 0;
	}

	// draw number string
	if ( width > 5 ) {
		width = 5;
	}

	switch ( width ) {
	case 1:
		value = value > 9 ? 9 : value;
		value = value < 0 ? 0 : value;
		break;
	case 2:
		value = value > 99 ? 99 : value;
		value = value < -9 ? -9 : value;
		break;
	case 3:
		value = value > 999 ? 999 : value;
		value = value < -99 ? -99 : value;
		break;
	case 4:
		value = value > 9999 ? 9999 : value;
		value = value < -999 ? -999 : value;
		break;
	}

	Com_sprintf (num, sizeof(num), "%i", value);
	l = strlen(num);
	if (l > width)
		l = width;

	ptr = num;
	while (*ptr && l)
	{
		if (*ptr == '-')
			frame = STAT_MINUS;
		else
			frame = *ptr -'0';

		totalwidth += charWidth;
		ptr++;
		l--;
	}

	return totalwidth;
}

int CG_DrawField (int x, int y, int width, int value, int charWidth, int charHeight, qboolean dodrawpic, qboolean leftAlign ) {
	char	num[16], *ptr;
	int		l;
	int		frame;
	int		startx;

	if ( width < 1 ) {
		return 0;
	}

	// draw number string
	if ( width > 5 ) {
		width = 5;
	}

	switch ( width ) {
	case 1:
		value = value > 9 ? 9 : value;
		value = value < 0 ? 0 : value;
		break;
	case 2:
		value = value > 99 ? 99 : value;
		value = value < -9 ? -9 : value;
		break;
	case 3:
		value = value > 999 ? 999 : value;
		value = value < -99 ? -99 : value;
		break;
	case 4:
		value = value > 9999 ? 9999 : value;
		value = value < -999 ? -999 : value;
		break;
	}

	Com_sprintf (num, sizeof(num), "%i", value);
	l = strlen(num);
	if (l > width)
		l = width;

	// NERVE - SMF
	if ( !leftAlign ) {
		x -= 2 + charWidth*(l);
	}

	startx = x;

	ptr = num;
	while (*ptr && l)
	{
		if (*ptr == '-')
			frame = STAT_MINUS;
		else
			frame = *ptr -'0';

		if ( dodrawpic )
			CG_DrawPic( x,y, charWidth, charHeight, cgs.media.numberShaders[frame] );
		x += charWidth;
		ptr++;
		l--;
	}

	return startx;
}
// -NERVE - SMF

/*
================
CG_Draw3DModel

================
*/
void CG_Draw3DModel( float x, float y, float w, float h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles ) {
	refdef_t		refdef;
	refEntity_t		ent;

	CG_AdjustFrom640( &x, &y, &w, &h );

	memset( &refdef, 0, sizeof( refdef ) );

	memset( &ent, 0, sizeof( ent ) );
	AnglesToAxis( angles, ent.axis );
	VectorCopy( origin, ent.origin );
	ent.hModel = model;
	ent.customSkin = skin;
	ent.renderfx = RF_NOSHADOW;		// no stencil shadows

	refdef.rdflags = RDF_NOWORLDMODEL;

	AxisClear( refdef.viewaxis );

	refdef.fov_x = 30;
	refdef.fov_y = 30;

	refdef.x = int(x);
	refdef.y = int(y);
	refdef.width = int(w);
	refdef.height = int(h);

	refdef.time = cg.time;

	trap_R_ClearScene();
	trap_R_AddRefEntityToScene( &ent );
	trap_R_RenderScene( &refdef );
}

static void CG_DrawGameState() {
    static const int drawUntilPeriod = 4000; // 4 total seconds (2 opaque, 2 fade)
    static const int drawFadePeriod  = 2000;

    static gamestate_t activeState = GS_INITIALIZE;
    static int         initTime = 0;
    static int         drawUntil = 0;
    static bool        drawFade = false;
    static vec2_t      iconSize = { 48.0f, 48.0f };
    static vec4_t      colorCorner = { 1.0f, 1.0f, 1.0f, 1.0f };
    static vec4_t      colorText = { 0.0f, 0.0f, 0.0f, 1.0f };

    qhandle_t shaderCorner = cgs.media.gamestateCorner;
    qhandle_t shaderText;

    // ugly hack to copy code here for pause support
    if (cg.server_settings & CV_SVS_PAUSE) {
        colorCorner[0] = 1.0f; // red
        colorCorner[1] = 0.0f;
        colorCorner[2] = 0.0f;
        colorCorner[3] = 1.0f;

        colorText[0] = 0.0f; // black
        colorText[1] = 0.0f;
        colorText[2] = 0.0f;
        colorText[3] = 1.0f;

        float bx = Ccg_WideX(SCREEN_WIDTH) - iconSize[0];
        float by = 0;
        float bw = iconSize[0];
        float bh = iconSize[1];
        CG_AdjustFrom640( &bx, &by, &bw, &bh );
        const vec4_t box = { bx, by, bw, bh };

        trap_R_SetColor( colorCorner );
        trap_R_DrawStretchPic( box[0], box[1], box[2], box[3], 0.0f, 0.0f, 1.0f, 1.0f, shaderCorner );

        trap_R_SetColor( colorText );
        trap_R_DrawStretchPic( box[0], box[1], box[2], box[3], 0.0f, 0.0f, 1.0f, 1.0f, cgs.media.gamestatePause);

        return;
    }

    if (initTime != cgs.levelStartTime) {
        initTime = cgs.levelStartTime;
        activeState = GS_INITIALIZE;
    }

    int countDown = -1;
    switch (cgs.gamestate) {
        case GS_PLAYING:
            if (activeState != GS_PLAYING) {
                activeState = GS_PLAYING;
                drawUntil = cg.time + drawUntilPeriod;
                drawFade = false;

                colorCorner[0] = 0.0f; // green
                colorCorner[1] = 1.0f;
                colorCorner[2] = 0.0f;
                colorCorner[3] = 1.0f;

                colorText[0] = 0.0f; // black
                colorText[1] = 0.0f;
                colorText[2] = 0.0f;
                colorText[3] = 1.0f;

                if (cg_announcer.integer > 0)
                    trap_S_StartLocalSound( cgs.media.countFight, CHAN_ANNOUNCER );
                if (cg_announcer.integer > 0 && cg_parazitAnnouncer.integer)
                    trap_S_StartLocalSound( cgs.media.sfx_parazitAnnouncerReady, CHAN_ANNOUNCER );
            }

            if (cg.time > drawUntil)
                return;

            if (drawFade) {
                colorCorner[3] = (float)(drawUntil - cg.time) / (float)drawFadePeriod;
                colorText[3] = colorCorner[3];
            }
            else if ((drawUntil - cg.time) <= drawFadePeriod) {
                drawFade = true;
            }

            shaderText = cgs.media.gamestatePlay;
            break;

        case GS_WARMUP_COUNTDOWN:
        case GS_WARMUP:
            if (activeState != GS_WARMUP) {
                activeState = GS_WARMUP;
                drawUntil = INT_MAX;
                drawFade = false;

                colorCorner[0] = 1.0f; // yellow
                colorCorner[1] = 1.0f;
                colorCorner[2] = 0.0f;
                colorCorner[3] = 1.0f;

                colorText[0] = 0.0f; // black
                colorText[1] = 0.0f;
                colorText[2] = 0.0f;
                colorText[3] = 1.0f;

                if (cg_announcer.integer > 0)
                    trap_S_StartLocalSound( cgs.media.countPrepare, CHAN_ANNOUNCER );

                if (!cg.demoPlayback && cg_autoAction.integer & AA_DEMORECORD)
                    CG_autoRecord_f();
            }

            if (cg.time > drawUntil)
                return;

            if (cg.time > cg.warmupEndTime) {
                shaderCorner = cgs.media.gamestateCorner;
            }
            else {
                shaderCorner = cgs.media.gamestateCornerCount;
                countDown = (cg.warmupEndTime - cg.time) / 1000;
                colorCorner[3] = fabs( cos( (float)(cg.warmupEndTime - cg.time) / 1000.0f * M_PI ));
            }

            shaderText = cgs.media.gamestateWarmup;
            break;

        default:
            return;
    }

    {
        float bx = Ccg_WideX(SCREEN_WIDTH) - iconSize[0];
        float by = 0;
        float bw = iconSize[0];
        float bh = iconSize[1];
        CG_AdjustFrom640( &bx, &by, &bw, &bh );
        const vec4_t box = { bx, by, bw, bh };

        trap_R_SetColor( colorCorner );
        trap_R_DrawStretchPic( box[0], box[1], box[2], box[3], 0.0f, 0.0f, 1.0f, 1.0f, shaderCorner );

        trap_R_SetColor( colorText );
        trap_R_DrawStretchPic( box[0], box[1], box[2], box[3], 0.0f, 0.0f, 1.0f, 1.0f, shaderText );
    }

    if (countDown < 0)
        return;

    if (countDown > 999)
        countDown = 999;

    // compute center point (0.1875 each icon dimension in from top right of icon size)
    float cpx = 0.1875f * iconSize[0];
    float cpy = 0.1875f * iconSize[1];
    float cpw = 0;
    float cph = 0;
    CG_AdjustFrom640( &cpx, &cpy, &cpw, &cph );
    const vec2_t cp = { cpx, cpy };

    ostringstream oss;
    oss << countDown;
    const string text = oss.str();

    console.fontShadowed.drawLine(
        1 + (int)(cgs.glconfig.vidWidth - cp[0] - ((text.length()*console.fontShadowed.charWidth) / 2.0f)),
        1 + (int)(cp[1] - (console.fontShadowed.charHeight / 2.0f)),
        text,
        colorGreen );

    // send tick sound every change for counter
    static int lastCount = -1;
    if (lastCount != countDown) {
        lastCount = countDown;

        if (cg_announcer.integer > 0)
            trap_S_StartLocalSound( cgs.media.counterTickSound, CHAN_ANNOUNCER );

    }
}

/*
==============
CG_DrawKeyModel
==============
*/
void CG_DrawKeyModel( int keynum, float x, float y, float w, float h, int fadetime) {
	qhandle_t		cm;
	float			len;
	vec3_t			origin, angles;
	vec3_t			mins, maxs;

	VectorClear( angles );

	cm = cg_items[keynum].models[0];

	// offset the origin y and z to center the model
	trap_R_ModelBounds( cm, mins, maxs );

	origin[2] = -0.5 * ( mins[2] + maxs[2] );
	origin[1] = 0.5 * ( mins[1] + maxs[1] );

//	len = 0.5 * ( maxs[2] - mins[2] );		
	len = 0.75 * ( maxs[2] - mins[2] );		
	origin[0] = len / 0.268;	// len / tan( fov/2 )

	angles[YAW] = 30 * sin( cg.time / 2000.0 );;

	CG_Draw3DModel( x, y, w, h, cg_items[keynum].models[0], 0, origin, angles);
}

/*
================
CG_DrawTeamBackground

================
*/
void CG_DrawTeamBackground( int x, int y, int w, int h, float alpha, int team )
{
	vec4_t		hcolor;

	hcolor[3] = alpha;
	if ( team == TEAM_AXIS ) {
		hcolor[0] = 1;
		hcolor[1] = 0;
		hcolor[2] = 0;
	} else if ( team == TEAM_ALLIES ) {
		hcolor[0] = 0;
		hcolor[1] = 0;
		hcolor[2] = 1;
	} else {
		return;
	}
	trap_R_SetColor( hcolor );
	CG_DrawPic( x, y, w, h, cgs.media.teamStatusBar );
	trap_R_SetColor( NULL );
}

/*
===========================================================================================

  UPPER RIGHT CORNER

===========================================================================================
*/

// Right-aligned elements: use Ccg_WideX for correct widescreen placement
#define UPPERRIGHT_X (Ccg_WideX(SCREEN_WIDTH) - 6)
/*
==================
CG_DrawSnapshot
==================
*/
static float CG_DrawSnapshot( float y ) {
	char		*s;
	int			w;

	s = va( "time:%i snap:%i cmd:%i", cg.snap->serverTime, 
		cg.latestSnapshotNum, cgs.serverCommandSequence );
	w = CG_DrawStrlen( s ) * BIGCHAR_WIDTH;

	CG_DrawBigString( UPPERRIGHT_X - w, int(y) + 2, s, 1.0F);

	return y + BIGCHAR_HEIGHT + 4;
}

/*
==================
CG_DrawFPS
==================
*/
#define	FPS_FRAMES	4
static float CG_DrawFPS( float y ) {
	char		*s;
	int			w;
	static int	previousTimes[FPS_FRAMES];
	static int	index;
	int		i, total;
	int		fps;
	static	int	previous;
	int		t, frameTime;
	vec4_t		timerBackground;
	vec4_t		timerBorder;
	CG_GetHudBackgroundColor( timerBackground );
	CG_GetHudBorderColor( timerBorder );
	vec4_t		tclr			=	{ 0.625f,	0.625f,	0.6f,	1.0f	};

	// don't use serverTime, because that will be drifting to
	// correct for internet lag changes, timescales, timedemos, etc
	t = trap_Milliseconds();
	frameTime = t - previous;
	previous = t;

	previousTimes[index % FPS_FRAMES] = frameTime;
	index++;
	if ( index > FPS_FRAMES ) {
		// average multiple frames together to smooth changes out a bit
		total = 0;
		for ( i = 0 ; i < FPS_FRAMES ; i++ ) {
			total += previousTimes[i];
		}
		if ( !total ) {
			total = 1;
		}
		fps = 1000 * FPS_FRAMES / total;

		s = va( "%i FPS", fps );
		w = CG_Text_Width_Ext( s, 0.19f, 0, &cgs.media.limboFont1 );

		CG_FillRect( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, timerBackground );
		CG_DrawRect_FixedBorder( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, 1, timerBorder );

		CG_Text_Paint_Ext( UPPERRIGHT_X - w, y + 11, 0.19f, 0.19f, tclr, s, 0, 0, 0, &cgs.media.limboFont1 );
	}

	return y + 12 + 4;
}

/*
==================
CG_DrawPing
==================
*/
static float CG_DrawPing( float y ) {
	char		*s;
	int			w;
	vec4_t		timerBackground;
	vec4_t		timerBorder;
	CG_GetHudBackgroundColor( timerBackground );
	CG_GetHudBorderColor( timerBorder );
	vec4_t		tclr			=	{ 0.625f,	0.625f,	0.6f,	1.0f	};

	s = va( "%i ms", cg.snap->ping );
	w = CG_Text_Width_Ext( s, 0.19f, 0, &cgs.media.limboFont1 );

	CG_FillRect( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, timerBackground );
	CG_DrawRect_FixedBorder( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, 1, timerBorder );

	CG_Text_Paint_Ext( UPPERRIGHT_X - w, y + 11, 0.19f, 0.19f, tclr, s, 0, 0, 0, &cgs.media.limboFont1 );

	return y + 12 + 4;
}

/*
==================
CG_DrawSpeed
==================
*/
#define   SPEED_US_TO_KPH   15.58f  
#define   SPEED_US_TO_MPH   23.44f  
static float CG_DrawSpeed( float y ) {
	int w;

    char* s;

	vec4_t		color =				{ 0.625f,	0.625f,	0.6f,	1.0f };
	vec4_t		timerBackground;
	vec4_t		timerBorder;
	CG_GetHudBackgroundColor( timerBackground );
	CG_GetHudBorderColor( timerBorder );

    const int refresh = static_cast<int>(Com_Clamp(0, 1000, cg_speedRefresh.integer));
    if (cg.speedClient != cg.predictedPlayerState.clientNum || cg.speedTime - cg.time > 1000) {
        cg.speedClient = cg.predictedPlayerState.clientNum;
        cg.peakSpeed = 0;
        cg.lastSpeed = 0;
        cg.speedTime = cg.time;
    }
    const float speed = VectorLength(cg.predictedPlayerState.velocity);
    if (speed > cg.peakSpeed) cg.peakSpeed = speed;
    if (cg.time >= cg.speedTime || cg.speedTime - cg.time > refresh) {
        cg.lastSpeed = speed;
        cg.speedTime = cg.time + refresh;
    }

    // Match all six choices in parazit_display.menu.
    const int mode = cg_drawSpeed.integer;
    const float divisor = mode >= 5 ? SPEED_US_TO_MPH : mode >= 3 ? SPEED_US_TO_KPH : 1.f;
    const char *unit = mode >= 5 ? "mi/hr" : mode >= 3 ? "km/hr" : "UPS";
    s = (mode == 2 || mode == 4 || mode == 6)
        ? va("%.1f %s  MAX %.1f", cg.lastSpeed / divisor, unit, cg.peakSpeed / divisor)
        : va("%.1f %s", cg.lastSpeed / divisor, unit);

	w = CG_Text_Width_Ext( s, 0.19f, 0, &cgs.media.limboFont1 );

	CG_FillRect( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, timerBackground );
	CG_DrawRect_FixedBorder( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, 1, timerBorder );

	CG_Text_Paint_Ext( UPPERRIGHT_X - w, y + 11, 0.19f, 0.19f, color, s, 0, 0, 0, &cgs.media.limboFont1 );

	return y + 12 + 4;
}

/*
==================
CG_DrawClock
==================
*/
static float CG_DrawClock( float y ) {
	time_t timestamp = time( NULL );
	struct tm *timestamp_s = localtime( &timestamp );
	char s[12];
	int w;
	vec4_t		color =				{ 0.625f,	0.625f,	0.6f,	1.0f	};
	vec4_t		timerBackground;
	vec4_t		timerBorder;
	CG_GetHudBackgroundColor( timerBackground );
	CG_GetHudBorderColor( timerBorder );

	if (cg_drawClock.integer == 2)
		strftime( s, sizeof( s ), "%H:%M:%S", timestamp_s );
	else
		strftime( s, sizeof( s ), "%I:%M:%S%p", timestamp_s );

	w = CG_Text_Width_Ext( s, 0.19f, 0, &cgs.media.limboFont1 );

	CG_FillRect( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, timerBackground );
	CG_DrawRect_FixedBorder( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, 1, timerBorder );

	CG_Text_Paint_Ext( UPPERRIGHT_X - w, y + 11, 0.19f, 0.19f, color, s, 0, 0, 0, &cgs.media.limboFont1 );

	return y + 12 + 4;
}

/*
=================
CG_DrawTimer
=================
*/

static float CG_DrawTimer( float y ) {
	if (cgs.gamestate != GS_PLAYING)
		return y;

	char		*s;
	int			w;
	int			mins, seconds, tens;
	int			msec;
	const char*	rt;
	vec4_t		color =				{ 0.625f,	0.625f,	0.6f,	1.0f	};
	vec4_t		timerBackground;
	vec4_t		timerBorder;
	CG_GetHudBackgroundColor( timerBackground );
	CG_GetHudBorderColor( timerBorder );

	// CHRUKER: b018 - Respawn timer shouldn't be shown in spectator mode
	rt = (cgs.gametype != GT_WOLF_LMS && (cgs.clientinfo[cg.clientNum].team != TEAM_SPECTATOR || cg.snap->ps.pm_flags & PMF_FOLLOW) && cg_drawReinforcementTime.integer > 0) ?
							va("^F%d%s", CG_CalculateReinfTime( qfalse ), ((cgs.timelimit <= 0.0f) ? "" : " ")) : "";

	msec = int( cgs.timelimit * 60.f * 1000.f ) - ( cg.time - cgs.levelStartTime );

	seconds = msec / 1000;
	mins = seconds / 60;
	seconds -= mins * 60;
	tens = seconds / 10;
	seconds -= tens * 10;

	if (msec < 0 && cgs.timelimit > 0.0f) {
		s = va( "^N0:00" );
		color[3] = fabs(sin(cg.time * 0.002));
	} else {
		if(cgs.timelimit <= 0.0f) {
			s = va( "%s", rt);
		} else {
			s = va( "%s^*%i:%i%i", rt, mins, tens, seconds);
		}

		color[3] = 1.f;
	}

	w = CG_Text_Width_Ext( s, 0.19f, 0, &cgs.media.limboFont1 );

	CG_FillRect( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, timerBackground );
	CG_DrawRect_FixedBorder( UPPERRIGHT_X - w - 2, y, w + 5, 12 + 2, 1, timerBorder );

	CG_Text_Paint_Ext( UPPERRIGHT_X - w, y + 11, 0.19f, 0.19f, color, s, 0, 0, 0, &cgs.media.limboFont1 );

	return y + 12 + 4;
}

// START	xkan, 8/29/2002
int CG_BotIsSelected(int clientNum)
{
	int i;

	for (i=0; i<MAX_NUM_BUDDY; i++)
	{
		if (cg.selectedBotClientNumber[i] == 0)
			return 0;
		else if (cg.selectedBotClientNumber[i] == clientNum)
			return 1;
	}
	return 0;
}
// END		xkan, 8/29/2002

/*
=================
CG_DrawTeamOverlay
=================
*/

int maxCharsBeforeOverlay;

#define TEAM_OVERLAY_MAXNAME_WIDTH	16
#define TEAM_OVERLAY_MAXLOCATION_WIDTH	20

/*
=====================
CG_DrawUpperRight

=====================
*/
// Render only the local team's existing map-script status values, not inferred
// construction progress or enemy objective visibility. Integrate with the
// existing stacked right-hand HUD below the round timer.
static float CG_DrawParazitObjectiveProgress(float y) {
    if (!cg_parazitObjectiveProgress.integer || !cg_drawStatus.integer ||
        !cg.snap || cg.cameraMode || cg.showGameView || cg.demoPlayback ||
        cg.mvTotalClients || cgs.gamestate != GS_PLAYING ||
        (cg_gameType.integer != GT_WOLF && cg_gameType.integer != GT_WOLF_STOPWATCH &&
         cg_gameType.integer != GT_WOLF_CAMPAIGN)) return y;
    const auto& ps = cg.snap->ps;
    const int team = ps.persistant[PERS_TEAM];
    if (ps.clientNum != cg.clientNum || ps.pm_type != PM_NORMAL ||
        ps.stats[STAT_HEALTH] <= 0 || (ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) ||
        (team != TEAM_AXIS && team != TEAM_ALLIES)) return y;

    const int count = ParazitObjectiveCount(
        Info_ValueForKey(CG_ConfigString(CS_MULTI_INFO), "numobjectives"), MAX_OBJECTIVES);
    if (!count) return y;
    const char* status = CG_ConfigString(CS_MULTI_OBJECTIVE);
    ParazitObjectiveState items[MAX_OBJECTIVES];
    int complete = 0, known = 0;
    for (int i = 0; i < count; ++i) {
        char key[4];
        Com_sprintf(key, sizeof(key), "%c%d", team == TEAM_AXIS ? 'x' : 'a', i + 1);
        items[i] = ParazitParseObjectiveState(Info_ValueForKey(status, key));
        if (items[i] == ParazitObjectiveState::Complete) ++complete;
        if (items[i] != ParazitObjectiveState::Unknown) ++known;
    }
    // A map that supplies no status has no truthful progress bar.
    if (!known) return y;

    const float width = 122.f, x = UPPERRIGHT_X - width;
    vec4_t background, border;
    CG_GetHudBackgroundColor(background);
    CG_GetHudBorderColor(border);
    CG_FillRect(x, y, width, 28, background);
    CG_DrawRect_FixedBorder(x, y, width, 28, 1, border);
    char summary[32];
    Com_sprintf(summary, sizeof(summary), "%d/%d objectives complete", complete, count);
    float scale = .17f;
    const int titleWidth = CG_Text_Width_Ext(summary, scale, 0, &cgs.media.limboFont1);
    if (titleWidth > width - 8) scale *= (width - 8) / titleWidth;
    CG_Text_Paint_Ext(x + 4, y + 10, scale, scale, colorWhite, summary,
        0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);

    const float tile = (width - 8) / MAX_OBJECTIVES;
    for (int i = 0; i < count; ++i) {
        vec4_t color = { .75f, .75f, .75f, 1.f };
        switch (items[i]) {
        case ParazitObjectiveState::Complete: color[0] = .45f; color[1] = 1.f; color[2] = .5f; break;
        case ParazitObjectiveState::Failed: color[0] = 1.f; color[1] = .42f; color[2] = .42f; break;
        case ParazitObjectiveState::Open: color[0] = 1.f; color[1] = .86f; color[2] = .45f; break;
        default: break;
        }
        char label[4];
        Com_sprintf(label, sizeof(label), "%d%c", i + 1, ParazitObjectiveSymbol(items[i]));
        const float labelScale = .15f;
        const float labelWidth = CG_Text_Width_Ext(label, labelScale, 0, &cgs.media.limboFont1);
        CG_Text_Paint_Ext(x + 4 + i * tile + (tile - labelWidth) * .5f, y + 23,
            labelScale, labelScale, color, label, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
    }
    return y + 30;
}

// The right-hand stack owns this vertical slot. Never advertise missing/unknown
// server capability, or paint over the existing timers, score and tactical map.
// The approved PARAZIT AI panel is anchored at the extreme top-right corner
// (4 HUD units from the top and right edges) and scaled by the synchronized
// server setting g_parazitAIHudScale (default 0.70) so it stays clear of the
// PRZ wordmark, round timer and lower right-hand stack.
static void CG_DrawParazitAssistant() {
    using namespace parazit::assistant;
    constexpr float kMargin = 4.f;
    if (!cg_parazitAIAssistantHUD.integer || cgs.aiAssistantState == 0 || !cg.snap ||
        cg.cameraMode || cg.demoPlayback || cg.showGameView || cg.showScores || cg.mvTotalClients ||
        (trap_Key_GetCatcher() & KEYCATCH_UI) || cg.showFireteamMenu || !PanelFits(kMargin)) return;
    const auto& ps=cg.snap->ps;
    if(ps.clientNum!=cg.clientNum || ps.pm_type!=PM_NORMAL || ps.stats[STAT_HEALTH]<=0 ||
       (ps.pm_flags&(PMF_LIMBO|PMF_FOLLOW)) || ps.persistant[PERS_TEAM]==TEAM_SPECTATOR) return;
    const bool online=cgs.aiAssistantState==static_cast<int>(Availability::Online);
    HudInfo hud;
    if(!ParseHudInfo(Info_ValueForKey(CG_ConfigString(CS_SERVERINFO),HudInfoKey),hud))return;
    const float visibility=HudVisibilityAlpha(hud,cg.snap->serverTime);
    if(visibility<=0.f)return;
    const float hudScale=ClampHudScaleMilli(hud.scaleMilli)/1000.f;
    const float panelW=PanelWidth*hudScale;
    const float panelH=PanelHeight*hudScale;
    const float pad=6.f*hudScale;
    const float x=Ccg_WideX(SCREEN_WIDTH)-kMargin-panelW;
    const float y=kMargin;
    const float baseAlpha=cg_hudAlpha.value<0.f?0.f:cg_hudAlpha.value>1.f?1.f:cg_hudAlpha.value;
    const float alpha=baseAlpha*visibility;
    if(alpha<=0.f)return;
    vec4_t bg={.035f,.045f,.055f,.85f*alpha}, accent={.17f,.82f,.83f,alpha};
    vec4_t title={1.f,1.f,1.f,alpha}, status={online?.35f:.92f,online?1.f:.77f,online?.48f:.28f,alpha};
    CG_FillRect(x,y,panelW,panelH,bg); CG_FillRect(x,y,2.f*hudScale,panelH,accent);
    const auto line=[&](const char* text,float baseline,float scale,const float* color){
        const float width=CG_Text_Width_Ext(text,scale*hudScale,0,&cgs.media.limboFont1);
        if(width>panelW-2.f*pad)scale*=(panelW-2.f*pad)/width;
        vec4_t tint={color[0],color[1],color[2],color[3]};
        CG_Text_Paint_Ext(x+pad,y+baseline*hudScale,scale*hudScale,scale*hudScale,tint,text,0,0,ITEM_TEXTSTYLE_SHADOWED,&cgs.media.limboFont1);
    };
    // Approved original distressed tricolor wordmark texture; the tricolor
    // text remains a compatibility fallback if the shader/texture is missing.
    static qhandle_t wordmark = 0;
    if (!wordmark) wordmark = trap_R_RegisterShaderNoMip("gfx/parazit/ai_wordmark");
    if (wordmark) {
        const float logoW = panelW - 2.f * pad;
        const float logoH = logoW * 96.f / 1024.f;
        vec4_t texTint = {1.f, 1.f, 1.f, alpha};
        trap_R_SetColor(texTint);
        CG_DrawPic(x + pad, y + 4.f * hudScale, logoW, logoH, wordmark);
        trap_R_SetColor(nullptr);
    } else {
        line("^1PA^3RAZ^4IT ^7AI", 15.f, .24f, title);
    }
    line(online?"GAME ASSISTANT - ONLINE":"GAME ASSISTANT - HELP", 31.f, .17f, status);
    line("Ask in chat: !aihelp", 45.f, .18f, title);
    line("Objectives | Game tips | Config", 57.f, .15f, title);
}

static void CG_DrawUpperRight( void ) {
	float	y;

	y = 20 + 100 + 32;

	// CHRUKER: b008 - Round timer and respawn timer gone when cg_drawFireteamOverlay
	if( cg_drawFireteamOverlay.integer ) {
		if(CG_IsOnFireteam( cg.clientNum )) {
			rectDef_t rect = { 10, 10, 100, 100 };
			CG_DrawFireTeamOverlay( &rect );
		} else {
//			CG_DrawTeamOverlay( 0 );
		}
	} // b008

	if( !( cg.snap->ps.pm_flags & PMF_LIMBO ) && ( cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR ) &&
		( cgs.autoMapExpanded || ( !cgs.autoMapExpanded && ( cg.time - cgs.autoMapExpandTime < 250.f ) ) ) )
		return;

	if ( cg_drawRoundTimer.integer ) {
		y = CG_DrawTimer( y );
	}
    y = CG_DrawParazitObjectiveProgress(y);

	if (cg_liveStats.integer && cg.snap->ps.clientNum == cg.clientNum &&
	    cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR) {
		if (!cg.demoPlayback && !cg.mvTotalClients && !cg.showScores &&
		    (cg.time < cg.scoresRequestTime || cg.time - cg.scoresRequestTime >= 5000)) {
			cg.scoresRequestTime = cg.time;
			trap_SendClientCommand(cg_parazitScoreboardIntegrity.integer ? "score przac" : "score");
		}
		for (int i = 0; i < cg.numScores; ++i) {
			if (cg.scores[i].client != cg.clientNum) continue;
			const auto &ci = cgs.clientinfo[cg.clientNum];
			char stats[64];
			Com_sprintf(stats, sizeof(stats), "K %i  D %i  SCORE %i", ci.kills, ci.deaths, ci.score);
			const int w = CG_Text_Width_Ext(stats, .18f, 0, &cgs.media.limboFont1);
			CG_Text_Paint_Ext(UPPERRIGHT_X - w, y + 11, .18f, .18f, colorWhite, stats,
				0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
			y += 16;
			break;
		}
	}

	if (cg.reinforcementPeriodMs > 0) {
		if (cg.time < cg.reinforcementStartMs)
			cg.reinforcementStartMs = cg.time;
		const int elapsed = (cg.time - cg.reinforcementStartMs) % cg.reinforcementPeriodMs;
		const int remaining = (cg.reinforcementPeriodMs - elapsed + 999) / 1000;
		char label[20];
		Com_sprintf(label, sizeof(label), "REINF %ds", remaining);
		const int width = CG_Text_Width_Ext(label, 0.19f, 0, &cgs.media.limboFont1);
		vec4_t background, border;
		CG_GetHudBackgroundColor(background);
		CG_GetHudBorderColor(border);
		CG_FillRect(UPPERRIGHT_X - width - 2, y, width + 5, 14, background);
		CG_DrawRect_FixedBorder(UPPERRIGHT_X - width - 2, y, width + 5, 14, 1, border);
		CG_Text_Paint_Ext(UPPERRIGHT_X - width, y + 11, 0.19f, 0.19f, colorWhite, label, 0, 0, 0, &cgs.media.limboFont1);
		y += 16;
	}

	if ( cg_drawClock.integer ) {
		y = CG_DrawClock( y );
	}

    if ( cg_drawSpeed.integer ) {
        y = CG_DrawSpeed( y );
    }

	if ( cg_drawFPS.integer ) {
		y = CG_DrawFPS( y );
	}

	if ( cg_drawPing.integer ) {
		y = CG_DrawPing( y );
	}

	if ( cg_drawSnapshot.integer ) {
		y = CG_DrawSnapshot( y );
	}

	// Spawn invulnerability shield indicator (right-side HUD, ET:Legacy parity)
	if ( cg_drawSpawnShieldTimer.integer && cg.snap->ps.powerups[PW_INVULNERABLE] > 0 && !(cg.snap->ps.pm_flags & PMF_LIMBO) && cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR ) {
		float iconSize = 20;
		float textW;
		char *s;
		int remaining;
		vec4_t shieldColor = { 1.f, 1.f, 1.f, 1.f };
		vec4_t timerBackground;
		vec4_t timerBorder;
		vec4_t tclr = { 0.625f, 0.625f, 0.6f, 1.0f };
		CG_GetHudBackgroundColor( timerBackground );
		CG_GetHudBorderColor( timerBorder );

		remaining = (cg.snap->ps.powerups[PW_INVULNERABLE] - cg.time);
		if ( remaining < 0 ) remaining = 0;

		s = va( "%i.%is", remaining / 1000, (remaining % 1000) / 100 );
		textW = CG_Text_Width_Ext( s, 0.19f, 0, &cgs.media.limboFont1 );

		// Background + border box (icon + text)
		CG_FillRect( UPPERRIGHT_X - iconSize - textW - 6, y, iconSize + textW + 9, iconSize + 2, timerBackground );
		CG_DrawRect_FixedBorder( UPPERRIGHT_X - iconSize - textW - 6, y, iconSize + textW + 9, iconSize + 2, 1, timerBorder );

		// Pulsing shield icon
		shieldColor[3] = 0.67f + 0.33f * sin(cg.time / 200.0);
		trap_R_SetColor( shieldColor );
		CG_DrawPic( UPPERRIGHT_X - iconSize - textW - 4, y + 1, iconSize, iconSize, cgs.media.spawnInvincibleShader );
		trap_R_SetColor( NULL );

		// Remaining time text
		CG_Text_Paint_Ext( UPPERRIGHT_X - textW, y + 14, 0.19f, 0.19f, tclr, s, 0, 0, 0, &cgs.media.limboFont1 );

		y += iconSize + 6;
	}
    CG_DrawParazitAssistant();
}

/*
===========================================================================================

  LOWER RIGHT CORNER

===========================================================================================
*/

/*
=================
CG_DrawTeamInfo
=================
*/
// Shared advanced message renderer. Only explicitly customized categories
// take this path; the classic HUD remains untouched by default.
void CG_DrawHudRow(const parazit::HudLayout& layout, const char* text, qhandle_t icon,
                   float alpha, int row, int count, float baseScale) {
    if (!layout.enabled || !layout.custom() || !text || !*text || alpha <= 0.f) return;
    const float screenWidth = Ccg_WideX(SCREEN_WIDTH);
    float scale = baseScale * layout.scale / 100.f;
    float height = 16.f * layout.scale / 100.f;
    const float stride = layout.spacing ? static_cast<float>(layout.spacing) : height + 2.f;
    const int limit = static_cast<int>((480.f - 16.f - height) / stride) + 1;
    if (row >= limit) return;
    count = count > limit ? limit : count;
    float iconWidth = icon ? height + 3.f : 0.f;
    float width = CG_Text_Width_Ext(text, scale, 0, &cgs.media.limboFont2);
    const float available = screenWidth - 16.f - iconWidth;
    if (width > available && width > 0.f) {
        scale *= available / width;
        width = available;
    }
    const auto point = parazit::HudRow(layout, screenWidth, width + iconWidth, height, stride, row, count);
    vec4_t color = {1.f, 1.f, 1.f, alpha * layout.opacity / 100.f};
    if (icon) {
        trap_R_SetColor(color);
        CG_DrawPic(point.x, point.y, height, height, icon);
        trap_R_SetColor(nullptr);
    }
    CG_Text_Paint_Ext(point.x + iconWidth, point.y + height * .8f, scale, scale,
                      color, text, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont2);
}

static void CG_DrawHudTextBlock(const parazit::HudLayout& layout, const char* text,
                                float alpha, float baseScale) {
    std::vector<std::string> lines;
    const char* start = text;
    while (*start && lines.size() < 20) {
        const char* end = strchr(start, '\n');
        if (!end) { lines.emplace_back(start); break; }
        lines.emplace_back(start, end - start);
        start = end + 1;
    }
    const int count = layout.maxLines && layout.maxLines < static_cast<int>(lines.size()) ?
        layout.maxLines : static_cast<int>(lines.size());
    for (int i = 0; i < count; ++i)
        CG_DrawHudRow(layout, lines[i].c_str(), 0, alpha, i, count, baseScale);
}

static void CG_DrawTeamInfo( void ) {
	int w, h;
	int i, len;
	vec4_t		hcolor;
	int		chatHeight;
	float	alphapercent;
	float	lineHeight = 9.f;

	int chatWidth = (int)Ccg_WideX(SCREEN_WIDTH) - CHATLOC_X - 100 + 10;

	if( cg_teamChatHeight.integer < TEAMCHAT_HEIGHT ) {
		chatHeight = cg_teamChatHeight.integer;
	} else {
		chatHeight = TEAMCHAT_HEIGHT;
	}

	if( chatHeight <= 0 ) {
		return; // disabled
	}
    const auto layout = CG_HudLayout(parazit::HudChat);
    if (!layout.enabled) return;
    if (layout.custom()) {
        const int duration = layout.duration ? layout.duration : cg_teamChatTime.integer;
        if (duration <= 0) return;
        const int maxLines = layout.maxLines ? layout.maxLines : chatHeight;
        int indices[TEAMCHAT_HEIGHT], count = 0;
        for (int i = cgs.teamChatPos - 1; i >= cgs.teamLastChatPos &&
             count < chatHeight && count < maxLines; --i) {
            const int slot = i % chatHeight;
            const long long age = static_cast<long long>(cg.time) - cgs.teamChatMsgTimes[slot];
            if (age >= 0 && age < duration) indices[count++] = slot;
        }
        for (int i = 0; i < count; ++i) {
            const int slot = indices[count - i - 1];
            const float alpha = 1.f - static_cast<float>(cg.time - cgs.teamChatMsgTimes[slot]) / duration;
            CG_DrawHudRow(layout, cgs.teamChatMsgs[slot], 0, alpha, i, count);
        }
        return;
    }

	if( cgs.teamLastChatPos != cgs.teamChatPos ) {
		if( cg.time - cgs.teamChatMsgTimes[cgs.teamLastChatPos % chatHeight] > cg_teamChatTime.integer ) {
			cgs.teamLastChatPos++;
		}

		h = (cgs.teamChatPos - cgs.teamLastChatPos) * int(lineHeight);

		w = 0;

		for( i = cgs.teamLastChatPos; i < cgs.teamChatPos; i++ ) {
			len = CG_Text_Width_Ext( cgs.teamChatMsgs[i % chatHeight], 0.2f, 0, &cgs.media.limboFont2 );
			if( len > w ) {
				w = len;
			}
		}
		w *= TINYCHAR_WIDTH;
		w += TINYCHAR_WIDTH * 2;

		for( i = cgs.teamChatPos - 1; i >= cgs.teamLastChatPos; i-- ) {
			alphapercent = 1.0f - (cg.time - cgs.teamChatMsgTimes[i % chatHeight]) / (float)(cg_teamChatTime.integer);
			if( alphapercent > 1.0f ) {
				alphapercent = 1.0f;
			} else if( alphapercent < 0.f ) {
				alphapercent = 0.f;
			}

			if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_AXIS ) {
				hcolor[0] = 1;
				hcolor[1] = 0;
				hcolor[2] = 0;
			} else if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_ALLIES ) {
				hcolor[0] = 0;
				hcolor[1] = 0;
				hcolor[2] = 1;
			} else {
				hcolor[0] = 0;
				hcolor[1] = 1;
				hcolor[2] = 0;
			}

			hcolor[3] = 0.33f * alphapercent;

			trap_R_SetColor( hcolor );
			CG_DrawPic( CHATLOC_X, CHATLOC_Y - (cgs.teamChatPos - i)*lineHeight, chatWidth, lineHeight, cgs.media.teamStatusBar );

			hcolor[0] = hcolor[1] = hcolor[2] = 1.0;
			hcolor[3] = alphapercent;
			trap_R_SetColor( hcolor );

            // Jaybird - team flags/icons
            if (cgs.teamChatMsgIcons[i % chatHeight] >= 0) {
                CG_DrawPic( CHATLOC_X, CHATLOC_Y + 1 - (cgs.teamChatPos - i)*lineHeight, 10, 8, cgs.teamChatMsgIcons[i % chatHeight]);
            }

			CG_Text_Paint_Ext( CHATLOC_TEXT_X + 10, CHATLOC_Y - (cgs.teamChatPos - i - 1) * lineHeight - 1, 0.2f, 0.2f, hcolor, cgs.teamChatMsgs[i % chatHeight], 0, 0, 0, &cgs.media.limboFont2 );
		}
	}
}

const char* CG_PickupItemText( int item ) {
	if( bg_itemlist[ item ].giType == IT_HEALTH ) {
		if(bg_itemlist[ item ].world_model[2])	{	// this is a multi-stage item
			// FIXME: print the correct amount for multi-stage
			return va( "a %s", bg_itemlist[ item ].pickup_name );
		} else {
			return va( "%i %s", bg_itemlist[ item ].quantity, bg_itemlist[ item ].pickup_name );
		}
	} else if( bg_itemlist[ item ].giType == IT_TEAM ) {
		return "an Objective";
	} else {
		if( bg_itemlist[ item ].pickup_name[0] == 'a' ||  bg_itemlist[ item ].pickup_name[0] == 'A' ) {
			return va( "an %s", bg_itemlist[ item ].pickup_name );
		} else {
			return va( "a %s", bg_itemlist[ item ].pickup_name );
		}
	}
}

/*
=================
CG_DrawNotify
=================
*/
#define NOTIFYLOC_Y 42 // bottom end
#define NOTIFYLOC_X 0
#define NOTIFYLOC_Y_SP 128

static void CG_DrawNotify( void ) {
	int w, h;
	int i, len;
	vec4_t		hcolor;
	int		chatHeight;
	float	alphapercent;
	char	var[MAX_TOKEN_CHARS];
	float	notifytime = 1.0f;
	int		yLoc;

	return;

	yLoc = NOTIFYLOC_Y;

	trap_Cvar_VariableStringBuffer( "con_notifytime", var, sizeof( var ) );
	notifytime = atof( var ) * 1000;

	if ( notifytime <= 100.f )
		notifytime = 100.0f;

	chatHeight = NOTIFY_HEIGHT;

	if (cgs.notifyLastPos != cgs.notifyPos) {
		if (cg.time - cgs.notifyMsgTimes[cgs.notifyLastPos % chatHeight] > notifytime) {
			cgs.notifyLastPos++;
		}

		h = (cgs.notifyPos - cgs.notifyLastPos) * TINYCHAR_HEIGHT;

		w = 0;

		for (i = cgs.notifyLastPos; i < cgs.notifyPos; i++) {
			len = CG_DrawStrlen(cgs.notifyMsgs[i % chatHeight]);
			if (len > w)
				w = len;
		}
		w *= TINYCHAR_WIDTH;
		w += TINYCHAR_WIDTH * 2;

		if ( maxCharsBeforeOverlay <= 0 )
			maxCharsBeforeOverlay = 80;

		for (i = cgs.notifyPos - 1; i >= cgs.notifyLastPos; i--) {
			alphapercent = 1.0f - ((cg.time - cgs.notifyMsgTimes[i % chatHeight]) / notifytime);
			if (alphapercent > 0.5f)
				alphapercent = 1.0f;
			else 
				alphapercent *= 2;
			
			if (alphapercent < 0.f)
				alphapercent = 0.f;

			hcolor[0] = hcolor[1] = hcolor[2] = 1.0;
			hcolor[3] = alphapercent;
			trap_R_SetColor( hcolor );

			CG_DrawStringExt( NOTIFYLOC_X + TINYCHAR_WIDTH, 
				yLoc - (cgs.notifyPos - i)*TINYCHAR_HEIGHT, 
				cgs.notifyMsgs[i % chatHeight], hcolor, qfalse, qfalse,
				TINYCHAR_WIDTH, TINYCHAR_HEIGHT, maxCharsBeforeOverlay );
		}
	}
}

/*
===============================================================================

LAGOMETER

===============================================================================
*/

#define	LAG_SAMPLES		128


typedef struct {
	int		frameSamples[LAG_SAMPLES];
	int		frameCount;
	int		snapshotFlags[LAG_SAMPLES];
	int		snapshotSamples[LAG_SAMPLES];
    int     snapshotAntiwarp[LAG_SAMPLES];
	int		snapshotCount;
} lagometer_t;

lagometer_t		lagometer;

namespace stats {
    SampledStat snapshot( 5*1000 );
}

/*
==============
CG_AddLagometerFrameInfo

Adds the current interpolate / extrapolate bar for this frame
==============
*/
void CG_AddLagometerFrameInfo( void ) {
	int			offset;

	offset = cg.time - cg.latestSnapshotTime;
	lagometer.frameSamples[ lagometer.frameCount & ( LAG_SAMPLES - 1) ] = offset;
	lagometer.frameCount++;
}

/*
==============
CG_AddLagometerSnapshotInfo

Each time a snapshot is received, log its ping time and
the number of snapshots that were dropped before it.

Pass NULL for a dropped packet.
==============
*/
void CG_AddLagometerSnapshotInfo( snapshot_t *snap )
{

    int index = lagometer.snapshotCount & ( LAG_SAMPLES - 1 );

	// dropped packet
	if ( !snap ) {
		lagometer.snapshotSamples[ index ] = -1;
		lagometer.snapshotCount++;
		return;
	}

    stats::snapshot.sample( 1 );

	// add this snapshot's info
	lagometer.snapshotSamples  [index ] = max(snap->ping - snap->ps.stats[STAT_ANTIWARP_DELAY], 0);
	lagometer.snapshotFlags    [index ] = snap->snapFlags;
    lagometer.snapshotAntiwarp [index ] = snap->ping;
	lagometer.snapshotCount++;
}

/*
==============
CG_DrawDisconnect

Should we draw something differnet for long lag vs no packets?
==============
*/
static void CG_DrawDisconnect( void ) {
	float		x, y;
	int			cmdNum;
	usercmd_t	cmd;
	const char		*s;
	int			w;  // bk010215 - FIXME char message[1024];

	// OSP - dont draw if a demo and we're running at a different timescale
	if(cg.demoPlayback && cg_timescale.value != 1.0f) return;
	
	// ydnar: don't draw if the server is respawning
	if( cg.serverRespawning )
		return;

	// Skip connection interrupt display when spectating a bot.
	// Bots are server-side entities without real network connections, so the
	// connection timeout detection is meaningless for them. After map_restart
	// or warmup transition, there can be command timing mismatches that would
	// incorrectly trigger this check for bots.
	if ( cg.snap && (cg.snap->ps.pm_flags & PMF_FOLLOW) ) {
		int spectatedClient = cg.snap->ps.clientNum;
		if ( spectatedClient >= 0 && spectatedClient < MAX_CLIENTS &&
		     cgs.clientinfo[spectatedClient].botSkill > 0 ) {
			return;
		}
	}

	// draw the phone jack if we are completely past our buffers
	cmdNum = trap_GetCurrentCmdNumber() - CMD_BACKUP + 1;
	trap_GetUserCmd( cmdNum, &cmd );
	if ( cmd.serverTime <= cg.snap->ps.commandTime
		|| cmd.serverTime > cg.time ) {	// special check for map_restart // bk 0102165 - FIXME
		return;
	}

	// Only log on actual disconnect indication, at most once per five seconds.
    if (!cg.demoPlayback && cg_lagometer.integer &&
        parazit::clientperf::ShouldReport(parazit::perf::Clock::now())) {
        namespace diag = parazit::clientperf;
        CG_Printf("PARAZIT lag diagnostic: command_ack_gap=%lldms snap_ping=%d recent maxima (ms)\n",
                  (long long)cmd.serverTime - cg.snap->ps.commandTime, cg.snap->ping);
        for (int i = 0; i < diag::StageCount; ++i) {
            const auto& timing = diag::Data().stages[i];
            CG_Printf("  %s samples=%llu max=%.2f recent_max=%.2f\n",
                      diag::Names[i], (unsigned long long)timing.samples,
                      timing.maxMs(), timing.recentMaxMs());
        }
    }

    // also add text in center of screen
	s = CG_TranslateString( "Connection Interrupted" ); // bk 010215 - FIXME
	w = CG_DrawStrlen( s ) * BIGCHAR_WIDTH;
	CG_DrawBigString( (Ccg_WideX(SCREEN_WIDTH) / 2) - w/2, 100, s, 1.0F);

	// blink the icon
	if ( ( cg.time >> 9 ) & 1 ) {
		return;
	}

	x = Ccg_WideX(SCREEN_WIDTH) - 48;
	y = SCREEN_HEIGHT - 200;

	CG_DrawPic( x, y, 48, 48, cgs.media.disconnectIcon );
}

/*
========================
CG_DrawParazitWaterMark
Jaybird
========================
*/
static void CG_DrawParazitWatermark(void) {
	int x, y;
	static int startTime = 0;
	int fadeafter = cgs.media.watermarkFadeAfter;
	int fadetime = cgs.media.watermarkFadeTime;
	int currentMapTime;
	vec4_t color = { 1.f, 1.f, 1.f, 1.f };

	if (fadeafter >= 0)
		fadeafter *= 1000;
	if (fadetime <= 0)
		fadetime = 1;
	fadetime *= 1000;

	if (!cgs.media.watermark && !cgs.media.brandedWatermark)
		return;

	x = Ccg_WideX(SCREEN_WIDTH) - 48;
	y = 104;  // positioned above the timelimit (timer starts at y=152)

	// Initialize the start time
	if (startTime == 0) {
		startTime = cg.time;
	}

	currentMapTime = cg.time - startTime;

	// Get tentative opacity value
	if (currentMapTime < fadeafter || fadeafter < 0)
		color[3] = 1.f;
	else if (currentMapTime > fadeafter && currentMapTime < fadeafter + fadetime)
		color[3] = 1.f - (float)(((float)cg.time - (float)startTime - (float)fadeafter) / (float)fadetime);
	else
		color[3] = 0;

	// If a specified opacity is set, use it.
	color[3] = min(color[3], max(0,cg_watermarkOpacity.value));

	// The logo is the normal branded watermark; text is only a missing-media fallback.
	if (cgs.media.brandedWatermark && !cgs.media.watermark) {
		const char* name = "PARAZIT";
		const float scale = 0.21f;
		const float width = CG_Text_Width_Ext(name, scale, 0, &cgs.media.limboFont1);
		CG_Text_Paint_Ext(Ccg_WideX(SCREEN_WIDTH) - width - 4, y + 38, scale, scale,
		                  color, name, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
		return;
	}

	trap_R_SetColor( color );
	CG_DrawPic( x, y, 48, 48, cgs.media.watermark);
	trap_R_SetColor( NULL );
}

#define	MAX_LAGOMETER_PING	900
#define	MAX_LAGOMETER_RANGE	300

/*
==============
CG_DrawLagometer
==============
*/
static void CG_DrawLagometer( void ) {
	int		a, x, y, i;
	float	v;
	float	ax, ay, aw, ah, mid, range;
	int		color;
	float	vscale;
	vec4_t colorBG;
	vec4_t colorBD;
    vec4_t colorAW = { 0, 0.5, 0, 0.5f};

	CG_GetHudBackgroundColor( colorBG );
	CG_GetHudBorderColor( colorBD );

	if ( !cg_lagometer.integer || cgs.localServer ) {
		CG_DrawDisconnect();
		return;
	}

	//
	// draw the graph
	//
	x = Ccg_WideX(SCREEN_WIDTH) - 48;
	y = SCREEN_HEIGHT - 200;

	trap_R_SetColor( NULL );
	if (cgs.media.lagometerShader == cgs.media.whiteShader) {
		CG_FillRect( x, y, 48, 48, colorBG );
		CG_DrawRect_FixedBorder( x, y, 48, 48, 1, colorBD );
	}
	else {
		CG_DrawPic( x, y, 48, 48, cgs.media.lagometerShader );
	}

	ax = x;
	ay = y;
	aw = 48;
	ah = 48;
	CG_AdjustFrom640( &ax, &ay, &aw, &ah );

	color = -1;
	range = ah / 3;
	mid = ay + range;

	vscale = range / MAX_LAGOMETER_RANGE;

	// draw the frame interpoalte / extrapolate graph
	for ( a = 0 ; a < aw ; a++ ) {
		i = ( lagometer.frameCount - 1 - a ) & (LAG_SAMPLES - 1);
		v = lagometer.frameSamples[i];
		v *= vscale;
		if ( v > 0 ) {
			if ( color != 1 ) {
				color = 1;
				trap_R_SetColor( colorYellow );
			}
			if ( v > range ) {
				v = range;
			}
			trap_R_DrawStretchPic ( ax + aw - a, mid - v, 1, v, 0, 0, 0, 0, cgs.media.whiteShader );
		} else if ( v < 0 ) {
			if ( color != 2 ) {
				color = 2;
				trap_R_SetColor( colorBlue );
			}
			v = -v;
			if ( v > range ) {
				v = range;
			}
			trap_R_DrawStretchPic( ax + aw - a, mid, 1, v, 0, 0, 0, 0, cgs.media.whiteShader );
		}
	}

	// draw the snapshot latency / drop graph
	range = ah / 2;
	vscale = range / MAX_LAGOMETER_PING;

	for ( a = 0 ; a < aw ; a++ ) {
		i = ( lagometer.snapshotCount - 1 - a ) & (LAG_SAMPLES - 1);
		v = lagometer.snapshotSamples[i];
		if ( v > 0 ) {
            // Jaybird - antiwarp indicator
            if (lagometer.snapshotAntiwarp[i] > 0) {

                if (color != 6) {
                    color = 6;
                    trap_R_SetColor( colorAW );
                }

                float w = lagometer.snapshotAntiwarp[i] * vscale;

                if (w > range)
                    w = range;

                trap_R_DrawStretchPic( ax + aw - a, ay + ah - w - 2, 1, w, 0, 0, 0, 0, cgs.media.whiteShader );
            }

			if ( lagometer.snapshotFlags[i] & SNAPFLAG_RATE_DELAYED ) {
				if ( color != 5 ) {
					color = 5;	// YELLOW for rate delay
					trap_R_SetColor( colorYellow );
				}
			} else {
				if ( color != 3 ) {
					color = 3;
					trap_R_SetColor( colorGreen );
				}
			}
			v = v * vscale;
			if ( v > range ) {
				v = range;
			}
			trap_R_DrawStretchPic( ax + aw - a, ay + ah - v - 2, 1, v, 0, 0, 0, 0, cgs.media.whiteShader );
		} else if ( v < 0 ) {
			if ( color != 4 ) {
				color = 4;		// RED for dropped snapshots
				trap_R_SetColor( colorRed );
			}
			trap_R_DrawStretchPic( ax + aw - a, ay + ah - range - 2, 1, range, 0, 0, 0, 0, cgs.media.whiteShader );
		}
	}

	trap_R_SetColor( NULL );

	if ( cg_nopredict.integer ) {
		CG_DrawBigString( int(ax), int(ay), "snc", 1.0 );
	}

	CG_DrawDisconnect();

    // add snapshots/s in top-right corner of meter
    {
        const int avg = int(stats::snapshot.avg() + 0.5f);

        vec4_t* color;
        if (avg < int(cvars::sv_fps.ivalue * 0.50f))
            color = &colorRed;
        else if (avg < int(cvars::sv_fps.ivalue * 0.75f))
            color = &colorYellow;
        else
            color = &colorGreen;

        ostringstream oss;
        oss << avg;
        const string s = oss.str();

        const int x = int(ax+aw) - s.length()*console.fontShadowed.charWidth - 2;
        console.fontShadowed.drawLine( x, int(ay+2), s, *color );
    }
}


void CG_DrawLivesLeft( void ) {
	if( cg_gameType.integer == GT_WOLF_LMS ) {
		return;
	}

	if( cg.snap->ps.persistant[PERS_RESPAWNS_LEFT] < 0 ) {
		return;
	}

	CG_DrawPic( 4, 360, 48, 24, cg.snap->ps.persistant[PERS_TEAM] == TEAM_ALLIES ? cgs.media.hudAlliedHelmet : cgs.media.hudAxisHelmet );

	CG_DrawField( 44, 360, 3, cg.snap->ps.persistant[PERS_RESPAWNS_LEFT], 14, 20, qtrue, qtrue );
}

/*
===============================================================================

CENTER PRINTING

===============================================================================
*/
#define CP_LINEWIDTH 56			// NERVE - SMF

/*
==============
Killing spree display functions
==============
*/
void CG_DrawKillSpreeMessages( void ) {
	int x, y;
	float *color;
	int num;
	char *kills;
	float scale;

	if ( !cg.ksPrintTime || !cg.ksNumber || !cg.ksPlayer || !cg.ksMessage ) {
		return;
	}

	if( cg.ksType != 1 && cg.ksType != 2 )
		return;

	color = CG_FadeColor( cg.ksPrintTime, 5000 );
	if ( !color ) {
		cg.ksPrintTime = 0;
		return;
	}

	if( cg.ksType == 1 )
		color[0] = color[2] = 0;
	else
		color[1] = color[2] = 0;

	trap_R_SetColor( color );

	// Set up coords
	x = 8;
	y = 230;

	kills = va( "%i", cg.ksNumber );
	scale = sin( (float)cg.time / 300.f ) * 5.f;
	while( *kills ) {
		num = *kills - '0';
		CG_DrawPic( x - (scale/2.f), y - (scale/2.f), 18 + scale, 24 + scale, cgs.media.numberShaders[num] );
        x += 18;
		kills++;
	}
	trap_R_SetColor( NULL );

	x += 4;
	y -= 2;

	color[0] = color[1] = color[2] = 1;
	CG_DrawStringExt( x, y, cg.ksMessage, color, qfalse, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );
	CG_DrawStringExt( x, y + TINYCHAR_HEIGHT, cg.ksPlayer, color, qfalse, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );
}

void CG_KillSpreeMessages( const char *client, int kills, const char *message ) {
	int type = 1;

	if( kills < 0 ) {
		kills *= -1;
		type = 2;
	}

	cg.ksNumber = kills;
	Q_strncpyz( cg.ksPlayer, client, sizeof( cg.ksPlayer ) );
	cg.ksPrintTime = cg.time;
	cg.ksType = type;
	Q_strncpyz( cg.ksMessage, message, sizeof( cg.ksMessage ) );
}

/*
==============
CG_DrawKillNotifications
Custom kill/death notifications with fixed position and limboFont1
Position: Between crosshair and top edge of screen
==============
*/
#define KILL_NOTIFY_DURATION 3000
#define KILL_NOTIFY_Y_POS 70   // Y position - moved up ~50px from 120
#define KILL_NOTIFY_FONT_SCALE 0.176f  // 80% of 0.22f
#define KILL_NOTIFY_SPACING 15  // Vertical spacing (scaled down from 18)

void CG_DrawKillNotifications( void ) {
	float *color;
	float w;
	float x, y;
	vec4_t textColor;

    const auto layout = CG_HudLayout(parazit::HudPersonalKill);
    if (!layout.enabled || (!cg_drawKillNotifications.integer && !layout.custom())) return;
    if (layout.custom()) {
        const int duration = layout.duration ? layout.duration : KILL_NOTIFY_DURATION;
        const int times[] = {cg.killNotifyTime, cg.deathNotifyTime, cg.assistNotifyTime};
        const char* messages[] = {cg.killNotifyText, cg.deathNotifyText, cg.assistNotifyText};
        int selected[3], count = 0;
        for (int i = 0; i < 3; ++i) {
            const long long age = static_cast<long long>(cg.time) - times[i];
            if (times[i] && age >= 0 && age < duration &&
                (!layout.maxLines || count < layout.maxLines)) selected[count++] = i;
        }
        for (int row = 0; row < count; ++row) {
            const int i = selected[row];
            CG_DrawHudRow(layout, messages[i], 0,
                1.f - static_cast<float>(cg.time - times[i]) / duration, row, count, KILL_NOTIFY_FONT_SCALE);
        }
        return;
    }

	// Draw kill notification (when you killed someone)
	if ( cg.killNotifyTime ) {
		color = CG_FadeColor( cg.killNotifyTime, KILL_NOTIFY_DURATION );
		if ( !color ) {
			cg.killNotifyTime = 0;
		} else {
			// Position - centered horizontally, at custom Y position
			y = KILL_NOTIFY_Y_POS;
			w = CG_Text_Width_Ext( cg.killNotifyText, KILL_NOTIFY_FONT_SCALE, 0, &cgs.media.limboFont1 );
			x = ( Ccg_WideX(SCREEN_WIDTH) - w ) / 2;

			// Slow fade: alpha ramps down over full duration
			float elapsed = (float)( cg.time - cg.killNotifyTime );
			float alpha = 1.0f - ( elapsed / (float)KILL_NOTIFY_DURATION );
			if ( alpha < 0.0f ) alpha = 0.0f;
			if ( alpha > 1.0f ) alpha = 1.0f;

			Vector4Copy( color, textColor );
			textColor[3] = alpha;

			// Draw using limboFont1 (same as spectatorNames)
			CG_Text_Paint_Ext( x, y, KILL_NOTIFY_FONT_SCALE, KILL_NOTIFY_FONT_SCALE, textColor, cg.killNotifyText, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
		}
	}

	// Draw death notification (when you were killed)
	if ( cg.deathNotifyTime ) {
		color = CG_FadeColor( cg.deathNotifyTime, KILL_NOTIFY_DURATION );
		if ( !color ) {
			cg.deathNotifyTime = 0;
		} else {
			// Position - centered horizontally, below the kill notification
			y = KILL_NOTIFY_Y_POS + KILL_NOTIFY_SPACING;
			w = CG_Text_Width_Ext( cg.deathNotifyText, KILL_NOTIFY_FONT_SCALE, 0, &cgs.media.limboFont1 );
			x = ( Ccg_WideX(SCREEN_WIDTH) - w ) / 2;

			// Slow fade: alpha ramps down over full duration
			float elapsed = (float)( cg.time - cg.deathNotifyTime );
			float alpha = 1.0f - ( elapsed / (float)KILL_NOTIFY_DURATION );
			if ( alpha < 0.0f ) alpha = 0.0f;
			if ( alpha > 1.0f ) alpha = 1.0f;

			Vector4Copy( color, textColor );
			textColor[3] = alpha;

			// Draw using limboFont1 (same as spectatorNames)
			CG_Text_Paint_Ext( x, y, KILL_NOTIFY_FONT_SCALE, KILL_NOTIFY_FONT_SCALE, textColor, cg.deathNotifyText, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
		}
	}

	// Draw assist notification (when you got a kill assist)
	if ( cg.assistNotifyTime ) {
		color = CG_FadeColor( cg.assistNotifyTime, KILL_NOTIFY_DURATION );
		if ( !color ) {
			cg.assistNotifyTime = 0;
		} else {
			// Position - centered horizontally, below the death notification
			y = KILL_NOTIFY_Y_POS + KILL_NOTIFY_SPACING * 2;
			w = CG_Text_Width_Ext( cg.assistNotifyText, KILL_NOTIFY_FONT_SCALE, 0, &cgs.media.limboFont1 );
			x = ( Ccg_WideX(SCREEN_WIDTH) - w ) / 2;

			// Slow fade: alpha ramps down over full duration
			float elapsed = (float)( cg.time - cg.assistNotifyTime );
			float alpha = 1.0f - ( elapsed / (float)KILL_NOTIFY_DURATION );
			if ( alpha < 0.0f ) alpha = 0.0f;
			if ( alpha > 1.0f ) alpha = 1.0f;

			Vector4Copy( color, textColor );
			textColor[3] = alpha;

			// Draw using limboFont1 (same as spectatorNames)
			CG_Text_Paint_Ext( x, y, KILL_NOTIFY_FONT_SCALE, KILL_NOTIFY_FONT_SCALE, textColor, cg.assistNotifyText, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
		}
	}
}

/*
==============
CG_SetKillNotification
Set kill notification message when player kills someone
==============
*/
void CG_SetKillNotification( const char *victimName, qboolean isRevenge,
                             bool headshot, int streak, int multikill ) {
	if ( isRevenge ) {
		Com_sprintf( cg.killNotifyText, sizeof(cg.killNotifyText), "^1Revenge^7: You killed %s^7", victimName );
	} else {
		Com_sprintf( cg.killNotifyText, sizeof(cg.killNotifyText), "You killed %s^7", victimName );
	}
	cg.killNotifyTime = cg.time;
	cg.killNotifyIsRevenge = isRevenge;
	if (isRevenge && cg_killspreesounds.integer && cgs.media.sndSkillUp)
		trap_S_StartLocalSound(cgs.media.sndSkillUp, CHAN_ANNOUNCER);
	if (cg_parazitKillDetails.integer) {
		if (headshot) Q_strcat(cg.killNotifyText, sizeof(cg.killNotifyText), " ^3Headshot^7");
		if (streak >= 3)
			Q_strcat(cg.killNotifyText, sizeof(cg.killNotifyText), va(" ^2Streak %d^7", streak));
		if (multikill >= 2 && multikill <= 8)
			Q_strcat(cg.killNotifyText, sizeof(cg.killNotifyText), va(" ^5Multi-kill x%d^7", multikill));
	}
	if (headshot && cg_parazitHeadshotSound.integer && cg.snap && cgs.media.headshot)
		trap_S_StartSoundExVControl(nullptr, cg.snap->ps.clientNum, CHAN_VOICE_BG,
		                           cgs.media.headshot, SND_CUTOFF_ALL, 255);
}

/*
==============
CG_SetDeathNotification
Set death notification message when player is killed
==============
*/
void CG_SetDeathNotification( const char *killerName, qboolean wasRevenged, int attackerHP ) {
	const char *hpColor;
	if ( attackerHP > 100 ) {
		hpColor = "^2";  // green
	} else if ( attackerHP > 20 ) {
		hpColor = "^3";  // yellow
	} else {
		hpColor = "^1";  // red
	}

	if ( wasRevenged ) {
		Com_sprintf( cg.deathNotifyText, sizeof(cg.deathNotifyText), "^1Revenged^7 by %s^7 / %s%d^7HP left", killerName, hpColor, attackerHP );
	} else {
		Com_sprintf( cg.deathNotifyText, sizeof(cg.deathNotifyText), "Killed by %s^7 / %s%d^7HP left", killerName, hpColor, attackerHP );
	}
	cg.deathNotifyTime = cg.time;
	cg.deathNotifyIsRevenged = wasRevenged;
}

/*
==============
CG_SetAssistNotification
Set assist notification message when player gets a kill assist
==============
*/
void CG_SetAssistNotification( const char *message ) {
	Q_strncpyz( cg.assistNotifyText, message, sizeof(cg.assistNotifyText) );
	cg.assistNotifyTime = cg.time;
}

/*
==============
CG_BPrint
Jaybird
The following 3 functions are derived from their CP counterparts
==============
*/
void CG_BPrint( const char *str, int y, int charWidth ) {
	char	*s;
	int		i, len;						// NERVE - SMF
	qboolean neednewline = qfalse;		// NERVE - SMF
	int priority = 0;

	// NERVE - SMF - don't draw if this print message is less important
	if ( cg.bPrintTime && priority < cg.bPrintPriority )
		return;

	Q_strncpyz( cg.bPrint, str, sizeof(cg.bPrint) );
	cg.bPrintPriority = priority;	// NERVE - SMF

	// NERVE - SMF - turn spaces into newlines, if we've run over the linewidth
	len = strlen( cg.bPrint );
	for ( i = 0; i < len; i++ ) {

		// NOTE: subtract a few chars here so long words still get displayed properly
		if ( i % ( CP_LINEWIDTH - 20 ) == 0 && i > 0 )
			neednewline = qtrue;
		if ( cg.bPrint[i] == ' ' && neednewline ) {
			cg.bPrint[i] = '\n';
			neednewline = qfalse;
		}
	}
	// -NERVE - SMF

	cg.bPrintTime = cg.time;
	cg.bPrintY = y;
	cg.bPrintCharWidth = charWidth;

	// count the number of lines for centering
	cg.bPrintLines = 1;
	s = cg.bPrint;
	while( *s ) {
		if (*s == '\n')
			cg.bPrintLines++;
		s++;
	}
}

/*
==============
CG_PriorityBPrint

Called for important messages that should stay in the top center of the screen
for a few moments
==============
*/
void CG_PriorityBPrint( const char *str, int y, int charWidth, int priority ) {
	char	*s;
	int		i, len;						// NERVE - SMF
	qboolean neednewline = qfalse;		// NERVE - SMF

	// NERVE - SMF - don't draw if this print message is less important
	if( cg.bPrintTime && priority < cg.bPrintPriority )
		return;

	Q_strncpyz( cg.bPrint, str, sizeof(cg.bPrint) );
	cg.bPrintPriority = priority;	// NERVE - SMF

	// NERVE - SMF - turn spaces into newlines, if we've run over the linewidth
	len = strlen( cg.bPrint );
	for ( i = 0; i < len; i++ ) {

		// NOTE: subtract a few chars here so long words still get displayed properly
		if ( i % ( CP_LINEWIDTH - 20 ) == 0 && i > 0 )
			neednewline = qtrue;
		if ( cg.bPrint[i] == ' ' && neednewline ) {
			cg.bPrint[i] = '\n';
			neednewline = qfalse;
		}
	}
	// -NERVE - SMF

	cg.bPrintTime = cg.time + 2000;
	cg.bPrintY = y;
	cg.bPrintCharWidth = charWidth;

	// count the number of lines for centering
	cg.bPrintLines = 1;
	s = cg.bPrint;
	while( *s ) {
		if (*s == '\n')
			cg.bPrintLines++;
		s++;
	}
}

/*
===================
CG_DrawBCenterString
===================
*/
static void CG_DrawBCenterString( void ) {
	char	*start;
	int		l;
	int		x, y, w;
	float	*color;

	if ( !cg.bPrintTime ) {
		return;
	}

    const auto layout = CG_HudLayout(parazit::HudAnnouncement);
    const int duration = layout.custom() && layout.duration ? layout.duration : int(1000 * cg_centertime.value);
    color = CG_FadeColor(layout.custom() && layout.duration && cg.bPrintPriority > 0 ?
        cg.bPrintTime - 2000 : cg.bPrintTime, duration);
	if ( !color ) {
		cg.bPrintTime = 0;
		cg.bPrintPriority = 0;
		return;
	}

    if (!layout.enabled) return;
    if (layout.custom()) {
        CG_DrawHudTextBlock(layout, cg.bPrint, color[3], .25f);
        return;
    }
	trap_R_SetColor( color );

	start = cg.bPrint;

	y = cg.bPrintY;// - cg.bPrintLines * BIGCHAR_HEIGHT / 2;

	while ( 1 ) {
		char linebuffer[1024];

		for ( l = 0; l < CP_LINEWIDTH; l++ ) {			// NERVE - SMF - added CP_LINEWIDTH
			if ( !start[l] || start[l] == '\n' ) {
				break;
			}
			linebuffer[l] = start[l];
		}
		linebuffer[l] = 0;

		w = cg.bPrintCharWidth * CG_DrawStrlen( linebuffer );

		x = ( Ccg_WideX(SCREEN_WIDTH) - w ) / 2;

		CG_DrawStringExt( x, y, linebuffer, color, qfalse, qtrue, cg.bPrintCharWidth, (int)(cg.centerPrintCharWidth * 1.5), 0 );

		y += int(cg.bPrintCharWidth * 1.5);

		while ( *start && ( *start != '\n' ) ) {
			start++;
		}
		if ( !*start ) {
			break;
		}
		start++;
	}

	trap_R_SetColor( NULL );
}

/*
==============
CG_CenterPrint

Called for important messages that should stay in the center of the screen
for a few moments
==============
*/

void CG_CenterPrint( const char *str, int y, int charWidth ) {
	char	*s;
	int		i, len;						// NERVE - SMF
	qboolean neednewline = qfalse;		// NERVE - SMF
	int priority = 0;

	// NERVE - SMF - don't draw if this print message is less important
	if ( cg.centerPrintTime && priority < cg.centerPrintPriority )
		return;

	Q_strncpyz( cg.centerPrint, str, sizeof(cg.centerPrint) );
	cg.centerPrintHudCategory = parazit::HudCenterPrint;
	cg.centerPrintPriority = priority;	// NERVE - SMF

	// NERVE - SMF - turn spaces into newlines, if we've run over the linewidth
	len = strlen( cg.centerPrint );
	for ( i = 0; i < len; i++ ) {

		// NOTE: subtract a few chars here so long words still get displayed properly
		if ( i % ( CP_LINEWIDTH - 20 ) == 0 && i > 0 )
			neednewline = qtrue;
		if ( cg.centerPrint[i] == ' ' && neednewline ) {
			cg.centerPrint[i] = '\n';
			neednewline = qfalse;
		}
	}
	// -NERVE - SMF

	cg.centerPrintTime = cg.time;
	cg.centerPrintY = y;
	cg.centerPrintCharWidth = charWidth;

	// count the number of lines for centering
	cg.centerPrintLines = 1;
	s = cg.centerPrint;
	while( *s ) {
		if (*s == '\n')
			cg.centerPrintLines++;
		s++;
	}
}

// NERVE - SMF
/*
==============
CG_PriorityCenterPrint

Called for important messages that should stay in the center of the screen
for a few moments
==============
*/
void CG_PriorityCenterPrint( const char *str, int y, int charWidth, int priority, parazit::HudCategory category ) {
	char	*s;
	int		i, len;						// NERVE - SMF
	qboolean neednewline = qfalse;		// NERVE - SMF

	// NERVE - SMF - don't draw if this print message is less important
	if( cg.centerPrintTime && priority < cg.centerPrintPriority )
		return;

	Q_strncpyz( cg.centerPrint, str, sizeof(cg.centerPrint) );
	cg.centerPrintHudCategory = category;
	cg.centerPrintPriority = priority;	// NERVE - SMF

	// NERVE - SMF - turn spaces into newlines, if we've run over the linewidth
	len = strlen( cg.centerPrint );
	for ( i = 0; i < len; i++ ) {

		// NOTE: subtract a few chars here so long words still get displayed properly
		if ( i % ( CP_LINEWIDTH - 20 ) == 0 && i > 0 )
			neednewline = qtrue;
		if ( cg.centerPrint[i] == ' ' && neednewline ) {
			cg.centerPrint[i] = '\n';
			neednewline = qfalse;
		}
	}
	// -NERVE - SMF

	cg.centerPrintTime = cg.time + 2000;
	cg.centerPrintY = y;
	cg.centerPrintCharWidth = charWidth;

	// count the number of lines for centering
	cg.centerPrintLines = 1;
	s = cg.centerPrint;
	while( *s ) {
		if (*s == '\n')
			cg.centerPrintLines++;
		s++;
	}
}
// -NERVE - SMF

/*
===================
CG_DrawCenterString
===================
*/
static void CG_DrawCenterString( void ) {
	char	*start;
	int		l;
	int		x, y, w;
	float	*color;

	if ( !cg.centerPrintTime ) {
		return;
	}

    const auto layout = CG_HudLayout(cg.centerPrintHudCategory);
    const int duration = layout.custom() && layout.duration ? layout.duration : int(1000 * cg_centertime.value);
    color = CG_FadeColor(layout.custom() && layout.duration && cg.centerPrintPriority > 0 ?
        cg.centerPrintTime - 2000 : cg.centerPrintTime, duration);
	if ( !color ) {
		cg.centerPrintTime = 0;
		cg.centerPrintPriority = 0;
		return;
	}

    if (!layout.enabled) return;
    if (layout.custom()) {
        CG_DrawHudTextBlock(layout, cg.centerPrint, color[3], .25f);
        return;
    }
	trap_R_SetColor( color );

	start = cg.centerPrint;

	y = cg.centerPrintY - cg.centerPrintLines * BIGCHAR_HEIGHT / 2;

	while ( 1 ) {
		char linebuffer[1024];

		for ( l = 0; l < CP_LINEWIDTH; l++ ) {			// NERVE - SMF - added CP_LINEWIDTH
			if ( !start[l] || start[l] == '\n' ) {
				break;
			}
			linebuffer[l] = start[l];
		}
		linebuffer[l] = 0;

		w = cg.centerPrintCharWidth * CG_DrawStrlen( linebuffer );

		x = ( Ccg_WideX(SCREEN_WIDTH) - w ) / 2;

		CG_DrawStringExt( x, y, linebuffer, color, qfalse, qtrue, cg.centerPrintCharWidth, (int)(cg.centerPrintCharWidth * 1.5), 0 );

		y += int(cg.centerPrintCharWidth * 1.5);

		while ( *start && ( *start != '\n' ) ) {
			start++;
		}
		if ( !*start ) {
			break;
		}
		start++;
	}

	trap_R_SetColor( NULL );
}

/*
===================
CG_DrawArtilleryHint
===================
*/
bool CG_LocalArtilleryHintEligible() {
    if (!cg_artilleryHints.integer || !cg.snap || cg.demoPlayback ||
        cg.mvTotalClients > 0 || cg.showGameView || cg.cameraMode) return false;
    const playerState_t &ps = cg.snap->ps;
    return ps.clientNum == cg.clientNum && ps.pm_type == PM_NORMAL &&
        ps.stats[STAT_HEALTH] > 0 && !(ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) &&
        (ps.persistant[PERS_TEAM] == TEAM_AXIS || ps.persistant[PERS_TEAM] == TEAM_ALLIES);
}

static void CG_DrawArtilleryHint( void ) {
	vec4_t hintColor;
	int iconSize = 32;
	int x, y, w;
	const char *text = "friendly artillery area";

	if (!CG_LocalArtilleryHintEligible() ||
        !parazit::ArtilleryWarningVisible(cg.artilleryHintActive, cg.time, cg.artilleryHintTime)) {
        cg.artilleryHintActive = false;
		return;
	}

    if (cg_parazitArtilleryAlert.integer) {
        // Only the existing private friendly-zone signal, not enemy positions
        // or an invented countdown. Place a high contrast banner at the hint.
        const char *label = CG_TranslateString("WARNING: FRIENDLY ARTILLERY");
        const int labelWidth = CG_DrawStrlen(label) * SMALLCHAR_WIDTH;
        const float center = Ccg_WideX(SCREEN_WIDTH) / 2.f;
        const float panelWidth = labelWidth + 18.f + 28.f;
        const float top = SCREEN_HEIGHT * .80f - 32.f;
        vec4_t bg = {.09f, .07f, .025f, .86f};
        vec4_t accent = {1.f, .77f, .23f, 1.f};
        CG_FillRect(center - panelWidth / 2.f, top, panelWidth, 32, bg);
        CG_FillRect(center - panelWidth / 2.f, top, 3, 32, accent);
        trap_R_SetColor(accent);
        CG_DrawPic(center - panelWidth / 2.f + 5, top + 4, 24, 24, cgs.media.artilleryHintShader);
        trap_R_SetColor(nullptr);
        CG_DrawSmallStringColor(static_cast<int>(center - panelWidth / 2.f + 33),
            static_cast<int>(top + (32 - SMALLCHAR_HEIGHT) / 2), label, accent);
        return;
    }

	// yellow with slight transparency
	hintColor[0] = 1.0f;
	hintColor[1] = 1.0f;
	hintColor[2] = 0.0f;
	hintColor[3] = 0.7f;

	trap_R_SetColor( hintColor );

	// draw icon centered on screen
	x = ( Ccg_WideX(SCREEN_WIDTH) - iconSize ) / 2;
	y = int(SCREEN_HEIGHT - (SCREEN_HEIGHT * 0.20f)) - iconSize;
	CG_DrawPic( x, y, iconSize, iconSize, cgs.media.artilleryHintShader );

	// draw text below icon
	w = CG_DrawStrlen( text ) * TINYCHAR_WIDTH;
	x = ( Ccg_WideX(SCREEN_WIDTH) - w ) / 2;
	y += iconSize + 2;
	CG_DrawStringExt( x, y, text, hintColor, qfalse, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );

	trap_R_SetColor( NULL );
}



/*
================================================================================

CROSSHAIRS

================================================================================
*/

/*
==============
CG_DrawWeapReticle
==============
*/
static void CG_DrawWeapReticle(bool enfield = false) {
	vec4_t	color = {0, 0, 0, 1};
	qboolean fg, garand, k43;

	// DHM - Nerve :: So that we will draw reticle
	if ( (cg.snap->ps.pm_flags & PMF_FOLLOW) || cg.demoPlayback ) {
		garand = (qboolean)(cg.snap->ps.weapon == WP_GARAND_SCOPE);
		k43 = (qboolean)(cg.snap->ps.weapon == WP_K43_SCOPE);
		fg = (qboolean)(cg.snap->ps.weapon == WP_FG42SCOPE);
	} else {
		fg = (qboolean)(cg.weaponSelect == WP_FG42SCOPE);
		garand = (qboolean)(cg.weaponSelect == WP_GARAND_SCOPE);
		k43 = (qboolean)(cg.weaponSelect == WP_K43_SCOPE);
	}

	if(fg) {
		// ETLegacy widescreen scope: 80 is the 4:3 side margin (480/2 = 240, (640-480)/2 = 80)
		// wideXoffset adds extra for widescreen. 560 = SCREEN_WIDTH - 80.
		float sideMargin = 80 + cgs.wideXoffset;
		float rightEdge = (SCREEN_WIDTH - 80) + cgs.wideXoffset;

		// sides
		CG_FillRect (0, 0, sideMargin, 480, color);
		CG_FillRect (rightEdge, 0, sideMargin, 480, color);

		// center
		if(cgs.media.reticleShaderSimple)
			CG_DrawPic( sideMargin, 0, 480, 480, cgs.media.reticleShaderSimple );

/*		if(cgs.media.reticleShaderSimpleQ) {
			trap_R_DrawStretchPic( x,	0, w, h, 0, 0, 1, 1, cgs.media.reticleShaderSimpleQ );	// tl
			trap_R_DrawStretchPic( x+w, 0, w, h, 1, 0, 0, 1, cgs.media.reticleShaderSimpleQ );	// tr
			trap_R_DrawStretchPic( x,	h, w, h, 0, 1, 1, 0, cgs.media.reticleShaderSimpleQ );	// bl
			trap_R_DrawStretchPic( x+w, h, w, h, 1, 1, 0, 0, cgs.media.reticleShaderSimpleQ );	// br
		}*/

		// hairs
		// 84
		// 234
		// 407
		CG_FillRect (sideMargin + 4, SCREEN_HEIGHT/2 - 1, 150, 3, color);	// left
		CG_FillRect (sideMargin + 4 + 150, SCREEN_HEIGHT/2, 173, 1, color);	// horiz center
		CG_FillRect (rightEdge - 3 - 150, SCREEN_HEIGHT/2 - 1, 150, 3, color);	// right

		CG_FillRect (320 + cgs.wideXoffset - 1, 2,   3, 151, color);	// top center top
		CG_FillRect (320 + cgs.wideXoffset, 153, 1, 114, color);	// top center bot

		CG_FillRect (320 + cgs.wideXoffset, 241, 1, 87, color);	// bot center top
		CG_FillRect (320 + cgs.wideXoffset - 1, 327, 3, 151, color);	// bot center bot
	} else if(garand || k43 || enfield) {
		// ETLegacy widescreen scope
		float sideMargin = 80 + cgs.wideXoffset;
		float rightEdge = (SCREEN_WIDTH - 80) + cgs.wideXoffset;

		// sides
		CG_FillRect (0, 0, sideMargin, 480, color);
		CG_FillRect (rightEdge, 0, sideMargin, 480, color);

		// center
		if(cgs.media.reticleShaderSimple)
			CG_DrawPic( sideMargin, 0, 480, 480, cgs.media.reticleShaderSimple );

		// hairs
		CG_FillRect (sideMargin + 4, SCREEN_HEIGHT/2 - 1, 177, 2, color);	// left
		CG_FillRect (320 + cgs.wideXoffset, SCREEN_HEIGHT/2 + 2, 1, 58, color);	// center top
		CG_FillRect (320 + cgs.wideXoffset - 1, SCREEN_HEIGHT/2 + 60, 2, 178, color);	// center bot
		CG_FillRect (rightEdge - 3 - 177, SCREEN_HEIGHT/2 - 1, 177, 2, color);	// right
	/*
	} else if (k43) {
		// sides
		CG_FillRect (0, 0, 80, 480, color);
		CG_FillRect (560, 0, 80, 480, color);

		// center
		if(cgs.media.reticleShaderSimple)
			CG_DrawPic( 80, 0, 480, 480, cgs.media.reticleShaderSimple );

		// hairs
		CG_FillRect (84, 239, 177, 2, color);	// left
		CG_FillRect (320, 242, 1, 58, color);	// center top
		CG_FillRect (319, 300, 2, 178, color);	// center bot
		CG_FillRect (380, 239, 177, 2, color);	// right
	*/
	}
}

/*
==============
CG_DrawMortarReticle
==============
*/
static void CG_DrawMortarReticle( void ) {
	vec4_t	color = { 1.f, 1.f, 1.f, .5f };
	vec4_t	color_back = { 0.f, 0.f, 0.f, .25f };
	vec4_t	color_extends = { .77f, .73f, .1f, 1.f };
	vec4_t	color_lastfire = { .77f, .1f, .1f, 1.f };
	//vec4_t	color_firerequest = { .23f, 1.f, .23f, 1.f };
	vec4_t	color_firerequest = { 1.f, 1.f, 1.f, 1.f };
	float	offset, localOffset;
	int		i, min, majorOffset, val, printval, fadeTime;
	char	*s;
	float	angle, angleMin, angleMax;
	qboolean hasRightTarget, hasLeftTarget;

	// Background
	CG_FillRect( cgs.wideXoffset + 136, 236, 154, 38, color_back );
	CG_FillRect( cgs.wideXoffset + 290, 160, 60, 208, color_back );
	CG_FillRect( cgs.wideXoffset + 350, 236, 154, 38, color_back );

	// Horizontal bar

	// bottom
	CG_FillRect( cgs.wideXoffset + 140, 264, 150, 1, color);	// left
	CG_FillRect( cgs.wideXoffset + 350, 264, 150, 1, color);	// right

	// 10 units - 5 degrees
	// total of 360 units
	// nothing displayed between 150 and 210 units
	// 360 / 10 = 36 bits, means 36 * 5 = 180 degrees
	// that means left is cg.predictedPlayerState.viewangles[YAW] - .5f * 180
	angle = 360 - AngleNormalize360(cg.predictedPlayerState.viewangles[YAW] - 90.f);

	offset = (5.f / 65536) * ((int)(angle * (65536 / 5.f)) & 65535);
	min = (int)(AngleNormalize360(angle - .5f * 180) / 15.f) * 15;
	majorOffset = ((int)AngleNormalize360(angle - .5f * 180) % 15) / 5;

	for( val = i = 0; i < 36; i++ ) {
		localOffset = i * 10.f + (offset * 2.f);

		if( localOffset >= 150 && localOffset <= 210 ) {
			if( i % 3 == majorOffset)
				val++;
			continue;
		}

		if( i % 3 == majorOffset) {
			printval = min - val * 15 + 180;
			
			// rain - old tertiary abuse was nasty and had undefined result
			if (printval < 0)
				printval += 360;
			else if (printval >= 360)
				printval -= 360;

			s = va( "%i", printval );
			//CG_Text_Paint_Ext( 140 + localOffset - .5f * CG_Text_Width_Ext( s, .15f, 0, &cgs.media.limboFont1 ), 244, .15f, .15f, color, s, 0, 0, 0, &cgs.media.limboFont1 );
			//CG_FillRect( 140 + localOffset, 248, 1, 16, color);
			CG_Text_Paint_Ext( cgs.wideXoffset + 500 - localOffset - .5f * CG_Text_Width_Ext( s, .15f, 0, &cgs.media.limboFont1 ), 244, .15f, .15f, color, s, 0, 0, 0, &cgs.media.limboFont1 );
			CG_FillRect( cgs.wideXoffset + 500 - localOffset, 248, 1, 16, color);
			val++;
		} else {
			//CG_FillRect( 140 + localOffset, 256, 1, 8, color);
			CG_FillRect( cgs.wideXoffset + 500 - localOffset, 256, 1, 8, color);			
		}
	}

	// the extremes
	// 30 degrees plus a 15 degree border
	angleMin = AngleNormalize360(360 - (cg.pmext.mountedWeaponAngles[YAW] - 90.f) - (30.f + 15.f));
	angleMax = AngleNormalize360(360 - (cg.pmext.mountedWeaponAngles[YAW] - 90.f) + (30.f + 15.f));

	// right
	localOffset = (AngleNormalize360(angle - angleMin) / 5.f ) * 10.f;
	//CG_FillRect( 320 + localOffset, 252, 2, 18, color_extends);
	CG_FillRect( cgs.wideXoffset + 320 - localOffset, 252, 2, 18, color_extends);

	// left
	localOffset = (AngleNormalize360(angleMax - angle) / 5.f ) * 10.f;
	//CG_FillRect( 320 - localOffset, 252, 2, 18, color_extends);
	CG_FillRect( cgs.wideXoffset + 320 + localOffset, 252, 2, 18, color_extends);

	// last fire pos
	fadeTime = 0;
	if( cg.lastFiredWeapon == WP_MORTAR_SET && cg.mortarImpactTime >= -1 ) {
		fadeTime = cg.time - (cg.predictedPlayerEntity.muzzleFlashTime + 5000);

		if( fadeTime < 3000 ) {
			float lastfireAngle;

			if( fadeTime > 0 ) {
				color_lastfire[3] = 1.f - (fadeTime/3000.f);
			}

			lastfireAngle = AngleNormalize360(360 - (cg.mortarFireAngles[YAW] - 90.f));

			localOffset = ( ( AngleSubtract( angle, lastfireAngle ) ) / 5.f ) * 10.f;
			//CG_FillRect( 320 + localOffset, 252, 2, 18, color_lastfire);
			CG_FillRect( cgs.wideXoffset + 320 - localOffset, 252, 2, 18, color_lastfire);
		}
	}

	// mortar attack requests
	hasRightTarget = hasLeftTarget = qfalse;
	for( i = 0; i < MAX_CLIENTS; i++ ) {
		int requestFadeTime = cg.time - (cg.artilleryRequestTime[i] + 25000);

		if( requestFadeTime < 5000 ) {
			vec3_t dir;
			float yaw;
			float attackRequestAngle;

			VectorSubtract( cg.artilleryRequestPos[i], cg.predictedPlayerEntity.lerpOrigin, dir );

			// ripped this out of vectoangles
			if( dir[1] == 0 && dir[0] == 0 ) {
				yaw = 0;
			} else {
				if( dir[0] ) {
					yaw = ( atan2 ( dir[1], dir[0] ) * 180 / M_PI );
				}
				else if ( dir[1] > 0 ) {
					yaw = 90;
				}
				else {
					yaw = 270;
				}
				if ( yaw < 0 ) {
					yaw += 360;
				}
			}

			if( requestFadeTime > 0 ) {
				color_firerequest[3] = 1.f - (requestFadeTime/5000.f);
			}

			attackRequestAngle = AngleNormalize360(360 - (yaw - 90.f));

			yaw = AngleSubtract( attackRequestAngle, angleMin );

			if( yaw < 0 ) {
				if( !hasLeftTarget ) {
					//CG_FillRect( 136 + 2, 236 + 38 - 6, 4, 4, color_firerequest );

					trap_R_SetColor( color_firerequest );
					CG_DrawPic( cgs.wideXoffset + 136 + 2, 236 + 38 - 10 + 1, 8, 8, cgs.media.ccMortarTargetArrow );
					trap_R_SetColor( NULL );

					hasLeftTarget = qtrue;
				}
			} else if( yaw > 90 ) {
				if( !hasRightTarget ) {
					//CG_FillRect( 350 + 154 - 6, 236 + 38 - 6, 4, 4, color_firerequest );

					trap_R_SetColor( color_firerequest );
					CG_DrawPic( cgs.wideXoffset + 350 + 154 - 10, 236 + 38 - 10 + 1, -8, 8, cgs.media.ccMortarTargetArrow );
					trap_R_SetColor( NULL );

					hasRightTarget = qtrue;
				}
			} else {
				localOffset = ( ( AngleSubtract( angle, attackRequestAngle ) ) / 5.f ) * 10.f;
				//CG_FillRect( 320 + localOffset - 3, 264 - 3, 6, 6, color_firerequest );

				trap_R_SetColor( color_firerequest );
 				//CG_DrawPic( 320 + localOffset - 8, 264 - 8, 16, 16, cgs.media.ccMortarTarget );
				CG_DrawPic( cgs.wideXoffset + 320 - localOffset - 8, 264 - 8, 16, 16, cgs.media.ccMortarTarget );
				trap_R_SetColor( NULL );
			}
		}
	}

 	/*s = va( "%.2f (%i / %i)",AngleNormalize360(angle - .5f * 180), majorOffset, min );
	CG_Text_Paint( 140, 224, .25f, color, s, 0, 0, 0 );
	s = va( "%.2f",AngleNormalize360(angle) );
	CG_Text_Paint( 320 - .5f * CG_Text_Width( s, .25f, 0), 224, .25f, color, s, 0, 0, 0 );
	s = va( "%.2f", AngleNormalize360(angle + .5f * 180) );
	CG_Text_Paint( 500 - CG_Text_Width( s, .25f, 0 ), 224, .25f, color, s, 0, 0, 0 );*/

	// Vertical bar

	// sides
	CG_FillRect( cgs.wideXoffset + 295, 164, 1, 200, color);	// left
	CG_FillRect( cgs.wideXoffset + 345, 164, 1, 200, color);	// right

	// 10 units - 2.5 degrees
	// total of 200 units
	// 200 / 10 = 20 bits, means 20 * 2.5 = 50 degrees
	// that means left is cg.predictedPlayerState.viewangles[PITCH] - .5f * 50
	angle = AngleNormalize180(360 - (cg.predictedPlayerState.viewangles[PITCH] - 60));

	offset = (2.5f / 65536) * ((int)(angle * (65536 / 2.5f)) & 65535);
	min = int(floor((angle + .5f * 50) / 10.f) * 10);
	majorOffset = ((int)((angle + .5f * 50) * 10.f) % 100) / 25;

	for( val = i = 0; i < 20; i++ ) {
		localOffset = i * 10.f + (offset * 4.f);

		/*if( localOffset >= 150 && localOffset <= 210 ) {
			if( i % 3 == majorOffset)
				val++;
			continue;
		}*/

		if( i % 4 == majorOffset ) {
			printval = min - val * 10;
			
			// rain - old tertiary abuse was nasty and had undefined result
			if (printval <= -180)
				printval += 360;
			else if (printval >= 180)
				printval -= 180;

			s = va( "%i", printval );
			CG_Text_Paint_Ext( cgs.wideXoffset + 320 - .5f * CG_Text_Width_Ext( s, .15f, 0, &cgs.media.limboFont1 ), 164 + localOffset + .5f * CG_Text_Height_Ext( s, .15f, 0, &cgs.media.limboFont1 ), .15f, .15f, color, s, 0, 0, 0, &cgs.media.limboFont1 );
			CG_FillRect( cgs.wideXoffset + 295 + 1, 164 + localOffset, 12, 1, color);
			CG_FillRect( cgs.wideXoffset + 345 - 12, 164 + localOffset, 12, 1, color);
			val++;
		} else {
			CG_FillRect( cgs.wideXoffset + 295 + 1, 164 + localOffset, 8, 1, color);
			CG_FillRect( cgs.wideXoffset + 345 - 8, 164 + localOffset, 8, 1, color);
		}
	}

	// the extremes
	// 30 degrees up
	// 20 degrees down
	angleMin = AngleNormalize180(360 - (cg.pmext.mountedWeaponAngles[PITCH] - 60)) - 20.f;
	angleMax = AngleNormalize180(360 - (cg.pmext.mountedWeaponAngles[PITCH] - 60)) + 30.f;

	// top
	localOffset = angleMax - angle;
	if( localOffset < 0 )
		localOffset = 0;
	localOffset = (AngleNormalize360(localOffset) / 2.5f ) * 10.f;
	if( localOffset < 100 ) {
		CG_FillRect( cgs.wideXoffset + 295 - 2, 264 - localOffset, 6, 2, color_extends);
		CG_FillRect( cgs.wideXoffset + 345 - 4 + 1, 264 - localOffset, 6, 2, color_extends);
	}

	// bottom
	localOffset = angle - angleMin;
	if( localOffset < 0 )
		localOffset = 0;
	localOffset = (AngleNormalize360(localOffset) / 2.5f ) * 10.f;
	if( localOffset < 100 ) {
		CG_FillRect( cgs.wideXoffset + 295 - 2, 264 + localOffset, 6, 2, color_extends);
		CG_FillRect( cgs.wideXoffset + 345 - 4 + 1, 264 + localOffset, 6, 2, color_extends);
	}

	// last fire pos
	if( cg.lastFiredWeapon == WP_MORTAR_SET && cg.mortarImpactTime >= -1 ) {
		if( fadeTime < 3000 ) {
			float lastfireAngle;

			lastfireAngle = AngleNormalize180(360 - (cg.mortarFireAngles[PITCH] - 60));

			if( lastfireAngle > angle ) {
				localOffset = lastfireAngle - angle;
				if( localOffset < 0 )
					localOffset = 0;
				localOffset = (AngleNormalize360(localOffset) / 2.5f ) * 10.f;
				if( localOffset < 100 ) {
					CG_FillRect( cgs.wideXoffset + 295 - 2, 264 - localOffset, 6, 2, color_lastfire);
					CG_FillRect( cgs.wideXoffset + 345 - 4 + 1, 264 - localOffset, 6, 2, color_lastfire);
				}
			} else {
				localOffset = angle - lastfireAngle;
				if( localOffset < 0 )
					localOffset = 0;
				localOffset = (AngleNormalize360(localOffset) / 2.5f ) * 10.f;
				if( localOffset < 100 ) {
					CG_FillRect( cgs.wideXoffset + 295 - 2, 264 + localOffset, 6, 2, color_lastfire);
					CG_FillRect( cgs.wideXoffset + 345 - 4 + 1, 264 + localOffset, 6, 2, color_lastfire);
				}
			}
		}
	}
 
	/*s = va( "%.2f (%i / %i)", angle + .5f * 50, majorOffset, min );
	CG_Text_Paint( 348, 164, .25f, color, s, 0, 0, 0 );
	s = va( "%.2f",angle );
	CG_Text_Paint( 348, 264, .25f, color, s, 0, 0, 0 );
	s = va( "%.2f", angle - .5f * 50 );
	CG_Text_Paint( 348, 364, .25f, color, s, 0, 0, 0 );*/
}

/*
==============
CG_DrawBinocReticle
==============
*/
static void CG_DrawBinocReticle(void) {
	// an alternative.  This gives nice sharp lines at the expense of a few extra polys
	vec4_t	color;
	color[0] = color[1] = color[2] = 0;
	color[3] = 1;

	if(cgs.media.binocShaderSimple)
		CG_DrawPic( 0, 0, Ccg_WideX(SCREEN_WIDTH), SCREEN_HEIGHT, cgs.media.binocShaderSimple );

	CG_FillRect (cgs.wideXoffset + 146, 239, 348, 1, color);

	CG_FillRect (cgs.wideXoffset + 188, 234, 1, 13, color);	// ll
	CG_FillRect (cgs.wideXoffset + 234, 226, 1, 29, color);	// l
	CG_FillRect (cgs.wideXoffset + 274, 234, 1, 13, color);	// lr
	CG_FillRect (cgs.wideXoffset + 320, 213, 1, 55, color);	// center
	CG_FillRect (cgs.wideXoffset + 360, 234, 1, 13, color);	// rl
	CG_FillRect (cgs.wideXoffset + 406, 226, 1, 29, color);	// r
	CG_FillRect (cgs.wideXoffset + 452, 234, 1, 13, color);	// rr
}

void CG_FinishWeaponChange(int lastweap, int newweap); // JPW NERVE


/*
=================
CG_DrawCrosshair
=================
*/
// ---------------------------------------------------------------------------
// PARAZIT-Mod 4.2.0: Interactive HUD editor and Advanced Crosshair Editor.
// All coordinates are 640x480 virtual HUD units; state lives in cg.parazitEditor.
// ---------------------------------------------------------------------------
static void CG_FillRectRGBA(float x, float y, float w, float h, float r, float g, float b, float a) {
    vec4_t c = {r, g, b, a}; CG_FillRect(x, y, w, h, c);
}
static const char* const kHudEditorCvars[7] = {
    "cg_hudKillFeedLayout", "cg_hudObjectiveLayout", "cg_hudCenterPrintLayout",
    "cg_hudGameNotificationLayout", "cg_hudChatLayout", "cg_hudAnnouncementLayout",
    "cg_hudPersonalKillLayout"
};
static const char* const kHudEditorNames[8] = {
    "Kill feed / obituary", "Objective messages", "Center print", "Game notifications",
    "Chat", "Announcements", "Personal kill feed", "Weapon stats HUD"
};
static const float kHudEditorDefaultX[8] = { 4.f, 50.f, 50.f, 50.f, 4.f, 50.f, 78.f, 4.f };
static const float kHudEditorDefaultY[8] = { 28.f, 8.f, 46.f, 20.f, 72.f, 32.f, 64.f, 62.f };

static parazit::HudLayout CG_EditorReadLayout(int element) {
    parazit::HudLayout l{};
    if (element < 0 || element >= 7) return l;
    char raw[MAX_STRING_CHARS] = {};
    trap_Cvar_VariableStringBuffer(kHudEditorCvars[element], raw, sizeof(raw));
    if (!parazit::ParseHudLayout(raw, l)) l = parazit::HudLayout{};
    return l;
}
static parazit::HudLayout CG_EditorReadEditableLayout(int element) {
    auto l = CG_EditorReadLayout(element);
    if (!l.custom() && element >= 0 && element < 7) {
        l = parazit::HudLayout{};
        l.position = 10;
        l.x = static_cast<int>(std::lround(kHudEditorDefaultX[element]));
        l.y = static_cast<int>(std::lround(kHudEditorDefaultY[element]));
    }
    return l;
}
static void CG_EditorWriteLayout(int element, parazit::HudLayout l) {
    if (element < 0 || element >= 7) return;
    l.position = 10;
    l = parazit::NormalizeHudLayout(l);
    char out[128];
    Com_sprintf(out, sizeof(out), "%d %d %d %d %d %d %d %d %d %d",
        l.position, l.x, l.y, l.scale, l.opacity, l.duration, l.maxLines, l.spacing, l.alignment, l.enabled);
    trap_Cvar_Set(kHudEditorCvars[element], out);
}
static void CG_EditorGetAnchor(int element, float& xPct, float& yPct) {
    if (element == 7) {
        xPct = (std::clamp)(cg_parazitWeaponStatsHUDX.integer, 0, 100);
        yPct = (std::clamp)(cg_parazitWeaponStatsHUDY.integer, 0, 100);
        return;
    }
    const auto l = CG_EditorReadLayout(element);
    if (l.custom()) { xPct = static_cast<float>(l.x); yPct = static_cast<float>(l.y); }
    else { xPct = kHudEditorDefaultX[element]; yPct = kHudEditorDefaultY[element]; }
}
static void CG_EditorSetAnchor(int element, float xPct, float yPct) {
    xPct = (std::clamp)(roundf(xPct / 5.f) * 5.f, 0.f, 100.f);
    yPct = (std::clamp)(roundf(yPct / 5.f) * 5.f, 0.f, 100.f);
    if (element == 7) {
        trap_Cvar_Set("cg_parazitWeaponStatsHUDX", va("%d", static_cast<int>(xPct)));
        trap_Cvar_Set("cg_parazitWeaponStatsHUDY", va("%d", static_cast<int>(yPct)));
        return;
    }
    auto l = CG_EditorReadEditableLayout(element);
    l.position = 10;
    l.x = static_cast<int>(xPct); l.y = static_cast<int>(yPct);
    CG_EditorWriteLayout(element, l);
}
static int CG_EditorScaleMin(int element) { return element == 7 ? 50 : 25; }
static void CG_EditorGetProps(int element, int& scale, int& opacity, int& alignment, int& enabled) {
    if (element == 7) {
        scale = (std::clamp)(static_cast<int>(std::lround(cg_parazitWeaponStatsHUDScale.value * 100.f)), 50, 200);
        opacity = (std::clamp)(cg_parazitWeaponStatsHUDOpacity.integer, 0, 100);
        alignment = (std::clamp)(cg_parazitWeaponStatsHUDAlign.integer, 0, 3);
        enabled = cg_parazitWeaponStatsHUD.integer ? 1 : 0;
        return;
    }
    const auto l = CG_EditorReadEditableLayout(element);
    scale = (std::clamp)(l.scale, 25, 200);
    opacity = (std::clamp)(l.opacity, 0, 100);
    alignment = (std::clamp)(l.alignment, 0, 3);
    enabled = l.enabled ? 1 : 0;
}
static void CG_EditorApplyProps(int element, int scale, int opacity, int alignment, int enabled) {
    const int smin = CG_EditorScaleMin(element);
    scale = (std::clamp)(scale, smin, 200);
    opacity = (std::clamp)(opacity, 0, 100);
    alignment = (std::clamp)(alignment, 0, 3);
    if (element == 7) {
        trap_Cvar_Set("cg_parazitWeaponStatsHUDScale", va("%.2f", scale / 100.f));
        trap_Cvar_Set("cg_parazitWeaponStatsHUDOpacity", va("%d", opacity));
        trap_Cvar_Set("cg_parazitWeaponStatsHUDAlign", va("%d", alignment));
        trap_Cvar_Set("cg_parazitWeaponStatsHUD", enabled ? "1" : "0");
        return;
    }
    auto l = CG_EditorReadEditableLayout(element);
    l.position = 10;
    l.scale = scale; l.opacity = opacity; l.alignment = alignment; l.enabled = enabled ? 1 : 0;
    CG_EditorWriteLayout(element, l);
}
static void CG_EditorResetAnchor(int element) {
    if (element == 7) {
        trap_Cvar_Set("cg_parazitWeaponStatsHUDX", "4");
        trap_Cvar_Set("cg_parazitWeaponStatsHUDY", "62");
        trap_Cvar_Set("cg_parazitWeaponStatsHUDScale", "1.0");
        trap_Cvar_Set("cg_parazitWeaponStatsHUDOpacity", "85");
        trap_Cvar_Set("cg_parazitWeaponStatsHUDAlign", "0");
        trap_Cvar_Set("cg_parazitWeaponStatsHUD", "0");
        return;
    }
    if (element >= 0 && element < 7) trap_Cvar_Set(kHudEditorCvars[element], "");
}
static void CG_EditorResetAll(void) {
    for (int i = 0; i < 8; ++i) CG_EditorResetAnchor(i);
}
static const char* CG_HudEditorSample(int element) {
    switch (element) {
        case 0: return "Kill feed: Enemy was killed by Ally's MP40";
        case 1: return "Objective: Allies captured Forward Bunker";
        case 2: return "Center print: You are wounded - waiting for a medic";
        case 3: return "Notification: +10 XP";
        case 4: return "Chat: [Allies] Player: Cover me!";
        case 5: return "Announcement: Axis captured the Depot Yard";
        case 6: return "Personal: You killed Enemy (HEADSHOT)";
        case 7: return "MP40 | Bronze 10% | K 3 | Acc 42% | HS 1";
        default: return "";
    }
}
static const char* CG_HudEditorAlignName(int alignment) {
    switch ((std::clamp)(alignment, 0, 3)) {
        case 1: return "LEFT";
        case 2: return "CENTER";
        case 3: return "RIGHT";
        default: return "AUTO";
    }
}
static void CG_EditorCycleAlignment(int element) {
    int scale = 0, opacity = 0, alignment = 0, enabled = 0;
    CG_EditorGetProps(element, scale, opacity, alignment, enabled);
    CG_EditorApplyProps(element, scale, opacity, (alignment + 1) % 4, enabled);
}
static void CG_EditorToggleVisible(int element) {
    int scale = 0, opacity = 0, alignment = 0, enabled = 0;
    CG_EditorGetProps(element, scale, opacity, alignment, enabled);
    CG_EditorApplyProps(element, scale, opacity, alignment, enabled ? 0 : 1);
}
static void CG_HudEditorButtonRect(int id, float& x, float& y, float& w, float& h) {
    switch (id) {
        case 0: x = 52.f;  y = 388.f; w = 20.f;  h = 16.f; return;
        case 1: x = 112.f; y = 388.f; w = 20.f;  h = 16.f; return;
        case 2: x = 196.f; y = 388.f; w = 20.f;  h = 16.f; return;
        case 3: x = 254.f; y = 388.f; w = 20.f;  h = 16.f; return;
        case 4: x = 284.f; y = 388.f; w = 90.f;  h = 16.f; return;
        case 5: x = 380.f; y = 388.f; w = 92.f;  h = 16.f; return;
        case 6: x = 478.f; y = 388.f; w = 76.f;  h = 16.f; return;
        case 7: x = 10.f;  y = 410.f; w = 140.f; h = 18.f; return;
        case 8: x = 560.f; y = 388.f; w = 76.f;  h = 16.f; return;
        default: x = y = w = h = 0.f; return;
    }
}
static bool CG_HudEditorButtonAt(float cx, float cy, int& id) {
    for (int i = 0; i <= 8; ++i) {
        float x, y, w, h; CG_HudEditorButtonRect(i, x, y, w, h);
        if (cx >= x && cx <= x + w && cy >= y && cy <= y + h) { id = i; return true; }
    }
    return false;
}
static void CG_HudEditorApplyButton(int id, int selected) {
    int scale = 0, opacity = 0, alignment = 0, enabled = 0;
    CG_EditorGetProps(selected, scale, opacity, alignment, enabled);
    switch (id) {
        case 0: CG_EditorApplyProps(selected, scale - 10, opacity, alignment, enabled); break;
        case 1: CG_EditorApplyProps(selected, scale + 10, opacity, alignment, enabled); break;
        case 2: CG_EditorApplyProps(selected, scale, opacity - 10, alignment, enabled); break;
        case 3: CG_EditorApplyProps(selected, scale, opacity + 10, alignment, enabled); break;
        case 4: CG_EditorCycleAlignment(selected); break;
        case 5: CG_EditorToggleVisible(selected); break;
        case 6: CG_EditorResetAll(); break;
        case 7: CG_EditorResetAnchor(selected); break;
        case 8: CG_ParazitHudEditorToggle(false); break;
        default: break;
    }
}
void CG_ParazitHudEditorToggle(bool enable) {
    trap_Cvar_Set("cg_parazitHudEditor", enable ? "1" : "0");
    if (enable) {
        if (cg_parazitCrosshairEditor.integer) {
            trap_Cvar_Set("cg_parazitCrosshairEditor", "0");
            cg.parazitEditor.crosshairDrag = -1;
            cg.parazitEditor.crosshairDown = false;
        }
        CG_EventHandling(CGAME_EVENT_HUDEDITOR, qfalse);
        cg.parazitEditor.hudSelected = 0;
        cg.parazitEditor.hudDragging = false;
        cgs.cursorX = static_cast<int>(Ccg_WideX(320.f)); cgs.cursorY = 240;
        trap_Cvar_Set("cl_bypassMouseInput", "0");
    } else {
        cg.parazitEditor.hudDragging = false;
        if (cgs.eventHandling == CGAME_EVENT_HUDEDITOR) CG_EventHandling(CGAME_EVENT_NONE, qfalse);
    }
}
void CG_ParazitHudEditorMouseMove(int, int) {
    if (cgs.eventHandling != CGAME_EVENT_HUDEDITOR || !cg.parazitEditor.hudDragging) return;
    const int selected = (std::clamp)(cg.parazitEditor.hudSelected, 0, 7);
    const float cursorX = static_cast<float>(cgs.cursorX) * 640.f / Ccg_WideX(640);
    const float cursorY = static_cast<float>(cgs.cursorY);
    const float anchorX = (cursorX + cg.parazitEditor.hudDragDX) * 100.f / 640.f;
    const float anchorY = (cursorY + cg.parazitEditor.hudDragDY) * 100.f / 480.f;
    CG_EditorSetAnchor(selected, anchorX, anchorY);
}
void CG_ParazitHudEditorKey(int key, qboolean down) {
    if (cgs.eventHandling != CGAME_EVENT_HUDEDITOR) return;
    if (key == K_ESCAPE && down) { CG_ParazitHudEditorToggle(false); return; }
    if (key == K_F11 && down) { trap_SendConsoleCommand("screenshot\n"); return; }
    const int selected = (std::clamp)(cg.parazitEditor.hudSelected, 0, 7);
    if (key == K_TAB && down) {
        cg.parazitEditor.hudSelected = (cg.parazitEditor.hudSelected + 1) % 8;
        cg.parazitEditor.hudDragging = false;
        return;
    }
    if (key == 'r' || key == 'R') {
        if (down) CG_EditorResetAnchor(selected);
        return;
    }
    if (key == 'x' || key == 'X') {
        if (down) CG_EditorResetAll();
        return;
    }
    if (key == 'a' || key == 'A') {
        if (down) CG_EditorCycleAlignment(selected);
        return;
    }
    if (key == 'v' || key == 'V') {
        if (down) CG_EditorToggleVisible(selected);
        return;
    }
    if (key == '[' || key == ']') {
        if (down) {
            int scale = 0, opacity = 0, alignment = 0, enabled = 0;
            CG_EditorGetProps(selected, scale, opacity, alignment, enabled);
            CG_EditorApplyProps(selected, scale + (key == ']' ? 10 : -10), opacity, alignment, enabled);
        }
        return;
    }
    if (key == '-' || key == '=') {
        if (down) {
            int scale = 0, opacity = 0, alignment = 0, enabled = 0;
            CG_EditorGetProps(selected, scale, opacity, alignment, enabled);
            CG_EditorApplyProps(selected, scale, opacity + (key == '=' ? 10 : -10), alignment, enabled);
        }
        return;
    }
    if (key == K_MOUSE1) {
        if (down) {
            const float cursorX = static_cast<float>(cgs.cursorX) * 640.f / Ccg_WideX(640);
            const float cursorY = static_cast<float>(cgs.cursorY);
            int button = -1;
            if (CG_HudEditorButtonAt(cursorX, cursorY, button)) {
                cg.parazitEditor.hudDragging = false;
                CG_HudEditorApplyButton(button, selected);
                return;
            }
            if (cursorY >= 382.f) return; // control panel owns clicks over this strip
            int hit = -1; float best = 1e9f;
            for (int i = 0; i < 8; ++i) {
                float xPct, yPct; CG_EditorGetAnchor(i, xPct, yPct);
                const float ax = xPct * 6.4f, ay = yPct * 4.8f;
                if (std::fabs(cursorX - ax) <= 78.f && std::fabs(cursorY - ay) <= 22.f) {
                    const float d = std::fabs(cursorX - ax) + std::fabs(cursorY - ay);
                    if (d < best) { best = d; hit = i; }
                }
            }
            if (hit >= 0) {
                cg.parazitEditor.hudSelected = hit;
                float xPct, yPct; CG_EditorGetAnchor(hit, xPct, yPct);
                cg.parazitEditor.hudDragDX = xPct * 6.4f - cursorX;
                cg.parazitEditor.hudDragDY = yPct * 4.8f - cursorY;
                cg.parazitEditor.hudDragging = true;
            }
        } else {
            cg.parazitEditor.hudDragging = false;
        }
        return;
    }
    if (!down) return;
    float xPct, yPct; CG_EditorGetAnchor(selected, xPct, yPct);
    const float step = 1.f;
    if (key == K_LEFTARROW) xPct -= step;
    else if (key == K_RIGHTARROW) xPct += step;
    else if (key == K_UPARROW) yPct -= step;
    else if (key == K_DOWNARROW) yPct += step;
    else return;
    CG_EditorSetAnchor(selected, xPct, yPct);
}
void CG_DrawParazitHudEditor(void) {
    if (cgs.eventHandling != CGAME_EVENT_HUDEDITOR) return;
    vec4_t dim = {0.02f, 0.03f, 0.05f, 0.72f};
    CG_FillRect(0.f, 0.f, SCREEN_WIDTH, SCREEN_HEIGHT, dim);
    vec4_t grid = {0.35f, 0.72f, 1.f, 0.20f};
    for (int i = 1; i < 20; ++i) CG_FillRect(i * 32.f, 0.f, 1.f, SCREEN_HEIGHT, grid);
    for (int i = 1; i < 20; ++i) CG_FillRect(0.f, i * 24.f, SCREEN_WIDTH, 1.f, grid);
    vec4_t gold = {0.96f, 0.74f, 0.20f, 1.f};
    vec4_t white = {0.94f, 0.96f, 1.f, 0.96f};
    vec4_t soft = {0.72f, 0.80f, 0.90f, 0.92f};
    CG_FillRectRGBA(0.f, 0.f, SCREEN_WIDTH, 24.f, 0.04f, 0.05f, 0.07f, 0.94f);
    CG_DrawStringExt(10, 6, "PARAZIT HUD EDITOR 4.2.0  -  DRAG (5% GRID)  -  LIVE PREVIEW  -  TAB NEXT  -  ESC CLOSE",
        white, qfalse, qtrue, 5, 9, 120);
    for (int i = 0; i < 8; ++i) {
        float xPct, yPct; CG_EditorGetAnchor(i, xPct, yPct);
        const float ax = xPct * 6.4f, ay = yPct * 4.8f;
        const float w = i == 7 ? 190.f : 150.f, h = 26.f;
        const bool selected = i == cg.parazitEditor.hudSelected;
        vec4_t box = {0.08f, 0.12f, 0.18f, selected ? 0.92f : 0.72f};
        const float boxX = (std::clamp)(ax - w * 0.5f, 4.f, SCREEN_WIDTH - w - 4.f);
        const float boxY = (std::clamp)(ay - h * 0.5f, 28.f, 378.f - h);
        CG_FillRect(boxX, boxY, w, h, box);
        CG_DrawRect_FixedBorder(boxX, boxY, w, h, selected ? 2 : 1, selected ? gold : soft);
        if (std::fabs(boxX - (ax - w * 0.5f)) > 1.f || std::fabs(boxY - (ay - h * 0.5f)) > 1.f) {
            vec4_t anchorColor = {gold[0], gold[1], gold[2], 0.9f};
            CG_FillRect(ax - 3.f, ay - 3.f, 6.f, 6.f, anchorColor);
        }
        char label[96];
        Com_sprintf(label, sizeof(label), "%s (%d%%,%d%%)", kHudEditorNames[i],
            static_cast<int>(xPct), static_cast<int>(yPct));
        CG_DrawStringExt(static_cast<int>(boxX) + 5, static_cast<int>(boxY) + 8.f, label,
            selected ? gold : white, qfalse, qtrue, 5, 9, 30);
    }
    // Live preview of the selected element at its final HUD position using
    // saved scale, opacity, alignment and visibility state.
    for (int i = 0; i < 8; ++i) {
        if (i != (std::clamp)(cg.parazitEditor.hudSelected, 0, 7)) continue;
        float xPct, yPct; CG_EditorGetAnchor(i, xPct, yPct);
        int scale = 0, opacity = 0, alignment = 0, enabled = 0;
        CG_EditorGetProps(i, scale, opacity, alignment, enabled);
        const float visAlpha = enabled ? 1.f : 0.30f;
        if (i < 7) {
            parazit::HudLayout pv{};
            pv.position = 10;
            pv.x = (std::clamp)(static_cast<int>(std::lround(xPct / 5.f)) * 5, 0, 100);
            pv.y = (std::clamp)(static_cast<int>(std::lround(yPct / 5.f)) * 5, 0, 100);
            pv.scale = scale; pv.opacity = opacity; pv.alignment = alignment; pv.enabled = 1;
            CG_DrawHudRow(pv, CG_HudEditorSample(i), 0, visAlpha, 0, 1, 1.0f);
        } else {
            const float sc = (std::clamp)(scale / 100.f, 0.5f, 2.f);
            const float op = (std::clamp)(opacity, 0, 100) / 100.f * visAlpha;
            const int cw = (std::max)(5, static_cast<int>(6.f * sc + 0.5f));
            const int ch = (std::max)(8, static_cast<int>(10.f * sc + 0.5f));
            const char* sample = CG_HudEditorSample(7);
            const int chars = (std::min)(120, CG_DrawStrlen(sample));
            const float textW = chars * cw;
            float px = xPct * 6.4f, py = yPct * 4.8f;
            if (alignment == 2) px -= textW * 0.5f;
            else if (alignment == 3) px -= textW;
            px = (std::clamp)(px, 4.f, SCREEN_WIDTH - textW - 4.f);
            py = (std::clamp)(py, 26.f, 378.f - ch);
            vec4_t bg = {0.04f, 0.05f, 0.07f, 0.72f * op};
            CG_FillRect(px - 3.f, py - 2.f, textW + 6.f, ch + 4.f, bg);
            vec4_t color = {0.92f, 0.94f, 1.f, op};
            CG_DrawStringExt(static_cast<int>(px), static_cast<int>(py), sample, color, qfalse, qtrue, cw, ch, 120);
        }
    }
    // Bottom control panel.
    CG_FillRectRGBA(0.f, 382.f, SCREEN_WIDTH, SCREEN_HEIGHT - 382.f, 0.04f, 0.05f, 0.07f, 0.95f);
    CG_FillRectRGBA(0.f, 382.f, SCREEN_WIDTH, 1.f, 0.35f, 0.45f, 0.58f, 0.9f);
    const int selected = (std::clamp)(cg.parazitEditor.hudSelected, 0, 7);
    int scale = 0, opacity = 0, alignment = 0, enabled = 0;
    CG_EditorGetProps(selected, scale, opacity, alignment, enabled);
    for (int i = 0; i <= 8; ++i) {
        float x, y, w, h; CG_HudEditorButtonRect(i, x, y, w, h);
        CG_FillRectRGBA(x, y, w, h, 0.12f, 0.18f, 0.26f, 0.96f);
        CG_DrawRect_FixedBorder(x, y, w, h, 1, i == 8 ? gold : soft);
    }
    CG_DrawStringExt(10, 392, "SCALE", soft, qfalse, qtrue, 4, 8, 10);
    CG_DrawStringExt(55, 392, "-", white, qfalse, qtrue, 6, 9, 2);
    CG_DrawStringExt(75, 392, va("%d%%", scale), gold, qfalse, qtrue, 4, 8, 6);
    CG_DrawStringExt(115, 392, "+", white, qfalse, qtrue, 6, 9, 2);
    CG_DrawStringExt(144, 392, "OPACITY", soft, qfalse, qtrue, 4, 8, 10);
    CG_DrawStringExt(199, 392, "-", white, qfalse, qtrue, 6, 9, 2);
    CG_DrawStringExt(221, 392, va("%d%%", opacity), gold, qfalse, qtrue, 4, 8, 6);
    CG_DrawStringExt(257, 392, "+", white, qfalse, qtrue, 6, 9, 2);
    {
        char buf[64];
        Com_sprintf(buf, sizeof(buf), "ALIGN %s", CG_HudEditorAlignName(alignment));
        CG_DrawStringExt(292, 392, buf, white, qfalse, qtrue, 4, 8, 14);
        Com_sprintf(buf, sizeof(buf), "VISIBLE %s", enabled ? "ON" : "OFF");
        CG_DrawStringExt(388, 392, buf, enabled ? white : soft, qfalse, qtrue, 4, 8, 14);
    }
    CG_DrawStringExt(487, 392, "RESET ALL", white, qfalse, qtrue, 4, 8, 12);
    CG_DrawStringExt(568, 392, "CLOSE", white, qfalse, qtrue, 4, 8, 8);
    CG_DrawStringExt(18, 414, "RESET ELEMENT", white, qfalse, qtrue, 4, 8, 18);
    CG_DrawStringExt(160, 415, "TAB next | ARROWS nudge | [ ] scale | - = opacity | A align | V visible | R reset | X reset all",
        soft, qfalse, qtrue, 4, 7, 118);
    {
        float sx = 0.f, sy = 0.f; CG_EditorGetAnchor(selected, sx, sy);
        char info[160];
        Com_sprintf(info, sizeof(info), "SELECTED: %s | %d%%,%d%% | scale %d%% | opacity %d%% | align %s | %s",
            kHudEditorNames[selected], static_cast<int>(sx + 0.5f), static_cast<int>(sy + 0.5f),
            scale, opacity, CG_HudEditorAlignName(alignment), enabled ? "visible" : "hidden");
        CG_DrawStringExt(10, 438, info, gold, qfalse, qtrue, 4, 8, 76);
    }
    CG_DrawStringExt(10, 454, "Live preview renders at each anchor. Edits save immediately to local client CVARs (5% grid).",
        soft, qfalse, qtrue, 4, 7, 100);
    CG_DrawStringExt(10, 466, "7 HUD message layouts + weapon stats HUD. ESC closes and restores gameplay input.",
        soft, qfalse, qtrue, 4, 7, 100);
    CG_DrawPic(cgDC.cursorx - 12.f, cgDC.cursory - 12.f, 24.f, 24.f, cgs.media.cursorIcon);
}

// Crosshair editor geometry (640x480 virtual coordinates).
static const char* const kCrosshairColors[11] = {
    "0xFFFFFF", "0xFF4D5A", "0xFFC857", "0x2D8CEB", "0x57D68D", "0xFF8C42",
    "0xC77DFF", "0x00E5FF", "0xE6E6E6", "0xFF00FF", "0x000000"
};
static const char* const kCrosshairColorPreview[11] = {
    "#FFFFFF", "#FF4D5A", "#FFC857", "#2D8CEB", "#57D68D", "#FF8C42",
    "#C77DFF", "#00E5FF", "#E6E6E6", "#FF00FF", "#000000"
};
static void CG_CrosshairEditorRegion(int id, float& x, float& y, float& w, float& h) {
    // id: 0-3 style buttons, 10-20 palette, 30-33 sliders, 40-42 toggles, 50 reset, 51 close
    if (id >= 0 && id < 4) { x = 40.f + id * 66.f; y = 82.f; w = 58.f; h = 18.f; return; }
    if (id >= 10 && id < 21) { x = 40.f + (id - 10) * 25.f; y = 118.f; w = 22.f; h = 22.f; return; }
    if (id >= 30 && id < 34) { x = 150.f; y = 174.f + (id - 30) * 28.f; w = 150.f; h = 10.f; return; }
    if (id >= 40 && id < 43) { x = 40.f + (id - 40) * 96.f; y = 286.f; w = 90.f; h = 18.f; return; }
    if (id == 50) { x = 40.f; y = 326.f; w = 92.f; h = 20.f; return; }
    if (id == 51) { x = 146.f; y = 326.f; w = 92.f; h = 20.f; return; }
    x = y = w = h = 0.f;
}
static void CG_CrosshairEditorApplySlider(int slider, float cursorX) {
    const float frac = (std::clamp)((cursorX - 150.f) / 150.f, 0.f, 1.f);
    switch (slider) {
        case 0: trap_Cvar_Set("cg_crosshairSize", va("%.0f", 4.f + frac * 76.f)); break;
        case 1: trap_Cvar_Set("cg_parazitCrosshairGap", va("%.0f", frac * 40.f)); break;
        case 2: trap_Cvar_Set("cg_parazitCrosshairThickness", va("%.0f", 25.f + frac * 275.f)); break;
        case 3: trap_Cvar_Set("cg_crosshairAlpha", va("%.2f", 0.1f + frac * 0.9f)); break;
        default: break;
    }
}
static void CG_CrosshairEditorReset(void) {
    trap_Cvar_Set("cg_crosshairSize", "48");
    trap_Cvar_Set("cg_parazitCrosshairGap", "0");
    trap_Cvar_Set("cg_parazitCrosshairThickness", "100");
    trap_Cvar_Set("cg_crosshairAlpha", "1.0");
    trap_Cvar_Set("cg_crosshairPulse", "1");
    trap_Cvar_Set("cg_parazitCrosshairOutline", "0");
    trap_Cvar_Set("cg_parazitCrosshairDot", "0");
    trap_Cvar_Set("cg_crosshairColor", "White");
    trap_Cvar_Set("cg_parazitCrosshairStyle", "0");
}
void CG_ParazitCrosshairEditorToggle(bool enable) {
    trap_Cvar_Set("cg_parazitCrosshairEditor", enable ? "1" : "0");
    if (enable) {
        if (cg_parazitHudEditor.integer) {
            trap_Cvar_Set("cg_parazitHudEditor", "0");
            cg.parazitEditor.hudDragging = false;
        }
        CG_EventHandling(CGAME_EVENT_CROSSHAIREDITOR, qfalse);
        cg.parazitEditor.crosshairDrag = -1;
        cg.parazitEditor.crosshairDown = false;
        cgs.cursorX = static_cast<int>(Ccg_WideX(320.f)); cgs.cursorY = 240;
        trap_Cvar_Set("cl_bypassMouseInput", "0");
    } else {
        cg.parazitEditor.crosshairDrag = -1;
        cg.parazitEditor.crosshairDown = false;
        if (cgs.eventHandling == CGAME_EVENT_CROSSHAIREDITOR) CG_EventHandling(CGAME_EVENT_NONE, qfalse);
    }
}
void CG_ParazitCrosshairEditorMouseMove(int, int) {
    if (cgs.eventHandling != CGAME_EVENT_CROSSHAIREDITOR || !cg.parazitEditor.crosshairDown ||
        cg.parazitEditor.crosshairDrag < 30 || cg.parazitEditor.crosshairDrag > 33) return;
    const float cursorX = static_cast<float>(cgs.cursorX) * 640.f / Ccg_WideX(640);
    CG_CrosshairEditorApplySlider(cg.parazitEditor.crosshairDrag - 30, cursorX);
}
void CG_ParazitCrosshairEditorKey(int key, qboolean down) {
    if (cgs.eventHandling != CGAME_EVENT_CROSSHAIREDITOR) return;
    if (key == K_ESCAPE && down) { CG_ParazitCrosshairEditorToggle(false); return; }
    if (key == K_F11 && down) { trap_SendConsoleCommand("screenshot\n"); return; }
    if ((key == 'r' || key == 'R') && down) { CG_CrosshairEditorReset(); return; }
    if (down && key >= '1' && key <= '4') { trap_Cvar_Set("cg_parazitCrosshairStyle", va("%d", key - '1')); return; }
    if (down && (key == 'c' || key == 'C')) {
        int next = 0;
        for (int i = 0; i < 11; ++i) if (!Q_stricmp(cg_crosshairColor.string, kCrosshairColors[i])) { next = (i + 1) % 11; break; }
        trap_Cvar_Set("cg_crosshairColor", kCrosshairColors[next]);
        return;
    }
    if (down && (key == 'o' || key == 'O')) { trap_Cvar_Set("cg_parazitCrosshairOutline", cg_parazitCrosshairOutline.integer ? "0" : "1"); return; }
    if (down && (key == 'd' || key == 'D')) { trap_Cvar_Set("cg_parazitCrosshairDot", cg_parazitCrosshairDot.integer ? "0" : "1"); return; }
    if (down && (key == 'p' || key == 'P')) { trap_Cvar_Set("cg_crosshairPulse", cg_crosshairPulse.integer ? "0" : "1"); return; }
    if (down && (key == '[' || key == ']')) {
        const int delta = key == ']' ? 2 : -2;
        trap_Cvar_Set("cg_crosshairSize", va("%d", (std::clamp)(static_cast<int>(cg_crosshairSize.value) + delta, 4, 80)));
        return;
    }
    if (key == K_MOUSE1) {
        if (!down) { cg.parazitEditor.crosshairDown = false; cg.parazitEditor.crosshairDrag = -1; return; }
        cg.parazitEditor.crosshairDown = true;
        const float cx = static_cast<float>(cgs.cursorX) * 640.f / Ccg_WideX(640);
        const float cy = static_cast<float>(cgs.cursorY);
        for (int id = 0; id < 52; ++id) {
            float x, y, w, h; CG_CrosshairEditorRegion(id, x, y, w, h);
            if (w <= 0.f || cx < x || cx > x + w || cy < y || cy > y + h) continue;
            if (id >= 0 && id < 4) trap_Cvar_Set("cg_parazitCrosshairStyle", va("%d", id));
            else if (id >= 10 && id < 21) trap_Cvar_Set("cg_crosshairColor", kCrosshairColors[id - 10]);
            else if (id >= 30 && id < 34) { cg.parazitEditor.crosshairDrag = id; CG_CrosshairEditorApplySlider(id - 30, cx); }
            else if (id == 40) trap_Cvar_Set("cg_parazitCrosshairOutline", cg_parazitCrosshairOutline.integer ? "0" : "1");
            else if (id == 41) trap_Cvar_Set("cg_parazitCrosshairDot", cg_parazitCrosshairDot.integer ? "0" : "1");
            else if (id == 42) trap_Cvar_Set("cg_crosshairPulse", cg_crosshairPulse.integer ? "0" : "1");
            else if (id == 50) CG_CrosshairEditorReset();
            else if (id == 51) CG_ParazitCrosshairEditorToggle(false);
            break;
        }
        return;
    }
    if (!down) return;
    if (key == K_LEFTARROW || key == K_RIGHTARROW) {
        const float dx = key == K_LEFTARROW ? -2.f : 2.f;
        if (cg_parazitCrosshairStyle.integer >= 0) trap_Cvar_Set("cg_parazitCrosshairGap", va("%d", (std::clamp)(cg_parazitCrosshairGap.integer + static_cast<int>(dx), 0, 40)));
        else trap_Cvar_Set("cg_parazitCrosshairGap", "0");
    }
}
static void CG_ParazitCrosshairShape(float cx, float cy, float size, float gap, float thick,
                                     bool outline, bool dot, int style, const vec4_t color) {
    vec4_t outlineColor = {0.f, 0.f, 0.f, 0.72f * color[3]};
    const float o = outline ? 2.f : 0.f;
    const auto bar = [&](float bx, float by, float bw, float bh) {
        if (bw <= 0.f || bh <= 0.f) return;
        if (o > 0.f) CG_FillRect(bx - o, by - o, bw + 2.f * o, bh + 2.f * o, outlineColor);
        CG_FillRect(bx, by, bw, bh, color);
    };
    const int st = (std::clamp)(style, 0, 3);
    if (st == 0) {
        const float arm = (std::max)(2.f, size * 0.35f);
        bar(cx - gap - arm, cy - thick * 0.5f, arm, thick);
        bar(cx + gap, cy - thick * 0.5f, arm, thick);
        bar(cx - thick * 0.5f, cy - gap - arm, thick, arm);
        bar(cx - thick * 0.5f, cy + gap, thick, arm);
    } else if (st == 1) {
        const float arm = (std::max)(4.f, size * 0.8f);
        const float t = (std::max)(1.f, thick * 0.5f);
        bar(cx - gap - arm, cy - t * 0.5f, arm, t);
        bar(cx + gap, cy - t * 0.5f, arm, t);
        bar(cx - t * 0.5f, cy - gap - arm, t, arm);
        bar(cx - t * 0.5f, cy + gap, t, arm);
    } else if (st == 2) {
        const float radius = (std::max)(5.f, size * 0.36f);
        const int segs = 28;
        for (int i = 0; i < segs; ++i) {
            const float a = (static_cast<float>(i) / segs) * 6.2831853f;
            const float px = cx + cosf(a) * radius, py = cy + sinf(a) * radius;
            const float seg = (std::max)(2.2f, thick * 1.2f);
            bar(px - seg * 0.5f, py - seg * 0.5f, seg, seg);
        }
    }
    if (dot || st == 3) {
        const float d = (std::max)(2.f, st == 3 ? (std::max)(3.f, size * 0.12f) : thick);
        bar(cx - d * 0.5f, cy - d * 0.5f, d, d);
    }
}
static void CG_CrosshairEditorPreviewColor(vec4_t out) {
    float c[3] = {1.f, 1.f, 1.f};
    const char* s = cg_crosshairColor.string;
    if (s && (s[0] == '0') && (s[1] == 'x' || s[1] == 'X')) {
        unsigned int v = 0;
        if (sscanf(s + 2, "%6x", &v) == 1) {
            c[0] = ((v >> 16) & 0xff) / 255.f; c[1] = ((v >> 8) & 0xff) / 255.f; c[2] = (v & 0xff) / 255.f;
        }
    }
    out[0] = c[0]; out[1] = c[1]; out[2] = c[2];
    out[3] = (std::clamp)(cg_crosshairAlpha.value, 0.1f, 1.f);
}
void CG_DrawParazitCrosshairEditor(void) {
    if (cgs.eventHandling != CGAME_EVENT_CROSSHAIREDITOR) return;
    vec4_t panel = {0.03f, 0.05f, 0.08f, 0.90f};
    vec4_t panelEdge = {0.30f, 0.42f, 0.56f, 0.9f};
    vec4_t gold = {0.96f, 0.74f, 0.20f, 1.f};
    vec4_t white = {0.94f, 0.96f, 1.f, 0.96f};
    vec4_t soft = {0.72f, 0.80f, 0.90f, 0.92f};
    CG_FillRect(18.f, 18.f, 316.f, 444.f, panel);
    CG_DrawRect_FixedBorder(18.f, 18.f, 316.f, 444.f, 1, panelEdge);
    CG_DrawStringExt(28, 26, "ADVANCED CROSSHAIR EDITOR 4.2.0", white, qfalse, qtrue, 8, 12, 38);
    CG_DrawStringExt(28, 44, "Click controls; drag sliders. R reset, ESC close.", soft, qfalse, qtrue, 5, 8, 58);
    // Style buttons
    static const char* styleLabels[4] = {"CROSS", "LINES", "RING", "DOT"};
    for (int i = 0; i < 4; ++i) {
        float x, y, w, h; CG_CrosshairEditorRegion(i, x, y, w, h);
        const bool active = cg_parazitCrosshairStyle.integer == i;
        CG_FillRectRGBA(x, y, w, h, active ? 0.35f : 0.10f, active ? 0.26f : 0.14f, active ? 0.08f : 0.20f, active ? 0.95f : 0.9f);
        CG_DrawRect_FixedBorder(x, y, w, h, 1, active ? gold : panelEdge);
        CG_DrawStringExt(static_cast<int>(x) + 8, static_cast<int>(y) + 5, styleLabels[i], active ? gold : white, qfalse, qtrue, 5, 8, 10);
    }
    CG_DrawStringExt(40, 60, "Style", soft, qfalse, qtrue, 5, 8, 10);
    // Palette
    for (int i = 0; i < 11; ++i) {
        float x, y, w, h; CG_CrosshairEditorRegion(10 + i, x, y, w, h);
        unsigned int v = 0; sscanf(kCrosshairColors[i] + 2, "%6x", &v);
        vec4_t c = {((v >> 16) & 0xff) / 255.f, ((v >> 8) & 0xff) / 255.f, (v & 0xff) / 255.f, 1.f};
        CG_FillRect(x, y, w, h, c);
        CG_DrawRect_FixedBorder(x, y, w, h, 1, colorBlack);
    }
    CG_DrawStringExt(40, 146, "Color palette (click)", soft, qfalse, qtrue, 5, 8, 24);
    // Sliders
    char val[64];
    const float values[4] = { cg_crosshairSize.value, static_cast<float>(cg_parazitCrosshairGap.integer),
        cg_parazitCrosshairThickness.value, cg_crosshairAlpha.value };
    const char* labels[4] = {"Size", "Gap", "Thickness %", "Opacity"};
    static const char* const sliderIds[4] = {"cg_crosshairSize", "cg_parazitCrosshairGap", "cg_parazitCrosshairThickness", "cg_crosshairAlpha"};
    for (int i = 0; i < 4; ++i) {
        float bx, by, bw, bh; CG_CrosshairEditorRegion(30 + i, bx, by, bw, bh);
        CG_DrawStringExt(40, static_cast<int>(by) - 4, labels[i], white, qfalse, qtrue, 5, 8, 14);
        CG_FillRectRGBA(bx, by, bw, bh, 0.12f, 0.16f, 0.22f, 0.95f);
        float frac = 0.f;
        if (i == 0) frac = (values[i] - 4.f) / 76.f;
        else if (i == 1) frac = values[i] / 40.f;
        else if (i == 2) frac = (values[i] - 25.f) / 275.f;
        else frac = (values[i] - 0.1f) / 0.9f;
        frac = (std::clamp)(frac, 0.f, 1.f);
        CG_FillRect(bx, by, bw * frac, bh, gold);
        CG_FillRect(bx + bw * frac - 2.f, by - 3.f, 4.f, bh + 6.f, white);
        Com_sprintf(val, sizeof(val), "%.1f", values[i]);
        CG_DrawStringExt(static_cast<int>(bx + bw + 8.f), static_cast<int>(by) - 4, val, gold, qfalse, qtrue, 5, 8, 10);
        (void)sliderIds;
    }
    // Toggles
    static const char* toggleLabels[3] = {"Outline", "Center dot", "Pulse"};
    const bool toggles[3] = { cg_parazitCrosshairOutline.integer != 0, cg_parazitCrosshairDot.integer != 0, cg_crosshairPulse.integer != 0 };
    for (int i = 0; i < 3; ++i) {
        float x, y, w, h; CG_CrosshairEditorRegion(40 + i, x, y, w, h);
        CG_FillRectRGBA(x, y, w, h, toggles[i] ? 0.16f : 0.10f, toggles[i] ? 0.34f : 0.14f, toggles[i] ? 0.20f : 0.20f, toggles[i] ? 0.95f : 0.9f);
        { vec4_t tc = {0.45f, 0.85f, 0.55f, 1.f}; CG_DrawRect_FixedBorder(x, y, w, h, 1, toggles[i] ? tc : panelEdge); }
        CG_DrawStringExt(static_cast<int>(x) + 8, static_cast<int>(y) + 5, toggleLabels[i], toggles[i] ? white : soft, qfalse, qtrue, 5, 8, 12);
    }
    // Buttons
    float bx, by, bw, bh;
    CG_CrosshairEditorRegion(50, bx, by, bw, bh);
    CG_FillRectRGBA(bx, by, bw, bh, 0.22f, 0.16f, 0.06f, 0.95f);
    CG_DrawRect_FixedBorder(bx, by, bw, bh, 1, gold);
    CG_DrawStringExt(static_cast<int>(bx) + 12, static_cast<int>(by) + 6, "RESET", white, qfalse, qtrue, 6, 9, 10);
    CG_CrosshairEditorRegion(51, bx, by, bw, bh);
    CG_FillRectRGBA(bx, by, bw, bh, 0.18f, 0.08f, 0.08f, 0.95f);
    { vec4_t rc = {0.85f, 0.35f, 0.35f, 1.f}; CG_DrawRect_FixedBorder(bx, by, bw, bh, 1, rc); }
    CG_DrawStringExt(static_cast<int>(bx) + 14, static_cast<int>(by) + 6, "CLOSE", white, qfalse, qtrue, 6, 9, 10);
    CG_DrawStringExt(40, 360, "Preview uses live crosshair rendering.", soft, qfalse, qtrue, 5, 9, 56);
    CG_DrawStringExt(40, 380, "ARROWS nudge gap; no aim assist.", soft, qfalse, qtrue, 5, 9, 56);
    CG_DrawStringExt(40, 400, "Changes save to client CVARs.", soft, qfalse, qtrue, 5, 9, 56);
    // Live preview panel on the right
    CG_FillRectRGBA(350.f, 60.f, 270.f, 360.f, 0.02f, 0.03f, 0.05f, 0.72f);
    CG_DrawRect_FixedBorder(350.f, 60.f, 270.f, 360.f, 1, panelEdge);
    CG_DrawStringExt(364, 68, "LIVE PREVIEW", gold, qfalse, qtrue, 6, 10, 20);
    vec4_t color; CG_CrosshairEditorPreviewColor(color);
    const float psize = (std::clamp)(cg_crosshairSize.value, 4.f, 80.f);
    const float pthick = (std::clamp)(psize * 0.08f * (cg_parazitCrosshairThickness.value / 100.f), 1.f, 8.f);
    const float pgap = (std::clamp)(static_cast<float>(cg_parazitCrosshairGap.integer), 0.f, 40.f);
    vec4_t previewBg = {0.16f, 0.20f, 0.24f, 0.95f};
    CG_FillRect(400.f, 130.f, 170.f, 170.f, previewBg);
    CG_DrawRect_FixedBorder(400.f, 130.f, 170.f, 170.f, 1, panelEdge);
    CG_ParazitCrosshairShape(485.f, 215.f, psize, pgap, pthick,
        cg_parazitCrosshairOutline.integer != 0, cg_parazitCrosshairDot.integer != 0,
        cg_parazitCrosshairStyle.integer, color);
    char info[128];
    Com_sprintf(info, sizeof(info), "Size %.0f  Gap %d  Thick %.0f%%  Alpha %.2f",
        cg_crosshairSize.value, cg_parazitCrosshairGap.integer, cg_parazitCrosshairThickness.value, cg_crosshairAlpha.value);
    CG_DrawStringExt(364, 320, info, white, qfalse, qtrue, 5, 9, 52);
    Com_sprintf(info, sizeof(info), "Style %d  Outline %d  Dot %d  Pulse %d",
        cg_parazitCrosshairStyle.integer, cg_parazitCrosshairOutline.integer,
        cg_parazitCrosshairDot.integer, cg_crosshairPulse.integer);
    CG_DrawStringExt(364, 340, info, soft, qfalse, qtrue, 5, 9, 52);
    CG_DrawStringExt(364, 360, "Color:", soft, qfalse, qtrue, 5, 9, 12);
    CG_FillRect(410.f, 354.f, 40.f, 14.f, color);
    CG_DrawRect_FixedBorder(410.f, 354.f, 40.f, 14.f, 1, white);
    CG_DrawStringExt(364, 390, "PARAZIT-Mod 4.2.0 - client preference only", soft, qfalse, qtrue, 5, 8, 56);
    CG_DrawPic(cgDC.cursorx - 12.f, cgDC.cursory - 12.f, 24.f, 24.f, cgs.media.cursorIcon);
}

static void CG_DrawCrosshair(void) {
	float		w, h;
	qhandle_t	hShader;
	float		f;
	float		x, y;
	int			weapnum;		// DHM - Nerve

	if ( cg.renderingThirdPerson ) {
		return;
	}

	// using binoculars
	if(cg.zoomedBinoc) {
		CG_DrawBinocReticle();
		return;
	}

	if (CG_IsArsenalScopeActive()) {
		CG_DrawWeapReticle(true);
		return;
	}

	// DHM - Nerve :: show reticle in limbo and spectator
	if ( (cg.snap->ps.pm_flags & PMF_FOLLOW) || cg.demoPlayback )
		weapnum = cg.snap->ps.weapon;
	else
		weapnum = cg.weaponSelect;


	switch(weapnum) {

		// weapons that get no reticle
		case WP_NONE:	// no weapon, no crosshair
			if(cg.zoomedBinoc)
				CG_DrawBinocReticle();

			if ( cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR )
				return;
			break;

		// special reticle for weapon
		case WP_FG42SCOPE:
		case WP_GARAND_SCOPE:
		case WP_K43_SCOPE:
			if(!BG_PlayerMounted(cg.snap->ps.eFlags)) {
				// JPW NERVE -- don't let players run with rifles -- speed 80 == crouch, 128 == walk, 256 == run
					if (VectorLengthSquared(cg.snap->ps.velocity) > SQR(127)) {
						if( cg.snap->ps.weapon == WP_FG42SCOPE ) {
							CG_FinishWeaponChange( WP_FG42SCOPE, WP_FG42 );
						}
						if( cg.snap->ps.weapon == WP_GARAND_SCOPE ) {
							CG_FinishWeaponChange( WP_GARAND_SCOPE, WP_GARAND );
						}
						if( cg.snap->ps.weapon == WP_K43_SCOPE ) {
							CG_FinishWeaponChange( WP_K43_SCOPE, WP_K43 );
						}
					}
				
				// OSP
				if(cg.mvTotalClients < 1 || cg.snap->ps.stats[STAT_HEALTH] > 0)
					CG_DrawWeapReticle();

				return;
			}
			break;
		default:
			break;
	}

	if( cg.predictedPlayerState.eFlags & EF_PRONE_MOVING ) {
		return;
	}

	// FIXME: spectators/chasing?
	if( cg.predictedPlayerState.weapon == WP_MORTAR_SET && cg.predictedPlayerState.weaponstate != WEAPON_RAISING ) {
		CG_DrawMortarReticle();
		return;
	}

	if ( cg_drawCrosshair.integer < 0 )	//----(SA)	moved down so it doesn't keep the scoped weaps from drawing reticles
		return;

	// no crosshair while leaning (unless SBW_FIRE_LEAN is enabled)
	if( cg.snap->ps.leanf && !(cvars::bg_weapons.ivalue & SBW_FIRE_LEAN) ) {
		return;
	}

	// TAT 1/10/2003 - Don't draw crosshair if have exit hintcursor
	if (cg.snap->ps.serverCursorHint >= HINT_EXIT && cg.snap->ps.serverCursorHint <= HINT_NOEXIT )
		return;

	// set color based on health
	if ( cg_crosshairHealth.integer ) {
		vec4_t		hcolor;

		CG_ColorForHealth( hcolor );
		trap_R_SetColor( hcolor );
	} else {
		trap_R_SetColor(cg.xhairColor);
	}

	// Reject invalid sizes before setting up renderer geometry.
	if (!(cg_crosshairSize.value > 0.0f && cg_crosshairSize.value <= 640.0f)) {
		trap_R_SetColor(NULL);
		return;
	}
	w = h = cg_crosshairSize.value;

	// RF, crosshair size represents aim spread
	f = (float)((cg_crosshairPulse.integer == 0) ? 0 : cg.snap->ps.aimSpreadScale / 255.0);
	w *= ( 1 + f*2.0 );
	h *= ( 1 + f*2.0 );
	
	x = cg_crosshairX.integer;
	y = cg_crosshairY.integer;
	CG_AdjustFrom640( &x, &y, &w, &h );

	if (cg_parazitCrosshairEditor.integer) {
		vec4_t color;
		if (cg_crosshairHealth.integer) CG_ColorForHealth(color);
		else { color[0] = cg.xhairColor[0]; color[1] = cg.xhairColor[1]; color[2] = cg.xhairColor[2]; color[3] = cg.xhairColor[3] > 0.f ? cg.xhairColor[3] : 1.f; }
		const float psize = (std::clamp)(cg_crosshairSize.value, 4.f, 80.f);
		const float pthick = (std::clamp)(psize * 0.08f * (cg_parazitCrosshairThickness.value / 100.f), 1.f, 8.f);
		const float pgap = (std::clamp)(static_cast<float>(cg_parazitCrosshairGap.integer), 0.f, 40.f);
		const float cx = 320.f + cg_crosshairX.integer * 0.5f;
		const float cy = 240.f + cg_crosshairY.integer * 0.5f;
		CG_ParazitCrosshairShape(cx, cy, psize, pgap, pthick,
			cg_parazitCrosshairOutline.integer != 0, cg_parazitCrosshairDot.integer != 0,
			cg_parazitCrosshairStyle.integer, color);
		trap_R_SetColor(NULL);
		return;
	}

	hShader = cgs.media.crosshairShader[ cg_drawCrosshair.integer % NUM_CROSSHAIRS ];
	if (!hShader) {
		trap_R_SetColor(NULL);
		return;
	}

	trap_R_DrawStretchPic( x + 0.5 * (cg.refdef_current->width - w), y + 0.5 * (cg.refdef_current->height - h), w, h, 0, 0, 1, 1, hShader );

	if ( cg.crosshairShaderAlt[ cg_drawCrosshair.integer % NUM_CROSSHAIRS ] ) {
		w = h = cg_crosshairSize.value;
		x = cg_crosshairX.integer;
		y = cg_crosshairY.integer;
		CG_AdjustFrom640( &x, &y, &w, &h );

		if(cg_crosshairHealth.integer == 0) {
			trap_R_SetColor(cg.xhairColorAlt);
		}

		trap_R_DrawStretchPic( x + 0.5 * (cg.refdef_current->width - w), y + 0.5 * (cg.refdef_current->height - h), w, h, 0, 0, 1, 1, cg.crosshairShaderAlt[ cg_drawCrosshair.integer % NUM_CROSSHAIRS ] );
	}
	trap_R_SetColor(NULL);
}

static void CG_DrawNoShootIcon( void ) {
	float x, y, w, h;
	float *color;

	if( cg.predictedPlayerState.eFlags & EF_PRONE &&
	    cg.snap->ps.weapon == WP_PANZERFAUST ) {
		trap_R_SetColor( colorRed );
	} else if ( cg.crosshairClientNoShoot 
				// xkan, 1/6/2003 - don't shoot friend or civilian
				|| cg.snap->ps.serverCursorHint == HINT_PLYR_NEUTRAL
				|| cg.snap->ps.serverCursorHint == HINT_PLYR_FRIEND) {
		color = CG_FadeColor( cg.crosshairClientTime, 1000 );

		if ( !color ) {
			trap_R_SetColor( NULL );
			return;
		} else {
			trap_R_SetColor( color );
		}
	} else {
		return;
	}

	w = h = 48.f;

	x = cg_crosshairX.integer + 1;
	y = cg_crosshairY.integer + 1;
	CG_AdjustFrom640( &x, &y, &w, &h );

	// FIXME precache
	trap_R_DrawStretchPic( x + 0.5 * (cg.refdef_current->width - w), y + 0.5 * (cg.refdef_current->height - h), w, h, 0, 0, 1, 1, cgs.media.friendShader );
}

/*
=================
CG_ScanForCrosshairMine
=================

 forty - mine id.

*/

void CG_ScanForCrosshairMine(centity_t *cent) {
	trace_t      trace;
	vec3_t      start, end;

	VectorCopy( cg.refdef.vieworg, start );
	VectorMA( start, 512, cg.refdef.viewaxis[0], end );   

	CG_Trace( &trace, start, NULL, NULL, end, -1, MASK_SOLID );

	if(
		Square(trace.endpos[0] - cent->currentState.pos.trBase[0]) < 256 &&
		Square(trace.endpos[1] - cent->currentState.pos.trBase[1]) < 256 &&
		Square(trace.endpos[2] - cent->currentState.pos.trBase[2]) < 256 )
	{

		cg.crosshairMine = cent->currentState.otherEntityNum;
		cg.crosshairMineTime = cg.time;
		cg.crosshairMineEntity = cent;
	} /*
	else {
		//Don't unset, just cause we didn't get a trace hit,
		//don't worry the cross hair mine id will be unset at print time.
		// - forty
		//cg.crosshairMine = -1;
	} */
}

/*
=================
CG_ScanForCrosshairDynamite
=================
*/
void CG_ScanForCrosshairDynamite(centity_t *cent) {
	trace_t      trace;
	vec3_t      start, end;

	VectorCopy( cg.refdef.vieworg, start );
	VectorMA( start, 512, cg.refdef.viewaxis[0], end );

	CG_Trace( &trace, start, NULL, NULL, end, -1, MASK_SOLID );

	if(
		Square(trace.endpos[0] - cent->currentState.pos.trBase[0]) < 256 &&
		Square(trace.endpos[1] - cent->currentState.pos.trBase[1]) < 256 &&
		Square(trace.endpos[2] - cent->currentState.pos.trBase[2]) < 256 )
	{
		cg.crosshairDynamite = cent->currentState.clientNum;
		cg.crosshairDynamiteTime = cg.time;
		cg.crosshairDynamiteEntity = cent;
	}
}

static int CG_DynamiteFuseTime(const entityState_t& charge) {
	return charge.effect3Time > 0 ? charge.effect3Time : cg.dynamiteTime;
}

static int CG_DynamiteRemaining(const entityState_t& charge, int fuseTime) {
	const int64_t elapsed = static_cast<int64_t>(cg.time) - charge.effect1Time;
	if (elapsed <= 0) return fuseTime;
	return elapsed >= fuseTime ? 0 : fuseTime - static_cast<int>(elapsed);
}

static void CG_DrawObjectiveDynamiteCountdown() {
	const auto& ps = cg.snap->ps;
	if (cg.cameraMode || cg.showGameView || ps.clientNum != cg.clientNum ||
	    ps.pm_type != PM_NORMAL || (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO))) return;

	int nextFuse = 0;
	for (int i = 0; i < cg.snap->numEntities; ++i) {
		const auto& charge = cg.snap->entities[i];
		if (charge.eType != ET_MISSILE || charge.weapon != WP_DYNAMITE ||
		    charge.teamNum != ps.persistant[PERS_TEAM] ||
		    charge.otherEntityNum2 != cg.clientNum + 1) continue;

		const int remaining = CG_DynamiteRemaining(charge, CG_DynamiteFuseTime(charge));
		if (remaining > 0 && (!nextFuse || remaining < nextFuse)) nextFuse = remaining;
	}
	if (!nextFuse) return;

	const char* text = va("Objective dynamite: %is", static_cast<int>((nextFuse + 999LL) / 1000));
	const int width = CG_DrawStrlen(text) * SMALLCHAR_WIDTH;
	CG_DrawSmallStringColor(static_cast<int>((Ccg_WideX(SCREEN_WIDTH) - width) / 2),
	                        130, text, colorWhite);
}

/*
=================
CG_ScanForCrosshairEntity
=================

Returns the distance to the entity

*/
static float CG_ScanForCrosshairEntity( float * zChange, qboolean * hitClient ) {
	trace_t		trace;
//	gentity_t	*traceEnt;
	vec3_t		start, end;
	float		dist;
	centity_t*	cent;

	// We haven't hit a client yet
	*hitClient = qfalse;

	VectorCopy( cg.refdef.vieworg, start );
	VectorMA( start, 8192, cg.refdef.viewaxis[0], end );	//----(SA)	changed from 8192

	cg.crosshairClientNoShoot = qfalse;

	CG_Trace( &trace, start, NULL, NULL, end, cg.snap->ps.clientNum, CONTENTS_SOLID|CONTENTS_BODY|CONTENTS_ITEM );

	// How far from start to end of trace?
	dist = VectorDistance( start, trace.endpos );

	// How far up or down are we looking?
	*zChange = trace.endpos[2] - start[2];

    // Non-player hits
	if ( trace.entityNum >= MAX_CLIENTS ) {
		if( cg_entities[trace.entityNum].currentState.eFlags & EF_TAGCONNECT ) {
			trace.entityNum = cg_entities[trace.entityNum].tagParent;
		}

		// is a tank with a healthbar
		// this might have some side-effects, but none right now as the script_mover is the only one that sets effect1Time
		if( ( cg_entities[trace.entityNum].currentState.eType == ET_MOVER && cg_entities[trace.entityNum].currentState.effect1Time ) ||
			cg_entities[trace.entityNum].currentState.eType == ET_CONSTRUCTIBLE_MARKER ) {
			// update the fade timer
			cg.crosshairClientNum = trace.entityNum;
			cg.crosshairClientTime = cg.time;
			cg.identifyClientRequest = cg.crosshairClientNum;
		}

		// Default: We're not looking at a client
		cg.crosshairNotLookingAtClient = qtrue;
		
		return dist;
	}

	// Reset the draw time for the SP crosshair
	cg.crosshairSPClientTime = cg.time;

	// Default: We're not looking at a client
	cg.crosshairNotLookingAtClient = qfalse;

	// We hit a client
	*hitClient = qtrue;

	// Update the fade timer
	cg.crosshairClientNum = trace.entityNum;
	cg.crosshairClientTime = cg.time;
	if ( cg.crosshairClientNum != cg.snap->ps.identifyClient && cg.crosshairClientNum != ENTITYNUM_WORLD ) {
		cg.identifyClientRequest = cg.crosshairClientNum;
	}

	cent = &cg_entities[cg.crosshairClientNum];

	if( cent && cent->currentState.powerups & (1 << PW_OPS_DISGUISED) ) {
		if (cgs.clientinfo[cg.crosshairClientNum].team == cgs.clientinfo[cg.clientNum].team) {
			cg.crosshairClientNoShoot = qtrue;
		}
	}

	return dist;
}



#define CH_KNIFE_DIST		64	// from g_weapon.c
#define CH_LADDER_DIST		100
#define CH_WATER_DIST		100
#define CH_BREAKABLE_DIST	64
#define CH_DOOR_DIST		96

#define CH_DIST				100 //128		// use the largest value from above

/*
==============
CG_CheckForCursorHints
	concept in progress...
==============
*/
void CG_CheckForCursorHints( void ) {
	trace_t		trace;
	vec3_t		start, end;
	centity_t	*tracent;
	vec3_t		pforward, eforward;
	float		dist;


	if ( cg.renderingThirdPerson ) {
		return;
	}

	if(cg.snap->ps.serverCursorHint) {	// server is dictating a cursor hint, use it.
		cg.cursorHintTime = cg.time;
		cg.cursorHintFade = 500;	// fade out time
		cg.cursorHintIcon = cg.snap->ps.serverCursorHint;
		cg.cursorHintValue = cg.snap->ps.serverCursorHintVal;
		return;
	}

	// From here on it's client-side cursor hints.  So if the server isn't sending that info (as an option)
	// then it falls into here and you can get basic cursorhint info if you want, but not the detailed info
	// the server sends.

	// the trace
	VectorCopy( cg.refdef_current->vieworg, start );
	VectorMA( start, CH_DIST, cg.refdef_current->viewaxis[0], end );

//	CG_Trace( &trace, start, vec3_origin, vec3_origin, end, cg.snap->ps.clientNum, MASK_ALL &~CONTENTS_MONSTERCLIP);
	CG_Trace( &trace, start, vec3_origin, vec3_origin, end, cg.snap->ps.clientNum, MASK_PLAYERSOLID);

	if(trace.fraction == 1)
		return;

	dist = trace.fraction * CH_DIST;

	tracent = &cg_entities[ trace.entityNum ];

	// Arnout: invisible entities don't show hints
	if( trace.entityNum >= MAX_CLIENTS &&
		( tracent->currentState.powerups == STATE_INVISIBLE ||
		tracent->currentState.powerups == STATE_UNDERCONSTRUCTION ) ) {
		return;
	}

	//
	// world
	//
	if(trace.entityNum == ENTITYNUM_WORLD) {
		if( (trace.surfaceFlags & SURF_LADDER) && !(cg.snap->ps.pm_flags & PMF_LADDER) ) {
			if(dist <= CH_LADDER_DIST) {
				cg.cursorHintIcon = HINT_LADDER;
				cg.cursorHintTime = cg.time;
				cg.cursorHintFade = 500;
				cg.cursorHintValue = 0;
			}
		}


	} else if(trace.entityNum < MAX_CLIENTS ) { // people

		// knife
		if(trace.entityNum < MAX_CLIENTS && (cg.snap->ps.weapon == WP_KNIFE ) ) {
			if(dist <= CH_KNIFE_DIST) {

				AngleVectors (cg.snap->ps.viewangles,	pforward, NULL, NULL);
				AngleVectors (tracent->lerpAngles,		eforward, NULL, NULL);

				if( DotProduct( eforward, pforward ) > 0.6f )	{	// from behind(-ish)
					cg.cursorHintIcon = HINT_KNIFE;
					cg.cursorHintTime = cg.time;
					cg.cursorHintFade = 100;
					cg.cursorHintValue = 0;
				}
			}
		}
	}
}



/*
=====================
CG_DrawCrosshairNames
=====================
*/
#define OBJIND_UNITS_PER_METER   52.5f
static void CG_DrawCrosshairNames( void ) {
	float		*color;
	char		*name;
	float		w;
	const char	*s, *playerClass;
	int			playerHealth = 0;
	vec4_t		c;
	float		barFrac;
	const char *playerRank;
	int			maxHealth = 1;
	int			i;

	// Distance to the entity under the crosshair
	float		dist;
	float		zChange;

	qboolean hitClient = qfalse;

	if (cg_drawCrosshair.integer < 0)
		return;

	if (!cg_drawCrosshairNames.integer)
		return;

    // Killer viewlock
    if (cg.snap->ps.stats[STAT_HEALTH] <= 0 && !(cg.snap->ps.pm_flags & PMF_FOLLOW)) {
        if (!(cg.snap->ps.pm_flags & PMF_LIMBO)) {
            if (cg.snap->ps.viewlocked == 7 && cgs.clientinfo[cg.snap->ps.viewlocked_entNum].team != cgs.clientinfo[cg.snap->ps.clientNum].team) {

                int clientNum = cg.snap->ps.viewlocked_entNum;

		        // Determine player class
		        playerClass = BG_ClassLetterForNumber(cgs.clientinfo[clientNum].cls);

                // Get the name
		        name = cgs.clientinfo[clientNum].name;

                // Get player rank
		        playerRank = cgs.clientinfo[clientNum].team != TEAM_AXIS ? rankNames_Axis[cgs.clientinfo[clientNum].rank] : rankNames_Allies[cgs.clientinfo[clientNum].rank];

                // Construct name string
		        s = va( "[%s] %s %s^7", CG_TranslateString( playerClass ), playerRank, name );
		        w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;

		        // Draw the name and class (force red for color)
                CG_DrawSmallStringColor( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, colorRed);

		        // Set the health
		        // rain - #480 - make sure it's the health for the right entity;
		        // if it's not, use the clientinfo health (which is updated
		        // by tinfo)
		        playerHealth = cgs.clientinfo[clientNum].health;

		        maxHealth = 100;

                // Draw the health bar
	            vec4_t bgcolor;

                // Scale
	            barFrac = (float)playerHealth / maxHealth;
	            if ( barFrac > 1.0 )
		            barFrac = 1.0;
	            else if ( barFrac < 0 )
		            barFrac = 0;

                // Set colors
	            c[0] = 1.0f;
	            c[1] = c[2] = barFrac;
	            c[3] = 0.25 + barFrac * 0.5;
	            Vector4Set( bgcolor, 1.f, 1.f, 1.f, 0.25f );

                // Draw the bar
	            CG_FilledBar( (Ccg_WideX(SCREEN_WIDTH) / 2) - 110/*w*/ / 2, 190, 110, 10, c, NULL, bgcolor, barFrac, 16 );

                // Reset color
	            trap_R_SetColor( NULL );
            }
        }
        return;
    }

    // Nearly dead players will be rendering third person,
    // so don't check this until after we do the above.
	if (cg.renderingThirdPerson)
		return;

	// Mine spotting - this is different than everything else
	if ( cg.crosshairMine > -1 ) {
		color = CG_FadeColor( cg.crosshairMineTime, 1000 );

		if( color ) {
			switch (cg.crosshairMineEntity->currentState.weapon) {
				default:
				case WP_LANDMINE:
					s = va("%s^7's mine", cgs.clientinfo[cg.crosshairMine].name);
					break;

				case WP_LANDMINE_BBETTY:
					s = va("%s^7's S-mine", cgs.clientinfo[cg.crosshairMine].name);
					break;

				case WP_LANDMINE_PGAS:
					s = va("%s^7's poison-gas mine", cgs.clientinfo[cg.crosshairMine].name);
					break;
					
				case WP_TRIPMINE:
					s = va("%s^7's tripmine", cgs.clientinfo[cg.crosshairMine].name);
					break;
			}

			w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;
			CG_DrawSmallString( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color[3] );
			cg.crosshairMine = -1;
			return;
		}
	}

	// Dynamite crosshair - timer bar + owner name
	if ( cg.crosshairDynamiteEntity ) {
		color = CG_FadeColor( cg.crosshairDynamiteTime, 1000 );

		if ( color && cg.crosshairDynamiteEntity->currentValid &&
		     cg.crosshairDynamiteEntity->currentState.eType == ET_MISSILE &&
		     cg.crosshairDynamiteEntity->currentState.weapon == WP_DYNAMITE &&
		     cg.crosshairDynamiteEntity->currentState.teamNum < 4 ) {
			centity_t *dynaEnt = cg.crosshairDynamiteEntity;
			int ownerClientNum = cg.crosshairDynamite;
			team_t dynaTeam = (team_t)dynaEnt->currentState.teamNum;
			team_t playerTeam = cgs.clientinfo[cg.snap->ps.clientNum].team;
			qboolean isTeammate = (qboolean)(playerTeam == dynaTeam);
			qboolean isSpectator = (qboolean)(playerTeam == TEAM_SPECTATOR);

			// Show owner name for teammates and spectators
			if ( (isTeammate || isSpectator) && ownerClientNum >= 0 && ownerClientNum < MAX_CLIENTS ) {
				s = va("%s^7's dynamite", cgs.clientinfo[ownerClientNum].name);
				w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;
				CG_DrawSmallString( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color[3] );
			}

			// Draw timer bar for everyone
			const int fuseTime = CG_DynamiteFuseTime(dynaEnt->currentState);
			const int remaining = CG_DynamiteRemaining(dynaEnt->currentState, fuseTime);
			const float timerFrac = static_cast<float>(remaining) / fuseTime;
			s = va("%is", static_cast<int>((remaining + 999LL) / 1000));
			w = CG_DrawStrlen(s) * SMALLCHAR_WIDTH;
			CG_DrawSmallString(int((Ccg_WideX(SCREEN_WIDTH) - w) / 2), 202, s, color[3]);

			vec4_t timerColor, timerBgColor;
			timerColor[0] = 1.0f - timerFrac;
			timerColor[1] = timerFrac;
			timerColor[2] = 0.0f;
			timerColor[3] = (0.25f + timerFrac * 0.5f) * color[3];
			Vector4Set( timerBgColor, 1.f, 1.f, 1.f, 0.25f * color[3] );

			CG_FilledBar( (Ccg_WideX(SCREEN_WIDTH) / 2) - 110 / 2, 190, 110, 10, timerColor, NULL, timerBgColor, timerFrac, 16 );
			trap_R_SetColor( NULL );

			cg.crosshairDynamiteEntity = NULL;
			return;
		}

		cg.crosshairDynamiteEntity = NULL;
	}

	// See if we're pointing at an entity
	dist = CG_ScanForCrosshairEntity(&zChange, &hitClient );

	// See if we should draw this
	color = CG_FadeColor( cg.crosshairClientTime, 1000 );
	if ( !color ) {
		trap_R_SetColor( NULL );
		return;
	}

    // Non-players (MAX_CLIENTS is the first non-client entity slot)
	if (cg.crosshairClientNum >= MAX_CLIENTS) {

        // Only players and shoutcasters see this
        if (cgs.clientinfo[cg.snap->ps.clientNum].team == TEAM_SPECTATOR && !cgs.clientinfo[cg.snap->ps.clientNum].shoutcaster)
            return;

        // Constructibles
		if( cg_entities[cg.crosshairClientNum].currentState.eType == ET_CONSTRUCTIBLE_MARKER ) {
            // Get the name of the constructible, or bail out
			s = Info_ValueForKey( CG_ConfigString( CS_CONSTRUCTION_NAMES ), va( "%i", cg.crosshairClientNum ) );
			if( *s ) {
				w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;
				CG_DrawSmallStringColor( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color );
			}

            // No health is needed for these, so we're done
			return;
		}

        // We only want tanks/movers past this point
        if (cg_entities[cg.crosshairClientNum].currentState.eType != ET_MOVER || !cg_entities[cg.crosshairClientNum].currentState.effect1Time)
            return;

        // Set health
		playerHealth = cg_entities[cg.crosshairClientNum].currentState.dl_intensity;
		maxHealth = 255;

        // Get the name of the mover, or bail out
		s = Info_ValueForKey( CG_ConfigString( CS_SCRIPT_MOVER_NAMES ), va( "%i", cg.crosshairClientNum ) );
		if (!*s) {
			return;
		}

		w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;
		CG_DrawSmallStringColor( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color );

    // Handle players
    } else {
        // Non-teammates
        if (cgs.clientinfo[cg.crosshairClientNum].team != cgs.clientinfo[cg.snap->ps.clientNum].team ) {
            // Disguised players
		    if (cg_entities[cg.crosshairClientNum].currentState.powerups & (1 << PW_OPS_DISGUISED)) {

                // Level 4 Field Ops support
			    if (cgs.clientinfo[cg.snap->ps.clientNum].team != TEAM_SPECTATOR &&
				    cgs.clientinfo[cg.snap->ps.clientNum].skill[SK_SIGNALS] >= 4 &&
				    (cgs.clientinfo[cg.snap->ps.clientNum].cls == PC_FIELDOPS ||
				    cvars::bg_skills.ivalue & SBS_FOPS)) {
				    s = CG_TranslateString( "Disguised Enemy!" );
				    w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;
				    CG_DrawSmallStringColor( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color );
				    return;
                }

                // Handle distance falloff
                if (dist <= 512 && !(cvars::bg_covertops.ivalue & COPS_DRAWNAME)) {
                    cg.crosshairClientTime = 0;
                    return;
                }

				// Determine player class
				playerClass = BG_ClassLetterForNumber( (cg_entities[ cg.crosshairClientNum ].currentState.powerups >> PW_OPS_CLASS_1) & 6 );

                // Get the correct name
				name = cgs.clientinfo[ cg.crosshairClientNum ].disguiseName;

                // Get player rank
				playerRank = cgs.clientinfo[cg.crosshairClientNum].team != TEAM_AXIS ? rankNames_Axis[cgs.clientinfo[cg.crosshairClientNum].disguiseRank] : rankNames_Allies[cgs.clientinfo[cg.crosshairClientNum].disguiseRank];

                // Construct name string
				s = va( "[%s] %s %s^7", CG_TranslateString( playerClass ), playerRank, name );
				w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;

				// Draw the name and class
                CG_DrawSmallString( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color[3] );

				// Set the health
				// rain - #480 - make sure it's the health for the right entity;
				// if it's not, use the clientinfo health (which is updated
				// by tinfo)
				if (cg.crosshairClientNum == cg.snap->ps.identifyClient) {
					playerHealth = cg.snap->ps.identifyClientHealth;
				} else {
					playerHealth = cgs.clientinfo[cg.crosshairClientNum].health;
				}

				maxHealth = 100;

            // Handle killer viewlock
            } else {
                if (cg.snap->ps.viewlocked != 7 || cg.snap->ps.viewlocked_entNum != cg.crosshairClientNum) {
                    cg.crosshairClientTime = 0;
                    return;
                }

				// Determine player class
				playerClass = BG_ClassLetterForNumber(cgs.clientinfo[cg.crosshairClientNum].cls);

                // Get the name
				name = cgs.clientinfo[cg.crosshairClientNum].name;

                // Get player rank
				playerRank = cgs.clientinfo[cg.crosshairClientNum].team != TEAM_AXIS ? rankNames_Axis[cgs.clientinfo[cg.crosshairClientNum].rank] : rankNames_Allies[cgs.clientinfo[cg.crosshairClientNum].rank];

                // Construct name string
				s = va( "[%s] %s %s^7", CG_TranslateString( playerClass ), playerRank, name );
				w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;

				// Draw the name and class (force red for color)
                CG_DrawSmallStringColor( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, colorRed);

				// Set the health
				// rain - #480 - make sure it's the health for the right entity;
				// if it's not, use the clientinfo health (which is updated
				// by tinfo)
				if (cg.crosshairClientNum == cg.snap->ps.identifyClient) {
					playerHealth = cg.snap->ps.identifyClientHealth;
				} else {
					playerHealth = cgs.clientinfo[cg.crosshairClientNum].health;
				}

				maxHealth = 100;
            }

        // Teammates
        } else {
		    // Determine player class
		    playerClass = BG_ClassLetterForNumber( cg_entities[ cg.crosshairClientNum ].currentState.teamNum );

            // Get the name
		    name = cgs.clientinfo[ cg.crosshairClientNum ].name;

            // Get the rank
		    playerRank = cgs.clientinfo[cg.crosshairClientNum].team == TEAM_AXIS ? rankNames_Axis[cgs.clientinfo[cg.crosshairClientNum].rank] : rankNames_Allies[cgs.clientinfo[cg.crosshairClientNum].rank];

            // Construct the name string
		    s = va( "[%s] %s %s", CG_TranslateString( playerClass ), playerRank, name );
		    w = CG_DrawStrlen( s ) * SMALLCHAR_WIDTH;

		    // Draw the name and class
		    CG_DrawSmallString( int((Ccg_WideX(SCREEN_WIDTH) / 2) - w / 2), 170, s, color[3] );

		    // Set the health
		    if( cg.crosshairClientNum == cg.snap->ps.identifyClient ) {
			    playerHealth = cg.snap->ps.identifyClientHealth;
		    } else {
			    playerHealth = cgs.clientinfo[ cg.crosshairClientNum ].health;
		    }

		    maxHealth = 100;

            // Check the proper max health
		    for( i = 0; i < MAX_CLIENTS; i++ ) {
			    if( !cgs.clientinfo[i].infoValid ) {
				    continue;
			    }

			    if( cgs.clientinfo[i].team != cgs.clientinfo[cg.snap->ps.clientNum].team ) {
				    continue;
			    }

			    if( cgs.clientinfo[i].cls != PC_MEDIC ) {
				    continue;
			    }

			    maxHealth += 10;

			    if( maxHealth >= 125 ) {
				    maxHealth = 125;
				    break;
			    }
		    }

            // More health for battle sense
		    if( cgs.clientinfo[ cg.crosshairClientNum ].skill[SK_BATTLE_SENSE] >= 3 ) {
			    maxHealth += 15;
		    }

            // Even more health for medics
		    if( cgs.clientinfo[ cg.crosshairClientNum ].cls == PC_MEDIC ) {
			    maxHealth = int(maxHealth * 1.12f);
		    }
        }
	}

    // Draw the health bar
	vec4_t bgcolor;

    // Scale
	barFrac = (float)playerHealth / maxHealth;
	if ( barFrac > 1.0 )
		barFrac = 1.0;
	else if ( barFrac < 0 )
		barFrac = 0;

    // Set colors
	c[0] = 1.0f;
	c[1] = c[2] = barFrac;
	c[3] = (0.25 + barFrac * 0.5) * color[3];
	Vector4Set( bgcolor, 1.f, 1.f, 1.f, .25f * color[3] );

    // Draw the bar
	CG_FilledBar( (Ccg_WideX(SCREEN_WIDTH) / 2) - 110/*w*/ / 2, 190, 110, 10, c, NULL, bgcolor, barFrac, 16 );

    // Reset color
	trap_R_SetColor( NULL );

	const auto &ammo = cg.tacticalAmmo;
	const playerState_t &ps = cg.snap->ps;
	// Additional readout for this Medic's current identified teammate only.
	if (cg_advancedHealthIndicator.integer && hitClient &&
	    cg.crosshairClientNum >= 0 && cg.crosshairClientNum < MAX_CLIENTS &&
	    cg.crosshairClientNum == ps.identifyClient && cg.crosshairClientTime == cg.time &&
	    ps.clientNum == cg.clientNum && ps.pm_type == PM_NORMAL &&
	    ps.stats[STAT_HEALTH] > 0 && !(ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) &&
	    ps.stats[STAT_PLAYER_CLASS] == PC_MEDIC &&
	    (ps.persistant[PERS_TEAM] == TEAM_AXIS || ps.persistant[PERS_TEAM] == TEAM_ALLIES) &&
	    cgs.clientinfo[cg.crosshairClientNum].infoValid &&
	    cgs.clientinfo[cg.crosshairClientNum].team == ps.persistant[PERS_TEAM]) {
		const int hp = ps.identifyClientHealth;
		const int meters = static_cast<int>(Distance(ps.origin, cg_entities[cg.crosshairClientNum].lerpOrigin) / OBJIND_UNITS_PER_METER + .5f);
		const bool showInjury = cg.injuryHud.expires > cg.time &&
			cg.injuryHud.clientNum == cg.crosshairClientNum;
		const char *const injuryLevels[] = {"", "Mild", "Moderate", "Severe"};
		char injuryText[96] = "";
		if (showInjury && cg.injuryHud.armSeverity > 0) {
			Q_strcat(injuryText, sizeof(injuryText),
				va("  Arm: %s", injuryLevels[cg.injuryHud.armSeverity]));
		}
		if (showInjury && cg.injuryHud.legSeverity > 0) {
			Q_strcat(injuryText, sizeof(injuryText),
				va("  Leg: %s", injuryLevels[cg.injuryHud.legSeverity]));
		}
		if (showInjury && cg.injuryHud.bleeding) {
			Q_strcat(injuryText, sizeof(injuryText), "  Bleeding");
		}
		vec4_t tint = {.42f, .90f, 1.f, color[3]};
		if (hp <= 25) Vector4Set(tint, 1.f, .32f, .32f, color[3]);
		else if (hp <= 50) Vector4Set(tint, 1.f, .78f, .25f, color[3]);
		else if (showInjury && (cg.injuryHud.armSeverity >= 2 || cg.injuryHud.legSeverity >= 2))
			Vector4Set(tint, 1.f, .65f, .25f, color[3]);
		const char *info = va("HP: %d  %d m%s", hp, meters, injuryText);
		const int width = CG_DrawStrlen(info) * SMALLCHAR_WIDTH;
		CG_DrawSmallStringColor(static_cast<int>((Ccg_WideX(SCREEN_WIDTH) - width) / 2), 204, info, tint);
	}
	if ( hitClient && ammo.expires > cg.time && ammo.clientNum == cg.crosshairClientNum &&
		ps.clientNum == cg.clientNum && ps.pm_type == PM_NORMAL &&
		!(ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) && ps.stats[STAT_PLAYER_CLASS] == PC_FIELDOPS &&
		cgs.clientinfo[ammo.clientNum].team == ps.persistant[PERS_TEAM] ) {
		const char *label = ammo.status == PARAZIT_AMMO_FULL ? "Ammo: Full" :
			ammo.status == PARAZIT_AMMO_LOW ? "Ammo: Low" : "Ammo: Sufficient";
		const char *text = CG_TranslateString( label );
		const int width = CG_DrawStrlen(text) * SMALLCHAR_WIDTH;
		vec4_t tint = { 0.42f, 0.90f, 1.0f, 1.0f };
		if ( ammo.status == PARAZIT_AMMO_LOW ) {
			Vector4Set( tint, 1.0f, 0.72f, 0.30f, 1.0f );
		}
		CG_DrawSmallStringColor( static_cast<int>((Ccg_WideX(SCREEN_WIDTH) - width) / 2),
			204, text, tint );
	}
}



//==============================================================================

/*
=================
CG_DrawSpectator
=================
*/
static void CG_DrawSpectator(void) {
	CG_DrawBigString( (Ccg_WideX(SCREEN_WIDTH) / 2) - 9 * 8, 440, CG_TranslateString( "SPECTATOR" ), 1.f );
}

/*
=================
CG_DrawVote
=================
*/
static void CG_DrawVote(void) {
	char	*s;
	char str1[32], str2[32];
	float color[4] = { 1, 1, 0, 1 };
	int		sec;

	if( cgs.complaintEndTime > cg.time && !cg.demoPlayback && cg_complaintPopUp.integer > 0 && cgs.complaintClient >= 0 ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = va( CG_TranslateString( "File complaint against %s for team-killing?" ), cgs.clientinfo[cgs.complaintClient].name);
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}

	if( cgs.applicationEndTime > cg.time && cgs.applicationClient >= 0 ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = va( CG_TranslateString( "Accept %s's application to join your fireteam?" ), cgs.clientinfo[cgs.applicationClient].name);
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}

	if( cgs.propositionEndTime > cg.time && cgs.propositionClient >= 0) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = va( CG_TranslateString( "Accept %s's proposition to invite %s to join your fireteam?" ), cgs.clientinfo[cgs.propositionClient2].name, cgs.clientinfo[cgs.propositionClient].name);
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}

	if ( cgs.invitationEndTime > cg.time && cgs.invitationClient >= 0 ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = va( CG_TranslateString( "Accept %s's invitation to join their fireteam?" ), cgs.clientinfo[cgs.invitationClient].name);
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}

	if ( cgs.autoFireteamEndTime > cg.time && cgs.autoFireteamNum == -1 ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = "Make Fireteam private?";
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}

	if ( cgs.autoFireteamCreateEndTime > cg.time && cgs.autoFireteamCreateNum == -1 ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = "Create a Fireteam?";
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}
	
	if ( cgs.autoFireteamJoinEndTime > cg.time && cgs.autoFireteamJoinNum == -1 ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		s = "Join a Fireteam?";
		CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

		s = va( CG_TranslateString( "Press '%s' for YES, or '%s' for No" ), str1, str2 );
		CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}
	

	if( cgs.voteTime ) {
		Q_strncpyz( str1, BindingFromName( "vote yes" ), 32 );
		Q_strncpyz( str2, BindingFromName( "vote no" ), 32 );

		// play a talk beep whenever it is modified
		if( cgs.voteModified ) {
			cgs.voteModified = qfalse;
		}

		sec = ( VOTE_TIME - ( cg.time - cgs.voteTime ) ) / 1000;
		if( sec <= 0 ) {
			return;     // Jaybird - #26 - stuck vote on connect
		}

		if( !Q_stricmpn( cgs.voteString, "kick", 4 ) ) {
			if( strlen( cgs.voteString ) > 5 ) {
				int nameindex;
				char buffer[ 128 ];
				Q_strncpyz( buffer, cgs.voteString + 5, sizeof( buffer ) );
				Q_CleanStr( buffer );

				for( nameindex = 0; nameindex < MAX_CLIENTS; nameindex++ ) {
					if( !cgs.clientinfo[ nameindex ].infoValid ) {
						continue;
					}

					if( !Q_stricmp( cgs.clientinfo[ nameindex ].cleanname, buffer ) ) {
						if( cgs.clientinfo[ nameindex ].team != TEAM_SPECTATOR && cgs.clientinfo[ nameindex ].team != cgs.clientinfo[ cg.clientNum ].team ) {
							return;
						}
					}
				}
			}
		}

		if ( !(cg.snap->ps.eFlags & EF_VOTED) ) {
			s = va( CG_TranslateString( "VOTE(%i): %s" ), sec, cgs.voteString);
			CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

			if( cgs.clientinfo[cg.clientNum].team != TEAM_AXIS && cgs.clientinfo[cg.clientNum].team != TEAM_ALLIES ) {
				s = CG_TranslateString( "Cannot vote as Spectator" );
			} else {
				s = va( CG_TranslateString( "YES(%s):%i, NO(%s):%i" ), str1, cgs.voteYes, str2, cgs.voteNo );
			}
			CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 60 );
			return;
		} else {
			s = va( CG_TranslateString( "YOU VOTED ON: %s" ), cgs.voteString);
			CG_DrawStringExt( 8, 200, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );

			s = va( CG_TranslateString( "Y:%i, N:%i" ), cgs.voteYes, cgs.voteNo );
			CG_DrawStringExt( 8, 214, s, color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 20 );
			return;
		}
	}

	if( cgs.complaintEndTime > cg.time && !cg.demoPlayback && cg_complaintPopUp.integer > 0 && cgs.complaintClient < 0 ) {
		if( cgs.complaintClient == -1 ) {
			s = "Your complaint has been filed";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
		if( cgs.complaintClient == -2 ) {
			s = "Complaint dismissed";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
		if( cgs.complaintClient == -3 ) {
			s = "Server Host cannot be complained against";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
		if( cgs.complaintClient == -4 ) {
			s = "You were team-killed by the Server Host";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
		if( cgs.complaintClient == -5 ) {
			s = "You were team-killed by a bot.";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
	}

	if( cgs.applicationEndTime > cg.time && cgs.applicationClient < 0 ) {
		if( cgs.applicationClient == -1 ) {
			s = "Your application has been submitted";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.applicationClient == -2 ) {
			s = "Your application failed";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.applicationClient == -3 ) {
			s = "Your application has been approved";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.applicationClient == -4 ) {
			s = "Your application reply has been sent";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
	}

	if( cgs.propositionEndTime > cg.time && cgs.propositionClient < 0) {
		if( cgs.propositionClient == -1 ) {
			s = "Your proposition has been submitted";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.propositionClient == -2 ) {
			s = "Your proposition was rejected";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.propositionClient == -3 ) {
			s = "Your proposition was accepted";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.propositionClient == -4 ) {
			s = "Your proposition reply has been sent";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}
	}

	if( cgs.invitationEndTime > cg.time && cgs.invitationClient < 0 ) {
		if( cgs.invitationClient == -1 ) {
			s = "Your invitation has been submitted";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qfalse, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.invitationClient == -2 ) {
			s = "Your invitation was rejected";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qfalse, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.invitationClient == -3 ) {
			s = "Your invitation was accepted";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qfalse, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.invitationClient == -4 ) {
			s = "Your invitation reply has been sent";
			CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qfalse, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
			return;
		}

		if( cgs.invitationClient < 0 ) {
			return;
		}
	}

	if( (cgs.autoFireteamEndTime > cg.time && cgs.autoFireteamNum == -2) || (cgs.autoFireteamCreateEndTime > cg.time && cgs.autoFireteamCreateNum == -2) || (cgs.autoFireteamJoinEndTime > cg.time && cgs.autoFireteamJoinNum == -2)) {
		s = "Response Sent";
		CG_DrawStringExt( 8, 200, CG_TranslateString( s ), color, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		return;
	}
}

/*
=================
CG_DrawIntermission
=================
*/
static void CG_DrawIntermission( void )
{
	// End-of-level autoactions
	if(!cg.demoPlayback) {
		static int doScreenshot = 0, doDemostop = 0;

		if(!cg.latchAutoActions) {
			cg.latchAutoActions = qtrue;

			if(cg_autoAction.integer & AA_SCREENSHOT) {
				doScreenshot = cg.time + 1000;
			}

			if(cg_autoAction.integer & AA_STATSDUMP) {
				CG_dumpStats_f();
			}

			if((cg_autoAction.integer & AA_DEMORECORD) &&
			  ((cgs.gametype == GT_WOLF_STOPWATCH && cgs.currentRound == 0) ||
			    cgs.gametype != GT_WOLF_STOPWATCH))
			{
				doDemostop = cg.time + 5000;	// stats should show up within 5 seconds
			}
		}

		if(doScreenshot > 0 && doScreenshot < cg.time) {
			CG_autoScreenShot_f();
			doScreenshot = 0;
		}

		if(doDemostop > 0 && doDemostop < cg.time) {
			trap_SendConsoleCommand("stoprecord\n");
			doDemostop = 0;
		}
	}

	// PARAZIT-Mod 4.2.0: Play of the Game cinematic replay takes priority
	// during the opening seconds of intermission, then normal debriefing resumes.
	if (CG_DrawParazitPotg()) return;

	// Intermission view
	CG_Debriefing_Draw();

/*	cg.scoreFadeTime = cg.time;
	CG_DrawScoreboard();
*/
}

/*
=================
CG_ActivateLimboMenu

NERVE - SMF
=================
*/
static void CG_ActivateLimboMenu(void) {
/*	static qboolean latch = qfalse;
	qboolean test;

	// should we open the limbo menu (make allowances for MV clients)
	test = ((cg.snap->ps.pm_flags & PMF_LIMBO) ||
			( (cg.mvTotalClients < 1 && (
				(cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR) ||
				(cg.warmup))
			  )
			&& cg.snap->ps.pm_type != PM_INTERMISSION ) );


	// auto open/close limbo mode
	if(cg_popupLimboMenu.integer && !cg.demoPlayback) {
		if(test && !latch) {			
			CG_LimboMenu_f();
			latch = qtrue;
		} else if(!test && latch && cg.showGameView) {
			CG_EventHandling(CGAME_EVENT_NONE, qfalse);
			latch = qfalse;
		}
	}*/
}

/*
=================
CG_DrawSpectatorMessage
=================
*/
static void CG_DrawSpectatorMessage( void ) {
	const char *str, *str2;
	float x, y;
	static int lastconfigGet = 0;

	if ( !cg_descriptiveText.integer )
		return;

	if ( !( cg.snap->ps.pm_flags & PMF_LIMBO || cgs.clientinfo[cg.clientNum].team == TEAM_SPECTATOR ) )
		return;

	if(cg.time - lastconfigGet > 1000) {
		Controls_GetConfig();

		lastconfigGet = cg.time;
	}

	x = (cg.snap->ps.pm_flags & PMF_LIMBO) ? 170 : 80;
	y = 408;

	y -= 2 * TINYCHAR_HEIGHT;

	str2 = BindingFromName( "openlimbomenu" );
	if ( !Q_stricmp( str2, "(openlimbomenu)" ) ) {
		str2 = "ESCAPE";
	}
	str = va( CG_TranslateString( "Press %s to open Limbo Menu" ), str2 );
    CG_DrawStringExt( 8, 154, str, colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );

	str2 = BindingFromName( "+attack" );
	str = va( CG_TranslateString( "Press %s to follow next player" ), str2 );
	CG_DrawStringExt( 8, 166, str, colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );

	str2 = BindingFromName( "+attack2" );
	str = va( CG_TranslateString( "Press %s to follow previous player" ), str2 );
	CG_DrawStringExt( 8, 178, str, colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );
    if (cgs.sv_multiView && cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR &&
        !(cg.snap->ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) && !cg.snap->ps.powerups[PW_BLACKOUT])
        CG_DrawStringExt(8, 190, "MultiView: /mvactivate  /mvadd ID  /mvnone",
            colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0);

#ifdef MV_SUPPORT
	str2 = BindingFromName( "mvactivate" );
	str = va( CG_TranslateString( "- Press %s to %s multiview mode" ), str2, ((cg.mvTotalClients > 0) ? "disable" : "activate") );
	CG_DrawStringExt( x, y, str, colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0 );
	y += TINYCHAR_HEIGHT;
#endif
}


float CG_CalculateReinfTime_Float( qboolean menu ) {
	team_t team; 
	int dwDeployTime; 

	if( menu ) {
		if(cgs.clientinfo[cg.clientNum].team == TEAM_SPECTATOR) {
			team = cgs.ccSelectedTeam == 0 ? TEAM_AXIS : TEAM_ALLIES;
		} else {
			team = cgs.clientinfo[cg.clientNum].team;
		}
	} else {
		team = cgs.clientinfo[cg.snap->ps.clientNum].team;
	}

	dwDeployTime = (team == TEAM_AXIS) ? cg_redlimbotime.integer : cg_bluelimbotime.integer;
	return (1 + (dwDeployTime - ((cgs.aReinfOffset[team] + cg.time - cgs.levelStartTime) % dwDeployTime)) * 0.001f);
}

int CG_CalculateReinfTime( qboolean menu ) {
	return((int)CG_CalculateReinfTime_Float( menu ));
}


/*
=================
CG_DrawLimboMessage
=================
*/

#define INFOTEXT_STARTX	8

static void CG_DrawLimboMessage( void ) {
	const char *str; 
	playerState_t *ps;
	int y = 118;


	ps = &cg.snap->ps;

	if ( ps->stats[STAT_HEALTH] > 0 ) {
		return;
	}

	if( cg.snap->ps.pm_flags & PMF_LIMBO || cgs.clientinfo[cg.clientNum].team == TEAM_SPECTATOR ) {
		return;
	}

	if( cg_descriptiveText.integer ) {
		str = CG_TranslateString( "You are wounded and waiting for a medic." );
        CG_DrawStringExt( INFOTEXT_STARTX, y, str, colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		y += 12;

		if( cgs.gametype == GT_WOLF_LMS ) {
			trap_R_SetColor( NULL );
			return;
		}

		str = CG_TranslateString( "Press JUMP to go into reinforcement queue." );
        CG_DrawStringExt( INFOTEXT_STARTX, y, str, colorWhite, qtrue, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
		y += 12;
	} else if( cgs.gametype == GT_WOLF_LMS ) {
		trap_R_SetColor( NULL );
		return;
	}

	// JPW NERVE
	str = (ps->persistant[PERS_RESPAWNS_LEFT] == 0) ? CG_TranslateString("^7No more reinforcements this round.") : va(CG_TranslateString("^7Reinforcements deploy in ^3%d ^7seconds."), CG_CalculateReinfTime( qfalse ));
    CG_DrawStringExt( INFOTEXT_STARTX, y, str, colorWhite, qfalse, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80 );
	y += 12;
	// jpw

	trap_R_SetColor( NULL );
}
// -NERVE - SMF

/*
=================
CG_DrawFollow
=================
*/
static qboolean CG_DrawFollow(void)
{
	char deploytime[128];

	// MV following info for mainview
	if(CG_ViewingDraw()) {
		return(qtrue);
	}

	if(!(cg.snap->ps.pm_flags & PMF_FOLLOW)) {
		return(qfalse);
	}

	// if in limbo, show different follow message 
	if(cg.snap->ps.pm_flags & PMF_LIMBO) {
		if(cgs.gametype != GT_WOLF_LMS) {
			if( cg.snap->ps.persistant[PERS_RESPAWNS_LEFT] == 0 ) {
				if( cg.snap->ps.persistant[PERS_RESPAWNS_PENALTY] >= 0 ) {
					int deployTime = (cgs.clientinfo[cg.snap->ps.clientNum].team == TEAM_AXIS) ? cg_redlimbotime.integer : cg_bluelimbotime.integer;

					deployTime = int(deployTime * 0.001f);

					sprintf(deploytime, CG_TranslateString("^7Bonus Life! Deploying in ^3%d ^7seconds"), CG_CalculateReinfTime(qfalse) + cg.snap->ps.persistant[PERS_RESPAWNS_PENALTY] * deployTime );
				} else {
					sprintf(deploytime, "%s", CG_TranslateString("^7No more deployments this round"));
				}
			} else {
				sprintf(deploytime, CG_TranslateString("^7Deploying in ^3%d ^7seconds"), CG_CalculateReinfTime(qfalse));
			}

			CG_DrawStringExt(INFOTEXT_STARTX, 118, deploytime, colorWhite, qfalse, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80);
		}

		// Don't display if you're following yourself
		if(cg.snap->ps.clientNum != cg.clientNum) {
			sprintf(deploytime, "^7(%s %s %s ^7[%s])", CG_TranslateString("Following"),
					cgs.clientinfo[cg.snap->ps.clientNum].team == TEAM_ALLIES ? rankNames_Allies[cgs.clientinfo[cg.snap->ps.clientNum].rank] : rankNames_Axis[cgs.clientinfo[cg.snap->ps.clientNum].rank],
					cgs.clientinfo[cg.snap->ps.clientNum].name,
					BG_ClassnameForNumber(cgs.clientinfo[cg.snap->ps.clientNum].cls));

			CG_DrawStringExt( INFOTEXT_STARTX, 130, deploytime, colorWhite, qfalse, qtrue, TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 80);
		}
	} else {
		CG_DrawStringExt( INFOTEXT_STARTX, 118, va("^7Following %s %s ^7[%s]",
					cgs.clientinfo[cg.snap->ps.clientNum].team == TEAM_ALLIES ? rankNames_Allies[cgs.clientinfo[cg.snap->ps.clientNum].rank] : rankNames_Axis[cgs.clientinfo[cg.snap->ps.clientNum].rank],
					cgs.clientinfo[cg.snap->ps.clientNum].name, BG_ClassnameForNumber(cgs.clientinfo[cg.snap->ps.clientNum].cls)),
					colorWhite, qfalse, qtrue, /*BIGCHAR_WIDTH/2*/TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0);
	}

	return(qtrue);
}


/*
=================
CG_DrawWarmup
=================
*/
static void CG_DrawWarmup( void ) {
#if 0 // MIKE TODO: delete this crud once warmup overhaul complete
	int			w;
	int			sec;
	int			cw;
	const char	*s, *s1, *s2;

	sec = cg.warmup;
	if(!sec) {
		if((cgs.gamestate == GS_WARMUP && !cg.warmup) || cgs.gamestate == GS_WAITING_FOR_PLAYERS) {
			cw = 10;

			s1 = va( CG_TranslateString( "^3WARMUP:^7 Waiting on ^2%i^7 %s" ), cgs.minclients, cgs.minclients == 1 ? "player" : "players" );
			w = CG_DrawStrlen( s1 );
			CG_DrawStringExt(320 - w * 12/2, 188, s1, colorWhite, qfalse, qtrue, 12, 18, 0);

			if(!cg.demoPlayback && cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR &&
			  (!(cg.snap->ps.pm_flags & PMF_FOLLOW) || (cg.snap->ps.pm_flags & PMF_LIMBO))) {
				char str1[32];
				Q_strncpyz( str1, BindingFromName( "ready" ), 32 );
				if( !Q_stricmp( str1, "(?" "?" "?)" ) ) {
					s2 = CG_TranslateString( "Type ^3\\ready^* in the console to start" );
				} else {
					s2 = va( "Press ^3%s^* to start", str1 );
					s2 = CG_TranslateString( s2 );
				}				
				w = CG_DrawStrlen( s2 );
				CG_DrawStringExt(320 - w * cw/2, 208, s2, colorWhite, qfalse, qtrue, cw, (int)(cw * 1.5), 0);
			}
	
/*	if ( !sec ) {
		if ( cgs.gamestate == GS_WAITING_FOR_PLAYERS ) {
			cw = 10;

			s = CG_TranslateString( "Game Stopped - Waiting for more players" );

			w = CG_DrawStrlen( s );
			CG_DrawStringExt( 320 - w * 6, 120, s, colorWhite, qfalse, qtrue, 12, 18, 0 );

			if( cg_gameType.integer != GT_WOLF_LMS ) {
			s1 = va( CG_TranslateString( "Waiting for %i players" ), cgs.minclients );
			s2 = CG_TranslateString( "or call a vote to start the match" );

			w = CG_DrawStrlen( s1 );
			CG_DrawStringExt( 320 - w * cw/2, 160, s1, colorWhite, 
				qfalse, qtrue, cw, (int)(cw * 1.5), 0 );

			w = CG_DrawStrlen( s2 );
			CG_DrawStringExt( 320 - w * cw/2, 180, s2, colorWhite, 
				qfalse, qtrue, cw, (int)(cw * 1.5), 0 );
			}
*/
			return;
		}

		return;
	}

	sec = ( sec - cg.time ) / 1000;
	if ( sec < 0 ) {
		sec = 0;
	}

		s = va( "%s %i", CG_TranslateString( "(WARMUP) Match begins in:" ), sec + 1 );

	w = CG_DrawStrlen( s );
	CG_DrawStringExt( 320 - w * 6, 120, s, colorYellow, qfalse, qtrue, 12, 18, 0 );

	// NERVE - SMF - stopwatch stuff
	s1 = "";
	s2 = "";

	if ( cgs.gametype == GT_WOLF_STOPWATCH ) {
		const char	*cs;
		int		defender;

		s = va( "%s %i", CG_TranslateString( "Stopwatch Round" ), cgs.currentRound + 1 );

		cs = CG_ConfigString( CS_MULTI_INFO );
		defender = atoi( Info_ValueForKey( cs, "defender" ) );

		if ( !defender ) {
			if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_AXIS ) {
				if ( cgs.currentRound == 1 ) {
					s1 = "You have been switched to the Axis team";
					s2 = "Keep the Allies from beating the clock!";
				}
				else {
					s1 = "You are on the Axis team";
				}
			}
			else if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_ALLIES ) {
				if ( cgs.currentRound == 1 ) {
					s1 = "You have been switched to the Allied team";
					s2 = "Try to beat the clock!";
				}
				else {
					s1 = "You are on the Allied team";
				}
			}
		}
		else {
			if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_AXIS ) {
				if ( cgs.currentRound == 1 ) {
					s1 = "You have been switched to the Axis team";
					s2 = "Try to beat the clock!";
				}
				else {
					s1 = "You are on the Axis team";
				}
			}
			else if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_ALLIES ) {
				if ( cgs.currentRound == 1 ) {
					s1 = "You have been switched to the Allied team";
					s2 = "Keep the Axis from beating the clock!";
				}
				else {
					s1 = "You are on the Allied team";
				}
			}
		}

		if ( strlen( s1 ) )
			s1 = CG_TranslateString( s1 );

		if ( strlen( s2 ) )
			s2 = CG_TranslateString( s2 );

		cw = 10;

		w = CG_DrawStrlen( s );
		CG_DrawStringExt( 320 - w * cw/2, 140, s, colorWhite, 
			qfalse, qtrue, cw, (int)(cw * 1.5), 0 );

		w = CG_DrawStrlen( s1 );
		CG_DrawStringExt( 320 - w * cw/2, 160, s1, colorWhite, 
			qfalse, qtrue, cw, (int)(cw * 1.5), 0 );

		w = CG_DrawStrlen( s2 );
		CG_DrawStringExt( 320 - w * cw/2, 180, s2, colorWhite, 
			qfalse, qtrue, cw, (int)(cw * 1.5), 0 );
	}
#endif
}

//==================================================================================

/*
=================
CG_DrawFlashFade
=================
*/
static void CG_DrawFlashFade( void ) {
	static int lastTime;
	int elapsed, time;
	vec4_t col;
	qboolean fBlackout = (int_ui_blackout.integer > 0) ? qtrue : qfalse;

	if (cgs.fadeStartTime + cgs.fadeDuration < cg.time) {
		cgs.fadeAlphaCurrent = cgs.fadeAlpha;
	} else if (cgs.fadeAlphaCurrent != cgs.fadeAlpha) {
		elapsed = (time = trap_Milliseconds()) - lastTime;	// we need to use trap_Milliseconds() here since the cg.time gets modified upon reloading
		lastTime = time;
		if (elapsed < 500 && elapsed > 0) {
			if (cgs.fadeAlphaCurrent > cgs.fadeAlpha) {
				cgs.fadeAlphaCurrent -= ((float)elapsed/(float)cgs.fadeDuration);
				if (cgs.fadeAlphaCurrent < cgs.fadeAlpha)
					cgs.fadeAlphaCurrent = cgs.fadeAlpha;
			} else {
				cgs.fadeAlphaCurrent += ((float)elapsed/(float)cgs.fadeDuration);
				if (cgs.fadeAlphaCurrent > cgs.fadeAlpha)
					cgs.fadeAlphaCurrent = cgs.fadeAlpha;
			}
		}
	}

	// OSP - ugh, have to inform the ui that we need to remain blacked out (or not)
	if(int_ui_blackout.integer == 0) {
		if(cg.mvTotalClients < 1 && cg.snap->ps.powerups[PW_BLACKOUT] > 0) {
			trap_Cvar_Set("ui_blackout", va("%d", cg.snap->ps.powerups[PW_BLACKOUT]));
		}
	} else if(cg.snap->ps.powerups[PW_BLACKOUT] == 0 || cg.mvTotalClients > 0) {
		trap_Cvar_Set("ui_blackout", "0");
	}

	// now draw the fade
	if(cgs.fadeAlphaCurrent > 0.0 || fBlackout) {
		VectorClear( col );
		col[3] = (fBlackout) ? 1.0f : cgs.fadeAlphaCurrent;
		CG_FillRect( -10, -10, Ccg_WideX(SCREEN_WIDTH) + 10, SCREEN_HEIGHT + 10, col );

		//bani - #127 - bail out if we're a speclocked spectator with cg_draw2d = 0
		if( cgs.clientinfo[ cg.clientNum ].team == TEAM_SPECTATOR && !cg_draw2D.integer ) {
			return;
		}

		// OSP - Show who is speclocked
		if(fBlackout) {
			int i, nOffset = 90;
			char *str, *format = "The %s team is speclocked!";
			char *teams[TEAM_NUM_TEAMS] = { "??", "AXIS", "ALLIES", "???" };
			float color[4] = { 1, 1, 0, 1 };

			for(i=TEAM_AXIS; i<=TEAM_ALLIES; i++) {
				if(cg.snap->ps.powerups[PW_BLACKOUT] & i) {
					str = va(format, teams[i]);
					CG_DrawStringExt(INFOTEXT_STARTX, nOffset, str, color, qtrue, qfalse, 10, 10, 0);
					nOffset += 12;
				}
			}
		}
	}
}



/*
==============
CG_DrawFlashZoomTransition
	hide the snap transition from regular view to/from zoomed

  FIXME: TODO: use cg_fade?
==============
*/
static void CG_DrawFlashZoomTransition(void) {
	vec4_t	color;
	float	frac;
	int		fadeTime;

	if (!cg.snap)
		return;

	if( BG_PlayerMounted( cg.snap->ps.eFlags ) ) {
		// don't draw when on mg_42
		// keep the timer fresh so when you remove yourself from the mg42, it'll fade
		cg.zoomTime = cg.time;
		return;
	}

	if( cg.renderingThirdPerson ) {
		return;
	}

	fadeTime = 400;

	frac = cg.time - cg.zoomTime;

	if(frac < fadeTime) {
		frac = frac/(float)fadeTime;
		Vector4Set( color, 0, 0, 0, 1.0f - frac );
		CG_FillRect( -10, -10, Ccg_WideX(SCREEN_WIDTH) + 10, SCREEN_HEIGHT + 10, color );
	}
}



/*
=================
CG_DrawFlashDamage
=================
*/
static void CG_DrawFlashDamage( void ) {
	vec4_t		col;
	float		redFlash;

	if (!cg.snap)
		return;

	if (cg.v_dmg_time > cg.time) {
		redFlash = fabs(cg.v_dmg_pitch * ((cg.v_dmg_time - cg.time) / DAMAGE_TIME));

		// blend the entire screen red
		if (redFlash > 5)
			redFlash = 5;

		VectorSet( col, 0.2, 0, 0 );
		col[3] =  0.7 * (redFlash/5.0) * ((cg_bloodFlash.value > 1.0) ? 1.0 :
												(cg_bloodFlash.value < 0.0) ? 0.0 :
																			  cg_bloodFlash.value);

		CG_FillRect( -10, -10, Ccg_WideX(SCREEN_WIDTH) + 10, SCREEN_HEIGHT + 10, col );
	}
}


/*
=================
CG_DrawFlashFire
=================
*/
static void CG_DrawFlashFire( void ) {
	vec4_t		col={1,1,1,1};
	float		alpha, max, f;

	if (!cg.snap)
		return;

	if ( cg.renderingThirdPerson ) {
		return;
	}

	if (!cg.snap->ps.onFireStart) {
		cg.v_noFireTime = cg.time;
		return;
	}

	alpha = (float)((FIRE_FLASH_TIME-1000) - (cg.time - cg.snap->ps.onFireStart))/(FIRE_FLASH_TIME-1000);
	if (alpha > 0) {
		if (alpha >= 1.0) {
			alpha = 1.0;
		}

		// fade in?
		f = (float)(cg.time - cg.v_noFireTime)/FIRE_FLASH_FADEIN_TIME;
		if (f >= 0.0 && f < 1.0)
			alpha = f;

		max = 0.5 + 0.5*sin((float)((cg.time/10)%1000)/1000.0);
		if (alpha > max)
			alpha = max;
		col[0] = alpha;
		col[1] = alpha;
		col[2] = alpha;
		col[3] = alpha;
		trap_R_SetColor( col );
		CG_DrawPic( -10, -10, Ccg_WideX(SCREEN_WIDTH) + 10, SCREEN_HEIGHT + 10, cgs.media.viewFlashFire[(cg.time/50)%16] );
		trap_R_SetColor( NULL );

		trap_S_AddLoopingSound( cg.snap->ps.origin, vec3_origin, cgs.media.flameSound, (int)(255.0*alpha), 0 );
		trap_S_AddLoopingSound( cg.snap->ps.origin, vec3_origin, cgs.media.flameCrackSound, (int)(255.0*alpha), 0 );
	} else {
		cg.v_noFireTime = cg.time;
	}
}



/*
==============
CG_DrawFlashBlendBehindHUD
	screen flash stuff drawn first (on top of world, behind HUD)
==============
*/
static void CG_DrawFlashBlendBehindHUD(void) {
	CG_DrawFlashZoomTransition();
	CG_DrawFlashFade();
}


/*
=================
CG_DrawFlashBlend
	screen flash stuff drawn last (on top of everything)
=================
*/
static void CG_DrawFlashBlend( void ) {
	// Gordon: no flash blends if in limbo or spectator, and in the limbo menu
	if( (cg.snap->ps.pm_flags & PMF_LIMBO || cgs.clientinfo[cg.clientNum].team == TEAM_SPECTATOR) && cg.showGameView ) {
		return;
	}

	CG_DrawFlashFire();
	CG_DrawFlashDamage();
}

/*
=================
CG_WorldCoordToScreenCoordFloat

Projects a 3D world point to 2D screen coordinates.
Returns qtrue if the point is in front of the camera.
=================
*/
static qboolean CG_WorldCoordToScreenCoordFloat( vec3_t point, float *x, float *y ) {
	vec3_t trans;
	float  xc, yc;
	float  px, py;
	float  z;

	px = tanf( DEG2RAD( cg.refdef.fov_x ) * 0.5f );
	py = tanf( DEG2RAD( cg.refdef.fov_y ) * 0.5f );

	VectorSubtract( point, cg.refdef.vieworg, trans );

	xc = 640.0f * 0.5f;
	yc = 480.0f * 0.5f;

	z = DotProduct( trans, cg.refdef.viewaxis[0] );
	if ( z < 0.1f )
		return qfalse;

	px *= z;
	py *= z;
	if ( px == 0.f || py == 0.f )
		return qfalse;

	*x = xc - ( DotProduct( trans, cg.refdef.viewaxis[1] ) * xc ) / px;
	*y = yc - ( DotProduct( trans, cg.refdef.viewaxis[2] ) * yc ) / py;
	*x = Ccg_WideX( *x );

	return qtrue;
}

/*
=================
CG_DrawObjectiveIndicators / CG_WorldCoordToScreenCoordForObjective constants
=================
*/

#define OBJIND_DIST_TEXT_MIN     0.12f
#define OBJIND_DIST_TEXT_MAX     0.20f
#define OBJIND_EDGE_MARGIN       18.0f  // px from screen border for edge-pinned indicators

/*
=================
CG_WorldCoordToScreenCoordForObjective

Like CG_WorldCoordToScreenCoordFloat but also handles objectives that are behind
the camera:
 - In front (z > 0):  normal projection, result clamped to screen edge with margin.
 - Behind  (z <= 0):  the 2D screen-plane direction to the objective is used to
                      find the screen-edge intersection, so the icon always appears
                      on the correct edge (e.g. behind-left → left edge).
Sets *onEdge = qtrue when the result was clamped/pinned to a screen border.
When *onEdge is true the caller should skip distance text (it would be misleading
on an edge arrow).
Returns qfalse only when the vector is degenerate (player standing inside entity).
=================
*/

static qboolean CG_WorldCoordToScreenCoordForObjective( vec3_t point, float *x, float *y, qboolean *onEdge ) {
	vec3_t trans;
	float  xc, yc, screenW;
	float  px, py, z;

	px = tanf( DEG2RAD( cg.refdef.fov_x ) * 0.5f );
	py = tanf( DEG2RAD( cg.refdef.fov_y ) * 0.5f );
	if ( px == 0.f || py == 0.f )
		return qfalse;

	VectorSubtract( point, cg.refdef.vieworg, trans );
	if ( VectorLength( trans ) < 0.1f )
		return qfalse;

	xc      = 640.0f * 0.5f;
	yc      = 480.0f * 0.5f;
	screenW = Ccg_WideX( 640.0f );
	*onEdge = qfalse;

	z = DotProduct( trans, cg.refdef.viewaxis[0] );

	if ( z > 0.1f ) {
		// Normal in-front projection
		*x = Ccg_WideX( xc - ( DotProduct( trans, cg.refdef.viewaxis[1] ) * xc ) / ( px * z ) );
		*y = yc           - ( DotProduct( trans, cg.refdef.viewaxis[2] ) * yc ) / ( py * z );
	} else {
		// Behind camera: derive direction from the 2D screen-plane components.
		// viewaxis[1] points LEFT, viewaxis[2] points UP.
		// Map to screen-right/down: dx = -(left), dy = -(up)
		float s   = DotProduct( trans, cg.refdef.viewaxis[1] );
		float u   = DotProduct( trans, cg.refdef.viewaxis[2] );
		float dx  = -s;
		float dy  = -u;
		float len = sqrtf( dx * dx + dy * dy );

		if ( len < 0.01f ) {
			// Directly behind with no lateral offset: default to bottom-centre
			*x = screenW * 0.5f;
			*y = 480.0f - OBJIND_EDGE_MARGIN;
			*onEdge = qtrue;
			return qtrue;
		}

		dx /= len;
		dy /= len;

		// Find the t that first hits the horizontal or vertical screen edge
		float hHalf = screenW * 0.5f - OBJIND_EDGE_MARGIN;
		float vHalf = yc - OBJIND_EDGE_MARGIN;
		float tx    = ( fabsf( dx ) > 0.001f ) ? hHalf / fabsf( dx ) : 1e9f;
		float ty    = ( fabsf( dy ) > 0.001f ) ? vHalf / fabsf( dy ) : 1e9f;
		float t     = ( tx < ty ) ? tx : ty;

		*x = screenW * 0.5f + t * dx;
		*y = 480.0f  * 0.5f + t * dy;
		*onEdge = qtrue;
		return qtrue;
	}

	// Clamp in-front coords that project outside the viewport
	{
		float xmin = OBJIND_EDGE_MARGIN, xmax = screenW - OBJIND_EDGE_MARGIN;
		float ymin = OBJIND_EDGE_MARGIN, ymax = 480.0f - OBJIND_EDGE_MARGIN;
		if ( *x < xmin ) { *x = xmin; *onEdge = qtrue; }
		if ( *x > xmax ) { *x = xmax; *onEdge = qtrue; }
		if ( *y < ymin ) { *y = ymin; *onEdge = qtrue; }
		if ( *y > ymax ) { *y = ymax; *onEdge = qtrue; }
	}

	return qtrue;
}

/*
=================
CG_DrawObjectiveIndicators

Draws world-space icons for active objectives (explosives, constructibles, tanks,
capture points). Icons are shown through walls at reduced alpha, and at full alpha
when in line of sight. Set cg_objectiveIndicatorMaxDist > 0 to limit visibility range.
Indicators are hidden within 1 metre of the player. When an objective is behind the
player the icon is pinned to the nearest screen edge.
=================
*/

static void CG_DrawObjectiveIndicators( void ) {
	int           num;
	centity_t     *cent;
	float         sx, sy;
	float         alpha, size;
	vec4_t        color;
	qhandle_t     icon;
	trace_t       trace;
	int           playerTeam;
	float         dist;
	float         maxDist;
	vec3_t        dir;
	int           eType;
	int           objTeam;
	char          distStr[16];
	float         textScale;
	float         textW;
	qboolean      onEdge;

	if ( !cg.snap )
		return;

	playerTeam = cg.snap->ps.persistant[PERS_TEAM];
	if ( playerTeam != TEAM_AXIS && playerTeam != TEAM_ALLIES )
		return;

	maxDist = cg_objectiveIndicatorMaxDist.value;

	for ( num = 0; num < cg.snap->numEntities; num++ ) {
		cent = &cg_entities[cg.snap->entities[num].number];
		eType = cent->currentState.eType;

		if ( eType != ET_EXPLOSIVE_INDICATOR &&
		     eType != ET_CONSTRUCTIBLE_INDICATOR &&
		     eType != ET_TANK_INDICATOR &&
		     eType != ET_TANK_INDICATOR_DEAD &&
		     eType != ET_TRAP &&
		     eType != ET_WOLF_OBJECTIVE ) {
			continue;
		}

		// Distance check
		VectorSubtract( cent->lerpOrigin, cg.refdef.vieworg, dir );
		dist = VectorLength( dir );
		// Hide when closer than 1 metre — the icon would just clutter the screen
		if ( dist < OBJIND_UNITS_PER_METER )
			continue;
		if ( maxDist > 0.f && dist > maxDist )
			continue;

		if ( !CG_WorldCoordToScreenCoordForObjective( cent->lerpOrigin, &sx, &sy, &onEdge ) )
			continue;

		// Determine icon per objective type
		if ( eType == ET_WOLF_OBJECTIVE || eType == ET_TRAP ) {
			// Capture-and-Hold checkpoint flag. WCP_ANIM_* states in s.frame:
			//   0 = NOFLAG (neutral)   1/3/7 = axis owns   2/4/8 = allies owns
			//   5/6 = transitioning (both can capture)
			int frame = cent->currentState.frame;
			if ( frame == 1 || frame == 3 || frame == 7 ) {
				objTeam = TEAM_AXIS;
			} else if ( frame == 2 || frame == 4 || frame == 8 ) {
				objTeam = TEAM_ALLIES;
			} else {
				objTeam = TEAM_FREE;   // neutral / transitioning
			}
			if ( objTeam == TEAM_FREE ) {
				icon = cgs.media.objectiveIndicatorRegroupShader;  // neutral: go capture
			} else if ( objTeam == playerTeam ) {
				icon = cgs.media.objectiveIndicatorDefendShader;   // ours: defend it
			} else {
				icon = cgs.media.objectiveIndicatorAttackShader;   // enemy holds: go take it
			}
		} else if ( eType == ET_TANK_INDICATOR_DEAD ) {
			// Destroyed tank: only relevant to same-team engineers (repair it).
			if ( (int)cent->currentState.teamNum != playerTeam ) {
				continue;  // nothing actionable for the enemy
			}
			icon = cgs.media.objectiveIndicatorConstructShader;  // repair/rebuild
		} else if ( eType == ET_TANK_INDICATOR ) {
			if ( (int)cent->currentState.teamNum == playerTeam ) {
				icon = cgs.media.objectiveIndicatorEscortShader;   // escort our tank
			} else {
				icon = cgs.media.objectiveIndicatorDestroyShader;  // destroy enemy tank
			}
		} else if ( eType == ET_CONSTRUCTIBLE_INDICATOR ) {
			if ( (int)cent->currentState.teamNum == playerTeam ) {
				icon = cgs.media.objectiveIndicatorConstructShader; // build/repair ours
			} else {
				icon = cgs.media.objectiveIndicatorDestroyShader;   // blow up theirs
			}
		} else {
			// ET_EXPLOSIVE_INDICATOR: teamNum = team that OWNS the targeted constructible.
			// If it's ours → enemy placed dynamite on our objective → DEFUSE it.
			// If it's theirs → our team placed dynamite on their objective → press the attack.
			if ( (int)cent->currentState.teamNum == playerTeam ) {
				// Enemy placed dynamite on our objective — defuse it
				icon = cgs.media.objectiveIndicatorDefendShader;
			} else {
				// Our team placed dynamite on enemy objective — keep attacking
				icon = cgs.media.objectiveIndicatorAttackShader;
			}
		}

		// Line-of-sight trace: full alpha if visible, reduced if through wall
		CG_Trace( &trace, cg.refdef.vieworg, NULL, NULL, cent->lerpOrigin, -1, CONTENTS_SOLID );
		alpha = ( trace.fraction >= 1.0f ) ? 1.0f : 0.35f;

		// Distance-based scale: base 18px, clamped [10, 24]
		size = 18.0f * ( 300.0f / ( dist > 1.0f ? dist : 1.0f ) );
		if ( size < 10.0f ) size = 10.0f;
		if ( size > 24.0f ) size = 24.0f;

		// Subtle pulse
		alpha *= 0.8f + 0.2f * sinf( cg.time * 0.003f );

		color[0] = 1.0f;
		color[1] = 1.0f;
		color[2] = 1.0f;
		color[3] = alpha;

		trap_R_SetColor( color );
		CG_DrawPic( sx - size * 0.5f, sy - size * 0.5f, size, size, icon );
		trap_R_SetColor( NULL );

		// Distance label below the icon — only when cvar >= 2 and not edge-pinned
		if ( cg_drawObjectiveIndicators.integer >= 2 && !onEdge ) {
			Com_sprintf( distStr, sizeof( distStr ), "%im", (int)( dist / OBJIND_UNITS_PER_METER + 0.5f ) );
			textScale = size * 0.011f;   // scale text proportionally to icon
			if ( textScale < OBJIND_DIST_TEXT_MIN ) textScale = OBJIND_DIST_TEXT_MIN;
			if ( textScale > OBJIND_DIST_TEXT_MAX ) textScale = OBJIND_DIST_TEXT_MAX;
			textW = (float)CG_Text_Width_Ext( distStr, textScale, 0, &cgs.media.limboFont2 );
			color[3] = alpha;
			// +8px gap below icon bottom so text doesn't overlap with the icon
			CG_Text_Paint_Ext( sx - textW * 0.5f, sy + size * 0.5f + 8.0f, textScale, textScale, color, distStr, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont2 );
		}
	}
}

// NERVE - SMF
/*
=================
CG_DrawObjectiveInfo
=================
*/
#define OID_LEFT	10
#define OID_TOP		360

void CG_ObjectivePrint( const char *str, int charWidth ) {
	char	*s;
	int		i, len;						// NERVE - SMF
	qboolean neednewline = qfalse;		// NERVE - SMF

	if( cg.centerPrintTime ) {
		return;
	}

	s = CG_TranslateString( str );

	Q_strncpyz( cg.oidPrint, s, sizeof(cg.oidPrint) );

	// NERVE - SMF - turn spaces into newlines, if we've run over the linewidth
	len = strlen( cg.oidPrint );
	for ( i = 0; i < len; i++ ) {

		// NOTE: subtract a few chars here so long words still get displayed properly
		if ( i % ( CP_LINEWIDTH - 20 ) == 0 && i > 0 )
			neednewline = qtrue;
		if ( cg.oidPrint[i] == ' ' && neednewline ) {
			cg.oidPrint[i] = '\n';
			neednewline = qfalse;
		}
	}
	// -NERVE - SMF

	cg.oidPrintTime = cg.time;
	cg.oidPrintY = OID_TOP;
	cg.oidPrintCharWidth = charWidth;

	// count the number of lines for oiding
	cg.oidPrintLines = 1;
	s = cg.oidPrint;
	while( *s ) {
		if (*s == '\n')
			cg.oidPrintLines++;
		s++;
	}
}

static void CG_DrawObjectiveInfo( void ) {
	char	*start;
	int		l;
	int		x, y, w,h;
	int		x1, y1, x2, y2;
	float	*color;
	vec4_t	backColor;
	backColor[0] = 0.2f;
	backColor[1] = 0.2f;
	backColor[2] = 0.2f;
	backColor[2] = 1.f;

	if ( !cg.oidPrintTime ) {
		return;
	}

    const auto layout = CG_HudLayout(parazit::HudObjective);
    color = CG_FadeColor(cg.oidPrintTime, layout.custom() && layout.duration ? layout.duration : 250);
	if ( !color ) {
		cg.oidPrintTime = 0;
		return;
	}

    if (!layout.enabled) return;
    if (layout.custom()) {
        CG_DrawHudTextBlock(layout, cg.oidPrint, color[3], .2f);
        return;
    }
	trap_R_SetColor( color );

	start = cg.oidPrint;

// JPW NERVE
	//	y = cg.oidPrintY - cg.oidPrintLines * BIGCHAR_HEIGHT / 2;
	y = 400 - cg.oidPrintLines*BIGCHAR_HEIGHT/2; 

	x1 = (Ccg_WideX(SCREEN_WIDTH) / 2) - 1;
	y1 = y - 2;
	x2 = (Ccg_WideX(SCREEN_WIDTH) / 2) + 1;
// jpw

	// first just find the bounding rect
	while ( 1 ) {
		char linebuffer[1024];

		for ( l = 0; l < CP_LINEWIDTH; l++ ) {
			if ( !start[l] || start[l] == '\n' ) {
				break;
			}
			linebuffer[l] = start[l];
		}
		linebuffer[l] = 0;

		w = cg.oidPrintCharWidth * CG_DrawStrlen( linebuffer ) + 10;
// JPW NERVE
		if ((Ccg_WideX(SCREEN_WIDTH) / 2) - w/2 < x1) {
			x1 = (Ccg_WideX(SCREEN_WIDTH) / 2) - w/2;
			x2 = (Ccg_WideX(SCREEN_WIDTH) / 2) + w/2;
		}

/*
		if ( x1 + w > x2 )
			x2 = x1 + w;
*/
		x = (Ccg_WideX(SCREEN_WIDTH) / 2) - w/2;
// jpw
		y += int(cg.oidPrintCharWidth * 1.5);

		while ( *start && ( *start != '\n' ) ) {
			start++;
		}
		if ( !*start ) {
			break;
		}
		start++;
	}

	x2 = x2 + 4;
	y2 = y - int(cg.oidPrintCharWidth * 1.5) + 4;

	h = y2 - y1; // JPW NERVE

	VectorCopy( color, backColor );
	backColor[3] = 0.5 * color[3];
	trap_R_SetColor( backColor );

	CG_DrawPic( x1, y1, x2 - x1, y2 - y1, cgs.media.teamStatusBar );

	VectorSet( backColor, 0, 0, 0 );
	CG_DrawRect( x1, y1, x2 - x1, y2 - y1, 1, backColor );

	trap_R_SetColor( color );

	// do the actual drawing
	start = cg.oidPrint;
//	y = cg.oidPrintY - cg.oidPrintLines * BIGCHAR_HEIGHT / 2;
	y = 400 - cg.oidPrintLines*BIGCHAR_HEIGHT/2; // JPW NERVE


	while ( 1 ) {
		char linebuffer[1024];

		for ( l = 0; l < CP_LINEWIDTH; l++ ) {
			if ( !start[l] || start[l] == '\n' ) {
				break;
			}
			linebuffer[l] = start[l];
		}
		linebuffer[l] = 0;

		w = cg.oidPrintCharWidth * CG_DrawStrlen( linebuffer );
		if ( x1 + w > x2 )
			x2 = x1 + w;

		x = (Ccg_WideX(SCREEN_WIDTH) / 2) - w/2; // JPW NERVE

		CG_DrawStringExt( x, y, linebuffer, color, qfalse, qtrue,
			cg.oidPrintCharWidth, (int)(cg.oidPrintCharWidth * 1.5), 0 );

		y += int(cg.oidPrintCharWidth * 1.5);

		while ( *start && ( *start != '\n' ) ) {
			start++;
		}
		if ( !*start ) {
			break;
		}
		start++;
	}

	trap_R_SetColor( NULL );
}

//==================================================================================

void CG_DrawTimedMenus() {
	if (cg.voiceTime) {
		int t = cg.time - cg.voiceTime;
		if ( t > 2500 ) {
			Menus_CloseByName("voiceMenu");
			trap_Cvar_Set("cl_conXOffset", "0");
			cg.voiceTime = 0;
		}
	}
}

/*
=================
CG_Fade
=================
*/
void CG_Fade( int r, int g, int b, int a, int time, int duration ) {

	// incorporate this into the current fade scheme

	cgs.fadeAlpha = (float)a / 255.0f;
	cgs.fadeStartTime = time;
	cgs.fadeDuration = duration;

	if (cgs.fadeStartTime + cgs.fadeDuration <= cg.time) {
		cgs.fadeAlphaCurrent = cgs.fadeAlpha;
	}
	return;


	if ( time <= 0 ) {	// do instantly
		cg.fadeRate = 1;
		cg.fadeTime = cg.time - 1;	// set cg.fadeTime behind cg.time so it will start out 'done'
	} else {
		cg.fadeRate = 1.0f / time;
		cg.fadeTime = cg.time + time;
	}

	cg.fadeColor2[ 0 ] = ( float )r / 255.0f;
	cg.fadeColor2[ 1 ] = ( float )g / 255.0f;
	cg.fadeColor2[ 2 ] = ( float )b / 255.0f;
	cg.fadeColor2[ 3 ] = ( float )a / 255.0f;
}

/*
=================
CG_ScreenFade
=================
*/
static void CG_ScreenFade( void ) {
	int		msec;
	int		i;
	float	t, invt;
	vec4_t	color;

	if ( !cg.fadeRate ) {
		return;
	}

	msec = cg.fadeTime - cg.time;
	if ( msec <= 0 ) {
		cg.fadeColor1[ 0 ] = cg.fadeColor2[ 0 ];
		cg.fadeColor1[ 1 ] = cg.fadeColor2[ 1 ];
		cg.fadeColor1[ 2 ] = cg.fadeColor2[ 2 ];
		cg.fadeColor1[ 3 ] = cg.fadeColor2[ 3 ];

		if ( !cg.fadeColor1[ 3 ] ) {
			cg.fadeRate = 0;
			return;
		}

		CG_FillRect( 0, 0, Ccg_WideX(SCREEN_WIDTH), SCREEN_HEIGHT, cg.fadeColor1 );

	} else {
		t = ( float )msec * cg.fadeRate;
		invt = 1.0f - t;

		for( i = 0; i < 4; i++ ) {
			color[ i ] = cg.fadeColor1[ i ] * t + cg.fadeColor2[ i ] * invt;
		}

		if ( color[ 3 ] ) {
			CG_FillRect( 0, 0, Ccg_WideX(SCREEN_WIDTH), SCREEN_HEIGHT, color );
		}
	}
}

#if 0 // rain - unused
// JPW NERVE
void CG_Draw2D2(void) {
	qhandle_t weapon;

	trap_R_SetColor( NULL );

	CG_DrawPic( 0,480, Ccg_WideX(SCREEN_WIDTH), -70, cgs.media.hud1Shader );

	if(!BG_PlayerMounted(cg.snap->ps.eFlags) ) {
		switch (cg.snap->ps.weapon) {
		case WP_COLT:
		case WP_LUGER:
			weapon = cgs.media.hud2Shader;
			break;
		case WP_KNIFE:
			weapon = cgs.media.hud5Shader;
			break;
		default:
			weapon = cgs.media.hud3Shader;
		}
		CG_DrawPic( 220,410, 200,-200,weapon);
	}
}
#endif

static void CG_DrawCompassIcon( float x, float y, float w, float h, vec3_t origin, vec3_t dest, qhandle_t shader ) {
	float angle, pi2 = M_PI * 2;
	vec3_t v1, angles;
	float len;

	VectorCopy( dest, v1 );
	VectorSubtract( origin, v1, v1 );
	len = VectorLength( v1 );
	VectorNormalize( v1 );
	vectoangles( v1, angles );

	if ( v1[0] == 0 && v1[1] == 0 && v1[2] == 0 )
		return;

	angles[YAW] = AngleSubtract( cg.predictedPlayerState.viewangles[YAW], angles[YAW] );

    // I don't know WTF this does
	angle = ( ( angles[YAW] + 180.f ) / 360.f - ( 0.50 / 2.f ) ) * pi2;

    float offset = 0.83f;

	w /= 2;
	h /= 2;

	x += w;
	y += h;

    x = x + (cos(angle) * w * offset);
    y = y + (sin(angle) * w * offset);

    len = 1 - min(1.f, len / 2000.f);

    x = x - (14 * len + 8) / 2;
    y = y - (14 * len + 8) / 2;
    w = 14 * len + 8;
    h = 14 * len + 8;

    CG_DrawPic( x, y, w, h, shader );
}

/*
=================
CG_DrawNewCompass
=================
*/
static void CG_DrawNewCompass( void ) {
	float basex, basey;
	float basew, baseh;
	snapshot_t	*snap;
	float angle;
	static float lastangle = 0;
	static float anglespeed = 0;
	float diff;

	if ( cg.nextSnap && !cg.nextFrameTeleport && !cg.thisFrameTeleport ) {
		snap = cg.nextSnap;
	} else {
		snap = cg.snap;
	}

	if ( /*snap->ps.pm_flags & PMF_LIMBO || snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR ||*/ cg.mvTotalClients > 0 )
		return;

	// Arnout: bit larger
    int offset = 16;
    basex = CM_DEFAULT_X - offset;
	basey = CM_DEFAULT_Y - offset;
	basew = CM_DEFAULT_W + offset * 2;
	baseh = CM_DEFAULT_H + offset * 2;

	// Jaybird - Alternate Hud
    if (cg_althud.integer) {
        offset = int(offset * CM_ALT_SCALE);
		basex = CM_ALT_X - offset;
		basey = CM_ALT_Y - offset;
		basew *= CM_ALT_SCALE;
		baseh *= CM_ALT_SCALE;
	}

	CG_DrawAutoMap();

	if( cgs.autoMapExpanded ) {
		if( cg.time - cgs.autoMapExpandTime < 100.f ) {
			// Jaybird - Alternate Hud
			if (!cg_althud.integer)
				basey -= ( ( cg.time - cgs.autoMapExpandTime ) / 100.f ) * 128.f;
			else
				basey += ( ( cg.time - cgs.autoMapExpandTime ) / 100.f ) * 128.f;
		} else {
			//basey -= 128.f;
			return;
		}
	} else {
		if( cg.time - cgs.autoMapExpandTime <= 150.f ) {
			//basey -= 128.f;
			return;
		} else if( ( cg.time - cgs.autoMapExpandTime > 150.f ) && ( cg.time - cgs.autoMapExpandTime < 250.f ) ) {
			// Jaybird - Alternate Hud
			if (!cg_althud.integer)
				basey = ( basey - 128.f ) + ( ( cg.time - cgs.autoMapExpandTime - 150.f ) / 100.f ) * 128.f;
			else
				basey = ( basey + 128.f ) - ( ( cg.time - cgs.autoMapExpandTime - 150.f ) / 100.f ) * 128.f;
		} else {
			rectDef_t compassHintRect = { (float)(Ccg_WideX(SCREEN_WIDTH) - 22), 128.0f, 20.0f, 20.0f };

			CG_DrawKeyHint( &compassHintRect, "+mapexpand" );
		}
	}

	CG_DrawPic( basex + 4, basey + 4, basew - 8, baseh - 8, cgs.media.compassShader );

	angle = ( cg.predictedPlayerState.viewangles[YAW] + 180.f ) / 360.f - ( 0.125f );	
	diff = AngleSubtract( angle * 360, lastangle * 360 ) / 360.f;
	anglespeed /= 1.08f;
	anglespeed += diff * 0.01f;
	if( Q_fabs(anglespeed) < 0.00001f ) {
		anglespeed = 0;
	}
	lastangle += anglespeed;
	CG_DrawRotatedPic( basex + 4, basey + 4, basew - 8, baseh - 8, cgs.media.compass2Shader, lastangle );

    // Voice chat icons
	for (int i = 0; i < MAX_CLIENTS; i++) {
		centity_t *cent = &cg_entities[i];

		if (cg.predictedPlayerState.clientNum == i || !cgs.clientinfo[i].infoValid || cg.predictedPlayerState.persistant[PERS_TEAM] != cgs.clientinfo[i].team)
			continue;

		// also draw revive icons if cent is dead and player is a medic
		if (cent->voiceChatSpriteTime < cg.time) {
			continue;
		}

		if (cgs.clientinfo[i].health <= 0) {
			// reset
			cent->voiceChatSpriteTime = cg.time;
			continue;
		}

		CG_DrawCompassIcon( basex, basey, basew, baseh, cg.predictedPlayerState.origin, cent->lerpOrigin, cent->voiceChatSprite );
	}

	// Medic revive icons
	if (cg.predictedPlayerState.stats[ STAT_PLAYER_CLASS ] == PC_MEDIC) {
		for (int i = 0; i < snap->numEntities; i++) {
			entityState_t *ent = &snap->entities[i];

			if (ent->eType != ET_PLAYER)
				continue;

			if ((ent->eFlags & EF_DEAD) && ent->number == ent->clientNum) {
				if ( !cgs.clientinfo[ent->clientNum].infoValid || cg.predictedPlayerState.persistant[PERS_TEAM] != cgs.clientinfo[ent->clientNum].team )
					continue;

				CG_DrawCompassIcon( basex, basey, basew, baseh, cg.predictedPlayerState.origin, ent->pos.trBase, cgs.media.medicReviveShader );
			}
		}
	}

    // Fireteam icons
	for (int i = 0; i < snap->numEntities; i++) {
		entityState_t *ent = &snap->entities[i];

		if (ent->eType != ET_PLAYER) {
			continue;
		}

		if (ent->eFlags & EF_DEAD) {
			continue;
		}

		if (!cgs.clientinfo[ent->clientNum].infoValid || cg.predictedPlayerState.persistant[PERS_TEAM] != cgs.clientinfo[ent->clientNum].team) {
			continue;
		}
		
		if (!CG_IsOnSameFireteam(cg.clientNum, ent->clientNum)) {
			continue;
		}

		CG_DrawCompassIcon( basex, basey, basew, baseh, cg.predictedPlayerState.origin, ent->pos.trBase, cgs.media.buddyShader );
	}

	// Dropped flag (objective item) icons on compass
	{
		int playerTeam = cg.predictedPlayerState.persistant[PERS_TEAM];
		if ( playerTeam == TEAM_AXIS || playerTeam == TEAM_ALLIES ) {
			for (int i = 0; i < snap->numEntities; i++) {
				entityState_t *ent = &snap->entities[i];
				if ( ent->eType != ET_ITEM )
					continue;
				if ( ent->modelindex <= 0 || ent->modelindex >= bg_numItems )
					continue;

				gitem_t *item = &bg_itemlist[ ent->modelindex ];
				if ( item->giType != IT_TEAM )
					continue;

				qhandle_t icon = 0;
				if ( item->giTag == PW_BLUEFLAG ) {
					icon = ( playerTeam == TEAM_AXIS ) ? cgs.media.objectiveBlueShader : cgs.media.objectiveRedShader;
				} else if ( item->giTag == PW_REDFLAG ) {
					icon = ( playerTeam == TEAM_ALLIES ) ? cgs.media.objectiveBlueShader : cgs.media.objectiveRedShader;
				}

				if ( icon ) {
					centity_t *cent2 = &cg_entities[ent->number];
					CG_DrawCompassIcon( basex, basey, basew, baseh, cg.predictedPlayerState.origin, cent2->lerpOrigin, icon );
				}
			}
		}
	}

	// Objective indicator icons on compass
	if ( cg_drawObjectiveIndicators.integer ) {
		int playerTeam = cg.predictedPlayerState.persistant[PERS_TEAM];
		if ( playerTeam == TEAM_AXIS || playerTeam == TEAM_ALLIES ) {
			for ( int i = 0; i < snap->numEntities; i++ ) {
				entityState_t *ent2  = &snap->entities[i];
				centity_t     *cent2 = &cg_entities[ent2->number];
				qhandle_t      icon  = 0;
				int            eTeam = (int)ent2->teamNum;

				switch ( ent2->eType ) {
				case ET_EXPLOSIVE_INDICATOR:
					icon = ( eTeam == playerTeam )
					       ? cgs.media.objectiveIndicatorDefendShader
					       : cgs.media.objectiveIndicatorAttackShader;
					break;
				case ET_CONSTRUCTIBLE_INDICATOR:
					icon = ( eTeam == playerTeam )
					       ? cgs.media.objectiveIndicatorConstructShader
					       : cgs.media.objectiveIndicatorDestroyShader;
					break;
				case ET_TANK_INDICATOR:
					icon = ( eTeam == playerTeam )
					       ? cgs.media.objectiveIndicatorEscortShader
					       : cgs.media.objectiveIndicatorDestroyShader;
					break;
				case ET_TANK_INDICATOR_DEAD:
					if ( eTeam == playerTeam )
						icon = cgs.media.objectiveIndicatorConstructShader;
					break;
				case ET_WOLF_OBJECTIVE:
				case ET_TRAP:
				{
					int frame = ent2->frame;
					int objTeam;
					if ( frame == 1 || frame == 3 || frame == 7 )      objTeam = TEAM_AXIS;
					else if ( frame == 2 || frame == 4 || frame == 8 ) objTeam = TEAM_ALLIES;
					else                                                objTeam = TEAM_FREE;
					if ( objTeam == TEAM_FREE )         icon = cgs.media.objectiveIndicatorRegroupShader;
					else if ( objTeam == playerTeam )   icon = cgs.media.objectiveIndicatorDefendShader;
					else                                icon = cgs.media.objectiveIndicatorAttackShader;
					break;
				}
				default:
					break;
				}

				if ( icon )
					CG_DrawCompassIcon( basex, basey, basew, baseh, cg.predictedPlayerState.origin, cent2->lerpOrigin, icon );
			}
		}
	}
}

static int CG_PlayerAmmoValue( int *ammo, int *clips, int *akimboammo ) {
	centity_t		*cent;
	playerState_t	*ps;
	int				weap;
	qboolean		skipammo = qfalse;

	*ammo = *clips = *akimboammo = -1;

	if( cg.snap->ps.clientNum == cg.clientNum )
		cent = &cg.predictedPlayerEntity;
	else
		cent = &cg_entities[cg.snap->ps.clientNum];
	ps = &cg.snap->ps;

	weap = cent->currentState.weapon;

	if ( !weap )
		return weap;

	switch(weap) {		// some weapons don't draw ammo count text
		case WP_AMMO:
		case WP_BINOCULARS:
		case WP_DYNAMITE:
		case WP_MEDKIT:
		case WP_PLIERS:
		case WP_POISON_GAS:
		case WP_SATCHEL:
		case WP_SATCHEL_DET:
		case WP_SMOKE_BOMB:
		case WP_SMOKE_MARKER:
		case WP_BOMB_ALLIES:
		case WP_BOMB:
			return weap;

		case WP_ADRENALINE_SHARE:
		case WP_FLAMETHROWER:
		case WP_GRENADE_LAUNCHER:
		case WP_GRENADE_PINEAPPLE:
		case WP_LANDMINE:
		case WP_LANDMINE_BBETTY:
		case WP_LANDMINE_PGAS:
		case WP_MEDIC_ADRENALINE:
		case WP_MEDIC_SYRINGE:
		case WP_MOLOTOV:
		case WP_MORTAR:
		case WP_MORTAR_SET:
		case WP_PANZERFAUST:
		case WP_POISON_SYRINGE:
		case WP_TRIPMINE:
			skipammo = qtrue;
			break;

		default:
			break;
	}

	if( cg.snap->ps.eFlags & EF_MG42_ACTIVE || cg.snap->ps.eFlags & EF_MOUNTEDTANK ) {
		return WP_MOBILE_MG42;
	}

	// total ammo in clips
	*clips = cg.snap->ps.ammo[BG_FindAmmoForWeapon( (weapon_t)weap )];

	// current clip
	*ammo = ps->ammoclip[BG_FindClipForWeapon( (weapon_t)weap) ];

	if( BG_IsAkimboWeapon( weap ) ) {
		*akimboammo = ps->ammoclip[BG_FindClipForWeapon( (weapon_t)BG_AkimboSidearm( weap ) )];
	} else {
		*akimboammo = -1;
	}

	switch (weap) {
		case WP_LANDMINE:
		case WP_LANDMINE_BBETTY:
		case WP_LANDMINE_PGAS:
			if( !cgs.gameManager ) {
				*ammo = 0;
			} else {
				if( cgs.clientinfo[ps->clientNum].team == TEAM_AXIS ) {
					*ammo = cgs.gameManager->currentState.otherEntityNum;
				} else {
					*ammo = cgs.gameManager->currentState.otherEntityNum2;
				}
			}
			break;

		case WP_TRIPMINE:
			if( !cgs.gameManager ) {
				*ammo = 0;
			} else {
				if( cgs.clientinfo[ps->clientNum].team == TEAM_AXIS ) {
					*ammo = cgs.gameManager->currentState.effect1Time;
				} else {
					*ammo = cgs.gameManager->currentState.effect2Time;
				}
			}
			break;

		case WP_MORTAR:
		case WP_MORTAR_SET:
		case WP_PANZERFAUST:
			*ammo += *clips;
			break;

		default:
			break;
	}
	
    if (skipammo)
        *clips = -1;

    return weap;
}

#define HEAD_TURNTIME 10000
#define HEAD_TURNANGLE 20
#define HEAD_PITCHANGLE 2.5
static void CG_DrawPlayerStatusHead( void ) {
	hudHeadAnimNumber_t anim;
	rectDef_t headRect =		{ 44, 480 - 92, 62, 80 };
//	rectDef_t headHintRect =	{ 40, 480 - 22, 20, 20 };
	bg_character_t* character = CG_CharacterForPlayerstate( &cg.snap->ps );
	bg_character_t* headcharacter = BG_GetCharacter( cgs.clientinfo[ cg.snap->ps.clientNum ].team, cgs.clientinfo[ cg.snap->ps.clientNum ].cls );

	qhandle_t painshader = 0;

	// Jaybird - Alternate Hud
	if (cg_althud.integer)
		return;

	anim = (hudHeadAnimNumber_t)cg.idleAnim;

	if( cg.weaponFireTime > 500 ) {
		anim = HD_ATTACK;
	} else if( cg.time - cg.lastFiredWeaponTime < 500 ) {
		anim = HD_ATTACK_END;
	} else if( cg.time - cg.painTime < (character->hudheadanimations[ HD_PAIN ].numFrames * character->hudheadanimations[ HD_PAIN ].frameLerp) ) {
		anim = HD_PAIN;
	} else if( cg.time > cg.nextIdleTime ) { 
		cg.nextIdleTime = cg.time + 7000 + rand() % 1000;
		if( cg.snap->ps.stats[ STAT_HEALTH ] < 40 ) {
			cg.idleAnim = (rand() % (HD_DAMAGED_IDLE3 - HD_DAMAGED_IDLE2 + 1)) + HD_DAMAGED_IDLE2;
		} else {
			cg.idleAnim = (rand() % (HD_IDLE8 - HD_IDLE2 + 1)) + HD_IDLE2;
		}

		cg.lastIdleTimeEnd = cg.time + character->hudheadanimations[ cg.idleAnim ].numFrames * character->hudheadanimations[ cg.idleAnim ].frameLerp;
	}

	if( cg.snap->ps.stats[ STAT_HEALTH ] < 5 ) {
		painshader = cgs.media.hudDamagedStates[3];
	} else if( cg.snap->ps.stats[ STAT_HEALTH ] < 20 ) {
		painshader = cgs.media.hudDamagedStates[2];
	} else if( cg.snap->ps.stats[ STAT_HEALTH ] < 40 ) {
		painshader = cgs.media.hudDamagedStates[1];
	} else if( cg.snap->ps.stats[ STAT_HEALTH ] < 60 ) {
		painshader = cgs.media.hudDamagedStates[0];
	}

	if( cg.time > cg.lastIdleTimeEnd ) {
		if( cg.snap->ps.stats[ STAT_HEALTH ] < 40 ) {
			cg.idleAnim = HD_DAMAGED_IDLE1;
		} else {
			cg.idleAnim = HD_IDLE1;
		}
	}
	

	CG_DrawPlayerHead( &headRect, character, headcharacter, 180, 0, cg.snap->ps.eFlags & EF_HEADSHOT ? qfalse : qtrue, anim, painshader, cgs.clientinfo[ cg.snap->ps.clientNum ].rank, qfalse );

	// Spawn invulnerability shield overlay
	if ( cg.snap->ps.powerups[PW_INVULNERABLE] > 0 && !(cg.snap->ps.pm_flags & PMF_LIMBO) ) {
		CG_DrawPic( headRect.x, headRect.y, headRect.w, headRect.h, cgs.media.spawnInvincibleShader );
	}

//	CG_DrawKeyHint( &headHintRect, "openlimbomenu" );
}

static void CG_DrawPlayerHealthBar( rectDef_t *rect ) {
	vec4_t bgcolour =	{	1.f,	1.f,	1.f,	0.3f	};
	vec4_t colour;
		
	int flags = 1|4|16|64;
	float frac;

	CG_ColorForHealth( colour );
	colour[3] = 0.5f;

	if( cgs.clientinfo[ cg.snap->ps.clientNum ].cls == PC_MEDIC && !cgs.sv_customClassMaxHP ) {
		frac = cg.snap->ps.stats[STAT_HEALTH] / ( (float) cg.snap->ps.stats[STAT_MAX_HEALTH] * 1.12f );
	} else {
		frac = cg.snap->ps.stats[STAT_HEALTH] / (float) cg.snap->ps.stats[STAT_MAX_HEALTH];
	}


	CG_FilledBar( rect->x, rect->y + (rect->h * 0.1f), rect->w, rect->h * 0.84f, colour, NULL, bgcolour, frac, flags );

	trap_R_SetColor( NULL );
	CG_DrawPic( rect->x, rect->y, rect->w, rect->h, cgs.media.hudSprintBar );
	CG_DrawPic( rect->x, rect->y + rect->h + 4, rect->w, rect->w, cgs.media.hudHealthIcon );
}

static void CG_DrawBreathBar( rectDef_t *rect )
{
	float frac = (float)(cg.waterundertime - cg.time) / (float)HOLDBREATHTIME;

	vec4_t bgcolour =   { 1.f,	1.f,  1.f,  0.3f };
    vec4_t bgcolour2 =  { 1.f,  0.0f, 0.0f, 0.5f };
    vec4_t clrMid =     { 1.f,  1.f,  1.f,  0.5f };
	vec4_t clrHigh =    { 0.0f,	0.5f, 1.0f, 0.5f };
	vec4_t clrLow =     { 1.0f,	0.0f, 0.0f, 0.5f };
	vec4_t color;

    CG_LerpColor3( clrHigh, clrMid, clrLow, color, frac );

	int flags = 1|4|16|64;

    // Adjust background
    if (frac < 0) {
        CG_LerpColor2(bgcolour2, bgcolour, bgcolour, 0.5f * sin((float)cg.time / 100.f) + 0.5f);
    }

	CG_FilledBar( rect->x, rect->y + (rect->h * 0.1f), rect->w, rect->h * 0.84f, color, NULL, bgcolour, frac, flags );

	trap_R_SetColor( NULL );
	CG_DrawPic( rect->x, rect->y, rect->w, rect->h, cgs.media.hudSprintBar );
	CG_DrawPic( rect->x, rect->y + rect->h + 4, rect->w, rect->w, cgs.media.waterHintShader);
}

static void CG_DrawStaminaBar( rectDef_t *rect ) {
	vec4_t bgcolour =	{	1.f,	1.f,	1.f,	0.3f	};
	vec4_t colour =		{	0.1f,	1.0f,	0.1f,	0.5f	};
	vec4_t colourlow =	{	1.0f,	0.1f,	0.1f,	0.5f	};
	vec_t* color = colour;
	int flags = 1|4|16|64;
	float frac = cg.pmext.sprintTime / (float)SPRINTTIME;

	if( cg.snap->ps.powerups[PW_ADRENALINE] ) {
		if ( cg.snap->ps.pm_flags & PMF_FOLLOW ) {
			Vector4Average( colour, colorWhite, sin(cg.time*.005f), colour);
		} else {
			float msec = cg.snap->ps.powerups[PW_ADRENALINE] - cg.time;

			if( msec < 0 ) {
				msec = 0;
			} else {
				Vector4Average( colour, colorWhite, .5f + sin(.2f * sqrt(msec) * 2 * M_PI) * .5f, colour);
			}
		}
	} else {
		if( frac < 0.25 ) {
			color = colourlow;
		}
	}

	CG_FilledBar( rect->x, rect->y + (rect->h * 0.1f), rect->w, rect->h * 0.84f, color, NULL, bgcolour, frac, flags );

	trap_R_SetColor( NULL );
	CG_DrawPic( rect->x, rect->y, rect->w, rect->h, cgs.media.hudSprintBar );
	CG_DrawPic( rect->x, rect->y + rect->h + 4, rect->w, rect->w, cgs.media.hudSprintIcon);
}

static void CG_DrawWeapRecharge( rectDef_t *rect ) {
	float		barFrac, chargeTime;
	int			weap, flags;
	qboolean	fade = qfalse;

	vec4_t	bgcolor = { 1.0f, 1.0f, 1.0f, 0.25f };
	vec4_t	color;

	flags = 1|4|16;

	weap = cg.snap->ps.weapon;

//	if( !(cg.snap->ps.eFlags & EF_ZOOMING) ) {
//		if ( weap != WP_PANZERFAUST && weap != WP_DYNAMITE && weap != WP_MEDKIT && weap != WP_SMOKE_GRENADE && weap != WP_PLIERS && weap != WP_AMMO ) {
//			fade = qtrue;
//		}
//	}

	// Draw power bar
	if( cg.snap->ps.stats[ STAT_PLAYER_CLASS ] == PC_ENGINEER ) {
		chargeTime = cg.engineerChargeTime[cg.snap->ps.persistant[PERS_TEAM]-1];
	} else if( cg.snap->ps.stats[ STAT_PLAYER_CLASS ] == PC_MEDIC ) {
		chargeTime = cg.medicChargeTime[cg.snap->ps.persistant[PERS_TEAM]-1];
	} else if( cg.snap->ps.stats[ STAT_PLAYER_CLASS ] == PC_FIELDOPS ) {
		chargeTime = cg.ltChargeTime[cg.snap->ps.persistant[PERS_TEAM]-1];
	} else if( cg.snap->ps.stats[ STAT_PLAYER_CLASS ] == PC_COVERTOPS ) {
		chargeTime = cg.covertopsChargeTime[cg.snap->ps.persistant[PERS_TEAM]-1];
	} else {
		chargeTime = cg.soldierChargeTime[cg.snap->ps.persistant[PERS_TEAM]-1];
	}

	barFrac = (float)(cg.time - cg.snap->ps.classWeaponTime) / chargeTime;
	if( barFrac > 1.0 ) {
		barFrac = 1.0;
	}

	color[0] = 1.0f;
	color[1] = color[2] = barFrac;
	color[3] = 0.25 + barFrac*0.5;

	if ( fade ) {
		bgcolor[3] *= 0.4f;
		color[3] *= 0.4;
	}

	CG_FilledBar( rect->x, rect->y + (rect->h * 0.1f), rect->w, rect->h * 0.84f, color, NULL, bgcolor, barFrac, flags );

	trap_R_SetColor( NULL );
	CG_DrawPic( rect->x, rect->y, rect->w, rect->h, cgs.media.hudSprintBar );

	// Jaybird - Colored Field Ops recharge.
	if (cgs.clientinfo[cg.clientNum].cls == PC_FIELDOPS ) {
		int teamNum = cgs.clientinfo[cg.snap->ps.clientNum].team;
		if( atoi( Info_ValueForKey( CG_ConfigString( CS_AVAILABLESTRIKES ), teamNum == TEAM_AXIS ? "axis" : "allies" )) == 0 ) {
			color[0] = color[3] = 1.f;
			color[1] = color[2] = 0.f;
			trap_R_SetColor( color );
		}
	}

	CG_DrawPic( rect->x + (rect->w * 0.25f) - 1, rect->y + rect->h + 4, (rect->w * 0.5f) + 2, rect->w + 2, cgs.media.hudPowerIcon );
	trap_R_SetColor(NULL);
}

/*
=================
CG_DrawPlayerRank
=================
Jaybird
*/
static void CG_DrawPlayerRank ( void ) {
	int w, h;
	char *str;

	if (!cg_althud.integer)
		return;

	if (cgs.clientinfo[cg.snap->ps.clientNum].team == TEAM_AXIS) {
		str = va("%s", miniRankNames_Axis[cgs.clientinfo[cg.snap->ps.clientNum].rank]);
	} else {
		str = va("%s", miniRankNames_Allies[cgs.clientinfo[cg.snap->ps.clientNum].rank]);
	}
	w = CG_Text_Width_Ext( str, 0.2f, 0, &cgs.media.limboFont1 );
	h = CG_Text_Height_Ext( str, 0.2f, 0, &cgs.media.limboFont1 );
	CG_Text_Paint_Ext( Ccg_WideX(SCREEN_WIDTH) - 27 - w, SCREEN_HEIGHT - 92 + (3 * (h + 3)), 0.2f, 0.2f, colorWhite, str, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
}

/*
=================
CG_DrawObjectiveStatus
Draw flag/objective status indicator on the left side of the HUD.
Shows flag carrying/drop status via pulsing diamond indicator (ET:Legacy parity).
Objective count numbers are displayed next to the existing flag icons within the diamond.
=================
*/
static void CG_DrawObjectiveStatus( void ) {
	playerState_t *ps = &cg.snap->ps;
	float x = 4;
	float y = SCREEN_HEIGHT - 136;
	float w = 36;
	float h = 36;
	float flagIconWidth        = w * 0.333f;
	float flagIconHeight       = h * 0.222f;
	float flagIconHeightOffset = h * 0.777f;

	if ( ps->persistant[PERS_TEAM] == TEAM_SPECTATOR )
		return;

	if ( !(cg.flagIndicator & (1 << PW_REDFLAG)) && !(cg.flagIndicator & (1 << PW_BLUEFLAG)) && !(cg.flagIndicator & (1 << PW_NUM_POWERUPS)) )
		return;

	// Pulsing alpha: base 0.67 + amplitude 0.33, period ~1.26s (ET:Legacy parity)
	vec4_t color = { 1.f, 1.f, 1.f, 1.f };
	color[3] *= 0.67f + 0.33f * sin(cg.time / 200.0);
	trap_R_SetColor(color);

	if ( (cg.flagIndicator & (1 << PW_REDFLAG) && cg.flagIndicator & (1 << PW_BLUEFLAG)) || cg.flagIndicator & (1 << PW_NUM_POWERUPS) ) {
		if ( cg.redFlagCounter > 0 && cg.blueFlagCounter > 0 ) {
			CG_DrawPic(x, y, w, h, cgs.media.objectiveBothTEShader);
		} else if ( cg.redFlagCounter > 0 && !cg.blueFlagCounter ) {
			CG_DrawPic(x, y, w, h, ps->persistant[PERS_TEAM] == TEAM_AXIS ? cgs.media.objectiveBothTDShader : cgs.media.objectiveBothDEShader);
		} else if ( !cg.redFlagCounter && cg.blueFlagCounter > 0 ) {
			CG_DrawPic(x, y, w, h, ps->persistant[PERS_TEAM] == TEAM_ALLIES ? cgs.media.objectiveBothTDShader : cgs.media.objectiveBothDEShader);
		} else {
			CG_DrawPic(x, y, w, h, cgs.media.objectiveDroppedShader);
		}
		trap_R_SetColor(NULL);
		color[3] = 1.f;
		trap_R_SetColor(color);
		CG_DrawPic(x, y + flagIconHeightOffset, flagIconWidth, flagIconHeight,
			ps->persistant[PERS_TEAM] == TEAM_AXIS ? cgs.media.axisFlag : cgs.media.alliedFlag);
		CG_DrawPic(x + w - flagIconWidth, y + flagIconHeightOffset, flagIconWidth, flagIconHeight,
			ps->persistant[PERS_TEAM] == TEAM_AXIS ? cgs.media.alliedFlag : cgs.media.axisFlag);
		// Objective count numbers next to each flag
		{
			vec4_t cntClr = { 1.f, 1.f, 1.f, 0.9f };
			int leftCount = ps->persistant[PERS_TEAM] == TEAM_AXIS ? cg.redFlagCounter : cg.blueFlagCounter;
			int rightCount = ps->persistant[PERS_TEAM] == TEAM_AXIS ? cg.blueFlagCounter : cg.redFlagCounter;
			CG_Text_Paint_Ext(x + flagIconWidth + 1, y + flagIconHeightOffset + flagIconHeight, 0.17f, 0.17f, cntClr, va("%i", leftCount), 0, 0, 0, &cgs.media.limboFont1);
			CG_Text_Paint_Ext(x + w + 1, y + flagIconHeightOffset + flagIconHeight, 0.17f, 0.17f, cntClr, va("%i", rightCount), 0, 0, 0, &cgs.media.limboFont1);
		}
		// clear debug/sentinel bit after display (intentional side effect, matches ET:Legacy)
		cg.flagIndicator &= ~(1 << PW_NUM_POWERUPS);
	} else if ( cg.flagIndicator & (1 << PW_REDFLAG) ) {
		if ( cg.redFlagCounter > 0 ) {
			CG_DrawPic(x, y, w, h, ps->persistant[PERS_TEAM] == TEAM_ALLIES ? cgs.media.objectiveTeamShader : cgs.media.objectiveEnemyShader);
		} else {
			CG_DrawPic(x, y, w, h, cgs.media.objectiveDroppedShader);
		}
		trap_R_SetColor(NULL);
		color[3] = 1.f;
		trap_R_SetColor(color);
		CG_DrawPic(x + (ps->persistant[PERS_TEAM] == TEAM_AXIS ? w - flagIconWidth : 0), y + flagIconHeightOffset, flagIconWidth, flagIconHeight, cgs.media.alliedFlag);
		{
			vec4_t cntClr = { 1.f, 1.f, 1.f, 0.9f };
			float flagX = x + (ps->persistant[PERS_TEAM] == TEAM_AXIS ? w - flagIconWidth : 0);
			CG_Text_Paint_Ext(flagX + flagIconWidth + 1, y + flagIconHeightOffset + flagIconHeight, 0.17f, 0.17f, cntClr, va("%i", cg.redFlagCounter), 0, 0, 0, &cgs.media.limboFont1);
		}
	} else if ( cg.flagIndicator & (1 << PW_BLUEFLAG) ) {
		if ( cg.blueFlagCounter > 0 ) {
			CG_DrawPic(x, y, w, h, ps->persistant[PERS_TEAM] == TEAM_AXIS ? cgs.media.objectiveTeamShader : cgs.media.objectiveEnemyShader);
		} else {
			CG_DrawPic(x, y, w, h, cgs.media.objectiveDroppedShader);
		}
		trap_R_SetColor(NULL);
		color[3] = 1.f;
		trap_R_SetColor(color);
		CG_DrawPic(x + (ps->persistant[PERS_TEAM] == TEAM_ALLIES ? w - flagIconWidth : 0), y + flagIconHeightOffset, flagIconWidth, flagIconHeight, cgs.media.axisFlag);
		{
			vec4_t cntClr = { 1.f, 1.f, 1.f, 0.9f };
			float flagX = x + (ps->persistant[PERS_TEAM] == TEAM_ALLIES ? w - flagIconWidth : 0);
			CG_Text_Paint_Ext(flagX + flagIconWidth + 1, y + flagIconHeightOffset + flagIconHeight, 0.17f, 0.17f, cntClr, va("%i", cg.blueFlagCounter), 0, 0, 0, &cgs.media.limboFont1);
		}
	}

	trap_R_SetColor(NULL);
}

static void CG_DrawCompactSelector() {
	const int age = cg.time - cg.weaponSelectTime;
	if (!cg_compactSelector.integer || age < 0 || age >= 1400 || !cg.weaponSelectTime ||
	    cg.mvTotalClients || cg.snap->ps.clientNum != cg.clientNum ||
	    cg.snap->ps.pm_type != PM_NORMAL || cg.snap->ps.stats[STAT_HEALTH] <= 0)
		return;

	// One slot per occupied bank. Prefer the selected variant within its bank.
	qhandle_t icons[MAX_WEAP_BANKS_MP] = {};
	int count = 0, selected = -1;
	for (int b = 0; b < MAX_WEAP_BANKS_MP; ++b) {
		int choice = WP_NONE;
		for (int j = 0; j < MAX_WEAPS_IN_BANK_MP; ++j) {
			const int w = weapBanksMultiPlayer[b][j];
			if (!w) break;
			if (w <= WP_NONE || w >= WP_NUM_WEAPONS || !COM_BitCheck(cg.predictedPlayerState.weapons, w))
				continue;
			if (!choice || w == cg.weaponSelect) choice = w;
		}
		if (!choice) continue;
		const auto *media = CG_WeaponMediaForPlayer(choice, cg.clientNum);
		if (!media) continue;
		icons[count] = media->weaponIcon[1] ? media->weaponIcon[1] : media->weaponIcon[0];
		if (!icons[count]) continue;
		if (choice == cg.weaponSelect) selected = count;
		++count;
	}
	if (selected < 0) return;
	vec4_t gold = {0.91f, 0.74f, 0.4f, 1.f}, background;
	CG_GetHudBackgroundColor(background);
	float x = 320 + cgs.wideXoffset - count * 18;
	for (int i = 0; i < count; ++i, x += 36) {
		CG_FillRect(x, 378, 35, 20, background);
		if (i == selected) CG_DrawRect_FixedBorder(x, 378, 35, 20, 1, gold);
		trap_R_SetColor(i == selected ? gold : colorWhite);
		CG_DrawPic(x + 2, 380, 31, 16, icons[i]);
		trap_R_SetColor(NULL);
	}
}

static void CG_DrawPlayerStatus( void ) {
	int				value, value2, value3;
	char			buffer[32];
	int				weap;
	playerState_t	*ps;
	rectDef_t		rect;
//	vec4_t			colorFaded = { 1.f, 1.f, 1.f, 0.3f };

	ps = &cg.snap->ps;
	
	CG_DrawCompactSelector();
	// Draw weapon icon and overheat bar
	rect.x = Ccg_WideX(SCREEN_WIDTH) - 82;
	rect.y = SCREEN_HEIGHT - 56;
	rect.w = 60;
	rect.h = 32;
	CG_DrawWeapHeat( &rect, HUD_HORIZONTAL );
	if( cg.mvTotalClients < 1 && cg_drawWeaponIconFlash.integer == 0 ) {
		CG_DrawPlayerWeaponIcon(&rect, qtrue, ITEM_ALIGN_RIGHT, &colorWhite);
	} else {
		int ws = (cg.mvTotalClients > 0) ? cgs.clientinfo[cg.snap->ps.clientNum].weaponState : BG_simpleWeaponState(cg.snap->ps.weaponstate);
		CG_DrawPlayerWeaponIcon(&rect, (ws != WSTATE_IDLE) ? qtrue : qfalse, ITEM_ALIGN_RIGHT, ((ws == WSTATE_SWITCH) ? &colorWhite : (ws == WSTATE_FIRE) ? &colorRed : &colorYellow));
	}

	// Draw ammo
	weap = CG_PlayerAmmoValue( &value, &value2, &value3 );
	if( value3 >= 0 ) {
		Com_sprintf( buffer, sizeof(buffer), "%i|%i/%i", value3, value, value2 );
		CG_Text_Paint_Ext( Ccg_WideX(SCREEN_WIDTH) - 22 - CG_Text_Width_Ext( buffer, .25f, 0, &cgs.media.limboFont1 ), SCREEN_HEIGHT - 1 * ( 16 + 2 ) + 12 - 4, .25f, .25f, colorWhite, buffer, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
//		CG_DrawPic( 640 - 2 * ( 12 + 2 ) - 16 - 4, 480 - 1 * ( 16 + 2 ) - 4, 16, 16, cgs.media.SPPlayerInfoAmmoIcon );
	} else if( value2 >= 0 ) {
		Com_sprintf( buffer, sizeof(buffer), "%i/%i", value, value2 );
		CG_Text_Paint_Ext( Ccg_WideX(SCREEN_WIDTH) - 22 - CG_Text_Width_Ext( buffer, .25f, 0, &cgs.media.limboFont1 ), SCREEN_HEIGHT - 1 * ( 16 + 2 ) + 12 - 4, .25f, .25f, colorWhite, buffer, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
//		CG_DrawPic( 640 - 2 * ( 12 + 2 ) - 16 - 4, 480 - 1 * ( 16 + 2 ) - 4, 16, 16, cgs.media.SPPlayerInfoAmmoIcon );
	} else if( value >= 0 ) {
		Com_sprintf( buffer, sizeof(buffer), "%i", value );
		CG_Text_Paint_Ext( Ccg_WideX(SCREEN_WIDTH) - 22 - CG_Text_Width_Ext( buffer, .25f, 0, &cgs.media.limboFont1 ), SCREEN_HEIGHT - 1 * ( 16 + 2 ) + 12 - 4, .25f, .25f, colorWhite, buffer, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
//		CG_DrawPic( 640 - 2 * ( 12 + 2 ) - 16 - 4, 480 - 1 * ( 16 + 2 ) - 4, 16, 16, cgs.media.SPPlayerInfoAmmoIcon );
	}


// ==
	rect.x = 24;
	rect.y = SCREEN_HEIGHT - 92;
	rect.w = 12;
	rect.h = 72;
	CG_DrawPlayerHealthBar( &rect );
// ==

// ==
	rect.x = 4;
	rect.y = SCREEN_HEIGHT - 92;
	rect.w = 12;
	rect.h = 72;

    int contents = CG_PointContents( cg.refdef.vieworg, -1 );
    if (contents & (CONTENTS_WATER | CONTENTS_LAVA | CONTENTS_SLIME))
        CG_DrawBreathBar( &rect );
    else
	    CG_DrawStaminaBar( &rect );
// ==

// ==
	rect.x = Ccg_WideX(SCREEN_WIDTH) - 16;
	rect.y = SCREEN_HEIGHT - 92;
	rect.w = 12;
	rect.h = 72;
	CG_DrawWeapRecharge( &rect );
// ==
}

static void CG_DrawSkillBar( float x, float y, float w, float h, int skill ) {
	int i;
	float blockheight = ( h - 4 ) / 4.0f;
	float draw_y;
	vec4_t colour;
	float x1, y1, w1, h1;

	draw_y = y + h - blockheight;
	for( i = 0; i < 4; i++ ) {
        if (skill >= NUM_SKILL_LEVELS-1)
			Vector4Set( colour, 0.0f, 0.6f, 0.0f, 0.4f );
        else if (i >= skill)
			Vector4Set( colour, 1.0f, 1.0f, 1.0f, 0.15f );
        else
			Vector4Set( colour, 0.0f, 0.0f, 0.0f, 0.4f );

		CG_FillRect( x, draw_y, w, blockheight, colour );

		if( i < skill ) {
			x1 = x;
			y1 = draw_y;
			w1 = w;
			h1 = blockheight;
			CG_AdjustFrom640( &x1, &y1, &w1, &h1 );

			trap_R_DrawStretchPic( x1, y1, w1, h1, 0, 0, 1.f, 0.5f, cgs.media.limboStar_roll );
		}

		CG_DrawRect_FixedBorder( x, draw_y, w, blockheight, 1, colorBlack );
		draw_y -= ( blockheight + 1 );
	}
}

#define SKILL_ICON_SIZE		14

#define SKILLS_X 112
#define SKILLS_Y 20

#define SKILL_BAR_OFFSET	(2*SKILL_BAR_X_INDENT)
#define SKILL_BAR_X_INDENT	0
#define SKILL_BAR_Y_INDENT	6

#define SKILL_BAR_WIDTH		( SKILL_ICON_SIZE - SKILL_BAR_OFFSET )
#define SKILL_BAR_X			( SKILL_BAR_OFFSET + SKILL_BAR_X_INDENT + SKILLS_X )
#define SKILL_BAR_X_SCALE	( SKILL_ICON_SIZE + 2 )
#define SKILL_ICON_X		( SKILL_BAR_OFFSET + SKILLS_X )
#define SKILL_ICON_X_SCALE	( SKILL_ICON_SIZE + 2 )
#define SKILL_BAR_Y			( SKILL_BAR_Y_INDENT - SKILL_BAR_OFFSET - SKILLS_Y )
#define SKILL_BAR_Y_SCALE	( SKILL_ICON_SIZE + 2 )
#define SKILL_ICON_Y		(- ( SKILL_ICON_SIZE + 2 ) - SKILL_BAR_OFFSET - SKILLS_Y )

skillType_t CG_ClassSkillForPosition( clientInfo_t* ci, int pos ) {
	switch( pos ) {
		case 0:
			return BG_ClassSkillForClass(ci->cls);
		case 1:
			return SK_BATTLE_SENSE;
		case 2:
			return SK_LIGHT_WEAPONS;
	}

	return SK_BATTLE_SENSE;
}

static void CG_DrawPlayerStats( void ) {
	int					value = 0;
	playerState_t		*ps;
	clientInfo_t		*ci;
	skillType_t			skill;
	int					i;
	const char*			str;
	float				w;
	float				h;
	vec_t*				clr;

	const int health = cg.snap->ps.stats[STAT_HEALTH];
	const bool medicBonus = cgs.clientinfo[cg.snap->ps.clientNum].cls == PC_MEDIC && !cgs.sv_customClassMaxHP;
	const int capacity = parazit_hud::HealthCapacity(cg.snap->ps.stats[STAT_MAX_HEALTH], medicBonus);
	const bool advanced = cg_advancedHealthIndicator.integer && capacity > 0;
	vec4_t healthTint = {1.f, 1.f, 1.f, 1.f};
	if (advanced) {
		const int percent = parazit_hud::HealthPercent(health, capacity);
		if (percent <= 25) Vector4Set(healthTint, 1.f, .32f, .32f, 1.f);
		else if (percent <= 50) Vector4Set(healthTint, 1.f, .78f, .25f, 1.f);
	}
	str = advanced ? va("%i/%i", health, capacity) : va("%i", health);
	// Reuse the stock health readout position in both HUD layouts; no extra panel.
	float healthScale = cg_althud.integer ? .2f : .25f;
	w = CG_Text_Width_Ext(str, healthScale, 0, &cgs.media.limboFont1);
	if (advanced && w > 48.f) {
		healthScale *= 48.f / w;
		w = CG_Text_Width_Ext(str, healthScale, 0, &cgs.media.limboFont1);
	}
	if (!cg_althud.integer) {
		CG_Text_Paint_Ext(SKILLS_X - 28 - w, SCREEN_HEIGHT - 4, healthScale, healthScale, healthTint, str, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
		CG_Text_Paint_Ext(SKILLS_X - 28 + 2, SCREEN_HEIGHT - 4, .2f, .2f, healthTint, "HP", 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
	} else {
		h = CG_Text_Height_Ext(str, .2f, 0, &cgs.media.limboFont1);
		CG_Text_Paint_Ext(Ccg_WideX(SCREEN_WIDTH) - 40 - w, SCREEN_HEIGHT - 92 + h + 3, healthScale, healthScale, healthTint, str, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
		CG_Text_Paint_Ext(Ccg_WideX(SCREEN_WIDTH) - 40 + 2, SCREEN_HEIGHT - 92 + h + 3, .16f, .16f, healthTint, "HP", 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
	}
	if( cgs.gametype == GT_WOLF_LMS ) {
		return;
	}

	ps = &cg.snap->ps;
	ci = &cgs.clientinfo[ ps->clientNum ];


	for( i = 0; i < 3; i++ ) {
		skill = CG_ClassSkillForPosition( ci, i );
		// Jaybird - Alternate Hud
		if (cg_althud.integer == 0) {
			CG_DrawSkillBar( i * SKILL_BAR_X_SCALE + SKILL_BAR_X, SCREEN_HEIGHT - (5 * SKILL_BAR_Y_SCALE) + SKILL_BAR_Y, SKILL_BAR_WIDTH, 4 * SKILL_ICON_SIZE, ci->skill[skill] );
			CG_DrawPic( i * SKILL_ICON_X_SCALE + SKILL_ICON_X, SCREEN_HEIGHT + SKILL_ICON_Y, SKILL_ICON_SIZE, SKILL_ICON_SIZE, cgs.media.skillPics[skill] );
		}
		else {
            trap_R_SetColor(colorBlack);
			CG_DrawPic( 44 + 1, SCREEN_HEIGHT - 92 + (i * (SKILL_ICON_SIZE + 10)) + 1, SKILL_ICON_SIZE, SKILL_ICON_SIZE, cgs.media.skillPics[skill] );
            trap_R_SetColor(NULL);
            CG_DrawPic( 44, 480 - 92 + (i * (SKILL_ICON_SIZE + 10)), SKILL_ICON_SIZE, SKILL_ICON_SIZE, cgs.media.skillPics[skill] );
			CG_Text_Paint_Ext( 44+3, SCREEN_HEIGHT - 92 + 23 + (i * (SKILL_ICON_SIZE+10)), 0.2f, 0.2f, colorWhite, va("%i", min(ci->skill[skill],5)), 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
		}
	}

	if( cg.time - cg.xpChangeTime < 1000 ) {
		clr = colorYellow;
	} else {
		clr = colorWhite;
	}


	if (cg.snap->ps.stats[STAT_XP] < -535)
		str = va( "%u", cg.snap->ps.stats[STAT_XP] & 0x0000ffff );
	else
		str = va( "%d", cg.snap->ps.stats[STAT_XP] );

	// Jaybird - Alternate Hud
	if (cg_althud.integer == 0) {
        w = CG_Text_Width_Ext( str, 0.25f, 0, &cgs.media.limboFont1 );
		CG_Text_Paint_Ext( SKILLS_X + 28 - w, SCREEN_HEIGHT - 4, 0.25f, 0.25f, clr, str, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
		CG_Text_Paint_Ext( SKILLS_X + 28 + 2, SCREEN_HEIGHT - 4, 0.2f, 0.2f, clr, "XP", 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
	}
	else {
		w = CG_Text_Width_Ext( str, 0.2f, 0, &cgs.media.limboFont1 );
		h = CG_Text_Height_Ext( str, 0.2f, 0, &cgs.media.limboFont1 );
		CG_Text_Paint_Ext( Ccg_WideX(SCREEN_WIDTH) - 40 - w, SCREEN_HEIGHT - 92 + (2 * (h + 3)), 0.2f, 0.2f, clr, str, 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
		CG_Text_Paint_Ext( Ccg_WideX(SCREEN_WIDTH) - 40 + 2, SCREEN_HEIGHT - 92 + (2 * (h + 3)), 0.16f, 0.16f, clr, "XP", 0, 0, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1 );
	}

	CG_DrawPlayerRank();

	// draw treasure icon if we have the flag
	// rain - #274 - use the playerstate instead of the clientinfo
	if( ps->powerups[PW_REDFLAG] || ps->powerups[PW_BLUEFLAG] ) {
		trap_R_SetColor( NULL );
		CG_DrawPic( Ccg_WideX(SCREEN_WIDTH) - 40, SCREEN_HEIGHT - 140 - value, 36, 36, cgs.media.objectiveShader );
	} else if ( ps->powerups[PW_OPS_DISGUISED] ) { // Disguised?
		CG_DrawPic( Ccg_WideX(SCREEN_WIDTH) - 40, SCREEN_HEIGHT - 140 - value, 36, 36, ps->persistant[PERS_TEAM] == TEAM_AXIS ? cgs.media.alliedUniformShader : cgs.media.axisUniformShader );
	}
    // Augment the local uniform icon without introducing enemy detection or
    // changing the objective icon priority. Read only the local snapshot.
    const bool ownCovert = ps->clientNum == cg.clientNum && ps->pm_type == PM_NORMAL &&
        ps->stats[STAT_HEALTH] > 0 && ps->stats[STAT_PLAYER_CLASS] == PC_COVERTOPS &&
        !(ps->pm_flags & (PMF_FOLLOW | PMF_LIMBO)) &&
        (ps->persistant[PERS_TEAM] == TEAM_AXIS || ps->persistant[PERS_TEAM] == TEAM_ALLIES) &&
        !cg.demoPlayback && !cg.cameraMode && !cg.showGameView && cg.mvTotalClients == 0;
    const auto cue = parazit::DisguiseStatus(cg_parazitDisguiseStatus.integer != 0, ownCovert,
        ps->powerups[PW_OPS_DISGUISED] != 0,
        ps->powerups[PW_REDFLAG] || ps->powerups[PW_BLUEFLAG],
        cg.disguiseLost.active, cg.time, cg.disguiseLost.time);
    if (cue != parazit::DisguiseCue::None) {
        const bool active = cue == parazit::DisguiseCue::Active;
        const char *label = CG_TranslateString(active ? "DISGUISED" : "DISGUISE LOST");
        const int right = static_cast<int>(Ccg_WideX(SCREEN_WIDTH) - 44);
        const int top = SCREEN_HEIGHT - 140 - value + 12;
        const int width = CG_DrawStrlen(label) * TINYCHAR_WIDTH;
        vec4_t bg = {.06f, .08f, .07f, .78f};
        vec4_t fg = {active ? .62f : 1.f, active ? .92f : .65f, active ? .66f : .28f, 1.f};
        CG_FillRect(right - width - 8, top - 3, width + 8, TINYCHAR_HEIGHT + 6, bg);
        CG_DrawStringExt(right - width - 4, top, label, fg, qfalse, qtrue,
            TINYCHAR_WIDTH, TINYCHAR_HEIGHT, 0);
    }
}

static char statsDebugStrings[6][512];
static int statsDebugTime[6];
static int statsDebugTextWidth[6];
static int statsDebugPos;

void CG_InitStatsDebug( void )
{
	memset( &statsDebugStrings, 0, sizeof(statsDebugStrings) );
	memset( &statsDebugTime, 0, sizeof(statsDebugTime) );
	statsDebugPos = -1;
}

void CG_StatsDebugAddText( const char *text )
{
	if( cg_debugSkills.integer ) {
		statsDebugPos++;

		if( statsDebugPos >= 6 )
			statsDebugPos = 0;

		Q_strncpyz( statsDebugStrings[statsDebugPos], text, 512 );
		statsDebugTime[statsDebugPos] = cg.time;
		statsDebugTextWidth[statsDebugPos] = CG_Text_Width_Ext( text, .15f, 0, &cgs.media.limboFont2 );

		CG_Printf( "%s\n", text );
	}
}

static void CG_DrawStatsDebug( void )
{
	int textWidth = 0;
	int i, x, y, w, h;

	if( !cg_debugSkills.integer )
		return;

	for( i = 0; i < 6; i++ ) {
		if( statsDebugTime[i] + 9000 > cg.time ) {
			if( statsDebugTextWidth[i] > textWidth )
				textWidth = statsDebugTextWidth[i];
		}
	}

	w = textWidth + 6;
	h = 9;
	x = Ccg_WideX(SCREEN_WIDTH) - w;
	y = (SCREEN_HEIGHT - 5 * ( 12 + 2 ) + 6 - 4) - 6 - h;	// don't ask

	i = statsDebugPos;

	do {
		vec4_t colour;

		if( statsDebugTime[i] + 9000 <= cg.time ) {
			break;
		}

        colour[0] = colour[1] = colour[2] = .5f;
		if( cg.time - statsDebugTime[i] > 5000 )
			colour[3] = .5f - .5f * ( ( cg.time - statsDebugTime[i] - 5000 ) / 4000.f );
		else
			colour[3] = .5f ;
		CG_FillRect( x, y, w, h, colour );

		colour[0] = colour[1] = colour[2] = 1.f;
		if( cg.time - statsDebugTime[i] > 5000 )
			colour[3] = 1.f - ( ( cg.time - statsDebugTime[i] - 5000 ) / 4000.f );
		else
			colour[3] = 1.f ;
		CG_Text_Paint_Ext( (float)Ccg_WideX(SCREEN_WIDTH) - 3 - statsDebugTextWidth[i], y + h - 2, .15f, .15f, colour, statsDebugStrings[i], 0, 0, ITEM_TEXTSTYLE_NORMAL, &cgs.media.limboFont2 );

		y -= h;

		i--;
		if( i < 0 )
			i = 6 - 1;
	} while( i != statsDebugPos );
}

//bani
void CG_DrawDemoRecording( void ) {
	char status[1024];
	char demostatus[128];
	char wavestatus[128];

	if( !cl_demorecording.integer && !cl_waverecording.integer ) {
		return;
	}

	if( !cg_recording_statusline.integer ) {
		return;
	}

	if( cl_demorecording.integer ) {
		Com_sprintf( demostatus, sizeof( demostatus ), " demo %s: %ik ", cl_demofilename.string, cl_demooffset.integer / 1024 );
	} else {
		strncpy( demostatus, "", sizeof( demostatus ) );
	}

	if( cl_waverecording.integer ) {
		Com_sprintf( wavestatus, sizeof( demostatus ), " audio %s: %ik ", cl_wavefilename.string, cl_waveoffset.integer / 1024 );
	} else {
		strncpy( wavestatus, "", sizeof( wavestatus ) );
	}

	Com_sprintf( status, sizeof( status ), "RECORDING%s%s", demostatus, wavestatus );

	CG_Text_Paint_Ext( 5, cg_recording_statusline.integer, 0.2f, 0.2f, colorWhite, status, 0, 0, 0, &cgs.media.limboFont2 );
}

/*
=================
CG_Draw2D
=================
*/
static bool CG_SupportPosition( vec3_t position ) {
	const auto &request = cg.supportRequest;
	if ( request.sender < 0 || request.sender >= MAX_CLIENTS ||
		request.expires <= cg.time || !cg.snap || cg.showGameView ||
		cg.cameraMode || cg.intermissionStarted ) {
		return false;
	}

	const playerState_t &ps = cg.snap->ps;
	const clientInfo_t &sender = cgs.clientinfo[request.sender];
	if ( ps.clientNum != cg.clientNum || ps.persistant[PERS_TEAM] != request.team ||
		ps.stats[STAT_PLAYER_CLASS] != request.playerClass || ps.pm_type != PM_NORMAL ||
		(ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) || !sender.infoValid ||
		sender.team != request.team ) {
		cg.supportRequest = {};
		return false;
	}

	const centity_t &teammate = cg_entities[request.sender];
	if ( teammate.currentValid && teammate.currentState.eType == ET_PLAYER ) {
		VectorCopy( teammate.lerpOrigin, position );
	} else {
		VectorCopy( request.origin, position );
	}
	position[2] += 36.0f;
	return true;
}

static void CG_DrawTacticalPing() {
    if (!cg.tacticalPing.active) return;
    const auto &ps = cg.snap->ps;
    const int sender = cg.tacticalPing.sender;
    const bool eligible = cg_parazitTacticalPing.integer && !cg.cameraMode &&
        !cg.renderingThirdPerson && !cg.demoPlayback && cg.mvTotalClients == 0 &&
        !cg.showGameView && !cg.zoomedBinoc && ps.clientNum == cg.clientNum &&
        ps.pm_type == PM_NORMAL && ps.stats[STAT_HEALTH] > 0 &&
        !(ps.pm_flags & (PMF_LIMBO | PMF_FOLLOW)) &&
        ps.persistant[PERS_TEAM] == cg.tacticalPing.team &&
        sender >= 0 && sender < MAX_CLIENTS && cgs.clientinfo[sender].infoValid &&
        cgs.clientinfo[sender].team == cg.tacticalPing.team;
    if (!parazit::TacticalPingVisible(eligible, cg.time, cg.tacticalPing.start)) {
        cg.tacticalPing = {};
        return;
    }
    vec2_t point;
    if (!WorldToScreen(cg.tacticalPing.origin, point) || cg.refdef.width <= 0 || cg.refdef.height <= 0) return;
    const float screenWidth = Ccg_WideX(SCREEN_WIDTH);
    const float x = point[0] * screenWidth / cg.refdef.width;
    const float y = point[1] * SCREEN_HEIGHT / cg.refdef.height;
    if (!(x > 18.f && x < screenWidth - 18.f && y > 45.f && y < SCREEN_HEIGHT - 40.f)) return;
    const float alpha = Com_Clamp(0.f, 1.f,
        (parazit::TacticalPingDuration - (cg.time - cg.tacticalPing.start)) / 500.f);
    vec4_t color = {1.f, .75f, .20f, alpha};
    vec4_t shadow = {.08f, .06f, .02f, .75f * alpha};
    // Original four corner marker, fixed location; no tracking or wall outline.
    CG_FillRect(x-9,y-9,18,18,shadow);
    CG_FillRect(x-9,y-9,18,2,color);
    CG_FillRect(x-9,y+7,18,2,color);
    CG_FillRect(x-9,y-7,2,14,color);
    CG_FillRect(x+7,y-7,2,14,color);
    const int distance = int(Distance(ps.origin,cg.tacticalPing.origin) / OBJIND_UNITS_PER_METER + .5f);
    const char* label = va("PING %d m", distance);
    const float width = CG_DrawStrlen(label) * SMALLCHAR_WIDTH;
    CG_DrawSmallStringColor(int(Com_Clamp(4.f,screenWidth-width-4.f,x-width*.5f)),int(y-25.f),label,color);
}

static void CG_DrawSupportMarker() {
	vec3_t position;
	if ( !CG_SupportPosition(position) ) {
		return;
	}

	const float screenWidth = Ccg_WideX(SCREEN_WIDTH);
	vec2_t point;
	const bool projected = WorldToScreen( position, point );
	const float x = projected ? point[0] * screenWidth / cg.refdef.width : 0.0f;
	const float y = projected ? point[1] * SCREEN_HEIGHT / cg.refdef.height : 0.0f;
	const bool onScreen = projected && x >= 0.0f && x <= screenWidth &&
		y >= 0.0f && y <= SCREEN_HEIGHT;

	vec3_t direction;
	VectorSubtract( position, cg.refdef.vieworg, direction );
	const bool left = DotProduct(direction, cg.refdef.viewaxis[1]) > 0;
	const int distance = static_cast<int>(Distance(cg.snap->ps.origin, position) / OBJIND_UNITS_PER_METER + 0.5f);
	const auto &sender = cgs.clientinfo[cg.supportRequest.sender];
	const bool showHealth = cg_advancedHealthIndicator.integer &&
		cg.supportRequest.playerClass == PC_MEDIC && sender.teamHealthKnown && sender.health >= 0;
	const bool showInjury = cg_advancedHealthIndicator.integer &&
		cg.injuryHud.expires > cg.time &&
		cg.injuryHud.clientNum == cg.supportRequest.sender;
	const char *const injuryLevels[] = {"", "Mild", "Moderate", "Severe"};
	char injuryText[96] = "";
	if (showInjury && cg.injuryHud.armSeverity > 0) {
		Q_strcat(injuryText, sizeof(injuryText),
			va("  Arm: %s", injuryLevels[cg.injuryHud.armSeverity]));
	}
	if (showInjury && cg.injuryHud.legSeverity > 0) {
		Q_strcat(injuryText, sizeof(injuryText),
			va("  Leg: %s", injuryLevels[cg.injuryHud.legSeverity]));
	}
	if (showInjury && cg.injuryHud.bleeding) {
		Q_strcat(injuryText, sizeof(injuryText), "  Bleeding");
	}
	// CG_SupportPosition already validates the local class, team and live request.
	const char *label = showHealth
		? va("%s%s  %d HP  %d m%s%s", !onScreen && left ? "< " : "",
			CG_TranslateString(cg.supportRequest.label), sender.health, distance,
			injuryText, !onScreen && !left ? " >" : "")
		: va("%s%s  %d m%s%s", !onScreen && left ? "< " : "",
			CG_TranslateString(cg.supportRequest.label), distance, injuryText,
			!onScreen && !left ? " >" : "");
	const int width = CG_DrawStrlen(label) * SMALLCHAR_WIDTH;
	const float center = onScreen ? x : (left ? 16.0f : screenWidth - 16.0f);
	const int textX = static_cast<int>(Com_Clamp(12.0f, screenWidth - width - 12.0f, center - width * 0.5f));
	const int textY = onScreen ? static_cast<int>(Com_Clamp(54.0f, 388.0f, y - 16.0f)) : 152;
	vec4_t background = { 0.04f, 0.08f, 0.10f, 0.86f };
	vec4_t accent = { 0.42f, 0.90f, 1.0f, 1.0f };
	if (showHealth && sender.health <= 25) Vector4Set(accent, 1.f, .32f, .32f, 1.f);
	else if (showHealth && sender.health <= 50) Vector4Set(accent, 1.f, .78f, .25f, 1.f);
	CG_FillRect( textX - 5, textY - 3, width + 10, SMALLCHAR_HEIGHT + 6, background );
	CG_FillRect( textX - 5, textY - 3, 2, SMALLCHAR_HEIGHT + 6, accent );
	CG_DrawSmallStringColor( textX, textY, label, accent );
}

// Original, asset-free corner marker for the local player's existing hit notice.
static void CG_DrawHitmarker() {
    if (!cg_hitmarker.integer || cg.cameraMode || cg.renderingThirdPerson ||
        cg.demoPlayback || cg.mvTotalClients > 0 || cg.showGameView || cg.zoomedBinoc || cg_drawCrosshair.integer < 0) return;
    const auto &ps = cg.snap->ps;
    if (ps.clientNum != cg.clientNum || ps.pm_type != PM_NORMAL || ps.stats[STAT_HEALTH] <= 0 ||
        (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
        (ps.persistant[PERS_TEAM] != TEAM_AXIS && ps.persistant[PERS_TEAM] != TEAM_ALLIES)) return;
    const int duration = parazit_hud::HitmarkerDuration(cg_hitmarkerDuration.integer);
    const int hitAge = cg.time - cg.hitmarker.time;
    const int eliminationAge = cg.time - cg.hitmarker.eliminationTime;
    if (!cg_hitmarkerElimination.integer || eliminationAge < 0 || eliminationAge >= duration)
        cg.hitmarker.eliminationActive = false;
    if (hitAge < 0 || hitAge >= duration) cg.hitmarker.kind = 0;
    const bool elimination = cg.hitmarker.eliminationActive;
    if (!elimination && !cg.hitmarker.kind) return;
    const bool head = !elimination && cg.hitmarker.kind == static_cast<int>(parazit_hud::HitmarkerKind::Head);
    const int age = elimination ? eliminationAge : hitAge;
    const float alpha = Com_Clamp(0.f, 1.f, 2.f * (duration - age) / duration);
    vec4_t color = {1.f, 1.f, 1.f, alpha};
    if (cg_hitmarkerPalette.integer == 1) {
        if (elimination) Vector4Set(color, 1.f, 1.f, 1.f, alpha);
        else if (head) Vector4Set(color, 1.f, .48f, .86f, alpha);
        else Vector4Set(color, .32f, 1.f, 1.f, alpha);
    } else if (elimination) Vector4Set(color, .40f, 1.f, .48f, alpha);
    else if (head) Vector4Set(color, 1.f, .73f, .22f, alpha);
    const float cx = .5f * Ccg_WideX(SCREEN_WIDTH);
    const float cy = .5f * SCREEN_HEIGHT;
    const float sizeScale = Com_Clamp(50, 200, cg_hitmarkerSize.integer) / 100.f;
    const float thicknessScale = Com_Clamp(50, 300, cg_hitmarkerThickness.integer) / 100.f;
    const float gap = (elimination ? 11.f : head ? 9.f : 7.f) * sizeScale;
    const float arm = (elimination ? 8.f : head ? 7.f : 5.f) * sizeScale;
    const float thickness = (elimination ? 2.f : 1.5f) * thicknessScale;
    // The confirmed-elimination cue has four extra corner dots and a larger
    // shape. It takes precedence over simultaneous hit notices without color alone.
    for (int sx : {-1, 1}) for (int sy : {-1, 1}) {
        const float x = cx + sx * gap;
        const float y = cy + sy * gap;
        CG_FillRect(sx < 0 ? x - arm : x, sy < 0 ? y - thickness : y, arm, thickness, color);
        CG_FillRect(sx < 0 ? x - thickness : x, sy < 0 ? y - arm : y, thickness, arm, color);
        if (elimination) CG_FillRect(cx + sx * (gap + arm + 1.f) - 1.5f,
            cy + sy * (gap + arm + 1.f) - 1.5f, 3.f, 3.f, color);
    }
    if (head && cg_parazitHeadshotLabel.integer) {
        const char *label = CG_TranslateString("HEADSHOT");
        const int width = CG_DrawStrlen(label) * SMALLCHAR_WIDTH;
        vec4_t labelColor = {1.f, .73f, .22f, alpha};
        CG_DrawSmallStringColor(static_cast<int>(cx - width * .5f),
            static_cast<int>(cy - gap - arm - SMALLCHAR_HEIGHT - 4.f), label, labelColor);
    }
}

// Asset-free, eight-sector incoming-damage cue. No attacker identity, position
// or new network data: display only the existing local damage direction.
static void CG_DrawDamageIndicator() {
    if (!cg_damageIndicator.integer || cg_parazitDamageDirectionStyle.integer == 2 || !cg.damageIndicator.damage || cg.cameraMode ||
        cg.renderingThirdPerson || cg.demoPlayback || cg.mvTotalClients > 0 || cg.showGameView || cg.zoomedBinoc) return;
    const auto &ps = cg.snap->ps;
    if (ps.clientNum != cg.clientNum || ps.pm_type != PM_NORMAL || ps.stats[STAT_HEALTH] <= 0 ||
        (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
        (ps.persistant[PERS_TEAM] != TEAM_AXIS && ps.persistant[PERS_TEAM] != TEAM_ALLIES)) return;
    const int duration = parazit_hud::DamageIndicatorDuration(cg_damageIndicatorDuration.integer);
    const int age = cg.time - cg.damageIndicator.time;
    if (age < 0 || age >= duration) { cg.damageIndicator = {}; return; }
    const float opacity = parazit_hud::DamageIndicatorPercent(cg_damageIndicatorOpacity.integer, 0, 100) / 100.f;
    const int fadeMs = (std::clamp)(cg_parazitDamageDirectionFade.integer, 0, 2000);
    float fadeAlpha = 2.f * (duration - age) / duration;
    if (fadeMs > 0) {
        if (age <= duration - fadeMs) fadeAlpha = 1.f;
        else fadeAlpha = static_cast<float>(duration - age) / static_cast<float>(fadeMs);
    }
    const float alpha = opacity * Com_Clamp(0.f, 1.f, fadeAlpha);
    if (alpha <= 0.f) return;
    vec4_t color = {1.f, .28f, .22f, alpha};
    switch (cg_damageIndicatorPalette.integer) {
        case 1: Vector4Set(color, 1.f, .78f, .22f, alpha); break;
        case 2: Vector4Set(color, .32f, 1.f, 1.f, alpha); break;
        case 3: Vector4Set(color, 1.f, 1.f, 1.f, alpha); break;
        default: break;
    }
    const float intensity = parazit_hud::DamageIndicatorPercent(cg_damageIndicatorIntensity.integer, 50, 200) / 100.f;
    const float strength = .8f + parazit_hud::DamageIndicatorPercent(cg.damageIndicator.damage, 1, 60) / 100.f;
    const float distanceScale = (std::clamp)(cg_parazitDamageDirectionScale.value, 0.25f, 2.f);
    const float size = intensity * strength * distanceScale;
    const int viewYaw = ANGLE2SHORT(cg.refdefViewAngles[YAW]) >> 8;
    const int sector = parazit_hud::DamageSector(cg.damageIndicator.sourceYaw, viewYaw);
    constexpr float dx[8] = {0.f, -.7071f, -1.f, -.7071f, 0.f, .7071f, 1.f, .7071f};
    constexpr float dy[8] = {-1.f, -.7071f, 0.f, .7071f, 1.f, .7071f, 0.f, -.7071f};
    const float cx = .5f * Ccg_WideX(SCREEN_WIDTH);
    const float cy = .5f * SCREEN_HEIGHT;
    // Keep the bottom cue clear of the construction progress hint.
    constexpr float radius = 112.f;
    vec4_t outline = {0.f, 0.f, 0.f, alpha * .85f};
    for (int i = 0; i < 8; ++i) {
        if (cg_parazitDamageDirectionStyle.integer == 0 && (i & 1) != 0) continue;
        if (sector >= 0 ? i != sector : (i & 1) != 0) continue;
        // Unknown/vertical damage appears as four equal dots, not a false direction.
        const int steps = sector >= 0 ? 2 : 0;
        const float thickness = (sector >= 0 ? 2.8f : 3.5f) * size;
        // Draw the dark silhouette first, then the continuous colored shape.
        for (int pass = 0; pass < 2; ++pass) for (int j = -steps; j <= steps; ++j) {
            const float tangent = j * 2.5f * size;
            const float radial = radius - (j < 0 ? -j : j) * 2.25f * size;
            const float x = cx + dx[i] * radial - dy[i] * tangent;
            const float y = cy + dy[i] * radial + dx[i] * tangent;
            const float width = thickness + (pass == 0 ? 1.6f : 0.f);
            CG_FillRect(x - width * .5f, y - width * .5f, width, width, pass == 0 ? outline : color);
        }
    }
}

static void CG_DrawBleedingIndicator() {
	if (!cg_bleedingIndicator.integer || !cg.bleedingActive || cg.cameraMode ||
		cg.renderingThirdPerson || cg.demoPlayback || cg.mvTotalClients > 0 ||
		cg.showGameView || cg.zoomedBinoc || !cg.snap) {
		return;
	}

	const playerState_t &ps = cg.snap->ps;
	if (ps.clientNum != cg.clientNum || ps.pm_type != PM_NORMAL ||
		ps.stats[STAT_HEALTH] <= 0 || (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
		(ps.persistant[PERS_TEAM] != TEAM_AXIS && ps.persistant[PERS_TEAM] != TEAM_ALLIES)) {
		return;
	}

	const char *label = CG_TranslateString("BLEEDING");
	const int x = 18;
	const int y = SCREEN_HEIGHT - 54;
	const int width = CG_DrawStrlen(label) * SMALLCHAR_WIDTH;
	vec4_t background = {0.08f, 0.02f, 0.02f, 0.84f};
	vec4_t accent = {1.f, 0.28f, 0.22f, 1.f};
	CG_FillRect(x - 5, y - 3, width + 10, SMALLCHAR_HEIGHT + 6, background);
	CG_FillRect(x - 5, y - 3, 2, SMALLCHAR_HEIGHT + 6, accent);
	CG_DrawSmallStringColor(x, y, label, accent);
}

static void CG_DrawShellShock() {
	const int effects = cg_shellShockEffects.integer;
	if (!(effects & 1) || cg.shellShock.expires <= cg.time ||
		cg.shellShock.severity <= 0 || cg.cameraMode || cg.renderingThirdPerson ||
		cg.demoPlayback || cg.mvTotalClients > 0 || cg.showGameView || !cg.snap) {
		return;
	}
	const playerState_t &ps = cg.snap->ps;
	if (ps.clientNum != cg.clientNum || ps.pm_type != PM_NORMAL ||
		ps.stats[STAT_HEALTH] <= 0 || (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
		(ps.persistant[PERS_TEAM] != TEAM_AXIS && ps.persistant[PERS_TEAM] != TEAM_ALLIES)) {
		return;
	}
	const int remaining = cg.shellShock.expires - cg.time;
	const int duration = cg.shellShock.duration > 0 ? cg.shellShock.duration : 1;
	float fade = static_cast<float>(remaining) / static_cast<float>(duration);
	if (fade > 1.f) fade = 1.f;
	if (fade < 0.f) fade = 0.f;
	const int severity = cg.shellShock.severity > 3 ? 3 : cg.shellShock.severity;
	int intensity = cg.shellShock.intensity;
	if (intensity < 0) intensity = 0;
	if (intensity > 200) intensity = 200;
	const float strength = fade * severity * (intensity * 0.01f);
	if (strength <= 0.01f) {
		return;
	}
	// Subtle non-flashing warm tint and edge bands; their opacity recovers
	// continuously as the server-supplied interval runs out.
	vec4_t edge = {0.16f, 0.12f, 0.08f, 0.05f * strength};
	if (edge[3] > 0.35f) edge[3] = 0.35f;
	const float bandX = SCREEN_WIDTH * 0.07f;
	const float bandY = SCREEN_HEIGHT * 0.07f;
	CG_FillRect(0, 0, SCREEN_WIDTH, bandY, edge);
	CG_FillRect(0, SCREEN_HEIGHT - bandY, SCREEN_WIDTH, bandY, edge);
	CG_FillRect(0, 0, bandX, SCREEN_HEIGHT, edge);
	CG_FillRect(SCREEN_WIDTH - bandX, 0, bandX, SCREEN_HEIGHT, edge);
	vec4_t tint = {0.38f, 0.33f, 0.22f, 0.035f * strength};
	if (tint[3] > 0.08f) tint[3] = 0.08f;
	CG_FillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, tint);
}

static void CG_DrawSuppression() {
    if (!CG_LocalSuppressionEligible()) { cg.suppression = {}; return; }
    const float rawLevel = parazit::SuppressionLevel(cg.time, cg.suppression.time, cg.suppression.strength);
    const float scale = (std::clamp)(cg_parazitSuppressionScale.value / 100.f, 0.25f, 1.5f);
    const float level = (std::clamp)(rawLevel * scale, 0.f, 1.f);
    if (level <= 0.f) { cg.suppression = {}; return; }
    // Never stack two full edge effects during active shell shock.
    if ((cg_shellShockEffects.integer & 1) && cg.shellShock.expires > cg.time &&
        cg.shellShock.severity > 0 && cg.shellShock.intensity > 0) return;
    const float width = Ccg_WideX(SCREEN_WIDTH);
    // Fading peripheral darkening, no flashing, sound, directional cue, or view kick.
    for (int i = 0; i < 3; ++i) {
        const float inset = i * 7.f;
        const float thickness = 7.f;
        vec4_t color = {0.08f, 0.09f, 0.10f, level * (0.18f - .05f * i)};
        CG_FillRect(inset, inset, width - 2.f * inset, thickness, color);
        CG_FillRect(inset, SCREEN_HEIGHT - inset - thickness, width - 2.f * inset, thickness, color);
        CG_FillRect(inset, inset + thickness, thickness, SCREEN_HEIGHT - 2.f * (inset + thickness), color);
        CG_FillRect(width - inset - thickness, inset + thickness, thickness,
            SCREEN_HEIGHT - 2.f * (inset + thickness), color);
    }
}

// Advanced Spectator overlay (3.5.0): read-only information for the currently
// followed player. Uses only existing snapshot/clientinfo data; drawing is
// opt-in so classic spectator HUD stays unchanged when cg_parazitSpectatorInfo=0.
static void CG_DrawSpectatorInfo( void ) {
	if (!cg_parazitSpectatorInfo.integer || !cg.snap || cg.demoPlayback ||
	    cg.mvTotalClients > 0 || cg.showGameView) return;
	const auto &ps = cg.snap->ps;
	if (ps.persistant[PERS_TEAM] != TEAM_SPECTATOR &&
	    !(ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO))) return;
	const int target = ps.clientNum;
	if (target < 0 || target >= MAX_CLIENTS) return;
	const auto &ci = cgs.clientinfo[target];
	const char *teamName = ci.team == TEAM_AXIS ? "Axis" :
	                       ci.team == TEAM_ALLIES ? "Allies" : "Spectator";
	char line[192];
	if (ci.infoValid && target != cg.clientNum) {
		Com_sprintf(line, sizeof(line), "%s^7  %s  %d HP  /follownext /followprev",
		            ci.name, teamName, ps.stats[STAT_HEALTH]);
	} else {
		Com_sprintf(line, sizeof(line), "Spectator  %s  /follownext /followprev", teamName);
	}
	const int width = CG_DrawStrlen(line) * SMALLCHAR_WIDTH;
	const int x = 12;
	const int y = 44;
	vec4_t background = {0.04f, 0.06f, 0.08f, 0.78f};
	vec4_t accent = {0.85f, 0.88f, 0.92f, 1.f};
	CG_FillRect(x - 4, y - 3, width + 8, SMALLCHAR_HEIGHT + 6, background);
	CG_FillRect(x - 4, y - 3, 2, SMALLCHAR_HEIGHT + 6, accent);
	CG_DrawSmallStringColor(x, y, line, accent);
}

// PARAZIT-Mod 4.2.0 Weapon Statistics HUD + interactive HUD editor preview.
// Position is normalized 0..100 (percent of the 640x480 HUD canvas), snapped to
// a 5% grid while cg_parazitHudEditor is active.
static void CG_DrawWeaponStatsHud( void ) {
    if (cg_parazitHudEditor.integer) {
        vec4_t grid = {0.35f, 0.75f, 1.f, 0.16f};
        for (int i = 1; i < 20; ++i) CG_FillRect(i * 32.f, 0.f, 1.f, 480.f, grid);
        for (int i = 1; i < 12; ++i) CG_FillRect(0.f, i * 40.f, 640.f, 1.f, grid);
        vec4_t info = {0.95f, 0.85f, 0.55f, 0.9f};
        CG_DrawStringExt(8, 8, "HUD EDITOR: cg_parazitWeaponStatsHUDX/Y (percent, 5% grid)", info, qfalse, qtrue, 6, 12, 64);
    }
    if (!cg_parazitWeaponStatsHUD.integer || !cg_parazitWeaponHudText[0] ||
        cg.demoPlayback || cg.mvTotalClients > 0 || cg.showGameView || cg_parazitHudEditor.integer) return;
    float xPct = (std::clamp)(cg_parazitWeaponStatsHUDX.integer, 0, 100);
    float yPct = (std::clamp)(cg_parazitWeaponStatsHUDY.integer, 0, 100);
    if (cg_parazitHudEditor.integer) {
        xPct = (std::round)(xPct / 5.f) * 5.f;
        yPct = (std::round)(yPct / 5.f) * 5.f;
    }
    const float scale = (std::clamp)(cg_parazitWeaponStatsHUDScale.value, 0.5f, 2.f);
    const float opacity = (std::clamp)(cg_parazitWeaponStatsHUDOpacity.integer, 0, 100) / 100.f;
    const int cw = (std::max)(4, static_cast<int>(6.f * scale + 0.5f));
    const int ch = (std::max)(8, static_cast<int>(12.f * scale + 0.5f));
    const int maxChars = 180 / (std::max)(1, cw / 6);
    const int textW = (std::min)(180, CG_DrawStrlen(cg_parazitWeaponHudText)) * cw;
    float x = xPct * 6.4f;
    const int y = static_cast<int>(yPct * 4.8f);
    const int align = (std::clamp)(cg_parazitWeaponStatsHUDAlign.integer, 0, 3);
    if (align == 2) x -= textW * 0.5f;
    else if (align == 3) x -= static_cast<float>(textW);
    x = (std::clamp)(x, 4.f, SCREEN_WIDTH - static_cast<float>(textW) - 4.f);
    vec4_t bg = {0.04f, 0.05f, 0.07f, 0.72f * opacity};
    CG_FillRect(x - 3.f, static_cast<float>(y) - 2.f,
        static_cast<float>(textW) + 6.f, static_cast<float>(ch) + 4.f, bg);
    vec4_t color = {0.92f, 0.94f, 1.f, opacity};
    CG_DrawStringExt(static_cast<int>(x), y, cg_parazitWeaponHudText, color, qfalse, qtrue, cw, ch, maxChars);
}

static void CG_DrawMedicIndicators( void ) {
    if (!cg_parazitMedicIndicators.integer || cg_parazitHudEditor.integer || cg.showGameView ||
        cg.demoPlayback || cg.mvTotalClients > 0 || !cg.snap) return;
    const int updated = cg.parazitMedicIndUpdated;
    if (updated <= 0 || cg.time < updated || cg.time - updated > 3000) return;
    const auto& ps = cg.snap->ps;
    if (ps.pm_type != PM_NORMAL || ps.stats[STAT_HEALTH] <= 0 ||
        (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) || ps.persistant[PERS_TEAM] == TEAM_SPECTATOR) return;
    const int count = (std::clamp)(cg.parazitMedicIndCount, 0, 4);
    if (count <= 0) return;
    const float screenWidth = Ccg_WideX(SCREEN_WIDTH);
    float y = 210.f;
    for (int i = 0; i < count; ++i) {
        const auto& e = cg.parazitMedicInd[i];
        if (e.slot < 0 || e.slot >= MAX_CLIENTS) continue;
        const clientInfo_t& ci = cgs.clientinfo[e.slot];
        if (!ci.infoValid || ci.team != ps.persistant[PERS_TEAM]) continue;
        vec4_t color = {0.86f, 0.90f, 0.55f, 0.92f};
        if (e.severity >= 2) { color[0] = 1.f; color[1] = 0.30f; color[2] = 0.26f; color[3] = 0.96f; }
        else if (e.severity == 1) { color[0] = 1.f; color[1] = 0.68f; color[2] = 0.22f; color[3] = 0.96f; }
        vec4_t bg = {0.03f, 0.05f, 0.08f, 0.72f};
        CG_FillRect(10.f, y - 2.f, 230.f, 17.f, bg);
        CG_FillRect(10.f, y - 2.f, 3.f, 17.f, color);
        char line[128];
        const char* name = ci.name[0] ? ci.name : "Teammate";
        if (e.canRevive) {
            Com_sprintf(line, sizeof(line), "REVIVE %s  %dm", name, e.distM);
        } else {
            Com_sprintf(line, sizeof(line), "%s  %d/%d HP  %s  %dm", name, e.health, e.maxHealth,
                e.severity >= 1 ? "WOUNDED" : "LIGHT", e.distM);
        }
        CG_DrawSmallStringColor(16, y, line, color);
        // Team-only on-screen marker for visible wounded/revivable teammates.
        if (cg_entities[e.slot].currentValid) {
            vec3_t pos;
            VectorCopy(cg_entities[e.slot].lerpOrigin, pos);
            pos[2] += 36.f;
            vec2_t pt;
            if (WorldToScreen(pos, pt) && cg.refdef.width > 0 && cg.refdef.height > 0) {
                const float sx = pt[0] * screenWidth / cg.refdef.width;
                const float sy = pt[1] * SCREEN_HEIGHT / cg.refdef.height;
                if (sx > 10.f && sx < screenWidth - 10.f && sy > 10.f && sy < SCREEN_HEIGHT - 10.f) {
                    vec4_t shadow = {0.f, 0.f, 0.f, 0.58f};
                    CG_FillRect(sx - 9.f, sy - 9.f, 18.f, 18.f, shadow);
                    CG_FillRect(sx - 9.f, sy - 9.f, 18.f, 2.f, color);
                    CG_FillRect(sx - 9.f, sy + 7.f, 18.f, 2.f, color);
                    CG_FillRect(sx - 9.f, sy - 7.f, 2.f, 14.f, color);
                    CG_FillRect(sx + 7.f, sy - 7.f, 2.f, 14.f, color);
                    char dist[24];
                    if (e.canRevive) Com_sprintf(dist, sizeof(dist), "REVIVE %dm", e.distM);
                    else Com_sprintf(dist, sizeof(dist), "%dHP %dm", e.health, e.distM);
                    CG_DrawSmallStringColor(static_cast<int>(sx) + 11, static_cast<int>(sy) - 5, dist, color);
                }
            }
        }
        y += 20.f;
    }
}

static void CG_Draw2D( void ) {
	CG_ScreenFade();

	// Arnout: no 2d when in esc menu
	// FIXME: do allow for quickchat (bleh)
	// Gordon: Removing for now
/*	if( trap_Key_GetCatcher() & KEYCATCH_UI ) {
		return;
	}*/

	if( cg.snap->ps.pm_type == PM_INTERMISSION ) {
		CG_DrawIntermission();
		return;
	} else {
		if( cgs.dbShowing ) {
			CG_Debriefing_Shutdown();
		}
	}

	if( cg.editingSpeakers ) {
		CG_SpeakerEditorDraw();
		return;
	}

	//bani - #127 - no longer cheat protected, we draw crosshair/reticle in non demoplayback
	if ( cg_draw2D.integer == 0 ) {
		if( cg.demoPlayback ) {
			return;
		}
		// Jaybird - do not draw crosshair if on spectator
		if( cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR )
			CG_DrawCrosshair();
		CG_DrawFlashFade();
		return;
	}

	if( !cg.cameraMode ) {
		CG_DrawFlashBlendBehindHUD();
		CG_DrawShellShock();
		CG_DrawSuppression();
		CG_ParazitBattlefieldOverlay();

		if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR ) {
			CG_DrawSpectator();
			CG_DrawCrosshair();
			CG_DrawCrosshairNames();

			// NERVE - SMF - we need to do this for spectators as well
			CG_DrawTeamInfo();
		} else {
    		CG_DrawCrosshairNames();

			// don't draw any status if dead
			if ( cg.snap->ps.stats[STAT_HEALTH] > 0 || (cg.snap->ps.pm_flags & PMF_FOLLOW) ) {

				CG_DrawCrosshair();

				CG_DrawNoShootIcon();
			}

			CG_DrawTeamInfo();

			if ( cg_drawStatus.integer ) {
				Menu_PaintAll();
				CG_DrawTimedMenus();
			}
		}

		CG_DrawVote();
	}

	// don't draw center string if scoreboard is up
	if ( !CG_DrawScoreboard() ) {
		if( cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR ) {
			rectDef_t rect;

			if( cg.snap->ps.stats[STAT_HEALTH] > 0 ) {
				CG_DrawPlayerStatusHead();
				CG_DrawPlayerStatus();
				CG_DrawObjectiveStatus();
				CG_DrawObjectiveDynamiteCountdown();
				CG_DrawSupportMarker();
				CG_DrawMedicIndicators();
				CG_DrawTacticalPing();
				CG_DrawBleedingIndicator();
				CG_DrawHitmarker();
				CG_DrawDamageIndicator();
				CG_DrawWeaponStatsHud();
				CG_DrawPlayerStats();
			}

			CG_DrawLivesLeft();

			// Cursor hint
			rect.w = rect.h = 48;
			rect.x = .5f * Ccg_WideX(SCREEN_WIDTH) - .5f * rect.w;
			rect.y = 260;
			CG_DrawCursorhint( &rect );

			// Stability bar
			rect.x = 50;
			rect.y = 208;
			rect.w = 10;
			rect.h = 64;
			CG_DrawWeapStability( &rect );

			// Stats Debugging
			CG_DrawStatsDebug();
		}

		if (!cg_paused.integer) {
			CG_DrawUpperRight();
		}

		CG_DrawParazitWatermark();
		CG_DrawLagometer();

		CG_DrawCenterString();
		CG_DrawBCenterString();
		CG_DrawArtilleryHint();
		CG_DrawKillSpreeMessages();
		CG_DrawKillNotifications();  // Custom kill/death notifications
		CG_DrawPMItems();
		CG_DrawPMItemsBig();

		CG_DrawFollow();
		CG_DrawWarmup();

		CG_DrawNotify();

		if ( cg_drawCompass.integer ) {
			CG_DrawNewCompass();
		}

		if ( cg_drawObjectiveIndicators.integer &&
		     cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR &&
		     ( cg.snap->ps.stats[STAT_HEALTH] > 0 || (cg.snap->ps.pm_flags & PMF_FOLLOW) ) ) {
			CG_DrawObjectiveIndicators();
		}

		CG_DrawObjectiveInfo();

		CG_DrawSpectatorMessage();

		CG_DrawLimboMessage();

		CG_DrawSpectatorInfo();
	} else {
		if(cgs.eventHandling != (qboolean)CGAME_EVENT_NONE) {
//			qboolean old = cg.showGameView;

//			cg.showGameView = qfalse;
			// draw cursor
			trap_R_SetColor( NULL );
			CG_DrawPic( cgDC.cursorx-14, cgDC.cursory-14, 32, 32, cgs.media.cursorIcon);
//			cg.showGameView = old;
		}
	}

	if( cg.showFireteamMenu ) {
		CG_Fireteams_Draw();
	}

	// Info overlays
	CG_DrawOverlays();

	// OSP - window updates
	CG_windowDraw();

	// Ridah, draw flash blends now
	CG_DrawFlashBlend();

	CG_DrawDemoRecording();
	if (cgs.eventHandling == CGAME_EVENT_HUDEDITOR) CG_DrawParazitHudEditor();
	else if (cgs.eventHandling == CGAME_EVENT_CROSSHAIREDITOR) CG_DrawParazitCrosshairEditor();
}

// NERVE - SMF
void CG_StartShakeCamera( float p ) {
	cg.cameraShakeScale = p;

	cg.cameraShakeLength = 1000 * (p*p);
	cg.cameraShakeTime = int(cg.time + cg.cameraShakeLength);
	cg.cameraShakePhase = crandom()*M_PI; // start chain in random dir
}

void CG_ShakeCamera() {
	float x, val;

	if ( cg.time > cg.cameraShakeTime ) {
		cg.cameraShakeScale = 0; // JPW NERVE all pending explosions resolved, so reset shakescale
		return;
	}
	
	// JPW NERVE starts at 1, approaches 0 over time
	x = (cg.cameraShakeTime - cg.time) / cg.cameraShakeLength;

	// ydnar: move the camera
	#if 0
		// up/down
		val = sin(M_PI * 8 * x + cg.cameraShakePhase) * x * 18.0f * cg.cameraShakeScale;
		cg.refdefViewAngles[0] += val; 

		// left/right
		val = sin(M_PI * 15 * x + cg.cameraShakePhase) * x * 16.0f * cg.cameraShakeScale;
		cg.refdefViewAngles[1] += val;
	#else
		// move
		val = sin( M_PI * 7 * x + cg.cameraShakePhase ) * x * 4.0f * cg.cameraShakeScale;
		cg.refdef.vieworg[ 2 ] += val;
		val = sin( M_PI * 13 * x + cg.cameraShakePhase ) * x * 4.0f * cg.cameraShakeScale;
		cg.refdef.vieworg[ 1 ] += val;
		val = cos( M_PI * 17 * x + cg.cameraShakePhase ) * x * 4.0f * cg.cameraShakeScale;
		cg.refdef.vieworg[ 0 ] += val;
	#endif

	AnglesToAxis( cg.refdefViewAngles, cg.refdef.viewaxis );
}
// -NERVE - SMF

void CG_DrawMiscGamemodels( void ) {
	int i, j;
	refEntity_t ent;
	int drawn = 0;

	memset( &ent, 0, sizeof( ent ) );

	ent.reType = RT_MODEL;
	ent.nonNormalizedAxes =	qtrue;
	
	// ydnar: static gamemodels don't project shadows
	ent.renderfx = RF_NOSHADOW;
	
	for( i = 0; i < cg.numMiscGameModels; i++ ) {
		if( cgs.miscGameModels[i].radius ) {
			if( CG_CullPointAndRadius( cgs.miscGameModels[i].org, cgs.miscGameModels[i].radius ) ) {
 				continue;
			}
		}

		if( !trap_R_inPVS( cg.refdef_current->vieworg, cgs.miscGameModels[i].org ) ) {
			continue;
		}

		VectorCopy( cgs.miscGameModels[i].org, ent.origin );
		VectorCopy( cgs.miscGameModels[i].org, ent.oldorigin );
		VectorCopy( cgs.miscGameModels[i].org, ent.lightingOrigin );

/*		{
			vec3_t v;
			vec3_t vu = { 0.f, 0.f, 1.f };
			vec3_t vl = { 0.f, 1.f, 0.f };
			vec3_t vf = { 1.f, 0.f, 0.f };

			VectorCopy( cgs.miscGameModels[i].org, v );
			VectorMA( v, cgs.miscGameModels[i].radius, vu, v );
			CG_RailTrail2( NULL, cgs.miscGameModels[i].org, v );

			VectorCopy( cgs.miscGameModels[i].org, v );
			VectorMA( v, cgs.miscGameModels[i].radius, vf, v );
			CG_RailTrail2( NULL, cgs.miscGameModels[i].org, v );

			VectorCopy( cgs.miscGameModels[i].org, v );
			VectorMA( v, cgs.miscGameModels[i].radius, vl, v );
			CG_RailTrail2( NULL, cgs.miscGameModels[i].org, v );

			VectorCopy( cgs.miscGameModels[i].org, v );
			VectorMA( v, -cgs.miscGameModels[i].radius, vu, v );
			CG_RailTrail2( NULL, cgs.miscGameModels[i].org, v );

			VectorCopy( cgs.miscGameModels[i].org, v );
			VectorMA( v, -cgs.miscGameModels[i].radius, vf, v );
			CG_RailTrail2( NULL, cgs.miscGameModels[i].org, v );

			VectorCopy( cgs.miscGameModels[i].org, v );
			VectorMA( v, -cgs.miscGameModels[i].radius, vl, v );
			CG_RailTrail2( NULL, cgs.miscGameModels[i].org, v );
		}*/

		for( j = 0; j < 3; j++ ) {
			VectorCopy( cgs.miscGameModels[i].axes[j], ent.axis[j] );
		}
		ent.hModel = cgs.miscGameModels[i].model;
		
		trap_R_AddRefEntityToScene( &ent );

		drawn++;
	}
}

/*
=====================
CG_DrawMissileCamera

Draws a picture-in-picture view from a missile's perspective.
Controlled by server cvar g_missileCams and client cvar cg_drawCam.
=====================
*/
static void CG_RenderSnapshotInset( refdef_t *refdef, centity_t *supportTarget = nullptr );
static void CG_ReplaySupportScene(int clientNum);

static constexpr float combatInsetTop = 200.0f;

static float CG_ConfigureCombatInset( refdef_t &refdef ) {
	const float x = Ccg_WideX(SCREEN_WIDTH) - 176.0f;
	float ax = x, ay = combatInsetTop, aw = 160.0f, ah = 120.0f;
	CG_AdjustFrom640( &ax, &ay, &aw, &ah );
	refdef.x = static_cast<int>(ax);
	refdef.y = static_cast<int>(ay);
	refdef.width = static_cast<int>(aw);
	refdef.height = static_cast<int>(ah);
	refdef.fov_x = 82.0f;
	refdef.fov_y = RAD2DEG(2.0f * atan2(ah * tan(DEG2RAD(refdef.fov_x / 2.0f)), aw));
	refdef.time = cg.time;
	memcpy( refdef.areamask, cg.snap->areamask, sizeof(refdef.areamask) );
	return x;
}

static bool CG_CombatInsetAllowed() {
    return cg.snap && cg_draw2D.integer && !cg.hyperspace &&
        !cg.demoPlayback && !cg.showGameView && !cg.cameraMode &&
        !cg.showScores && !cg.scoreBoardShowing && !cg.intermissionStarted &&
        !cg.mvTotalClients && cg.refdef_current &&
        cg.snap->ps.clientNum == cg.clientNum &&
        !(cg.snap->ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) &&
        !cg.snap->ps.powerups[PW_BLACKOUT] &&
        (cg.snap->ps.persistant[PERS_TEAM] == TEAM_AXIS ||
         cg.snap->ps.persistant[PERS_TEAM] == TEAM_ALLIES);
}

bool CG_DrawArtilleryCamera() {
	if (!CG_CombatInsetAllowed() || !cg_drawCam.integer || cg.time < cg.artilleryCameraStart || cg.time >= cg.artilleryCameraEnd ||
	    cg.artilleryCameraTeam != cg.snap->ps.persistant[PERS_TEAM] ||
	    !(cgs.sv_missileCams & cg_parazitMissileCamTypes.integer & CG_MissileCameraBitForWeapon(WP_ARTY))) {
		return false;
	}

	vec3_t target, eye;
	VectorCopy(cg.artilleryCameraTarget, target);
	target[2] += 4.0f;
	VectorCopy(target, eye);
	eye[2] += PARAZIT_ArtilleryCameraHeight(cg.time - cg.artilleryCameraStart,
	                                       cg.artilleryCameraEnd - cg.artilleryCameraStart);
	trace_t trace;
	CG_Trace(&trace, target, nullptr, nullptr, eye, cg.clientNum, MASK_SOLID);
	if (trace.startsolid || trace.endpos[2] - target[2] < 16.0f) return false;

	refdef_t refdef{};
	const float x = CG_ConfigureCombatInset(refdef);
	const vec3_t angles = {90.0f, cg.artilleryCameraYaw, 0.0f};
	AnglesToAxis(angles, refdef.viewaxis);
	VectorCopy(trace.endpos, refdef.vieworg);
	CG_RenderSnapshotInset(&refdef);
	CG_DrawSmallStringColor(static_cast<int>(x) + 32, static_cast<int>(combatInsetTop) - 15,
	                        "ARTILLERY CAM", colorWhite);
	return true;
}

bool CG_DrawMissileCamera( void ) {
	static PARAZIT_CombatCameraHeading heading;
	if (!CG_CombatInsetAllowed() || !cg_drawCam.integer) {
		heading.reset();
		return false;
	}
	if (!cg.latestMissile || !cg.latestMissile->currentValid ||
	    cg.latestMissile->currentState.eType != ET_MISSILE) {
		heading.reset();
		return false;
	}
	const entityState_t *missileState = &cg.latestMissile->currentState;
	const int cameraBit = CG_MissileCameraBitForWeapon((weapon_t)missileState->weapon);
	if ( !cameraBit || !(cgs.sv_missileCams & cg_parazitMissileCamTypes.integer & cameraBit) ||
		 missileState->clientNum != cg.clientNum ) {
		heading.reset();
		return false;
	}

	centity_t *cent = cg.latestMissile;
	const entityState_t *s1 = &cent->currentState;
	refdef_t refdef{};
	const float x = CG_ConfigureCombatInset(refdef);
	const float y = combatInsetTop;

	vec3_t velocity, angles, position;
	BG_EvaluateTrajectoryDelta( &s1->pos, cg.time, velocity, qfalse, s1->effect2Time );
	vectoangles( velocity, angles );
	angles[YAW] = heading.update(s1->number, s1->weapon, velocity[0], velocity[1],
	                             s1->pos.trDelta[0], s1->pos.trDelta[1], cg.refdefViewAngles[YAW]);
	angles[PITCH] = PARAZIT_CombatCameraGroundPitch( AngleNormalize180(angles[PITCH]) );
	angles[ROLL] = 0;
	AnglesToAxis( angles, refdef.viewaxis );

	// Stay near the projectile and keep the eye outside of terrain.
	VectorCopy( cent->lerpOrigin, position );
	position[2] += 12.0f;
	trace_t eyeTrace;
	CG_Trace( &eyeTrace, cent->lerpOrigin, nullptr, nullptr, position, s1->number, MASK_SOLID );
	if (eyeTrace.startsolid || eyeTrace.allsolid) return false;
	VectorCopy( eyeTrace.endpos, refdef.vieworg );
	CG_RenderSnapshotInset( &refdef );

	const float chSize = 24.0f;
	trap_R_SetColor( colorWhite );
	CG_DrawPic( x + 80.0f - chSize / 2, y + 60.0f - chSize / 2, chSize, chSize, cgs.media.crosshairShader[0] );
	trap_R_SetColor( nullptr );

	// Draw label text
	const char *label;
	if ( s1->weapon == WP_PANZERFAUST ) {
		label = "PANZER CAM";
	} else if ( s1->weapon == WP_GPG40 || s1->weapon == WP_M7 ) {
		label = "RIFLENADE CAM";
	} else if ( s1->weapon == WP_GRENADE_LAUNCHER || s1->weapon == WP_GRENADE_PINEAPPLE ) {
		label = "GRENADE CAM";
	} else {
		label = "MORTAR CAM";
	}

	vec4_t colorShade = { 0, 0, 0, 0.8f };
	vec4_t color = { 1, 1, 1, 0.8f };
	CG_DrawSmallStringColor( (int)x + 32, (int)y - 14, label, colorShade );
	CG_DrawSmallStringColor( (int)x + 33, (int)y - 15, label, color );
	return true;
}

/*
=====================
CG_DrawActive

Perform all drawing needed to completely fill the screen
=====================
*/
static void CG_RenderSnapshotInset( refdef_t *refdef, centity_t *supportTarget ) {
	refdef_t *savedRefdef = cg.refdef_current;
	centity_t *savedMissile = cg.latestMissile;
	centity_t *savedSatchel = cg.satchelCharge;
	trap_R_SaveViewParms();
	cg.refdef_current = refdef;
	trap_R_ClearScene();
	CG_SetupFrustum();
	if ( supportTarget ) {
		// The main view already processed the snapshot this frame. Add the
		// requested player explicitly instead of reusing the packet filter.
		CG_ReplaySupportScene(supportTarget->currentState.clientNum);
	} else if ( !cg.hyperspace ) {
        // Reuse only models submitted from this frame's authorized snapshot.
        // Reprocessing packet entities hits the processedFrame guard and can
        // advance effects/audio twice. -2 means no player is excluded.
        CG_ReplayMultiViewScene(-2);
	}
	trap_R_RenderScene( refdef );
	cg.refdef_current = savedRefdef;
	cg.latestMissile = savedMissile;
	cg.satchelCharge = savedSatchel;
	trap_R_RestoreViewParms();
	CG_SetupFrustum();
}

// PARAZIT-Mod 4.2.0 helpers for Kill Cam 3.0 and Play of the Game.
static const char* CG_ParazitModName(int mod) {
    switch (mod) {
        case MOD_LUGER: case MOD_SILENCER: return "Luger";
        case MOD_COLT: case MOD_SILENCED_COLT: return "Colt";
        case MOD_AKIMBO_LUGER: case MOD_AKIMBO_SILENCEDLUGER: return "Akimbo Luger";
        case MOD_AKIMBO_COLT: case MOD_AKIMBO_SILENCEDCOLT: return "Akimbo Colt";
        case MOD_MP40: return "MP40";
        case MOD_THOMPSON: return "Thompson";
        case MOD_STEN: return "Sten";
        case MOD_KAR98: return "Kar98";
        case MOD_CARBINE: return "Carbine";
        case MOD_K43: case MOD_K43_SCOPE: return "K43";
        case MOD_GARAND: case MOD_GARAND_SCOPE: return "Garand";
        case MOD_FG42: case MOD_FG42SCOPE: return "FG42";
        case MOD_MOBILE_MG42: return "MG42";
        case MOD_PANZERFAUST: return "Panzerfaust";
        case MOD_GRENADE: case MOD_GRENADE_LAUNCHER: case MOD_GRENADE_PINEAPPLE: return "Grenade";
        case MOD_DYNAMITE: return "Dynamite";
        case MOD_MORTAR: return "Mortar";
        case MOD_ARTY: return "Artillery";
        case MOD_KNIFE: case MOD_THROWING_KNIFE: return "Knife";
        default: return "Battlefield";
    }
}
static const char* CG_ParazitClassName(int cls) {
    switch ((std::clamp)(cls, 0, 4)) {
        case 1: return "Medic";
        case 2: return "Engineer";
        case 3: return "Field Ops";
        case 4: return "Covert Ops";
        default: return "Soldier";
    }
}
static void CG_ParazitLookAngles(const vec3_t from, const vec3_t to, vec3_t outAngles) {
    vec3_t delta;
    VectorSubtract(to, from, delta);
    vectoangles(delta, outAngles);
    outAngles[ROLL] = 0.f;
}
void CG_ParazitSkipPotg() {
    cg.potg.active = false;
    trap_Cvar_Set("cg_parazitPotgSkip", "0");
}
void CG_ParazitSkipKillCam() {
    cg.killCam = {};
    trap_Cvar_Set("cg_parazitKillCamSkip", "0");
}
bool CG_ParazitPotgActive() {
    return cg.potg.active;
}
bool CG_DrawParazitPotg(void) {
    if (!cg.potg.active) return false;
    if (cg_parazitPotgSkip.integer) { CG_ParazitSkipPotg(); return false; }
    if (!cg.snap || !cg_parazitPotgCinematic.integer || cg.demoPlayback || cg.mvTotalClients > 0 ||
        (trap_Key_GetCatcher() & KEYCATCH_UI)) {
        cg.potg.active = false;
        return false;
    }
    const int elapsed = cg.time - cg.potg.start;
    if (elapsed < 0 || elapsed >= cg.potg.duration || cg.potg.duration < 8000) {
        cg.potg.active = false;
        return false;
    }
    const float p = (std::clamp)(static_cast<float>(elapsed) / static_cast<float>(cg.potg.duration), 0.f, 1.f);
    // Smooth cinematic camera: orbit the engagement midpoint, then blend to an
    // over-the-shoulder attacker view aimed at the victim location.
    vec3_t midpoint, target, orbitEye, shoulderEye, cam, angles;
    VectorAdd(cg.potg.attackerOrigin, cg.potg.victimOrigin, midpoint);
    VectorScale(midpoint, 0.5f, midpoint);
    VectorCopy(cg.potg.victimOrigin, target);
    target[2] += 24.f;
    vec3_t delta;
    VectorSubtract(cg.potg.victimOrigin, cg.potg.attackerOrigin, delta);
    const float dist = VectorLength(delta);
    const float radius = (std::clamp)(dist * 0.65f, 110.f, 360.f);
    const float orbitAngle = DEG2RAD(cg.potg.yaw + 180.f + (p * 1.35f - 0.675f) * 130.f);
    orbitEye[0] = midpoint[0] + cos(orbitAngle) * radius;
    orbitEye[1] = midpoint[1] + sin(orbitAngle) * radius;
    orbitEye[2] = midpoint[2] + 72.f + sin(p * 3.14159265f) * 30.f;
    VectorCopy(cg.potg.attackerOrigin, shoulderEye);
    shoulderEye[2] += 58.f;
    const float yawRad = DEG2RAD(cg.potg.yaw);
    shoulderEye[0] -= cos(yawRad) * 36.f;
    shoulderEye[1] -= sin(yawRad) * 36.f;
    const float blend = p < 0.62f ? 0.f : (p - 0.62f) / 0.38f;
    const float smooth = blend * blend * (3.f - 2.f * blend);
    for (int i = 0; i < 3; ++i) cam[i] = orbitEye[i] + (shoulderEye[i] - orbitEye[i]) * smooth;
    // Keep the camera out of solid world geometry using the local snapshot's trace.
    trace_t trace;
    CG_Trace(&trace, midpoint, nullptr, nullptr, cam, cg.clientNum, MASK_SOLID);
    if (!trace.startsolid && !trace.allsolid && trace.fraction < 1.f) {
        VectorCopy(trace.endpos, cam);
        VectorMA(cam, -14.f, trace.plane.normal, cam);
    } else if (trace.startsolid || trace.allsolid) {
        VectorCopy(midpoint, cam);
        cam[2] += 150.f;
    }
    CG_ParazitLookAngles(cam, target, angles);
    refdef_t refdef{};
    refdef.x = 0; refdef.y = 0;
    refdef.width = cgs.glconfig.vidWidth;
    refdef.height = cgs.glconfig.vidHeight;
    refdef.fov_x = 76.f - 10.f * sin(p * 3.14159265f);
    refdef.fov_y = RAD2DEG(2.f * atan2(refdef.height * tan(DEG2RAD(refdef.fov_x / 2.f)), refdef.width));
    refdef.time = cg.time;
    VectorCopy(cam, refdef.vieworg);
    AnglesToAxis(angles, refdef.viewaxis);
    if (cg.snap) memcpy(refdef.areamask, cg.snap->areamask, sizeof(refdef.areamask));
    CG_RenderSnapshotInset(&refdef);
    // Letterbox and cinematic overlays.
    vec4_t bar = {0.f, 0.f, 0.f, 0.92f};
    const float barH = 34.f;
    CG_FillRect(0.f, 0.f, SCREEN_WIDTH, barH, bar);
    CG_FillRect(0.f, SCREEN_HEIGHT - barH, SCREEN_WIDTH, barH, bar);
    vec4_t gold = {0.95f, 0.74f, 0.22f, 0.96f};
    vec4_t white = {1.f, 1.f, 1.f, 0.96f};
    vec4_t soft = {0.82f, 0.87f, 0.93f, 0.9f};
    CG_FillRect(0.f, 0.f, SCREEN_WIDTH, 2.f, gold);
    CG_DrawStringExt(14, 9, "PLAY OF THE GAME  //  CINEMATIC REPLAY", white, qfalse, qtrue, 9, 14, 48);
    char sub[160];
    const char* playerName = (cg.potg.slot >= 0 && cg.potg.slot < MAX_CLIENTS &&
        cgs.clientinfo[cg.potg.slot].infoValid) ? cgs.clientinfo[cg.potg.slot].name : "Player";
    const char* weapon = cg.potg.weapon[0] ? cg.potg.weapon : CG_ParazitModName(cg.potg.mod);
    Com_sprintf(sub, sizeof(sub), "%s  ^7/  %s  /  %s", playerName, CG_ParazitClassName(cg.potg.classId), weapon);
    CG_DrawStringExt(14, 32, sub, gold, qfalse, qtrue, 8, 13, 64);
    const char* reason = cg.potg.reason[0] ? cg.potg.reason : "Key combat contribution";
    CG_DrawStringExt(14, SCREEN_HEIGHT - 29, reason, white, qfalse, qtrue, 8, 13, 72);
    char stats[192];
    Com_sprintf(stats, sizeof(stats), "K %d  HS %d  OBJ %d  DIST %dm  %d PTS  -  PRESS ESC / parazit_potg_skip",
        cg.potg.kills, cg.potg.headshots, cg.potg.objectives, cg.potg.distanceM, cg.potg.points);
    CG_DrawStringExt(14, SCREEN_HEIGHT - 15, stats, soft, qfalse, qtrue, 6, 10, 78);
    // Replay progress bar + position.
    const float barW = 220.f * p;
    CG_FillRect(SCREEN_WIDTH - 236.f, SCREEN_HEIGHT - 24.f, 220.f, 4.f, bar);
    CG_FillRect(SCREEN_WIDTH - 236.f, SCREEN_HEIGHT - 24.f, barW, 4.f, gold);
    char timeBuf[32];
    Com_sprintf(timeBuf, sizeof(timeBuf), "REPLAY %d/%ds", elapsed / 1000, cg.potg.duration / 1000);
    CG_DrawStringExt(SCREEN_WIDTH - 236, SCREEN_HEIGHT - 42, timeBuf, soft, qfalse, qtrue, 6, 10, 40);
    return true;
}

void CG_DrawSupportCamera( void ) {
	if ( !CG_CombatInsetAllowed() || !cg_parazitSupportCam.integer ||
		cg.supportRequest.previewEnds <= cg.time ) {
		return;
	}

	vec3_t position;
	if ( !CG_SupportPosition(position) ) {
		return;
	}

	centity_t &teammate = cg_entities[cg.supportRequest.sender];
	vec2_t projected;
	if ( !teammate.currentValid || teammate.currentState.eType != ET_PLAYER ||
		!WorldToScreen(position, projected) ||
		projected[0] < cg.refdef.width * 0.30f || projected[0] > cg.refdef.width * 0.70f ||
		projected[1] < cg.refdef.height * 0.30f || projected[1] > cg.refdef.height * 0.70f ) {
		return;
	}

	trace_t trace;
	CG_Trace( &trace, cg.refdef.vieworg, nullptr, nullptr, position, cg.clientNum, MASK_SOLID );
	if ( trace.fraction < 1.0f ) {
		return;
	}

	// Aim an inset from the recipient's existing viewpoint. Never move the
	// eye position to the teammate or request a different server snapshot.
	const float x = Ccg_WideX(SCREEN_WIDTH) - 184.0f;
	const float y = 158.0f;
	float ax = x, ay = y, aw = 160.0f, ah = 96.0f;
	CG_AdjustFrom640( &ax, &ay, &aw, &ah );
	refdef_t refdef = cg.refdef;
	refdef.x = static_cast<int>(ax);
	refdef.y = static_cast<int>(ay);
	refdef.width = static_cast<int>(aw);
	refdef.height = static_cast<int>(ah);
	refdef.fov_x *= 0.40f;
	refdef.fov_y *= 0.40f;
	vec3_t direction, angles;
	VectorSubtract( position, refdef.vieworg, direction );
	vectoangles( direction, angles );
	AnglesToAxis( angles, refdef.viewaxis );
	CG_RenderSnapshotInset( &refdef, &teammate );

	vec4_t color = { 0.42f, 0.90f, 1.0f, 1.0f };
	CG_DrawSmallStringColor( static_cast<int>(x), static_cast<int>(y) - 16,
		CG_TranslateString("Support request"), color );
}

// Capture the model submissions of the ordinary packet scene once. Replaying
// them avoids the processedFrame filter and repeated animation/audio/effects
// updates when four independent cameras render in the same client frame.
namespace {
struct MultiViewSceneModel { refEntity_t entity; int owner; };
std::vector<MultiViewSceneModel> mvScene;
bool mvCapturing = false;
int mvCaptureOwner = -1;
int mvCaptureFrame = -1;
constexpr size_t mvModelLimit = 1024;
}

void CG_BeginMultiViewSceneCapture() {
    mvScene.clear();
    mvCaptureOwner = -1;
    mvCaptureFrame = cg.clientFrame;
    bool projectileCapture = false;
    const bool combatAllowed = CG_CombatInsetAllowed();
    const int mask = cgs.sv_missileCams & cg_parazitMissileCamTypes.integer;
    if (combatAllowed && cg_drawCam.integer && mask) {
        projectileCapture = cg.time >= cg.artilleryCameraStart && cg.time < cg.artilleryCameraEnd &&
            (mask & CG_MissileCameraBitForWeapon(WP_ARTY));
        for (int i = 0; !projectileCapture && i < cg.snap->numEntities; ++i) {
            const auto& ent = cg.snap->entities[i];
            projectileCapture = ent.eType == ET_MISSILE && ent.clientNum == cg.clientNum &&
                (mask & CG_MissileCameraBitForWeapon(static_cast<weapon_t>(ent.weapon)));
        }
    }
    const bool combatCapture = combatAllowed &&
        (projectileCapture || (cg.killCam.active && cg_parazitKillCam.integer) ||
         (cg_parazitSupportCam.integer && cg.supportRequest.previewEnds > cg.time));
    const bool spectatorCapture = cgs.sv_multiView && cg.snap && cg_draw2D.integer &&
        !cg.showScores && !cg.scoreBoardShowing && !cg.demoPlayback &&
        !cg.showGameView && !cg.cameraMode && !cg.intermissionStarted &&
        !(cg.snap->ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) &&
        !cg.snap->ps.powerups[PW_BLACKOUT] &&
        cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR &&
        cg.snap->ps.powerups[PW_MVCLIENTLIST] != 0;
    mvCapturing = combatCapture || spectatorCapture;
}
void CG_EndMultiViewSceneCapture() { mvCapturing = false; }
int CG_SetMultiViewCaptureOwner(int clientNum) {
    const int previous = mvCaptureOwner;
    mvCaptureOwner = clientNum;
    return previous;
}
void CG_RecordMultiViewRefEntity(const refEntity_t* entity) {
    if (mvCapturing && entity && entity->reType == RT_MODEL && entity->hModel &&
        !(entity->renderfx & RF_FIRST_PERSON) && mvScene.size() < mvModelLimit)
        mvScene.push_back({*entity, mvCaptureOwner});
}
void CG_ReplayMultiViewScene(int excludedClient) {
    if (mvCaptureFrame != cg.clientFrame) return;
    for (const auto& model : mvScene) {
        if (model.owner != excludedClient)
            trap_R_AddRefEntityToScene(&model.entity);
    }
}

static void CG_ReplaySupportScene(int clientNum) {
    if (mvCaptureFrame != cg.clientFrame) return;
    for (const auto& model : mvScene) if (model.owner == clientNum)
        trap_R_AddRefEntityToScene(&model.entity);
}

static void CG_RenderMultiViewInset(refdef_t& view, const centity_t& target) {
    refdef_t* saved = cg.refdef_current;
    trap_R_SaveViewParms();
    cg.refdef_current = &view;
    trap_R_ClearScene();
    CG_SetupFrustum();
    CG_ReplayMultiViewScene(target.currentState.clientNum);
    CG_AddSpectatorViewWeapon(target, view);
    trap_R_RenderScene(&view);
    cg.refdef_current = saved;
    trap_R_RestoreViewParms();
    CG_SetupFrustum();
}

// Render only the authorized spectator's existing portal-merged snapshot.
// Do not modify the main-view playerstate, aim, input, audio or spectator state.
bool CG_DrawSpectatorMultiView( void ) {
    if (!cgs.sv_multiView || !cg.snap || !cg_draw2D.integer || cg.demoPlayback ||
        cg.cameraMode || cg.showGameView || cg.showScores || cg.scoreBoardShowing ||
        cg.intermissionStarted || !cg.refdef_current) return false;
    const auto &ps = cg.snap->ps;
    // Require both server-issued own-client team info (used by the
    // scoreboard) and the spectator snapshot before displaying feeds.
    if (cg.clientNum < 0 || cg.clientNum >= MAX_CLIENTS ||
        !cgs.clientinfo[cg.clientNum].infoValid ||
        cgs.clientinfo[cg.clientNum].team != TEAM_SPECTATOR ||
        ps.clientNum != cg.clientNum || ps.persistant[PERS_TEAM] != TEAM_SPECTATOR ||
        ps.pm_type != PM_SPECTATOR || (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
        ps.powerups[PW_BLACKOUT]) return false;
    const unsigned int mask = static_cast<unsigned int>(ps.powerups[PW_MVCLIENTLIST]);
    if (!mask) return false;
    int count = 0;
    int slots[parazit::MultiViewWindowLimit], n = 0;
    for (const int team : {TEAM_AXIS, TEAM_ALLIES}) {
    for (int id = 0; id < MAX_MVCLIENTS && n < parazit::MultiViewWindowLimit; ++id) {
        if (!(mask & parazit::MultiViewBit(id)) || id == cg.clientNum) continue;
        const auto &ci = cgs.clientinfo[id];
        auto &cent = cg_entities[id];
        if (!ci.infoValid || !cent.currentValid || cent.currentState.eType != ET_PLAYER ||
            ci.team != team || cent.currentState.clientNum != id ||
            (cent.currentState.eFlags & EF_NODRAW)) continue;

        slots[n++] = id;
    }
    }
    if (!n) return false;
    parazit::MultiViewOrder(cg.mvPrevious, slots, n, cg.mvRotate);
    cg.mvRotate = false;
    for (int index = 0; index < n; ++index) {
        const int id = cg.mvPrevious[index] - 1;
        const auto &ci = cgs.clientinfo[id];
        auto &cent = cg_entities[id];
        constexpr float width = 144.f, height = 100.f;
        // Right-align a lone feed, including the last row of a three-feed grid.
        const int column = (count % 2 || count == n - 1) ? 1 : 0;
        const float x = Ccg_WideX(SCREEN_WIDTH) - (2 - column) * (width + 8.f);
        const float y = 208.f + (count / 2) * (height + 20.f);
        float ax = x, ay = y, aw = width, ah = height;
        CG_AdjustFrom640(&ax, &ay, &aw, &ah);
        refdef_t refdef{};
        refdef.x = static_cast<int>(ax);
        refdef.y = static_cast<int>(ay);
        refdef.width = static_cast<int>(aw);
        refdef.height = static_cast<int>(ah);
        if (refdef.width <= 0 || refdef.height <= 0) continue;
        refdef.fov_x = 82.f;
        refdef.fov_y = RAD2DEG(2.f * atan2(ah * tan(DEG2RAD(refdef.fov_x / 2.f)), aw));
        refdef.time = cg.time;
        memcpy(refdef.areamask, cg.snap->areamask, sizeof(refdef.areamask));
        VectorCopy(cent.lerpOrigin, refdef.vieworg);
        refdef.vieworg[2] += cent.currentState.eFlags & EF_PRONE ? PRONE_VIEWHEIGHT :
            cent.currentState.eFlags & EF_CROUCHING ? CROUCH_VIEWHEIGHT : DEFAULT_VIEWHEIGHT;
        AnglesToAxis(cent.lerpAngles, refdef.viewaxis);
        CG_RenderMultiViewInset(refdef, cent);
        vec4_t background = {0.f, 0.f, 0.f, .85f};
        vec4_t foreground = {1.f, 1.f, 1.f, 1.f};
        vec4_t teamTint = {ci.team == TEAM_AXIS ? .85f : .22f, .32f,
                           ci.team == TEAM_AXIS ? .22f : .85f, 1.f};
        CG_FillRect(x, y - 16.f, width, 16.f, background);
        CG_FillRect(x, y - 16.f, 2.f, 16.f, teamTint);
        CG_DrawPic(x + 4.f, y - 14.f, 14.f, 12.f,
            ci.team == TEAM_AXIS ? cgs.media.axisFlag : cgs.media.alliedFlag);
        if (ci.cls >= PC_SOLDIER && ci.cls < NUM_PLAYER_CLASSES)
            CG_DrawPic(x + 20.f, y - 14.f, 12.f, 12.f, cgs.media.limboClassButtons[ci.cls]);
        // Keep the original ET color codes; clip by measured visible glyphs.
        constexpr float scale = .19f;
        // A visible slot ID matches the Add, Remove and Follow controls.
        CG_DrawStringExt(x + width - 18.f, y - 12.f, va("%02d", id), colorWhite,
                         qtrue, qtrue, 7, 9, 2);
        // Measure once per name change rather than scanning every prefix per frame.
        struct Label { char name[MAX_NAME_LENGTH]; int limit; };
        static Label labels[MAX_MVCLIENTS] = {};
        auto &label = labels[id];
        if (!label.limit || strncmp(label.name, ci.name, sizeof(label.name))) {
            Q_strncpyz(label.name, ci.name, sizeof(label.name));
            int low = 1, high = MAX_NAME_LENGTH;
            while (low < high) {
                const int mid = (low + high + 1) / 2;
                if (CG_Text_Width_Ext(ci.name, scale, mid, &cgs.media.limboFont1) <= width - 56.f)
                    low = mid;
                else high = mid - 1;
            }
            label.limit = low;
        }
        CG_Text_Paint_Ext(x + 35.f, y - 4.f, scale, scale, foreground,
            ci.name, 0, label.limit, ITEM_TEXTSTYLE_SHADOWED, &cgs.media.limboFont1);
        ++count;
    }
    return count > 0;
}

bool CG_DrawKillCam( void ) {
    if (!cg.killCam.active) return false;
    if (cg_parazitKillCamSkip.integer) {
        CG_ParazitSkipKillCam();
        return false;
    }
    if (!cg.snap || !cg_parazitKillCam.integer ||
        !PARAZIT_DeathCameraLive(cg.time, cg.killCam.start) ||
        cg.killCam.clientNum < 0 || cg.killCam.clientNum >= MAX_CLIENTS ||
        cg.demoPlayback || cg.mvTotalClients || cg.intermissionStarted) {
        cg.killCam = {};
        return false;
    }
    const auto &ps = cg.snap->ps;
    if (ps.clientNum != cg.clientNum || ps.pm_type != PM_DEAD ||
        ps.stats[STAT_HEALTH] > 0 || (ps.pm_flags & (PMF_FOLLOW | PMF_LIMBO)) ||
        ps.persistant[PERS_TEAM] != cg.killCam.team ||
        ps.persistant[PERS_SPAWN_COUNT] != cg.killCam.spawn) {
        cg.killCam = {};
        return false;
    }
    if (!CG_CombatInsetAllowed()) return false;

    const int killerNum = cg.killCam.clientNum;
    centity_t *cent = &cg_entities[killerNum];
    const int killerTeam = cgs.clientinfo[killerNum].team;
    if (!cgs.clientinfo[killerNum].infoValid || !cent->currentValid ||
        cent->currentState.eType != ET_PLAYER || cent->currentState.clientNum != killerNum ||
        (cent->currentState.eFlags & (EF_DEAD | EF_NODRAW)) ||
        killerNum == cg.clientNum ||
        (killerTeam != TEAM_AXIS && killerTeam != TEAM_ALLIES) || killerTeam == cg.killCam.team) {
        cg.killCam = {};
        return false;
    }

    const int mode = (std::clamp)(cg.killCam.mode <= 0 ? 1 : cg.killCam.mode, 1, 3);
    const bool victimView = cg_parazitKillCamPerspective.integer == 1;
    vec3_t eye;
    VectorCopy(cent->lerpOrigin, eye);
    eye[2] += 40.f;
    vec3_t viewOrigin, angles;
    if (victimView) {
        // Victim perspective: camera behind the victim's body looking back at
        // the attacker's currently authorized snapshot. Never reveals anyone
        // outside the local player's own death context.
        const auto& vps = cg.snap->ps;
        VectorCopy(vps.origin, viewOrigin);
        viewOrigin[2] += 34.f;
        vec3_t away;
        VectorSubtract(vps.origin, cent->lerpOrigin, away);
        away[2] = 0.f;
        const float len = VectorNormalize(away);
        if (len > 1.f) VectorMA(viewOrigin, 28.f, away, viewOrigin);
        vec3_t target;
        VectorCopy(eye, target);
        CG_ParazitLookAngles(viewOrigin, target, angles);
        trace_t vtrace;
        CG_Trace(&vtrace, vps.origin, nullptr, nullptr, viewOrigin, cg.clientNum, MASK_SOLID);
        if (!vtrace.startsolid && !vtrace.allsolid && vtrace.fraction < 1.f)
            VectorCopy(vtrace.endpos, viewOrigin);
    } else {
        trace_t trace;
        CG_Trace(&trace, cent->lerpOrigin, nullptr, nullptr, eye, killerNum, MASK_SOLID);
        if (trace.startsolid || trace.allsolid) return false;
        VectorCopy(trace.endpos, viewOrigin);
        VectorCopy(cent->lerpAngles, angles);
        angles[PITCH] = PARAZIT_CombatCameraGroundPitch(AngleNormalize180(angles[PITCH]));
        angles[ROLL] = 0;
    }

    float progress = PARAZIT_DeathCameraProgress(cg.time, cg.killCam.start);
    if (cg_parazitKillCamSlowMo.integer) progress = (std::clamp)(progress * (mode >= 2 ? 0.55f : 0.65f), 0.f, 1.f);
    const bool cinematic = mode >= 3 && cg_parazitKillCamCinematic.integer;
    char meta[256];
    const char* weapon = CG_ParazitModName(cg.killCam.mod);
    Com_sprintf(meta, sizeof(meta), "%s  |  %s%s  |  %dm  |  HP %d  |  %s",
        weapon, cg.killCam.hitLocation == 1 ? "HEADSHOT" : "BODY", cg.killCam.headshot ? "" : "",
        (std::max)(0, cg.killCam.distanceM), (std::max)(0, cg.killCam.attackerHP),
        cg_parazitKillCamSlowMo.integer ? "SLOW-MO" : "REALTIME");

    if (cinematic) {
        refdef_t refdef{};
        refdef.x = 0; refdef.y = 0;
        refdef.width = cgs.glconfig.vidWidth;
        refdef.height = cgs.glconfig.vidHeight;
        const float fov = 78.f * (1.f - 0.16f * sin(progress * 3.14159265f));
        refdef.fov_x = fov;
        refdef.fov_y = RAD2DEG(2.f * atan2(refdef.height * tan(DEG2RAD(fov / 2.f)), refdef.width));
        refdef.time = cg.time;
        VectorCopy(viewOrigin, refdef.vieworg);
        AnglesToAxis(angles, refdef.viewaxis);
        memcpy(refdef.areamask, cg.snap->areamask, sizeof(refdef.areamask));
        CG_RenderSnapshotInset(&refdef);
        vec4_t bar = {0.f, 0.f, 0.f, 0.92f};
        CG_FillRect(0.f, 0.f, SCREEN_WIDTH, 38.f, bar);
        CG_FillRect(0.f, SCREEN_HEIGHT - 38.f, SCREEN_WIDTH, 38.f, bar);
        vec4_t gold = {0.95f, 0.74f, 0.22f, 0.96f};
        vec4_t white = {1.f, 1.f, 1.f, 0.96f};
        vec4_t soft = {0.82f, 0.87f, 0.93f, 0.9f};
        CG_DrawStringExt(14, 9, victimView ? "KILL CAM 3.0  //  CINEMATIC VICTIM VIEW" : "KILL CAM 3.0  //  CINEMATIC ATTACKER VIEW",
            white, qfalse, qtrue, 9, 14, 48);
        const char* killerName = cgs.clientinfo[killerNum].name;
        char line[256];
        Com_sprintf(line, sizeof(line), "KILLER: %s", killerName);
        CG_DrawStringExt(14, 28, line, gold, qfalse, qtrue, 7, 12, 56);
        CG_DrawStringExt(14, SCREEN_HEIGHT - 29, meta, white, qfalse, qtrue, 8, 13, 72);
        CG_DrawStringExt(14, SCREEN_HEIGHT - 14, "SKIP: parazit_killcam_skip  |  ESC opens menu", soft, qfalse, qtrue, 6, 10, 78);
        CG_FillRect(SCREEN_WIDTH - 236.f, SCREEN_HEIGHT - 23.f, 220.f, 4.f, bar);
        CG_FillRect(SCREEN_WIDTH - 236.f, SCREEN_HEIGHT - 23.f, 220.f * (1.f - progress), 4.f, gold);
        return true;
    }

    refdef_t refdef{};
    const float x = CG_ConfigureCombatInset(refdef);
    const float y = combatInsetTop;
    VectorCopy(viewOrigin, refdef.vieworg);
    AnglesToAxis(angles, refdef.viewaxis);
    if (cg_parazitCinematicDeathCam.integer || mode >= 2) {
        const float zoom = mode >= 2 ? (1.f - 0.15f * sin(progress * 3.14159265f)) : PARAZIT_DeathCameraFovScale(progress);
        refdef.fov_x *= zoom;
        refdef.fov_y = RAD2DEG(2.f * atan2(refdef.height * tan(DEG2RAD(refdef.fov_x / 2.f)), refdef.width));
    }
    CG_RenderSnapshotInset(&refdef);

    vec4_t shade = {0, 0, 0, .8f};
    vec4_t foreground = {1, 1, 1, .95f};
    vec4_t gold = {.95f, .74f, .22f, .95f};
    CG_DrawSmallStringColor(static_cast<int>(x) + 32, static_cast<int>(y) - 14, "KILL CAM", shade);
    CG_DrawSmallStringColor(static_cast<int>(x) + 33, static_cast<int>(y) - 15,
        victimView ? "KILL CAM 3.0 - VICTIM VIEW" : "KILL CAM 3.0 - ATTACKER VIEW", foreground);
    if (cg_parazitKillCamExtended.integer) {
        CG_DrawSmallStringColor(static_cast<int>(x) + 33, static_cast<int>(y) + 108, meta, foreground);
        CG_DrawSmallStringColor(static_cast<int>(x) + 33, static_cast<int>(y) + 121,
            "SKIP: parazit_killcam_skip", gold);
    }
    vec4_t accent = {.92f, .68f, .28f, .95f};
    CG_FillRect(x, y + 120.f, 160.f, 3.f, shade);
    CG_FillRect(x, y + 120.f, 160.f * (1.f - progress), 3.f, accent);
    return true;
}
void CG_DrawActive( stereoFrame_t stereoView ) {
	float		separation;
	vec3_t		baseOrg;

	// optionally draw the info screen instead
	if ( !cg.snap ) {
		cg.suppression = {};
		CG_DrawInformation( qfalse );
		return;
	}

	// optionally draw the tournement scoreboard instead
	/*if ( cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR &&
		( cg.snap->ps.pm_flags & PMF_SCOREBOARD ) ) {
		CG_DrawTourneyScoreboard();
		return;
	}*/

	switch ( stereoView ) {
	case STEREO_CENTER:
		separation = 0;
		break;
	case STEREO_LEFT:
		separation = -cg_stereoSeparation.value / 2;
		break;
	case STEREO_RIGHT:
		separation = cg_stereoSeparation.value / 2;
		break;
	default:
		separation = 0;
		CG_Error( "CG_DrawActive: Undefined stereoView" );
	}


	// clear around the rendered view if sized down
	CG_TileClear();

	// offset vieworg appropriately if we're doing stereo separation
	VectorCopy( cg.refdef_current->vieworg, baseOrg );
	if ( separation != 0 ) {
		VectorMA( cg.refdef_current->vieworg, -separation, cg.refdef_current->viewaxis[1], cg.refdef_current->vieworg );
	}

	cg.refdef_current->glfog.registered = qfalse;	// make sure it doesn't use fog from another scene

	CG_ActivateLimboMenu();

	// Clear suppression even on frames that skip CG_Draw2D (limbo/cameras).
	// Returning to first person must not resurrect a previous cue.
	if (!CG_LocalSuppressionEligible()) cg.suppression = {};

//	if( cgs.ccCurrentCamObjective == -1 ) {
//		if( cg.showGameView ) {
//			CG_FillRect( 0, 0, 640, 480, colorBlack );
//			CG_LimboPanel_Draw();
//			return;
//		}
//	}

	// Jaybird - just a note, this is the movie rendering part of the limbo panel.  It needs to be drawn on a 640x480 grid (at least for now)
	if ( cg.showGameView ) {
 		float x, y, w, h;
 		x = LIMBO_3D_X;
 		y = LIMBO_3D_Y;
 		w = LIMBO_3D_W;
 		h = LIMBO_3D_H;

		// the limbopanel is horizontally centered (ETLegacy widescreen)
		x += cgs.wideXoffset;

		CG_RestrictScreenWidth(true);	// no-op with fixed SCREEN_WIDTH, kept for clarity
 		CG_AdjustFrom640( &x, &y, &w, &h );
		CG_RestrictScreenWidth(false);	// no-op with fixed SCREEN_WIDTH, kept for clarity

 		cg.refdef_current->x = int(x);
 		cg.refdef_current->y = int(y);
 		cg.refdef_current->width = int(w);
 		cg.refdef_current->height = int(h);

 		CG_Letterbox( (LIMBO_3D_W/(float)640)*100, (LIMBO_3D_H/(float)480)*100, qfalse );

		// the limbopanel objective camera is always rendered at a 4:3 aspectratio (ETLegacy)
		if( !Ccg_Is43Screen() ) {
			cg.refdef_current->width = int( cg.refdef_current->width * cgs.r43da );
		}
	}

	CG_ShakeCamera();		// NERVE - SMF

    molotov::populatePolyBuffers();
	CG_PB_RenderPolyBuffers(); // Gordon

	// Gordon
	CG_DrawMiscGamemodels();

	if( !(cg.limboEndCinematicTime > cg.time && cg.showGameView) ) {
		trap_R_RenderScene( cg.refdef_current );
	}

	// restore original viewpoint if running stereo
	if ( separation != 0 ) {
		VectorCopy( baseOrg, cg.refdef_current->vieworg );
	}

	if( !cg.showGameView ) {
		// draw status bar and other floating elements
		CG_Draw2D();
        CG_DrawGameState();
        console.draw();
		
		// Shoutcaster Support
		if( cgs.clientinfo[ cg.snap->ps.clientNum ].team == TEAM_SPECTATOR && cgs.clientinfo[cg.snap->ps.clientNum].shoutcaster ) {
			CG_ShoutcasterItems();
		}
		// g_spectatorNames: Show player names for non-shoutcaster spectators too
		else if( cgs.clientinfo[ cg.snap->ps.clientNum ].team == TEAM_SPECTATOR && cgs.spectatorNames ) {
			CG_ShoutcasterItems();
		}


	} else {
		CG_LimboPanel_Draw();
	}
}

/*
=============================
CG_SCSortDistance
=============================
*/
int QDECL CG_SCSortDistance( const void *a, const void *b ) {
	scItem_t *A = (scItem_t *)a;
	scItem_t *B = (scItem_t *)b;

	if( A->dist < B->dist ) {
		return 1;
	}
	else {
		return -1;
	}
}

/*
=============================
CG_ShoutcasterItems
=============================
*/
void CG_ShoutcasterItems() {
	int			i;
	centity_t	*cent;

	// Jaybird - Shoutcaster Items
	memset( cg.scItems, 0, MAX_SCITEMS * sizeof( cg.scItems[0] ));
	cg.numSCItems = 0;

	for( i = 0; i < MAX_ENTITIES; i++ ) {
		cent = &cg_entities[i];

		if( !cent->currentValid )
			continue;

		switch( cent->currentState.eType ) {
			case ET_MISSILE:
				CG_ShoutcasterDynamite( i );
				break;
			case ET_PLAYER:
				CG_ShoutcasterPlayer( i );
				break;
			default:
				break;
		}
	}

	// Sort
	qsort( cg.scItems, cg.numSCItems, sizeof( cg.scItems[0] ), CG_SCSortDistance );

	// Draw
	for( i = 0; i < cg.numSCItems; i++ ) {
		CG_Text_Paint_Ext( cg.scItems[i].position[0], cg.scItems[i].position[1], cg.scItems[i].scale, cg.scItems[i].scale, cg.scItems[i].color, cg.scItems[i].text, 0, 0, ITEM_TEXTSTYLE_NORMAL, &cgs.media.limboFont1 );
	}
}
/*
=============================
CG_Shoutcaster_Dynamite
=============================
*/
void CG_ShoutcasterDynamite( int num ) {
	centity_t	*cent;
	vec3_t		origin;
	vec_t		position[2];

	cent = &cg_entities[num];
	if( cent->currentState.eType != ET_MISSILE || cent->currentState.weapon != WP_DYNAMITE || cent->currentState.teamNum >= 4)
		return;

	if( !cent->currentValid )
		return;

	// Ent visible?
	if (PointVisible(cent->lerpOrigin))
		cent->lastSeenTime = cg.time;

	// Break if no action
	if (!cent->lastSeenTime || cg.time - cent->lastSeenTime >= 1000)
		return;

	// Ent position
	VectorCopy(cent->lerpOrigin, origin);

	// Add height, plus a little
	origin[2] += 20;

	if ( !WorldToScreen(origin , position) ) {
		return;
	}

	cg.scItems[cg.numSCItems].position[0] = Ccg_Is43Screen() ? position[0] / cgs.screenXScale : position[0] / (cgs.screenXScale * cgs.r43da);
	cg.scItems[cg.numSCItems].position[1] = position[1] / cgs.screenYScale;

	// Distance to player
	cg.scItems[cg.numSCItems].dist = VectorDistance(cg.predictedPlayerState.origin, origin);
	cg.scItems[cg.numSCItems].scale = 600 / cg.scItems[cg.numSCItems].dist * 0.2f;

	// Figure out color
	const int fuseTime = CG_DynamiteFuseTime(cent->currentState);
	const int remaining = CG_DynamiteRemaining(cent->currentState, fuseTime);
	CG_ColorForPercent(static_cast<int>(100LL * remaining / fuseTime), cg.scItems[cg.numSCItems].color);
	cg.scItems[cg.numSCItems].color[3] = 1 - ((float)(cg.time - cent->lastSeenTime)/1000.f);

	// Center text
	cg.scItems[cg.numSCItems].text = va("%i", static_cast<int>((remaining + 999LL) / 1000));
	cg.scItems[cg.numSCItems].position[0] -= CG_Text_Width_Ext( cg.scItems[cg.numSCItems].text, cg.scItems[cg.numSCItems].scale, 0, &cgs.media.limboFont1 ) / 2;

	// Paint the text.
	//CG_Text_Paint_Ext( position[0], position[1], scale, scale, color, str, 0, 0, ITEM_TEXTSTYLE_NORMAL, &cgs.media.limboFont1 );

	// Increment number of items
	cg.numSCItems++;
}

/*
=============================
CG_ShoutcasterPlayer
=============================
*/
void CG_ShoutcasterPlayer( int num ) {
	vec3_t	origin;
	vec_t	position[2];
	centity_t	*cent;

	cent = &cg_entities[num];

	// Do nothing if not on a team
	if( cgs.clientinfo[num].team != TEAM_ALLIES && cgs.clientinfo[num].team != TEAM_AXIS )
		return;

	if( !cent->currentValid )
		return;;

	// Player position
	VectorCopy(cent->lerpOrigin, origin);

	// Player visible?
	origin[2] += 24;
	if (PointVisible(origin))
		cent->lastSeenTime = cg.time;

	// Break if no action
	if (!cent->lastSeenTime || cg.time - cent->lastSeenTime >= 1000)
		return;

	// Add player height, plus a little
	// Remainder from what was not added above
	origin[2] += 32;

	if ( !WorldToScreen(origin , position) ) {
		return;
	}

	// Set up the Shoutcaster item
	cg.scItems[cg.numSCItems].position[0] = Ccg_Is43Screen() ? position[0] / cgs.screenXScale : position[0] / (cgs.screenXScale * cgs.r43da);
	cg.scItems[cg.numSCItems].position[1] = position[1] / cgs.screenYScale;

	// Distance to player
	cg.scItems[cg.numSCItems].dist = VectorDistance(cg.predictedPlayerState.origin, origin);
	cg.scItems[cg.numSCItems].scale = 600 / cg.scItems[cg.numSCItems].dist * 0.2f;

	// Figure out color
	cg.scItems[cg.numSCItems].color[0] = cg.scItems[cg.numSCItems].color[1] = cg.scItems[cg.numSCItems].color[2] = 1.f;
	cg.scItems[cg.numSCItems].color[3] = 1 - ((float)(cg.time - cent->lastSeenTime)/1000.f);

	// Center text
	cg.scItems[cg.numSCItems].text = va( "%s", cgs.clientinfo[num].name );
	cg.scItems[cg.numSCItems].position[0] -= CG_Text_Width_Ext( cg.scItems[cg.numSCItems].text, cg.scItems[cg.numSCItems].scale, 0, &cgs.media.limboFont1 ) / 2;

	// Paint the text.
	//CG_Text_Paint_Ext( position[0], position[1], scale, scale, color, str, 0, 0, ITEM_TEXTSTYLE_NORMAL, &cgs.media.limboFont1 );

	// Increment number of items
	cg.numSCItems++;
}

//is point visible from camera viewpoint?
qboolean PointVisible( vec3_t point ) {
	trace_t trace;

	CG_Trace_World( &trace, cg.refdef_current->vieworg, NULL, NULL, point, 0, MASK_SOLID );

	if ( trace.fraction != 1.0 ) {
		return qfalse;
	}
	return qtrue;
}
