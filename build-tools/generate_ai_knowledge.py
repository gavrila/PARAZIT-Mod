#!/usr/bin/env python3
"""Generate the source-verified public AI knowledge catalog.

The catalog only contains public repository data: documented CVAR registrations,
optional bind actions, the public commands.db sample, map-script objective
comments, curated class/weapon/feature guide entries and the project version
from project/info.db. Credentials and private settings are rejected.
"""
import argparse
from pathlib import Path
import re
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "src/game/parazit_ai_knowledge_generated.inc"
SENSITIVE = re.compile(
    r"password|secret|token|api.?key|rcon|auth|webhook|private|shoutcast|referee|guid|sqlite",
    re.I)
VALID_KEY = re.compile(r"^[A-Za-z0-9_]+$")
MAX_ANSWER = 120


def ascii_text(value):
    value = unicodedata.normalize("NFKD", str(value))
    value = value.encode("ascii", "ignore").decode("ascii")
    for src, dst in (("\u0142", "l"), ("\u0141", "L"), ("\u0111", "d"), ("\u0110", "D"),
                     ("\u00f8", "o"), ("\u00d8", "O"), ("\u00df", "ss")):
        value = value.replace(src, dst)
    value = " ".join(value.split())
    value = value.replace(";", ",")
    for bad in ('"', "\\", "`", "\n", "\r", "\t"):
        value = value.replace(bad, " ")
    value = " ".join(value.split())
    return value


def trim(value, limit=118):
    value = ascii_text(value)
    if len(value) <= limit:
        return value
    cut = value[:limit - 3]
    if " " in cut:
        cut = cut.rsplit(" ", 1)[0]
    return cut.rstrip(" .,:;-") + "..."


def q(value):
    return '"' + ascii_text(value) + '"'


def static_facts():
    """Return (topic, key) from the hand-curated entries in parazit_ai_knowledge.h."""
    text = (ROOT / "src/game/parazit_ai_knowledge.h").read_text(encoding="utf-8")
    return re.findall(r'\{Topic::(\w+), "([^"]+)"', text)


def existing_curated():
    text = (ROOT / "src/game/parazit_ai_knowledge.h").read_text(encoding="utf-8")
    return set(re.findall(r'\{Topic::(\w+), "([^"]+)"', text))


def project_version():
    text = (ROOT / "project/info.db").read_text(encoding="utf-8", errors="replace")
    def number(name, default):
        match = re.search(rf"^{name}\s*=\s*(\d+)", text, re.M)
        return int(match.group(1)) if match else default
    return f"{number('versionMajor', 4)}.{number('versionMinor', 1)}.{number('versionPoint', 0)}"


def shipped_settings():
    path = ROOT / "parazit/parazit.cfg"
    if not path.exists():
        return {}
    return dict(re.findall(r'^\s*set\s+(\w+)\s+"([^"\r\n]*)"\s*$',
                           path.read_text(encoding="utf-8"), re.M))


def localized(kind, key, default, desc, language, shipped=None):
    if kind == "client":
        if language == "ro":
            base = f"{key} este CVAR client, implicit {default}. Foloseste /seta {key} <valoare>."
        elif language == "hu":
            base = f"{key} kliens CVAR, alap {default}. Hasznald: /seta {key} <ertek>."
        elif language == "pl":
            base = f"{key} to CVAR klienta, domyslnie {default}. Uzyj /seta {key} <wartosc>."
        else:
            base = f"{key} is a client CVAR, default {default}. Use /seta {key} <value>."
    else:
        if language == "ro":
            base = f"{key} este CVAR server, implicit {default}. Foloseste set {key} <valoare>."
        elif language == "hu":
            base = f"{key} szerver CVAR, alap {default}. Hasznald: set {key} <ertek>."
        elif language == "pl":
            base = f"{key} to CVAR serwera, domyslnie {default}. Uzyj set {key} <wartosc>."
        else:
            base = f"{key} is a server CVAR, default {default}. Use set {key} <value>."
    if shipped is not None and shipped != default and len(base) + len(shipped) + 15 < MAX_ANSWER:
        base += f" Shipped: {shipped}."
    if desc and desc.lower() not in ("empty", "none", "see source and game options."):
        room = MAX_ANSWER - len(base) - 1
        if room > 16:
            base += " " + trim(desc, room)
    return trim(base, 118)


def parse_client_cvars():
    rows = []
    path = ROOT / "docs/CLIENT_CVARS.md"
    if not path.exists():
        return rows
    for line in path.read_text(encoding="utf-8").splitlines():
        match = re.match(
            r"^\| `([^`]+)` \| `([^`]*)` \| `([^`]*)` \| `([^`]*)` \| `([^`]*)` \| (.*) \|$",
            line)
        if not match:
            continue
        name, default, flags, _source, _policy, guide = match.groups()
        if not VALID_KEY.match(name) or SENSITIVE.search(name):
            continue
        rows.append((name, default, guide))
    return rows


def parse_server_cvars():
    rows = []
    path = ROOT / "docs/SERVER_CVARS.md"
    if not path.exists():
        return rows
    for line in path.read_text(encoding="utf-8").splitlines():
        if not line.startswith("| `"):
            continue
        parts = [part.strip() for part in line.strip("|").split("|")]
        if len(parts) < 3:
            continue
        name = parts[0].strip("`")
        default = parts[1].strip("`")
        desc = parts[-1] if len(parts) >= 4 else parts[2]
        if len(parts) == 4:
            desc = parts[3]
        if not VALID_KEY.match(name) or SENSITIVE.search(name):
            continue
        rows.append((name, default, desc))
    return rows


def parse_binds():
    rows = []
    path = ROOT / "parazit/parazit-bind.cfg"
    if not path.exists():
        return rows
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line or line.startswith("//"):
            continue
        match = re.match(r'^bind\s+(\S+)\s+"([^"]+)"$', line)
        if not match:
            continue
        key, action = match.groups()
        if not VALID_KEY.match(action) or SENSITIVE.search(action):
            continue
        rows.append((key, action))
    return rows


def parse_commands():
    rows = []
    path = ROOT / "pkg/commands.db.sample"
    if not path.exists():
        return rows
    name = desc = None
    for raw in path.read_text(encoding="utf-8", errors="replace").splitlines() + ["**********"]:
        line = raw.strip()
        if line.startswith("**********"):
            if name and VALID_KEY.match(name) and not SENSITIVE.search(name):
                rows.append((name, desc or "public Funny command"))
            name = desc = None
            continue
        if line.startswith("#") or "=" not in line:
            continue
        key, value = [part.strip() for part in line.split("=", 1)]
        if key.lower() == "name":
            name = value.lower()
        elif key.lower() == "desc":
            desc = value
    return rows


def parse_maps():
    rows = []
    folder = ROOT / "pkg/mapscripts"
    if not folder.exists():
        return rows
    for path in sorted(folder.glob("*.script")):
        name = path.stem.lower()
        if name.endswith("_lms") or not VALID_KEY.match(name):
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        objectives = []
        for match in re.finditer(r"^\s*//\s*\d+\s*:\s*(.+)$", text, re.M):
            item = match.group(1).strip()
            item = re.sub(r"^(?:Primary|Secondary)\d*\s*:\s*", "", item)
            if item and item not in objectives:
                objectives.append(item)
        if not objectives:
            for match in re.finditer(r'wm_announce\s+"Allied team has (.+?)!"', text):
                item = match.group(1).strip()
                if item not in objectives:
                    objectives.append(item)
        if not objectives:
            continue
        rows.append((name, "; ".join(objectives[:5])))
    return rows


def curated_entries():
    version = project_version()
    entries = []
    classes = {
        "medic": ("Medic heals and revives downed teammates with the syringe. Request a medic in voice chat.",
                  "Medicul vindeca si reanimeaza coechipierii cu seringa. Cere medic in meniul vocal.",
                  "A Medic gyogyit es fecskendovel ujraeleszt. Medicet hangmenuben kerhetsz.",
                  "Medyk leczy i wskrzesza strzykawka. Poprosc o medyka w menu glosowym."),
        "engineer": ("Engineer builds and repairs objectives with pliers and arms or disarms dynamite.",
                     "Inginerul construieste si repara obiective cu cleste si armeaza sau dezarmeaza dinamita.",
                     "Az Engineer fogoval epit es javit, dinamitot szerel vagy hatastalanit.",
                     "Inzynier buduje i naprawia cele szczypcami oraz uzbraja lub rozbraja dynamit."),
        "fieldops": ("Field Ops supplies ammunition and calls artillery or airstrikes when available.",
                     "Field Ops ofera munitie si cheama artilerie sau atac aerian cand este disponibil.",
                     "A Field Ops loszert ad es tuzerseg vagy legicsapast ker, ha elerheto.",
                     "Field Ops dostarcza amunicje i wzywa artylerie lub wsparcie lotnicze, gdy jest dostepne."),
        "covertops": ("Covert Ops uses disguise, reconnaissance and satchel sabotage.",
                      "Covert Ops foloseste deghizarea, recunoasterea si sabotajul cu satchel.",
                      "A Covert Ops altereget, felderit es satell robbantasra hasznal.",
                      "Covert Ops uzywa przebrania, zwiadu i sabotażu z satchelem."),
        "soldier": ("Soldier carries heavy weapons; available loadout depends on server settings.",
                    "Soldatul foloseste arme grele; echipamentul depinde de setarile serverului.",
                    "A Soldier nehezfegyvereket hasznal; a felszereles a szerver beallitasaitol fugg.",
                    "Zolnierz uzywa ciezkiej broni; wyposazenie zalezy od ustawien serwera."),
    }
    for key, answers in classes.items():
        entries.append(("Class", key, answers))
    weapons = {
        "panzerfaust": ("Panzerfaust is the stock Axis anti-tank launcher with guided missile camera.",
                        "Panzerfaust este lansatorul antitanc Axa standard cu camera de racheta ghidata.",
                        "A Panzerfaust a tengely standard pancelvadasz inditoja iranyitott raketakameraval.",
                        "Panzerfaust to standardowy pocisk przeciwpancerny Osi z kamera rakiety."),
        "mp40": ("MP40 is a standard Axis submachine gun used by several classes.",
                 "MP40 este pistolul automat standard Axa folosit de mai multe clase.",
                 "Az MP40 a tengely standard gepfegyvere, tobb osztaly hasznalja.",
                 "MP40 to standardowy pistolet maszynowy Osi uzywany przez wiele klas."),
        "thompson": ("Thompson is a standard Allied submachine gun used by several classes.",
                     "Thompson este pistolul automat standard Aliat folosit de mai multe clase.",
                     "A Thompson a szovetsegesek standard gepfegyvere, tobb osztaly hasznalja.",
                     "Thompson to standardowy pistolet maszynowy Aliantow uzywany przez wiele klas."),
        "k43": ("K43 is an Axis rifle; scoped variants are available to Covert Ops.",
                "K43 este o pusca Axa; variantele cu luneta sunt disponibile pentru Covert Ops.",
                "A K43 tengely puska; tavcsovos valtozata a Covert Ops szamara elerheto.",
                "K43 to karabin Osi; wersje z luneta sa dostepne dla Covert Ops."),
        "garand": ("M1 Garand is an Allied rifle; scoped variants are available to Covert Ops.",
                   "M1 Garand este o pusca Aliata; variantele cu luneta sunt disponibile pentru Covert Ops.",
                   "Az M1 Garand szovetseges puska; tavcsovos valtozata a Covert Ops szamara elerheto.",
                   "M1 Garand to karabin Aliantow; wersje z luneta sa dostepne dla Covert Ops."),
        "knife": ("Knife is a silent close-range weapon carried by every class.",
                  "Cutitul este o arma silentioasa de aproape purtata de toate clasele.",
                  "A kés csendes kozelharci fegyver, minden osztalynal megtalalhato.",
                  "Noz to cicha bron bliskiego zasiegu dostepna dla kazdej klasy."),
        "syringe": ("Syringe is the Medic tool used to heal and revive teammates.",
                    "Seringa este unealta Medicului pentru vindecare si reanimare.",
                    "A fecskendo a Medic gyogyito es ujraeleszto eszkoze.",
                    "Strzykawka to narzedzie Medyka do leczenia i reanimacji."),
        "pliers": ("Pliers are the Engineer tool for building, repairing and dynamite objectives.",
                   "Clestele sunt unealta Inginerului pentru constructie, reparatie si dinamita.",
                   "A fogó az Engineer epitő, javito es dinamitkezelo eszkoze.",
                   "Szczypce to narzedzie Inzyniera do budowy, naprawy i dynamitu."),
        "grenade": ("Hand grenades are thrown explosives; cooking and timing determine the blast.",
                    "Grenadele de mana sunt explozive aruncate; temporizarea decide explozia.",
                    "A kezigranat dobhato robbanotest; az idozites donti el a robbanast.",
                    "Granaty reczne to rzucane materialy wybuchowe; czas decyduje o wybuchu."),
    }
    for key, answers in weapons.items():
        entries.append(("Weapon", key, answers))
    guides = {
        "fps": ("Show FPS with /seta cg_drawFPS 1; off with 0. See !aicvar cg_drawFPS and cg_lagometer.",
                "Arata FPS cu /seta cg_drawFPS 1; oprit cu 0. Vezi !aicvar cg_drawFPS si cg_lagometer.",
                "FPS: /seta cg_drawFPS 1; ki: 0. Lasd: !aicvar cg_drawFPS es cg_lagometer.",
                "FPS: /seta cg_drawFPS 1; wylacz: 0. Zobacz !aicvar cg_drawFPS i cg_lagometer."),
        "hud": ("HUD and assistant panel are client preferences; see Display > Combat HUD and !aicvar cg_parazitAIAssistantHUD.",
                "HUD-ul si panoul asistentului sunt preferinte client; vezi Display > Combat HUD si !aicvar cg_parazitAIAssistantHUD.",
                "A HUD es az asszisztens panel kliens beallitas; lasd Display > Combat HUD es !aicvar cg_parazitAIAssistantHUD.",
                "HUD i panel asystenta to ustawienia klienta; zobacz Display > Combat HUD i !aicvar cg_parazitAIAssistantHUD."),
        "audio": ("Voice and sound options are in Options; command sounds require z_prz_2027_sound.pk3 on server and client.",
                  "Optiunile de sunet sunt in Options; sunetele de comanda cer z_prz_2027_sound.pk3 pe server si client.",
                  "A hangbeallitasok az Options menuben vannak; a parancshangokhoz z_prz_2027_sound.pk3 kell.",
                  "Opcje dzwieku sa w Options; dzwieki komend wymagaja z_prz_2027_sound.pk3 na serwerze i kliencie."),
        "network": ("Network performance: /seta cg_lagometer 1 shows the graph; check ping and packet settings.",
                    "Performanta retelei: /seta cg_lagometer 1 arata graficul; verifica ping si pachetele.",
                    "Halozat: /seta cg_lagometer 1 grafikont mutat; ellenorizd a pinget es csomagokat.",
                    "Sieć: /seta cg_lagometer 1 pokazuje wykres; sprawdz ping i pakiety."),
        "optimization": ("Use /seta cg_drawFPS 1, lower video options if needed and keep cg_fov in the shipped range 90-120.",
                         "Foloseste /seta cg_drawFPS 1, redu optiunile video daca e nevoie si pastreaza cg_fov in 90-120.",
                         "Hasznald: /seta cg_drawFPS 1, csokkentsd a video beallitasokat es tartsd a cg_fov erteket 90-120 kozott.",
                         "Uzyj /seta cg_drawFPS 1, obniz opcje video i trzymaj cg_fov w zakresie 90-120."),
    }
    for key, answers in guides.items():
        entries.append(("Guide", key, answers))
    features = {
        "aiassistant": ("Private Game Assistant: !ai, !ask, !aihelp, !aicvar, !aibind, !aiconfig, !aiobjective, !aimap, !aifunny.",
                        "Asistent privat: !ai, !ask, !aihelp, !aicvar, !aibind, !aiconfig, !aiobjective, !aimap, !aifunny.",
                        "Privat asszisztens: !ai, !ask, !aihelp, !aicvar, !aibind, !aiconfig, !aiobjective, !aimap, !aifunny.",
                        "Prywatny asystent: !ai, !ask, !aihelp, !aicvar, !aibind, !aiconfig, !aiobjective, !aimap, !aifunny."),
        "funnybot": ("Funny Bot AI uses g_parazitFunnyBots bitmask; 63 enables recap, live chat, hop, personalities, gestures and commands.",
                     "Funny Bot AI foloseste bitmaskul g_parazitFunnyBots; 63 activeaza recap, chat, hop, personalitati, gesturi si comenzi.",
                     "A Funny Bot AI a g_parazitFunnyBots bitmaskot hasznalja; 63 minden funkciot bekapcsol.",
                     "Funny Bot AI uzywa maski g_parazitFunnyBots; 63 wlacza wszystkie tryby."),
        "gavrila": ("Gavrila Sounds #1/#2/#3 are wired to the 57 allowed voice-menu IDs; 36 paths exist in z_prz_2027_sound.pk3.",
                    "Gavrila Sounds #1/#2/#3 folosesc cele 57 ID-uri vocale permise; 36 cai exista in z_prz_2027_sound.pk3.",
                    "A Gavrila Sounds #1/#2/#3 az 57 engedelyezett hangmenü ID-t hasznalja; 36 utvonal letezik.",
                    "Gavrila Sounds #1/#2/#3 uzywaja 57 dozwolonych ID menu glosowego; 36 sciezek istnieje."),
        "playdead": ("Play Dead is enabled by g_playDead 1; players use /playdead and bots use the Funny Bot gesture.",
                     "Play Dead este activat de g_playDead 1; jucatorii folosesc /playdead, botii gestul Funny Bot.",
                     "A Play Dead a g_playDead 1 beallitassal aktiv; jatekos: /playdead, bot: Funny Bot gesztus.",
                     "Play Dead wlacza g_playDead 1; gracze uzywaja /playdead, boty gestu Funny Bot."),
        "antirush": ("Antirush is configured by g_antirush (0 off, 1 legacy, 2 native) with antirush.cfg map presets.",
                     "Antirush este configurat de g_antirush (0 oprit, 1 legacy, 2 nativ) cu presetari in antirush.cfg.",
                     "Az Antirush a g_antirush beallitassal mukodik (0 ki, 1 legacy, 2 nativ) es antirush.cfg-vel.",
                     "Antirush konfiguruje g_antirush (0 wyl., 1 legacy, 2 natywny) oraz antirush.cfg."),
        "mapvote": ("Map voting is controlled by g_parazitMapVote and g_parazitMapVoteTime; see docs/MAP_VOTING_2.3.6.md.",
                    "Votul de harta este controlat de g_parazitMapVote si g_parazitMapVoteTime; vezi docs/MAP_VOTING_2.3.6.md.",
                    "A terkepszavazast a g_parazitMapVote es g_parazitMapVoteTime vezerli; lasd docs/MAP_VOTING_2.3.6.md.",
                    "Glosowanie map: g_parazitMapVote i g_parazitMapVoteTime; zobacz docs/MAP_VOTING_2.3.6.md."),
        "ollama": ("Optional Ollama support is loopback-only, async, bounded by timeout and falls back to verified help when offline.",
                   "Suportul Ollama este doar local, asincron, limitat de timeout si revine la ajutor verificat cand lipseste.",
                   "Az opcionalis Ollama tamogatas csak helyi, aszinkron, idokorlatos es hiba eseten ellenorzott segitsegre valt.",
                   "Opcjonalne Ollama dziala tylko lokalnie, asynchronicznie, z limitem czasu i fallbackiem."),
    }
    for key, answers in features.items():
        entries.append(("Feature", key, answers))
    entries.append(("Version", "version", (
        f"PARAZIT-Mod {version}. See README and CHANGELOG for implemented features.",
        f"PARAZIT-Mod {version}. Vezi README si CHANGELOG pentru functiile implementate.",
        f"PARAZIT-Mod {version}. Lasd a README es CHANGELOG fejezeteket.",
        f"PARAZIT-Mod {version}. Zobacz README i CHANGELOG.")))
    return entries


def generate():
    curated = {(topic, key.lower()) for topic, key in existing_curated()}
    lines = ["// Generated by build-tools/generate_ai_knowledge.py. Do not edit by hand."]
    counts = {}

    def add(topic, key, answers, bucket):
        answers = [trim(text, 118) for text in answers]
        if not all(answers) or (topic, key.lower()) in curated:
            return
        curated.add((topic, key.lower()))
        counts[bucket] = counts.get(bucket, 0) + 1
        cells = ", ".join(q(answer) for answer in answers)
        lines.append(f"{{Topic::{topic}, {q(key)}, {{{cells}}}}},")

    for topic, key, answers in curated_entries():
        add(topic, key, answers, f"curated_{topic}")

    shipped = shipped_settings()
    # Documentation and README/Wiki navigation are validated as live sources:
    # the generated catalog must not drift from the public docs tree.
    for doc in ("README.md", "CHANGELOG.md", "docs/index.md",
                "docs/WIKI_NAVIGATION.md", "docs/FUNNY_BOT.md",
                "docs/AI_RUNTIME.md", "docs/CONFIGURATION_GUIDE.md"):
        if not (ROOT / doc).is_file():
            raise FileNotFoundError(f"documentation source missing: {doc}")
    for name, default, desc in parse_client_cvars():
        answers = [localized("client", name, default, desc, lang)
                   for lang in ("en", "ro", "hu", "pl")]
        add("ClientCvar", name, answers, "client_cvar")
    for name, default, desc in parse_server_cvars():
        answers = [localized("server", name, default, desc, lang, shipped.get(name))
                   for lang in ("en", "ro", "hu", "pl")]
        add("ServerCvar", name, answers, "server_cvar")
    for key, action in parse_binds():
        answers = [
            f"Optional template key: {key} for {action}. Change in PARAZIT Options > Key Bindings.",
            f"Tasta optionala din template: {key} pentru {action}. Modifica in Key Bindings.",
            f"Opcionalis sablonbillentyu: {key} ehhez: {action}. Modositas: Key Bindings.",
            f"Opcjonalny klawisz z szablonu: {key} dla {action}. Zmien w Key Bindings.",
        ]
        add("Bind", action, answers, "bind")
    for name, desc in parse_commands():
        answers = [
            f"Funny command !{name}: {desc}. Command requires commands.db.",
            f"Comanda Funny !{name}: {desc}. Necesita commands.db.",
            f"Funny parancs !{name}: {desc}. A commands.db szukseges.",
            f"Komenda Funny !{name}: {desc}. Wymaga commands.db.",
        ]
        add("Command", name, answers, "command")
    for name, objectives in parse_maps():
        answers = [
            f"Map {name} objectives from map script: {objectives}.",
            f"Harta {name}, obiective din script: {objectives}.",
            f"Terkepek {name}, celok a szkriptbol: {objectives}.",
            f"Mapa {name}, cele ze skryptu: {objectives}.",
        ]
        add("Map", name, answers, "map")

    lines.append("")
    return "\n".join(lines), counts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="fail when generated file is stale")
    args = parser.parse_args()
    text, counts = generate()
    if args.check:
        current = OUTPUT.read_text(encoding="utf-8") if OUTPUT.exists() else ""
        if current != text:
            print("AI knowledge generated include is out of date; run build-tools/generate_ai_knowledge.py")
            return 1
        print("AI knowledge generated include is current:", counts)
        return 0
    OUTPUT.write_text(text, encoding="utf-8", newline="\n")
    print("Wrote", OUTPUT.relative_to(ROOT), counts)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
