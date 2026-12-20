"""Original procedural cloth sandbags for PARAZIT-Mod (not imported media)."""
from pathlib import Path
import math
import struct
from generate_charge_variants import Mesh

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/sandbags"
SHADER = "models/parazit/sandbags"

def bag(mesh, cy, cz, half_width, material):
    # Shared rings leave room for seven sacks within the 512-vertex limit.
    sides = 8
    profile = ((-31, .62), (-27, .93), (0, 1.), (27, .93), (31, .62))
    start = len(mesh.vertices)
    for k, (x, scale) in enumerate(profile):
        for i in range(sides + 1):
            angle = math.tau * (i % sides) / sides
            c, s = math.cos(angle), math.sin(angle)
            # A compressed cross-section has broad faces and rounded corners.
            y = cy + half_width * scale * math.copysign(abs(c)**.55, c)
            z = cz + 8 * scale * math.copysign(abs(s)**.55, s)
            nx = (-.9, -.18, 0, .18, .9)[k]
            ny, nz = c**3 / half_width, s**3 / 8
            length = math.hypot(ny, nz)
            theta = math.atan2(ny / length, nx)
            phi = math.acos(nz / (length * math.sqrt(1 + nx*nx)))
            normal = ((round(theta * 255 / math.tau) & 255) << 8) | round(phi * 255 / math.tau)
            uv = ((material + .04 + .92 * (x+31)/62) / 4, .04 + .92*i/sides)
            mesh.vertices.append(((x, y, z), uv, normal))
            if k and i:
                d = len(mesh.vertices) - 1
                a = d - sides - 2
                mesh.triangles.extend(((a, a+1, d), (a, d, d-1)))

    for end, sign in ((start, -1), (start+4*(sides+1), 1)):
        cap = len(mesh.vertices)
        for i in range(sides):
            point = mesh.vertices[end+i][0]
            uv = ((2.5 + .68*(point[1]-cy)/half_width)/4, .5 + .68*(point[2]-cz)/8)
            mesh.vertices.append((point, uv, 0x8040 if sign < 0 else 0x0040))
        for i in range(1, sides-1):
            tri = (cap, cap+i, cap+i+1)
            mesh.triangles.append(tri if sign > 0 else tri[::-1])


def main():
    OUT.mkdir(parents=True,exist_ok=True)
    mesh = Mesh()
    for i, cy in enumerate((-20, 0, 20)):
        bag(mesh, cy, 8, 10, i % 2)
    # Half-width edge bags offset all upper joints without enlarging collision.
    for cy, half_width, material in ((-25,5,1), (-10,10,3), (10,10,0), (25,5,1)):
        bag(mesh, cy, 24, half_width, material)
    bounds = list(zip(*(v[0] for v in mesh.vertices)))
    assert [(min(axis), max(axis)) for axis in bounds] == [(-31,31), (-30,30), (0,32)]
    mesh.write("sandbags", directory=OUT, shader_directory=SHADER)
    palette = ((124,109,77),(137,120,87),(95,81,56),(114,104,75))
    tile = 128
    pixels = bytearray()
    for y in range(tile):
        for x in range(tile*4):
            material, u = divmod(x, tile)
            r,g,b = palette[material]
            shade = ((x*43+y*67+x*y*11)%21)-10
            shade += (6 if x%3==0 else -2)+(5 if y%2==0 else -2)
            edge = min(u, tile-1-u)
            shade -= max(0, 22-edge)
            if edge in (10, 15) or y in (61, 66):
                shade -= 24
            if (edge in (12,13) and y%8 < 5) or (y in (63,64) and u%8 < 5):
                shade += 38
            pixels.extend(max(0,min(255,v+shade)) for v in (b,g,r))
    header=struct.pack("<BBBHHBHHHHBB",0,0,2,0,0,0,0,0,tile*4,tile,24,0x20)
    (OUT/"sandbags.tga").write_bytes(header+pixels)
    script = ROOT / "pak/scripts/parazit_sandbags.shader"
    script.parent.mkdir(parents=True,exist_ok=True)
    script.write_text("models/parazit/sandbags/sandbags\n{\n    {\n        map models/parazit/sandbags/sandbags.tga\n        rgbGen lightingDiffuse\n    }\n}\n",encoding="ascii",newline="\n")

if __name__=="__main__":
    main()
