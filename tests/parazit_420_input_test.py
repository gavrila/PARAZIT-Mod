"""Regression guards for the 4.2.0 Limbo/ESC and editor input fixes.

The real runtime validation is performed with ET Legacy 2.86.2, but these
source-level guards prevent the specific regressions fixed in 4.2.0 from
silently returning during future maintenance.
"""
from __future__ import annotations

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def read(rel: str) -> str:
    return (ROOT / rel).read_text(encoding="utf-8", errors="replace")


class LimboInputRegressionTest(unittest.TestCase):
    def test_editor_catcher_maintenance_never_clears_other_cgame_events(self) -> None:
        view = read("src/cgame/cg_view.cpp")
        self.assertNotIn("else if (catcher == KEYCATCH_CGAME)", view)
        self.assertNotIn('else if ( catcher == KEYCATCH_CGAME )', view)
        # The catcher may only be re-armed while one of the 4.2.0 editors is active.
        block = view.split("// PARAZIT-Mod 4.2.0: keep only our interactive editor", 1)[1]
        block = block.split("// Give pending role proofs", 1)[0]
        self.assertIn("CGAME_EVENT_HUDEDITOR", block)
        self.assertIn("CGAME_EVENT_CROSSHAIREDITOR", block)
        self.assertIn("trap_Key_SetCatcher(KEYCATCH_CGAME)", block)
        self.assertNotIn("trap_Key_SetCatcher(0)", block)

    def test_limbo_escape_closes_stock_panel(self) -> None:
        limbo = read("src/cgame/cg_limbopanel.cpp")
        fn = limbo.split("void CG_LimboPanel_KeyHandling(", 1)[1].split("\n}", 1)[0]
        self.assertIn("key == K_ESCAPE && down", fn)
        self.assertIn("CG_EventHandling( CGAME_EVENT_NONE, qfalse )", fn)
        self.assertIn('"openlimbomenu"', fn)

    def test_editors_consume_escape_and_restore_input(self) -> None:
        draw = read("src/cgame/cg_draw.cpp")
        hud = draw.split("void CG_ParazitHudEditorKey(", 1)[1].split("\n}", 1)[0]
        cross = draw.split("void CG_ParazitCrosshairEditorKey(", 1)[1].split("\n}", 1)[0]
        self.assertIn("key == K_ESCAPE && down", hud)
        self.assertIn("CG_ParazitHudEditorToggle(false)", hud)
        self.assertIn("key == K_ESCAPE && down", cross)
        self.assertIn("CG_ParazitCrosshairEditorToggle(false)", cross)
        toggle = draw.split("void CG_ParazitHudEditorToggle(", 1)[1].split("\n}", 1)[0]
        self.assertIn("CG_EventHandling(CGAME_EVENT_HUDEDITOR", toggle)
        self.assertIn("CG_EventHandling(CGAME_EVENT_NONE", toggle)

    def test_hud_editor_has_full_requested_controls(self) -> None:
        draw = read("src/cgame/cg_draw.cpp")
        section = draw.split("// PARAZIT-Mod 4.2.0: Interactive HUD editor", 1)[1]
        section = section.split("// Crosshair editor geometry", 1)[0]
        for token in (
            "CG_EditorSetAnchor", "CG_EditorApplyProps", "CG_EditorResetAnchor",
            "CG_EditorResetAll", "CG_EditorCycleAlignment", "CG_EditorToggleVisible",
            "CG_HudEditorSample", "LIVE PREVIEW", "RESET ELEMENT", "RESET ALL",
            "VISIBLE", "ALIGN", "scale %d%%", "opacity %d%%", "5% grid",
        ):
            self.assertIn(token, section)
        self.assertIn("cg_parazitWeaponStatsHUDAlign", read("src/cgame/cg_main.cpp"))
        self.assertIn("cg_parazitMedicIndicators", read("src/cgame/cg_main.cpp"))
        self.assertIn("cg_parazitKillCamPerspective", read("src/cgame/cg_main.cpp"))
        self.assertIn("cg_parazitSpectatorSmoothing", read("src/cgame/cg_main.cpp"))

    def test_medic_indicators_and_support_hooks_are_independent_of_funny_bots(self) -> None:
        server = read("src/game/g_parazit.cpp")
        self.assertIn("parazitMedicInd", server)
        self.assertIn("EvaluateMedicIndicator", server)
        self.assertIn("G_ParazitCompetitiveOnSupport(ent, 1, 1)", read("src/game/g_weapon.cpp"))
        self.assertIn("G_ParazitCompetitiveOnSupport(ent->parent, 2, healAmount)", read("src/game/g_items.cpp"))
        self.assertIn("G_ParazitCompetitiveOnSupport(ent->parent, 3, 1)", read("src/game/g_items.cpp"))
        revive = server.split("void G_ParazitFunnyBotRevive(", 1)[1].split("\n}", 1)[0]
        self.assertNotIn("G_ParazitCompetitiveOnSupport", revive)

    def test_live_web_stats_has_profiles_mastery_reports_and_performance(self) -> None:
        server = read("src/game/g_parazit.cpp")
        for token in ("weapon_mastery", "class_mastery", "profiles", "matches", "performance",
                      "readWeaponMasteryLeaders", "readClassMasteryLeaders",
                      "readPlayerProfilesForWeb", "readRecentMatchesForWeb"):
            self.assertIn(token, server)
        db = read("src/game/parazit_database.cpp")
        for token in ("Database::readWeaponMasteryLeaders", "Database::readClassMasteryLeaders",
                      "Database::readPlayerProfilesForWeb", "Database::readRecentMatchesForWeb"):
            self.assertIn(token, db)


if __name__ == "__main__":
    unittest.main()
