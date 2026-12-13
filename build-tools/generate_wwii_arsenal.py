"""Build original game-only MD3 models, skins, icons and audio for the WWII arsenal."""
import math
import random
import struct
import wave

from generate_charge_variants import Mesh, ROOT

MODEL_DIR = ROOT / "pak/models/parazit/arsenal"
SOUND_DIR = ROOT / "pak/sound/parazit/arsenal"
WEAPON_DIR = ROOT / "pak/weapons"
ASSET_NAMES = ("bazooka_m1", "panzerschreck")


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


def write_icon(mesh, name):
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
    (MODEL_DIR / f"{name}_icon.tga").write_bytes(header + pixels)




def shell(mesh, x0, x1, radius0, radius1, z, material=1, sides=14):
    loft(mesh, [(x0, z, radius0, radius0), (x1, z, radius1, radius1)], material, caps=False, sides=sides)


def opening(mesh, x, outer, inner, z, facing, material=2, sides=14):
    for i in range(sides):
        angles = [math.tau * j / sides for j in (i, i + 1)]
        quad = tuple((x, radius * math.cos(angle), z + radius * math.sin(angle))
                     for radius, angle in ((outer, angles[0]), (outer, angles[1]),
                                           (inner, angles[1]), (inner, angles[0])))
        mesh.face(quad if facing > 0 else quad[::-1], (facing, 0, 0), material)


def strut(mesh, start, end, width, material):
    dx, dy, dz = (b - a for a, b in zip(start, end))
    side = (0, 1, 0) if abs(dy) < abs(dx) + abs(dz) else (1, 0, 0)
    axis = (dx, dy, dz)
    mid = tuple(a + b for a, b in zip(start, side))
    lift = normal(start, end, mid)
    across = normal((0, 0, 0), lift, axis)
    rings = [tuple(tuple(v + width * (i * a + j * b) for v, a, b in zip(point, across, lift))
                   for i, j in ((-1, -1), (1, -1), (1, 1), (-1, 1))) for point in (start, end)]
    for i in range(4):
        j = (i + 1) % 4
        points = (rings[0][i], rings[0][j], rings[1][j], rings[1][i])
        mesh.face(points, normal(*points[:3]), material)
    for points in (rings[0][::-1], rings[1]):
        mesh.face(points, normal(*points[:3]), material)


def launcher(mesh, shield):
    z=.7
    rear, front = (-32,33) if shield else (-33,34)
    outer = 1.92 if shield else 1.48
    shell(mesh,rear,front,outer,outer,z,sides=20)
    for position,facing in ((rear,-1),(front,1)):
        opening(mesh,position,outer,outer-.29,z,facing,sides=20)
        shell(mesh,position- facing*2.8,position,outer-.29,outer-.29,z,3,sides=20)
    for x in (rear+1.1, -11, 5, front-2.3):
        shell(mesh,x,x+.65,outer+.19,outer+.19,z,2,sides=20)
    mesh.box((-17,-.8,-3.56),(-6,.8,-.52),0)
    strut(mesh,(-3,0,-.66),(-5,0,-5.27),.72,0)
    strut(mesh,(5,0,-.66),(4,0,-3.81),.57,0)
    mesh.box((-2,-1.16,-2.2),(3,1.16,-.95),2)
    strut(mesh,(-1,-.35,-1.85),(1,-.35,-3.2),.15,2)
    strut(mesh,(1,-.35,-3.2),(2.3,-.35,-1.85),.15,2)
    if shield:
        # The angled shield panels leave the small sight window visibly recessed.
        for y0,y1,z0,z1 in ((4.7,8.0,-5.5,10.6),(-3.9,1.8,-5.5,10.6),
                             (1.8,4.7,-5.5,4.8),(1.8,4.7,7.3,10.6)):
            mesh.box((11.7,y0,z0),(12.02,y1,z1),1)
        strut(mesh,(11.86,-3.9,-5.3),(11.86,-3.9,10.5),.13,2)
        strut(mesh,(11.86,8,-5.3),(11.86,8,10.5),.13,2)
        shell(mesh,rear-1.42,rear+.30,outer+.57,outer+.31,z,2,sides=20)
        opening(mesh,rear-1.42,outer+.57,outer-.23,z,-1,sides=20)
    else:
        mesh.box((-.25,-2,1.44),(.5,-1.18,4.7),2)
        mesh.box((24,-1.72,1.52),(25,-1.14,3.43),2)
        strut(mesh,(-18,-1.51,-.42),(10,-1.51,-.42),.11,3)
    return front,z


def launcher_gloves(name, place):
    mesh = Mesh()
    # Sleeve cuffs and gloves remain separate from the launcher and its skin.
    loft(mesh, [(-26, -8.7, 2.7, 2.5), (-16, -6.3, 2.15, 2.05),
                (-10, -5.3, 1.65, 1.55), (-8.3, -5.0, 1.6, 1.48)], 1, sides=12)
    loft(mesh, [(-10, -5.1, 1.68, 1.56), (-8.3, -5.0, 1.7, 1.54)], 2, sides=12)
    loft(mesh, [(-9, -5.05, 1.54, 1.38), (-6.5, -4.7, 1.58, 1.44),
                (-3.95, -4.0, 1.13, 1.16)], 0, sides=12)
    for i in range(3):
        x = -6.0 + .62 * i
        strut(mesh, (x, -.8, -4.7), (x + .16, -.56, -3.48), .25, 2)

    # The forward hand enters beneath the tube, clear of the sight and shield.
    strut(mesh, (-13, 6.7, -13.6), (5.0, 2.35, -7.0), 1.43, 1)
    strut(mesh, (3.4, 2.8, -7.6), (6.0, 2.2, -6.7), 1.50, 2)
    strut(mesh, (5.2, 2.42, -7.0), (6.8, 1.35, -5.15), 1.17, 0)
    for i in range(3):
        x = 5.85 + .61 * i
        strut(mesh, (x, 1.52, -5.36), (x + .33, .64, -4.15), .29, 2)
    model(mesh, f"{name}_gloves", "launcher_gloves", (), place)


def launcher_projectile(name):
    mesh = Mesh()
    # Cosmetic silhouettes in game units. Both models point along positive X.
    broad = name == "panzerschreck"
    radius = 1.65 if broad else 1.25
    loft(mesh, [(-7, 0, .34, .34), (2, 0, .34, .34), (3.4, 0, radius, radius),
                (7, 0, radius, radius), (10.4 if broad else 11.6, 0, .08, .08)],
         1, caps=True, sides=18)
    shell(mesh, 3.8, 4.2, radius + .035, radius + .035, 0, 0, 18)
    for angle in range(0, 360, 90):
        theta = math.radians(angle)
        y, z = math.cos(theta), math.sin(theta)
        reach = 1.58 if broad else 1.1
        strut(mesh, (-6.6, y * reach, z * reach), (-3.0, y * .32, z * .32), .14, 2)
    if broad:
        shell(mesh, -7.0, -6.55, 1.69, 1.69, 0, 2, 18)
        opening(mesh, -7.0, 1.69, 1.52, 0, -1, 2, 18)
    model(mesh, f"{name}_projectile", name, ())


def surface(mesh, shader, triangles, index, use_material_tiles):
    used = sorted({point for triangle in triangles for point in triangle})
    local = {point: i for i, point in enumerate(used)}
    vertices = [mesh.vertices[point] for point in used]
    tris = b"".join(struct.pack("<3i", *(local[v] for v in triangle)) for triangle in triangles)
    skin = struct.pack("<64si", shader.encode(), 0)
    uv = bytearray()
    for (x, y, z), (u, v), packed_normal in vertices:
        if not use_material_tiles:
            uv.extend(struct.pack("<2f", u, v))
            continue
        material = int(u * 4)
        azimuth = (packed_normal >> 8) * math.tau / 255
        polar = (packed_normal & 255) * math.tau / 255
        nx, ny, nz = abs(math.cos(azimuth) * math.sin(polar)), abs(math.sin(azimuth) * math.sin(polar)), abs(math.cos(polar))
        if nx > max(ny, nz):
            along, across = y * 0.075 + 0.5, z * 0.045 + 0.5
        else:
            along, across = x * 0.010 + 0.5, (y if nz > ny else z) * 0.045 + 0.5
        # Stay inside the material tile for mipmapped filtering.
        local_u = 0.035 + 0.93 * max(0, min(1, along))
        local_v = max(0.035, min(0.965, across))
        uv.extend(struct.pack("<2f", (material + local_u) / 4, local_v))
    points = b"".join(struct.pack("<3hH", *(round(x*64) for x in xyz), n)
                      for xyz, _, n in vertices)
    offsets = (108,108+len(tris),108+len(tris)+len(skin),108+len(tris)+len(skin)+len(uv))
    return (struct.pack("<4s64s10i", b"IDP3", f"detail{index}".encode(),0,1,1,len(vertices),
                        len(triangles),*offsets,offsets[-1]+len(points)) + tris+skin+uv+points)


def model(mesh, name, skin, tags, transform=lambda xyz: xyz, use_material_tiles=True):
    placed = Mesh()
    placed.vertices = [(transform(xyz), uv, n) for xyz, uv, n in mesh.vertices]
    placed.triangles = mesh.triangles
    xyz = [v for v, _, _ in placed.vertices]
    limits = list(zip(*xyz))
    radius = math.sqrt(max(sum(axis*axis for axis in point) for point in xyz))
    frame = struct.pack("<10f16s", *map(min,limits), *map(max,limits), 0,0,0,radius,b"rest")
    tags = b"".join(struct.pack("<64s12f",tag.encode(),*transform(pos),1,0,0,0,1,0,0,0,1)
                    for tag,pos in tags)
    sections = [surface(placed, f"models/parazit/arsenal/{skin}", placed.triangles[i:i+166], i, use_material_tiles)
                for i in range(0,len(placed.triangles),166)]
    offset = 108+len(frame)+len(tags)
    header = struct.pack("<4si64s9i",b"IDP3",15,name.encode(),0,1,len(tags)//112,len(sections),0,
                         108,108+len(frame),offset,offset+sum(map(len,sections)))
    (MODEL_DIR / f"{name}.md3").write_bytes(header+frame+tags+b"".join(sections))


def write_tga(path,w,h,bpp,data):
    path.write_bytes(struct.pack("<BBBHHBHHHHBB",0,0,2,0,0,0,0,0,w,h,bpp,40 if bpp==32 else 32)+data)


def texture(name, palette, seed):
    width,height=512,512
    randomizer=random.Random(seed)
    pixels=bytearray()
    for y in range(height):
        for x in range(width):
            material=x//128
            base=palette[material]
            fine = randomizer.randrange(-4, 5)
            if material == 0:
                grain = y * 0.19 + math.sin(x * 0.038 + y * 0.015) * 1.8
                pattern = 12 * math.sin(grain) + 4 * math.sin(3.1 * grain) + fine
            else:
                patina = math.sin(x * 0.071 + y * 0.033) * math.cos(y * 0.067)
                streak = math.sin(y * 1.7 + math.sin(x * 0.052))
                pattern = 7 * patina + 2.5 * streak + fine
                if material == 2 and randomizer.randrange(76) == 0:
                    pattern += 14
            pixels.extend(max(0, min(255, round(value + pattern))) for value in base[::-1])
    write_tga(MODEL_DIR/f"{name}.tga",width,height,24,pixels)


def icon(name, mesh):
    # The original silhouette rasterizer also supplies antialiasing and alpha padding.
    extent = max(abs(x) for (x,_,_),_,_ in mesh.vertices)
    height = max(abs(z) for (_,_,z),_,_ in mesh.vertices)
    factor = min(21.3/extent, 4.75/height)
    proxy=Mesh()
    proxy.vertices=[((x*factor,y*factor,z*factor),uv,n) for (x,y,z),uv,n in mesh.vertices]
    proxy.triangles=mesh.triangles
    write_icon(proxy, name)


def weapon_card(name, mesh):
    """Render a side profile in the dark metal and wood tones of the Limbo cards."""
    palette = ((49, 39, 30), (38, 36, 33), (61, 56, 48), (28, 27, 25))
    width, height = 256, 64
    points = [point for point, _, _ in mesh.vertices]
    xs, ys, zs = zip(*points)
    cx = (min(xs) + max(xs)) / 2
    cz = (min(zs) + max(zs)) / 2
    scale = min((width - 20) / (max(xs) - min(xs)),
                (height - 12) / (max(zs) - min(zs)))
    screen = [(width / 2 + (x - cx) * scale, height / 2 - (z - cz) * scale)
              for x, _, z in points]
    depth = [float("-inf")] * (width * height)
    pixels = bytearray(width * height * 4)
    for i, j, k in mesh.triangles:
        ax, ay = screen[i]
        bx, by = screen[j]
        cx, cy = screen[k]
        area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax)
        if abs(area) < 1e-6:
            continue
        nx, ny, nz = normal(points[i], points[j], points[k])
        shade = 0.73 + 0.46 * max(0, -0.3 * nx + 0.48 * ny + 0.82 * nz)
        material = int(mesh.vertices[i][1][0] * 4)
        bgr = bytes(min(255, round(channel * shade)) for channel in reversed(palette[material]))
        for y in range(math.floor(min(ay, by, cy)), math.ceil(max(ay, by, cy))):
            for x in range(math.floor(min(ax, bx, cx)), math.ceil(max(ax, bx, cx))):
                dx, dy = x + 0.5 - ax, y + 0.5 - ay
                v = (dx * (cy - ay) - dy * (cx - ax)) / area
                w = ((bx - ax) * dy - (by - ay) * dx) / area
                u = 1 - v - w
                if min(u, v, w) < 0:
                    continue
                z = u * ys[i] + v * ys[j] + w * ys[k]
                offset = y * width + x
                if z > depth[offset]:
                    depth[offset] = z
                    pixels[4 * offset:4 * offset + 4] = bgr + b"\xff"
    write_tga(MODEL_DIR / f"{name}_card.tga", width, height, 32, pixels)


def sound(name, seed, weight, pitch, length, reload_length):
    randomizer=random.Random(seed)
    rate=22050
    automatic = False
    if automatic:
        reload_length = AUTOMATIC_RELOAD_MS[name] / 1000
    contacts = ((.12,.33,1.),(.27,.44,.82),(.67,.37,1.08),(.81,.66,1.26),(.91,.42,.71)) if automatic else (
        (.09,.38,1.),(.43,.64,1.3),(.77,.52,.76))
    for kind,duration in (("fire",length),("reload",reload_length)):
        data=bytearray()
        low,mid=0.,0.
        for i in range(round(rate*duration)):
            t=i/rate
            noise=randomizer.uniform(-1,1)
            low+=.032*(noise-low)
            mid+=.27*(noise-mid)
            if kind=="fire":
                crack=.76*(noise-mid)*math.exp(-t*(105-weight*23))
                report=weight*(mid*.75+low*.94)*math.exp(-t*(22-weight*5))
                body=weight*.35*math.sin(math.tau*(pitch*t-pitch*.9*t*t))*math.exp(-t*47)
                horizon=min(t*3400,1)*max(0,1-t/duration)**1.4
                value=(crack+report+body)*horizon
            else:
                value=0.
                for event,gain,ring in contacts:
                    age=t-event*duration
                    if 0<=age<.097:
                        clink=math.sin(math.tau*(pitch*6*ring)*age)
                        value+=gain*(.66*noise+.34*clink)*min(1,age*2600)*math.exp(-69*age)
            value*=min(1,max(0,(duration-t)*500))
            data.extend(struct.pack("<h",max(-32767,min(32767,round(value*23800)))))
        with wave.open(str(SOUND_DIR/f"{name}_{kind}.wav"),"wb") as target:
            target.setparams((1,2,rate,0,"NONE","not compressed"))
            target.writeframes(data)




def auxiliary_audio(name, seed, weight, pitch):
    randomizer = random.Random(seed)
    rate = 22050
    for kind, length in (("far", .56), ("dry", .095), ("select", .29),
                         ("mag_out", .19), ("mag_in", .21)):
        data = bytearray()
        low = 0.0
        for i in range(round(rate*length)):
            t = i/rate
            noise = randomizer.uniform(-1, 1)
            low += .061*(noise-low)
            if kind == "far":
                impact = low * math.exp(-17*t) * weight
                echo = low * math.exp(-14*max(0,t-.11)) * .34 * min(1,max(0,t-.11)*450)
                value = .62*impact + echo
            else:
                start, gain, decay = {
                    "dry": (.004, .43, 107), "select": (.045, .34, 41),
                    "mag_out": (.018, .43, 59), "mag_in": (.037, .58, 65),
                }[kind]
                age = t - start
                env = min(1,max(0,age)*2600) * math.exp(-decay*max(0,age))
                value = gain * env * (.62*noise + .38*math.sin(math.tau*pitch*6*age))
            value *= min(1,t*2800,max(0,(length-t)*500))
            data.extend(struct.pack("<h", max(-32767,min(32767,round(value*20500)))))
        with wave.open(str(SOUND_DIR/f"{name}_{kind}.wav"),"wb") as target:
            target.setparams((1,2,rate,0,"NONE","not compressed"))
            target.writeframes(data)


def animations(name):
    tag_count = 3
    reload_fps = 14
    reload_frames = 24
    sequences = (
        ("idle", 8, 12, 8), ("idle", 8, 12, 8), ("fire", 5, 24, 0), ("fire", 5, 24, 0),
        ("fire", 6, 24, 0), ("lower", 6, 24, 0), ("raise", 6, 24, 0),
        ("reload", reload_frames, reload_fps, 0), ("reload", 18, 14, 0), ("reload", 20, 14, 0),
        ("lower", 5, 24, 0), ("raise", 5, 24, 0), ("lower", 6, 24, 0),
        ("idle", 1, 24, 0),
    ) + (("idle", 1, 24, 0),) * 10
    state_count = sum(count for _, count, _, _ in sequences)
    tags = bytearray()
    cfg = ["newfmt"]
    for phase, count, fps, loop in sequences:
        start = len(tags) // (tag_count * 112)
        cfg.append(f"{start} {count} {fps} {loop} 0 0 0")
        for frame in range(count):
            progress = frame / max(1, count - 1)
            arc = math.sin(math.pi * progress)
            dip = travel = tilt = 0.0
            if phase == "idle":
                dip = .28 * math.sin(math.tau * frame/count)
            elif phase == "fire":
                travel = -2.3 * arc
                tilt = .10 * arc
            elif phase in ("lower", "raise"):
                fraction = progress if phase == "lower" else 1 - progress
                dip = -12.0 * fraction
                tilt = -.24 * fraction
            elif phase == "reload":
                dip = -6.2 * arc
                tilt = -.19 * arc
            c, s = math.cos(tilt), math.sin(tilt)
            axis = (c, 0, s, 0, 1, 0, -s, 0, c)
            for tag, x, y, z, offset in (
                ("tag_weapon", 3.25, -3.08, -14.47, 0),
                ("tag_flash", 69.5, -9.0, -6.9, 0),
                ("tag_brass", 30.0, -6.2, -7.3, 0),
            ):
                tags.extend(struct.pack("<64s12f",tag.encode(),x+travel,y,z+dip+offset,*axis))
    frame = struct.pack("<10f16s",-2,-2,-2,2,2,2,0,0,0,4,b"hand") * state_count
    tag_offset = 108 + len(frame)
    end = tag_offset + len(tags)
    header = struct.pack("<4si64s9i",b"IDP3",15,f"{name}_hands".encode(),0,state_count,tag_count,0,0,
                         108,tag_offset,end,end)
    (MODEL_DIR/f"{name}_hands.md3").write_bytes(header + frame + tags)
    (MODEL_DIR/f"{name}_anim.cfg").write_text("\n".join(cfg)+"\n",encoding="ascii",newline="\n")


def launcher_flash(name, wide):
    mesh = Mesh()
    radius = 4.0 if wide else 3.2
    length = 11.0 if wide else 9.0
    for axis in (0, 1):
        yz = lambda offset: (offset if axis == 0 else 0, offset if axis == 1 else 0)
        points = ((0, *yz(-radius)), (length, *yz(-radius)),
                  (length, *yz(radius)), (0, *yz(radius)))
        first = len(mesh.vertices)
        coords = ((0, 1), (1, 1), (1, 0), (0, 0))
        mesh.vertices.extend((point, uv, 0) for point, uv in zip(points, coords))
        mesh.triangles.extend(((first, first + 1, first + 2), (first, first + 2, first + 3)))
    flash = f"{name}_flash"
    model(mesh, flash, flash, (), use_material_tiles=False)

    size = 64
    pixels = bytearray()
    for y in range(size):
        for x in range(size):
            fx, fy = (x + .5) / size, 2 * (y + .5) / size - 1
            shape = 1 - abs(fy) / (.80 - .60 * fx)
            fade = max(0, min(1, (1 - fx) * 2.2, fx * 14))
            a = max(0, shape) ** 2 * fade
            glow = min(1, 2.6 * a)
            pixels.extend((round(150 * glow), round(75 + 166 * glow), 255, round(255 * a)))
    write_tga(MODEL_DIR / f"{flash}.tga", size, size, 32, pixels)


def weapon_file(name):
    model_path="models/parazit/arsenal"
    audio_path="sound/parazit/arsenal"
    (WEAPON_DIR/f"{name}.weap").write_text(f'''weaponDef {{
    client {{
        standModel "{model_path}/{name}.md3"
        pickupModel "{model_path}/{name}.md3"
        weaponConfig "{model_path}/{name}_anim.cfg"
        handsModel "{model_path}/{name}_hands.md3"
        weaponIcon "{model_path}/{name}_icon.tga"
        weaponSelectedIcon "{model_path}/{name}_icon.tga"
        flashDlightColor 1.0 0.62 0.26
        flashSound "{audio_path}/{name}_fire.wav"
        flashEchoSound "{audio_path}/{name}_far.wav"
        dryFireSound "{audio_path}/{name}_dry.wav"
        switchSound "{audio_path}/{name}_select.wav"
        reloadSound "{audio_path}/{name}_reload.wav"
        reloadFastSound "{audio_path}/{name}_reload.wav"
        missileModel "{model_path}/{name}_projectile.md3"
        missileTrailFunc "RocketTrail"
        firstPerson {{
            model "{model_path}/{name}_view.md3"
            flashModel "{model_path}/{name}_flash.md3"
            weaponLink {{
                part 0 {{
                    tag "tag_weapon"
                    model "{model_path}/{name}_gloves.md3"
                }}
            }}
        }}
        thirdPerson {{
            model "{model_path}/{name}.md3"
            flashModel "{model_path}/{name}_flash.md3"
        }}
    }}
}}
''',encoding="ascii",newline="\n")



def shaders():
    shader_root = ROOT / "pak/scripts"
    shader_root.mkdir(parents=True, exist_ok=True)
    sections = []
    for name in ASSET_NAMES:
        texture_path = f"models/parazit/arsenal/{name}"
        sections.append(f"""{texture_path}
{{
    {{
        map {texture_path}.tga
        rgbGen lightingDiffuse
    }}
}}""")
        sections.append(f"""{texture_path}_flash
{{
    cull disable
    {{
        clampmap {texture_path}_flash.tga
        blendFunc GL_SRC_ALPHA GL_ONE
        rgbGen identity
    }}
}}""")
    sections.append("""models/parazit/arsenal/launcher_gloves
{
    {
        map models/parazit/arsenal/launcher_gloves.tga
        rgbGen lightingDiffuse
    }
}""")
    (shader_root / "parazit_arsenal.shader").write_text("\n\n".join(sections)+"\n",
                                                        encoding="ascii",newline="\n")


def main():
    for path in (MODEL_DIR,SOUND_DIR,WEAPON_DIR):
        path.mkdir(parents=True,exist_ok=True)
    profiles = (
        (False, ((95, 74, 45), (66, 73, 53), (83, 88, 66), (32, 34, 29)), (1.6, 83, .68, 1.42), 1),
        (True, ((98, 74, 44), (79, 83, 60), (106, 105, 78), (42, 45, 35)), (1.72, 71, .75, 1.56), 6),
    )
    for name, (shield, palette, audio, i) in zip(ASSET_NAMES, profiles):
        mesh=Mesh()
        muzzle,z=launcher(mesh, shield)
        tags=(("tag_flash",(muzzle,0,z)),("tag_brass",(.2,1.65,1.5)))
        model(mesh,name,name,tags)
        min_x=min(v[0][0] for v in mesh.vertices)
        scale=min(1.55,75/(muzzle-min_x))
        def place(point):
            x,y,z=point
            return (34+x*scale,-7+y*scale,5.5+z*scale)
        model(mesh, f"{name}_view", name, tags, place)
        texture(name,palette,1944+i)
        icon(name,mesh)
        weapon_card(name, mesh)
        sound(name,194400+i,*audio)
        auxiliary_audio(name,194500+i,audio[0],audio[1])
        animations(name)
        weapon_file(name)
        launcher_gloves(name, place)
        launcher_projectile(name)
        launcher_flash(name, shield)
    texture("launcher_gloves", ((51, 41, 31), (70, 67, 55), (48, 45, 37), (37, 34, 30)), 194411)
    shaders()


if __name__=="__main__":
    main()
