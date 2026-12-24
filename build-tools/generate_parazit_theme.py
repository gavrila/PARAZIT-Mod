#!/usr/bin/env python3
"""Generate the original PARAZIT-Mod 3.3.0 native UI theme (TGA textures).

The theme is intentionally asset-original and deterministic: dark anthracite
military panels, black-red accents and subtle diagonal texture. It contains no
third-party artwork. Run from the repository root:
    python build-tools/generate_parazit_theme.py
"""
from pathlib import Path
import math
import shutil

try:
    import numpy as np
except ImportError:  # pragma: no cover - Pillow-only fallback
    np = None
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak" / "ui" / "prz340"
SRC_LOGO = ROOT / "pak" / "ui" / "przclean" / "logo.tga"


def save_tga(image: Image.Image, name: str) -> None:
    image.convert("RGBA").save(OUT / name, format="TGA", compression=None)


def base_field(width: int, height: int, seed: int = 1) -> Image.Image:
    if np is not None:
        yy, xx = np.mgrid[0:height, 0:width]
        # subtle vertical and diagonal anthracite gradient
        vertical = 11.0 + 8.0 * (yy / max(1, height - 1))
        diag = 3.0 * (((xx + yy * 2) % 64) / 64.0)
        noise = ((xx * 37 + yy * 57 + seed * 13) % 251) / 251.0 - 0.5
        r = np.clip(vertical + diag * 0.60 + noise * 2.0, 0, 255).astype(np.uint8)
        g = np.clip(vertical + 1.2 + diag * 0.62 + noise * 2.0, 0, 255).astype(np.uint8)
        b = np.clip(vertical + 2.8 + diag * 0.70 + noise * 2.0, 0, 255).astype(np.uint8)
        alpha = np.full((height, width), 246, dtype=np.uint8)
        return Image.fromarray(np.dstack([r, g, b, alpha]), "RGBA")
    image = Image.new("RGBA", (width, height), (13, 15, 18, 246))
    draw = ImageDraw.Draw(image)
    for y in range(height):
        shade = 11 + int(8 * y / max(1, height - 1))
        draw.line([(0, y), (width, y)], fill=(shade, shade + 2, shade + 4, 246))
    return image


def draw_frame(image: Image.Image, outer=(104, 26, 26, 255), inner=(49, 54, 60, 255)) -> None:
    draw = ImageDraw.Draw(image)
    w, h = image.size
    draw.rectangle([0, 0, w - 1, h - 1], outline=outer, width=3)
    draw.rectangle([3, 3, w - 4, h - 4], outline=inner, width=1)
    # corner brackets
    for cx, cy, sx, sy in ((6, 6, 1, 1), (w - 7, 6, -1, 1), (6, h - 7, 1, -1), (w - 7, h - 7, -1, -1)):
        draw.line([(cx, cy), (cx + sx * 34, cy)], fill=(146, 38, 38, 255), width=2)
        draw.line([(cx, cy), (cx, cy + sy * 22)], fill=(146, 38, 38, 255), width=2)


def panel(name: str, height: int, seed: int, main: bool = False) -> None:
    width = 512
    image = base_field(width, height, seed)
    draw = ImageDraw.Draw(image)
    if main:
        # dark red command bar down the left edge and a subtle footer band
        draw.rectangle([8, 8, 18, height - 9], fill=(96, 24, 24, 255))
        draw.rectangle([18, 8, 20, height - 9], fill=(34, 37, 41, 255))
        draw.rectangle([8, height - 128, width - 9, height - 9], fill=(8, 9, 11, 210))
        draw.line([(8, height - 128), (width - 9, height - 128)], fill=(92, 27, 27, 255), width=2)
    else:
        draw.rectangle([8, 8, width - 9, 12], fill=(84, 24, 24, 255))
    draw_frame(image)
    save_tga(image, name)


def header(name: str, seed: int) -> None:
    width, height = 512, 64
    if np is not None:
        xx = np.linspace(0, 1, width)[None, :]
        yy = np.linspace(0, 1, height)[:, None]
        base = 34.0 - 17.0 * xx - 5.0 * yy
        noise = (((np.arange(width)[None, :] * 17 + np.arange(height)[:, None] * 29 + seed) % 97) / 97.0 - 0.5) * 2.0
        r = np.clip(base + 4 + noise, 0, 255).astype(np.uint8)
        g = np.clip(base + 1 + noise, 0, 255).astype(np.uint8)
        b = np.clip(base + noise, 0, 255).astype(np.uint8)
        a = np.full((height, width), 250, np.uint8)
        image = Image.fromarray(np.dstack([r, g, b, a]), "RGBA")
    else:
        image = base_field(width, height, seed)
    draw = ImageDraw.Draw(image)
    draw.rectangle([0, 0, 13, height - 1], fill=(122, 28, 28, 255))
    draw.rectangle([13, 0, 15, height - 1], fill=(172, 48, 40, 255))
    draw.line([(0, height - 2), (width - 1, height - 2)], fill=(93, 28, 28, 255), width=2)
    draw.line([(16, 2), (width - 1, 2)], fill=(78, 84, 91, 190), width=1)
    draw.rectangle([0, 0, width - 1, height - 1], outline=(34, 38, 42, 255), width=2)
    save_tga(image, name)


def button(name: str, wide: bool = False) -> None:
    width, height = 512, 64
    if np is not None:
        xx = np.linspace(0, 1, width)[None, :]
        yy = np.linspace(0, 1, height)[:, None]
        v = 42.0 - 23.0 * yy + 6.0 * (1.0 - np.abs(xx - 0.5) * 2.0)
        noise = (((np.arange(width)[None, :] * 11 + np.arange(height)[:, None] * 31) % 41) / 41.0 - 0.5) * 1.5
        r = np.clip(v + noise, 0, 255).astype(np.uint8)
        g = np.clip(v + 1.5 + noise, 0, 255).astype(np.uint8)
        b = np.clip(v + 4.0 + noise, 0, 255).astype(np.uint8)
        a = np.full((height, width), 248, np.uint8)
        image = Image.fromarray(np.dstack([r, g, b, a]), "RGBA")
    else:
        image = base_field(width, height, 5)
    draw = ImageDraw.Draw(image)
    draw.rectangle([0, 0, 8, height - 1], fill=(112, 27, 27, 255))
    draw.rectangle([8, 0, 10, height - 1], fill=(152, 39, 36, 255))
    draw.rectangle([1, 1, width - 2, height - 2], outline=(67, 73, 80, 255), width=1)
    draw.line([(12, 2), (width - 3, 2)], fill=(105, 113, 122, 180), width=1)
    draw.line([(12, height - 3), (width - 3, height - 3)], fill=(14, 16, 18, 220), width=1)
    save_tga(image, name)


def accent() -> None:
    image = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    draw = ImageDraw.Draw(image)
    for x in range(64):
        shade = 70 + int(86 * (1 - abs(x - 31) / 32))
        draw.line([(x, 4), (x, 59)], fill=(shade, shade // 4, shade // 4, 255))
    draw.rectangle([2, 2, 61, 61], outline=(32, 16, 16, 220), width=2)
    save_tga(image, "accent.tga")


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    panel("panel.tga", 512, 1)
    panel("panel_main.tga", 1024, 2, main=True)
    panel("panel_dock.tga", 1024, 3, main=False)
    panel("chat_panel.tga", 512, 4)
    header("header.tga", 5)
    header("main_header.tga", 6)
    header("chat_clan_header.tga", 7)
    header("clan_header.tga", 8)
    button("button.tga")
    button("button_wide.tga", wide=True)
    accent()
    if SRC_LOGO.is_file():
        # Preserve the approved original PARAZIT logo artwork unchanged.
        shutil.copyfile(SRC_LOGO, OUT / "logo.tga")
    else:
        raise SystemExit(f"missing original logo: {SRC_LOGO}")
    print(f"Generated PARAZIT 3.3.0 UI theme in {OUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
