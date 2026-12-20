gfx/parazit/tracer_hd
{
    cull disable
    sort additive
    {
        clampmap gfx/parazit/tracer_hd.tga
        blendFunc GL_SRC_ALPHA GL_ONE
        rgbGen vertex
        alphaGen vertex
    }
}
