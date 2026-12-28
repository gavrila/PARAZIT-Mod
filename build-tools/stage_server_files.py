#!/usr/bin/env python3
"""Stage public, loose server configuration files outside the client PK3."""

import argparse
import importlib.util
from pathlib import Path
import re
import shutil
import sys

from generate_server_configs import PRIVATE_CVARS, active_settings, validate_templates
from generate_client_reference import policy

ROOT = Path(__file__).resolve().parents[1]


def version():
    text = (ROOT / "project/info.db").read_text(encoding="utf-8")
    return ".".join(re.search(rf"^version{part}\s*=\s*(\d+)", text, re.M)[1]
                    for part in ("Major", "Minor", "Point"))


def render_config(source):
    # These cfg templates use only project title substitution, no m4 logic.
    # Keep the normal GNU/m4 build and Python/CI packaging output equivalent.
    text = source.read_text(encoding="utf-8-sig")
    lines = [line for line in text.splitlines()
             if not line.startswith(("changequote(", "include(", "dnl"))]
    result = "\n".join(lines).replace("__title", "PARAZIT-Mod " + version()) + "\n"
    if re.search(r"__\w+|<<|>>|\bdnl\b", result):
        raise ValueError(f"Unsupported template directive in {source}; update renderer")
    return result


def private_template():
    result = render_config(ROOT / "pkg/server-private.cfg.m4")
    values = active_settings(result)
    if set(values) != PRIVATE_CVARS or any(values.values()):
        raise ValueError("Private release template must contain the configured private settings with empty values")
    return result


def check_private(destination):
    target = Path(destination) / "server-private.cfg"
    if target.is_symlink() or not target.is_file() or target.read_text(encoding="utf-8-sig") != private_template():
        raise ValueError("Existing server-private.cfg is not the blank release template. It was preserved; use a fresh release staging directory.")


def prepare_private(destination, strict=False):
    target = Path(destination) / "server-private.cfg"
    target.parent.mkdir(parents=True, exist_ok=True)
    if target.exists() or target.is_symlink():
        if strict:
            check_private(destination)
        return False
    # Exclusive creation also preserves a file created concurrently by the user.
    with target.open("x", encoding="utf-8", newline="\n") as output:
        output.write(private_template())
    return True


def stage(destination, strict_private=False):
    validate_templates()
    policy()
    destination = Path(destination)
    destination.mkdir(parents=True, exist_ok=True)
    prepare_private(destination, strict=strict_private)
    files = []
    for name in ("server.cfg", "parazit.cfg"):
        target = destination / name
        target.write_text(render_config(ROOT / "pkg" / (name + ".m4")), encoding="utf-8", newline="\n")
        files.append(target)
    # server-private.cfg is deliberately absent from the returned file manifest.
    # Local ZIP creation writes a fresh blank template directly into the archive,
    # even if an existing private file was preserved in this output directory.
    # Explicit public-file allowlist: never copy a live server's keys, ACLs,
    # edited rules, caches, logs, databases or backup files into a release.
    inputs = [ROOT / "pkg/antirush/antirush.cfg", ROOT / "pkg/parazit-bind.cfg"]
    inputs += sorted((ROOT / "pkg/antirush/maps").glob("*.cfg"))
    inputs += sorted((ROOT / "pkg/przac").glob("*.cfg"))
    inputs += sorted((ROOT / "pkg/mapscripts").glob("*.script"))
    inputs += [ROOT / "pkg/commands.db.sample"]
    for source in inputs:
        target = destination / source.relative_to(ROOT / "pkg")
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        files.append(target)
        if source.parent.name == "przac":
            factory = target.parent / "defaults" / target.name
            factory.parent.mkdir(exist_ok=True)
            shutil.copy2(source, factory)
            files.append(factory)
    for source in (ROOT / "CHANGELOG.md", ROOT / "ASSET_LICENSE.txt",
                   ROOT / "docs/ANTIRUSH.md",
                    ROOT / "docs/VPN_BLOCKER.md", ROOT / "docs/PRZAC.md",
                    ROOT / "docs/SERVER_SETUP.md", ROOT / "docs/SERVER_CVARS.md",
                    ROOT / "docs/SERVER_MANAGEMENT.md", ROOT / "docs/ROADMAP_FEATURES.md",
                    ROOT / "docs/WWII_ARSENAL.md", ROOT / "docs/FUNNY_BOT.md",
                    ROOT / "docs/development/4.0.5-funny-bot-names.md",
                    ROOT / "docs/LOCAL_ASSET_IMPORT.md",
                    ROOT / "docs/development/ASSET_MANIFEST.md"):
        target = destination / source.name
        shutil.copy2(source, target)
        files.append(target)
    # Include the operator guides and full current/historical reference in the
    # loose server package; keep the directory structure for relative links.
    # No generated HTML or web service belongs in the client PK3.
    documentation = [ROOT / "docs" / name for name in (
        "index.md", "CONFIGURATION_GUIDE.md", "SERVER_SETUP.md",
        "SERVER_CVARS.md", "CLIENT_CVARS.md", "CVAR_HISTORY.md",
        "FUNNY_BOT.md", "AI_RUNTIME.md", "AI_ASSISTANT.md", "AI_OLLAMA.md",
        "HUMAN_AI.md", "development/4.0.5-funny-bot-names.md",
        "PRZAC.md", "GAME_MODES.md", "BUILD_CURRENT.md", "WIKI_NAVIGATION.md",
        "SERVER_MANAGEMENT.md", "ROADMAP_FEATURES.md",
        "VISUAL_OVERVIEW_4_0_0.md", "RELEASE_NOTES_4_0_0.md",
    )]
    documentation += [ROOT / "docs" / lang / "index.md"
                      for lang in ("en", "de", "ro", "hu", "pl", "fr")]
    documentation += sorted(path for path in (ROOT / "docs" / "images" / "4.0.0").rglob("*")
                            if path.is_file())
    for source in documentation:
        target = destination / source.relative_to(ROOT)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        files.append(target)
    # Match the offline link in SERVER_SETUP.md using the same source-backed
    # generator as Sphinx, without requiring Sphinx or reading runtime data.
    spec = importlib.util.spec_from_file_location("parazit_release_reference", ROOT / "docs/_ext/parazit_reference.py")
    reference = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = reference
    spec.loader.exec_module(reference)
    target = destination / "_generated/registered-cvars.md"
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(reference.registered_reference(ROOT), encoding="utf-8", newline="\n")
    files.append(target)
    nested = destination / "docs/_generated/registered-cvars.md"
    nested.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(target, nested)
    files.append(nested)
    return files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=Path, help="Release parazit/ directory (not the PK3 staging directory)")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--release", action="store_true", help="Refuse existing private data before a directory-based ZIP/tar release")
    mode.add_argument("--private-only", action="store_true", help="Create the blank private template only if the file does not exist")
    mode.add_argument("--check-private", action="store_true", help="Require an unmodified blank private template; never writes files")
    args = parser.parse_args()
    if args.check_private:
        check_private(args.destination)
        print(f"Private release template verified: {len(PRIVATE_CVARS)} empty private settings")
    elif args.private_only:
        created = prepare_private(args.destination)
        print("Created blank private template" if created else "Preserved existing server-private.cfg")
    else:
        files = stage(args.destination, strict_private=args.release)
        print(f"Staged {len(files)} public server files outside the PK3; existing private credentials preserved in {args.destination}")


if __name__ == "__main__":
    main()
