"""Original procedural cloth sandbags for PARAZIT-Mod (not imported media)."""
from pathlib import Path
import math
from generate_charge_variants import Mesh

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/sandbags"
SHADER = "models/parazit/sandbags"

def bag(mesh, cy, cz, half_width, material, seed):
    # Offset and pinch the folded ends independently. The six rings share
    # vertices except at the UV seam along the underside.
    sides = 8
    start = len(mesh.vertices)
    phase = seed * 2.37
    sin, cos = math.sin, math.cos
    length = 29 + 1.35*cos(phase)
    for k, (t, scale, height) in enumerate((
        (-1,.78,.28),(-.91,.96,.85),(-.39,1,1),(.26,1,1),(.88,.96,.89),(1,.81,.34)
    )):
        for i in range(sides+1):
            angle = math.tau*(i % sides)/sides - math.pi/2
            c, s = cos(angle), sin(angle)
            bulge = 1 + .057*sin(phase + k*1.72 + 2*angle)
            x = length*t + .92*sin(phase+angle) + .55*cos(2*phase+k)
            y = cy + 1.45*sin(phase+1.3*t) + half_width*scale*math.copysign(abs(c)**.63,c)*bulge
            fold = (1-height)*1.8*sin(phase+3*c+k)
            z = cz + fold + .65*cos(phase+t*3) + 8.55*height*math.copysign(abs(s)**.64,s)*bulge
            point = (max(-31,min(31,x)), max(-30,min(30,y)), max(0,min(32,z)))
            nx = (-.96,-.48,-.08,.04,.46,.96)[k]
            ny,nz = c**3/half_width,s**3/8
            length_yz = math.hypot(ny,nz)
            theta = math.atan2(ny/length_yz,nx)
            phi = math.acos(nz/(length_yz*math.sqrt(1+nx*nx)))
            normal = ((round(theta*255/math.tau)&255)<<8) | round(phi*255/math.tau)
            u = .5 + (.493 if seed%2 else -.493)*t
            # Map one stitched panel onto each exposed side.
            v = .05 + .9*(i if i<=4 else 8-i)/4
            band = material
            mesh.vertices.append((point,(u,(band+v)/4),normal))
            if k and i:
                d = len(mesh.vertices)-1
                a = d-sides-2
                mesh.triangles.extend(((a,a+1,d),(a,d,d-1)))
    for end,sign in ((start,-1),(start+5*(sides+1),1)):
        cap = len(mesh.vertices)
        for i in range(sides):
            point=mesh.vertices[end+i][0]
            a = math.tau*i/sides
            uv = (.5+.18*sin(a), (material+.54+.36*cos(a))/4)
            mesh.vertices.append((point,uv,0x8040 if sign<0 else 0x0040))
        for i in range(1,sides-1):
            tri=(cap,cap+i,cap+i+1)
            mesh.triangles.append(tri if sign>0 else tri[::-1])


def main():
    OUT.mkdir(parents=True,exist_ok=True)
    mesh = Mesh()
    for i, (cy,cz,w,band) in enumerate((
        (-19.7,7.7,10.7,0), (.3,7.9,10.9,1), (20,7.8,10.4,3),
        (-24.1,22.9,6.2,1), (-9.3,23.5,10.1,2), (10.4,23.2,10.8,3), (25,23.1,5.6,2)
    )):
        bag(mesh,cy,cz,w,band,i)
    bounds = list(zip(*(v[0] for v in mesh.vertices)))
    assert all(min(axis)>=lo and max(axis)<=hi for axis,(lo,hi) in
               zip(bounds,[(-31,31),(-30,30),(0,32)]))
    mesh.write("sandbags", directory=OUT, shader_directory=SHADER)
    script = ROOT / "pak/scripts/parazit_sandbags.shader"
    script.parent.mkdir(parents=True,exist_ok=True)
    script.write_text("models/parazit/sandbags/sandbags\n{\n    {\n        map models/parazit/sandbags/sandbags.tga\n        rgbGen lightingDiffuse\n    }\n}\n",encoding="ascii",newline="\n")

if __name__=="__main__":
    main()
