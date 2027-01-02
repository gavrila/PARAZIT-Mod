#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
"""Supply license notices and source identifiers in all mod packages."""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
REPO = "https://github.com/gavrila/PARAZIT-Mod"
NOTICES = {
    "LICENSE": "LICENSE",
    "LICENSE-README.md": "LICENSES/README.md",
    "ET-COPYING.txt": "LICENSES/ET-COPYING.txt",
    "APACHE-2.0-HISTORICAL.txt": "LICENSES/APACHE-2.0-HISTORICAL.txt",
    "AUTHORS": "AUTHORS",
    "THIRD_PARTY_NOTICES.md": "THIRD_PARTY_NOTICES.md",
    "ASSET_LICENSE.txt": "ASSET_LICENSE.txt",
    "LICENSING.md": "docs/LICENSING.md",
    "JSONCPP-LICENSE.txt": "src/jsoncpp/LICENSE",
    "SQLITE-PUBLIC-DOMAIN.txt": "LICENSES/SQLITE-PUBLIC-DOMAIN.txt",
    "LUA-COPYRIGHT.h": "src/lua/lua.h",
}


def git(*args):
    return subprocess.check_output(["git", "-C", str(ROOT), *args], text=True).strip()


def stage_notices(destination, *, official=False, source_archive=None):
    """Return a map of notice names to files; never claim dirty source is exact."""
    destination = Path(destination)
    destination.mkdir(parents=True, exist_ok=True)
    try:
        sha = git("rev-parse", "HEAD")
        dirty = bool(git("status", "--porcelain", "--untracked-files=no"))
    except (OSError, subprocess.CalledProcessError):
        sha, dirty = "unknown", True
    if not re.fullmatch(r"[a-f0-9]{40}", sha):
        sha, dirty = "unknown", True
    if official and (dirty or os.environ.get("GITHUB_SHA") != sha or not source_archive):
        raise ValueError("CI release packaging requires a clean exact checkout and source archive")
    if official:
        # git archive excludes ignored build products and local/private data.
        subprocess.run(["git", "-C", str(ROOT), "archive", "--format=zip",
                        "--prefix=PARAZIT-Mod-source/", "-o",
                        str(Path(source_archive).resolve()), sha], check=True)
    files = {}
    for target, source in NOTICES.items():
        path = destination / target
        shutil.copyfile(ROOT / source, path)
        files[target] = path
    note = destination / "SOURCE-CODE.txt"
    note.write_text(
        "PARAZIT-Mod Corresponding Source\n"
        f"Repository: {REPO}\nCheckout: {sha}\n"
        + (f"Source archive: {Path(source_archive).name}\n"
           f"Source checkout: {REPO}/tree/{sha}\n"
           f"Source download: {REPO}/archive/{sha}.zip\n"
           "CI build checkout is identified above; verify the release checksums.\n"
           if official else
           "LOCAL DEVELOPMENT PACKAGE: binary/source correspondence not certified.\n"
           "Do not redistribute as an official release. Use the exact CI source archive.\n"),
        encoding="utf-8", newline="\n",
    )
    files[note.name] = note
    return files


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    stage_notices(args.destination)
