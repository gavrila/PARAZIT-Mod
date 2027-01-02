#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
"""Mechanical licensing gate; not a legal or historical provenance certification."""
import argparse
import hashlib
import gzip
from pathlib import Path
import re
import tarfile
import zipfile

from distribution_licenses import NOTICES, ROOT


def require(condition, note):
    if not condition:
        raise SystemExit(note)


def check(release=False):
    for name, path in NOTICES.items():
        require((ROOT / path).is_file() and (ROOT / path).stat().st_size, f"Missing: {name}")
    terms = (ROOT / "LICENSES/ET-COPYING.txt").read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha1(b"blob " + str(len(terms)).encode() + b"\0" + terms).hexdigest()
            == "ee2f635aaadd7e8f7ecaff6d4b613d7396aa0263", "Upstream license differs from verified blob")
    info = (ROOT / "project/info.db").read_text()
    for pattern in (r"^name\s*=\s*PARAZIT-Mod$", r"^namef\s*=\s*parazit$",
                    r"^website\s*=\s*www\.parazit\.ro$"):
        require(re.search(pattern, info, re.M), f"Invalid mod identity: {pattern}")
    main = (ROOT / "src/game/g_main.cpp").read_text()
    for key, value in (("gamename", "PARAZIT_name"), ("mod_version", "PARAZIT_version"),
                       ("mod_url", "PARAZIT_website")):
        require(re.search(r'"' + key + r'"\s*,\s*' + value, main), f"Missing server info: {key}")
    for path in ("src/game/g_geoip.cpp", "src/game/g_geoip.h", "src/game/g_lua.cpp",
                 "src/game/g_lua.h", "src/bgame/parazit_weapon_frames.h",
                 "src/ui/parazit_hud_editor.inc", "build-tools/distribution_licenses.py"):
        require("GPL-3.0-or-later" in (ROOT / path).read_text()[:2000], f"Missing license marker: {path}")
    for path in ("src/bgame/bg_animation.cpp", "src/game/g_main.cpp",
                 "src/game/g_client.cpp", "src/game/g_utils.cpp", "src/bgame/q_shared.h",
                 "src/cgame/cg_draw.cpp", "src/ui/ui_atoms.cpp"):
        source = (ROOT / path).read_bytes().replace(b"\r\n", b"\n")
        header, separator, _ = source.partition(b"*/")
        require(bool(separator) and hashlib.sha256(header + separator).hexdigest()
                == "052917971a3cb77b3e3832be6b621c322eee37a72c5302ef127a2c425ec1e15f",
                f"Original Wolf ET notice missing or changed: {path}")
    if release:
        require("RELEASE SOURCE PROVENANCE STATUS: CLEARED" in
                (ROOT / "docs/LICENSING.md").read_text(), "Historical source provenance review still required")
    print("License text, mod identity, selected source notices and policy checks PASS")


def file_sha256(path):
    """Hash even the largest release archives with bounded working memory."""
    h = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def verify_notices(read_member, names, prefix, expected, source_archive):
    """Compare the distributed notices to their exact checkout counterparts."""
    note_name = prefix + "SOURCE-CODE.txt"
    require(note_name in names, f"Missing source notice: {note_name}")
    note = read_member(note_name)
    require(f"Checkout: {expected}\n".encode() in note and
            f"Source archive: {source_archive}\n".encode() in note,
            f"Source identity mismatch: {note_name}")
    for name, source in NOTICES.items():
        member = prefix + name
        require(member in names, f"Missing {member}")
        require(read_member(member) == (ROOT / source).read_bytes(),
                f"License notice differs from source: {member}")


def check_package_manifest(folder, required):
    """Verify every declared release asset and reject missing, extra or altered files."""
    manifest = folder / "SHA256SUMS.txt"
    require(manifest.is_file(), "Missing release SHA256SUMS.txt")
    assets = set()
    for line in manifest.read_text(encoding="utf-8").splitlines():
        match = re.fullmatch(r"([a-f0-9]{64})  ([^/\\]+)", line)
        require(match, "Malformed release checksum entry")
        digest, name = match.groups()
        require(name not in assets and name not in (".", "..", manifest.name),
                f"Duplicate or invalid checksum path: {name}")
        path = folder / name
        require(path.is_file() and not path.is_symlink(), f"Missing or invalid asset: {name}")
        require(file_sha256(path) == digest, f"Checksum mismatch: {name}")
        assets.add(name)
    require(set(required) <= assets, f"Missing required release assets: {set(required) - assets}")
    actual = {p.name for p in folder.iterdir()
              if p.is_file() and p.name.endswith((".zip", ".pk3", ".tar.gz"))}
    require(actual == assets, "Release archive inventory differs from manifest")
    return assets


def check_packages(folder, expected):
    sources = list(folder.glob("PARAZIT-Mod-*-Source.zip"))
    require(len(sources) == 1, "Missing exact source archive")
    prefix = sources[0].name.removesuffix("-Source.zip")
    version = prefix.removeprefix("PARAZIT-Mod-")
    from package_ci import PLATFORMS
    required = {sources[0].name, f"parazit-{version}.pk3",
                *(f"{prefix}-{name}.zip" for name in
                  ("Full", "Server-Configs", "Documentation", "Levelshots",
                   "Windows", "Android", "WebAssembly")),
                f"{prefix}-Linux.tar.gz"}
    required.update(f"{prefix}-{'macOS' if p == 'macos' else p.replace('/', '-')}.zip"
                    for p in PLATFORMS)
    check_package_manifest(folder, required)
    with zipfile.ZipFile(sources[0]) as z:
        require(z.comment == expected.encode(), "Source archive Git commit mismatch")
        prefix = "PARAZIT-Mod-source/"
        for path in ("LICENSE", "LICENSES/ET-COPYING.txt", "src/game/g_main.cpp",
                     "CMakeLists.txt", "GNUmakefile", "build-tools/package_ci.py"):
            require(prefix + path in z.namelist(), f"Source archive missing {path}")
        require(z.testzip() is None, "Invalid source ZIP")
    for p in [*folder.glob("parazit-*.pk3"), *folder.glob("PARAZIT-Mod-*.zip"),
              *folder.glob("PARAZIT-Mod-*.tar.gz")]:
        if p == sources[0]:
            continue
        config = p.name.endswith(("-Full.zip", "-Server-Configs.zip"))
        media_or_docs = p.name.endswith(("-Documentation.zip", "-Levelshots.zip"))
        prefix = "parazit/" if config else "docs/licenses/"
        if p.suffix == ".gz":
            # tarfile can stop at the tar end marker before gzip validates its
            # trailer. Read the compressed stream through EOF as well.
            with gzip.open(p, "rb") as stream:
                while stream.read(1024 * 1024):
                    pass
            with tarfile.open(p, "r:gz") as a:
                names = a.getnames()
                require(len(names) == len(set(names)), f"Duplicate archive paths in {p}")
                require(all(member.isfile() for member in a.getmembers()),
                        f"Unexpected non-file tar member in {p}")
                def read_member(name):
                    with a.extractfile(name) as stream:
                        return stream.read()
                verify_notices(read_member, names, prefix, expected, sources[0].name)
        else:
            with zipfile.ZipFile(p) as a:
                names = a.namelist()
                require(len(names) == len(set(names)), f"Duplicate archive paths in {p}")
                require(a.testzip() is None, f"Invalid archive CRC: {p}")
                if not media_or_docs:
                    verify_notices(a.read, names, prefix, expected, sources[0].name)
    print("Exact-source and binary notice archive checks PASS")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--release", action="store_true")
    parser.add_argument("--packages", type=Path)
    parser.add_argument("--expected-sha")
    args = parser.parse_args()
    check(args.release)
    if args.packages:
        require(bool(args.expected_sha and re.fullmatch(r"[a-f0-9]{40}", args.expected_sha)), "Missing expected source SHA")
        check_packages(args.packages, args.expected_sha)
