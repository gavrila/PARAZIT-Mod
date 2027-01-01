#!/usr/bin/env python3
"""Source-level regression guards for Omni-Bot lifecycle/stability fixes."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


def read(path):
    return (ROOT / path).read_text(encoding="utf-8", errors="replace")


class OmnibotStabilityTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.iface = read("src/omnibot/et/g_etbot_interface.cpp")
        cls.client = read("src/game/g_client.cpp")
        cls.main = read("src/game/g_main.cpp")

    def test_handle_indices_are_bounded(self):
        self.assertIn("static bool ValidEntityIndex(int index)", self.iface)
        self.assertIn("if(!ValidEntityIndex(index))", self.iface)
        self.assertIn("_ent >= g_entities && _ent < g_entities + MAX_GENTITIES", self.iface)
        self.assertIn("static bool ValidBotClient(int index)", self.iface)
        self.assertIn("g_entities[index].client && IsBot(&g_entities[index])", self.iface)

    def test_deferred_goal_overflow_does_not_crash(self):
        self.assertNotIn('G_Error("Deferred Goal Buffer Full!")', self.iface)
        self.assertIn("Omni-bot deferred goal buffer full", self.iface)
        self.assertIn("if(!ent || ent->s.eType != ET_MG42_BARREL)", self.iface)
        self.assertIn("if(IsOmnibotLoaded() && g_GoalSubmitReady)", self.iface)
        self.assertIn("if(IsOmnibotLoaded() && name)", self.iface)

    def test_init_shutdown_and_handles_reset_caches_and_status(self):
        self.assertIn("if(IsOmnibotLoaded())\n\t\treturn true;", self.iface)
        self.assertIn('trap_Cvar_Set("omnibot_playing", "0");', self.iface)
        self.assertIn("g_SmokeGrenadeCache[i] = NULL;", self.iface)
        self.assertIn("numofmg42s = 0;", self.iface)
        self.assertIn("havemg42s = true;", self.iface)
        self.assertIn("g_NumDeferredGoals = 0;", self.iface)

    def test_entity_events_validate_pointer_and_cache(self):
        self.assertIn("const int iEntNum = (int)(pEnt - g_entities);", self.iface)
        self.assertIn("if(ValidEntityIndex(iEntNum))", self.iface)
        self.assertIn("if(!ent || !ent->inuse)", self.iface)
        self.assertNotIn("strcpy(mg42s[ numofmg42s ].name, name)", self.iface)
        self.assertIn("Q_strncpyz(mg42s[ numofmg42s ].name", self.iface)
        self.assertIn("Q_strncpyz( mg42s[ i ].newname", self.iface)
        self.assertIn("&& numofmg42s < 64", self.iface)

    def test_carried_bots_released_when_disabled_or_unloaded(self):
        self.assertIn("isBot && !firstTime && (!g_OmniBotEnable.integer || !IsOmnibotLoaded())", self.client)
        self.assertIn('outmsg = "Omni-bot disabled";', self.client)
        self.assertIn("if (!g_OmniBotEnable.integer || !IsOmnibotLoaded())", self.main)
        self.assertIn('trap_DropClient(fillBot[team], "Omni-bot disabled", 0);', self.main)

    def test_stale_goal_and_team_callbacks_are_bounded(self):
        self.assertIn("if(pEnt && pEnt->inuse)", self.iface)
        self.assertIn("if(gentity_t *source = INDEXENT(pEnt->s.otherEntityNum))", self.iface)
        self.assertIn('Com_sprintf(buffer, sizeof(buffer), "%.247s_dropped"', self.iface)
        self.assertIn("mbrnum < ET_FireTeamInfo::MaxMembers", self.iface)
        self.assertIn("gentity_t *pOwner = INDEXENT(pEnt->r.ownerNum)", self.iface)
        team = self.iface.split("obResult ChangeTeam(", 1)[1].split("obResult ChangeClass(", 1)[0]
        self.assertLess(team.index("_client >= MAX_CLIENTS"), team.index("&g_entities[_client]"))
        self.assertIn("!bot->client", team)
        self.assertIn("info = obPlayerInfo();", self.iface)
        self.assertIn("i < info.m_MaxPlayers && i < g_maxclients.integer", self.iface)

    def test_bot_update_and_console_bounds(self):
        self.assertIn("const int maxClients = g_maxclients.integer < MAX_CLIENTS ? g_maxclients.integer : MAX_CLIENTS;", self.iface)
        self.assertIn("args.m_NumArgs < Arguments::MaxArgs", self.iface)
        self.assertIn("if (!IsOmnibotLoaded() || !name) return false;", self.iface)
        self.assertIn("ValidBotClient(_warned)", self.iface)


if __name__ == "__main__":
    unittest.main()
