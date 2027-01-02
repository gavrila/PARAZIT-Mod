# SPDX-License-Identifier: GPL-3.0-or-later
"""Static regression checks for original vote/chat layouts."""
import re
import subprocess
import sys
import unittest
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
UI=ROOT/"pak/ui"
class SessionMenus(unittest.TestCase):
    def setUp(self):
        self.text=(UI/"parazit_menu_session.menu").read_text()
        self.pages=re.split(r"(?m)^menuDef \{",self.text)[1:]
        self.registry=(UI/"parazit_menu_registry.txt").read_text()
        self.native=(ROOT/"src/ui/ui_main.cpp").read_text()
    def test_registration_and_geometry(self):
        subprocess.run([sys.executable,str(ROOT/"build-tools/generate_parazit_session_menus.py"),"--check"],check=True)
        self.assertEqual(len(self.pages),10)
        self.assertEqual(self.registry.count("ui/parazit_menu_session.menu"),1)
        shared=(ROOT/"src/ui/ui_shared.cpp").read_text()
        aliases={"ingame_vote_misc":"vote_match","ingame_vote_misc_refrcon":"vote_admin","ingame_vote_map":"vote_maps","ingame_vote_players":"vote_players","ingame_vote_players_warn":"vote_warn","ingame_vote_generic":"vote_question","ingame_votedisabled":"vote_disabled","ingame_messagemode":"chat","ingame_privatemessage":"private_chat","ingame_messagemode5":"admin_chat"}
        for old,new in aliases.items():
            self.assertIn(f'!Q_stricmp(p, "{old}")) target = "parazit_menu_{new}"',shared)
        for file in ("ingame_vote_disabled","ingame_vote_misc","ingame_vote_misc_refrcon","ingame_vote_map","ingame_vote_players","ingame_vote_players_warn","ingame_vote_generic","ingame_messagemode","ingame_privatemessage","parazit_adminchat"):
            self.assertNotIn(f'"ui/{file}.menu"',self.registry)
        all_text=self.text+(UI/"parazit_menu_dossier.menu").read_text()+(UI/"parazit_menu_records.menu").read_text()
        all_names=re.findall(r'(?m)^    name "(parazit_menu_\w+)"',all_text)
        self.assertEqual(len(all_names),len(set(all_names)))
        self.assertLess(self.registry.count("loadMenu")+len(all_names)-3,114)
        for target in re.findall(r'\bopen (parazit_menu_\w+)',all_text):
            self.assertIn(target,all_names)
        for page in self.pages:
            name=re.search(r'name "(parazit_menu_\w+)"',page)[1]
            bounds=re.search(r'fullscreen 0 rect \d+ \d+ (\d+) (\d+)',page)
            w,h=map(int,bounds.groups())
            items=re.findall(r'itemDef \{ name "([^"]+)" rect ([\d ]+) ',page)
            self.assertTrue(items)
            self.assertLess(len(items),128)
            self.assertEqual(len(items),len(set(n for n,_ in items)),name)
            for n,rect in items:
                x,y,iw,ih=map(int,rect.split())
                self.assertTrue(x>=0 and y>=0 and iw>0 and ih>0 and x+iw<=w and y+ih<=h,(name,n,rect))
    def test_vote_permissions_and_native_commands(self):
        for command in ("startmatch","matchreset","maprestart","nextmap","shuffleteamsxp","swapteams","antilag 1","antilag 0","mutespecs 1","mutespecs 0","friendlyfire 1","friendlyfire 0","balancedteams 1","balancedteams 0","comp","pub"):
            for mode in ("callvote","ref"):
                self.assertIn(f'exec "cmd {mode} {command}"',self.text)
        for line in self.text.splitlines():
            if 'exec "cmd ref ' in line or re.search(r'uiScript (ref[A-Z]\w+|rconBan)',line):
                self.assertRegex(line,r'showCVar \{ RL_REFEREE RL_RCON \}|showCVar \{ RL_RCON \}')
            if "onEnter { uiScript voteGeneric" in line:
                self.assertIn('int(trap_Cvar_VariableValue("authLevel")) == RL_NONE',self.native)
                self.assertIn('int(trap_Cvar_VariableValue("cg_ui_voteFlags")) & CV_SVF_GENERIC',self.native)
                continue
            if 'exec "cmd callvote ' in line or re.search(r'uiScript vote(?:Kick|Mute|UnMute|Referee|UnReferee|Map|Generic|Game|Timelimit|WarmupDamage)\b',line):
                self.assertIn('showCVar { RL_NONE }',line)
                self.assertIn('voteFlag CV_SVF_',line)
        for name in ("voteMap","refMap","voteGeneric","refWarning","parazitVoteMapsOpen","parazitVotePlayersOpen","voteKick","refKick","refMakeSpec","ignorePlayer","unIgnorePlayer"):
            self.assertIn(f'"{name}"',self.native)
        self.assertIn('UI_MapCountByGameType(qfalse) > 0',self.native)
        self.assertIn('uiInfo.playerIndex >= uiInfo.playerCount',self.native)
        self.assertRegex(self.native,r'if\( game == GT_WOLF_CAMPAIGN \) \{\n\s*for \(i = 0; i < uiInfo.campaignCount; i\+\+\)')
    def test_artwork_and_optional_dock(self):
        subprocess.run([sys.executable,str(ROOT/"build-tools/generate_parazit_clan_dock.py"),"--check"],check=True)
        dossier=(UI/"parazit_menu_dossier.menu").read_text()
        dock=(ROOT/"extras/parazit-clan/pak/ui/parazit_clan_dock.menu").read_text()
        self.assertNotIn("SESSION & INFO",dossier)
        self.assertIn("PARAZIT CLAN",dock)
        self.assertNotIn("ui/parazit_clan_dock.menu",self.registry)
        self.assertFalse((UI/"parazit_clan_dock.menu").exists())
        self.assertIn('trap_FS_FOpenFile("ui/parazit_clan_dock.menu"',self.native)
        self.assertIn('if (!available) continue;',self.native)
        self.assertIn('UI_RestoreVoteSelection();',self.native)
        self.assertIn('UI_SaveVoteSelection();',self.native)
        self.assertIn('onClose { uiScript parazitVoteMapsClose }',self.text)
        assets=set(re.findall(r'background "(gfx/parazit/menu/[^"]+)"',dossier+self.text+dock))
        self.assertGreaterEqual(len(assets),17)
        for asset in assets:
            path=ROOT/"pak"/asset
            self.assertTrue(path.is_file(),asset)
            self.assertGreater(path.stat().st_size,128)
        for _,rect in re.findall(r'itemDef \{ name "([^"]+)" rect ([\d ]+) ',dock):
            x,y,w,h=map(int,rect.split())
            self.assertTrue(x>=0 and y>=358 and x+w<=344 and y+h<=444)
    def test_chat_controls(self):
        for marker in ('cg_messageText','cg_messageRcpt','maxChars 95','maxChars 36','maxChars 256','setEditFocus "efleftSay:"','setEditFocus "efleft"','exec privateSend','exec messageSend','onEnter','closeAllOtherMenus'):
            self.assertIn(marker,self.text)
        self.assertEqual(self.text.count('exec privateSend'),2)
        self.assertEqual(self.text.count('exec messageSend'),4)
if __name__=="__main__": unittest.main()
