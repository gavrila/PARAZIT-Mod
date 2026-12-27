"""Cross-check deliberately public knowledge keys against repository docs."""
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]


class KnowledgeSources(unittest.TestCase):
    def test_curated_keys(self):
        source = (ROOT / "src/game/parazit_ai_knowledge.h").read_text()
        topics = re.findall(r'\{Topic::(\w+), "([^"]+)"', source)
        self.assertEqual(len(topics), 21)
        self.assertEqual(len(topics), len(set(topics)))
        client = (ROOT / "docs/CLIENT_CVARS.md").read_text()
        server = (ROOT / "docs/SERVER_CVARS.md").read_text()
        binds = (ROOT / "parazit/parazit-bind.cfg").read_text()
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


if __name__ == "__main__":
    unittest.main()
