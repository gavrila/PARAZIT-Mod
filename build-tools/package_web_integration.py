"""Build a deterministic, credential-free PARAZIT web integration archive."""

from __future__ import annotations

import argparse
import hashlib
from pathlib import Path
import zipfile

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "web"
DEFAULT_OUTPUT = ROOT / "release" / "PARAZIT-GamePlus-Integration.zip"
FORBIDDEN_NAMES = {"server-private.cfg", "parazit.db", ".env"}


def files_to_package():
    if not SOURCE.is_dir():
        raise RuntimeError(f"missing source directory: {SOURCE}")
    files = []
    for path in sorted(SOURCE.rglob("*")):
        if not path.is_file():
            continue
        if path.name in FORBIDDEN_NAMES or path.name.endswith(".sqlite"):
            raise RuntimeError(f"refusing sensitive file: {path}")
        files.append(path)
    if not files:
        raise RuntimeError("web source directory is empty")
    return files


def archive(output: Path) -> str:
    files = files_to_package()
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, "w", compression=zipfile.ZIP_DEFLATED) as package:
        for path in files:
            relative = path.relative_to(SOURCE).as_posix()
            info = zipfile.ZipInfo(f"PARAZIT-GamePlus-Integration/{relative}")
            info.date_time = (2026, 12, 18, 0, 0, 0)
            info.compress_type = zipfile.ZIP_DEFLATED
            info.external_attr = 0o100644 << 16
            package.writestr(info, path.read_bytes())
    return hashlib.sha256(output.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()

    files = files_to_package()
    if args.check:
        print(f"Verified {len(files)} web integration files")
        return

    digest = archive(args.output)
    checksum = args.output.with_name(args.output.name + ".sha256")
    checksum.write_text(f"{digest}  {args.output.name}\n", encoding="ascii")
    print(f"Created {args.output} ({len(files)} files)")
    print(f"SHA-256: {digest}")


if __name__ == "__main__":
    main()
