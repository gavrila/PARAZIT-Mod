# SPDX-License-Identifier: GPL-3.0-or-later
"""Static guard for generated native dossier definitions; runtime parser is tested separately."""
import re
import subprocess
import sys
import unittest
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
UI = ROOT / "pak/ui"
class DossierTests(unittest.TestCase):
    def setUp(self):
        self.text = (UI/"parazit_menu_dossier.menu").read_text()
        self.pages = re.split(r"(?m)^menuDef \{", self.text)[1:]
    def test_generator_and_registry(self):
        subprocess.run([sys.executable,str(ROOT/"build-tools/generate_parazit_dossier_menus.py"),"--check"],check=True)
        registry=(UI/"parazit_menu_registry.txt").read_text()
        self.assertEqual(registry.count("ui/parazit_menu_dossier.menu"),1)
        for old in ("ingame_main","ingame_vote","parazit_options","credits_jaymod","parazit_camera","parazit_sound","parazit_keys","parazit_display","parazit_misc"):
            self.assertNotIn(f'"ui/{old}.menu"',registry)
    def test_geometry_names_and_count(self):
        self.assertEqual(len(self.pages),28)
        names=[]
        for page in self.pages:
            names.append(re.search(r'name "(parazit_menu_\w+)"',page)[1])
            items=re.findall(r'itemDef \{ name "(\w+)" rect ([\d ]+) ',page)
            self.assertTrue(items)
            self.assertLess(len(items),128)
            self.assertEqual(len(items),len(set(name for name,rect in items)),names[-1])
            for name,rect in items:
                x,y,w,h=map(int,rect.split())
                self.assertTrue(0<=x and 0<=y and w>0 and h>0 and x+w<=600 and y+h<=400,(name,rect))
        self.assertEqual(len(names),len(set(names)))
        for target in re.findall(r'\bopen (parazit_menu_\w+)',self.text):
            self.assertIn(target,names)
    def test_all_dossier_hit_regions_and_exit_actions(self):
        names=[]
        for file in ("parazit_menu_dossier.menu","parazit_menu_records.menu","parazit_menu_session.menu"):
            for page in re.split(r"(?m)^menuDef \{", (UI/file).read_text())[1:]:
                pname=re.search(r'name "(.*?)"',page)[1]
                names.append(pname)
                items=[]
                for line in page.splitlines():
                    m=re.search(r'itemDef \{ name "(.*?)" rect (\d+) (\d+) (\d+) (\d+) ',line)
                    if not m or "decoration" in line: continue
                    name,*rect=m.groups()
                    x,y,w,h=map(int,rect)
                    self.assertTrue(x>=0 and y>=0 and w>0 and h>0 and x+w<=600 and y+h<=400,(pname,name,rect))
                    for other,(X,Y,W,H),old in items:
                        if min(x+w,X+W)<=max(x,X) or min(y+h,Y+H)<=max(y,Y): continue
                        def roles(t):
                            m=re.search(r'showCVar \{ (RL_[^}]+)\}',t)
                            return set(m[1].split()) if m else set()
                        r1,r2=roles(line),roles(old)
                        if r1 and r2 and not r1&r2: continue
                        def setting(t):
                            m=re.search(r'setting(Enabled|Disabled) (\w+)',t)
                            return m.groups() if m else (None,None)
                        a,b=setting(line); c,d=setting(old)
                        if a and c and b==d and a!=c: continue
                        self.fail(f"{pname}: overlapping interactive items {name} and {other}")
                    items.append((name,(x,y,w,h),line))
        self.assertEqual(len(names),51)
        self.assertEqual(len(names),len(set(names)))
        self.assertIn("onESC { uiScript closeingame }",self.pages[0])
        for page in self.pages:
            for name in ("resume","limbo","minimize"):
                m=re.search(r'itemDef \{ name "'+name+r'" .*? action \{ ([^}]+)',page)
                if m: self.assertTrue(m[1].startswith("uiScript closeingame"),(name,m[1]))
        self.assertIn('resolution_caption',self.text)
        self.assertIn('name "resolution" rect 442 83 129 24',self.text)
    def test_native_script_targets_exist(self):
        combined="\n".join((UI/f).read_text() for f in ("parazit_menu_dossier.menu","parazit_menu_records.menu","parazit_menu_session.menu"))
        core=(ROOT/"src/ui/ui_main.cpp").read_text()
        scripts=set(re.findall(r"\buiScript\s+(\w+)",combined))
        handlers={x.lower() for x in re.findall(r'Q_stricmp\(\s*name\s*,\s*"([^"]+)"',core)}
        self.assertGreaterEqual(len(scripts),53)
        self.assertFalse({x for x in scripts if x.lower() not in handlers})
        defs=set(re.findall(r'(?m)^\s*name "(parazit_menu_\w+)"',combined))
        self.assertFalse(set(re.findall(r"\bopen (parazit_menu_\w+)",combined))-defs)
    def test_function_and_permissions(self):
        for marker in ('uiScript clientCheckVote','conditionalScript cg_ui_novote 0','showCVar { RL_NONE }','showCVar { RL_REFEREE RL_RCON }','voteFlag CV_SVF_MAP','CV_SVF_KICK + CV_SVF_REFEREE + CV_SVF_MUTING','uiScript vidSave ; uiScript systemCvarsApply','uiScript parazitProfileNavigate','parazit_menu_bind_stats','parazit_menu_bind_spectator','cg_parazitAIAssistantHUD','cg_parazitLimboStyle'):
            self.assertIn(marker,self.text)
        self.assertNotRegex(self.text,r'cvar "g_')
    def test_existing_actions_are_preserved(self):
        old=(UI/"parazit_keys.menu").read_text()
        expected=re.findall(r'^ +BIND\(.*?, "([^"]+)", "[^"]+" \)',old,re.M)
        actual=re.findall(r'ITEM_TYPE_BIND .*? cvar "([^"]+)"',self.text)
        self.assertEqual(len(expected),39)
        self.assertCountEqual(expected+["+attack2","messagemode4"],actual)
        for marker in ("ui_parazitTargetSlot","ui_parazitTimerSeconds","uiScript parazitKeysReset","uiScript parazitKeysOpen"):
            self.assertIn(marker,self.text)
        for name in ("parazit_camera.menu","parazit_sound.menu"):
            old=(UI/name).read_text()
            expected=set(re.findall(r'"((?:cg_|s_)[A-Za-z0-9_]+)"',old))
            self.assertTrue(expected)
            for cv in expected:
                self.assertIn(f'cvar "{cv}"',self.text)
    def test_existing_display_tweak_and_editor_values(self):
        for file in ("parazit_display.menu","parazit_misc.menu"):
            for line in (UI/file).read_text().splitlines():
                old=re.match(r'\s*(YESNO|SLIDER|MULTI|BIND)\(.*?"[^"]+",\s*[.\d]+,\s*\d+,\s*"([^"]+)"\s*(.*)\)\s*$',line)
                if not old: continue
                kind,cv,rest=old.groups()
                matches=re.findall(r'ITEM_TYPE_'+kind+r' .*? (?:cvarFloat|cvar) "'+re.escape(cv)+r'" ([^\n]+)',self.text)
                self.assertTrue(matches,(file,cv))
                if kind=="SLIDER":
                    values=re.search(r'^\s*([.\d-]+\s+[.\d-]+\s+[.\d-]+)',rest)[1]
                    self.assertTrue(any(x.startswith(values+' ') for x in matches),(cv,values))
                elif kind=="MULTI":
                    values=re.search(r'cvar(?:Float|Str)List \{[^}]+\}',rest)[0]
                    if "cvarFloatList" in values:
                        values=re.sub(r'\^[^\^]','',values)
                    self.assertTrue(any(values in x for x in matches),(cv,values))
        for category in range(7):
            self.assertIn(f'uiScript parazitHudLoad {category}',self.text)
        for marker in ("ownerdraw UI_PARAZIT_HUD_PREVIEW","uiScript parazitHudApply","uiScript parazitHudReset","writeconfig autoexec.cfg","cg_downloadBoost","cg_autoRate"):
            self.assertIn(marker,self.text)
        # Keep the new dossier and the remaining registry below the native
        # limit, with headroom for multi-definition stock scripts.
        registry=(UI/"parazit_menu_registry.txt").read_text()
        self.assertLess(registry.count("loadMenu")+len(self.pages)-1,110)
if __name__=="__main__": unittest.main()
