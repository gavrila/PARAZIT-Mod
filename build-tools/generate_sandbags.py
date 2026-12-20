"""Original procedural sewn canvas sandbags for PARAZIT-Mod."""
from pathlib import Path
import math
import struct
from generate_charge_variants import Mesh

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/sandbags"
SHADER = "models/parazit/sandbags"
SIDES = 16
PROFILE = ((-30.8, .42), (-27., .86), (-18., .98), (0., 1.),
           (18., .98), (27., .86), (30.8, .42))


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
            ripple = 1. + .032 * math.sin(3 * angle + k * 1.7 + seed)
            center = .25 * math.sin(k * 1.3 + seed)
            y = cy + center + 15.45 * fullness * ripple * signed_power(math.cos(angle), .65)
            z = cz + 7.95 * fullness * ripple * signed_power(math.sin(angle), .76)
            px = x + .15 * math.sin(angle * 2 + seed) * (1. - fullness)
            points.append((max(-31., min(31., px)),
                           max(-31., min(31., y)),
                           max(0., min(32., z))))
            uv.append(((material + .04 + .92 * (x + 31.) / 62.) / 4.,
                       .04 + .92 * i / SIDES))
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
    # Woven hessian, irregular yarn, grime and stitched ends. Texture is
    # original deterministic artwork, not a photograph or imported asset.
    tile = 64
    palette = ((126, 111, 81), (145, 128, 93), (107, 96, 70), (140, 123, 86))
    pixels = bytearray()
    for y in range(tile):
        for x in range(tile * 4):
            material, u = divmod(x, tile)
            r, g, b = palette[material]
            weave = (7 if u % 3 == (y // 3) % 2 else -3)
            weave += (6 if y % 3 == (u // 3) % 2 else -3)
            mottling = 4 * math.sin(u * .16 + material) + 5 * math.cos(y * .12 + u * .07)
            grain = ((u * 43 + y * 67 + u * y * 11 + material * 31) % 15) - 7
            fold = -9 * math.exp(-((u - 14 - 2 * math.sin(y * .16)) / 2.8) ** 2)
            fold -= 8 * math.exp(-((u - 49 - 2 * math.sin(y * .2)) / 2.5) ** 2)
            stitch = 0
            if u in (4, 5, 58, 59) or y in (3, 60):
                stitch = -17
                if (y if u in (4, 5, 58, 59) else u) % 5 < 3:
                    stitch = 23
            shade = round(weave + mottling + grain + fold + stitch)
            pixels.extend(max(0, min(255, v + shade)) for v in (b, g, r))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, tile * 4, tile, 24, 0x20)
    path.write_bytes(header + pixels)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    mesh = Mesh()
    for seed, (cy, cz, material, crosswise) in enumerate((
        (-15.5, 8., 0, False), (15.5, 8., 1, False),
        (-15.5, 23.8, 1, True), (15.5, 23.8, 0, True),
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
