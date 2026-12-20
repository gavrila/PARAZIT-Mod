"""Original narrow tracer gradient, with no imported texture or audio."""
from pathlib import Path
import math
import struct
ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/"pak/gfx/parazit"
SHADER=ROOT/"pak/scripts/parazit_tracers.shader"
TEXT="""gfx/parazit/tracer_hd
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
"""
def main():
    OUT.mkdir(parents=True,exist_ok=True)
    SHADER.parent.mkdir(parents=True,exist_ok=True)
    w,h=128,16
    pixels=bytearray()
    for y in range(h):
        v=abs((y+.5)/h*2-1)
        core=math.exp(-v*v*24)
        edge=max(0.,1-v)**3
        for x in range(w):
            t=(x+.5)/w
            fade=min(1.,t/.38,(1-t)/.10)
            alpha=round(255*fade*(.72*core+.28*edge))
            pixels.extend((round(150+105*core),round(210+45*core),255,alpha))
    header=struct.pack("<BBBHHBHHHHBB",0,0,2,0,0,0,0,0,w,h,32,0x28)
    (OUT/"tracer_hd.tga").write_bytes(header+pixels)
    SHADER.write_text(TEXT,encoding="ascii",newline="\n")
if __name__=="__main__":
    main()
