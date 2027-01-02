#!/usr/bin/env python3
"""Rebuild PARAZIT configuration and CVAR audit artifacts.

The primary server generator owns the version-family ordering and public
profile values. This tool emits compiled defaults, references, history,
deprecated names and the audit report without imposing a second format.
"""
import argparse
import ast
import json
import re
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import generate_server_configs as server
import generate_client_reference as client
import generate_cvar_history as history
from stage_server_files import version as project_version

CFG = ROOT / "parazit/parazit.cfg"
DEFAULT_CFG = ROOT / "parazit/parazit_default.cfg"
REFERENCE = ROOT / "parazit_cvars_reference.md"
HISTORY = ROOT / "parazit_cvars_history.md"
COMMANDS = ROOT / "parazit_commands_reference.md"
DEPRECATED = ROOT / "parazit_deprecated_cvars.md"
REPORT = ROOT / "CVAR_AUDIT_REPORT.md"

def description(name):
    sources = {p.name.casefold(): p for p in (ROOT / "doc/cvar").glob("cvar.*.xml")}
    text = server.description(name, sources)
    if name == "g_parazitAIHud": return "Enable or disable the automatic PARAZIT AI HUD panel (0 disabled, 1 enabled)."
    if name == "g_parazitAIHudDuration": return "HUD display duration in seconds (0 permanent, 1-86400; total visibility including fade-out)."
    if name == "g_parazitAIHudFadeTime": return "HUD fade-out duration in milliseconds (0 instant, 0-60000)."
    if name == "g_parazitAIHudScale": return "HUD panel and wordmark scale factor (0.50-1.50; default 0.70, i.e. 30% smaller)."
    if name == "g_parazitAIChat": return "Enable free-form local conversational AI for general questions (0 off, 1 Ollama/llama.cpp hybrid)."
    if name == "g_parazitAILlamaPort": return "Loopback port for llama.cpp OpenAI-compatible /v1/chat/completions endpoint (1024-65535; compiled default 8089, physical server shipped 11434; latched)."
    if name == "g_parazitAIOllamaModel": return "Optional local Ollama model name (empty by default/shipped for llama.cpp-only hosts; set only when an Ollama service is actually available)."
    if name == "g_parazitFunnyBotAIChat": return "Optional AI-generated Funny Bot ambient chat in addition to deterministic Funny Bot AI (0 off, 1 enabled; ambient queue, human questions first, bounded interval/spam quota)."
    return text or "Server CVAR documented in the generated PARAZIT CVAR reference."


def command_reference():
    inc = (ROOT / "src/game/parazit_ai_knowledge_generated.inc").read_text(encoding="utf-8")
    rows = []
    for match in re.finditer(r'\{Topic::Command,\s*"([^"]+)",\s*\{\s*"((?:[^"\\]|\\.)*)"', inc):
        key, text = match[1], match[2]
        if len(text) > 180: text = text[:177].rstrip() + "..."
        rows.append(f"| `{key}` | {text.replace('|', '\\|')} |")
    lines = [f"# PARAZIT {project_version()} command reference", "",
             "Public Funny Commands, assistant routes, administrative and client entry points.",
             "Commands are public; server/admin commands remain permission-checked.", "",
             "## PARAZIT AI and Funny Commands", "", "| Command | Description |", "| --- | --- |"]
    lines.extend(rows)
    lines += ["", "## Assistant and client console commands", "",
              "| Command | Purpose |", "| --- | --- |",
              "| `!ai [en/ro/hu/pl/de/fr/it/es] <question>` | Private assistant question; automatic language detection; deterministic facts first, optional local model selection. |",
              "| `!aihelp`, `!ask` | Private help route. |",
              "| `!aicvar <name>` | Show a public client/server CVAR; private values and unknown names are refused. |",
              "| `!aibind <key>`, `!aiconfig <setting>` | Show bind/configuration guidance. |",
              "| `!aimap [map]`, `!aiobjective`, `!aifunny <command>` | Map guidance, live objective status, Funny command help. |",
              "| `!aijoke`, `!airoast`, `!aistats`, `!airank`, `!aitactic`, `!aistory`, `!aibot`, `!aimatch`, `!aiabout` | 4.1.1 instant localized commands: joke, player roast, player statistics, rank info, tactical advice, funny match story, bot personality, match analysis, PARAZIT AI info. |",
              "| `messagemodeai` | Client private assistant input. |",
              "| `parazit_aiask <question>` | Server-side private assistant client command (never public chat). |",
              "| `parazit_lang <auto/en/ro/hu/pl/de/fr/it/es>` | Personal AI and welcome language preference, stored by verified GUID. |",
              "| `parazit_aiwelcome [0/1]`, `vulgar <0/1>`, `memory <0/1>` | Personal AI welcome opt-out and privacy controls. |",
              "| `parazit_aimemory status`, `parazit_aimemory clear` | Inspect or delete your verified persistent AI player memory. |",
              "| `parazit_playershove`, `parazit_playerkick` | Optional key-bind actions; never assigned by default. |",
              "| `parazit_aiHud` | Read-only serverinfo string: `enabled duration fade start scaleMilli`. |",
              "| `!help`, `!admintest`, `!status`, `!listplayers`, `!time`, `!uptime` | Standard PARAZIT/ET administrative and status commands (permission checked). |",
              ""]
    return "\n".join(lines)


def build():
    version = project_version()
    config, cvars = server.generate()
    defaults = {c.name.lower(): c.default for c in cvars}
    settings = server.active_settings(config)
    default_lines = ["// Official PARAZIT-Mod " + version + " compiled defaults for public server CVARs.",
                     "// No host/private credentials. Generated by build-tools/rebuild_configuration.py.", ""]
    for c in cvars:
        if c.writable and c.name.lower() not in server.HOST_CVARS | server.PRIVATE_CVARS:
            default_lines.append(f'set {c.name} "{c.default}"')
    default_text = "\n".join(default_lines) + "\n"

    snapshots = json.loads(history.SNAPSHOT.read_text(encoding="utf-8"))
    current_server = {c.name.lower(): c for c in cvars}
    current_client = {row[0].lower(): row for row in client.registrations(ROOT)}
    current_policy = {name.lower(): name for name in client.policy()}
    history_rows = []
    first_seen = {}
    for tag, entry in snapshots.items():
        for kind, name, values in entry["rows"]:
            first_seen.setdefault(name.lower(), tag)
    for c in cvars:
        key = c.name.lower()
        history_rows.append(f"| `{c.name}` | Server | `{first_seen.get(key, version + ' (or earlier)')}` | `{c.default}` | `{settings.get(c.name.lower(), '<not in profile>')}` |")
    for name, row in sorted(current_client.items()):
        history_rows.append(f"| `{row[0]}` | Client | `{first_seen.get(name, version + ' (or earlier)')}` | `{row[1]}` | client preference |")
    hist = [f"# PARAZIT CVAR history (2.x-{version})", "",
            f"Derived from immutable release snapshots (`2.3.5` through `3.1.0`), current {version} source registrations and the generated profile.",
            f"`{version} (or earlier)` means the name was not present in the captured old snapshots; it is not a claim that the CVAR first appeared in {version}.", "",
            f"| CVAR | Scope | First captured milestone | Compiled default | {version} shipped |", "| --- | --- | --- | --- | --- |"] + history_rows
    all_old = set(first_seen)
    current_names = set(current_server) | set(current_client) | set(current_policy)
    removed = sorted(all_old - current_names)
    dep = ["# Deprecated, removed or renamed CVARs", "",
           f"Historical names that appeared in captured 2.x/3.x source snapshots and are absent from the {version} server, client and policy registries.",
           "No retired feature is re-enabled automatically; consult `CHANGELOG.md` and the relevant subsystem guide before reusing a name.", "",
           f"| Historical name | Last captured snapshot | Status in {version} |", "| --- | --- | --- |"]
    for name in removed:
        last = max((tag for tag, entry in snapshots.items() if any(n.lower() == name for _, n, _ in entry["rows"])), key=lambda t: list(snapshots).index(t))
        dep.append(f"| `{name}` | `{last}` | Removed/renamed or no longer registered; not accepted in `parazit.cfg` |")
    reference = [f"# PARAZIT {version} CVAR reference", "",
                 f"Generated from {len(cvars)} server registrations, {len(current_client)} client registrations and {len(current_policy)} PRZAC policy entries.",
                 "Full descriptions and defaults are in `docs/SERVER_CVARS.md` and `docs/CLIENT_CVARS.md`.", "",
                 "## Public server CVARs", "", "| CVAR | Compiled default | Shipped | Description |", "| --- | --- | --- | --- |"]
    for c in cvars:
        if c.writable and c.name.lower() not in server.PRIVATE_CVARS:
            reference.append(f"| `{c.name}` | `{c.default}` | `{settings.get(c.name.lower(), '<host/not in parazit.cfg>')}` | {description(c.name).replace('|','\\|')} |")
    reference += ["", "## Client CVARs and policy", "", "| CVAR | Default | Source |", "| --- | --- | --- |"]
    for row in client.registrations(ROOT):
        reference.append(f"| `{row[0]}` | `{row[1]}` | `{row[3]}` |")
    for key, (name, value) in client.policy().items():
        reference.append(f"| `{name}` | `{value}` | PRZAC policy |")

    # Auditing
    active = server.active_settings(config)
    duplicates = len(re.findall(r'^\s*set\s+', config, re.M)) - len(active)
    allowed_native = ({k.lower() for k in server.NATIVE_NOTES} | {k.lower() for k in server.NOTES} |
                      {f"g_banner{i}" for i in range(1, 7)} |
                      {name.lower() for name in re.findall(r'set (\w+) \\"', (ROOT / "build-tools/generate_server_configs.py").read_text(encoding="utf-8"))})
    unknown = sorted(k for k in active if k not in defaults and k not in allowed_native and k not in current_client)
    expected = {c.name.lower() for c in cvars if c.writable and c.name.lower() not in server.HOST_CVARS | server.PRIVATE_CVARS}
    registered_names = set(defaults)
    nonwritable = {c.name.lower() for c in cvars if not c.writable}
    separated = registered_names - expected - nonwritable
    additional = set(active) - registered_names
    missing = sorted(expected - set(active))
    errors = duplicates + len(unknown) + len(missing)
    report = [f"# PARAZIT {version} CVAR audit report", "",
              "Generated by `python build-tools/rebuild_configuration.py --check`.", "",
              "| Metric | Count |", "| --- | --- |",
              f"| Server registrations identified | {len(cvars)} |",
              f"| Public server CVARs in parazit.cfg | {len(active)} |",
              f"| Active public configurable server CVARs | {len(expected)} |",
              f"| Registered non-public/state/cheat CVARs | {len(nonwritable)} |",
              f"| Registered host/private CVARs kept separately | {len(separated)} |",
              f"| Additional active native/profile settings | {len(additional)} |",
              f"| Client registrations | {len(current_client)} |",
              f"| PRZAC client policy entries | {len(current_policy)} |",
              f"| Documented in generated reference | {len(cvars) + len(current_client) + len(current_policy)} |",
              f"| Public PARAZIT AI HUD CVARs recovered/added in 4.1.0 | {sum(1 for k in ('g_parazitaihud','g_parazitaihudduration','g_parazitaihudfadetime','g_parazitaihudscale') if k in active)} |",
              f"| Historical names no longer registered (documented deprecated) | {len(removed)} |",
              f"| Missing public server CVARs | {len(missing)} |",
              f"| Duplicate active settings | {duplicates} |",
              f"| Unknown active settings | {len(unknown)} |",
              f"| Errors | {errors} |", "",
              "Bitmask documentation is carried from the source description database (for example `g_weapons`, `g_parazitFunnyBots`, `g_parazitDiscordEvents`); boolean, range and enum semantics are documented in `docs/SERVER_CVARS.md`.",
              "The registration total includes non-public and separately configured CVARs; the public profile also includes native/dynamic settings not found by the static registration parser. These totals need not be equal.", "",
              "Credentials marked private are represented only by empty values in `pkg/server-private.cfg.m4` and are never emitted into this public profile.", ""]
    if missing: report.append("Missing: " + ", ".join(missing))
    if unknown: report.append("Unknown: " + ", ".join(unknown))
    outputs = {
        CFG: config,
        DEFAULT_CFG: default_text,
        ROOT / "pkg/parazit.cfg.m4": config,
        REFERENCE: "\n".join(reference) + "\n",
        HISTORY: "\n".join(hist) + "\n",
        COMMANDS: command_reference(),
        DEPRECATED: "\n".join(dep) + "\n",
        REPORT: "\n".join(report).rstrip() + "\n",
    }
    return outputs, {"errors": errors, "server": len(cvars), "active": len(active), "client": len(current_client), "removed": len(removed)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    outputs, stats = build()
    stale = []
    for target, content in outputs.items():
        if args.check:
            if not target.exists() or target.read_text(encoding="utf-8") != content:
                stale.append(str(target.relative_to(ROOT)))
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(content, encoding="utf-8", newline="\n")
    if stale:
        raise SystemExit("Stale generated configuration artifacts: " + ", ".join(stale))
    if stats["errors"]:
        raise SystemExit(f"CVAR audit failed with {stats['errors']} errors")
    print(f"CVAR audit PASS: {stats['server']} server registrations, {stats['active']} active settings, "
          f"{stats['client']} client registrations, {stats['removed']} documented deprecated names, 0 errors.")


if __name__ == "__main__":
    main()
