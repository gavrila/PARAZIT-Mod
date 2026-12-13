"""Build the original decorative M1 Carbine world model for PARAZIT-Mod."""
import math
import random
import struct
import wave

from generate_charge_variants import Mesh, ROOT

MODEL = "m1_carbine"
SHADERS = "models/parazit/arsenal"
OUTPUT = ROOT / "pak" / SHADERS


def normal(a, b, c):
    u = tuple(y - x for x, y in zip(a, b))
    v = tuple(y - x for x, y in zip(a, c))
    cross = (u[1]*v[2] - u[2]*v[1], u[2]*v[0] - u[0]*v[2], u[0]*v[1] - u[1]*v[0])
    length = math.sqrt(sum(x*x for x in cross))
    return tuple(x / length for x in cross)


def loft(mesh, sections, material, caps=True, sides=6):
    rings = [
        [(x, radius_y * math.cos(angle), center_z + radius_z * math.sin(angle))
         for angle in (math.tau * i / sides for i in range(sides))]
        for x, center_z, radius_y, radius_z in sections
    ]
    for near, far in zip(rings, rings[1:]):
        for i in range(sides):
            j = (i + 1) % sides
            points = (near[i], near[j], far[j], far[i])
            mesh.face(points, normal(*points[:3]), material)
    if not caps:
        return
    for ring, section, side in ((rings[0], sections[0], -1), (rings[-1], sections[-1], 1)):
        center = (section[0], 0, section[1])
        for i in range(sides):
            edge = (ring[i], ring[(i + 1) % sides])
            mesh.face((center, *(edge if side > 0 else edge[::-1])), (side, 0, 0), material)


def write_skin():
    palette = ((104, 64, 39), (40, 43, 42), (55, 55, 49), (80, 53, 35))
    width, height = 512, 512
    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            material = x // (width // len(palette))
            roughness = (x * 37 + y * 71 + x * y * 13) % 9 - 4
            if material in (0, 3):
                grain_phase = y * 0.21 + 1.6 * math.sin(x * 0.041 + y * 0.013)
                grain = 11 * math.sin(grain_phase) + 3 * math.sin(3 * grain_phase)
            else:
                grain = 7 * math.sin(x * 0.067 + y * 0.031) * math.cos(y * 0.074)
            red, green, blue = (max(0, min(255, round(v + grain + roughness))) for v in palette[material])
            pixels.extend((blue, green, red))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, width, height, 24, 32)
    (OUTPUT / f"{MODEL}.tga").write_bytes(header + pixels)



def write_icon(mesh, name=MODEL):
    width, height, samples = 128, 32, 3
    scale = 2.65 * samples
    columns = width * samples
    rows = height * samples
    coverage = bytearray(columns * rows)

    def edge(a, b, x, y):
        return (b[0] - a[0]) * (y - a[1]) - (b[1] - a[1]) * (x - a[0])

    for triangle in mesh.triangles:
        points = [(columns/2 + x*scale, rows/2 - (z + 0.9)*scale)
                  for x, _, z in (mesh.vertices[i][0] for i in triangle)]
        a, b, c = points
        area = edge(a, b, *c)
        if abs(area) < 1e-6:
            continue
        min_x, min_y = (max(0, math.floor(min(axis))) for axis in zip(*points))
        max_x = min(columns, math.ceil(max(point[0] for point in points)))
        max_y = min(rows, math.ceil(max(point[1] for point in points)))
        sign = 1 if area > 0 else -1
        for y in range(min_y, max_y):
            for x in range(min_x, max_x):
                if all(sign * edge(u, v, x + .5, y + .5) >= 0
                       for u, v in ((a, b), (b, c), (c, a))):
                    coverage[y*columns + x] = 1

    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            hits = sum(coverage[(y*samples + dy)*columns + x*samples + dx]
                       for dy in range(samples) for dx in range(samples))
            pixels.extend((255, 255, 255, round(255 * hits / (samples*samples))))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, width, height, 32, 40)
    (OUTPUT / f"{name}_icon.tga").write_bytes(header + pixels)




def write_view_model(mesh, tags):
    # The stock animated rifle hand attaches the gun in view-space units.
    # Place the grip near that hand and keep the compact receiver in frame.
    def place(point):
        x, y, z = point
        return (34.0 + x * 1.6, -6.0 + y * 1.6, 5.5 + z * 1.6)

    view = Mesh()
    view.vertices = [(place(point), uv, normal) for point, uv, normal in mesh.vertices]
    view.triangles = mesh.triangles
    view_tags = tuple((name, place(point)) for name, point in tags)
    view.write(f"{MODEL}_view", OUTPUT, SHADERS, view_tags, skin=MODEL)


def write_sound():
    output = ROOT / "pak/sound/parazit/arsenal"
    output.mkdir(parents=True, exist_ok=True)
    rate = 22050
    noise = random.Random(261)
    low = 0.0
    shot = bytearray()
    for i in range(rate // 5):
        t = i / rate
        sample = noise.uniform(-1.0, 1.0)
        low = 0.88 * low + 0.12 * sample
        strike = (sample - low) * math.exp(-155 * t)
        tail = 0.42 * low * math.exp(-28 * t)
        body = 0.42 * math.sin(math.tau * (170*t - 180*t*t)) * math.exp(-55 * t)
        envelope = min(1.0, t * 1700) * max(0.0, 1.0 - 5*t)
        shot.extend(struct.pack("<h", round(22000 * envelope * (strike + tail + body))))

    reload = bytearray()
    for i in range(rate * 4 // 5):
        t = i / rate
        sample = noise.uniform(-1.0, 1.0)
        value = 0.0
        for start, volume, pitch in ((.09, .41, 630), (.31, .70, 850), (.59, .54, 1050)):
            age = t - start
            if 0 <= age < .09:
                envelope = min(1.0, age * 3300) * math.exp(-92 * age)
                ring = math.sin(math.tau * pitch * age)
                value += volume * envelope * (0.65 * sample + 0.35 * ring)
        reload.extend(struct.pack("<h", round(13000 * value)))

    for name, samples in (("carbine_fire", shot), ("carbine_reload", reload)):
        with wave.open(str(output / f"{name}.wav"), "wb") as target:
            target.setparams((1, 2, rate, 0, "NONE", "not compressed"))
            target.writeframes(samples)


def carbine_mesh():
    mesh = Mesh()
    # The origin sits near the center for the dropped item. All coordinates
    # are stylized game units and describe the visible exterior only.
    loft(mesh, [(-22, -1.6, 1.5, 2.8), (-15, -1.2, 1.4, 2.5), (-9, -1.1, 1.0, 1.45),
                (-5, -0.5, 1.35, 1.7), (0, -0.1, 1.45, 1.4), (11, 0, 1.15, 1.12)], 0)
    loft(mesh, [(-22.45, -1.6, 1.45, 2.75), (-22, -1.6, 1.51, 2.81)], 2, caps=False)
    loft(mesh, [(0, 0.9, 0.96, 0.67), (9, .92, 0.97, .68), (11, 0.9, .9, .61)], 3, caps=False)
    loft(mesh, [(9, 1.05, .6, .6), (12, 1.05, .55, .55), (20.5, 1.05, .39, .39)], 1)
    mesh.box((-6, -1.24, .45), (1.7, 1.24, 1.83), 1)
    mesh.box((-5.1, -.65, 1.78), (-3.8, .65, 2.35), 2)
    mesh.box((9.7, -1.19, -.84), (10.6, 1.19, 1.58), 2)
    mesh.box((18.8, -.46, 1.24), (20.05, .46, 2.23), 2)
    mesh.box((-0.15, -.7, -3.25), (2.1, .7, -.75), 1)
    mesh.box((-6.15, -.36, -2.72), (-2.25, .36, -2.4), 2)
    mesh.box((-6.15, -.36, -2.71), (-5.85, .36, -1.68), 2)
    mesh.box((-2.55, -.36, -2.71), (-2.25, .36, -1.68), 2)
    return mesh


def main():
    OUTPUT.mkdir(parents=True, exist_ok=True)
    mesh = carbine_mesh()
    tags = (("tag_flash", (20.5, 0, 1.05)), ("tag_brass", (-2.4, 1.25, 1.7)))
    mesh.write(MODEL, OUTPUT, SHADERS, tags)
    write_view_model(mesh, tags)
    write_skin()
    write_icon(mesh)
    write_sound()


if __name__ == "__main__":
    main()
