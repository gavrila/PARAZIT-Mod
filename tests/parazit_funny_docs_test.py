"""Release guards for the PARAZIT-Mod 4.0.5 Funny Bot AI documentation and data."""

from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]

FUNNY_CVARS = [
    "g_parazitFunnyBots", "g_parazitFunnyBotChance", "g_parazitFunnyBotInterval",
    "g_parazitFunnyBotLanguage", "g_parazitFunnyBotProfanity",
    "g_parazitFunnyBotProfanityChance", "g_parazitFunnyBotRotation",
    "g_parazitFunnyBotNoRepeat", "g_parazitFunnyBotPersonality",
    "g_parazitFunnyBotMemory", "g_parazitFunnyBotEmotions",
    "g_parazitFunnyBotConversation", "g_parazitFunnyBotConversationChance",
    "g_parazitFunnyBotConversationDelay", "g_parazitFunnyBotNames",
    "g_parazitFunnyBotChatColors", "g_parazitFunnyBotCommands",
    "g_parazitFunnyBotCommandChance", "g_parazitFunnyBotCommandInterval",
    "g_parazitFunnyBotSounds", "g_parazitFunnyBotSoundChance",
    "g_parazitFunnyBotSoundInterval", "g_parazitFunnyBotPlayDead",
    "g_parazitFunnyBotPlayDeadChance", "g_parazitFunnyBotGlobalInterval",
    "g_parazitFunnyBotMaxMessagesPerMinute", "g_parazitFunnyBotDebug",
]


class FunnyBotDocsTest(unittest.TestCase):
    def test_funny_bot_guide_and_examples(self):
        guide = (ROOT / "docs/FUNNY_BOT.md").read_text(encoding="utf-8")
        for needle in ("2400", "2000", "400", "16", "119", "z_prz_2027_sound.pk3",
                       "z_parazit_media.3.2.6.pk3", "BANANA_TRAP", "GHOST_MODE",
                       "parazit_funnybot_status", "Play Dead", "g_parazitFunnyBotState",
                       "never execute", "ASCII transliteration", "RIVAL_KILL",
                       "Contexts", "Emotions", "15-minute", "12"):
            self.assertIn(needle, guide)
        for index in range(1, 9):
            self.assertRegex(guide, rf"\*\*{index}\. [^\n]+\n\n```cfg\n")
        self.assertEqual(len(re.findall(r"^\*\*[1-8]\. ", guide, re.M)), 8)
        for cvar in FUNNY_CVARS:
            self.assertIn(cvar, guide)
            self.assertIn(f"set {cvar}", (ROOT / "parazit/parazit.cfg").read_text(encoding="utf-8"))

    def test_template_defaults_and_external_media(self):
        cfg = (ROOT / "parazit/parazit.cfg").read_text(encoding="utf-8")
        self.assertRegex(cfg, r'(?m)^set g_parazitFunnyBots\s+"63"$')
        self.assertRegex(cfg, r'(?m)^set g_parazitFunnyBotLanguage\s+"5"$')
        self.assertRegex(cfg, r'(?m)^set g_parazitFunnyBotProfanity\s+"3"$')
        self.assertRegex(cfg, r'(?m)^set g_parazitFunnyBotMaxMessagesPerMinute\s+"12"$')
        main = (ROOT / "src/game/g_main.cpp").read_text(encoding="utf-8")
        # Compiled default stays opt-in/off even when the public template opts in.
        self.assertRegex(main, r'\{\s*&g_parazitFunnyBots,\s*"g_parazitFunnyBots",\s*"0"')
        for setting in ("g_parazitFunnyBotLanguage", "g_parazitFunnyBotProfanityChance",
                        "g_parazitFunnyBotConversationDelay", "g_parazitFunnyBotGlobalInterval",
                        "g_parazitFunnyBotMaxMessagesPerMinute", "g_parazitFunnyBotState",
                        "g_parazitFunnyBotMemory", "g_parazitFunnyBotEmotions"):
            self.assertIn(f'"{setting}"', main)
        setup = (ROOT / "docs/SERVER_SETUP.md").read_text(encoding="utf-8")
        for needle in ("z_prz_2027_sound.pk3", "z_parazit_media.3.2.6.pk3", "commands.db", "FUNNY_BOT.md"):
            self.assertIn(needle, setup)
        wiki = (ROOT / "build-tools/sync_wiki.py").read_text(encoding="utf-8")
        self.assertIn('"PARAZIT-Funny-Bot": "docs/FUNNY_BOT.md"', wiki)

    def test_colored_names_list_matches_source(self):
        header = (ROOT / "src/game/parazit_funny_names.h").read_text(encoding="utf-8")
        names = re.findall(r'"(\^[^"]+)"', header)
        self.assertGreaterEqual(len(names), 100)
        self.assertEqual(len(names), 119)
        visible = {re.sub(r"\^[1-7]", "", name) for name in names}
        self.assertEqual(len(visible), len(names))
        self.assertTrue(all(len(name) <= 35 for name in names))
        guide = (ROOT / "docs/development/4.0.5-funny-bot-names.md").read_text(encoding="utf-8")
        self.assertEqual(re.findall(r"^\| \d+ \| `(\^[^`]+)` \|", guide, re.M), names)

    def test_release_metadata_and_history(self):
        info = (ROOT / "project/info.db").read_text(encoding="utf-8")
        self.assertRegex(info, r"(?m)^versionMajor\s*=\s*4$")
        self.assertRegex(info, r"(?m)^versionMinor\s*=\s*2$")
        self.assertRegex(info, r"(?m)^versionPoint\s*=\s*0$")
        self.assertRegex(info, r"(?m)^releaseChannel\s*=\s*stable$")
        changelog = (ROOT / "CHANGELOG.md").read_text(encoding="utf-8")
        self.assertIn("## 4.2.0 (Stable)", changelog)
        self.assertIn("## 4.1.1 (Stable)", changelog)
        self.assertIn("## 4.1.0 (Stable)", changelog)
        self.assertIn("## 4.0.5 (Stable)", changelog)
        readme = (ROOT / "README.md").read_text(encoding="utf-8")
        self.assertIn("4.2.0", readme)
        self.assertIn("4.1.1", readme)
        self.assertIn("4.1.0", readme)
        self.assertIn("4.0.5", readme)
        self.assertIn("docs/FUNNY_BOT.md", readme)
        index = (ROOT / "docs/index.md").read_text(encoding="utf-8")
        self.assertIn("development/4.2.0-status", index)
        self.assertIn("development/4.1.0-status", index)
        self.assertIn("AI_ASSISTANT", index)
        self.assertIn("HUMAN_AI", index)
        self.assertIn("development/4.0.5-status", index)


if __name__ == "__main__":
    unittest.main()
