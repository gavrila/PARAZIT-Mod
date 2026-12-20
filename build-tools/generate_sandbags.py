"""Original procedural cloth sandbags for PARAZIT-Mod (not imported media)."""
from pathlib import Path
import math
import struct
from generate_charge_variants import Mesh

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/sandbags"
SHADER = "models/parazit/sandbags"

def bag(mesh, cy, cz, material):
    sides = 6
    profile = ((-31, .85), (0, 1.), (31, .85))
    rings = [[(x, cy + 11.547*r*math.cos(math.tau*i/sides+math.pi/6),
               cz + 8*r*math.sin(math.tau*i/sides+math.pi/6))
              for i in range(sides)] for x,r in profile]
    for k, (left,right) in enumerate(zip(rings,rings[1:])):
        for i in range(sides):
            j=(i+1)%sides
            mesh.faceted((left[i],left[j],right[j],right[i]),material,
                ((.04,.04+i*.92/sides),(.04,.04+(i+1)*.92/sides),
                 (.96,.04+(i+1)*.92/sides),(.96,.04+i*.92/sides)))
    for contour,sign in ((rings[0],-1),(rings[-1],1)):
        for i in range(sides):
            points=((contour[0][0],cy,cz),contour[i],contour[(i+1)%sides])
            if sign < 0: points=tuple(reversed(points))
            mesh.faceted(points,2,tuple((.5+(p[1]-cy)/23,.5+(p[2]-cz)/18) for p in points))

def main():
    OUT.mkdir(parents=True,exist_ok=True)
    mesh=Mesh()
    for cy,cz,m in ((-20,8,0),(0,8,1),(20,8,0),(-20,24,1),(0,24,0),(20,24,1)):
        bag(mesh,cy,cz,m)
    mesh.write("sandbags", directory=OUT, shader_directory=SHADER)
    palette=((124,109,77),(137,120,87),(95,81,56),(158,139,102))
    tile=32
    pixels=bytearray()
    for y in range(tile):
        for x in range(tile*4):
            material,u=divmod(x,tile)
            r,g,b=palette[material]
            shade=((x*43+y*67+x*y*11)%17)-8
            shade+=(6 if x%3==0 else -2)+(5 if y%2==0 else -2)
            shade-=max(0,3-min(u,tile-1-u,y,tile-1-y))*3
            if u in (3,28) and y%4<2: shade+=15
            pixels.extend(max(0,min(255,v+shade)) for v in (b,g,r))
    header=struct.pack("<BBBHHBHHHHBB",0,0,2,0,0,0,0,0,tile*4,tile,24,0x20)
    (OUT/"sandbags.tga").write_bytes(header+pixels)
    script = ROOT / "pak/scripts/parazit_sandbags.shader"
    script.parent.mkdir(parents=True,exist_ok=True)
    script.write_text("models/parazit/sandbags/sandbags\n{\n    {\n        map models/parazit/sandbags/sandbags.tga\n        rgbGen lightingDiffuse\n    }\n}\n",encoding="ascii",newline="\n")

if __name__=="__main__":
    main()
