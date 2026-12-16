#!/usr/bin/env python3
"""Generate original PARAZIT WWII weapons and convert the CC0 ETL Panzerfaust.

The generator writes game-compatible MD3, TGA, WEAP/CFG, shader and PCM WAV
assets below ``<output-root>/pak``. No NoQuarter PK3 is read or required.
"""

import argparse
import math
import random
import struct
from pathlib import Path
import wave

from generate_charge_variants import Mesh, ROOT

OUTPUT_ROOT = ROOT
PAK = ROOT / "pak"
MODEL_DIR = PAK / "models/parazit/arsenal"
SOUND_DIR = PAK / "sound/parazit/arsenal"
WEAPON_DIR = PAK / "weapons"
SHADER_DIR = PAK / "scripts"
SOURCE_DIR = ROOT / "third_party/etl_weapons/panzerfaust"

WEAPONS = {
    "bazooka_m1": {
        "directory": "",
        "world": "bazooka_m1.md3",
        "pickup": "bazooka_m1_pickup.md3",
        "view": "bazooka_m1_view.md3",
        "projectile": "bazooka_m1_projectile.md3",
        "flash": "bazooka_m1_flash.md3",
        "texture": "bazooka_m1.tga",
        "icon": "bazooka_m1_icon.tga",
        "selected_icon": "bazooka_m1_icon.tga",
        "card": "bazooka_m1_card.tga",
        "animation": "bazooka_m1_anim.cfg",
        "hands": "models/multiplayer/m1_garand/v_m1_garand_hand.md3",
        "script": "bazooka_m1.weap",
        "kind": "bazooka",
        "team": "allies",
    },
    "panzerfaust": {
        "directory": "panzerfaust",
        "world": "panzerfaust/panzerfaust.md3",
        "pickup": "panzerfaust/panzerfaust_pickup.md3",
        "view": "panzerfaust/panzerfaust_view.md3",
        "projectile": "panzerfaust/panzerfaust_projectile.md3",
        "flash": "panzerfaust/panzerfaust_flash.md3",
        "texture": "panzerfaust/panzerfaust.tga",
        "icon": "panzerfaust/icon.tga",
        "selected_icon": "panzerfaust/icon.tga",
        "card": "panzerfaust_card.tga",
        "animation": "panzerfaust/anim.cfg",
        "hands": "models/weapons2/panzerfaust/v_pf_hand.mdc",
        "script": "panzerfaust.weap",
        "kind": "panzerfaust",
        "team": "axis",
    },
    "bar": {
        "directory": "bar",
        "world": "bar/bar3rd.md3",
        "pickup": "bar/bar_pickup.md3",
        "view": "bar/v_bar.md3",
        "projectile": None,
        "flash": "bar/bar_flash.md3",
        "texture": "bar/bar.tga",
        "icon": "bar/icon.tga",
        "selected_icon": "bar/icon_select.tga",
        "card": "bar_card.tga",
        "animation": "bar/anim.cfg",
        "hands": "models/multiplayer/m1_garand/v_m1_garand_hand.md3",
        "script": "bar.weap",
        "kind": "bar",
        "team": "allies",
    },
    "stg44": {
        "directory": "stg44",
        "world": "stg44/mp44_3rd.md3",
        "pickup": "stg44/mp44_pickup.md3",
        "view": "stg44/v_mp44.md3",
        "projectile": None,
        "flash": "stg44/stg44_flash.md3",
        "texture": "stg44/stg44.tga",
        "icon": "stg44/icon.tga",
        "selected_icon": "stg44/icon_select.tga",
        "card": "stg44_card.tga",
        "animation": "stg44/anim.cfg",
        "hands": "models/weapons2/mp40/v_mp40_hand.md3",
        "script": "stg44.weap",
        "kind": "stg44",
        "team": "axis",
    },
    "mp34": {
        "directory": "mp34",
        "world": "mp34/mp34_3rd.md3",
        "pickup": "mp34/mp34_pickup.md3",
        "view": "mp34/v_mp34.md3",
        "projectile": None,
        "flash": "mp34/mp34_flash.md3",
        "texture": "mp34/mp34.tga",
        "icon": "mp34/icon.tga",
        "selected_icon": "mp34/icon_select.tga",
        "card": "mp34_card.tga",
        "animation": "mp34/anim.cfg",
        "hands": "models/weapons2/mp40/v_mp40_hand.md3",
        "script": "mp34.weap",
        "kind": "mp34",
        "team": "axis",
    },
}

MATERIALS = {
    "bazooka_m1": ((94, 83, 55), (63, 67, 60), (119, 111, 77), (36, 39, 36)),
    "bar": ((116, 77, 45), (55, 59, 57), (91, 94, 86), (36, 38, 35)),
    "stg44": ((103, 70, 43), (56, 61, 58), (93, 93, 82), (34, 37, 35)),
    "mp34": ((113, 78, 46), (57, 61, 58), (105, 99, 80), (35, 38, 35)),
}

STENCIL_GLYPHS = {
    "A": ("010","101","111","101","101"),
    "B": ("110","101","110","101","110"),
    "M": ("101","111","111","101","101"),
    "P": ("110","101","110","100","100"),
    "R": ("110","101","110","101","101"),
    "S": ("011","100","010","001","110"),
    "T": ("111","010","010","010","010"),
    "G": ("011","100","101","101","011"),
    "Z": ("111","001","010","100","111"),
    "O": ("111","101","101","101","111"),
    "K": ("101","110","100","110","101"),
    "0": ("111","101","101","101","111"),
    "1": ("010","110","010","010","111"),
    "3": ("110","001","010","001","110"),
    "4": ("101","101","111","001","001"),
}

OUTPUTS = tuple(dict.fromkeys(
    tuple(
        path
        for spec in WEAPONS.values()
        for path in (
            f"pak/models/parazit/arsenal/{spec['world']}",
            f"pak/models/parazit/arsenal/{spec['pickup']}",
            f"pak/models/parazit/arsenal/{spec['view']}",
            f"pak/models/parazit/arsenal/{spec['flash']}",
            f"pak/models/parazit/arsenal/{Path(spec['flash']).with_suffix('.tga').as_posix()}",
            f"pak/models/parazit/arsenal/{spec['texture']}",
            f"pak/models/parazit/arsenal/{spec['icon']}",
            f"pak/models/parazit/arsenal/{spec['selected_icon']}",
            f"pak/models/parazit/arsenal/{spec['card']}",
            f"pak/models/parazit/arsenal/{spec['animation']}",
            f"pak/weapons/{spec['script']}",
        )
    ) + (
        "pak/models/parazit/arsenal/bazooka_m1_projectile.md3",
        "pak/models/parazit/arsenal/panzerfaust/panzerfaust_projectile.md3",
        "pak/scripts/parazit_arsenal.shader",
    ) + tuple(
        f"pak/sound/parazit/arsenal/{name}_{kind}.wav"
        for name, spec in WEAPONS.items()
        for kind in (
            ("fire", "far", "reload", "reload_fast", "dry", "select")
            + (("missile_fly", "impact", "impact_far", "impact_water")
               if spec["projectile"] else ())
        )
    )
))

ANIMATION_ROWS = (
    "0 1 20 1 0 0 0", "0 1 20 1 0 0 0",
    "2 6 20 0 0 0 0", "2 6 20 0 0 0 0", "2 6 20 0 0 0 0",
    "8 6 20 0 0 0 0", "14 6 24 0 0 0 0",
    "20 16 15 0 0 0 0", "20 16 15 0 0 0 0", "20 16 15 0 0 0 0",
    "0 1 20 1 0 0 0", "0 1 20 1 0 0 0",
    "0 1 20 1 0 0 0", "0 1 20 1 0 0 0",
    "8 6 30 0 0 0 0",
    "0 1 20 1 0 0 0", "0 1 20 1 0 0 0", "0 1 20 1 0 0 0",
    "0 1 20 1 0 0 0", "0 1 20 1 0 0 0", "0 1 20 1 0 0 0",
    "0 1 20 1 0 0 0", "0 1 20 1 0 0 0", "0 1 20 1 0 0 0",
)


def normal(a, b, c):
    u = tuple(y - x for x, y in zip(a, b))
    v = tuple(y - x for x, y in zip(a, c))
    cross = (u[1]*v[2] - u[2]*v[1], u[2]*v[0] - u[0]*v[2],
             u[0]*v[1] - u[1]*v[0])
    length = math.sqrt(sum(x*x for x in cross))
    if length < 1e-8:
        return (0.0, 0.0, 1.0)
    return tuple(x / length for x in cross)


def loft(mesh, sections, material, caps=True, sides=10):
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
    if caps:
        for ring, section, side in ((rings[0], sections[0], -1),
                                    (rings[-1], sections[-1], 1)):
            center = (section[0], 0, section[1])
            for i in range(sides):
                edge = (ring[i], ring[(i + 1) % sides])
                mesh.face((center, *(edge if side > 0 else edge[::-1])),
                          (side, 0, 0), material)


def shell(mesh, x0, x1, radius0, radius1, z, material=1, sides=12):
    loft(mesh, [(x0, z, radius0, radius0), (x1, z, radius1, radius1)],
         material, caps=False, sides=sides)


def opening(mesh, x, outer, inner, z, facing, material=2, sides=12):
    for i in range(sides):
        a, b = (math.tau * j / sides for j in (i, i + 1))
        quad = tuple((x, radius * math.cos(angle), z + radius * math.sin(angle))
                     for radius, angle in ((outer, a), (outer, b), (inner, b), (inner, a)))
        mesh.face(quad if facing > 0 else quad[::-1], (facing, 0, 0), material)


def strut(mesh, start, end, width, material):
    axis = tuple(b - a for a, b in zip(start, end))
    side = (0, 1, 0) if abs(axis[1]) < abs(axis[0]) + abs(axis[2]) else (1, 0, 0)
    mid = tuple(a + b for a, b in zip(start, side))
    lift = normal(start, end, mid)
    across = normal((0, 0, 0), lift, axis)
    rings = [
        tuple(tuple(v + width * (i * a + j * b) for v, a, b in zip(point, across, lift))
              for i, j in ((-1, -1), (1, -1), (1, 1), (-1, 1)))
        for point in (start, end)
    ]
    for i in range(4):
        j = (i + 1) % 4
        points = (rings[0][i], rings[0][j], rings[1][j], rings[1][i])
        mesh.face(points, normal(*points[:3]), material)
    mesh.face(rings[0][::-1], normal(*rings[0][:3]), material)
    mesh.face(rings[1], normal(*rings[1][:3]), material)


def stock(mesh, rear, front, dark=False):
    loft(mesh, [(rear, -1.65, 1.4, 2.85), (rear + 5, -1.25, 1.36, 2.5),
                (-10, -1.0, 1.02, 1.35), (-6, -0.5, 1.33, 1.55),
                (front, -0.20, 1.36, 1.48)], 3 if dark else 0, sides=10)
    loft(mesh, [(rear - .42, -1.65, 1.4, 2.85),
                (rear, -1.65, 1.42, 2.87)], 2, sides=10)


def straight_mag(mesh, x, bottom, width=2.2, depth=.78, material=1):
    mesh.box((x, -depth, bottom), (x + width, depth, -.65), material)
    mesh.box((x - .10, -depth - .06, bottom - .22),
             (x + width + .10, depth + .06, bottom + .12), 2)
    for sign in (-1, 1):
        y = sign * depth
        mesh.box((x + .3, y - .045, bottom + .3),
                 (x + .43, y + .045, -1.1), 2)
        mesh.box((x + width - .42, y - .045, bottom + .3),
                 (x + width - .29, y + .045, -1.1), 2)


def rifle_bits(mesh, x):
    mesh.box((x - .7, -.7, 1.05), (x + .6, .7, 1.9), 2)
    mesh.box((x - .18, -.12, 1.85), (x + .18, .12, 2.32), 1)
    strut(mesh, (-6, 0, -1.2), (-5.8, 0, -2.95), .17, 2)
    strut(mesh, (-5.8, 0, -2.95), (-2.4, 0, -2.95), .17, 2)
    strut(mesh, (-2.4, 0, -2.95), (-2.1, 0, -1.05), .17, 2)


def launcher(mesh, shield=False):
    z = .7
    rear, front = (-32, 33) if shield else (-33, 34)
    outer = 1.92 if shield else 1.48
    shell(mesh, rear, front, outer, outer, z, sides=18)
    for position, facing in ((rear, -1), (front, 1)):
        opening(mesh, position, outer, outer - .29, z, facing, sides=18)
        shell(mesh, position - facing * 2.8, position, outer - .29,
              outer - .29, z, 3, sides=18)
    for x in (rear + 1.1, -11, 5, front - 2.3):
        shell(mesh, x, x + .65, outer + .19, outer + .19, z, 2, sides=18)
    mesh.box((-17, -.8, -3.56), (-6, .8, -.52), 0)
    strut(mesh, (-3, 0, -.66), (-5, 0, -5.27), .72, 0)
    strut(mesh, (5, 0, -.66), (4, 0, -3.81), .57, 0)
    mesh.box((-2, -1.16, -2.2), (3, 1.16, -.95), 2)
    strut(mesh, (-1, -.35, -1.85), (1, -.35, -3.2), .15, 2)
    strut(mesh, (1, -.35, -3.2), (2.3, -.35, -1.85), .15, 2)
    mesh.box((19, -1.25, 1.45), (20, 1.25, 3.2), 2)
    mesh.box((-24, -1.15, 1.15), (-22.8, 1.15, 3.4), 2)
    if shield:
        for y0, y1, z0, z1 in ((4.7, 8.0, -5.5, 10.6), (-3.9, 1.8, -5.5, 10.6),
                                (1.8, 4.7, -5.5, 4.8), (1.8, 4.7, 7.3, 10.6)):
            mesh.box((11.7, y0, z0), (12.02, y1, z1), 1)
        strut(mesh, (11.86, -3.9, -5.3), (11.86, -3.9, 10.5), .13, 2)
        strut(mesh, (11.86, 8, -5.3), (11.86, 8, 10.5), .13, 2)
        shell(mesh, rear - 1.42, rear + .30, outer + .57, outer + .31, z, 2, sides=18)
        opening(mesh, rear - 1.42, outer + .57, outer - .23, z, -1, sides=18)
    return front, z


def bazooka(mesh):
    return launcher(mesh, shield=False)


def bar(mesh):
    stock(mesh, -30, -7, dark=True)
    mesh.box((-8, -1.48, -1.2), (9, 1.48, 1.65), 1)
    loft(mesh, [(7, -.55, 1.45, 1.58), (17, -.4, 1.33, 1.34),
                (20, -.28, 1.03, .99)], 0, sides=10)
    shell(mesh, 11, 33, .78, .48, 1.02)
    shell(mesh, 31, 35, .59, .87, 1.02)
    opening(mesh, 35, .87, .43, 1.02, 1)
    straight_mag(mesh, -1.2, -6.5, 3.7, .9)
    for y in (-1, 1):
        strut(mesh, (30, y*.7, .65), (22, y*2.7, -2.73), .26, 2)
        mesh.box((21.6, y*2.7-.41, -2.95), (23, y*2.7+.41, -2.65), 1)
    rifle_bits(mesh, 31)
    return 35, 1.02


def stg44(mesh):
    stock(mesh, -31, -8, dark=False)
    mesh.box((-10, -1.38, -1.15), (10, 1.38, 1.78), 1)
    mesh.box((-12, -1.05, .75), (8, 1.05, 2.30), 2)
    mesh.box((-8, -1.46, -2.85), (4, 1.46, -1.1), 0)
    loft(mesh, [(8, .45, 1.08, .96), (17, .45, .90, .77),
                (25, .48, .67, .60)], 1, sides=10)
    shell(mesh, 16, 33, .55, .46, .48, 1, sides=12)
    shell(mesh, 32, 36, .44, .68, .48, 2, sides=12)
    opening(mesh, 36, .68, .30, .48, 1)
    # Original curved magazine, receiver fittings and iron sights.
    loft(mesh, [(0, -1.3, 1.02, .24), (1.2, -3.0, .92, .23),
                (2.0, -5.6, .78, .22), (1.4, -8.0, .62, .20)], 1, sides=8)
    strut(mesh, (-1, -1.2, -1.3), (0, -2.2, -3.2), .15, 2)
    strut(mesh, (0, -2.2, -3.2), (1.8, -1.8, -1.5), .15, 2)
    mesh.box((7.5, -.18, 1.7), (8.3, .18, 3.7), 2)
    mesh.box((24, -.25, 1.25), (25, .25, 3.5), 2)
    rifle_bits(mesh, 32)
    return 36, .48


def mp34(mesh):
    stock(mesh, -32, -8, dark=False)
    mesh.box((-10, -1.35, -1.05), (9, 1.35, 1.52), 1)
    mesh.box((-12, -1.12, .70), (5, 1.12, 2.02), 2)
    mesh.box((-8, -1.44, -2.55), (3, 1.44, -1.08), 0)
    loft(mesh, [(7, .38, 1.05, .88), (15, .38, .82, .72),
                (23, .42, .61, .54)], 1, sides=10)
    # Distinctive long perforated barrel sleeve and left-side magazine.
    shell(mesh, 12, 28, .69, .54, .42, 3, sides=12)
    for x in (14, 16, 18, 20, 22, 24, 26):
        for y in (-1, 1):
            mesh.box((x, y*.60-.04, .18), (x+.34, y*.60+.04, .66), 2)
    shell(mesh, 27, 35, .48, .41, .42, 1, sides=12)
    shell(mesh, 34, 37, .42, .65, .42, 2, sides=12)
    opening(mesh, 37, .65, .29, .42, 1)
    mesh.box((-1.5, -3.05, -4.8), (4.8, -1.65, -1.1), 1)
    mesh.box((-2.0, -3.2, -5.0), (5.3, -1.5, -4.65), 2)
    strut(mesh, (-1, -1.1, -1.2), (.2, -1.0, -3.0), .14, 2)
    strut(mesh, (.2, -1.0, -3.0), (1.8, -1.0, -1.2), .14, 2)
    mesh.box((8, -.18, 1.45), (8.8, .18, 3.2), 2)
    mesh.box((25, -.20, 1.1), (25.8, .20, 3.0), 2)
    rifle_bits(mesh, 34)
    return 37, .42


def panzerfaust_mesh(source_path, rocket_only=False):
    data = source_path.read_bytes()
    if data[:10] != b"MS3D000000":
        raise ValueError(f"Unexpected MS3D signature in {source_path}")
    version = struct.unpack_from("<i", data, 10)[0]
    if version not in (3, 4):
        raise ValueError(f"Unsupported MS3D version {version}")
    offset = 14
    vertex_count = struct.unpack_from("<H", data, offset)[0]
    offset += 2
    raw_vertices = []
    for _ in range(vertex_count):
        raw_vertices.append(struct.unpack_from("<3f", data, offset + 1))
        offset += 15
    triangle_count = struct.unpack_from("<H", data, offset)[0]
    offset += 2
    raw_triangles = []
    for _ in range(triangle_count):
        indices = struct.unpack_from("<3H", data, offset + 2)
        normals = struct.unpack_from("<9f", data, offset + 8)
        ss = struct.unpack_from("<3f", data, offset + 44)
        ts = struct.unpack_from("<3f", data, offset + 56)
        group_index = data[offset + 69]
        raw_triangles.append((indices, normals, ss, ts, group_index))
        offset += 70
    group_count = struct.unpack_from("<H", data, offset)[0]
    offset += 2
    groups = []
    for _ in range(group_count):
        name = data[offset + 1:offset + 33].split(b"\0", 1)[0].decode("ascii", "replace")
        count = struct.unpack_from("<H", data, offset + 33)[0]
        offset += 35
        triangle_ids = struct.unpack_from(f"<{count}H", data, offset) if count else ()
        offset += 2 * count
        material = struct.unpack_from("<b", data, offset)[0]
        offset += 1
        groups.append((name, triangle_ids, material))

    selected = None
    if rocket_only:
        selected = next((set(ids) for name, ids, _ in groups if name.casefold() == "rocket"), None)
        if not selected:
            raise ValueError("CC0 Panzerfaust source has no rocket group")
    included_triangles = [
        item for index, item in enumerate(raw_triangles)
        if selected is None or index in selected
    ]
    included_vertices = {vertex for indices, _, _, _, _ in included_triangles for vertex in indices}
    xyz_limits = list(zip(*(raw_vertices[index] for index in included_vertices)))
    center = tuple((min(axis) + max(axis)) / 2 for axis in xyz_limits)
    scale = 2.05
    mesh = Mesh()
    for indices, normals, ss, ts, group_index in included_triangles:
        start = len(mesh.vertices)
        for corner, vertex_index in enumerate(indices):
            x, y, z = raw_vertices[vertex_index]
            point = ((x - center[0]) * scale, (z - center[2]) * scale,
                     (y - center[1]) * scale)
            nx, ny, nz = normals[corner*3:corner*3+3]
            # Map MS3D's vertical Y axis to the game model's vertical Z axis.
            packed = pack_normal((nx, nz, ny))
            mesh.vertices.append((point, (ss[corner], 1.0 - ts[corner]), packed))
        mesh.triangles.append((start, start + 1, start + 2))
    return mesh, (max(x for (x, _, _), _, _ in mesh.vertices), 0, 0)


def pack_normal(vector):
    length = math.sqrt(sum(x*x for x in vector))
    if length < 1e-9:
        vector = (0.0, 0.0, 1.0)
    else:
        vector = tuple(x / length for x in vector)
    theta = math.atan2(vector[1], vector[0])
    phi = math.acos(max(-1.0, min(1.0, vector[2])))
    return ((round(theta * 255 / math.tau) & 255) << 8) | (round(phi * 255 / math.tau) & 255)


def surface_bytes(mesh, triangle_indices, shader, frame_offsets):
    used = sorted({vertex for tri_index in triangle_indices for vertex in mesh.triangles[tri_index]})
    local = {vertex: index for index, vertex in enumerate(used)}
    tris = b"".join(struct.pack("<3i", *(local[v] for v in mesh.triangles[index]))
                    for index in triangle_indices)
    shader_data = struct.pack("<64si", shader.encode("ascii"), 0)
    uv = b"".join(struct.pack("<2f", *mesh.vertices[index][1]) for index in used)
    xyz = bytearray()
    all_positions = []
    for dx, dy, dz in frame_offsets:
        positions = []
        for index in used:
            (x, y, z), _, packed = mesh.vertices[index]
            position = (x + dx, y + dy, z + dz)
            positions.append(position)
            xyz.extend(struct.pack("<3hH", *(round(value * 64) for value in position), packed))
        all_positions.append(positions)
    starts = (108, 108 + len(tris), 108 + len(tris) + len(shader_data),
              108 + len(tris) + len(shader_data) + len(uv))
    end = starts[3] + len(xyz)
    header = struct.pack("<4s64s10i", b"IDP3", b"mesh", 0, len(frame_offsets), 1,
                         len(used), len(triangle_indices), starts[0], starts[1],
                         starts[2], starts[3], end)
    return header + tris + shader_data + uv + xyz, all_positions, len(used)


def make_projectile(name):
    if name == "panzerfaust":
        mesh, _ = panzerfaust_mesh(SOURCE_DIR / "panzerfaust.ms3d", rocket_only=True)
        return mesh
    mesh = Mesh()
    if name == "bazooka_m1":
        return bazooka_projectile(mesh)
    raise ValueError(f"{name} has no rocket projectile")


def bazooka_projectile(mesh):
    shell(mesh, -14, 8, 1.38, 1.38, 0, 1, sides=18)
    loft(mesh, [(8, 0, 1.38, 1.38), (17, 0, .06, .06)], 0, sides=18)
    shell(mesh, -16, -13, 1.44, 1.44, 0, 2, sides=18)
    for angle in (0, math.pi/2, math.pi, 3*math.pi/2):
        ca, sa = math.cos(angle), math.sin(angle)
        points = ((-12, ca*1.2, sa*1.2), (-4, ca*3.8, sa*3.8),
                  (-1, ca*3.8, sa*3.8), (-4, ca*1.1, sa*1.1))
        mesh.face(points, (0, ca, sa), 2)
    return mesh


def write_md3(mesh, path, shader, name, tags=(), transform=None, animation=None):
    if not mesh.vertices or not mesh.triangles:
        raise ValueError(f"Refusing to write empty weapon model: {path}")
    transform = transform or (lambda point: point)
    frame_offsets = tuple(animation or ((0.0, 0.0, 0.0),))
    placed = Mesh()
    placed.vertices = [(transform(point), uv, packed)
                       for point, uv, packed in mesh.vertices]
    placed.triangles = mesh.triangles
    batches = []
    batch = []
    used = set()
    for index, tri in enumerate(placed.triangles):
        new = set(tri) - used
        if batch and len(used) + len(new) > 480:
            batches.append(batch)
            batch, used = [], set()
        batch.append(index)
        used.update(tri)
    if batch:
        batches.append(batch)

    surfaces = []
    frame_positions = [[] for _ in frame_offsets]
    for indices in batches:
        payload, positions, count = surface_bytes(placed, indices, shader, frame_offsets)
        if count > 512:
            raise ValueError(f"MD3 surface exceeds vertex limit ({count}): {path}")
        surfaces.append(payload)
        for frame, values in enumerate(positions):
            frame_positions[frame].extend(values)

    frames_data = bytearray()
    for frame_index, positions in enumerate(frame_positions):
        limits = list(zip(*positions))
        mins = tuple(min(axis) for axis in limits)
        maxs = tuple(max(axis) for axis in limits)
        radius = max(math.sqrt(sum(axis*axis for axis in point)) for point in positions)
        frames_data.extend(struct.pack("<10f16s", *mins, *maxs, 0, 0, 0, radius,
                                       f"frame{frame_index:02d}".encode("ascii")[:16]))

    tags_data = bytearray()
    identity = (1, 0, 0, 0, 1, 0, 0, 0, 1)
    for dx, dy, dz in frame_offsets:
        for tag_name, (x, y, z) in tags:
            x, y, z = transform((x, y, z))
            tags_data.extend(struct.pack("<64s12f", tag_name.encode("ascii"),
                                         x + dx, y + dy, z + dz, *identity))
    offset_frames = 108
    offset_tags = offset_frames + len(frames_data)
    offset_surfaces = offset_tags + len(tags_data)
    end = offset_surfaces + sum(map(len, surfaces))
    header = struct.pack("<4si64s9i", b"IDP3", 15, name.encode("ascii")[:64],
                         0, len(frame_offsets), len(tags), len(surfaces), 0,
                         offset_frames, offset_tags, offset_surfaces, end)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(header + frames_data + tags_data + b"".join(surfaces))
    if path.stat().st_size != end:
        raise ValueError(f"MD3 length mismatch: {path}")
    validate_md3(path)


def validate_md3(path):
    """Reject malformed generated MD3 files before they reach a client PK3."""
    data = path.read_bytes()
    header = struct.unpack_from("<4si64s9i", data)
    if header[0:2] != (b"IDP3", 15):
        raise ValueError(f"Invalid MD3 header: {path}")
    frames, tags, surfaces = header[4:7]
    frame_start, tag_start, surface_start, end = header[8:12]
    if frames < 1 or surfaces < 1 or frame_start != 108 or end != len(data):
        raise ValueError(f"Invalid MD3 counts or offsets: {path}")
    if tag_start != frame_start + frames * 56:
        raise ValueError(f"Invalid MD3 frame section: {path}")
    if surface_start != tag_start + frames * tags * 112:
        raise ValueError(f"Invalid MD3 tag section: {path}")
    offset = surface_start
    for _ in range(surfaces):
        values = struct.unpack_from("<4s64s10i", data, offset)
        if values[0] != b"IDP3" or values[3] != frames:
            raise ValueError(f"Invalid MD3 surface header: {path}")
        surface_frames, shaders, vertices, triangles = values[3:7]
        tri_offset, shader_offset, uv_offset, xyz_offset, surface_end = values[7:12]
        sections = (
            (tri_offset, triangles * 12),
            (shader_offset, shaders * 68),
            (uv_offset, vertices * 8),
            (xyz_offset, vertices * surface_frames * 8),
        )
        next_offset = 108
        for start, size in sections:
            if start != next_offset:
                raise ValueError(f"Invalid MD3 surface offsets: {path}")
            next_offset += size
        if surface_end != next_offset or offset + surface_end > len(data):
            raise ValueError(f"Invalid MD3 surface length: {path}")
        for index in range(triangles):
            triangle = struct.unpack_from("<3i", data, offset + tri_offset + index * 12)
            if not all(0 <= vertex < vertices for vertex in triangle):
                raise ValueError(f"Out-of-range MD3 triangle index: {path}")
        offset += surface_end
    if offset != len(data):
        raise ValueError(f"Trailing data or invalid MD3 surface count: {path}")


def write_tga(path, width, height, bpp, pixels):
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, width, height,
                         bpp, 40 if bpp == 32 else 32)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(header + pixels)


def make_texture(path, palette, seed, label):
    width = height = 512
    rng = random.Random(seed)
    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            material = min(3, x // (width // 4))
            base = palette[material]
            fine = rng.randrange(-8, 9)
            if material == 0:
                grain = 9 * math.sin(y * .34 + math.sin(x * .078) * 1.6) + 4 * math.sin(y * 1.1 + x * .03)
            else:
                grain = 3.5 * math.sin(x * .11) + 3.5 * math.sin(y * .15) + max(0, fine - 6) * 4
            pixels.extend(max(0, min(255, round(value + grain + fine))) for value in base[::-1])
    # Original, low-contrast unit stencil on the steel atlas tile.
    cursor_x = 128 + 8
    origin_y = 222
    scale = 2
    label = label.upper()
    for character in label:
        if character == " ":
            cursor_x += 4 * scale
            continue
        glyph = STENCIL_GLYPHS[character]
        for row, bits in enumerate(glyph):
            for column, bit in enumerate(bits):
                if bit != "1":
                    continue
                for dy in range(scale):
                    for dx in range(scale):
                        x, y = cursor_x + column*scale + dx, origin_y + row*scale + dy
                        index = 18 + (y*width + x)*3
                        pixels[index:index+3] = bytes((39, 43, 41))
        cursor_x += 4 * scale
    # Two short weathered registration bars provide a second, non-text marking.
    for y in range(origin_y + 15, origin_y + 19):
        for x in range(128 + 8, 128 + 62):
            index = 18 + (y*width + x)*3
            pixels[index:index+3] = bytes((54, 57, 48))
    write_tga(path, width, height, 24, pixels)


def make_icon(mesh, path, color=(255, 255, 255)):
    width, height, samples = 128, 32, 3
    scale = 2.65 * samples
    columns, rows = width * samples, height * samples
    coverage = bytearray(columns * rows)

    def edge(a, b, x, y):
        return (b[0] - a[0]) * (y - a[1]) - (b[1] - a[1]) * (x - a[0])

    for triangle in mesh.triangles:
        pts = [(columns/2 + mesh.vertices[i][0][0]*scale,
                rows/2 - (mesh.vertices[i][0][2] + .9)*scale) for i in triangle]
        a, b, c = pts
        area = edge(a, b, *c)
        if abs(area) < 1e-6:
            continue
        min_x = max(0, math.floor(min(p[0] for p in pts)))
        max_x = min(columns, math.ceil(max(p[0] for p in pts)))
        min_y = max(0, math.floor(min(p[1] for p in pts)))
        max_y = min(rows, math.ceil(max(p[1] for p in pts)))
        sign = 1 if area > 0 else -1
        for y in range(min_y, max_y):
            for x in range(min_x, max_x):
                if all(sign * edge(u, v, x + .5, y + .5) >= 0
                       for u, v in ((a, b), (b, c), (c, a))):
                    coverage[y * columns + x] = 1
    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            hits = sum(coverage[(y*samples + dy)*columns + x*samples + dx]
                       for dy in range(samples) for dx in range(samples))
            alpha = round(255 * hits / (samples*samples))
            pixels.extend((color[2], color[1], color[0], alpha))
    write_tga(path, width, height, 32, pixels)


def make_card(mesh, path, palette):
    width, height = 256, 64
    points = [entry[0] for entry in mesh.vertices]
    xs, ys, zs = zip(*points)
    cx, cz = (min(xs) + max(xs)) / 2, (min(zs) + max(zs)) / 2
    scale = min((width - 20) / max(1e-6, max(xs)-min(xs)),
                (height - 12) / max(1e-6, max(zs)-min(zs)))
    screen = [(width / 2 + (x-cx)*scale, height / 2 - (z-cz)*scale)
              for x, _, z in points]
    depth = [float("-inf")] * (width * height)
    pixels = bytearray(width * height * 4)
    for tri in mesh.triangles:
        i, j, k = tri
        a, b, c = screen[i], screen[j], screen[k]
        area = (b[0]-a[0])*(c[1]-a[1]) - (b[1]-a[1])*(c[0]-a[0])
        if abs(area) < 1e-6:
            continue
        n = normal(points[i], points[j], points[k])
        shade = .73 + .46 * max(0, -.3*n[0] + .48*n[1] + .82*n[2])
        mat = min(3, max(0, int(mesh.vertices[i][1][0] * 4)))
        bgr = bytes(min(255, round(v*shade)) for v in palette[mat][::-1])
        for y in range(max(0, math.floor(min(a[1],b[1],c[1]))),
                       min(height, math.ceil(max(a[1],b[1],c[1])))):
            for x in range(max(0, math.floor(min(a[0],b[0],c[0]))),
                           min(width, math.ceil(max(a[0],b[0],c[0])))):
                dx, dy = x+.5-a[0], y+.5-a[1]
                v = (dx*(c[1]-a[1])-dy*(c[0]-a[0]))/area
                w = ((b[0]-a[0])*dy-(b[1]-a[1])*dx)/area
                u = 1-v-w
                if min(u,v,w) < 0:
                    continue
                z = u*points[i][1]+v*points[j][1]+w*points[k][1]
                pos = y*width+x
                if z > depth[pos]:
                    depth[pos] = z
                    pixels[pos*4:pos*4+4] = bgr + b"\xff"
    write_tga(path, width, height, 32, pixels)


def frame_offsets(recoil):
    offsets = [(0.0, 0.0, 0.0)] * 36
    kick = (0.0, -0.25*recoil, -0.38*recoil, -0.16*recoil, -0.04*recoil, 0.0)
    for i, value in enumerate(kick):
        offsets[2+i] = (value, 0.0, 0.0)
    for i in range(6):
        t = i / 5
        offsets[8+i] = (0.0, 0.0, -4.5*math.sin(math.pi*t/2))
        offsets[14+i] = (0.0, 0.0, -4.5*math.cos(math.pi*t/2))
    for i in range(16):
        t = i / 15
        offsets[20+i] = (0.0, 1.3*math.sin(math.tau*t), -1.2*math.sin(math.tau*t))
    return offsets


def animation_config(path):
    path.parent.mkdir(parents=True, exist_ok=True)
    text = "newfmt\n" + "\n".join(ANIMATION_ROWS) + "\n"
    for row in ANIMATION_ROWS:
        start, length, fps, loop, *_ = map(int, row.split())
        if start < 0 or length < 1 or fps < 1 or start + length > 36 or not 0 <= loop <= length:
            raise ValueError(f"Invalid generated weapon animation row: {row}")
    path.write_text(text, encoding="ascii", newline="\n")


def shader_file(path, specs):
    sections = []
    for spec in specs:
        tex = spec["shader"]
        sections.extend((f"""{tex}
{{
    {{
        map {tex}.tga
        rgbGen lightingDiffuse
    }}
}}""", f"""{tex}_flash
{{
    cull disable
    {{
        clampmap {tex}_flash.tga
        blendFunc GL_SRC_ALPHA GL_ONE
        rgbGen identity
    }}
}}"""))
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n\n".join(sections) + "\n", encoding="ascii", newline="\n")


def make_flash(shader, name, md3_path):
    mesh = Mesh()
    length, radius = 10.0, 3.2
    for axis in (0, 1):
        across = (0, radius, 0) if axis == 0 else (0, 0, radius)
        points = (
            (0, -across[1], -across[2]),
            (length, -across[1], -across[2]),
            (length, across[1], across[2]),
            (0, across[1], across[2]),
        )
        start = len(mesh.vertices)
        mesh.vertices.extend((point, uv, 0) for point, uv in zip(
            points, ((0,1),(1,1),(1,0),(0,0))))
        mesh.triangles.extend(((start,start+1,start+2),(start,start+2,start+3)))
    write_md3(mesh, md3_path, shader + "_flash", name,
              animation=((0.0,0.0,0.0),))
    size = 64
    pixels = bytearray()
    for y in range(size):
        for x in range(size):
            fx, fy = (x+.5)/size, 2*(y+.5)/size-1
            shape = 1-abs(fy)/(.80-.60*fx)
            fade = max(0,min(1,(1-fx)*2.2,fx*14))
            alpha = max(0,shape)**2*fade
            glow = min(1,2.6*alpha)
            pixels.extend((round(70*glow), round(150*glow), 255, round(255*alpha)))
    write_tga(md3_path.with_suffix(".tga"), size, size, 32, pixels)


def generate_sounds(name, seed, weight, pitch, fire_length, reload_length):
    """Synthesize deterministic, original mono PCM weapon effects."""
    rng = random.Random(seed)
    sample_rate = 22050

    def save(kind, samples):
        target = SOUND_DIR / f"{name}_{kind}.wav"
        target.parent.mkdir(parents=True, exist_ok=True)
        with wave.open(str(target), "wb") as stream:
            stream.setparams((1, 2, sample_rate, 0, "NONE", "not compressed"))
            stream.writeframes(b"".join(struct.pack("<h", max(-32767, min(32767, x)))
                                        for x in samples))

    low, mid = 0.0, 0.0
    fire = []
    for i in range(round(sample_rate * fire_length)):
        t = i / sample_rate
        noise = rng.uniform(-1, 1)
        low += .032 * (noise - low)
        mid += .27 * (noise - mid)
        crack = .76 * (noise - mid) * math.exp(-t * (105 - weight * 23))
        report = weight * (mid * .75 + low * .94) * math.exp(-t * (22 - weight * 5))
        body = weight * .35 * math.sin(math.tau * (pitch*t - pitch*.9*t*t)) * math.exp(-t*47)
        env = min(1, t*3400) * max(0, 1-t/fire_length) ** 1.4
        value = (crack + report + body) * env
        fire.append(round(value * 23800))
    save("fire", fire)

    far = []
    lowpass = 0.0
    for i in range(round(sample_rate * .56)):
        t = i / sample_rate
        noise = rng.uniform(-1, 1)
        lowpass += .061 * (noise - lowpass)
        impact = lowpass * math.exp(-17*t) * weight
        echo = lowpass * math.exp(-14*max(0, t-.11)) * .34 * min(1, max(0,t-.11)*450)
        value = (.62*impact + echo) * min(1, t*2800, max(0, (.56-t)*500))
        far.append(round(value * 20500))
    save("far", far)

    contacts = ((.09,.38,1.),(.43,.64,1.3),(.77,.52,.76))
    for kind, duration, fast in (
        ("reload", reload_length, False),
        ("reload_fast", max(.28, reload_length*.68), True),
    ):
        reload_rng = random.Random(seed + (1 if fast else 0))
        reload_samples = []
        for i in range(round(sample_rate * duration)):
            t = i / sample_rate
            noise = reload_rng.uniform(-1, 1)
            value = 0.0
            for event, gain, ring in contacts:
                age = t - event * duration
                if 0 <= age < .11:
                    clink = math.sin(math.tau * (pitch*6*ring) * age)
                    value += gain * (.66*noise + .34*clink) * min(1, age*2600) * math.exp(-69*age)
            reload_samples.append(round(value * min(1, max(0,(duration-t)*500)) * 23800))
        save(kind, reload_samples)

    for kind, duration, start, gain, decay in (
        ("dry", .095, .004, .43, 107),
        ("select", .29, .045, .34, 41),
    ):
        samples = []
        for i in range(round(sample_rate*duration)):
            t = i / sample_rate
            noise = rng.uniform(-1,1)
            age = t-start
            env = min(1,max(0,age)*2600) * math.exp(-decay*max(0,age))
            value = gain * env * (.62*noise + .38*math.sin(math.tau*pitch*6*age))
            value *= min(1,t*2800,max(0,(duration-t)*500))
            samples.append(round(value*20500))
        save(kind, samples)
    if name in ("bazooka_m1", "panzerfaust"):
        fly_rng = random.Random(seed + 7)
        missile_fly = []
        air = 0.0
        duration = .78
        for i in range(round(sample_rate * duration)):
            t = i / sample_rate
            noise = fly_rng.uniform(-1, 1)
            air += .09 * (noise - air)
            sweep = 96 + 74 * min(1, t / duration)
            tone = math.sin(math.tau * (sweep*t - 18*t*t))
            envelope = min(1, t*45) * max(0, 1-t/duration) ** .42
            missile_fly.append(round((.72*air + .28*tone) * envelope * 15000))
        save("missile_fly", missile_fly)
        impact_rng = random.Random(seed + 11)
        impact, impact_far, impact_water = [], [], []
        low = 0.0
        for i in range(round(sample_rate * .62)):
            t = i / sample_rate
            noise = impact_rng.uniform(-1, 1)
            low += .12 * (noise - low)
            crack = (noise-low) * math.exp(-t*48)
            body = math.sin(math.tau*(62 + 24*weight)*t) * math.exp(-t*10)
            env = min(1, t*900) * max(0, 1-t/.62) ** 1.2
            impact.append(round((.76*crack + .82*weight*body) * env * 25000))

            far_env = math.exp(-t*6.5) * max(0, 1-t/.62)
            impact_far.append(round((.7*low + .3*math.sin(math.tau*78*t)) * far_env * 10500))

            splash_env = math.exp(-t*16) * max(0, 1-t/.62)
            bubbling = math.sin(math.tau*(31 + 16*math.sin(t*8))*t)
            impact_water.append(round((.62*low + .38*bubbling) * splash_env * 10000))
        save("impact", impact)
        save("impact_far", impact_far)
        save("impact_water", impact_water)
    return {
        "fire": f"{name}_fire.wav",
        "far": f"{name}_far.wav",
        "reload": f"{name}_reload.wav",
        "reload_fast": f"{name}_reload_fast.wav",
        "dry": f"{name}_dry.wav",
        "select": f"{name}_select.wav",
        "missile_fly": f"{name}_missile_fly.wav",
        "impact": f"{name}_impact.wav",
        "impact_far": f"{name}_impact_far.wav",
        "impact_water": f"{name}_impact_water.wav",
    }


def write_weapon_script(name, spec, sounds):
    asset_root = "models/parazit/arsenal"
    model_path = lambda key: f"{asset_root}/{spec[key]}"
    lines = [
        "weaponDef {", "    client {",
        f'        standModel "{model_path("world")}"',
        f'        pickupModel "{model_path("pickup")}"',
        f'        weaponConfig "{model_path("animation")}"',
        f'        handsModel "{spec["hands"]}"',
        f'        weaponIcon "{model_path("icon")}"',
        f'        weaponSelectedIcon "{model_path("selected_icon")}"',
        "        flashDlightColor 1.0 0.62 0.26",
        f'        flashSound "sound/parazit/arsenal/{sounds["fire"]}"',
        f'        flashEchoSound "sound/parazit/arsenal/{sounds["far"]}"',
        f'        dryFireSound "sound/parazit/arsenal/{sounds["dry"]}"',
        f'        switchSound "sound/parazit/arsenal/{sounds["select"]}"',
        f'        reloadSound "sound/parazit/arsenal/{sounds["reload"]}"',
        f'        reloadFastSound "sound/parazit/arsenal/{sounds["reload_fast"]}"',
    ]
    if spec["projectile"]:
        lines.extend((
            f'        missileModel "{model_path("projectile")}"',
            f'        missileSound "sound/parazit/arsenal/{sounds["missile_fly"]}"',
            '        missileTrailFunc "RocketTrail"',
            '        missileDlight 200',
            '        missileDlightColor 0.75 0.3 0.0',
            f'        missileImpactSound "sound/parazit/arsenal/{sounds["impact"]}"',
            f'        missileImpactFarSound "sound/parazit/arsenal/{sounds["impact_far"]}"',
            f'        missileImpactWaterSound "sound/parazit/arsenal/{sounds["impact_water"]}"',
        ))
    if name == "panzerfaust":
        lines.append('        ejectBrassFunc "PanzerFaustEjectBrass"')
    elif name not in ("bazooka_m1",):
        lines.append('        ejectBrassFunc "MachineGunEjectBrass"')
    lines.extend((
        "        firstPerson {",
        f'            model "{model_path("view")}"',
        f'            flashModel "{model_path("flash")}"',
        "        }",
        "        thirdPerson {",
        f'            model "{model_path("world")}"',
        f'            flashModel "{model_path("flash")}"',
        "        }",
        "    }",
        "}",
    ))
    target = PAK / "weapons" / spec["script"]
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text("\n".join(lines) + "\n", encoding="ascii", newline="\n")


def create_geometry(name):
    mesh = Mesh()
    if name == "bazooka_m1":
        muzzle, z = bazooka(mesh)
        return mesh, (muzzle, 0, z)
    if name == "bar":
        muzzle, z = bar(mesh)
        return mesh, (muzzle, 0, z)
    if name == "stg44":
        muzzle, z = stg44(mesh)
        return mesh, (muzzle, 0, z)
    if name == "mp34":
        muzzle, z = mp34(mesh)
        return mesh, (muzzle, 0, z)
    if name == "panzerfaust":
        mesh, flash_tag = panzerfaust_mesh(SOURCE_DIR / "panzerfaust.ms3d")
        return mesh, flash_tag
    raise KeyError(name)


def setup_output(root):
    global OUTPUT_ROOT, PAK, MODEL_DIR, SOUND_DIR, WEAPON_DIR, SHADER_DIR
    OUTPUT_ROOT = root.resolve()
    PAK = OUTPUT_ROOT / "pak"
    MODEL_DIR = PAK / "models/parazit/arsenal"
    SOUND_DIR = PAK / "sound/parazit/arsenal"
    WEAPON_DIR = PAK / "weapons"
    SHADER_DIR = PAK / "scripts"


def generate():
    for directory in (MODEL_DIR, SOUND_DIR, WEAPON_DIR, SHADER_DIR):
        directory.mkdir(parents=True, exist_ok=True)
    shader_specs = []
    profiles = {
        "bazooka_m1": ((1.6, 83, .68, 1.42), 202601, 4.5),
        "panzerfaust": ((1.8, 72, .72, 1.50), 202602, 5.0),
        "bar": ((1.05, 122, .35, 1.09), 202603, 2.1),
        "stg44": ((.92, 154, .30, .96), 202604, 1.7),
        "mp34": ((.84, 166, .26, .88), 202605, 1.6),
    }
    for name, spec in WEAPONS.items():
        mesh, flash_tag = create_geometry(name)
        if not mesh.triangles:
            raise ValueError(f"No original model geometry generated for {name}")
        model_bounds = [vertex[0] for vertex in mesh.vertices]
        min_x, max_x = min(p[0] for p in model_bounds), max(p[0] for p in model_bounds)
        if max_x - min_x < 20:
            raise ValueError(f"Weapon model dimensions are implausibly small: {name}")

        directory = spec["directory"]
        shader = f"models/parazit/arsenal/{directory}/{name}".replace("//", "/")
        shader_specs.append({"shader": shader})
        muzzle = flash_tag
        tags = (("tag_flash", muzzle), ("tag_brass", (0.2, 1.65, 1.5)),
                ("tag_weapon", (0.0, 0.0, 0.0)))

        world_path = MODEL_DIR / spec["world"]
        write_md3(mesh, world_path, shader, Path(spec["world"]).stem, tags)
        pickup_path = MODEL_DIR / spec["pickup"]
        write_md3(mesh, pickup_path, shader, Path(spec["pickup"]).stem, tags)

        scale = min(1.55, 75 / max(1, (muzzle[0] - min_x)))
        def place(point):
            x, y, z = point
            return (34 + x*scale, -7 + y*scale, 5.5 + z*scale)
        offsets = frame_offsets(profiles[name][2])
        view_path = MODEL_DIR / spec["view"]
        write_md3(mesh, view_path, shader, Path(spec["view"]).stem,
                  tags, transform=place, animation=offsets)

        if spec["projectile"]:
            projectile_mesh = make_projectile(name)
            write_md3(projectile_mesh, MODEL_DIR / spec["projectile"],
                      shader, Path(spec["projectile"]).stem, ())

        if name == "panzerfaust":
            source_texture = SOURCE_DIR / "panzerfaust_d.tga"
            target_texture = MODEL_DIR / spec["texture"]
            target_texture.parent.mkdir(parents=True, exist_ok=True)
            target_texture.write_bytes(source_texture.read_bytes())
        else:
            make_texture(MODEL_DIR / spec["texture"], MATERIALS[name],
                         profiles[name][1], name.replace("_", " "))

        make_icon(mesh, MODEL_DIR / spec["icon"])
        if spec["selected_icon"] != spec["icon"]:
            make_icon(mesh, MODEL_DIR / spec["selected_icon"], (220, 174, 87))
        make_card(mesh, MODEL_DIR / spec["card"], MATERIALS.get(name, (
            (86,76,51),(58,62,60),(110,105,78),(38,40,37))))
        animation_config(MODEL_DIR / spec["animation"])
        flash_path = MODEL_DIR / spec["flash"]
        make_flash(shader, Path(spec["flash"]).stem, flash_path)
        sounds = generate_sounds(name, profiles[name][1], *profiles[name][0])
        write_weapon_script(name, spec, sounds)
    shader_file(SHADER_DIR / "parazit_arsenal.shader", shader_specs)


def parse_arguments(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output-root", type=Path, default=ROOT,
                        help="repository or temporary root that receives pak/ assets")
    return parser.parse_args(argv)


def main(argv=None):
    args = parse_arguments(argv)
    setup_output(args.output_root)
    generate()


if __name__ == "__main__":
    main()
