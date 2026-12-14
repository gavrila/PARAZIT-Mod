"""Build the original, static MD3 and TGA assets for unarmed charge variants."""
import math
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/charges"
NAME = "models/parazit/charges"
RING_STEPS = 12


class Mesh:
    def __init__(self):
        self.vertices = []
        self.triangles = []

    def face(self, points, normal, material):
        start = len(self.vertices)
        uv = ((0.1, 0.1), (0.9, 0.1), (0.9, 0.9), (0.1, 0.9))
        theta = math.atan2(normal[1], normal[0])
        phi = math.acos(normal[2])
        packed = ((round(theta * 255 / math.tau) & 255) << 8) | (round(phi * 255 / math.tau) & 255)
        for point, (u, v) in zip(points, uv):
            self.vertices.append((point, ((material + u) / 4, v), packed))
        self.triangles.append((start, start + 1, start + 2))
        if len(points) == 4:
            self.triangles.append((start, start + 2, start + 3))

    def box(self, lo, hi, material):
        x, y, z = lo
        a, b, c = hi
        faces = [
            (((x,y,z),(x,b,z),(a,b,z),(a,y,z)), (0,0,-1)),
            (((x,y,c),(a,y,c),(a,b,c),(x,b,c)), (0,0,1)),
            (((x,y,z),(a,y,z),(a,y,c),(x,y,c)), (0,-1,0)),
            (((x,b,z),(x,b,c),(a,b,c),(a,b,z)), (0,1,0)),
            (((x,y,z),(x,y,c),(x,b,c),(x,b,z)), (-1,0,0)),
            (((a,y,z),(a,b,z),(a,b,c),(a,y,c)), (1,0,0)),
        ]
        for points, normal in faces:
            self.face(points, normal, material)

    def roll(self, y, z, radius):
        for i in range(RING_STEPS):
            a = math.tau * i / RING_STEPS
            b = math.tau * (i + 1) / RING_STEPS
            ay, az = y + radius * math.cos(a), z + radius * math.sin(a)
            by, bz = y + radius * math.cos(b), z + radius * math.sin(b)
            self.face(((8,ay,az),(-8,ay,az),(-8,by,bz),(8,by,bz)),
                      (0, math.cos((a+b)/2), math.sin((a+b)/2)), 0)
            for x, sign in ((-8, -1), (8, 1)):
                points = ((x,y,z),(x,ay,az),(x,by,bz))
                self.face(points if sign == 1 else tuple(reversed(points)), (sign,0,0), 2)

    def write(self, name, directory=OUT, shader_directory=NAME, tags=(), skin=None):
        if len(self.vertices) > 512:
            raise ValueError(f'{name} exceeds the legacy MD3 surface vertex budget')
        shader = struct.pack("<64si", f"{shader_directory}/{skin or name}".encode(), 0)
        triangles = b"".join(struct.pack("<3i", *triangle) for triangle in self.triangles)
        texcoords = b"".join(struct.pack("<2f", *uv) for _, uv, _ in self.vertices)
        points = b"".join(
            struct.pack("<3hH", *(round(v * 64) for v in point), normal)
            for point, _, normal in self.vertices
        )
        offsets = [108, 108 + len(triangles), 108 + len(triangles) + len(shader)]
        offsets.extend((offsets[2] + len(texcoords), offsets[2] + len(texcoords) + len(points)))
        surface = struct.pack("<4s64s10i", b"IDP3", b"charge", 0, 1, 1,
                              len(self.vertices), len(self.triangles), *offsets)
        extents = list(zip(*(point for point, _, _ in self.vertices)))
        mins = [min(values) for values in extents]
        maxs = [max(values) for values in extents]
        radius = max(math.sqrt(sum(v*v for v in point)) for point, _, _ in self.vertices)
        frame = struct.pack("<10f16s", *mins, *maxs, 0, 0, 0, radius, b"rest")
        identity = (1, 0, 0, 0, 1, 0, 0, 0, 1)
        tag_data = b"".join(struct.pack("<64s12f", tag.encode(), *origin, *identity)
                            for tag, origin in tags)
        tag_offset = 108 + len(frame)
        surface_offset = tag_offset + len(tag_data)
        header = struct.pack("<4si64s9i", b"IDP3", 15, name.encode(), 0, 1, len(tags), 1, 0,
                             108, tag_offset, surface_offset, surface_offset + offsets[-1])
        (directory / f"{name}.md3").write_bytes(
            header + frame + tag_data + surface + triangles + shader + texcoords + points
        )


def texture(name, palette, weave):
    width, height = 128, 32
    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            red, green, blue = palette[x // 32]
            grain = ((x * 37 + y * 71 + x * y * 13) % 17) - 8
            wear = (4 if x % 4 == 0 else -2) + (4 if y % 3 == 0 else -2) if weave else 0
            pixels.extend(max(0, min(255, v + grain + wear)) for v in (blue, green, red))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, width, height, 24, 32)
    (OUT / f"{name}.tga").write_bytes(header + pixels)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    crate = Mesh()
    crate.box((-8,-5,0), (8,5,8), 0)
    for x in (-5.5, 4):
        crate.box((x,-5.2,-0.1), (x+1.5,5.2,8.2), 1)
    crate.box((-2,-1.8,8), (2,1.8,9), 2)
    crate.write("canvas")
    texture("canvas", [(93,91,62), (51,42,30), (116,111,86), (71,63,38)], True)
    rolls = Mesh()
    for y, z in ((-3,3), (3,3), (0,7.8)):
        rolls.roll(y, z, 3.2)
    for x in (-5, 4):
        rolls.box((x,-6.1,2.1), (x+1,6.1,10.8), 1)
    rolls.box((-1.5,-1.3,10.4), (1.5,1.3,11.8), 2)
    rolls.write("waxed")
    texture("waxed", [(131,85,54), (54,48,40), (160,128,88), (81,66,42)], False)


if __name__ == "__main__":
    main()
