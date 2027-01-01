#!/usr/bin/env python3
"""Package local native/WASM builds with client PK3 and loose server defaults."""

import argparse
import hashlib
from pathlib import Path
import re
import shutil
import zipfile

from package_ci import verify_combat_media
from distribution_licenses import stage_notices
from stage_server_files import ROOT, private_template, stage, version

PLATFORMS = {
    "windows-x86": ("build/msvc-x86/{kind}/Release/{stem}_mp_x86.dll",),
    "windows-x64": ("build/msvc-x64/{kind}/Release/{stem}_mp_x64.dll",),
    "linux-x86": ("build.linux-release/{kind}/{stem}.mp.i386.so",),
    "linux-x64": ("build.linux64-release/{kind}/{stem}.mp.x86_64.so",),
    "wasm32": ("build.wasm-release/{kind}/{stem}.mp.wasm32.so",),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT / "release")
    parser.add_argument("--platforms", nargs="+", choices=PLATFORMS, default=list(PLATFORMS))
    parser.add_argument("--musl", type=Path, help="Optional directory with matching Alpine/musl modules")
    args = parser.parse_args()
    release_version = version()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    folder = output / ("parazit-" + release_version)
    folder.mkdir(exist_ok=True)

    modules = []
    for platform in args.platforms:
        for kind, stem in (("game", "qagame"), ("cgame", "cgame"), ("ui", "ui")):
            source = ROOT / PLATFORMS[platform][0].format(kind=kind, stem=stem)
            if not source.is_file() or release_version.encode() not in source.read_bytes():
                raise ValueError(f"Missing or mismatched version: {source}")
            modules.append(source)
    files = stage(folder)
    # Match the official CI media-license notices in both local and CI releases.
    for source, name in (
        (ROOT / "LICENSE", "LICENSE"),
        (ROOT / "THIRD_PARTY_NOTICES.md", "THIRD_PARTY_NOTICES.md"),
    ):
        target = folder / name
        shutil.copyfile(source, target)
        files.append(target)
    notices = stage_notices(folder)
    for path in notices.values():
        if path not in files:
            files.append(path)
    # 3.7.0 companion services (Discord webhook, Live Web Admin, watchdog, RCON).
    services_root = ROOT / "services" / "parazit_services"
    if services_root.is_dir():
        for source in sorted(services_root.glob("*.py")):
            target = folder / "services" / "parazit_services" / source.name
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(source, target)
            files.append(target)
        readme = folder / "services" / "README.md"
        readme.parent.mkdir(parents=True, exist_ok=True)
        readme.write_text(
            "PARAZIT-Mod companion services (Python 3 standard library only):\n"
            "  python -m parazit_services.webadmin --help\n"
            "  python -m parazit_services.discord --help\n"
            "  python -m parazit_services.watchdog --help\n"
            "Run from this services/ directory or add it to PYTHONPATH. Configure\n"
            "credentials through environment variables or private files, never in\n"
            "shared configuration. See docs/SERVER_MANAGEMENT.md.\n", encoding="utf-8")
        files.append(readme)
    blank_private = private_template().encode("utf-8")
    for source in modules:
        target = folder / source.name
        shutil.copy2(source, target)
        files.append(target)

    pk3 = folder / ("parazit-" + release_version + ".pk3")
    with zipfile.ZipFile(pk3, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        for source in sorted((ROOT / "pak").rglob("*")):
            if not source.is_file():
                continue
            if source.is_symlink():
                raise ValueError(f"Unexpected symlink in PK3: {source}")
            relative = source.relative_to(ROOT / "pak")
            if relative.parts[0].lower() in ("antirush", "vpn", "jxac", "przac") or source.suffix.lower() in (".sqlite", ".db", ".log", ".cache", ".bak") or source.name.lower() in ("server.cfg", "server-private.cfg", "parazit.cfg", "xmod.cfg"):
                raise ValueError(f"Server configuration/runtime data must not be packaged in a PK3: {relative}")
            if any(part.startswith(".") for part in relative.parts) or relative.as_posix() in ("pak.defs", "pak.rules"):
                continue
            archive.write(source, relative.as_posix())
        archive.writestr("parazit-" + release_version + ".dat", "")
        for source, name in (
            (ROOT / "docs/development/ASSET_MANIFEST.md", "PARAZIT-ASSET-MANIFEST.md"),
            (ROOT / "LICENSE", "PARAZIT-LICENSE.txt"),
            (ROOT / "ASSET_LICENSE.txt", "PARAZIT-ASSET-LICENSE.txt"),
            (ROOT / "THIRD_PARTY_NOTICES.md", "PARAZIT-THIRD-PARTY-NOTICES.md"),
        ):
            archive.write(source, "docs/" + name)
        for name, source in notices.items():
            archive.write(source, "docs/licenses/" + name)
        for source in modules:
            if not source.name.startswith("qagame"):
                archive.write(source, source.name)
    verify_combat_media(pk3)
    files.append(pk3)

    install = folder / "INSTALL.txt"
    install.write_text(
        f"PARAZIT-Mod {release_version}\n\n"
        "Stop the server/game and back up your configuration and databases. Replace the old PARAZIT-Mod PK3 "
        "with the new PK3 and install the matching qagame module. Update clients and servers together. "
        "Do not keep the old PARAZIT-Mod PK3 alongside the new one. For a browser client, update the separately hosted WASM modules too.\n\n"
        "Copy the loose antirush/ and przac/ folders beside qagame in your server's fs_game directory. "
        "Antirush and PRZAC rules are server files and are deliberately absent from the PK3. "
        "The local MD5 denylist is przac/przac_md5.cfg; reload it with !przac_reload. "
        "Updated Windows clients also run the bundled compound memory check when przac_enable and przac_moduleScan are enabled. "
        "Use !przac_status for reported scan coverage; see PRZAC.md for validation limits. "
        "For a new server, copy server.cfg, parazit.cfg and the blank server-private.cfg there too. For an existing server, merge settings "
        "without overwriting existing private config, edited map rules, GUID permissions, caches or databases. "
        "Launch with +set fs_game parazit +set dedicated 2 +exec server.cfg. "
        "server.cfg owns host/engine settings, parazit.cfg owns mod settings, and server-private.cfg owns passwords/API keys. "
        "Each setting is assigned once. The private file is loaded automatically after parazit.cfg and before map startup. "
        "The shipped private file is always blank; preserve your existing credentials during updates. "
        "See SERVER_SETUP.md, ANTIRUSH.md, VPN_BLOCKER.md, PRZAC.md and SERVER_MANAGEMENT.md.\n"
        "Optional 3.7.0 companion services are in services/parazit_services (Live Web Admin, Discord, watchdog).\n\n"
        "Platforms: " + ", ".join(args.platforms) + ".\n"
        "Linux glibc modules require matching libcurl.so.4 and CA certificates. WASM server builds do not perform VPN lookups. "
        "Optional linux-musl-x64 modules are separate replacements for a matching musl engine. "
        "macOS and Linux ARM64 builds are supplied by GitHub Actions, not this local packager.\n",
        encoding="utf-8", newline="\n")
    files.append(install)
    checksums = folder / "SHA256SUMS.txt"
    checksums.write_text("".join(hashlib.sha256(p.read_bytes()).hexdigest() + "  " +
                                 p.relative_to(folder).as_posix() + "\n" for p in sorted(files)) +
                         hashlib.sha256(blank_private).hexdigest() + "  server-private.cfg\n",
                         encoding="utf-8", newline="\n")
    files.append(checksums)
    musl_files = []
    if args.musl:
        for source in sorted(args.musl.glob("*.so")):
            if not re.fullmatch(r"(?:qagame|cgame|ui)\.mp\.x86_64\.so", source.name):
                raise ValueError(f"Unexpected musl module name: {source}")
            if release_version.encode() not in source.read_bytes():
                raise ValueError(f"Mismatched musl module version: {source}")
            musl_files.append(source)
        if not musl_files:
            raise ValueError(f"No musl modules in {args.musl}")
    archive_path = output / ("parazit-" + release_version + ".zip")
    with zipfile.ZipFile(archive_path, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        # Manifest, not directory traversal: stale/private local output never enters the ZIP.
        for source in sorted(files):
            archive.write(source, "parazit/" + source.relative_to(folder).as_posix())
        archive.write(ROOT / "pkg/linux/parazit-server@.service", "linux/parazit-server@.service")
        archive.write(ROOT / "docs/development/CRASH_RECOVERY.md", "linux/CRASH_RECOVERY.md")
        archive.writestr("parazit/server-private.cfg", blank_private)
        for source in musl_files:
            archive.write(source, "linux-musl-x64/" + source.name)
        if musl_files:
            archive.writestr("linux-musl-x64/SHA256SUMS.txt", "".join(
                hashlib.sha256(source.read_bytes()).hexdigest() + "  " + source.name + "\n"
                for source in musl_files))
    with zipfile.ZipFile(pk3) as archive:
        assert archive.testzip() is None
        assert not any(name.startswith(("antirush/", "przac/")) for name in archive.namelist())
        for source in modules:
            if not source.name.startswith("qagame"):
                assert archive.read(source.name) == source.read_bytes()
    with zipfile.ZipFile(archive_path) as archive:
        assert archive.testzip() is None
        assert "parazit/server.cfg" in archive.namelist() and "parazit/parazit.cfg" in archive.namelist()
        assert archive.read("parazit/server-private.cfg") == blank_private
        assert "parazit/antirush/antirush.cfg" in archive.namelist()
        assert archive.read("parazit/przac/przac_md5.cfg") == (ROOT / "pkg/przac/przac_md5.cfg").read_bytes()
        assert sum(name.startswith("parazit/antirush/maps/") for name in archive.namelist()) == 30
        assert not any(name.startswith("parazit/vpn/") or name.endswith((".sqlite", ".db", ".log", ".cache", ".bak")) for name in archive.namelist())
    print(f"Verified {archive_path}: {len(modules)} modules; server.cfg, parazit.cfg, blank server-private.cfg and 30 loose Antirush map presets")


if __name__ == "__main__":
    main()
