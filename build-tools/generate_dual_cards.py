#!/usr/bin/env python3
"""Generate standalone PARAZIT 4.2.0 Dual Weapons Limbo card art.

Extracts the stock weapon silhouettes from ET's legacy Limbo card atlas
(gfx/limbo/weaponcard01.tga / weaponcard02.tga inside pak0.pk3) and
composes two side-by-side copies per logical dual variant, so every dual
weapon card in Limbo has its own distinct image and name. The generated
TGA files are committed under pak/gfx/parazit/dual/.
"""
import argparse
import io
import sys
import zipfile

from PIL import Image

# variant id -> (atlas, row index)
VARIANTS = {
    1: ('weaponcard01', 5, 'dual_mp40'),
    2: ('weaponcard01', 7, 'dual_thompson'),
    3: ('weaponcard01', 6, 'dual_sten'),
    4: ('weaponcard02', 5, 'dual_kar98grenade'),
    5: ('weaponcard02', 4, 'dual_carbinegrenade'),
}


def load_atlases(pak0):
    atlases = {}
    with zipfile.ZipFile(pak0) as z:
        for name in ('gfx/limbo/weaponcard01.tga', 'gfx/limbo/weaponcard02.tga'):
            with z.open(name) as f:
                data = f.read()
            key = name.rsplit('/', 1)[-1].replace('.tga', '')
            atlases[key] = Image.open(io.BytesIO(data)).convert('RGBA')
    return atlases


def make_card(atlas, row):
    row_h = atlas.height // 8
    crop = atlas.crop((0, row * row_h, atlas.width, (row + 1) * row_h))
    half = crop.resize((max(1, crop.width // 2), max(1, crop.height // 2)), Image.LANCZOS)
    card = Image.new('RGBA', (crop.width, crop.height), (0, 0, 0, 0))
    y = (card.height - half.height) // 2
    card.alpha_composite(half, (0, y))
    card.alpha_composite(half, (card.width - half.width, y))
    return card


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pak0', required=True, help='Path to stock ET pak0.pk3')
    ap.add_argument('--out', required=True, help='Output directory (pak/gfx/parazit/dual)')
    args = ap.parse_args()
    atlases = load_atlases(args.pak0)
    import os
    os.makedirs(args.out, exist_ok=True)
    for vid, (atlas_name, row, filename) in VARIANTS.items():
        card = make_card(atlases[atlas_name], row)
        out = os.path.join(args.out, filename + '.tga')
        card.save(out)
        print(f'{vid}: {out} {card.size}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
