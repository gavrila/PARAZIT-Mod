"""Build and verify deterministic PARAZIT-Mod release archives from CI modules."""

import gzip
import hashlib
import io
from pathlib import Path
import shutil
import tarfile
import re
import struct
import wave
import zipfile

from check_generated_combat_media import ASSETS, RESTRICTED_ASSETS
from stage_server_files import ROOT, check_private, stage, version
from package_levelshots import build_levelshots, PACKAGE_NAME
from distribution_licenses import stage_notices
from check_license_compliance import file_sha256

PLATFORMS = (
    "windows-x86", "windows-x64", "linux-x86", "linux-x64", "linux-arm64",
    "linux-musl-x64", "macos", "wasm32", "android/arm64-v8a",
    "android/armeabi-v7a", "android/x86", "android/x86_64",
)


def put(archive, name, source=None):
    entry = zipfile.ZipInfo(name, (2000, 1, 1, 0, 0, 0))
    entry.create_system = 3
    entry.external_attr = 0o100644 << 16
    entry.compress_type = zipfile.ZIP_DEFLATED
    if source is None:
        archive.writestr(entry, b"")
        return
    with source.open("rb") as data, archive.open(entry, "w") as target:
        shutil.copyfileobj(data, target)


def create_zip(target, entries):
    with zipfile.ZipFile(target, "w") as archive:
        for name, source in sorted(entries):
            put(archive, name, source)
    with zipfile.ZipFile(target) as archive:
        if len(archive.namelist()) != len(set(archive.namelist())) or archive.testzip() is not None:
            raise ValueError(f"Invalid archive: {target}")


def create_tar_gz(target, entries):
    with target.open("wb") as stream, gzip.GzipFile(fileobj=stream, mode="wb", mtime=0, filename="") as compressed:
        with tarfile.open(fileobj=compressed, mode="w") as archive:
            for name, source in sorted(entries):
                info = tarfile.TarInfo(name)
                info.size = source.stat().st_size
                info.mode = 0o644
                with source.open("rb") as data:
                    archive.addfile(info, data)
    with tarfile.open(target, "r:gz") as archive:
        files = archive.getmembers()
        if len(set(archive.getnames())) != len(entries) or len(files) != len(entries):
            raise ValueError(f"Invalid archive: {target}")


WATERMARK_MEDIA = ("pak/watermark/parazit.tga", "pak/scripts/parazit_watermark.shader")
WATERMARK_SHA256 = "627477c7940f8fbead0f51eef708ae9917f7f2141ceec89c49786d919e0d6a1c"
AI_WORDMARK_MEDIA = ("pak/gfx/parazit/ai_wordmark.tga", "pak/scripts/parazit_ai.shader")
AI_WORDMARK_SHA256 = "77abca8cb0f9490595402bc1024cb8d9664ee7773bee0b4c4de5ae780cbd9443"


def verify_combat_media(pk3):
    media = [path for paths in ASSETS.values() for path in paths]
    media.append("pak/scripts/parazit_charges.shader")
    media.extend(WATERMARK_MEDIA)
    media.extend(AI_WORDMARK_MEDIA)
    retired_media = re.compile(
        r"(?:^|/)(?:bazooka|panzerschreck|ppsh|iconw_ppsh|stg44|mp34|bar[._/]|bulletwhizz|alarm_trap|parazit_alarm_hint|"
        r"bangalore_?cam|landmine_?cam|gun_?game|zombie_?mode)[^/]*"
        r"|^models/parazit/charges/alarm[.]|^(?:models|sound)/parazit/arsenal/|^weapons/panzerfaust[.]weap|^scripts/parazit_arsenal[.]shader",
        re.IGNORECASE,
    )
    unlicensed_paths = {
        "gfx/limbo/weaponcard03.tga",
        "models/ammo/bazooka.md3",
        "models/ammo/panzerfaust.md3",
        "models/parazit/arsenal/nq_bazooka_body.jpg",
        "models/parazit/arsenal/nq_bazooka_tube.jpg",
        "models/parazit/arsenal/bazooka_m1_stand.md3",
        "models/parazit/arsenal/bazooka_m1_hands.md3",
        "models/parazit/arsenal/bazooka_m1_gloves.md3",
        "models/parazit/arsenal/bar/barbarrel.jpg",
        "models/parazit/arsenal/bar/barclipbolt.jpg",
        "models/parazit/arsenal/bar/barmisc.jpg",
        "models/parazit/arsenal/bar/barsight.jpg",
        "models/parazit/arsenal/bar/barstock.jpg",
        "models/parazit/arsenal/bar/v_bar_barrel.md3",
        "models/parazit/arsenal/bar/v_bar_barrel2.md3",
        "models/parazit/arsenal/bar/v_bar_barrel3.md3",
        "models/parazit/arsenal/bar/v_bar_barrel4.md3",
        "models/parazit/arsenal/bar/v_bar_barrel5.md3",
        "models/parazit/arsenal/bar/v_bar_barrel6.md3",
        "models/parazit/arsenal/bar/v_bar_hand.md3",
        "models/parazit/arsenal/stg44/mp44body.jpg",
        "models/parazit/arsenal/stg44/mp44stock.jpg",
        "models/parazit/arsenal/stg44/v_mp44_barrel.md3",
        "models/parazit/arsenal/stg44/v_mp44_barrel2.md3",
        "models/parazit/arsenal/stg44/v_mp44_hand.md3",
        "models/parazit/arsenal/mp34/mp34stock.jpg",
        "models/parazit/arsenal/mp34/v_mp34_barrel.md3",
        "models/parazit/arsenal/mp34/v_mp34_barrel2.md3",
        "models/parazit/arsenal/mp34/v_mp34_barrel3.md3",
        "models/parazit/arsenal/mp34/v_mp34_hand.md3",
    }
    restricted_hashes = set(RESTRICTED_ASSETS.values())
    with zipfile.ZipFile(pk3) as archive:
        for name in archive.namelist():
            if retired_media.search(name):
                raise ValueError(f"Retired combat resource in {pk3}: {name}")
            if name.casefold() in {path.casefold() for path in unlicensed_paths}:
                raise ValueError(f"Uncleared NoQuarter asset path in {pk3}: {name}")
            if hashlib.sha256(archive.read(name)).hexdigest() in restricted_hashes:
                raise ValueError(f"Uncleared NoQuarter asset bytes in {pk3}: {name}")
        for path in media:
            name = path.removeprefix("pak/")
            try:
                payload = archive.read(name)
            except KeyError as error:
                raise ValueError(f"{pk3.name} is missing combat media {name}") from error
            if payload != (ROOT / path).read_bytes():
                raise ValueError(f"{pk3.name} has unexpected bytes for {name}")
            if path == WATERMARK_MEDIA[0] and hashlib.sha256(payload).hexdigest() != WATERMARK_SHA256:
                raise ValueError(f"{pk3.name} does not contain the approved PARAZIT watermark")
            if path == AI_WORDMARK_MEDIA[0] and hashlib.sha256(payload).hexdigest() != AI_WORDMARK_SHA256:
                raise ValueError(f"{pk3.name} does not contain the approved PARAZIT AI wordmark")
            if name.startswith("sound/parazit/arsenal/") and name.endswith(".wav"):
                with wave.open(io.BytesIO(payload), "rb") as sound:
                    if (sound.getnchannels(), sound.getsampwidth(), sound.getframerate()) != (1, 2, 22050):
                        raise ValueError(f"{pk3.name} has incompatible WAV format for {name}")
                    if sound.getnframes() < 1:
                        raise ValueError(f"{pk3.name} has empty audio for {name}")
            if name.endswith(".tga"):
                if len(payload) < 18 or payload[2] != 2:
                    raise ValueError(f"{pk3.name} has unsupported or invalid TGA data for {name}")
                width, height = struct.unpack_from("<HH", payload, 12)
                depth = payload[16]
                if not width or not height or depth not in (24, 32):
                    raise ValueError(f"{pk3.name} has invalid TGA dimensions/depth for {name}")
                expected_size = 18 + payload[0] + width * height * (depth // 8)
                if len(payload) < expected_size:
                    raise ValueError(f"{pk3.name} has truncated TGA data for {name}")


def module_bytes(path):
    if path.name.endswith("_mac"):
        with zipfile.ZipFile(path) as bundle:
            if bundle.testzip() is not None:
                raise ValueError(f"Invalid macOS bundle: {path}")
            return bundle.read(f"{path.name}.bundle/Contents/MacOS/{path.name}")
    return path.read_bytes()


def package():
    output = Path("release")
    root = output / "parazit-multiplatform"
    mod = root / "parazit"
    release_version = version()
    prefix = f"PARAZIT-Mod-{release_version}"
    pk3 = output / f"parazit-{release_version}.pk3"
    full = output / f"{prefix}-Full.zip"
    config = output / f"{prefix}-Server-Configs.zip"

    staged = stage(mod, strict_private=True)
    check_private(mod)
    staged.append(mod / "server-private.cfg")
    for filename in ("README.md", "LICENSE", "AUTHORS", "THIRD_PARTY_NOTICES.md",
                     "SUPPORT.md", "docs/MAP_ROTATION_2.3.7.md",
                     "docs/MAP_VOTING_2.3.6.md"):
        source = ROOT / filename
        target = mod / source.name
        shutil.copyfile(source, target)
        staged.append(target)
    source_archive = output / f"{prefix}-Source.zip"
    notices = stage_notices(output / "license-notices", official=True, source_archive=source_archive)
    for name, source in notices.items():
        target = mod / name
        shutil.copyfile(source, target)
        if target not in staged:
            staged.append(target)
    entries = []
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
    notice_entries = [(f"docs/licenses/{name}", path) for name, path in notices.items()]
    entries.extend(notice_entries)

    client_modules = set()
    modules_by_platform = {}
    server_entries = []
    for platform in PLATFORMS:
        modules = []
        for stem in ("cgame", "ui", "qagame"):
            candidates = [p for p in (root / platform).iterdir() if p.is_file() and
                          p.name.startswith((stem, f"lib{stem}"))]
            if len(candidates) != 1:
                raise ValueError((platform, stem, candidates))
            source = candidates[0]
            if source.is_symlink() or release_version.encode("ascii") not in module_bytes(source):
                raise ValueError(f"Missing expected version in {source}")
            modules.append(source)
            if platform == "linux-musl-x64":
                continue
            if stem == "qagame":
                server_entries.append((f"parazit/{source.name}", source))
            else:
                if source.name in client_modules:
                    raise ValueError(f"Repeated client module: {source.name}")
                client_modules.add(source.name)
                entries.append((source.name, source))
        modules_by_platform[platform] = modules

    expected = 2 * len([platform for platform in PLATFORMS if platform != "linux-musl-x64"])
    if len(client_modules) != expected:
        raise ValueError(f"Expected {expected} client modules, found {len(client_modules)}")
    # ET resolves virtual paths without regard to case on all platforms.
    paths = {}
    for name, _ in entries:
        key = name.replace("\\", "/").casefold()
        if key in paths:
            raise ValueError(f"Conflicting PK3 paths: {paths[key]} and {name}")
        paths[key] = name
    create_zip(pk3, entries)
    verify_combat_media(pk3)
    configs = [(filepath.relative_to(root).as_posix(), filepath) for filepath in staged]
    configs.extend([
        ("linux/parazit-server@.service", ROOT / "pkg/linux/parazit-server@.service"),
        ("linux/CRASH_RECOVERY.md", ROOT / "docs/development/CRASH_RECOVERY.md"),
    ])
    create_zip(config, configs)

    binaries = [(f"{platform}/{source.name}", source)
                for platform, modules in modules_by_platform.items() for source in modules]
    platform_packages = []
    for platform, modules in modules_by_platform.items():
        name = "macOS" if platform == "macos" else platform.replace("/", "-")
        target = output / f"{prefix}-{name}.zip"
        create_zip(target, [(source.name, source) for source in modules] + notice_entries)
        platform_packages.append(target)

    # Optional art ships separately from the executable/client PK3. Keep the
    # original filename so existing installs do not accumulate two copies.
    levelshots = build_levelshots(root / "optional" / PACKAGE_NAME)
    levelshots_download = output / f"{prefix}-Levelshots.zip"
    create_zip(levelshots_download, [(f"parazit/{levelshots.name}", levelshots), ("ASSET_LICENSE.txt", ROOT / "ASSET_LICENSE.txt"), ("THIRD_PARTY_NOTICES.md", ROOT / "THIRD_PARTY_NOTICES.md")])
    create_zip(full, configs + server_entries + binaries + [
        (f"parazit/{pk3.name}", pk3), (f"parazit/{levelshots.name}", levelshots)])
    platform_packages.append(levelshots_download)
    aggregates = {
        "Windows": ("windows-x86", "windows-x64"),
        "Linux": ("linux-x86", "linux-x64", "linux-arm64", "linux-musl-x64"),
        "Android": tuple(platform for platform in PLATFORMS if platform.startswith("android/")),
        "WebAssembly": ("wasm32",),
    }
    for name, platforms in aggregates.items():
        members = [(f"{platform}/{source.name}", source)
                   for platform in platforms for source in modules_by_platform[platform]]
        if name == "Linux":
            target = output / f"{prefix}-{name}.tar.gz"
            create_tar_gz(target, members + notice_entries)
        else:
            target = output / f"{prefix}-{name}.zip"
            create_zip(target, members + notice_entries)
        platform_packages.append(target)

    documentation = output / f"{prefix}-Documentation.zip"
    # Keep staged relative paths: several languages ship an index.md and the
    # server package also carries root-level copies of docs pages.
    pages = [(path.relative_to(mod).as_posix(), path)
             for path in staged if path.suffix in {".md", ".txt", ".svg", ".png", ".jpg", ".json"}]
    create_zip(documentation, pages)
    platform_packages.append(documentation)
    assets = sorted([pk3, full, config, source_archive, *platform_packages])
    sums = output / "SHA256SUMS.txt"
    sums.write_text("".join(f"{file_sha256(path)}  {path.name}\n"
                            for path in assets), encoding="utf-8", newline="\n")
    from check_license_compliance import check_packages
    import os
    check_packages(output, os.environ["GITHUB_SHA"])
    print(f"Verified {pk3}: {len(client_modules)} client modules, {len(PLATFORMS)} platform packages")


if __name__ == "__main__":
    package()
