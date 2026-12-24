#!/usr/bin/env python3
"""Regression guards for 3.4.0 server hot-path optimizations and benchmarks."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


def read(path):
    return (ROOT / path).read_text(encoding="utf-8", errors="replace")


class HotpathRegressionTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.missile = read("src/game/g_missile.cpp")
        cls.main = read("src/game/g_main.cpp")
        cls.active = read("src/game/g_active.cpp")
        cls.weapon = read("src/game/g_weapon.cpp")
        cls.rules = read("src/bgame/parazit_artillery_warning_rules.h")

    def test_single_pass_team_explosive_counters(self):
        self.assertIn("void G_CountTeamExplosives( int landmines[4], int tripmines[4] )", self.missile)
        self.assertIn("int G_CountTeamLandmines ( team_t team )", self.missile)
        self.assertIn("return landmines[team];", self.missile)
        self.assertIn("return tripmines[team];", self.missile)
        self.assertIn("G_CountTeamExplosives(landmines, tripmines);", self.main)
        self.assertNotIn("MAX_TEAM_LANDMINES - G_CountTeamLandmines", self.main)
        self.assertNotIn("MAX_TEAM_TRIPMINES - G_CountTeamTripmines", self.main)

    def test_artillery_hint_uses_once_per_frame_threat_cache(self):
        self.assertIn("struct ArtilleryThreat", self.rules)
        self.assertIn("inline bool ArtilleryThreatNear(", self.rules)
        self.assertIn("static void G_RefreshArtilleryThreats()", self.active)
        self.assertIn("s_artilleryThreatFrame = level.framenum;", self.active)
        self.assertIn("parazit::ArtilleryThreatNear( s_artilleryThreats, s_artilleryThreatCount,", self.active)
        self.assertNotIn("DistanceSquared( ent->r.currentOrigin, check->s.pos.trBase )", self.active)

    def test_airstrike_configstring_built_in_one_format(self):
        block = self.weapon[self.weapon.index("void G_Update_CS_Airstrikes( void )"):]
        block = block[:block.index("\nvoid G_AddAirstrikeToCounters")]
        self.assertIn("const int maxArtillery = G_TeamMaxArtillery();", block)
        self.assertEqual(block.count("G_TeamMaxArtillery()"), 1)
        self.assertNotIn("Info_SetValueForKey(", block)
        self.assertIn('"\\\\axis\\\\%d\\\\allies\\\\%d\\\\enabled\\\\%d"', block)

    def test_team_info_reliable_chunking(self):
        team = read("src/game/g_team.cpp")
        cg = read("src/cgame/cg_servercmds.cpp")
        cgmain = read("src/cgame/cg_main.cpp")
        self.assertIn("ParazitTinfoLegacyCount", team)
        self.assertIn("ParazitTinfoChunks", team)
        self.assertIn('"tinfo2 %i %i %i"', team)
        self.assertIn("if (player->r.svFlags & SVF_BOT)", team)
        self.assertIn('Info_ValueForKey(userinfo, "parazit_tinfo")', team)
        self.assertIn("CG_ParseTeamInfoChunk", cg)
        self.assertIn('!strcmp( cmd, "tinfo2" )', cg)
        self.assertIn('{ NULL, "parazit_tinfo", "1", CVAR_ROM | CVAR_USERINFO }', cgmain)
        self.assertIn("int entryLengths[MAX_CLIENTS];", team)

    def test_benchmark_assets_are_wired(self):
        sqlite_bench = read("build-tools/benchmark_sqlite.py")
        self.assertIn("def benchmark_writes():", sqlite_bench)
        self.assertIn("save_player_totals_batch_64", sqlite_bench)
        self.assertIn("record_match_with_history_prune", sqlite_bench)
        self.assertIn("record_progress_kill", sqlite_bench)
        self.assertIn("write_transaction_speedup_x", sqlite_bench)
        self.assertTrue((ROOT / "tests/parazit_hotpath_benchmark.cpp").exists())
        cmake = read("CMakeLists.txt")
        self.assertIn("parazit_hotpath_benchmark", cmake)


if __name__ == "__main__":
    unittest.main()
