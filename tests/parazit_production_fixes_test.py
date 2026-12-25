"""Source guards for 3.4.0 production fixes: shortcut sharing, !help layout, LAST STAND newline."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class ProductionFixGuards(unittest.TestCase):
    def test_last_stand_uses_real_command_newline(self):
        text = (ROOT / "src/game/Client.cpp").read_text(encoding="utf-8")
        line = next(line for line in text.splitlines() if "LAST STAND" in line and "Get to cover" in line)
        # The C++ source must contain \n (newline escape), not a double-backslash literal.
        self.assertIn('Get to cover!\\n', line)
        self.assertNotIn('Get to cover!\\\\n', line)

    def test_roadmap_notifications_use_real_command_newlines(self):
        text = (ROOT / "src/game/parazit_roadmap.cpp").read_text(encoding="utf-8")
        print_line = next(line for line in text.splitlines() if 'trap_SendServerCommand(slot, va("print' in line)
        self.assertIn('%s\\n', print_line)
        self.assertNotIn('%s\\\\n', print_line)
        lms_line = next(line for line in text.splitlines() if "LAST MAN STANDING:" in line)
        self.assertIn('XP)\\n', lms_line)
        self.assertNotIn('XP)\\\\n', lms_line)

    def test_map_rating_has_console_reachable_alias(self):
        # rate is a client network cvar in the ET console, so maprate provides a
        # server-command alias that players can invoke from the console/binds.
        text = (ROOT / "src/game/parazit_roadmap.cpp").read_text(encoding="utf-8")
        self.assertIn('!Q_stricmp(cmd, "maprate")', text)
        self.assertIn('Usage: maprate <1-5> [map]', text)

    def test_custom_commands_use_shared_shortcut_expansion(self):
        custom = (ROOT / "src/game/cmd/CustomCommand.cpp").read_text(encoding="utf-8")
        self.assertIn("parazit_chat_shortcuts.h", custom)
        self.assertIn("ExpandCustomCommand", custom)
        self.assertIn("G_FillChatShortcutValues", custom)
        self.assertIn("g_shortcuts.integer", custom)
        # Legacy target conflict resolution and console fallback stay explicit.
        self.assertIn("hasLegacyTarget", custom)
        self.assertIn('"Server"', custom)
        source = (ROOT / "src/bgame/parazit_chat_shortcuts.h").read_text(encoding="utf-8")
        for letter in "adhklnprstw":
            self.assertIn(f"case '{letter}'", source)
        self.assertIn("AppendCustomCommandValue", source)
        self.assertIn("c == ';'", source)

    def test_help_uses_groups_permissions_and_paged_output(self):
        help_cpp = (ROOT / "src/game/cmd/Help.cpp").read_text(encoding="utf-8")
        self.assertIn("help_rules.h", help_cpp)
        self.assertIn("parazit::help::FormatHelp", help_cpp)
        self.assertIn("Page::report", help_cpp)
        self.assertIn("command->hasPermission(txt)", help_cpp)
        self.assertIn("Privilege::TYPE_CUSTOM", help_cpp)
        rules = (ROOT / "src/game/cmd/help_rules.h").read_text(encoding="utf-8")
        for title in ("^1PA^3RAZ^4IT^2 Server Commands", "^1PA^3RAZ^4IT^2 Admin Commands",
                      "^1PA^3RAZ^4IT^2 Funny Commands"):
            self.assertIn(title, rules)
        self.assertIn("^7Total available commands: ", rules)


if __name__ == "__main__":
    unittest.main()
