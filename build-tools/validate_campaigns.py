#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Read-only inventory of campaign BSP dependencies in local ET installations."""
import argparse
import re
import sys
import zipfile
from pathlib import Path

TOKEN = re.compile(r'/\*.*?\*/|//[^\n]*|"[^"]*"|[{}]|[^\s{}"]+', re.S)
MAP = re.compile(r"[A-Za-z0-9_.-]{1,63}")
BSP = re.compile(r"maps/([A-Za-z0-9_.-]{1,63})\.bsp", re.I)


def definitions(text):
    """Parse literal campaign fields; reject ambiguous/preprocessor syntax."""
    tokens = [t for t in TOKEN.findall(text) if not t.startswith(("//", "/*"))]
    i = 0
    while i < len(tokens):
        if tokens[i] != "{":
            raise ValueError("expected campaign block")
        i += 1
        fields = {}
        while i < len(tokens) and tokens[i] != "}":
            key = tokens[i].lower()
            count = 2 if key == "maptc" else 1
            if key not in {"maptc", "shortname", "next", "name", "description", "image", "type", "maps"}:
                raise ValueError(f"unsupported campaign field: {key}")
            values = tokens[i+1:i+1+count]
            if len(values) != count or any(v in {"{", "}"} for v in values):
                raise ValueError(f"missing field value: {key}")
            if key in fields:
                raise ValueError(f"duplicate campaign field: {key}")
            fields[key] = values[0].strip('"')
            i += 1 + count
        if i >= len(tokens):
            raise ValueError("unclosed campaign block")
        i += 1
        if "wolfmp" not in fields.get("type", ""):
            continue
        name = fields.get("shortname", "")
        maps = fields.get("maps", "").removesuffix(";").split(";")
        if not name or not 1 <= len(maps) <= 10 or any(not MAP.fullmatch(m) or ".." in m for m in maps):
            raise ValueError(f"invalid campaign: {name!r}")
        yield name, maps


def check(campaign_pk3, roots):
    campaigns, bsp_names, errors = {}, set(), []
    with zipfile.ZipFile(campaign_pk3) as archive:
        for entry in archive.infolist():
            if not re.fullmatch(r"scripts/[^/]+\.campaign", entry.filename, re.I):
                continue
            if entry.file_size > 256_000:
                raise ValueError(f"oversized campaign: {entry.filename}")
            for name, maps in definitions(archive.read(entry).decode("utf-8-sig", errors="replace")):
                if name.casefold() in campaigns:
                    raise ValueError(f"duplicate campaign: {name}")
                campaigns[name.casefold()] = (name, maps)
    archives = {Path(campaign_pk3).resolve()}
    for root in map(Path, roots):
        if root.is_file() and root.suffix.lower() == ".pk3":
            archives.add(root.resolve())
        elif root.is_dir():
            archives.update(p.resolve() for p in root.iterdir() if p.is_file() and p.suffix.lower() == ".pk3")
            maps_dir = root / "maps"
            if maps_dir.is_dir():
                for p in maps_dir.iterdir():
                    if p.is_file() and BSP.fullmatch("maps/" + p.name) and p.stat().st_size:
                        bsp_names.add(p.stem)
        else:
            errors.append(f"not an ET data directory or PK3: {root}")
    for path in sorted(archives):
        try:
            with zipfile.ZipFile(path) as archive:
                for entry in archive.infolist():
                    match = BSP.fullmatch(entry.filename)
                    if match and entry.file_size > 0 and not entry.is_dir():
                        bsp_names.add(match[1])
        except (OSError, zipfile.BadZipFile) as exc:
            errors.append(f"unreadable PK3: {path.name}: {exc}")
    folded = {m.casefold() for m in bsp_names}
    if not campaigns:
        errors.append("no multiplayer campaign definitions")
    total = available = 0
    for name, maps in campaigns.values():
        hits = 0
        for m in maps:
            total += 1
            if m in bsp_names:
                hits += 1
            elif m.casefold() in folded:
                errors.append(f"{name}: case mismatch for {m} (verify engine lookup)")
            else:
                errors.append(f"{name}: missing maps/{m}.bsp")
        available += hits
        print(f"{name}: exact BSP inventory {hits}/{len(maps)}")
    print(f"{len(campaigns)} campaigns; {available}/{total} exact BSP entries; {len(errors)} issues")
    for err in errors:
        print(err, file=sys.stderr)
    print("Inventory only: does not load BSPs or resolve engine mount precedence/rotation scripts.")
    return not errors


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("campaign_pk3", type=Path)
    parser.add_argument("data", nargs="*", type=Path, help="Local etmain/parazit directories or PK3 files")
    args = parser.parse_args()
    try:
        return 0 if check(args.campaign_pk3, args.data) else 1
    except (ValueError, OSError, zipfile.BadZipFile) as exc:
        print(f"Campaign inventory failed: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
