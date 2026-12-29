#!/usr/bin/env python3
"""Generate the original PARAZIT AI distressed wordmark TGA.

Reconstruction of the maintainer-approved mockup (Desktop reference
80b252f4-7cad-4106-8732-b780204eaa57.png): military-stencil/modern bold
italic caps with red PA, gold RAZ, cobalt IT and ice-white AI, restrained
paint distress and a subtle drop shadow. Uses the Windows Arial Black face
as the closest reproducible reference; the generated TGA is committed so
builds on other platforms do not require that font.

Run manually on Windows after layout/color changes:
    python build-tools/generate_ai_wordmark.py
"""
from pathlib import Path
import argparse
import math
import random

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "pak/gfx/parazit/ai_wordmark.tga"
FONT_PATHS = [
    Path("C:/Windows/Fonts/ariblk.ttf"),
    Path("C:/Windows/Fonts/arialbd.ttf"),
]
W, H = 1024, 96
SS = 3
SHEAR = 0.20
HSCALE = 0.86
TRACKING = 3.0
SEED = 41001

# Segment colors sampled from the approved mockup.
RED = (242, 33, 39)
GOLD = (247, 198, 22)
BLUE = (28, 122, 240)
ICE = (240, 250, 255)
SHADOW = (4, 10, 16)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--preview", type=Path, help="optional PNG preview path")
    args = parser.parse_args()

    font_path = next((p for p in FONT_PATHS if p.exists()), None)
    if not font_path:
        raise SystemExit("Arial Black / Arial Bold font not found")
    text = "PARAZIT AI"
    font_size = 68 * SS
    font = ImageFont.truetype(str(font_path), font_size)
    advances = [font.getlength(ch) for ch in text]
    track = TRACKING * SS

    # Measure and render each nonspace glyph independently so segments can be
    # colored separately while keeping the approved kerning/tracking.
    glyphs = []
    for ch, adv in zip(text, advances):
        if ch == " ":
            glyphs.append((None, int(adv)))
            continue
        layer = Image.new("L", (int(adv) + 120, font_size * 2 + 120), 0)
        d = ImageDraw.Draw(layer)
        d.text((30, 30), ch, font=font, fill=255)
        bb = layer.getbbox()
        glyphs.append((layer.crop(bb), int(adv)))

    pad = 24
    raw_w = sum((g.width if g else adv) for g, adv in glyphs) + int(track * (len(text) - 1)) + pad * 2
    raw_h = max(g.height for g, _ in glyphs if g) + pad * 2
    word = Image.new("L", (raw_w, raw_h), 0)
    positions = []
    x = pad
    for i, (glyph, adv) in enumerate(glyphs):
        width = glyph.width if glyph else adv
        if glyph:
            y = pad + (raw_h - pad * 2 - glyph.height) // 2
            word.paste(glyph, (int(x), int(y)), glyph)
            positions.append((i, int(x), glyph.width))
        x += width + track

    ww, wh = word.size
    sheared_w = ww + int(math.ceil(SHEAR * wh)) + 2
    shear_params = (1, SHEAR, -SHEAR * (wh - 1), 0, 1, 0)
    sheared = word.transform((sheared_w, wh), Image.AFFINE, shear_params, resample=Image.BICUBIC)
    bb = sheared.getbbox()
    sheared = sheared.crop(bb)
    sheared = sheared.resize(
        (max(1, int(round(sheared.width * HSCALE))), sheared.height), Image.LANCZOS)

    target_w, target_h = W * SS, H * SS
    fit = min((target_w * 0.992) / sheared.width, (target_h * 0.92) / sheared.height)
    out_w = max(1, int(round(sheared.width * fit)))
    out_h = max(1, int(round(sheared.height * fit)))
    mask = sheared.resize((out_w, out_h), Image.LANCZOS)
    alpha_canvas = Image.new("L", (target_w, target_h), 0)
    ox = (target_w - out_w) // 2
    oy = (target_h - out_h) // 2
    alpha_canvas.paste(mask, (ox, oy))

    def glyph_mask(index, x_pos):
        single = Image.new("L", (raw_w, raw_h), 0)
        glyph, _ = glyphs[index]
        if glyph:
            y = pad + (raw_h - pad * 2 - glyph.height) // 2
            single.paste(glyph, (int(x_pos), int(y)), glyph)
        layer = single.transform((sheared_w, wh), Image.AFFINE, shear_params, resample=Image.BICUBIC)
        layer = layer.crop(bb)
        layer = layer.resize(
            (max(1, int(round(layer.width * HSCALE))), layer.height), Image.LANCZOS)
        layer = layer.resize((out_w, out_h), Image.LANCZOS)
        full = Image.new("L", (target_w, target_h), 0)
        full.paste(layer, (ox, oy))
        return full

    rgba = Image.new("RGBA", (target_w, target_h), (0, 0, 0, 0))
    colors = [RED, RED, GOLD, GOLD, GOLD, BLUE, BLUE, ICE, ICE]
    color_index = 0
    for i, x_pos, width in positions:
        glyph_alpha = glyph_mask(i, x_pos)
        layer = Image.new("RGBA", (target_w, target_h), colors[color_index] + (255,))
        layer.putalpha(glyph_alpha)
        rgba.alpha_composite(layer)
        color_index += 1

    alpha = rgba.getchannel("A")

    # Restrained deterministic paint distress: sparse pinholes, short
    # scratches, and micro-chipping only along the ink silhouette.
    rng = random.Random(SEED)
    distress = Image.new("L", (target_w, target_h), 0)
    dd = ImageDraw.Draw(distress)
    for _ in range(210):
        px = rng.randrange(target_w)
        py = rng.randrange(target_h)
        r = max(1, rng.choice([1, 1, 2, 2, 3]) * SS // 2)
        dd.ellipse((px - r, py - r, px + r, py + r), fill=rng.choice([65, 85, 110]))
    for _ in range(20):
        px = rng.randrange(target_w)
        py = rng.randrange(target_h)
        length = rng.randrange(6, 24) * SS
        dd.line((px, py, px + length, py + rng.randrange(-2, 3)),
                fill=150, width=rng.choice([1, 1, 2]))

    eroded = alpha.filter(ImageFilter.MinFilter(9))
    edges = Image.new("L", (target_w, target_h), 0)
    pa, pe, ped = alpha.load(), eroded.load(), edges.load()
    for yy in range(target_h):
        for xx in range(target_w):
            if pa[xx, yy] > pe[xx, yy]:
                ped[xx, yy] = pa[xx, yy] - pe[xx, yy]
    chip = Image.new("L", (target_w, target_h), 0)
    cd = ImageDraw.Draw(chip)
    for _ in range(140):
        px = rng.randrange(target_w)
        py = rng.randrange(target_h)
        if pa[px, py] < 16:
            continue
        r = rng.choice([1, 2, 3])
        cd.ellipse((px - r, py - r, px + r, py + r), fill=rng.choice([120, 180, 230]))

    da, ca, ea = distress.load(), chip.load(), edges.load()
    new_alpha = Image.new("L", (target_w, target_h), 0)
    na = new_alpha.load()
    for yy in range(target_h):
        for xx in range(target_w):
            value = pa[xx, yy]
            if value == 0:
                continue
            if ea[xx, yy] > 0 and ca[xx, yy] > 0:
                value = int(value * (1.0 - min(0.9, ca[xx, yy] / 255.0)))
            if da[xx, yy] > 0:
                value = int(value * (1.0 - min(0.55, da[xx, yy] / 255.0)))
            na[xx, yy] = max(0, min(255, value))
    rgba.putalpha(new_alpha)

    # Baked dark drop shadow: 2 px offset at 1x, soft edge.
    shadow_alpha = new_alpha.point(lambda v: int(v * 0.55))
    shadow = Image.new("L", (target_w, target_h), 0)
    shadow.paste(shadow_alpha, (2 * SS, 2 * SS))
    shadow = shadow.filter(ImageFilter.GaussianBlur(0.8 * SS))
    shadow_col = Image.new("RGBA", (target_w, target_h), SHADOW + (255,))
    shadow_col.putalpha(shadow)
    final = Image.new("RGBA", (target_w, target_h), (0, 0, 0, 0))
    final.alpha_composite(shadow_col)
    final.alpha_composite(rgba)

    out = final.resize((W, H), Image.LANCZOS)
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    out.save(OUTPUT)
    if args.preview:
        args.preview.parent.mkdir(parents=True, exist_ok=True)
        bg = Image.new("RGBA", (W * 3, H * 3), (27, 31, 33, 255))
        bg.alpha_composite(out.resize((W * 3, H * 3), Image.NEAREST), (0, 0))
        bg.convert("RGB").save(args.preview)
    print(f"wrote {OUTPUT} ({OUTPUT.stat().st_size} bytes) font={font_path.name}")


if __name__ == "__main__":
    main()
