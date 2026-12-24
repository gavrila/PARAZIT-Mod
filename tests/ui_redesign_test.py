"""Regression guards for the PARAZIT-Mod 3.3.0+ native UI redesign."""
from pathlib import Path
import re
import struct
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
import generate_client_reference as client_reference


class UiRedesignTest(unittest.TestCase):
    def test_original_theme_assets_and_shader(self):
        theme = ROOT / "pak/ui/prz340"
        expected = {
            "panel.tga": (512, 512),
            "panel_main.tga": (512, 1024),
            "panel_dock.tga": (512, 1024),
            "chat_panel.tga": (512, 512),
            "header.tga": (512, 64),
            "main_header.tga": (512, 64),
            "chat_clan_header.tga": (512, 64),
            "clan_header.tga": (512, 64),
            "button.tga": (512, 64),
            "button_wide.tga": (512, 64),
        }
        for name, (width, height) in expected.items():
            data = (theme / name).read_bytes()
            self.assertGreater(len(data), 18, name)
            actual = struct.unpack_from("<HH", data, 12)
            self.assertEqual(actual, (width, height), name)
            self.assertEqual(data[16], 32, f"{name} should be 32-bit TGA")
        self.assertEqual((theme / "logo.tga").read_bytes(),
                         (ROOT / "pak/ui/przclean/logo.tga").read_bytes())
        shader = (ROOT / "pak/scripts/parazit_theme.shader").read_text()
        for name in ("panel_main", "main_header", "logo", "panel", "button", "header",
                     "panel_dock", "chat_panel", "chat_clan_header"):
            self.assertIn(f"ui/prz340/{name}", shader)
        self.assertIn("panel_main_dynamic", shader)
        self.assertIn("logo_animated", shader)

    def test_theme_generator_reproduces_shipped_assets(self):
        generator = (ROOT / "build-tools/generate_parazit_theme.py").read_text()
        self.assertIn("original", generator.lower())
        self.assertIn("prz340", generator)
        self.assertIn("SRC_LOGO", generator)

    def test_new_menus_registered_and_assets_resolve(self):
        ui = ROOT / "pak/ui"
        manifest = (ui / "menus.txt").read_text()
        self.assertEqual(manifest.count('"ui/parazit_hub.menu"'), 1)
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        self.assertIn('UI_ParseMenu("ui/parazit_hub.menu")', loader)
        hub = (ui / "parazit_hub.menu").read_text()
        declared = re.findall(r'menuDef\s*\{\s*name\s+"([^"]+)"', hub)
        self.assertEqual(len(declared), len(set(declared)))
        for name in ("parazit_security", "parazit_admin", "parazit_serverinfo",
                     "parazit_config_profiles", "parazit_hud_editor", "parazit_crosshair",
                     "parazit_cvar_configurator", "parazit_weapon_info"):
            self.assertIn(name, declared)
        for menu_file in ui.glob("*.menu"):
            text = menu_file.read_text(encoding="utf-8", errors="ignore")
            for asset in re.findall(r'ui/prz340/([A-Za-z0-9_]+)', text):
                self.assertTrue((ui / "prz340" / f"{asset}.tga").is_file(),
                                f"{menu_file.name}: missing {asset}.tga")

    def test_new_ui_scripts_are_implemented(self):
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        for menu_file in ("parazit_hub.menu", "parazit_main.menu", "parazit_options.menu",
                          "parazit_playerprofile.menu"):
            text = (ROOT / "pak/ui" / menu_file).read_text()
            for script in re.findall(r'uiScript\s+(\w+)', text):
                self.assertIn(f'"{script}"', loader, f"{menu_file}: unhandled uiScript {script}")
        for script in ("parazitResume", "parazitTeamClass", "parazitDisconnect",
                       "parazitBackFromSub", "parazitHudSave", "parazitHudLoad",
                       "parazitHudReset", "parazitProfileTheme", "parazitConfigSave",
                       "parazitConfigLoad", "parazitConfigBackup", "parazitConfigRestore",
                       "parazitCvarOpen", "parazitCvarUp", "parazitCvarDown",
                       "parazitCvarNext", "parazitCvarReset", "parazitSecurityRefresh",
                       "parazitAdminRefresh", "parazitAdminOpen", "parazitAdminAction",
                       "parazitServerInfoRefresh", "parazitServerConsole",
                       "parazitProfilePrestige"):
            self.assertIn(f'"{script}"', loader, script)

    def test_ownerdraw_handlers_registered(self):
        menudef = (ROOT / "pak/ui/menudef.h").read_text()
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        for symbol in ("UI_PARAZIT_CROSSHAIR_PREVIEW", "UI_PARAZIT_CVAR_LIST"):
            self.assertIn(symbol, menudef)
            self.assertIn(symbol, loader)
        self.assertIn("UI_ParazitDrawCvarList", loader)
        self.assertIn("BG_setCrosshair", loader)
        for cvar in ("cg_parazitHudClock", "cg_parazitHudStats", "cg_parazitHudPerf"):
            self.assertIn(f'"{cvar}"', (ROOT / "src/cgame/cg_main.cpp").read_text())

    def test_graphics_profiles_only_use_registered_client_cvars(self):
        # Refresh registration inventory to current source.
        self.assertTrue(client_reference.registrations())
        rows = client_reference.registrations()
        registered = {row[0].lower() for row in rows}
        for name in ("low", "balanced", "high", "ultra"):
            path = ROOT / "pak" / f"parazit_profile_{name}.cfg"
            self.assertTrue(path.is_file(), path.name)
            for cvar in re.findall(r'^seta\s+(\w+)\s+"', path.read_text(), re.M):
                self.assertIn(cvar.lower(), registered, f"{path.name}: {cvar}")

    def test_security_admin_panels_are_server_authoritative(self):
        server = (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8")
        client = (ROOT / "src/cgame/cg_servercmds.cpp").read_text(encoding="utf-8")
        commands = (ROOT / "src/cgame/cg_consolecmds.cpp").read_text(encoding="utf-8")
        security = server.split("static bool HandleSecurityPanel", 1)[1].split(
            "static bool HandleAdminPanel", 1)[0]
        admin = server.split("static bool HandleAdminPanel", 1)[1].split(
            "qboolean OnClientCommand", 1)[0]
        self.assertIn("CanReviewEvidence(slot)", security)
        self.assertIn("EvidenceReview permission required", security)
        self.assertIn("level.time - last < 1000", security)
        self.assertIn("getClientLevel(slot)", admin)
        self.assertIn("adminLevel <= 0", admin)
        self.assertIn("level.time - last < 1000", admin)
        self.assertNotIn("trap_SendServerCommand(-1", security + admin)
        self.assertIn('"xsecuritypanel"', client)
        self.assertIn('"xadminpanel"', client)
        self.assertIn("parazitAdminCmd", commands)
        self.assertIn('say !%s', commands)
        self.assertIn("trap_SendClientCommand(command)", commands)
        self.assertIn("parazitServerConsole", commands)
        export_handler = server.split("static bool HandleReportExport", 1)[1].split(
            "static bool HandleSecurityPanel", 1)[0] if "static bool HandleReportExport" in server else ""
        self.assertIn("CanReviewReports(slot)", export_handler)
        self.assertIn("readReportsForExport", export_handler)
        self.assertIn("level.time - last < 5000", export_handler)
        self.assertNotIn("trap_SendServerCommand(-1", export_handler)
        evidence = (ROOT / "pak/ui/parazit_evidence.menu").read_text()
        self.assertIn("uiScript parazitReportExport", evidence)
        self.assertIn('"parazitReportExport"', (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8"))
        self.assertIn("CsvReportRow", (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8"))

    def test_profile_pages_and_privacy_controls(self):
        menu = (ROOT / "pak/ui/parazit_playerprofile.menu").read_text()
        for name in ("parazit_profile_stats", "parazit_profile_history"):
            self.assertIn(f'name "{name}"', menu)
        self.assertIn('"ui_parazitProfileRecords"', menu)
        self.assertIn('"ui_parazitWeaponRow5"', menu)
        self.assertIn('"ui_parazitMatchRow5"', menu)
        self.assertIn("ui_parazitProfilePrivacy", menu)
        self.assertIn("uiScript parazitProfilePrestige", menu)
        server = (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8")
        for script in ("parazit_profile_request", "parazit_profile_save", "parazit_profile_prestige"):
            self.assertIn(script, server)

    def test_branding_and_theme_references(self):
        for name in ("parazit_main.menu", "ingame_main.menu", "parazit_options.menu"):
            text = (ROOT / "pak/ui" / name).read_text()
            self.assertIn("^1PA^3RAZ^4IT^2-Clan", text, name)
            self.assertIn("ui/prz340/", text, name)
        self.assertIn("ui/prz340/", (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
