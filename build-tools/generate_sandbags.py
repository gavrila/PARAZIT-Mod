"""Original procedural sewn canvas sandbags for PARAZIT-Mod."""
from pathlib import Path
import math
import struct
from generate_charge_variants import Mesh

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/sandbags"
SHADER = "models/parazit/sandbags"
SIDES = 12
# Flattened, irregular sacks: one sewn end and one puckered gathered end.
PROFILE = ((-30.8, .55), (-26., .91), (-12., 1.),
           (10., .98), (25., .87), (30.8, .32))


def signed_power(value, exponent):
    return math.copysign(abs(value) ** exponent, value)


def pack_normal(n):
    length = math.sqrt(sum(x * x for x in n))
    theta = math.atan2(n[1], n[0])
    phi = math.acos(max(-1., min(1., n[2] / length)))
    return ((round(theta * 255 / math.tau) & 255) << 8) | (round(phi * 255 / math.tau) & 255)


def bag(mesh, cy, cz, material, seed, crosswise):
    # Broad, squashed pillow cross-section with gathered ends and subtle
    # individual cloth folds. The footprint remains inside server bounds.
    points, uv, faces = [], [], []
    for k, (x, fullness) in enumerate(PROFILE):
        for i in range(SIDES + 1):
            angle = math.tau * (i % SIDES) / SIDES
            ripple = 1. + .055 * math.sin(3 * angle + k * 1.7 + seed)
            ripple += .024 * math.sin(5 * angle - k * 1.2 + seed)
            center = .48 * math.sin(k * 1.3 + seed)
            # Unequal top and bottom curves simulate weight compressing cloth.
            y = cy + center + 15.35 * fullness * ripple * signed_power(math.cos(angle), .61)
            z = cz + 5.45 * fullness * ripple * signed_power(math.sin(angle), .67)
            z += .24 * math.sin(k * .9 + seed) * math.cos(angle)
            px = x + .50 * math.sin(angle * 2 + seed) * (1. - fullness)
            points.append((max(-31., min(31., px)),
                           max(-31., min(31., y)),
                           max(0., min(32., z))))
            uv.append(((material + .025 + .95 * (x + 31.) / 62.) / 4.,
                       .025 + .95 * i / SIDES))
    stride = SIDES + 1
    for k in range(len(PROFILE) - 1):
        for i in range(SIDES):
            a, b = k * stride + i, (k + 1) * stride + i
            faces.extend(((a, a + 1, b + 1), (a, b + 1, b)))
    for k, sign in ((0, -1), (len(PROFILE) - 1, 1)):
        center = len(points)
        points.append((31. * sign, cy, cz))
        uv.append(((material + (.04 if sign < 0 else .96)) / 4., .5))
        for i in range(SIDES):
            a = k * stride + i
            faces.append((center, a + 1, a) if sign < 0 else (center, a, a + 1))

    # Area-weighted vertex normals keep the cloth rounded rather than faceted.
    normals = [[0., 0., 0.] for _ in points]
    for a, b, c in faces:
        u = [points[b][j] - points[a][j] for j in range(3)]
        v = [points[c][j] - points[a][j] for j in range(3)]
        n = (u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0])
        assert any(n), "degenerate sandbag triangle"
        for index in (a, b, c):
            for j in range(3):
                normals[index][j] += n[j]
    for k in range(len(PROFILE)):
        a, b = k * stride, k * stride + SIDES
        normal = [normals[a][j] + normals[b][j] for j in range(3)]
        normals[a] = normals[b] = normal
    if crosswise:
        # Alternate directions across the two layers, like a stacked
        # sandbag barricade; a quarter turn preserves normal orientation.
        points = [(-y, x, z) for x, y, z in points]
        normals = [(-y, x, z) for x, y, z in normals]
    start = len(mesh.vertices)
    mesh.vertices.extend((p, tex, pack_normal(n)) for p, tex, n in zip(points, uv, normals))
    mesh.triangles.extend(tuple(start + i for i in face) for face in faces)


def texture(path):
    # High-resolution burlap atlas: irregular intersecting strands, creased
    # fabric, stitched seams, dark soil near the lower half. Original artwork.
    tile = 256
    palette = ((117, 103, 73), (137, 120, 85), (99, 86, 61), (126, 112, 82))

    def noise(x, y, seed, scale):
        gx, gy = x / scale, y / scale
        ix, iy = int(gx), int(gy)
        fx, fy = gx-ix, gy-iy
        fx, fy = fx*fx*(3-2*fx), fy*fy*(3-2*fy)
        def value(a,b):
            return ((a*101+b*173+a*b*19+seed*79) % 101)/50.-1.
        return ((value(ix,iy)*(1-fx)+value(ix+1,iy)*fx)*(1-fy)
                +(value(ix,iy+1)*(1-fx)+value(ix+1,iy+1)*fx)*fy)

    pixels = bytearray()
    for y in range(tile):
        for x in range(tile * 4):
            material, u = divmod(x, tile)
            r, g, b = palette[material]
            # Alternating warp and weft over/under crossings, not a grid.
            wx = u + .58 * math.sin(y*.093+material) + .36*noise(u,y,material,17)
            wy = y + .62 * math.sin(u*.081+material) + .32*noise(u,y,material+3,19)
            warp = math.cos(math.tau*wx/4.2)
            weft = math.cos(math.tau*wy/4.3)
            crossing = (int(wx/4.2)+int(wy/4.3)) % 2
            weave = (warp*10+weft*4 if crossing else warp*4+weft*10)
            weave -= 8 * max(0., -warp) * max(0., -weft)
            grain = ((u*43+y*67+u*y*11+material*31)%17)-8
            mottling = 20*noise(u,y,material,35)+9*noise(u,y,material+4,11)
            # Irregular gathered folds near the two sewn ends.
            fold = 0.
            for center, strength in ((17,17),(39,10),(218,12),(238,20)):
                d = u-center-4*math.sin(y*.036+center)
                fold -= strength*math.exp(-(d/4.2)**2)
                fold += 5*math.exp(-((d-5)/4.5)**2)
            # Longitudinal seam and needle marks on the two side faces.
            seam = 0.
            for center in (9,128,247):
                d = y-center-1.6*math.sin(u*.047+material)
                seam -= 16*math.exp(-(d/2.2)**2)
                if abs(d)<1.9 and u%9<5:
                    seam += 28
            for center in (9,246):
                d = u-center-1.3*math.sin(y*.052+material)
                seam -= 19*math.exp(-(d/2.2)**2)
                if abs(d)<1.8 and y%8<4:
                    seam += 29
            soil = max(0., noise(u,y,material+9,48)+.22)
            soil *= 18 + 24*max(0., -math.sin(math.tau*(y-.025*tile)/(.95*tile)))
            shade = round(weave+grain*.65+mottling+fold+seam-soil)
            pixels.extend(max(0,min(255,v+shade)) for v in (b,g,r))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, tile * 4, tile, 24, 0x20)
    path.write_bytes(header + pixels)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    mesh = Mesh()
    for seed, (cy, cz, material, crosswise) in enumerate((
        (-15.5, 5.2, 2, False), (15.5, 5.2, 0, False),
        (-15.5, 15.5, 1, True), (15.5, 15.5, 3, True),
        (-15.5, 26.1, 0, False), (15.5, 26.1, 1, False),
    )):
        bag(mesh, cy, cz, material, seed * 1.37, crosswise)
    assert len(mesh.vertices) <= 512
    assert all(-31 <= p[0] <= 31 and -31 <= p[1] <= 31 and 0 <= p[2] <= 32
               for p, _, _ in mesh.vertices)
    mesh.write("sandbags", directory=OUT, shader_directory=SHADER)
    texture(OUT / "sandbags.tga")
    script = ROOT / "pak/scripts/parazit_sandbags.shader"
    script.parent.mkdir(parents=True, exist_ok=True)
    script.write_text("models/parazit/sandbags/sandbags\n{\n    {\n        map models/parazit/sandbags/sandbags.tga\n        rgbGen lightingDiffuse\n    }\n}\n", encoding="ascii", newline="\n")


if __name__ == "__main__":
    main()
