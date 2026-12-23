models/parazit/charges/canvas
{
    cull none
    {
        map models/parazit/charges/canvas.tga
        rgbGen lightingDiffuse
    }
}

models/parazit/charges/waxed
{
    cull none
    {
        map models/parazit/charges/waxed.tga
        rgbGen lightingDiffuse
    }
}

models/parazit/charges/bomb_metal
{
    cull none
    {
        map models/parazit/charges/bomb_metal.tga
        rgbGen lightingDiffuse
    }
}

models/parazit/charges/molotov_wick
{
    cull disable
    {
        map models/parazit/charges/molotov_wick.tga
        rgbGen lightingDiffuse
    }
}

models/parazit/charges/molotov_smoke
{
    cull disable
    {
        map models/parazit/charges/molotov_smoke.tga
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen vertex
        alphaGen vertex
    }
}
