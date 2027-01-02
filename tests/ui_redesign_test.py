"""Regression guards for restored PARAZIT-Mod 3.2.6 Stable menus/UI assets."""
from pathlib import Path
import hashlib
import unittest

ROOT = Path(__file__).resolve().parents[1]

# Historical UI hashes, with approved updates and the retired credits artwork excluded.
UI_MANIFEST = {
    "assets/mp_arrow_spec.tga": "eb42eaf2204caa05d8be299ad78dbd94ae20cfa2c5363444df923b4f6cc08a9f",
    "assets/mp_spec.tga": "78a932123637a984f97df6c0854f5d457cf339d1cc99c897609de7ce10d40f50",
    "credits_parazit.menu": "5cdc3492f39dd707f7a93f6e901eac6f72306e04824dd1d59a9eef2dbc34f8d2",
    "ingame_main.menu": "19633f670c8fcda90a030281c477212c033eaf86bd207a85c74315121e18ba25",
    "ingame_messagemode.menu": "640e006d2acc7a46f1932ecc94c4a5a0bee2910745ac8cdc14b8dfa993ab3105",
    "ingame_privatemessage.menu": "5aaad0943bdf1c397945a31180d9a76323141c9a1ea2955b5be51dd10df0be80",
    "ingame_vote_generic.menu": "42e0b677e539a4fcbce5f936d59c2bfe9226a5eb6028cd218d3a70621b26f235",
    "ingame_vote_misc.menu": "ce641895cd518be7c5646701490c8bc845fe0046966c60e5eb33ef60d24c43bd",
    "ingame_vote_misc_refrcon.menu": "c3d1e36ce637d4693b9113147355d7edc1ccf1758529a98d98963eee180d2158",
    "menudef.h": "fe4e8e6f3c0af1bb43fdf6071cdd212e0c1650e2f848e59b86df4957c66d9b4d",
    "menumacros.h": "da05a45bd1cf6109f18cb34d919148c09a440187e53d6941a0b86e3fcdac0e43",
    "menus.txt": "0e679efce3a065c0ab917de59fb61d9ee2ba9dd67d6bed183df7339909cd9c6b",
    "parazit_adminchat.menu": "c8421bcc5d07fc7db10c6b13b9715105c21886f3900854e880b3897bc785e12a",
    "parazit_camera.menu": "b8629bd86514327f885e109639865a0a36db9afd72d5319812242d48f1e69650",
    "parazit_discord.cfg": "c2de07dc81b70fbef2b8f21c567a8136f9a73fc75ab5947bf57851b5ca217626",
    "parazit_discord.menu": "c13d6781eefcc599bf54920d6e17b33aa6b2cfeb1c683f3d7f5a431f35ca5e93",
    "parazit_display.menu": "9764903f8d955605e32042eb442ede65d5b64cccb3979ec3a6019cc5f75cc20a",
    "parazit_evidence.menu": "870c59dc0918404ec2debb5037ed32f9b1c87cbbdf8e7a031fbfcbb6392ff076",
    "parazit_keys.menu": "3767e2870f4085ae1c3309789b7a441da9c8efcc9ba6e23d4bef2f147d764528",
    "parazit_leaderboard.menu": "261827fe1035f95a1108263a3b12911d4b20281578dd03632dc9eee2413117a4",
    "parazit_main.menu": "984c078de555fad1d5f8842b144c4c34a03b0a6b8def613e9659f2e13b6af820",
    "parazit_misc.menu": "ef65082d749f6883afdc5610faa23fbc8c2d3b7b6e51045ced44dc4613ee93e6",
    "parazit_options.menu": "6377d941517addde7597c7ee66caa199fe4075e9c5cf6725a80d42778d9feada",
    "parazit_playerprofile.menu": "10ae60c42aa396e212f6a9ca6c8d062e9c645594ffc81babcc2fd050f8bde3db",
    "parazit_report.menu": "94985f625f05952a9f3a26f36dd44eb1dfe2dca8d67dbc7384987ca33cd1ca5c",
    "parazit_sound.menu": "7082537767272507a3922415ce70836b8500082ace4c1b94d76a691a24a9d6f8",
    "parazit_website.cfg": "c2de07dc81b70fbef2b8f21c567a8136f9a73fc75ab5947bf57851b5ca217626",
    "parazit_website.menu": "9264b131d84b7dfc191d41e9a1fee8acac7bdb187c226b99cc76f40e91285fcb",
    "parazit_welcome.menu": "af4673b3e21c14a699655d628b58c666f9684658926fed03010319f5cbc2eabf",
    "playonline.menu": "f60935572623dc2b69737f7aef6315ba74c00461b91df43e0c3c4221de620c36",
    "przclean/accent.tga": "d16e23dbe98fb3f63dd8f19fafe8429ea2e2192e9637d55708eecc04a7a6836a",
    "przclean/button.tga": "81ad2b917332ad43e44e41faa385d682a07a1154b01c97f997a95c7c44a3e7f9",
    "przclean/button_wide.tga": "631f3e00d76ba1ccdcbbbfe6dbf8588d1e8e67ad2d52d7d6eda824f585da783d",
    "przclean/chat_clan_header.tga": "ea09723aa2fc91a8cd208906a0e0fb481f2bca604fdb5a6851de9e8a00c01261",
    "przclean/chat_panel.tga": "a09b34c171da342576b467c821eb6792eb2f4c4908738d4c502e22dc54c8f7ea",
    "przclean/clan_header.tga": "ea09723aa2fc91a8cd208906a0e0fb481f2bca604fdb5a6851de9e8a00c01261",
    "przclean/header.tga": "fcda2222e56d297e55ba62fd192e38ff4876e560dbde7d01ef926c235d962102",
    "przclean/icons/general.tga": "e7b57ef4e5575843af09a391b6afedbd057e4abf854ba554cbee947182f84dad",
    "przclean/icons/vote.tga": "71af04706d13b88f2627052695c9f55067357951e06375a4f964934d945e80d8",
    "przclean/logo.tga": "b87e6c82b8c4dd6de91e96cec60218a3b5b1dbcbd696cc36e6e4fc90d28ef6e3",
    "przclean/main_header.tga": "4d21fbf4faca263190223f9a46f4d5f37719cdac5123eca30fa6f161458d4596",
    "przclean/panel.tga": "a6461cfd2cb6970f5faea44e0426b84b41d390813c1e59d350e376426ab4321e",
    "przclean/panel_dock.tga": "5cfb2f4d187c5a8668ae89a9342fae70ebcbdac6a31445baec856478bf7c3279",
    "przclean/panel_main.tga": "6a13bbcfd9e852e2676372642686bb49be7d1e1c579d73f585753c54e7e40d21",
}
UI_MAIN_V326_SHA256 = "86bf539a4ab0a486ec6ab287fb31e1506527ff3700e989e6c27f5707b2e922e8"

# 4.1.0 adds the approved Game Assistant status toggle (display menu) and the
# unassigned private assistant input key binding (keys menu). 4.2.0 adds the
# unassigned shove/kick bind entries to the keys menu. 4.2.1 adds the optional
# message HUD editor and HTTP download selection; other UI files stay byte-exact.
UI_41_ASSISTANT_ADDITIONS = {
    "parazit_display.menu": "485dbec7f1c22eb6a7ca3741d1b8637cf71b389b35f3e9332dfd0edb6066b9f4",
    "menudef.h": "101dc787b6362b7c7a864ff68ba50dcdf9b032b66c26d3aa53b907cfc8c39dda",
    "parazit_misc.menu": "7102a00f3adbebb74a89daad43092fa8b2aa57c898e97b4d7b2d392c459e3425",
    "parazit_keys.menu": "8d3cde566fd543a8835ae7a898ec42b260b200915e500e6bbad663e4f9194483",
}


def sha256(path):
    data = path.read_bytes()
    if path.suffix.lower() != ".tga":
        data = data.replace(b"\r\n", b"\n")
    return hashlib.sha256(data).hexdigest()


class UiRestorationTest(unittest.TestCase):
    def test_ui_menu_assets_match_326_stable_exactly(self):
        ui = ROOT / "pak/ui"
        actual = {p.relative_to(ui).as_posix() for p in ui.rglob("*") if p.is_file()}
        self.assertEqual(actual, set(UI_MANIFEST) | {"parazit_menu_registry.txt", "parazit_menu_dossier.menu"})
        for name, expected in UI_MANIFEST.items():
            actual_hash = sha256(ui / name)
            if name in UI_41_ASSISTANT_ADDITIONS:
                self.assertEqual(actual_hash, UI_41_ASSISTANT_ADDITIONS[name], name)
            else:
                self.assertEqual(actual_hash, expected, name)

    def test_ui_vm_uses_dossier_registry(self):
        main = (ROOT / "src/ui/ui_main.cpp").read_text()
        self.assertIn('UI_LoadMenus("ui/parazit_menu_registry.txt", qfalse)', main)
        self.assertIn('UI_ParseMenu("ui/parazit_menu_dossier.menu")', main)
        shared = (ROOT / "src/ui/ui_shared.cpp").read_text()
        for old, new in (("ingame_main", "main"), ("ingame_vote", "vote"), ("parazit_options", "parazit")):
            self.assertIn(f'!Q_stricmp(p, "{old}")) target = "parazit_menu_{new}"', shared)
        self.assertIn("menuDef_t *target = Menus_FindByName(p);", shared)

    def test_message_editor_is_optional_and_complete(self):
        menu = (ROOT / "pak/ui/parazit_display.menu").read_text()
        helper = (ROOT / "src/ui/parazit_hud_editor.inc").read_text()
        main = (ROOT / "src/ui/ui_main.cpp").read_text()
        for index in range(7):
            self.assertIn(f"uiScript parazitHudLoad {index}", menu)
        for field in ("Position", "X", "Y", "Scale", "Opacity", "Duration",
                      "Lines", "Spacing", "Align", "Enabled"):
            self.assertIn("ui_przHud" + field, menu)
            self.assertIn("ui_przHud" + field, helper)
        for script in ("parazitHudApply", "parazitHudReset", "parazitHudLoad"):
            self.assertIn(script, main)
        self.assertIn("UI_PARAZIT_HUD_PREVIEW", menu)
        self.assertIn("parazit::HudRow", helper)
        self.assertIn("policy.mode != 2", (ROOT / "src/cgame/cg_main.cpp").read_text())

    def test_340_redesign_files_removed(self):
        for rel in ("pak/ui/prz340", "pak/ui/parazit_hub.menu",
                    "pak/scripts/parazit_theme.shader",
                    "pak/parazit_profile_low.cfg", "pak/parazit_profile_balanced.cfg",
                    "pak/parazit_profile_high.cfg", "pak/parazit_profile_ultra.cfg",
                    "build-tools/generate_parazit_theme.py"):
            self.assertFalse((ROOT / rel).exists(), rel)
        menus = (ROOT / "pak/ui/menus.txt").read_text()
        self.assertNotIn("parazit_hub", menus)
        self.assertNotIn("credits_jaymod", menus)
        self.assertFalse((ROOT / "pak/ui/credits_jaymod.menu").exists())
        self.assertFalse((ROOT / "pak/ui/assets/jaymod.tga").exists())
        ui_main = (ROOT / "src/ui/ui_main.cpp").read_text(encoding="utf-8", errors="replace")
        for removed in ("UI_PARAZIT_CROSSHAIR_PREVIEW", "UI_PARAZIT_CVAR_LIST",
                        "parazitHudSave", "parazitProfileTheme", "parazitConfigSave",
                        "prz340", "parazit_hub.menu"):
            self.assertNotIn(removed, ui_main, removed)

    def test_original_326_menus_and_branding_present(self):
        main = (ROOT / "pak/ui/ingame_main.menu").read_text()
        for marker in ("ui/przclean/panel_main", "ui/przclean/logo",
                       "^7LIMBO MENU", "PARAZIT OPTIONS", "SERVER INFO",
                       "^7SCORE", "^7CONSOLE", "DISCONNECT", "PLAYER PROFILE"):
            self.assertIn(marker, main)
        for menu_file in (ROOT / "pak/ui").glob("*.menu"):
            text = menu_file.read_text(encoding="utf-8", errors="ignore")
            self.assertNotIn("ui/prz340/", text, menu_file.name)
            self.assertNotIn("parazit_hub", text, menu_file.name)
        for name in ("credits_parazit.menu", "ingame_main.menu", "ingame_messagemode.menu",
                     "ingame_privatemessage.menu", "parazit_adminchat.menu",
                     "parazit_evidence.menu", "parazit_leaderboard.menu",
                     "parazit_options.menu", "parazit_playerprofile.menu",
                     "parazit_report.menu", "parazit_welcome.menu"):
            text = (ROOT / "pak/ui" / name).read_text(encoding="utf-8", errors="ignore")
            self.assertIn("ui/przclean/", text, name)
        profile = (ROOT / "pak/ui/parazit_playerprofile.menu").read_text()
        for page in ("parazit_playerprofile", "parazit_ranks", "parazit_challenges",
                     "parazit_achievements", "parazit_profilecustomize"):
            self.assertIn(f'name "{page}"', profile)
        self.assertNotIn("parazit_profile_stats", profile)
        self.assertNotIn("parazit_profile_history", profile)

    def test_hud_editor_widgets_removed_from_cgame(self):
        for path in ("src/cgame/cg_draw.cpp", "src/cgame/cg_main.cpp", "src/cgame/cg_local.h"):
            text = (ROOT / path).read_text(encoding="utf-8", errors="replace")
            for removed in ("cg_parazitHudClock", "cg_parazitHudStats", "cg_parazitHudPerf",
                            "CG_DrawParazitHudWidgets"):
                self.assertNotIn(removed, text, f"{path}: {removed}")
        quick = (ROOT / "build-tools/config_quick_reference.txt").read_text()
        self.assertNotIn("cg_parazitHudClock", quick)

    def test_340_backend_improvements_preserved(self):
        server = (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8", errors="replace")
        client = (ROOT / "src/cgame/cg_servercmds.cpp").read_text(encoding="utf-8", errors="replace")
        commands = (ROOT / "src/cgame/cg_consolecmds.cpp").read_text(encoding="utf-8", errors="replace")
        transport = (ROOT / "src/bgame/ncs_transport.h").read_text(encoding="utf-8", errors="replace")
        tinfo = (ROOT / "src/bgame/parazit_tinfo_rules.h").read_text(encoding="utf-8", errors="replace")
        cg_main = (ROOT / "src/cgame/cg_main.cpp").read_text(encoding="utf-8", errors="replace")
        for marker in ("xsecuritypanel", "xadminpanel", "tinfo2", "CG_ParseTeamInfoChunk"):
            self.assertIn(marker, client, marker)
        for marker in ("parazit_profile_request", "parazit_profile_prestige",
                       "parazitAdminCmd", "parazitServerConsole"):
            self.assertIn(marker, commands, marker)
        for marker in ("HandleReportExport", "CsvReportRow", "HandleSecurityPanel",
                       "HandleAdminPanel", "CanReviewEvidence", "CanReviewReports"):
            self.assertIn(marker, server, marker)
        self.assertIn("ParazitNcsValueFits", transport)
        self.assertIn("ParazitTinfoChunks", tinfo)
        for marker in ("parazit_tinfo", "parazit_dropack", "ncsproto"):
            self.assertIn(marker, cg_main, marker)
        self.assertTrue((ROOT / "src/game/parazit_database.cpp").is_file())
        self.assertTrue((ROOT / "src/bgame/parazit_artillery_warning_rules.h").is_file())

    def test_original_display_controls_and_hud_options_pages_present(self):
        for name in ("parazit_display.menu", "parazit_keys.menu",
                     "parazit_camera.menu", "parazit_sound.menu",
                     "parazit_misc.menu", "parazit_evidence.menu",
                     "parazit_report.menu", "parazit_welcome.menu",
                     "credits_parazit.menu"):
            self.assertTrue((ROOT / "pak/ui" / name).is_file(), name)
        display = (ROOT / "pak/ui/parazit_display.menu").read_text(encoding="utf-8", errors="ignore")
        self.assertIn("parazit_display", display)
        # Approved 4.1.0 additive Game Assistant controls (do not alter the
        # remaining 3.2.6 menu contents protected by the manifest above).
        self.assertIn("cg_parazitAIAssistantHUD", display)
        keys = (ROOT / "pak/ui/parazit_keys.menu").read_text(encoding="utf-8", errors="ignore")
        self.assertIn("messagemodeai", keys)


if __name__ == "__main__":
    unittest.main()
