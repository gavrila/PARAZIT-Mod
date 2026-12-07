gfx/misc/poisonoverlay
{
	{
		map gfx/misc/poisonoverlay.tga
		blendFunc blend
		rgbGen vertex
		tcMod stretch sin 1.5 0.2 0 0.2
		tcMod rotate 50
		tcMod turb 1.5 0.15 2 0.7
		tcMod scroll 0.22 0.1
		alphaGen wave sin 0.5 0.2 0 1		
	}
	{
		map gfx/misc/poisonoverlay.tga
		blendFunc blend
		rgbGen vertex
		tcMod stretch sin 1.8 0.2 0.8 0.2
		tcMod rotate 10
		tcMod turb 1.2 0.2 0 0.5
		tcMod scroll -.56 0.4
		alphaGen wave sin 0.5 0.3 0.85 0.15
	}
}

models/multiplayer/syringe/plunger1
{
	{
		map textures/effects/envmap_slate.tga
		rgbGen lightingdiffuse
		tcGen environment
	}
	{
		map models/multiplayer/syringe/alpha_plunger1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map models/multiplayer/syringe/plunger1.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen lightingdiffuse
	}
}

models/multiplayer/syringe/plunger2
{
	{
		map textures/effects/envmap_slate.tga
		rgbGen lightingdiffuse
		tcGen environment
	}
	{
		map models/multiplayer/syringe/alpha_plunger2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map models/multiplayer/syringe/plunger2.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen lightingdiffuse
	}
}

models/multiplayer/pliers/pliers1
{
	{
		map textures/effects/envmap_radar.tga
		rgbGen lightingdiffuse
		tcGen environment
	}
	{
		map models/multiplayer/pliers/pliers1.tga
		blendFunc GL_ONE GL_ONE_MINUS_SRC_ALPHA
		rgbGen lightingdiffuse
	}
}











sprites/uc
{
	nocompress
	nopicmip
	{
		map sprites/uc.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/xs
{
	nocompress
	nopicmip
	{
		map sprites/xs.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/xm
{
	nocompress
	nopicmip
	{
		map sprites/xm.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/xf
{
	nocompress
	nopicmip
	{
		map sprites/xf.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/xe
{
	nocompress
	nopicmip
	{
		map sprites/xe.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/as
{
	nocompress
	nopicmip
	{
		map sprites/as.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/am
{
	nocompress
	nopicmip
	{
		map sprites/am.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/af
{
	nocompress
	nopicmip
	{
		map sprites/af.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/ae
{
	nocompress
	nopicmip
	{
		map sprites/ae.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/whereto
{
	nocompress
	nopicmip
	{
		map sprites/whereto.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

sprites/wheretox
{
	nocompress
	nopicmip
	{
		map sprites/wheretox.tga
		blendfunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbgen vertex
	}
}

models/multiplayer/pliers/zange
{
	{
		map textures/effects/envmap_radar.tga
		rgbGen lightingdiffuse
		tcGen environment
	}
	{
		map models/multiplayer/pliers/zange.tga
		blendFunc GL_ONE GL_ONE_MINUS_SRC_ALPHA
		rgbGen lightingdiffuse
	}
}

models/multiplayer/supplies/cartridge
{
	{
		map textures/effects/envmap_slate_90.tga
		rgbGen lightingdiffuse
		tcGen environment
	}
	{
		map models/multiplayer/supplies/cartridge.tga
		blendFunc GL_ONE GL_ONE_MINUS_SRC_ALPHA
		rgbGen lightingdiffuse
	}
}

models/players/temperate/allied/soldier/b_soldier
{
	implicitMap -
}






gfx/limbo/number_roll
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/number_roll.tga
		blendFunc blend
		rgbgen vertex
	}
}

gfx/limbo/skill_roll
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/skill_roll.tga
		blendFunc blend
		rgbgen vertex
	}
}

gfx/limbo/skill_4pieces_on
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/skill_4pieces.tga
		blendfunc blend
		rgbgen vertex
	}
}

gfx/limbo/skill_4pieces_off
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/skill_4pieces_off.tga
		blendfunc blend
		rgbgen vertex
	}
}

gfx/limbo/skill_glass_top_layer
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/skill_glass_top_layer.tga
		blendfunc blend
		rgbgen vertex
	}
}

gfx/limbo/skill_4pieces_on_5
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/skill_4pieces_5.tga
		blendfunc blend
		rgbgen vertex
	}
}

gfx/limbo/skill_4pieces_off_5
{
	nomipmaps
	nopicmip
	{
		map gfx/limbo/skill_4pieces_off_5.tga
		blendfunc blend
		rgbgen vertex
	}
}

gfx/limbo/limbo_back
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_back.jpg
	}
}

gfx/limbo/limbo_frame01
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame01.jpg
	}
}

gfx/limbo/limbo_frame02
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame02.jpg
	}
}

gfx/limbo/limbo_frame03
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame03.jpg
	}
}

gfx/limbo/limbo_frame04
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame04.jpg
	}
}

gfx/limbo/limbo_frame05
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame05.jpg
	}
}

gfx/limbo/limbo_frame06
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame06.tga
		blendfunc blend
	}
}

gfx/limbo/limbo_frame07
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame07.jpg
	}
}

gfx/limbo/limbo_frame08
{
	nomipmaps
	nopicmip
	{
		clampmap sc/limbo_frame08.jpg
	}
}

gfx/limbo/ic_covertops
{
	nocompress
	nomipmaps
	nopicmip
	{
		// image filename
		map gfx/limbo/ic_covertops.tga
		blendFunc blend
		rgbGen vertex
		alphaGen vertex
	}
}

gfx/limbo/ic_engineer
{
	nocompress
	nomipmaps
	nopicmip
	{
		// image filename
		map gfx/limbo/ic_engineer.tga
		blendFunc blend
		rgbGen vertex
		alphaGen vertex
	}
}

gfx/limbo/ic_fieldops
{
	nocompress
	nomipmaps
	nopicmip
	{
		// image filename
		map gfx/limbo/ic_fieldops.tga
		blendFunc blend
		rgbGen vertex
		alphaGen vertex
	}
}

gfx/limbo/ic_medic
{
	nocompress
	nomipmaps
	nopicmip
	{
		// image filename
		map gfx/limbo/ic_medic.tga
		blendFunc blend
		rgbGen vertex
		alphaGen vertex
	}
}

gfx/limbo/ic_soldier
{
	nocompress
	nomipmaps
	nopicmip
	{
		// image filename
		map gfx/limbo/ic_soldier.tga
		blendFunc blend
		rgbGen vertex
		alphaGen vertex
	}
}
