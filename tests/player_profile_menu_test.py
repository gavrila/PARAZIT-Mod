import re
import sys
import tempfile
import unittest
from pathlib import Path
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build-tools"))
from rebuild_supplemental_media import rebuild_media


class PlayerProfileMenuTest(unittest.TestCase):
    def test_profile_navigation_targets_are_registered(self):
        ui = ROOT / "pak/ui"
        menu_list = (ui / "menus.txt").read_text()
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        files = ("parazit_playerprofile.menu", "parazit_leaderboard.menu")
        source = ""
        for name in files:
            path = f'"ui/{name}"'
            self.assertIn(path, menu_list)
            self.assertIn(f"UI_ParseMenu({path})", loader)
            source += (ui / name).read_text()
        declared = re.findall(r'menuDef\s*\{\s*name\s+"([^"]+)"', source)
        self.assertEqual(len(declared), len(set(declared)))
        self.assertIn('if (!Q_stricmp(name, "parazitProfileNavigate"))', loader)
        targets = {
            "RANKS": "parazit_ranks", "CHALLENGES": "parazit_challenges",
            "MEDALS": "parazit_achievements", "LEADERS": "parazit_leaderboard",
            "CUSTOM": "parazit_profilecustomize",
        }
        profile = source.split("menuDef", 2)[1]
        for label, target in targets.items():
            self.assertIn(target, declared)
            self.assertRegex(profile, rf'"\^7{label}".*uiScript parazitProfileNavigate parazit_playerprofile {target}\s*\)')
        self.assertRegex(profile, r'"\^7REFRESH".*uiScript parazitProfileRequest')
        self.assertRegex(profile, r'"\^7BACK".*uiScript parazitProfileBack')

    def test_profile_and_leaderboard_keep_original_name_colors(self):
        ui = ROOT / "pak/ui"
        profile = (ui / "parazit_playerprofile.menu").read_text()
        # The profile header shows the player's own (coloured) name CVAR.
        self.assertIn('PROFILE_ROW( "player", 59, "name"', profile)
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        paint = loader.split("void Text_Paint_Ext", 1)[1].split("void Text_Paint(", 1)[0]
        self.assertIn("Q_IsColorString( s )", paint)
        # Server and client forward complete escapes instead of stripping them.
        client = (ROOT / "src/cgame/cg_servercmds.cpp").read_text(encoding="utf-8")
        self.assertIn("parazit::DisplayName(CG_Argv(3))", client)
        server = (ROOT / "src/game/parazit_globals.cpp").read_text(encoding="utf-8")
        self.assertIn("DisplayName(leaders[i].first)", server)

    def test_welcome_menu_registration_and_opt_in(self):
        ui = ROOT / "pak/ui"
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        menu = (ui / "parazit_welcome.menu").read_text()
        self.assertIn('"ui/parazit_welcome.menu"', (ui / "menus.txt").read_text())
        self.assertIn('UI_ParseMenu("ui/parazit_welcome.menu")', loader)
        self.assertIn('open parazit_welcome', (ui / "parazit_options.menu").read_text())
        self.assertIn('trap_Cvar_Register(NULL, "ui_parazitWelcomeAuto", "0", CVAR_ARCHIVE)', loader)
        self.assertIn('trap_Cvar_VariableValue("ui_parazitWelcomeSeen") == 0.f', loader)
        self.assertIn('uiScript parazitWelcomeInfo', menu)
        self.assertIn('setcvar ui_parazitWelcomeAuto 0 ; setcvar ui_parazitWelcomeSeen 1', menu)
        self.assertIn('setcvar ui_parazitWelcomeAuto 1 ; setcvar ui_parazitWelcomeSeen 0', menu)
        for target in ("ingame_serverinfo", "parazit_playerprofile", "parazit_camera",
                       "parazit_website", "parazit_discord", "parazit_options"):
            self.assertIn("open " + target, menu)

    def test_report_menu_registration_and_private_submission(self):
        ui = ROOT / "pak/ui"
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        server = (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8")
        menu = (ui / "parazit_report.menu").read_text()
        self.assertIn('"ui/parazit_report.menu"', (ui / "menus.txt").read_text())
        self.assertIn('UI_ParseMenu("ui/parazit_report.menu")', loader)
        self.assertIn('open parazit_report', (ui / "parazit_options.menu").read_text())
        for script in ("parazitReportOpen", "parazitReportSelect", "parazitReportSubmit"):
            self.assertIn("uiScript " + script, menu)
            self.assertIn('!Q_stricmp(name, "' + script + '")', loader)
        self.assertIn("ReportNameHash(selectedName)", loader)
        self.assertIn("ReportNameHash(name)", server)
        self.assertIn("authenticatedPlayerId(selection.targetSlot) != selection.targetId", server)
        self.assertIn("g_database->readReports(mine ? user : 0", server)
        self.assertIn("priv::base::reportReview", server)
        self.assertIn("if (!g_parazitPlayerReports.integer)", server)
        self.assertNotIn("trap_SendServerCommand(-1", server.split("static bool HandlePlayerReport", 1)[1].split("qboolean OnClientCommand", 1)[0])

    def test_evidence_dashboard_private_snapshot(self):
        ui = ROOT / "pak/ui"
        loader = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8")
        server = (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8")
        client = (ROOT / "src/cgame/cg_servercmds.cpp").read_text(encoding="utf-8")
        menu = (ui / "parazit_evidence.menu").read_text()
        self.assertIn('"ui/parazit_evidence.menu"', (ui / "menus.txt").read_text())
        self.assertIn('UI_ParseMenu("ui/parazit_evidence.menu")', loader)
        self.assertIn('open parazit_evidence', (ui / "parazit_options.menu").read_text())
        for script in ("parazitEvidenceOpen", "parazitEvidenceRefresh", "parazitEvidenceClose"):
            self.assertIn("uiScript " + script, menu)
            self.assertIn('!Q_stricmp(name, "' + script + '")', loader)
        self.assertIn("realtime - evidenceRequestAt >= 30000", loader)
        self.assertIn('trap_Cvar_Set("ui_parazitEvidenceRequest", "0")', client)
        self.assertIn("requested != received", client)
        self.assertIn("cg.demoPlayback", client.split('if (!Q_stricmp(cmd, "xevidence"))', 1)[1].split('if (!Q_stricmp(cmd, "xreportui"))', 1)[0])
        handler = server.split("static bool HandleEvidenceDashboard", 1)[1].split("static bool HandlePlayerReport", 1)[0]
        self.assertIn("!g_parazitEvidenceDashboard.integer || !CanReviewEvidence(slot)", handler)
        self.assertIn("!CanReviewReports(slot)", handler)
        self.assertIn("ReportNameHash(name)", handler)
        self.assertIn("countTargetCheatingReports(user", handler)
        self.assertNotIn("trap_SendServerCommand(-1", handler)

    def test_supplemental_pk3_cannot_override_ui_sources(self):
        with tempfile.TemporaryDirectory() as directory:
            source = Path(directory) / "old.pk3"
            target = Path(directory) / "media.pk3"
            names = ("menus.txt", "menudef.h", "menumacros.h", "ingame_main.menu",
                     "ingame_vote_misc.menu", "playonline.menu")
            with ZipFile(source, "w") as archive:
                for name in names:
                    archive.writestr(f"UI/{name}", b"stale")
                archive.writestr("ui/przclean/button.tga", b"gold artwork")
                archive.writestr("sound/menu/select.wav", b"audio")
            rebuild_media(source, target)
            with ZipFile(target) as archive:
                self.assertEqual(archive.namelist(), ["ui/przclean/button.tga", "sound/menu/select.wav"])
                self.assertEqual(archive.read("ui/przclean/button.tga"), b"gold artwork")


if __name__ == "__main__":
    unittest.main()
