"""Generate original two-layer PARAZIT reticles with antialiased alpha."""
from math import hypot
from pathlib import Path
from struct import pack

ROOT = Path(__file__).resolve().parents[1] / "pak"
SIZE = 64


def layers(index, x, y):
    r = hypot(x, y)
    a, b = max(abs(x), abs(y)), min(abs(x), abs(y))
    if index == 0:  # segmented ring
        return 14 < r < 16 and b > 3, r < 2
    if index == 1:  # open diamond
        return 15 < a+b < 18 and b > 2, a+b < 3
    if index == 2:  # four corner brackets
        return 13 < a < 15 and b > 6, a < 5 and b < 1
    if index == 3:  # stacked chevrons
        return abs(x) < 12 and abs(y-abs(x)-5) < 1.4, abs(x) < 8 and abs(y-abs(x)) < 1.4
    if index == 4:  # split compass
        return 9 < a < 22 and b < 1.25, 4 < r < 6
    return 17 < r < 19 and y > 0, (6 < abs(x) < 15 and abs(y) < 1) or r < 1.8


def generate():
    folder = ROOT / "gfx/parazit"
    folder.mkdir(parents=True, exist_ok=True)
    shaders = []
    for index, key in enumerate("klmnop"):
        buffers = [bytearray(), bytearray()]
        for y in range(SIZE):
            for x in range(SIZE):
                samples = [layers(index, x-32+(i+.5)/4, y-32+(j+.5)/4)
                           for i in range(4) for j in range(4)]
                for channel, data in enumerate(buffers):
                    data.extend((255, 255, 255, round(255*sum(s[channel] for s in samples)/16)))
        for suffix, data in zip(("", "_alt"), buffers):
            name = f"gfx/parazit/reticle_{key}{suffix}"
            header = pack("<BBB9xHHBB", 0, 0, 2, SIZE, SIZE, 32, 40)
            (ROOT / (name + ".tga")).write_bytes(header + data)
            shaders.append(f"""{name}
{{
    nopicmip
    nomipmaps
    {{
        clampmap {name}.tga
        blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
        rgbGen vertex
        alphaGen vertex
    }}
}}
""")
    (ROOT / "scripts/parazit_reticles.shader").write_text("\n".join(shaders), encoding="ascii", newline="\n")


if __name__ == "__main__":
    generate()
