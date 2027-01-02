#!/usr/bin/env python3
"""Source-level regression guards for the 3.4.0 stability/performance audit."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
checks = []


def text(path):
    return (ROOT / path).read_text(encoding="utf-8", errors="replace")


def require(name, path, *needles, absent=()):
    source = text(path)
    for needle in needles:
        if needle not in source:
            raise SystemExit(f"FAIL [{name}]: {path} is missing {needle!r}")
    for needle in absent:
        if needle in source:
            raise SystemExit(f"FAIL [{name}]: {path} still contains {needle!r}")
    checks.append(name)


require(
    "hitmode 5 right torso zone",
    "src/game/AdvancedHitModel.cpp",
    "_torsoRightBox   ( AbstractHitVolume::ZONE_TORSO_RIGHT",
)
require(
    "mirrored lean right vector in hit modes 4-6",
    "src/game/StandardHitModel.cpp",
    "VectorNegate(absoluteTorsoAxis[1], right)",
)
require(
    "mirrored lean right vector in mode 5",
    "src/game/AdvancedHitModel.cpp",
    "VectorNegate(absoluteTorsoAxis[1], right)",
)
require(
    "mirrored lean right vector in mode 6",
    "src/game/OrientedHitModel.cpp",
    "VectorNegate(absoluteTorsoAxis[1], right)",
)
require(
    "antilag opt-out and exact snapshot",
    "src/game/TraceContext.cpp",
    "!player.client->pers.antilag",
)
require(
    "antilag gate and exact frame assignment",
    "src/game/AbstractHitModel.cpp",
    "g_antilag.integer && cvars::g_hitmodeAntilag.ivalue > 0",
    "if (trx.time == hm._time)",
)
require(
    "cg_delag absent key keeps antilag enabled",
    "src/game/g_client.cpp",
    "client->pers.antilag = !*s || atoi(s) != 0;",
)

require(
    "NCS value validation",
    "src/game/g_utils.cpp",
    "ParazitNcsValueFits(ncsIndex, value)",
)
require(
    "bounded NCS/XCS acknowledgement window state",
    "src/game/g_local.h",
    "ncsClient[MAX_CLIENTS]",
    "qboolean supportsAck;",
)
require(
    "bounded NCS/XCS acknowledgement window",
    "src/game/g_parazit.cpp",
    "level.ncsClient",
    "sync.supportsAck",
    "ncsblock %d %d",
    "ParazitReliableValueFits",
)
require(
    "server NCS ack and sync request IDs",
    "src/game/parazit_main_ext.cpp",
    '!Q_stricmp(cmd, "ncsack")',
    "ParazitNcsNewRequest(requestId, sync.requestId)",
    "parazit_sync_started",
)
require(
    "client NCS ack handling and atomic resource rebuild",
    "src/cgame/cg_servercmds.cpp",
    "CG_ApplyNcsEntry",
    "ncsblock",
    "parazit_sync_started",
    "ncsack %d %d",
)
require(
    "client init and ACK retry",
    "src/cgame/cg_main.cpp",
    "parazit_syncAck",
    '"ncsproto"',
    '"parazit_dropack"',
)
require(
    "client frame ACK retry",
    "src/cgame/cg_view.cpp",
    "ParazitNcsRetryAck",
    "xmod_request %d",
)
require(
    "server advertises sync ACK support",
    "src/game/g_main.cpp",
    '"parazit_syncAck", "1"',
)

require(
    "campaign parser fields and mapname bounds",
    "src/game/g_utils.cpp",
    "g_campaignInfo_t candidate{}",
    "Q_strncpyz(candidate.next,token.string,sizeof(candidate.next))",
    "candidate.mapCount>=MAX_MAPS_PER_CAMPAIGN",
    "CampaignMapToken421(map)",
    "g_campaigns[level.campaignCount++] = candidate",
    "c.current=0; level.currentCampaign=i",
    absent=("mapname[128], *mapnamePtr", "g_campaigns[level.campaignCount].shortname, s, sizeof(g_campaigns[level.campaignCount].next)"),
)
require(
    "campaign XP buffer and cvar bounds",
    "src/game/g_main.cpp",
    "ParazitTrimMapXpHistory",
    "ParazitAppendMapXpHistory",
    "publishMapXP",
    "readMapXP",
    "validCampaign",
)
require(
    "goto marker duration bounds",
    "src/game/g_script_actions.cpp",
    "gotomarker duration out of range",
    "2 * ent->gDuration",
)

require(
    "full 40-character Max-Lives GUID storage",
    "src/game/g_svcmds.cpp",
    "compare[41]",
    "strlen(str) != 32 && strlen(str) != 40",
    "sizeof(guidMaxLivesFilters[numMaxLivesFilters].compare)",
)
require(
    "Max-Lives enforcement avoids IP/NAT bans",
    "src/game/g_client.cpp",
    "Fresh identities are checked after",
    absent=("AddMaxLivesBan( value )", "G_FilterMaxLivesIPPacket( value.c_str() )"),
)
require(
    "fresh authentication Max-Lives check",
    "src/game/parazit_main_ext.cpp",
    "G_FilterMaxLivesPacket(guid)",
    "AddMaxLivesGUID(guid)",
)
require(
    "intermission and match stats client bounds",
    "src/game/g_cmds.cpp",
    "clientNum >= MAX_CLIENTS || clientNum >= level.maxclients",
)
require(
    "G_parseStats client index bounds",
    "src/game/g_match.cpp",
    "if(dwClientID >= MAX_CLIENTS) return;",
)
require(
    "crosshair non-player boundary uses first non-client slot",
    "src/cgame/cg_draw.cpp",
    "if (cg.crosshairClientNum >= MAX_CLIENTS)",
)

require(
    "entity budget and expired event reclaim",
    "src/game/g_utils.cpp",
    "ReclaimExpiredEvents",
    "G_ReserveEntitySlots",
    "G_TryTempEntity",
)
require(
    "impact and flame effects use bounded temp entities",
    "src/game/g_weapon.cpp",
    "G_TryTempEntity( trx.data.endpos, EV_BULLET_HIT_WALL )",
)
require(
    "missile effect and flame chunk entity budget",
    "src/game/g_missile.cpp",
    "G_TryTempEntity( trace->endpos, event )",
    'G_ReserveEntitySlots(MAX_CLIENTS * 2, "flame chunk")',
)
require(
    "MG42 impact and rail trail entity budget",
    "src/game/g_misc.cpp",
    "G_TryTempEntity( trx.data.endpos, EV_MG42BULLET_HIT_WALL )",
)
require(
    "rail trail entity budget",
    "src/game/g_combat.cpp",
    "G_TryTempEntity( start, EV_RAILTRAIL )",
)

require(
    "queued disconnect transport (server)",
    "src/game/SEngine.cpp",
    "clientSupportsDropAck",
    "acknowledgeClientDrop",
    "processClientDrops",
)
require(
    "queued disconnect integration",
    "src/game/g_cmds.cpp",
    "xmod_dropack",
    "SEngine::clientDropPending(clientNum)",
)
require(
    "queued disconnect client handler",
    "src/cgame/cg_servercmds.cpp",
    "xmod_dropack",
    "Server Disconnected - %s",
)
require(
    "SQLite schema migration transaction",
    "src/game/parazit_database.cpp",
    "Keep schema creation and in-place migrations atomic",
    'executeSQL("BEGIN IMMEDIATE;")',
)
require(
    "parazit_perf prints each report line separately",
    "src/game/g_svcmds.cpp",
    "const std::string report = parazit::roadmap::buildPerfReport();",
    "report.find('\\n', start)",
    absent=('G_Printf("%s\\n", parazit::roadmap::buildPerfReport().c_str());',),
)
require(
    "long RCON diagnostic status records are split under the engine output limit",
    "src/game/g_parazit.cpp",
    "FunnyBot tuning2:",
    "FunnyBot actions2:",
    "FunnyBot skips2:",
    "AIHuman emits2:",
)
require(
    "AI 4.2.0 level openers keep the bot's language (no English emphasis injected)",
    "src/game/parazit_ai_420_content.h",
    "SeriouslySuffix(lang)",
    "AgainSuffix(lang)",
    absent=('", seriously."', '" again!"'),
)
require(
    "Romanian strong profanity stays ASCII and full-word (no diacritics or contractions)",
    "src/game/parazit_ai_profanity.h",
    "RomanianStrongVariantCount = 80",
    "futu-i mama lui",
    "futu-ti cristelul mamei tale",
    "futu-ti coliva mamei tale",
    "slobozi-m-as pe mormantul mamei tale",
    absent=("ma-sa", "ma-sii", "ma-ta", "ma-tii", "'ă'", "'ș'", "'ț'", "'â'", "'î'"),
)
require(
    "client 'Connection Interrupted' waits for a multi-second snapshot stall",
    "src/cgame/cg_draw.cpp",
    "DISCONNECT_STALL_MS = 5000u",
    "snapshotStalled = now - cg.parazitSnapshotArrival >= DISCONNECT_STALL_MS",
    absent=("now - cg.parazitSnapshotArrival >= 1000u",),
)

class StabilityAuditTest(unittest.TestCase):
    def test_source_guards(self):
        self.assertGreaterEqual(len(checks), 38)


if __name__ == "__main__":
    print(f"PASS: {len(checks)} stability/performance source guards")
