"""Original stylized WWII-era game props, not replicas of working demolition devices."""
import math
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/models/parazit/charges"
NAME = "models/parazit/charges"


class Mesh:
    def __init__(self):
        self.vertices = []
        self.triangles = []

    def face(self, points, normal, material, uv=None):
        start = len(self.vertices)
        if uv is None:
            uv = ((0.04, 0.04), (0.96, 0.04), (0.96, 0.96), (0.04, 0.96))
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

    def faceted(self, points, material, uv=None):
        a, b, c = points[:3]
        u = tuple(b[i] - a[i] for i in range(3))
        v = tuple(c[i] - a[i] for i in range(3))
        n = (u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0])
        length = math.sqrt(sum(x*x for x in n))
        if not length:
            raise ValueError("degenerate face")
        self.face(points, tuple(max(-1., min(1., x/length)) for x in n), material, uv)

    def tube(self, x0, x1, cy, cz, radius, bevel=False):
        # Fictional paper prop exterior in model units.
        profile = [(x0, radius), (x1, radius)]
        if bevel:
            profile = [(x0, radius * .82), (x0 + .6, radius),
                       (x1 - .6, radius), (x1, radius * .82)]
        sides = 8
        contours = [[(x, cy + r * math.cos(math.tau*i/sides),
                      cz + r * math.sin(math.tau*i/sides))
                     for i in range(sides)] for x, r in profile]
        for k, (left, right) in enumerate(zip(contours, contours[1:])):
            for i in range(sides):
                j=(i+1)%sides
                self.faceted((left[i],left[j],right[j],right[i]), 0,
                             ((.04,.04+i*.92/sides),(.04,.04+(i+1)*.92/sides),
                              (.96,.04+(i+1)*.92/sides),(.96,.04+i*.92/sides)))
        for contour, sign in ((contours[0],-1),(contours[-1],1)):
            for i in range(sides):
                pts=((contour[0][0],cy,cz),contour[i],contour[(i+1)%sides])
                if sign < 0: pts=tuple(reversed(pts))
                self.faceted(pts,2,tuple((.5+(p[1]-cy)/(radius*2.15),
                                          .5+(p[2]-cz)/(radius*2.15)) for p in pts))

    def band(self, x0, x1, contour):
        # Decorative closed band around a game mesh; no functional details.
        for i in range(len(contour)):
            y,z=contour[i]
            b,c=contour[(i+1)%len(contour)]
            self.faceted(((x0,y,z),(x0,b,c),(x1,b,c),(x1,y,z)), 1)

    def branded_sphere(self, radius, center_z):
        # Original parametric prop. Project the crest onto each hemisphere,
        # with separate UVs at the rim to keep both logos readable.
        def vertex(point, direction, uv):
            x,y,z = direction
            theta = math.atan2(y,x)
            phi = math.acos(max(-1,min(1,z/math.sqrt(x*x+y*y+z*z))))
            normal = ((round(theta*255/math.tau)&255)<<8) | round(phi*255/math.tau)
            self.vertices.append(((point[0]*radius,point[1]*radius,point[2]*radius+center_z),uv,normal))

        sides = 24
        for sign in (-1,1):
            pole = len(self.vertices)
            vertex((sign,0,0),(sign,0,0),(.5,.48))
            for ring in range(1,8):
                angle = math.pi*ring/14
                for j in range(sides):
                    a = j*math.tau/sides
                    x = sign*math.cos(angle)
                    y = sign*math.sin(angle)*math.cos(a)
                    z = math.sin(angle)*math.sin(a)
                    vertex((x,y,z),(x,y,z),(.5+sign*.445*y,.48-.445*z))
                start = len(self.vertices)-sides
                for j in range(sides):
                    u,v = start+j,start+(j+1)%sides
                    if ring == 1:
                        self.triangles.append((pole,v,u))
                    else:
                        self.triangles.extend(((u-sides,v,u),(u-sides,v-sides,v)))

        # Decorative collar and curved cord, mapped to unprinted steel.
        def trim(profile, sides):
            for k,(y,z,r,tilt) in enumerate(profile):
                start = len(self.vertices)
                for j in range(sides):
                    a = math.tau*j/sides
                    dx,dy,dz = math.cos(a),math.sin(a)*math.cos(tilt),math.sin(a)*math.sin(tilt)
                    vertex((r*dx,y+r*dy,z+r*dz),(dx,dy,dz),(.05+.032*dx,.12+.065*k+.024*dy))
                if k:
                    for j in range(sides):
                        u,v = start+j,start+(j+1)%sides
                        self.triangles.extend(((u-sides,u,v),(u-sides,v,v-sides)))
            for j in range(1,sides-1):
                self.triangles.append((start,start+j+1,start+j))
        trim([(0,.96,.20,0),(0,1.02,.21,0),(0,1.09,.16,0),(0,1.10,.10,0)],12)
        trim([(0,1.08,.063,0),(-.02,1.21,.06,.42),(-.13,1.32,.058,1.15),
              (-.27,1.34,.056,1.63),(-.45,1.29,.055,1.92),(-.63,1.22,.056,1.77),
              (-.79,1.21,.055,1.37),(-.96,1.29,.054,1.07),(-1.07,1.37,.05,.97)],8)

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


# Original bitmap lettering. No imported photos, logos, typefaces or packaging art.
GLYPHS = {"P": ("11110","10001","10001","11110","10000","10000","10000"),
          "R": ("11110","10001","10001","11110","10100","10010","10001"),
          "Z": ("11111","00001","00010","00100","01000","10000","11111"),
          "A": ("01110","10001","10001","11111","10001","10001","10001"),
          "D": ("11110","10001","10001","10001","10001","10001","11110"),
          "E": ("11111","10000","10000","11110","10000","10000","11111"),
          "M": ("10001","11011","10101","10101","10001","10001","10001"),
          "O": ("01110","10001","10001","10001","10001","10001","01110"),
          " ": ("00000",)*7}


def texture(name, palette, weave=False, metal=False):
    tile = 128
    width, height = tile*4, tile
    pixels = bytearray()
    for y in range(height):
        for x in range(width):
            m, u = divmod(x,tile)
            red,green,blue = palette[m]
            grain = ((x*37 + y*71 + x*y*13) % 19) - 9
            mottling = (((u//5)*31+(y//7)*47+(u//5)*(y//7)*17)%17)-8
            thread = (3 if u%4==0 else -2)+(4 if y%3==0 else -2) if weave and m in (0,1) else 0
            # Distressed seam edges, folded paper creases and darkened corners.
            edge = min(u,y,tile-1-u,tile-1-y)
            shade = grain + mottling + thread - max(0, 10-edge)*2
            if m==1 and (u in (9,10,117,118) or y in (9,10,117,118)):
                shade += 22 if (u+y)%9<6 else -10
            if not weave and m==0:
                shade += 8 if u in (6,7,118,119) else (-8 if y%33==0 else 0)
            if metal:
                # Broad oxidation, hammered steel, dark panel edges and bright
                # worn corners, plus cosmetic rivets painted into the atlas.
                # Smooth deterministic mottling rather than checkerboard
                # blocks; combine coarse oxidation with fine steel grain.
                def hash_noise(a,b):
                    return ((a*101+b*173+a*b*19)%37)-18
                gx,gy=u/18,y/19
                ix,iy=math.floor(gx),math.floor(gy)
                fx,fy=gx-ix,gy-iy
                broad=(hash_noise(ix,iy)*(1-fx)+hash_noise(ix+1,iy)*fx)*(1-fy)
                broad+=(hash_noise(ix,iy+1)*(1-fx)+hash_noise(ix+1,iy+1)*fx)*fy
                shade=grain*.55+broad-max(0,7-edge)*2
                shade+=5*math.sin(y*.19+u*.04)
                if m in (0,1,3):
                    if edge < 3: shade -= 38
                    elif edge < 6: shade += 24
                    for rx,ry in ((12,12),(115,12),(12,115),(115,115)):
                        d=(u-rx)**2+(y-ry)**2
                        if d<=49:
                            shade += -35 if d>=36 else (65 if u+y<rx+ry else 15)
                    if (u+3*y)%53==0 and (u//7+y//11)%3==0: shade+=28
                if m==2 and edge<5: shade += 12
            pixels.extend(max(0,min(255,round(v+shade))) for v in (blue,green,red))
    # Top emblem: understated original stencil on distressed cloth/paper.
    def put(tile_index,x,y,rgb):
        if 0<=x<tile and 0<=y<tile:
            off=(y*width+tile_index*tile+x)*3
            pixels[off:off+3]=bytes(rgb[::-1])
    def stencil(tile_index, text, y, scale, rgb):
        start=(tile-(len(text)*6-1)*scale)//2
        for i,ch in enumerate(text):
            for row,pattern in enumerate(GLYPHS[ch]):
                for col,on in enumerate(pattern):
                    if on=='1':
                        for dy in range(scale):
                            for dx in range(scale):
                                px=start+(i*6+col)*scale+dx;py=y+row*scale+dy
                                if (px*7+py*13)%43: put(tile_index,px,py,rgb)
    stencil(3,"PRZ",35,4,(208,187,145))
    if not metal:
        stencil(3,"DEMO",76,2,(197,174,130))
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, width, height, 24, 32)
    (OUT / f"{name}.tga").write_bytes(header + pixels)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    # Stable filenames retain compatibility with existing archived cvar values.
    brown=Mesh()
    for cy,cz in ((-2.0,2.1),(2.0,2.1),(-2.0,5.9),(2.0,5.9)):
        brown.tube(-8.1+(.25 if cy>0 else 0),8.1,cy,cz,2.15)
    outline=((-3.25,0), (3.25,0),(4.33,1.3),(4.33,6.65),
             (3.15,8.15),(-3.15,8.15),(-4.33,6.65),(-4.33,1.3))
    for x in (-5.1,3.8):
        brown.band(x,x+1.6,outline)
    brown.write("canvas")
    texture("canvas",[(135,95,58),(70,55,36),(105,76,45),(104,77,49)],True)
    red=Mesh()
    for cy,cz in ((-2.15,2.2),(2.15,2.2),(0,5.95)):
        red.tube(-8.4+(.4 if cz>3 else 0),8.4,cy,cz,2.2,True)
    outline=((-3.2,0),(3.2,0),(4.45,1.6),(4.15,4),
             (1.5,8.15),(-1.5,8.15),(-4.15,4),(-4.45,1.6))
    for x in (-5.4,3.8):
        red.band(x,x+1.65,outline)
    red.write("waxed")
    texture("waxed",[(125,58,43),(58,48,37),(110,70,44),(122,67,48)])

    # Same original metallic skin and silhouette on both team variants.
    # A larger projectile and a compact held form preserve existing animations.
    for name,radius,z in (("bomb_world",8.8,0),("bomb_held",5.55,0),
                          ("bomb_pickup",8.8,8.8)):
        mesh=Mesh()
        mesh.branded_sphere(radius,z)
        mesh.write(name,skin="bomb_metal")
    bomb_icon()
    wick_mesh()
    wick_texture()
    smoke_texture()


def bomb_icon():
    # Original inventory silhouette with transparency, generated without photos.
    size=64
    pixels=bytearray()
    for y in range(size):
        for x in range(size):
            nx=(x-31.5)/26
            ny=(y-31.5)/26
            r2=nx*nx+ny*ny
            if r2>1:
                pixels.extend((0,0,0,0))
                continue
            z=math.sqrt(max(0,1-r2))
            light=max(0, -.38*nx-.43*ny+.81*z)
            shade=int(76+100*light)
            if abs(ny)<.09 or abs(nx)<.035 or abs(abs(nx)-.5)<.027:
                shade=int(shade*.62)
            if r2>.91: shade=210
            pixels.extend((shade-8,shade,shade,255))
    icons=ROOT/"pak/icons"
    icons.mkdir(parents=True,exist_ok=True)
    header=struct.pack("<BBBHHBHHHHBB",0,0,2,0,0,0,0,0,size,size,32,0x28)
    (icons/"parazit_bomb.tga").write_bytes(header+pixels)


def wick_mesh():
    """Original cloth-wrapped bottle mouth with a ragged twisted wick."""
    mesh = Mesh()
    sides = 12
    rings = [(0.0, 1.32), (0.35, 1.56), (1.15, 1.50), (1.68, 1.34)]
    wrap_height = 1.68
    for (z0, r0), (z1, r1) in zip(rings, rings[1:]):
        for i in range(sides):
            a0, a1 = math.tau * i / sides, math.tau * (i + 1) / sides
            p0 = (r0 * math.cos(a0), r0 * math.sin(a0), z0)
            p1 = (r0 * math.cos(a1), r0 * math.sin(a1), z0)
            p2 = (r1 * math.cos(a1), r1 * math.sin(a1), z1)
            p3 = (r1 * math.cos(a0), r1 * math.sin(a0), z1)
            u0, u1 = i / sides, (i + 1) / sides
            v0, v1 = (z0 / wrap_height) * 0.7, (z1 / wrap_height) * 0.7
            mesh.faceted((p0, p1, p2, p3), 0,
                         ((u0, v0), (u1, v0), (u1, v1), (u0, v1)))
    # Top cloth disc closes the former visible cap.
    top_z, top_r = 1.70, 1.36
    center = (0.0, 0.0, top_z + 0.07)
    for i in range(sides):
        a0, a1 = math.tau * i / sides, math.tau * (i + 1) / sides
        p1 = (top_r * math.cos(a0), top_r * math.sin(a0), top_z)
        p2 = (top_r * math.cos(a1), top_r * math.sin(a1), top_z)
        mesh.faceted((center, p1, p2), 0,
                     ((0.5, 0.5),
                      (0.5 + 0.44 * math.cos(a0), 0.5 + 0.44 * math.sin(a0)),
                      (0.5 + 0.44 * math.cos(a1), 0.5 + 0.44 * math.sin(a1))))
    # Twisted cloth strip extending above the wrap.
    segments = 5
    for k in range(segments):
        t0, t1 = k / segments, (k + 1) / segments
        z0, z1 = 1.73 + 1.50 * t0, 1.73 + 1.50 * t1
        w0, w1 = 0.66 * (1.0 - 0.55 * t0), 0.66 * (1.0 - 0.55 * t1)
        a0, a1 = k * 0.9, (k + 1) * 0.9
        cx0, cy0 = 0.10 * math.sin(k * 1.7), 0.10 * math.cos(k * 1.3)
        cx1, cy1 = 0.10 * math.sin((k + 1) * 1.7), 0.10 * math.cos((k + 1) * 1.3)
        dx0, dy0 = math.cos(a0), math.sin(a0)
        dx1, dy1 = math.cos(a1), math.sin(a1)
        p0 = (cx0 - w0 * dx0, cy0 - w0 * dy0, z0)
        p1 = (cx0 + w0 * dx0, cy0 + w0 * dy0, z0)
        p2 = (cx1 + w1 * dx1, cy1 + w1 * dy1, z1)
        p3 = (cx1 - w1 * dx1, cy1 - w1 * dy1, z1)
        u0, u1 = 0.12, 0.88
        v0, v1 = 0.72 + 0.26 * t0, 0.72 + 0.26 * t1
        mesh.faceted((p0, p1, p2, p3), 0,
                     ((u0, v0), (u1, v0), (u1, v1), (u0, v1)))
        # Cross ribbon keeps the cloth visible from either viewing side.
        q0 = (cx0 - w0 * dy0 * 0.55, cy0 + w0 * dx0 * 0.55, z0)
        q1 = (cx0 + w0 * dy0 * 0.55, cy0 - w0 * dx0 * 0.55, z0)
        q2 = (cx1 + w1 * dy1 * 0.55, cy1 - w1 * dx1 * 0.55, z1)
        q3 = (cx1 - w1 * dy1 * 0.55, cy1 + w1 * dx1 * 0.55, z1)
        mesh.faceted((q0, q1, q2, q3), 0,
                     ((u0, v0), (u1, v0), (u1, v1), (u0, v1)))
    mesh.write("molotov_wick", skin="molotov_wick")


def write_tga(name, width, height, pixels, bpp, descriptor):
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0,
                         width, height, bpp, descriptor)
    (OUT / f"{name}.tga").write_bytes(header + pixels)


def wick_texture():
    size = 64
    pixels = bytearray()
    for y in range(size):
        for x in range(size):
            weave = ((x // 2) % 4) * 8 + ((y // 3) % 5) * 6
            grain = ((x * 37 + y * 71 + x * y * 13) % 21) - 10
            edge = min(x, y, size - 1 - x, size - 1 - y)
            burn = max(0, (24 - y) * 4) if x > 18 and x < 46 else 0
            shade = grain + weave - max(0, 7 - edge) * 4 - burn
            r = max(0, min(255, 176 + shade))
            g = max(0, min(255, 142 + shade))
            b = max(0, min(255, 96 + shade))
            pixels.extend((b, g, r))
    write_tga("molotov_wick", size, size, pixels, 24, 0x20)


def smoke_texture():
    size = 32
    pixels = bytearray()
    for y in range(size):
        for x in range(size):
            dx, dy = (x - 15.5) / 15.5, (y - 15.5) / 15.5
            d = math.sqrt(dx * dx + dy * dy)
            alpha = max(0.0, 1.0 - d)
            alpha = alpha * alpha * (3.0 - 2.0 * alpha)
            alpha_byte = int(255 * alpha * 0.82)
            center = int(210 + 30 * (1.0 - d))
            pixels.extend((center, center, center, alpha_byte))
    write_tga("molotov_smoke", size, size, pixels, 32, 0x28)


if __name__ == "__main__":
    main()
