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
