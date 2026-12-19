#!/usr/bin/env python3
"""Track registered CVARs and public policy from each published milestone since 2.3.5."""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile
import re
import generate_server_configs as server
import generate_client_reference as client

ROOT = Path(__file__).resolve().parents[1]
TAGS = ("v2.3.5", "v2.4.5", "v2.5.2", "v2.5.3", "v2.6.0", "v3.0.0", "v3.1.0")
SNAPSHOT = ROOT / "build-tools/cvar_release_snapshots.json"
TARGET = ROOT / "docs/CVAR_HISTORY.md"


def git(*args):
    return subprocess.check_output(["git", "-C", str(ROOT), *args])


def collect(root):
    old_server, old_client = server.ROOT, client.ROOT
    try:
        server.ROOT = client.ROOT = root
        inventory = {}
        def add(kind, name, value):
            inventory.setdefault((kind, name.lower()), set()).add(value)
        for row in server.registrations():
            if row.name.lower() not in server.PRIVATE_CVARS:
                add("Server registration", row.name, row.default)
        for name, value, flags, source in client.registrations(root):
            if name.lower() not in server.PRIVATE_CVARS:
                add("Client registration", name, value)
        for filename in ("server.cfg.m4", "parazit.cfg.m4"):
            text = (root / "pkg" / filename).read_text(encoding="utf-8-sig")
            for name, value in re.findall(r'^\s*seta?\s+(\w+)\s+"([^"\r\n]*)"\s*(?://[^\n]*)?$', text, re.M | re.I):
                if name.lower() not in server.PRIVATE_CVARS:
                    add(filename.removesuffix(".m4"), name, value)
        for key, (name, value) in client.policy().items():
            add("Client policy", name, value)
        return [[kind, name, sorted(values)] for (kind, name), values in sorted(inventory.items())]
    finally:
        server.ROOT, client.ROOT = old_server, old_client


def snapshot():
    result = {}
    for tag in TAGS:
        sha = git("rev-parse", tag + "^{commit}").decode().strip()
        paths = {
            "src/game/g_main.cpp": "src/game/g_main.cpp",
            "src/game/static.cpp": "src/game/static.cpp",
            "src/cgame/cg_main.cpp": "src/cgame/cg_main.cpp",
            "src/cgame/static.cpp": "src/cgame/static.cpp",
            "src/ui/ui_main.cpp": "src/ui/ui_main.cpp",
            "src/bgame/bg_public.h": "src/bgame/bg_public.h",
            "src/game/g_parazit.h": "src/game/g_xmod.h" if tag == "v2.3.5" else "src/game/g_parazit.h",
            "src/bgame/parazit_compat.h": "src/bgame/bg_xmod.h" if tag == "v2.3.5" else "src/bgame/parazit_compat.h",
            "pkg/server.cfg.m4": "pkg/server.cfg.m4",
            "pkg/parazit.cfg.m4": "pkg/parazit.cfg.m4",
            "pkg/przac/przac_forcecvar.cfg": "pkg/jxac/jxac_forcecvar.cfg" if tag == "v2.3.5" else "pkg/przac/przac_forcecvar.cfg",
        }
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            for path, origin in paths.items():
                target = root / path
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_bytes(git("show", f"{sha}:{origin}"))
            result[tag] = {"commit": sha, "rows": collect(root)}
        print(f"Captured {tag}: {len(result[tag]['rows'])} public setting records.")
    SNAPSHOT.write_text(json.dumps(result, ensure_ascii=False, separators=(",", ":"), sort_keys=True) + "\n", encoding="utf-8")


def render():
    saved = json.loads(SNAPSHOT.read_text(encoding="utf-8"))
    if set(saved) != set(TAGS):
        raise ValueError("Historical snapshot versions are incomplete")
    current = collect(ROOT)
    data = {tag: {(kind, name): values for kind, name, values in saved[tag]["rows"]} for tag in TAGS}
    from stage_server_files import version
    current_version = version()
    data[current_version] = {(kind, name): values for kind, name, values in current}
    versions = (*TAGS, current_version)
    keys = sorted(set().union(*(set(entry) for entry in data.values())))
    lines = ["# CVAR history since 2.3.5", "", f"Source-derived public settings at every captured release milestone and the current {current_version} source. The names are case-insensitive; rows distinguish module registrations, shipped configuration values and enforced client policy. Multiple defaults reflect separate registration sites. A dash means not found in that source at that milestone, not proof the engine lacks the CVAR. Intermediate untagged commits and runtime overrides are not represented. Private credentials are excluded.", "", "## Source revisions", ""]
    for tag in TAGS:
        sha = saved[tag]["commit"]
        lines.append(f"- [{tag}](https://github.com/gavrila/PARAZIT-Mod/tree/{sha}): `{sha}`")
    lines += ["", "## Current full references", "", "[Server CVARs](SERVER_CVARS.md) · [Client CVARs and PRZAC policy](CLIENT_CVARS.md)", ""]
    for kind in sorted({k[0] for k in keys}):
        rows = [k for k in keys if k[0] == kind]
        lines += [f"## {kind}", "", "| CVAR | " + " | ".join(versions) + " |", "| --- | " + " | ".join("---" for _ in versions) + " |"]
        for key in rows:
            vals = []
            for v in versions:
                a = data[v].get(key)
                vals.append(" / ".join(client.code(x) for x in a) if a is not None else "—")
            lines.append(f"| {client.code(key[1])} | " + " | ".join(vals) + " |")
        lines.append("")
    print(f"Verified {len(keys)} historical setting/policy records through {current_version}.")
    return "\n".join(lines).rstrip()+"\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--capture", action="store_true", help="Refresh snapshots from immutable local release tags.")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    if args.capture:
        snapshot()
    content = render()
    if args.check:
        if TARGET.read_text(encoding="utf-8") != content:
            raise SystemExit("CVAR_HISTORY.md is stale")
    else:
        TARGET.write_text(content, encoding="utf-8")
