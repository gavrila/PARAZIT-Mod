#!/usr/bin/env python3
"""Create a user-local PARAZIT asset overlay from a user-supplied NoQuarter PK3.

The generated PK3 is deliberately written outside the checkout. It is not a
license grant and must not be uploaded, committed, or included in an official
PARAZIT-Mod release.
"""

import argparse
import hashlib
from pathlib import Path
import zipfile

ROOT = Path(__file__).resolve().parents[1]

# Keep original archive paths for model-internal shader references, then add
# aliases expected by PARAZIT's existing weapon script. Payload bytes are never
# edited. The PARAZIT .weap files themselves are deliberately not imported.
ALIASES = {
    "gfx/limbo/weaponcard03.tga": ("gfx/limbo/weaponcard03.tga",),
    "icons/iconw_bazooka_1_select.tga": (
        "icons/iconw_bazooka_1_select.tga",
        "icons/parazit_bazooka_hud.tga",
        "models/parazit/arsenal/bazooka_m1_icon.tga",
    ),
    "icons/iconw_panzerfaust.tga": (
        "icons/iconw_panzerfaust.tga",
        "icons/parazit_panzerfaust_hud.tga",
        "models/parazit/arsenal/panzerfaust/icon.tga",
    ),
    "models/weapons2/bazooka/bazooka.jpg": (
        "models/weapons2/bazooka/bazooka.jpg",
        "models/parazit/arsenal/nq_bazooka_body.jpg",
    ),
    "models/weapons2/bazooka/bazookaTube.jpg": (
        "models/weapons2/bazooka/bazookaTube.jpg",
        "models/parazit/arsenal/nq_bazooka_tube.jpg",
    ),
    "models/weapons2/bazooka/bazookaTube_alpha.jpg": (
        "models/weapons2/bazooka/bazookaTube_alpha.jpg",
    ),
    "models/weapons2/bazooka/bazooka_alpha.jpg": (
        "models/weapons2/bazooka/bazooka_alpha.jpg",
    ),
    "models/weapons2/bazooka/bazooka_3rd.md3": (
        "models/weapons2/bazooka/bazooka_3rd.md3",
        "models/parazit/arsenal/bazooka_m1.md3",
    ),
    "models/weapons2/bazooka/bazooka_allied.skin": (
        "models/weapons2/bazooka/bazooka_allied.skin",
        "models/parazit/arsenal/bazooka_m1_allied.skin",
    ),
    "models/weapons2/bazooka/bazooka_axis.skin": (
        "models/weapons2/bazooka/bazooka_axis.skin",
        "models/parazit/arsenal/bazooka_m1_axis.skin",
    ),
    "models/weapons2/bazooka/bazooka_pickup.md3": (
        "models/weapons2/bazooka/bazooka_pickup.md3",
        "models/parazit/arsenal/bazooka_m1_pickup.md3",
    ),
    "models/weapons2/bazooka/bazooka_rocket.md3": (
        "models/weapons2/bazooka/bazooka_rocket.md3",
        "models/parazit/arsenal/bazooka_m1_projectile.md3",
    ),
    "models/weapons2/bazooka/bazooka_stand.md3": (
        "models/weapons2/bazooka/bazooka_stand.md3",
        "models/parazit/arsenal/bazooka_m1_stand.md3",
    ),
    "models/weapons2/bazooka/v_bazooka.md3": (
        "models/weapons2/bazooka/v_bazooka.md3",
        "models/parazit/arsenal/bazooka_m1_view.md3",
    ),
    "models/weapons2/bazooka/v_bazooka_barrel.md3": (
        "models/weapons2/bazooka/v_bazooka_barrel.md3",
        "models/parazit/arsenal/bazooka_m1_gloves.md3",
    ),
    "models/weapons2/bazooka/v_bazooka_hand.md3": (
        "models/weapons2/bazooka/v_bazooka_hand.md3",
        "models/parazit/arsenal/bazooka_m1_hands.md3",
    ),
    "models/weapons2/bazooka/weapon.cfg": (
        "models/weapons2/bazooka/weapon.cfg",
        "models/parazit/arsenal/bazooka_m1_anim.cfg",
    ),
    "models/ammo/bazooka.md3": ("models/ammo/bazooka.md3",),
    "models/ammo/panzerfaust.md3": ("models/ammo/panzerfaust.md3",),
}

REQUIRED = {
    "icons/iconw_bazooka_1_select.tga",
    "models/weapons2/bazooka/bazooka.jpg",
    "models/weapons2/bazooka/bazookaTube.jpg",
    "models/weapons2/bazooka/bazooka_3rd.md3",
    "models/weapons2/bazooka/bazooka_pickup.md3",
    "models/weapons2/bazooka/bazooka_rocket.md3",
    "models/weapons2/bazooka/bazooka_stand.md3",
    "models/weapons2/bazooka/v_bazooka.md3",
    "models/weapons2/bazooka/v_bazooka_barrel.md3",
    "models/weapons2/bazooka/v_bazooka_hand.md3",
    "models/weapons2/bazooka/weapon.cfg",
}

NOTICE = """User-local NoQuarter asset overlay

Source: {source_name}
Source SHA-256: {source_hash}

The ET:Legacy asset catalog credits Meyer for the listed NoQuarter Bazooka
assets. NoQuarter's own asset README says PK3 content is copyrighted by the
NoQuarter mod team and use is prohibited without consent. This local extraction
does not grant permission or change those terms. Keep this archive local; do
not commit, upload, or redistribute it. PARAZIT's official release does not
include this generated overlay.
"""


def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def create_overlay(source, destination):
    source = source.expanduser().resolve()
    destination = destination.expanduser().resolve()
    if not source.is_file():
        raise FileNotFoundError(source)
    if destination == ROOT or ROOT in destination.parents:
        raise ValueError("Choose an output path outside the PARAZIT-Mod checkout")
    if destination.exists():
        raise FileExistsError(destination)

    with zipfile.ZipFile(source) as incoming:
        by_casefold = {}
        for name in incoming.namelist():
            if name.endswith("/"):
                continue
            key = name.replace("\\", "/").casefold()
            if key in by_casefold:
                raise ValueError(f"Case-insensitive duplicate path in source PK3: {name}")
            by_casefold[key] = name

        missing = sorted(path for path in REQUIRED if path.casefold() not in by_casefold)
        if missing:
            raise ValueError("Source PK3 is missing required NoQuarter Bazooka assets:\n"
                             + "\n".join(f"  {path}" for path in missing))

        entries = {}
        for source_name, targets in ALIASES.items():
            archive_name = by_casefold.get(source_name.casefold())
            if archive_name is None:
                continue
            payload = incoming.read(archive_name)
            for target in targets:
                previous = entries.get(target)
                if previous is not None and previous != payload:
                    raise ValueError(f"Conflicting local overlay path: {target}")
                entries[target] = payload

    manifest = NOTICE.format(source_name=source.name, source_hash=sha256(source))
    destination.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(destination, "x", compression=zipfile.ZIP_DEFLATED) as overlay:
        for name, payload in sorted(entries.items()):
            overlay.writestr(name, payload)
        overlay.writestr("docs/NOQUARTER-LOCAL-ASSET-NOTICE.txt", manifest)

    with zipfile.ZipFile(destination) as overlay:
        if overlay.testzip() is not None:
            destination.unlink(missing_ok=True)
            raise ValueError(f"Invalid local overlay archive: {destination}")
    return len(entries)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="User-provided NoQuarter client PK3")
    parser.add_argument(
        "--output",
        type=Path,
        default=Path.home() / ".parazit-mod/local-assets/parazit-local-nq.pk3",
        help="Output PK3 path outside this checkout (default: user-local asset directory)",
    )
    args = parser.parse_args()
    count = create_overlay(args.source, args.output)
    print(f"Created user-local overlay with {count} assets: {args.output.expanduser()}")
    print("This overlay is not part of the official release. Do not redistribute it.")


if __name__ == "__main__":
    main()
