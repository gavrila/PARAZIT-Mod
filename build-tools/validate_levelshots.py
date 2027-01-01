#!/usr/bin/env python3
"""Check an optional JPEG levelshots PK3 without extracting untrusted paths."""
import argparse
import io
import re
import sys
import zipfile
from pathlib import PurePosixPath

from PIL import Image

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("levelshots_pk3")
    parser.add_argument("--campaign-pk3")
    parser.add_argument("--expected-count", type=int, default=116)
    args = parser.parse_args()
    errors, names, exact = [], set(), set()
    with zipfile.ZipFile(args.levelshots_pk3) as archive:
        entries = [item for item in archive.infolist() if not item.is_dir()]
        if len(entries) != args.expected_count:
            errors.append(f"Expected {args.expected_count} files, found {len(entries)}")
        for item in entries:
            path = PurePosixPath(item.filename)
            if (not re.fullmatch(r"(?:gfx/parazit/)?levelshots/[A-Za-z0-9_.-]+\.jpg", item.filename)
                    or ".." in path.stem or item.file_size > 2_000_000):
                errors.append(f"Unexpected or oversized entry: {item.filename}")
                continue
            if item.filename.startswith("gfx/parazit/") and path.name != path.name.lower():
                errors.append(f"Noncanonical namespaced preview: {item.filename}")
            key = path.stem.casefold()
            if key in exact:
                errors.append(f"Duplicate image: {item.filename}")
            exact.add(key)
            names.add(key.removesuffix("_cc"))
            try:
                with Image.open(io.BytesIO(archive.read(item))) as img:
                    if img.format != "JPEG" or img.size != (512, 512):
                        errors.append(f"Not a 512x512 JPEG: {item.filename}")
                    img.load()
            except Exception as exc:
                errors.append(f"Unreadable image {item.filename}: {exc}")
    if args.campaign_pk3:
        maps = set()
        with zipfile.ZipFile(args.campaign_pk3) as campaign:
            for name in campaign.namelist():
                if name.lower().endswith(".campaign"):
                    data = campaign.read(name).decode("utf-8", errors="replace")
                    for listing in re.findall(r'(?im)^\s*maps\s+"([^"]+)"', data):
                        maps.update(m.strip().casefold() for m in listing.split(";") if m.strip())
        if not maps:
            errors.append("No campaign map list found")
        missing = sorted(maps - names)
        if missing:
            errors.append("Missing campaign previews: " + ", ".join(missing))
        print(f"Campaign coverage: {len(maps & names)}/{len(maps)} distinct maps")
    for err in errors:
        print(err, file=sys.stderr)
    print(f"{len(exact)} distinct JPEG files; {'FAIL' if errors else 'PASS'}")
    return bool(errors)

if __name__ == "__main__":
    sys.exit(main())
