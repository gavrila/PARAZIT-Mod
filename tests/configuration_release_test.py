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

    def test_profile_update(self):
        profile = '// Keep order\nset g_Test   "7"\n'
        defaults = ['set g_test "0"', 'set g_new "1"']
        updated = server.merge_profile(profile, defaults)
        self.assertNotIn("//", updated)
        self.assertIn('set g_Test   "7"', updated)
        self.assertEqual(updated, server.order_profile(updated))
        self.assertEqual(server.active_settings(updated), {"g_test": "7", "g_new": "1"})
        self.assertEqual(server.merge_profile(updated, defaults), updated)
        for bad in ('set G_TEST "1"', 'set rconpassword "x"', 'exec private.cfg'):
            with self.assertRaises(ValueError):
                server.merge_profile(profile + bad, defaults)

    def test_legacy_rebuild_uses_same_profile(self):
        import rebuild_configuration as rebuild
        config, _ = server.generate()
        outputs, stats = rebuild.build()
        self.assertEqual(outputs[rebuild.CFG], config)
        self.assertEqual(outputs[ROOT / "pkg/parazit.cfg.m4"], config)
        self.assertEqual(stats["errors"], 0)
        self.assertEqual(outputs[rebuild.REPORT], rebuild.REPORT.read_text(encoding="utf-8"))
        self.assertIn("Registered non-public/state/cheat CVARs", outputs[rebuild.REPORT])
        self.assertIn("Additional active native/profile settings", outputs[rebuild.REPORT])

    def test_public_profile_version_order(self):
        profile = (ROOT / "parazit/parazit.cfg").read_text()
        self.assertEqual(profile, server.order_profile(profile))
        self.assertTrue(all(not line or line.startswith("set ") for line in profile.splitlines()))
        self.assertEqual(server.version_order_reference(profile),
                         (ROOT / "docs/PARAZIT_CFG_VERSION_ORDER.md").read_text())
        values = server.active_settings(profile)
        for key, value in {"g_parazitfunnybotconversationchance":"14",
                           "g_parazitfunnybotconversationdelay":"2750",
                           "g_parazitfunnybotglobalinterval":"5500",
                           "g_parazitfunnybotprofanitychance":"100",
                           "g_parazitaiprofanitylevel":"4",
                           "g_parazitaiprofanitymode":"2",
                           "g_parazitaiprofanitychance":"100",
                           "g_parazitaiprofanityscope":"127"}.items():
            self.assertEqual(values[key], value)

    def test_player_bindings(self):
        keys = set()
        for line in (ROOT / "parazit/parazit-bind.cfg").read_text().splitlines():
            if not line.strip() or line.startswith("//"):
                continue
            self.assertRegex(line, r'^bind [^ ]+ "[^";]+"$')
            key = line.split()[1].lower()
            self.assertNotIn(key, keys)
            keys.add(key)
        self.assertTrue(keys)

    def test_bind_menu(self):
        import re
        cfg = (ROOT / "parazit/parazit-bind.cfg").read_text()
        actions = re.findall(r'^bind \S+ "([^"]+)"', cfg, re.M)
        menu = (ROOT / "pak/ui/parazit_keys.menu").read_text()
        controls = re.findall(r'^ +BIND\(.*?, "([^"]+)", "[^"]+" \)', menu, re.M)
        pages = menu.split("menuDef {")[1:]
        names = ["parazit_keys", "parazit_keys_stats", "parazit_keys_camera"]
        self.assertEqual(len(names), len(pages))
        for page, name in zip(pages, names):
            self.assertIn(f'name "{name}"', page)
            for target in names:
                self.assertIn(f'close {name} ; open {target} )', page)
            self.assertIn('uiScript parazitKeysReset', page)
        self.assertIn("ui_parazitTimerSeconds", pages[1])
        self.assertIn("ui_parazitTargetSlot", pages[2])
        # 4.2.0 interaction actions are menu-bindable without a default key.
        self.assertIn('// bind YOUR_UNUSED_KEY "parazit_playershove"', cfg)
        self.assertIn('// bind YOUR_UNUSED_KEY "parazit_playerkick"', cfg)
        self.assertNotIn("parazit_playershove", actions)
        self.assertNotIn("parazit_playerkick", actions)
        self.assertNotIn("parazit_bat", actions)
        self.assertNotIn("parazit_bat_throw", actions)
        self.assertCountEqual(actions + ["messagemodeai", "parazit_playershove", "parazit_playerkick"], controls)
        self.assertEqual(len(actions), len(set(actions)))
        self.assertIn("open parazit_keys", (ROOT / "pak/ui/parazit_options.menu").read_text())
        self.assertIn("ui/parazit_keys.menu", (ROOT / "pak/ui/menus.txt").read_text())
        reset = (ROOT / "src/ui/ui_main.cpp").read_text().split('parazitKeysReset"', 1)[1].split('};', 1)[0]
        self.assertCountEqual(actions, re.findall(r'\{ [^,]+, "([^"]+)" \}', reset))
        table = (ROOT / "src/ui/ui_shared.cpp").read_text().split("static bind_t g_bindings[] = {", 1)[1].split("/*", 1)[0]
        for action in actions + ["messagemodeai", "parazit_playershove", "parazit_playerkick"]:
            self.assertEqual(table.lower().count('"' + action.lower() + '"'), 1, action)

    def test_release_staging(self):
        with tempfile.TemporaryDirectory() as temp:
            dest = Path(temp)
            manifest = stage(dest, strict_private=True)
            check_private(dest)
            for relative in ("parazit.cfg", "przac/przac_forcecvar.cfg", "parazit-bind.cfg"):
                self.assertIn(dest / relative, manifest)
                self.assertEqual((dest / relative).read_text(), (ROOT / "parazit" / relative).read_text())
            self.assertFalse(server.active_settings((dest / "parazit.cfg").read_text()).keys() & client.policy().keys())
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
