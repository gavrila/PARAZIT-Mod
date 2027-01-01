#!/usr/bin/env python3
"""Build the deterministic assets-only PK3 used by the Linux staging server.

Linux server staging loads qagame.mp.x86_64.so and cgame/ui modules from the
parazit directory, while pak assets/scripts ship inside parazit-4.1.0.pk3.
Every ZIP entry is 0644 with a fixed timestamp; source PK3 rules from
package_ci.py are enforced and verify_combat_media() must pass.
"""
import argparse
import pathlib
import shutil
import sys
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
import package_ci
from stage_server_files import version
from distribution_licenses import stage_notices
from tempfile import TemporaryDirectory


def build(output, modules):
    release_version = version()
    entries = []
    allowed_modules = {
        "cgame.mp.x86_64.so", "ui.mp.x86_64.so",
        "cgame_mp_x86.dll", "ui_mp_x86.dll", "cgame_mp_x64.dll", "ui_mp_x64.dll",
    }
    module_names = set()
    for module in modules:
        if module.name not in allowed_modules or module.name in module_names or not module.is_file():
            raise ValueError(f"Unsupported, duplicate or missing module: {module}")
        module_names.add(module.name)
        entries.append((module.name, module))
    if not {"cgame.mp.x86_64.so", "ui.mp.x86_64.so"}.issubset(module_names):
        raise ValueError("Linux staging PK3 requires cgame.mp.x86_64.so and ui.mp.x86_64.so for pure server mode")
    for path in sorted((ROOT / "pak").rglob("*")):
        if not path.is_file():
            continue
        rel = path.relative_to(ROOT / "pak")
        if any(part.startswith(".") for part in rel.parts) or rel.name in ("pak.defs", "pak.rules"):
            continue
        name = rel.as_posix()
        if path.is_symlink() or any(brand in name.lower() for brand in ("xmod", "jxac")):
            raise ValueError(f"Unexpected client package path: {name}")
        if (rel.parts[0].lower() in ("antirush", "vpn", "jxac", "przac")
                or path.suffix.lower() in (".db", ".sqlite", ".log", ".cache", ".bak")
                or path.name.lower() in ("server.cfg", "server-private.cfg", "xmod.cfg", "parazit.cfg")):
            raise ValueError(f"Server-only data in PK3: {name}")
        entries.append((name, path))
    entries.append((f"parazit-{release_version}.dat", None))
    entries.append(("docs/PARAZIT-ASSET-MANIFEST.md", ROOT / "docs/development/ASSET_MANIFEST.md"))
    entries.append(("docs/PARAZIT-LICENSE.txt", ROOT / "LICENSE"))
    entries.append(("docs/PARAZIT-ASSET-LICENSE.txt", ROOT / "ASSET_LICENSE.txt"))
    entries.append(("docs/PARAZIT-THIRD-PARTY-NOTICES.md", ROOT / "THIRD_PARTY_NOTICES.md"))
    with TemporaryDirectory() as temp, zipfile.ZipFile(output, "w") as archive:
        notices = stage_notices(pathlib.Path(temp))
        entries.extend(("docs/licenses/" + name, path) for name, path in notices.items())
        for name, source in sorted(entries):
            entry = zipfile.ZipInfo(name, (2000, 1, 1, 0, 0, 0))
            entry.create_system = 3
            entry.external_attr = 0o100644 << 16
            entry.compress_type = zipfile.ZIP_DEFLATED
            if source is None:
                archive.writestr(entry, b"")
            else:
                with source.open("rb") as data, archive.open(entry, "w") as target:
                    shutil.copyfileobj(data, target)
    package_ci.verify_combat_media(output)
    print(f"Built verified staging PK3 {output} ({output.stat().st_size} bytes)")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", nargs="?", type=pathlib.Path, default=ROOT / "parazit-4.1.0.pk3")
    parser.add_argument("--module", action="append", type=pathlib.Path, default=[],
                        help="Client module to embed in PK3 root (repeatable)")
    args = parser.parse_args()
    build(args.output, args.module)
