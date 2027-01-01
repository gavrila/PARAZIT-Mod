"""Rebuild the optional maintainer-supplied JPEG previews as a separate PK3."""
import hashlib
from pathlib import Path
import re
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "media/levelshots"
PACKAGE_NAME = "z.prz.levelshots.4x-briefing.pk3"

def build_levelshots(target, source=SOURCE):
    source, target = Path(source), Path(target)
    manifest = {}
    seen = set()
    for line in (source / "SHA256SUMS.txt").read_text(encoding="utf-8").splitlines():
        digest, name = line.split("  ", 1)
        if (not re.fullmatch(r"[a-f0-9]{64}", digest)
                or not re.fullmatch(r"[A-Za-z0-9_.-]+\.jpg", name)
                or ".." in name or name.casefold() in seen):
            raise ValueError(f"Invalid levelshot manifest entry: {name}")
        seen.add(name.casefold())
        manifest[name] = digest
    if len(manifest) != 114 or set(manifest) != {p.name for p in source.glob("*.jpg")}:
        raise ValueError("Unexpected levelshot file set")
    payloads = {}
    for name, digest in manifest.items():
        path = source / name
        data = path.read_bytes()
        if path.is_symlink() or hashlib.sha256(data).hexdigest() != digest:
            raise ValueError(f"Levelshot digest mismatch: {name}")
        payloads[name] = data
    target.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(target, "w") as archive:
        for name, data in sorted(payloads.items()):
            info = zipfile.ZipInfo("gfx/parazit/levelshots/" + name.lower(), (2000, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            info.create_system = 3
            info.external_attr = 0o100644 << 16
            archive.writestr(info, data)
    with zipfile.ZipFile(target) as archive:
        if len(archive.namelist()) != len(manifest) or archive.testzip() is not None:
            raise ValueError("Invalid generated levelshots archive")
    print(f"Verified {target}: {len(manifest)} original JPEG payloads")
    return target

if __name__ == "__main__":
    build_levelshots(Path(sys.argv[1]) if len(sys.argv) > 1 else Path("release") / PACKAGE_NAME)
