"""Protect the complete public configurations and multilingual release docs."""
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
import generate_server_configs as server
import generate_client_reference as client
import generate_cvar_history as history
from stage_server_files import stage, check_private


class ReleaseConfigurationTest(unittest.TestCase):
    def test_generated_references(self):
        config, registered = server.generate()
        self.assertEqual(config, (ROOT / "pkg/parazit.cfg.m4").read_text(encoding="utf-8"))
        self.assertEqual(server.cvar_reference(config, registered),
                         (ROOT / "docs/SERVER_CVARS.md").read_text(encoding="utf-8"))
        self.assertEqual(client.render(), (ROOT / "docs/CLIENT_CVARS.md").read_text(encoding="utf-8"))
        self.assertEqual(history.render(), (ROOT / "docs/CVAR_HISTORY.md").read_text(encoding="utf-8"))

    def test_forced_cvar_delivery_is_independent_of_anti_cheat(self):
        server = (ROOT / "src/game/przac/przac_server.cpp").read_text(encoding="utf-8")
        delivery = server.split("int Server::sendPendingForcedCvar", 1)[1].split(
            "// Structure for cheat CVAR detection", 1
        )[0]
        # Policy delivery must not be gated by przac_enable; only scanning and
        # verdicts belong to the anti-cheat switch.
        self.assertNotIn("g_przacEnable", delivery)
        self.assertIn('"fcr \\"%s\\" %.9g %.9g"', delivery)
        self.assertIn('"fc \\"%s\\" \\"%s\\""', delivery)
        connect = (ROOT / "src/game/g_parazit.cpp").read_text(encoding="utf-8")
        self.assertTrue("przac::Server::queueForcedCvars(clientNum);" in connect,
                        "forced-cvar delivery is not queued from G_SendParazitCS")
        client = (ROOT / "src/cgame/forced_cvars.cpp").read_text(encoding="utf-8")
        self.assertNotIn("przacEnable", client)
        self.assertIn("forcedCvars.enforce(", client)

    def test_release_staging(self):
        with tempfile.TemporaryDirectory() as temp:
            dest = Path(temp)
            manifest = stage(dest, strict_private=True)
            check_private(dest)
            self.assertNotIn(dest / "server-private.cfg", manifest)
            policy = dest / "przac/przac_forcecvar.cfg"
            self.assertEqual(policy.read_bytes(), (dest / "przac/defaults/przac_forcecvar.cfg").read_bytes())
            for lang in ("en", "de", "ro", "hu", "pl", "fr"):
                path = dest / "docs" / lang / "index.md"
                self.assertIn(path, manifest)
                self.assertEqual(path.read_bytes(), (ROOT / "docs" / lang / "index.md").read_bytes())
            for name in ("SERVER_CVARS.md", "CLIENT_CVARS.md", "CVAR_HISTORY.md", "CONFIGURATION_GUIDE.md"):
                self.assertIn(dest / "docs" / name, manifest)
            self.assertEqual(len(set(manifest)), len(manifest))


if __name__ == "__main__":
    unittest.main()
