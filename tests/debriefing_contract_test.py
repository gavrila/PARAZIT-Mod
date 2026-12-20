"""Regression guards for intermission/debriefing score and award retention."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class DebriefingContractTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.debriefing = (ROOT / "src/cgame/cg_debriefing.cpp").read_text(encoding="utf-8")
        cls.servercmds = (ROOT / "src/cgame/cg_servercmds.cpp").read_text(encoding="utf-8")
        cls.stats = (ROOT / "src/game/g_stats.cpp").read_text(encoding="utf-8")
        cls.scoreboard = (ROOT / "src/cgame/cg_scoreboard.cpp").read_text(encoding="utf-8")
        cls.draw = (ROOT / "src/cgame/cg_draw.cpp").read_text(encoding="utf-8")
        cls.multiview = (ROOT / "src/cgame/cg_multiview.cpp").read_text(encoding="utf-8")

    def test_startup_resets_score_request_throttle(self):
        startup = self.debriefing.split("void CG_Debriefing_Startup", 1)[1].split(
            "void CG_Debriefing_Shutdown", 1
        )[0]
        self.assertIn("cgs.dbLastRequestTime = 0;", startup)
        self.assertIn("cgs.dbLastScoreRequest = 0;", startup)
        self.assertIn("cgs.dbAwardsParsed = qfalse;", startup)
        self.assertIn("cg.scorePage = 0;", startup)
        self.assertIn("cg.scorePageCount = 1;", startup)

    def test_selected_client_bounds_use_valid_client_range(self):
        self.assertIn(
            "cgs.dbSelectedClient < 0 || cgs.dbSelectedClient >= MAX_CLIENTS",
            self.debriefing,
        )
        self.assertNotIn(
            "cgs.dbSelectedClient < 0 || cgs.dbSelectedClient > MAX_CLIENTS",
            self.debriefing,
        )

    def test_invalid_client_comparator_is_strict_weak_order(self):
        comparator = self.debriefing.split("int QDECL CG_SortPlayersByXP", 1)[1].split(
            "const char* CG_Debriefing_FullRankNameForClientInfo", 1
        )[0]
        self.assertIn("!cgs.clientinfo[ca].infoValid && !cgs.clientinfo[cb].infoValid", comparator)
        self.assertIn("return 0;", comparator)

    def test_map_restart_clears_previous_endgame_awards(self):
        restart = self.servercmds.split("static void CG_MapRestart( void ) {", 1)[1].split(
            "\n}\n// NERVE - SMF", 1
        )[0]
        self.assertIn("cgs.rpcsRoundAwards[0] = 0;", restart)
        self.assertIn("cgs.rpcsCombatAwards[0] = 0;", restart)
        self.assertIn("cgs.rpcsPerformanceAwards[0] = 0;", restart)
        self.assertIn("cgs.rpcsEndgameStats[0] = 0;", restart)
        self.assertIn("cgs.dbAwardsParsed = qfalse;", restart)

    def test_intermission_scoreboard_uses_snapshot_and_ignores_stale_live_gates(self):
        draw = self.scoreboard.split("qboolean CG_DrawScoreboard( void ) {", 1)[1]
        self.assertIn("if ( !cg.snap )", draw)
        self.assertIn("const bool intermission = cg.snap->ps.pm_type == PM_INTERMISSION;", draw)
        self.assertIn("cg_paused.integer && !intermission", draw)
        self.assertIn("!intermission && (cgs.gamestate == GS_WARMUP || cg.demoPlayback) && !cg.showScores", draw)
        self.assertIn("cg.cameraMode && !intermission", draw)
        self.assertIn("cg.showScores || intermission", draw)
        self.assertNotIn("cg.predictedPlayerState.pm_type == PM_INTERMISSION", draw)
        self.assertIn("trap_Key_GetCatcher() & KEYCATCH_UI", draw)

    def test_spectators_use_separate_neutral_paginated_panel(self):
        team = self.scoreboard.split("static int WM_TeamScoreboard(", 1)[1].split(
            "static void WM_SpectatorScoreboard(", 1
        )[0]
        self.assertNotIn("TEAM_SPECTATOR", team)
        self.assertIn("const int total = cg.teamPlayers[team];", team)
        self.assertIn("rows.capacity", team)
        self.assertIn("teamBottom - (y + 2 * SMALLCHAR_HEIGHT + 2)", self.scoreboard)
        self.assertIn("ScoreboardClampPage(cg.scorePage, pages)", team)
        self.assertIn("ScoreboardClampPage(cg.scorePage, pages)", self.scoreboard)
        self.assertIn("cg.scorePage + 1 < cg.scorePageCount", self.debriefing)
        spectator = self.scoreboard.split("static void WM_SpectatorScoreboard(", 1)[1].split(
            "static int CG_SortByKills", 1
        )[0]
        self.assertIn('CG_TranslateString("SPECTATORS")', spectator)
        self.assertIn("team != TEAM_SPECTATOR", spectator)
        self.assertIn("shown < capacity", spectator)
        self.assertIn("const int bottom = intermission ? 356 : 466;", self.scoreboard)
        self.assertIn("WM_SpectatorScoreboard(x, x_right, spectatorY", self.scoreboard)
        self.assertIn("key == K_MWHEELDOWN || key == K_MWHEELUP", self.debriefing)

    def test_camera_names_retain_et_color_codes(self):
        inset = self.draw.split("bool CG_DrawSpectatorMultiView( void ) {", 1)[1].split(
            "void CG_DrawKillCam", 1
        )[0]
        self.assertIn("ci.name, foreground, qfalse, qtrue", inset)
        self.assertIn("maxNameChars", inset)
        self.assertIn("nameColor, qfalse, qtrue", self.multiview)
        self.assertNotIn("colorYellow, qtrue, qtrue,", self.multiview)

    def test_endgame_awards_reset_connected_sorted_clients(self):
        self.assertIn("level.clients[level.sortedClients[i]].hasaward = qfalse;", self.stats)
        self.assertNotIn("level.clients[ i ].hasaward = qfalse;", self.stats)

    def test_ready_button_reaches_server_and_intermission_exits(self):
        cmds = (ROOT / "src/game/g_cmds.cpp").read_text(encoding="utf-8")
        main = (ROOT / "src/game/g_main.cpp").read_text(encoding="utf-8")
        self.assertIn('Q_stricmp( cmd, "imready" )', cmds)
        self.assertIn("G_MakeReady( ent );", cmds)
        exit_rule = main.split("void CheckIntermissionExit", 1)[1].split("ScoreIsTied", 1)[0]
        self.assertIn("g_intermissionReadyPercent.value", exit_rule)
        self.assertIn("ExitLevel();", exit_rule)


if __name__ == "__main__":
    unittest.main()
