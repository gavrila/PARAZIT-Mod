"""Cross-check deliberately public knowledge keys against repository docs."""
from pathlib import Path
import importlib.util
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location(
    "generate_ai_knowledge", ROOT / "build-tools/generate_ai_knowledge.py")
generator = importlib.util.module_from_spec(spec)
spec.loader.exec_module(generator)


class KnowledgeSources(unittest.TestCase):
    def test_curated_keys(self):
        source = (ROOT / "src/game/parazit_ai_knowledge.h").read_text(encoding="utf-8")
        topics = re.findall(r'\{Topic::(\w+), "([^"]+)"', source)
        self.assertEqual(len(topics), 21)
        self.assertEqual(len(topics), len(set(topics)))
        client = (ROOT / "docs/CLIENT_CVARS.md").read_text(encoding="utf-8")
        server = (ROOT / "docs/SERVER_CVARS.md").read_text(encoding="utf-8")
        binds = (ROOT / "parazit/parazit-bind.cfg").read_text(encoding="utf-8")
        for topic, key in topics:
            self.assertNotRegex(key.lower(), r"password|secret|token|apikey|rcon|auth")
            if topic == "ClientCvar":
                self.assertIn(f"| `{key}` |", client, key)
            elif topic == "ServerCvar":
                self.assertIn(f"| `{key}` |", server, key)
            elif topic == "Bind":
                self.assertRegex(binds, rf'(?m)^bind \S+ "{re.escape(key)}"$')
        for pattern in (r'(?m)^bind P "playdead"$', r'(?m)^bind J "cpr"$',
                        r'(?m)^bind MOUSE4 "tacticalping"$', r'(?m)^bind F6 "parazitprofile"$'):
            self.assertRegex(binds, pattern)
        self.assertRegex(client, r'\| `cg_fov` \| `90` .*\| `90 \.\. 120`')
        self.assertRegex(server, r'\| `g_parazitFunnyBotInterval` \| `20000` .*1000-120000')
        self.assertIn("63 all", server)

    def test_generated_catalog_is_current_and_public(self):
        generated, counts = generator.generate()
        self.assertEqual(generated,
                         (ROOT / "src/game/parazit_ai_knowledge_generated.inc").read_text(encoding="utf-8"))
        self.assertGreater(sum(counts.values()), 1000)
        facts = re.findall(
            r'\{Topic::(\w+), "([^"]+)", \{"([^"]*)", "([^"]*)", "([^"]*)", "([^"]*)"\}\},',
            generated)
        self.assertEqual(len(facts), sum(counts.values()))
        self.assertEqual(len({(topic, key) for topic, key, *_ in facts}),
                         len(facts))
        client = (ROOT / "docs/CLIENT_CVARS.md").read_text(encoding="utf-8")
        server = (ROOT / "docs/SERVER_CVARS.md").read_text(encoding="utf-8")
        binds = (ROOT / "parazit/parazit-bind.cfg").read_text(encoding="utf-8")
        commands = (ROOT / "pkg/commands.db.sample").read_text(encoding="utf-8")
        for topic, key, *answers in facts:
            self.assertRegex(key, r'^[A-Za-z0-9_]+$')
            self.assertNotRegex(key.lower(), r"password|secret|token|apikey|rcon|auth|webhook|private|guid|sqlite")
            for answer in answers:
                self.assertTrue(0 < len(answer) <= 120, (topic, key, answer))
                self.assertTrue(all(32 <= ord(c) < 127 for c in answer), (topic, key, answer))
                self.assertNotIn(";", answer)
                self.assertNotIn('"', answer)
                self.assertNotIn("\\", answer)
            if topic == "ClientCvar":
                self.assertIn(f"| `{key}` |", client, key)
            elif topic == "ServerCvar":
                self.assertIn(f"| `{key}` |", server, key)
            elif topic == "Bind":
                self.assertRegex(binds, rf'(?m)^bind \S+ "{re.escape(key)}"$')
            elif topic == "Command":
                self.assertRegex(commands, rf'(?m)^name\s*=\s*{re.escape(key)}\s*$')
            elif topic == "Map":
                self.assertTrue((ROOT / "pkg/mapscripts" / f"{key}.script").exists())
        for topic in ("Class", "Weapon", "Map", "Command", "Feature", "Guide", "Version"):
            self.assertGreater(counts.get(f"curated_{topic}", 0) + counts.get(topic.lower(), 0), 0, topic)


if __name__ == "__main__":
    unittest.main()
