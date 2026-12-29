#!/usr/bin/env python3
"""Synchronize owned Wiki pages from canonical documentation at an exact commit.

Run in a separate checked-out Wiki worktree. No external requests or credentials
are handled by this script. The workflow verifies a fresh remote checkout.
"""
import argparse
from pathlib import Path, PurePosixPath
import posixpath
import re

ROOT = Path(__file__).resolve().parents[1]
LANGUAGES = {"en": "English", "de": "Deutsch", "ro": "Română",
             "hu": "Magyar", "pl": "Polski", "fr": "Français"}
MANAGED = "<!-- Managed by PARAZIT Wiki Auto Sync -->"
START = "<!-- PARAZIT managed help center start -->"
END = "<!-- PARAZIT managed help center end -->"
LINK = re.compile(r'(?<!!)\[([^\]\n]+)\]\(([^)\s]+)\)')
IMAGE_MD = re.compile(r'!\[([^\]\n]*)\]\(([^)\s]+)\)')
IMAGE_HTML = re.compile(r'(<img\b[^>]*\bsrc=")([^"]+)(")', re.IGNORECASE)
RAW = "https://raw.githubusercontent.com/gavrila/PARAZIT-Mod"
SOURCES = {
    **{f"PARAZIT-{lang.upper()}": f"docs/{lang}/index.md" for lang in LANGUAGES},
    "PARAZIT-Changelog": "CHANGELOG.md",
    "PARAZIT-Release-Notes-4.0.0": "docs/RELEASE_NOTES_4_0_0.md",
    "PARAZIT-4.0.0-Visual-Overview": "docs/VISUAL_OVERVIEW_4_0_0.md",
    "PARAZIT-Installation": "docs/SERVER_SETUP.md",
    "PARAZIT-Server-CVARs": "docs/SERVER_CVARS.md",
    "PARAZIT-Client-CVARs": "docs/CLIENT_CVARS.md",
    "PARAZIT-CVAR-History": "docs/CVAR_HISTORY.md",
    "PARAZIT-Configuration": "docs/CONFIGURATION_GUIDE.md",
    "PARAZIT-Funny-Bot": "docs/FUNNY_BOT.md",
    "PARAZIT-AI-Runtime": "docs/AI_RUNTIME.md",
    "PARAZIT-AI-Assistant": "docs/AI_ASSISTANT.md",
    "PARAZIT-AI-Ollama": "docs/AI_OLLAMA.md",
    "PARAZIT-Human-AI": "docs/HUMAN_AI.md",
    "PARAZIT-AI-4.1.1": "docs/AI_411_FEATURES.md",
"Advanced-Gameplay-4.2.0": "docs/ADVANCED_GAMEPLAY_4.2.0.md",
"PARAZIT-Release-Notes-4.2.0": "docs/RELEASE_NOTES_4.2.0.md",
    "PARAZIT-Gameplay": "docs/GAME_MODES.md",
    "PARAZIT-PRZAC": "docs/PRZAC.md",
    "PARAZIT-Build-Instructions": "docs/BUILD_CURRENT.md",
    "PARAZIT-Testing-and-QA": "docs/MANUAL_GAMEPLAY_TESTS.md",
    "PARAZIT-Development-Status": "docs/development/post-3.0-roadmap.md",
}
WIKI = "https://github.com/gavrila/PARAZIT-Mod/wiki/"
REPO = "https://github.com/gavrila/PARAZIT-Mod"


def rewrite_links(content, source, sha):
    inverse = {path: title for title, path in SOURCES.items()}
    def normalize(target):
        if target.startswith(("#", "https://", "http://", "mailto:", "data:")):
            return None
        path, sep, fragment = target.partition("#")
        normalized = posixpath.normpath(posixpath.join(str(PurePosixPath(source).parent), path))
        if normalized.startswith("../") or normalized.startswith("/"):
            raise ValueError(f"Unresolved wiki source link: {source}: {target}")
        return normalized, sep, fragment
    def replace(match):
        label, target = match.groups()
        normalized = normalize(target)
        if normalized is None:
            return match.group()
        path, sep, fragment = normalized
        if path in inverse:
            url = WIKI + inverse[path]
        else:
            url = f"{REPO}/blob/{sha}/{path}"
        return f"[{label}]({url}{sep}{fragment})"
    def replace_image(match):
        label, target = match.groups()
        normalized = normalize(target)
        if normalized is None:
            return match.group()
        path, _, _ = normalized
        return f"![{label}]({RAW}/{sha}/{path})"
    def replace_html_image(match):
        prefix, target, suffix = match.groups()
        normalized = normalize(target)
        if normalized is None:
            return match.group()
        path, _, _ = normalized
        return f"{prefix}{RAW}/{sha}/{path}{suffix}"
    def render_part(part):
        part = IMAGE_MD.sub(replace_image, part)
        part = IMAGE_HTML.sub(replace_html_image, part)
        return LINK.sub(replace, part)
    # Preserve code examples, which can include literal Markdown syntax.
    parts = re.split(r"(^\s*```[^\n]*\n)", content, flags=re.M)
    fenced = False
    for i, part in enumerate(parts):
        if i % 2:
            fenced = not fenced
        elif not fenced:
            parts[i] = render_part(part)
    return "".join(parts)


def render(sha):
    if not re.fullmatch(r"[a-f0-9]{40}", sha):
        raise ValueError("An exact source commit SHA is required")
    pages = {}
    for title, source in SOURCES.items():
        content = (ROOT / source).read_text(encoding="utf-8")
        pages[title + ".md"] = (f"{MANAGED}\n\n"
            f"[Canonical source]({REPO}/blob/{sha}/{source}) · "
            f"[Help center]({WIKI}PARAZIT-Help-Center)\n\n"
            + rewrite_links(content, source, sha))
    nav = [MANAGED, "", "# PARAZIT-Mod — Help center", "",
           f"[Source revision]({REPO}/commit/{sha})", "",
           "## Language / Sprache / Limbă / Nyelv / Język / Langue", ""]
    nav.extend(f"- [{name}]({WIKI}PARAZIT-{lang.upper()})" for lang, name in LANGUAGES.items())
    nav.extend(["", "## Technical reference (EN)", ""])
    nav.extend(f"- [{title.removeprefix('PARAZIT-').replace('-', ' ')}]({WIKI}{title})"
               for title in SOURCES if title not in {f"PARAZIT-{lang.upper()}" for lang in LANGUAGES})
    nav.extend(["", f"[Downloads]({REPO}/releases)", ""])
    pages["PARAZIT-Help-Center.md"] = "\n".join(nav)
    return pages


def synchronize(destination, sha, check=False):
    pages = render(sha)
    for name, content in pages.items():
        path = destination / name
        if path.exists() and not path.read_text(encoding="utf-8").startswith(MANAGED):
            raise ValueError(f"Refusing to overwrite unmanaged Wiki page: {name}")
        if check:
            if not path.is_file() or path.read_text(encoding="utf-8") != content:
                raise ValueError(f"Wiki verification failed: {name}")
        else:
            path.write_text(content, encoding="utf-8", newline="\n")
    home = destination / "Home.md"
    current = home.read_text(encoding="utf-8") if home.exists() else "# PARAZIT-Mod\n"
    section = (START + "\n\n" + f"## [PARAZIT-Mod Help Center]({WIKI}PARAZIT-Help-Center)\n\n"
               + " · ".join(f"[{name}]({WIKI}PARAZIT-{lang.upper()})" for lang, name in LANGUAGES.items())
               + "\n\n" + END)
    if current.count(START) != current.count(END) or current.count(START) > 1:
        raise ValueError("Ambiguous managed Home navigation; preserving Home")
    if check:
        if section not in current:
            raise ValueError("Wiki Home language navigation is missing")
    else:
        if START in current:
            original = re.escape(START) + r".*?" + re.escape(END)
            current = re.sub(original, lambda _: section, current, flags=re.S)
        else:
            current = current.rstrip() + "\n\n" + section + "\n"
        home.write_text(current, encoding="utf-8", newline="\n")
    print(f"{'Verified' if check else 'Rendered'} {len(pages)} managed Wiki pages and Home for {sha}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=Path)
    parser.add_argument("sha")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    synchronize(args.destination, args.sha, args.check)
