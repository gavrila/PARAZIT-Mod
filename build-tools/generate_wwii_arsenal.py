"""Build original game-only MD3 models, skins, icons and audio for the WWII arsenal."""
import math
import random
import struct
import wave

from generate_carbine_model import carbine_mesh, loft, normal, write_icon
from generate_charge_variants import Mesh, ROOT

MODEL_DIR = ROOT / "pak/models/parazit/arsenal"
SOUND_DIR = ROOT / "pak/sound/parazit/arsenal"
WEAPON_DIR = ROOT / "pak/weapons"
ASSET_NAMES = ("bar_m1918a2", "bazooka_m1", "enfield_no4t", "dp27",
               "mp38", "mp41", "panzerschreck", "beretta_m38a")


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


def stock(mesh, rear, front, dark=False):
    loft(mesh, [(rear, -1.65, 1.4, 2.85), (rear + 5, -1.25, 1.36, 2.5),
                (-10, -1.0, 1.02, 1.35), (-6, -0.5, 1.33, 1.55),
                (front, -0.20, 1.36, 1.48)], 3 if dark else 0, sides=10)
    loft(mesh, [(rear - .42, -1.65, 1.4, 2.85), (rear, -1.65, 1.42, 2.87)],
         2, sides=10)


def straight_mag(mesh, x, bottom, width=2.2, depth=.78):
    mesh.box((x, -depth, bottom), (x + width, depth, -.65), 1)
    mesh.box((x - .10, -depth - .06, bottom - .22), (x + width + .10, depth + .06, bottom + .12), 2)
    for sign in (-1, 1):
        for offset in (.3, width - .42):
            y = sign * depth
            mesh.box((x + offset, y - .045, bottom + .3), (x + offset + .13, y + .045, -1.1), 2)


def rifle_bits(mesh, x):
    mesh.box((x - .7, -.7, 1.05), (x + .6, .7, 1.9), 2)
    mesh.box((x - .18, -.12, 1.85), (x + .18, .12, 2.32), 1)
    strut(mesh, (-6, 0, -1.2), (-5.8, 0, -2.95), .17, 2)
    strut(mesh, (-5.8, 0, -2.95), (-2.4, 0, -2.95), .17, 2)
    strut(mesh, (-2.4, 0, -2.95), (-2.1, 0, -1.05), .17, 2)


def bar(mesh, magazine=None):
    stock(mesh, -30, -7, dark=True)
    mesh.box((-8, -1.48, -1.2), (9, 1.48, 1.65), 1)
    loft(mesh, [(7, -.55, 1.45, 1.58), (17, -.4, 1.33, 1.34), (20, -.28, 1.03, .99)], 0, sides=10)
    shell(mesh, 11, 33, .78, .48, 1.02)
    shell(mesh, 31, 35, .59, .87, 1.02)
    opening(mesh, 35, .87, .43, 1.02, 1)
    straight_mag(magazine if magazine is not None else mesh, -1.2, -6.5, 3.7, .9)
    for y in (-1, 1):
        strut(mesh, (30, y*.7, .65), (22, y*2.7, -2.73), .26, 2)
        mesh.box((21.6, y*2.7-.41, -2.95), (23, y*2.7+.41, -2.65), 1)
    rifle_bits(mesh, 31)
    return 35, 1.02


def enfield(mesh):
    stock(mesh, -32, 24)
    mesh.box((-7, -1.37, -1.14), (9, 1.37, 1.66), 1)
    loft(mesh, [(6, .58, 1.17, .87), (18, .56, 1.02, .83), (24, .56, .93, .69)], 0, sides=10)
    shell(mesh, 7, 33, .63, .48, .85)
    opening(mesh, 33, .48, .29, .85, 1)
    straight_mag(mesh, -1.8, -3.72, 3.25, .79)
    mesh.box((-24, -.25, .15), (-13, 1.38, 2.45), 0)
    for x in (-4, 5):
        mesh.box((x, -.62, 1.6), (x + 1.2, .62, 3.7), 2)
    shell(mesh, -10, -7.5, 1.24, .88, 4.0)
    shell(mesh, -7.5, 8, .88, .89, 4.0)
    shell(mesh, 8, 13, .89, 1.38, 4.0)
    for x, radius, sign in ((-10, 1.24, -1), (13, 1.38, 1)):
        opening(mesh, x, radius, radius*.78, 4, sign)
        opening(mesh, x - sign*.10, radius*.80, .001, 4, sign, 3)
    strut(mesh, (-4, 1.05, 1.02), (-3.35, 2.65, .12), .25, 2)
    rifle_bits(mesh, 30)
    return 33, .85


def dp(mesh, magazine=None):
    stock(mesh, -31, -8)
    mesh.box((-9, -1.6, -1.0), (11, 1.6, 2.03), 1)
    shell(mesh, 9, 29, 1.29, .74, .83)
    shell(mesh, 27, 35, .66, 1.21, .83)
    opening(mesh, 35, 1.21, .55, .83, 1)
    for x in (11, 13, 15, 17, 19, 21):
        shell(mesh, x, x + .44, 1.38, 1.38, .83, 2)
    # Pan magazine viewed from above, with a raised center and rolled rim.
    pan = magazine if magazine is not None else mesh
    for i in range(24):
        a,b = (j*math.tau/24 for j in (i,i+1))
        for inner, outer, z0, z1, material in ((.05,5.9,2.1,2.1,1),(5.9,5.9,2.1,3.37,1),(5.9,5.54,3.37,3.63,2),
                                                 (5.54,1.12,3.63,3.74,1),(1.12,.2,3.74,4.0,2)):
            quad=tuple((1+rad*math.cos(theta),rad*math.sin(theta),z)
                       for rad,theta,z in ((inner,a,z0),(inner,b,z0),(outer,b,z1),(outer,a,z1)))
            pan.face(quad, normal(*quad[:3]), material)
    for sign in (-1,1):
        strut(mesh, (22, sign*.85, .3), (20, sign*5.7, -7.6), .32, 1)
        mesh.box((19.18, sign*5.7-.52,-8), (21.04,sign*5.7+.52,-7.55),2)
    rifle_bits(mesh, 29)
    return 35,.83


def smg(mesh, style, magazine=None):
    metal_stock = style == "mp38"
    rear = -25 if metal_stock else -28
    muzzle = 21 if style != "beretta" else 24
    if metal_stock:
        for y in (-.96,.96):
            strut(mesh, (rear,y,-2.62),(-8,y,-.55),.20,1)
        strut(mesh, (rear,0,-4.15),(rear,0,.7),.36,2)
        strut(mesh, (rear,-1.03,-1.7),(rear,1.03,-1.7),.24,1)
        loft(mesh,[(-10,-.58,1.07,1.18),(9,-.45,1.05,.95)],3,sides=8)
        strut(mesh,(-8.1,0,-.8),(-9.45,0,-5),.64,3)
    else:
        stock(mesh,rear,8)
    shell(mesh,-12,9,1.21,1.06,1.08,sides=12)
    mesh.box((-11,-.93,-.9),(9,.93,.56),1)
    shell(mesh,8,muzzle,.86,.46,1.08)
    if style == "beretta":
        shell(mesh,9,20,1.03,.96,1.08,1)
        for x in (10,12,14,16,18):
            for y in (-1,1):
                mesh.box((x,y*.972-.04,.88),(x+.76,y*.972+.04,1.16),3)
        shell(mesh,22,24,.75,.66,1.08,2)
        opening(mesh,24,.66,.35,1.08,1)
    else:
        shell(mesh,19,21,.63,.63,1.08,2)
        opening(mesh,21,.63,.36,1.08,1)
    straight_mag(magazine if magazine is not None else mesh,2.4 if style=="beretta" else 3.2,-7.1 if metal_stock else -6.8,2,.66)
    for x in (-10,-8,-6,-4,-2,0,2):
        mesh.box((x,-1.19,1.46),(x+.73,-1.06,1.56),2)
    mesh.box((-1.4,-1.67,.76),(-.49,-1.02,1.09),2)
    rifle_bits(mesh,muzzle-2.5)
    return muzzle,1.08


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


def surface(mesh, shader, triangles, index):
    used = sorted({point for triangle in triangles for point in triangle})
    local = {point: i for i, point in enumerate(used)}
    vertices = [mesh.vertices[point] for point in used]
    tris = b"".join(struct.pack("<3i", *(local[v] for v in triangle)) for triangle in triangles)
    skin = struct.pack("<64si", shader.encode(), 0)
    uv = bytearray()
    for (x, y, z), (u, _), packed_normal in vertices:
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


def model(mesh, name, skin, tags, transform=lambda xyz: xyz):
    placed = Mesh()
    placed.vertices = [(transform(xyz), uv, n) for xyz, uv, n in mesh.vertices]
    placed.triangles = mesh.triangles
    xyz = [v for v, _, _ in placed.vertices]
    limits = list(zip(*xyz))
    radius = math.sqrt(max(sum(axis*axis for axis in point) for point in xyz))
    frame = struct.pack("<10f16s", *map(min,limits), *map(max,limits), 0,0,0,radius,b"rest")
    tags = b"".join(struct.pack("<64s12f",tag.encode(),*transform(pos),1,0,0,0,1,0,0,0,1)
                    for tag,pos in tags)
    sections = [surface(placed, f"models/parazit/arsenal/{skin}", placed.triangles[i:i+166], i)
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


def weapon_card(name, mesh, palette):
    """Render a shaded side profile for Limbo while retaining the HUD silhouette."""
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
    automatic = name in AUTOMATIC_RELOAD_MS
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


AUTOMATIC_RELOAD_MS = {"bar_m1918a2": 2600, "dp27": 3600, "mp38": 2300,
                       "mp41": 2200, "beretta_m38a": 2500}


def animations(name, is_launcher):
    magazine = name in AUTOMATIC_RELOAD_MS
    tag_count = 6 if magazine else 5
    reload_fps = 16 if magazine else 14
    reload_frames = round(AUTOMATIC_RELOAD_MS[name] * reload_fps / 1000) if magazine else 24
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
            dip = travel = tilt = support = 0.0
            if phase == "idle":
                dip = .28 * math.sin(math.tau * frame/count)
            elif phase == "fire":
                travel = -(2.3 if is_launcher else 1.55) * arc
                tilt = .10 * arc
            elif phase in ("lower", "raise"):
                fraction = progress if phase == "lower" else 1 - progress
                dip = -12.0 * fraction
                tilt = -.24 * fraction
            elif phase == "reload":
                dip = -6.2 * arc
                tilt = -.19 * arc
                support = -4.7 * arc
            c, s = math.cos(tilt), math.sin(tilt)
            if magazine:
                mag_x, mag_y, mag_z = 3.25 + travel, -3.08, -14.47 + dip
                if phase == "reload":
                    # The pan lifts clear of its top mount. Box magazines move down.
                    mag_x -= 4.5 * arc
                    mag_y -= 2.8 * arc
                    mag_z += (10.0 if name == "dp27" else -11.0) * arc
                tags.extend(struct.pack("<64s12f", b"tag_magazine", mag_x, mag_y, mag_z,
                                        c, 0, s, 0, 1, 0, -s, 0, c))
            axis = (c, 0, s, 0, 1, 0, -s, 0, c)
            for tag, x, y, z, offset in (
                ("tag_weapon", 3.25, -3.08, -14.47, 0),
                ("tag_barrel3", 2.34, -8.33, -2.38, 0),
                ("tag_barrel5", 25.42, -7.48, -12.94, support),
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


def weapon_file(name, is_launcher):
    model_path="models/parazit/arsenal"
    audio_path="sound/parazit/arsenal"
    stock_path="models/multiplayer/m1_garand"
    links = ""
    if name in AUTOMATIC_RELOAD_MS:
        links = f"""
            weaponLink {{
                part 0 {{
                    tag "tag_magazine"
                    model "{model_path}/{name}_view_magazine.md3"
                }}
            }}"""
    sound_stem = "carbine" if name == "m1_carbine" else name
    brass = "" if is_launcher else '        ejectBrassFunc "MachineGunEjectBrass"\n'
    projectile = (f'        missileModel "{model_path}/{name}_projectile.md3"\n'
                  '        missileTrailFunc "RocketTrail"\n') if is_launcher else ""
    (WEAPON_DIR/f"{name}.weap").write_text(f'''weaponDef {{
    client {{
        standModel "{model_path}/{name}.md3"
        pickupModel "{model_path}/{name}.md3"
        weaponConfig "{model_path}/{name}_anim.cfg"
        handsModel "{model_path}/{name}_hands.md3"
        weaponIcon "{model_path}/{name}_icon.tga"
        weaponSelectedIcon "{model_path}/{name}_icon.tga"
        flashDlightColor 1.0 0.62 0.26
        flashSound "{audio_path}/{sound_stem}_fire.wav"
        flashEchoSound "{audio_path}/{sound_stem}_far.wav"
        dryFireSound "{audio_path}/{sound_stem}_dry.wav"
        switchSound "{audio_path}/{sound_stem}_select.wav"
        reloadSound "{audio_path}/{sound_stem}_reload.wav"
        reloadFastSound "{audio_path}/{sound_stem}_reload.wav"
{brass}{projectile}        firstPerson {{
            model "{model_path}/{name}_view.md3"
            flashModel "{stock_path}/v_m1_garand_flash.mdc"{links}
        }}
        thirdPerson {{
            model "{model_path}/{name}.md3"
            flashModel "{stock_path}/m1_garand_3rd_flash.mdc"
        }}
    }}
}}
''',encoding="ascii",newline="\n")



def accessories(name):
    if name in ("bazooka_m1", "panzerschreck"):
        return
    mesh = Mesh()
    if name == "dp27":
        for i in range(24):
            a, b = (j * math.tau / 24 for j in (i, i + 1))
            for r0, r1, z0, z1 in ((5.9, 5.9, 0, 1.27), (5.9, 5.54, 1.27, 1.53),
                                    (5.54, 1.12, 1.53, 1.64), (1.12, .04, 1.64, 1.90)):
                quad = tuple((rad * math.cos(angle), rad * math.sin(angle), z)
                             for rad, angle, z in ((r0, a, z0), (r0, b, z0),
                                                    (r1, b, z1), (r1, a, z1)))
                mesh.face(quad, normal(*quad[:3]), 1)
    else:
        span, width, thickness = {
            "bar_m1918a2": (5.85, 3.7, .9), "enfield_no4t": (3.07, 3.25, .79),
            "mp38": (6.45, 2, .66), "mp41": (6.15, 2, .66),
            "beretta_m38a": (6.15, 2, .66), "m1_carbine": (3.2, 2.25, .7),
        }[name]
        straight_mag(mesh, -width/2, -span, width, thickness)
    model(mesh, f"{name}_magazine", name, ())
    if name == "enfield_no4t":
        scope = Mesh()
        for x0,x1,r0,r1 in ((-10,-7.5,1.24,.88),(-7.5,8,.88,.89),(8,13,.89,1.38)):
            shell(scope,x0,x1,r0,r1,0)
        for x,radius,sign in ((-10,1.24,-1),(13,1.38,1)):
            opening(scope,x,radius,radius*.78,0,sign)
            opening(scope,x-sign*.10,radius*.80,.001,0,sign,3)
        model(scope,"enfield_no4t_scope",name,())


def shaders():
    shader_root = ROOT / "pak/scripts"
    shader_root.mkdir(parents=True, exist_ok=True)
    sections = []
    for name in (*ASSET_NAMES, "m1_carbine"):
        texture_path = f"models/parazit/arsenal/{name}"
        sections.append(f"""{texture_path}
{{
    {{
        map {texture_path}.tga
        rgbGen lightingDiffuse
    }}
}}""")
    (shader_root / "parazit_arsenal.shader").write_text("\n\n".join(sections)+"\n",
                                                        encoding="ascii",newline="\n")


def main():
    for path in (MODEL_DIR,SOUND_DIR,WEAPON_DIR):
        path.mkdir(parents=True,exist_ok=True)
    recipes=(
        (bar, ((104,67,43),(48,49,43),(69,68,60),(51,48,38)), (1.05,122,.35,1.09)),
        (lambda m:launcher(m,False),((95,74,45),(66,73,53),(83,88,66),(32,34,29)),(1.6,83,.68,1.42)),
        (enfield,((102,65,41),(43,47,46),(72,76,71),(39,56,55)),(1.16,108,.42,1.12)),
        (dp,((112,74,49),(39,45,43),(65,70,64),(48,44,37)),(1.24,101,.44,1.24)),
        (lambda m, magazine=None:smg(m,"mp38",magazine),((89,61,42),(40,47,45),(65,68,65),(56,44,35)),(.78,166,.26,.88)),
        (lambda m, magazine=None:smg(m,"mp41",magazine),((108,69,46),(46,50,45),(70,74,66),(58,48,38)),(.84,154,.29,.94)),
        (lambda m:launcher(m,True),((98,74,44),(79,83,60),(106,105,78),(42,45,35)),(1.72,71,.75,1.56)),
        (lambda m, magazine=None:smg(m,"beretta",magazine),((111,71,45),(45,45,42),(73,71,62),(42,41,38)),(.88,146,.30,1.02)),
    )
    for i,(name,(shape,palette,audio)) in enumerate(zip(ASSET_NAMES,recipes)):
        mesh=Mesh()
        muzzle,z=shape(mesh)
        is_launcher=name in ("bazooka_m1","panzerschreck")
        tags=(("tag_flash",(muzzle,0,z)),("tag_brass",(.2,1.65,1.5)))
        model(mesh,name,name,tags)
        min_x=min(v[0][0] for v in mesh.vertices)
        scale=min(1.55,75/(muzzle-min_x))
        def place(point):
            x,y,z=point
            return (34+x*scale,-7+y*scale,5.5+z*scale)
        if name in AUTOMATIC_RELOAD_MS:
            view, magazine = Mesh(), Mesh()
            shape(view, magazine)
            model(view,f"{name}_view",name,tags,place)
            model(magazine,f"{name}_view_magazine",name,(),place)
        else:
            model(mesh,f"{name}_view",name,tags,place)
        texture(name,palette,1944+i)
        icon(name,mesh)
        weapon_card(name, mesh, palette)
        sound(name,194400+i,*audio)
        auxiliary_audio(name,194500+i,audio[0],audio[1])
        animations(name,is_launcher)
        weapon_file(name,is_launcher)
        accessories(name)
        if is_launcher:
            launcher_projectile(name)
    weapon_card("m1_carbine", carbine_mesh(), ((98, 65, 41), (50, 53, 49), (76, 80, 72), (57, 57, 48)))
    auxiliary_audio("carbine",194509,.75,170)
    animations("m1_carbine",False)
    weapon_file("m1_carbine",False)
    accessories("m1_carbine")
    shaders()


if __name__=="__main__":
    main()
