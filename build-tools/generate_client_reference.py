#!/usr/bin/env python3
"""Generate a client registration and shipped PRZAC policy reference.

A registration default is not necessarily the engine's effective default.
Rows from cgame and UI are kept separate where the same name is registered
twice. This inventory never reads a user's client profile or private cfg.
"""
import argparse
import ast
from pathlib import Path
import re
from generate_server_configs import STRING, without_comments

ROOT = Path(__file__).resolve().parents[1]
FIELDS = ("src/cgame/cg_main.cpp", "src/cgame/static.cpp", "src/ui/ui_main.cpp")
VALUE = rf"(?:{STRING}|\w+)"


def literal(value):
    return ast.literal_eval(value) if value.startswith('"') else f"<{value}>"


def registrations(root=ROOT):
    rows = []
    macros = {}
    for path in ("src/bgame/bg_public.h", "src/bgame/parazit_compat.h"):
        if (root / path).exists():
            for match in re.finditer(r'^#define\s+(\w+)\s+(' + STRING + ')', (root/path).read_text(encoding="utf-8"), re.M):
                macros[match[1]] = ast.literal_eval(match[2])
    def add(source, name, default, flags):
        name = macros.get(name, literal(name))
        if not name or name.startswith("<"):
            if name:
                raise ValueError(f"Unresolved CVAR name: {source}: {name}")
            return
        rows.append((name, literal(default), flags.strip() or "0", source))
    for source in FIELDS:
        text = without_comments((root/source).read_text(encoding="utf-8"))
        if source.endswith("static.cpp"):
            for match in re.finditer(r'\bCvar\s+\w+\s*\(\s*(' + STRING + r')\s*,\s*(' + STRING + r')\s*([^;]*?)\);', text):
                tail = match[3].lstrip()
                add(source, match[1], match[2], tail[1:].split(",", 1)[0] if tail.startswith(",") else "0")
        else:
            start = text.index("cvarTable[] = {")
            end = text.index("\n};", start)
            table = text[start:end]
            pattern = rf'\{{\s*[^,]+,\s*({VALUE})\s*,\s*({VALUE})\s*,\s*([^,}}]+)'
            matches = list(re.finditer(pattern, table))
            if len(matches) != table.count("{") - 1:
                raise ValueError(f"Unparsed registration entry: {source}")
            for match in matches:
                add(source, *match.groups())
            for match in re.finditer(r'trap_Cvar_Register\s*\(\s*NULL\s*,\s*(' + STRING + r')\s*,\s*(' + STRING + r')\s*,\s*([^;)]+)\)', text):
                add(source, *match.groups())
            # Native Evidence Review fields are registered in a single loop.
            for match in re.finditer(r'for\s*\(const char\* field\s*:\s*\{([^}]+)\}\)\s*trap_Cvar_Register\(NULL, field, "", 0\)', text):
                for name in re.findall(STRING, match[1]):
                    add(source, name, '""', "0")
    return sorted(set(rows), key=lambda row: (row[0].lower(), row[3], row[1]))


def policy():
    path = ROOT / "pkg/przac/przac_forcecvar.cfg"
    rules = {}
    for idx, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        tokens = line.partition("//")[0].split()
        if not tokens or tokens[0] == "configname":
            continue
        if tokens[0] == "forcecvar" and len(tokens) == 3:
            name, value = tokens[1:]
        elif tokens[0] == "sv_cvar" and len(tokens) == 5 and tokens[2] == "IN":
            name, value = tokens[1], f"{tokens[3]} .. {tokens[4]}"
            if float(tokens[3]) > float(tokens[4]):
                raise ValueError(f"Reversed PRZAC range on line {idx}")
        elif tokens[0] == "sv_cvar" and len(tokens) == 4 and tokens[2] == "EQ":
            name, value = tokens[1], tokens[3]
        else:
            raise ValueError(f"Unsupported PRZAC rule on line {idx}")
        if name.lower() in rules:
            raise ValueError(f"Duplicate PRZAC client rule: {name}")
        rules[name.lower()] = (name, value)
    return rules


def code(value):
    return "`" + (value or "empty").replace("|", "\\|").replace("`", "'") + "`"


def render():
    rows = registrations()
    rules = policy()
    keys = {row[0].lower() for row in rows}
    notes = {}
    for description, name, value in re.findall(r'^// ([^\n]+)\n// seta (\w+) "([^"\n]*)"$', (ROOT/"build-tools/config_quick_reference.txt").read_text(encoding="utf-8"), re.M):
        matches = [r for r in rows if r[0].lower() == name.lower()]
        if not matches or not any(r[1] == value for r in matches):
            raise ValueError(f"Stale commented client default: {name}")
        notes[name.lower()] = description
    lines = ["# Client CVAR reference", "",
        "Generated from the current cgame/UI registration tables, static registrations, direct UI registrations and the shipped PRZAC force-CVAR file. Engine-owned defaults can differ; build-dependent macros are shown symbolically. This is a registration inventory, not a promise that every flag is player-configurable.",
        "", "Use `/seta NAME VALUE` for personal archived preferences; use `forcecvar NAME VALUE` or `sv_cvar NAME IN MIN MAX` in the server's PRZAC policy only when the administrator intends to enforce a value. Removing a policy rule restores the ability to choose a value, not necessarily the previous setting. ROM, cheat, temporary and server-mirrored values are not normal player preferences. Do not copy private account or report data into a configuration.",
        "", "| CVAR | Registered default | Flags | Source | Shipped policy | Guide |",
        "| --- | --- | --- | --- | --- | --- |"]
    for name, value, flags, source in rows:
        forced = rules.get(name.lower(), ("", "—"))[1]
        lines.append(f"| {code(name)} | {code(value)} | {code(flags)} | {code(source)} | {code(forced)} | {notes.get(name.lower(), 'See source and game options.')} |")
    lines += ["", "## Engine settings enforced by the shipped policy", "",
              "The module registration inventory does not establish a default for these engine-owned settings. The policy specifies only the enforced value or allowed range.", "",
              "| CVAR | Policy |", "| --- | --- |"]
    for key, (name, value) in sorted(rules.items()):
        if key not in keys:
            lines.append(f"| {code(name)} | {code(value)} |")
    print(f"Verified {len(rows)} distinct client registrations ({len(keys)} names) and {len(rules)} unique shipped PRZAC rules.")
    return "\n".join(lines)+"\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    target = ROOT / "docs/CLIENT_CVARS.md"
    content = render()
    if args.check:
        if target.read_text(encoding="utf-8") != content:
            raise SystemExit("CLIENT_CVARS.md is stale; run generate_client_reference.py")
    else:
        target.write_text(content, encoding="utf-8", newline="\n")
