"""Build the PARAZIT-Mod 4.2.0 release banner from real in-game captures.

The banner is a promotional composite (not gameplay evidence by itself): the
small panels are authentic ET Legacy 2.86.2 captures stored alongside it in
docs/images/4.2.0/ and the PARAZIT-Clan emblem from docs/images/4.0.0/.
"""
from __future__ import annotations

from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
IMG = ROOT / "docs" / "images" / "4.2.0"
LOGO = ROOT / "docs" / "images" / "4.0.0" / "parazit-logo.png"
OUT = IMG / "promo-banner.png"

W, H = 1600, 900
RED = (215, 51, 63)
GOLD = (242, 177, 52)
BLUE = (47, 127, 216)
DARK = (10, 13, 19)
TEXT = (233, 238, 245)
MUTED = (152, 167, 186)
FONT_DIR = Path("C:/Windows/Fonts")


def font(name: str, size: int) -> ImageFont.FreeTypeFont:
    for candidate in (name, "segoeuib.ttf", "arialbd.ttf"):
        path = FONT_DIR / candidate
        if path.exists():
            return ImageFont.truetype(str(path), size)
    return ImageFont.load_default()


def gradient() -> Image.Image:
    img = Image.new("RGB", (W, H), DARK)
    px = img.load()
    for y in range(H):
        for x in range(W):
            # Dark military base with red/blue edge glow.
            nx, ny = x / W, y / H
            red_glow = max(0.0, 1.0 - ((nx - 0.02) / 0.55) ** 2 - ((ny - 0.12) / 0.75) ** 2)
            blue_glow = max(0.0, 1.0 - ((nx - 1.0) / 0.5) ** 2 - ((ny - 0.55) / 0.8) ** 2)
            gold_glow = max(0.0, 1.0 - ((nx - 0.5) / 0.8) ** 2 - ((ny - 1.05) / 0.32) ** 2)
            r = 9 + int(85 * red_glow + 8 * blue_glow + 35 * gold_glow)
            g = 12 + int(18 * red_glow + 35 * blue_glow + 25 * gold_glow)
            b = 19 + int(22 * red_glow + 72 * blue_glow + 9 * gold_glow)
            px[x, y] = (min(255, r), min(255, g), min(255, b))
    return img


def fit_panel(path: Path, size: tuple[int, int]) -> Image.Image:
    im = Image.open(path).convert("RGB")
    tw, th = size
    scale = min(tw / im.width, th / im.height)
    new = im.resize((int(im.width * scale), int(im.height * scale)), Image.LANCZOS)
    canvas = Image.new("RGB", size, (4, 6, 10))
    canvas.paste(new, ((tw - new.width) // 2, (th - new.height) // 2))
    return canvas


def main() -> None:
    img = gradient().convert("RGBA")
    draw = ImageDraw.Draw(img)
    # Subtle diagonal military hazard stripes / scan lines.
    overlay = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    od = ImageDraw.Draw(overlay)
    for x in range(-H, W, 46):
        od.line([(x, 0), (x + H, H)], fill=(255, 255, 255, 8), width=2)
    for y in range(0, H, 4):
        od.line([(0, y), (W, y)], fill=(0, 0, 0, 18), width=1)
    img = Image.alpha_composite(img, overlay)
    draw = ImageDraw.Draw(img)

    # Top accent bar: PARAZIT red / yellow / blue.
    draw.rectangle([0, 0, W // 3, 9], fill=RED)
    draw.rectangle([W // 3, 0, 2 * W // 3, 9], fill=GOLD)
    draw.rectangle([2 * W // 3, 0, W, 9], fill=BLUE)

    # Emblem and title block.
    if LOGO.exists():
        logo = Image.open(LOGO).convert("RGBA").resize((132, 132), Image.LANCZOS)
        img.alpha_composite(logo, (44, 36))
        draw = ImageDraw.Draw(img)
    draw.text((196, 34), "PARAZIT-MOD 4.2.0", font=font("bahnschrift.ttf", 78), fill=TEXT)
    # Red underline highlight and gold subtitle.
    draw.rectangle([200, 128, 800, 135], fill=RED)
    draw.text((200, 143), "ADVANCED GAMEPLAY & COMPETITIVE EXPERIENCE", font=font("bahnschrift.ttf", 34), fill=GOLD)
    draw.text((202, 190), "PARAZIT-CLAN  //  WOLFENSTEIN: ENEMY TERRITORY  //  ET LEGACY 2.86.2  //  22 NEW SYSTEMS",
              font=font("segoeuib.ttf", 15), fill=MUTED)

    # Systems list panel.
    panel = (44, 224, 812, 832)
    draw.rounded_rectangle(panel, radius=14, fill=(9, 13, 20, 224), outline=(52, 68, 90, 255), width=2)
    draw.rectangle([44, 224, 812, 232], fill=GOLD)
    draw.text((66, 244), "22 FEATURE SYSTEMS", font=font("bahnschrift.ttf", 24), fill=GOLD)
    systems = [
        "Play of the Game", "Kill Cam 3.0", "Weapon Mastery", "Class Mastery",
        "Advanced Crash Protection", "Network Optimization 2.0", "Advanced Suppression",
        "Advanced Medic System", "Cinematic Spectator", "Match Timeline", "Prestige System",
        "Player Titles", "Daily Login Rewards", "Damage Direction Indicator",
        "Advanced Scoreboard", "Weapon Statistics HUD", "Personal Match Report",
        "Server Performance Monitor", "Live Web Statistics 2.0", "Dynamic Battlefield",
        "Interactive HUD Editor", "Advanced Crosshair Editor",
    ]
    for idx, name in enumerate(systems):
        col = idx // 11
        row = idx % 11
        x = 66 + col * 374
        y = 290 + row * 48
        badge_color = (RED, GOLD, BLUE)[idx % 3]
        draw.rounded_rectangle([x, y, x + 38, y + 30], radius=6, fill=badge_color)
        num = f"{idx + 1:02d}"
        nf = font("bahnschrift.ttf", 18)
        nb = draw.textbbox((0, 0), num, font=nf)
        draw.text((x + 19 - (nb[2] - nb[0]) / 2, y + 14 - (nb[3] - nb[1]) / 2 - 1), num, font=nf, fill=(10, 13, 19))
        draw.text((x + 50, y + 3), name, font=font("segoeuib.ttf", 18), fill=TEXT)

    # Real in-game capture collage (2 x 3).
    shots = [
        ("real-420-play-of-the-game.png", "PLAY OF THE GAME"),
        ("real-420-kill-cam-3.png", "KILL CAM 3.0"),
        ("real-420-hud-editor.png", "HUD EDITOR"),
        ("real-420-crosshair-editor.png", "CROSSHAIR EDITOR"),
        ("real-420-scoreboard-teamwork.png", "ADVANCED SCOREBOARD"),
        ("real-420-dynamic-battlefield.png", "DYNAMIC BATTLEFIELD"),
    ]
    sx0, sy0 = 838, 224
    pw, ph = 356, 183
    gap = 14
    for i, (fname, label) in enumerate(shots):
        col = i % 2
        row = i // 2
        x = sx0 + col * (pw + gap)
        y = sy0 + row * (ph + 18 + gap)
        draw.rounded_rectangle([x - 3, y - 3, x + pw + 3, y + ph + 3], radius=9, fill=(8, 12, 18), outline=(GOLD if i in (0, 1) else (75, 105, 145)), width=3)
        panel_img = fit_panel(IMG / fname, (pw, ph))
        img.paste(panel_img, (x, y))
        # Label strip.
        draw.rectangle([x, y + ph - 24, x + pw, y + ph], fill=(4, 7, 11, 210))
        draw.text((x + 8, y + ph - 21), label, font=font("bahnschrift.ttf", 15), fill=GOLD if i in (0, 1) else TEXT)

    # Footer.
    draw.rectangle([0, 850, W, H], fill=(4, 6, 10, 235))
    draw.rectangle([0, 850, W, 854], fill=RED)
    draw.text((44, 864), "REAL IN-GAME CAPTURES  //  COMPETITIVE PROGRESSION  //  COSMETIC REWARDS  //  NO AIM ASSISTANCE",
              font=font("segoeuib.ttf", 16), fill=TEXT)
    draw.text((1110, 864), "PARAZIT-CLAN  //  WWW.PARAZIT.RO", font=font("bahnschrift.ttf", 18), fill=GOLD)

    OUT.parent.mkdir(parents=True, exist_ok=True)
    img.convert("RGB").save(OUT, "PNG", optimize=True)
    print(f"wrote {OUT} ({OUT.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
