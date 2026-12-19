// PARAZIT-only sprite shaders (counterparts of the stock scripts/sprites.shader
// definitions that PARAZIT extends). The engine loads scripts/*.shader;
// definitions kept only in materials/ are ignored by ET/ET:Legacy renderers,
// which then fall back to implicit texture shaders (and miss
// sprites/medic_revive2 entirely, as its texture is medicrevive2.tga).

sprites/escort
{
	nocompress
	nopicmip
	{
		map sprites/escort.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/objective_blue
{
	nocompress
	nopicmip
	{
		map sprites/objective_blue.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/objective_red
{
	nocompress
	nopicmip
	{
		map sprites/objective_red.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/undercover
{
	nocompress
	nopicmip
	{
		map sprites/undercover.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/greentick
{
nocompress
nopicmip
{
clampmap sprites/greentick.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/redcross
{
nocompress
nopicmip
{
clampmap sprites/redcross.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/voicechat_orange
{
nocompress
nopicmip
{
clampmap sprites/voicechat_orange.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/medic_revive2
{
nocompress
nopicmip
{
clampmap sprites/medicrevive2.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/objective_team
{
nocompress
nopicmip
{
clampmap sprites/objective_team.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/objective_dropped
{
nocompress
nopicmip
{
clampmap sprites/objective_dropped.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/objective_enemy
{
nocompress
nopicmip
{
clampmap sprites/objective_enemy.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/objective_both_te
{
nocompress
nopicmip
{
clampmap sprites/objective_both_te.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/objective_both_td
{
nocompress
nopicmip
{
clampmap sprites/objective_both_td.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/objective_both_de
{
nocompress
nopicmip
{
clampmap sprites/objective_both_de.tga
blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
rgbGen vertex
}
}

sprites/cm_medic_icon
{
nopicmip
nocompress
nomipmaps
{
clampmap sprites/voicemedic.tga
depthFunc equal
blendfunc blend
rgbGen vertex
alphaGen vertex
}
}

sprites/cm_medic_revive
{
nopicmip
nocompress
nomipmaps
{
clampmap sprites/medicrevive2.tga
depthFunc equal
blendfunc blend
rgbGen vertex
alphaGen vertex
}
}

sprites/cm_voicechat_icon
{
nopicmip
nocompress
nomipmaps
{
clampmap sprites/voicechat.tga
depthFunc equal
blendfunc blend
rgbGen vertex
alphaGen vertex
}
}

sprites/cm_voicechat_orange_icon
{
nopicmip
nocompress
nomipmaps
{
clampmap sprites/voicechat_orange.tga
depthFunc equal
blendfunc blend
rgbGen vertex
alphaGen vertex
}
}

sprites/cm_friendlycross
{
nopicmip
nocompress
nomipmaps
{
clampmap gfx/2d/friendlycross.tga
depthFunc equal
blendfunc blend
rgbGen vertex
alphaGen vertex
}
}
