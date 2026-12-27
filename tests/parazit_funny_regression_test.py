"""Regression guards for Funny Bot audio/chat commands, memory and content scope.

These source-level checks protect fixes that were validated manually in the
ET Legacy client (sounds/music plus visible HUD chat from bot commands) and
cannot be fully reproduced by pure unit tests without a game server/client.
"""

from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]


class FunnyBotRegressionTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = (ROOT / "src/game/g_parazit.cpp").read_text(encoding="utf-8")
        cls.yardstick = (ROOT / "src/game/parazit_funny_bot_rules.h").read_text(encoding="utf-8")
        cls.messages = (ROOT / "src/game/parazit_funny_messages.h").read_text(encoding="utf-8")
        cls.main = (ROOT / "src/game/g_main.cpp").read_text(encoding="utf-8")
        cls.cfg = (ROOT / "parazit/parazit.cfg").read_text(encoding="utf-8")

    def test_automatic_reactions_execute_complete_public_commands(self):
        # Automatic bot reactions must use the complete ordered command path
        # (sound + chat) while commands are enabled; never only a sound.
        match = re.search(r"bool FunnyTryPublicReaction\([^)]*\)\s*\{(.*?)\n\}", self.source, re.S)
        self.assertIsNotNone(match, "FunnyTryPublicReaction implementation missing")
        body = match.group(1)
        self.assertRegex(body, r"if\s*\(\s*g_parazitFunnyBotCommands\.integer\s*&&\s*FunnyUsePublicCommand\(")
        voice_pos = body.index("FunnyTryGavrilaVoice")
        fallback_pos = body.index("FunnyPlayEventSound")
        self.assertLess(voice_pos, fallback_pos)
        self.assertRegex(body, r"if\s*\(\s*!g_parazitFunnyBotCommands\.integer\s*\)\s*return\s+FunnyPlayEventSound\(")

        # The legacy sound-only helper must refuse to run while commands are enabled.
        sound_match = re.search(r"bool FunnyPlayEventSound\([^)]*\)\s*\{(.*?)\n\}", self.source, re.S)
        self.assertIsNotNone(sound_match)
        self.assertRegex(sound_match.group(1), r"if\s*\(\s*g_parazitFunnyBotCommands\.integer\s*\)")

        # All three automatic kill directions route through the complete reaction.
        self.assertIn('FunnyTryPublicReaction(attackerSlot, victim, false, "bot_kill_human")', self.source)
        self.assertIn('FunnyTryPublicReaction(attackerSlot, nullptr, false, "bot_kill_bot")', self.source)
        self.assertIn('FunnyTryPublicReaction(victimSlot, attacker, true, "human_kill_bot")', self.source)

    def test_command_execution_keeps_sound_and_chat_in_one_ordered_loop(self):
        match = re.search(r"bool FunnyUsePublicCommand\([^)]*\)\s*\{(.*?)\n\}", self.source, re.S)
        self.assertIsNotNone(match)
        body = match.group(1)
        # Preflight reserves quota for every chat segment before any instruction runs.
        self.assertIn("FunnyMinuteQuotaRemaining(now)", body)
        self.assertIn("if (remaining < static_cast<int>(chatCount))", body)
        # Sound and chat branches both live in the same instruction loop and both
        # emit per-instruction diagnostics.
        loop = body[body.index("for (std::size_t i = 0; i < instructions.size(); ++i)", body.index("bool playedSound")):]
        sound_pos = loop.index("FunnySendSoundToClient")
        chat_pos = loop.index("FunnySendChat(botSlot, instruction.value")
        self.assertLess(sound_pos, chat_pos)  # SOUND branch precedes CHAT branch in the same loop
        self.assertEqual(loop.count("EVENT=COMMAND_INSTRUCTION"), 6)
        self.assertIn("FunnySoundIndexForPath(instruction.value)", loop)
        self.assertIn("if (!soundEnabled)", loop)
        self.assertIn("if (!chatEnabled)", loop)
        self.assertIn("bool playedSound = false;", body)
        self.assertIn("bool sentChat = false;", body)
        self.assertIn("EVENT=COMMAND COMMAND=!%s STATUS=EXECUTED", body)

        # Sound entity helper remains unchanged: single-client global sound temp entity.
        helper = re.search(r"void FunnySendSoundToClient\([^)]*\)\s*\{(.*?)\n\}", self.source, re.S)
        self.assertIsNotNone(helper)
        for needle in ("EV_GLOBAL_CLIENT_SOUND", "event->s.teamNum = human->s.number",
                       "event->s.eventParm = soundIndex", "SVF_SINGLECLIENT",
                       "event->r.singleClient = human->s.number"):
            self.assertIn(needle, helper.group(1))

    def test_ncs_epoch_and_sync_gating_prevent_silent_bot_sounds(self):
        # Initial maps start at levelTime 0. ncsblock/ncsack require a positive
        # epoch, otherwise the client rejects the block, NCS sync stalls and
        # sound configstrings stay empty (path="", handle=0 in the client).
        transport = (ROOT / "src/bgame/ncs_transport.h").read_text(encoding="utf-8")
        self.assertIn("inline int ParazitNcsEpoch(int startTime)", transport)
        self.assertIn("startTime >= 0 ? startTime + 1 : 1", transport)
        ext = (ROOT / "src/game/parazit_main_ext.cpp").read_text(encoding="utf-8")
        self.assertIn("epoch == ParazitNcsEpoch(level.startTime)", ext)
        self.assertGreaterEqual(self.source.count('"ncsblock %d %d", ParazitNcsEpoch(level.startTime)'),
                                2)
        self.assertNotIn('"ncsblock %d %d", level.startTime', self.source)
        self.assertNotIn("epoch == level.startTime", ext)
        # Bot executions wait for NCS/XCS synchronization instead of emitting
        # an event whose sound index is not registered on the client yet.
        self.assertIn("bool FunnyClientNcsReady(", self.source)
        self.assertIn("REASON=client_sync_pending", self.source)
        self.assertIn("skipSyncPending", self.source)
        # Diagnostic sound logging is opt-in (default 0) in the client.
        cg_main = (ROOT / "src/cgame/cg_main.cpp").read_text(encoding="utf-8")
        self.assertRegex(cg_main, r'&\s*cg_parazitSoundDebug,\s*"cg_parazitSoundDebug",\s*"0"')
        cg_event = (ROOT / "src/cgame/cg_event.cpp").read_text(encoding="utf-8")
        self.assertIn("if ( cg_parazitSoundDebug.integer )", cg_event)
        cg_cmdsrc = (ROOT / "src/cgame/cg_servercmds.cpp").read_text(encoding="utf-8")
        self.assertIn("if (cg_parazitSoundDebug.integer)", cg_cmdsrc)
        client_docs = (ROOT / "docs/CLIENT_CVARS.md").read_text(encoding="utf-8")
        self.assertIn("`cg_parazitSoundDebug`", client_docs)

    def test_contextual_conversation_triggers_are_wired(self):
        # Medic/ammo voice requests and objective events start contextual
        # conversations; death/artillery paths select the matching context.
        self.assertIn('FunnyTryStartConversation(ent->s.number, medic ? "medic" : "ammo")', self.source)
        self.assertIn('FunnyTryStartConversation(speaker, "objective")', self.source)
        self.assertIn("FunnyTryStartConversation(speaker, conversationContext)", self.source)
        self.assertIn('(primaryEvent == funny::FunnyEvent::ArtilleryKill || mod == MOD_ARTY) ? "artillery" : "death"', self.source)
        self.assertIn("funny::ConversationContextFromName(context ? context : \"\")", self.source)
        self.assertIn("funny::ConversationContextName(funnyConversation.context)", self.source)

    def test_memory_rivalry_and_emotion_systems_are_wired(self):
        for cvar in ("g_parazitFunnyBotMemory", "g_parazitFunnyBotEmotions"):
            self.assertIn(f'"{cvar}"', self.main)
            self.assertRegex(self.cfg, rf'(?m)^set {cvar}\s+"1"$')
        self.assertIn("funnyRound.EmotionOf(botSlot)", self.source)
        self.assertIn("FunnyEmotionSystemEnabled()", self.source)
        self.assertIn("FunnyMemorySystemEnabled()", self.source)
        self.assertIn("funny::FunnyEvent::RivalKill", self.source)
        self.assertIn("funnyRound.IsRival", self.source)
        self.assertIn("funnyRound.Nemesis", self.source)
        self.assertIn("memory_updates=", self.source)
        self.assertIn("rival_kills=", self.source)
        self.assertIn("emotion_shifts=", self.source)
        self.assertIn("RivalMemory", self.yardstick)
        self.assertIn("killedRival", self.yardstick)
        self.assertIn("Emotion::Scared", self.yardstick + self.source)

    def test_message_and_conversation_scope(self):
        # Data arrays carry 600 entries per language (100 clean + 250 mild + 250 strong).
        for lang in ("en", "ro", "hu", "pl"):
            text = (ROOT / f"src/game/parazit_funny_{lang}.inc").read_text(encoding="utf-8")
            self.assertEqual(len(re.findall(r"static const RawLine", text)), 3)
            self.assertEqual(len(re.findall(r'^\s*\{[A-Za-z]+, "', text, re.M)), 600)
            self.assertRegex(text, r"k\w+Clean\[100\]")
            self.assertRegex(text, r"k\w+Mild\[250\]")
            self.assertRegex(text, r"k\w+Strong\[250\]")
        self.assertIn("addTier(language, langCode, 'C', Profanity::Clean, clean, 100)", self.messages)
        self.assertIn("addTier(language, langCode, 'M', Profanity::Mild, mild, 250)", self.messages)
        self.assertIn("addTier(language, langCode, 'S', Profanity::Strong, strong, 250)", self.messages)
        self.assertIn("lastConv >= 400", self.messages)
        for context in ("Medic", "Ammo", "Artillery", "Death", "Objective"):
            self.assertIn(f"ConversationContext::{context}", self.messages)


if __name__ == "__main__":
    unittest.main()
