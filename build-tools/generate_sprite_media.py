"""Generate original PARAZIT sprite TGAs whose shader definitions exist but
textures were missing from every shipped package (objective_blue,
objective_red, undercover). Deterministic 64x64 RGBA type-2 TGAs."""
import struct
from pathlib import Path

OUT = Path(__file__).resolve().parents[1] / "pak" / "sprites"
S = 64


def write_tga(path, pixels):
    header = struct.pack("<BBBHHBHHHHBB", 0, 0, 2, 0, 0, 0, 0, 0, S, S, 32, 0x08)
    body = bytearray()
    for row in reversed(pixels):
        for (r, g, b, a) in row:
            body += bytes((b, g, r, a))
    path.write_bytes(header + bytes(body))
    print("wrote", path)


def diamond(color, border):
    rows = []
    for y in range(S):
        row = []
        for x in range(S):
            d = abs(x - 31.5) + abs(y - 31.5)
            if d <= 20:
                row.append(border if d > 16.5 else color)
            elif d <= 23:
                row.append(border)
            else:
                row.append((0, 0, 0, 0))
        rows.append(row)
    return rows


def undercover():
    rows = []
    for y in range(S):
        row = []
        for x in range(S):
            dh = ((x - 31.5) ** 2 + (y - 23.5) ** 2) ** 0.5
            in_shoulders = 38 <= y <= 56 and abs(x - 31.5) <= 8 + (y - 38) * 0.55
            if dh <= 11:
                c = (225, 205, 175, 255) if dh > 9.2 else (235, 220, 195, 255)
            elif in_shoulders:
                c = (110, 96, 84, 255)
            elif dh <= 13 or (36 <= y <= 58 and abs(x - 31.5) <= 10 + (y - 38) * 0.55):
                c = (235, 235, 235, 255)
            else:
                c = (0, 0, 0, 0)
            if c != (0, 0, 0, 0) and dh <= 11:
                for ex in (27.5, 35.5):
                    if (x - ex) ** 2 + (y - 23.5) ** 2 <= 4:
                        c = (30, 26, 22, 255)
            row.append(c)
        rows.append(row)
    return rows


if __name__ == "__main__":
    white = (245, 245, 245, 255)
    write_tga(OUT / "objective_blue.tga", diamond((40, 90, 220, 255), white))
    write_tga(OUT / "objective_red.tga", diamond((215, 45, 40, 255), white))
    write_tga(OUT / "undercover.tga", undercover())
