# SPDX-License-Identifier: GPL-3.0-or-later
"""Check all original profile/report behavior remains reachable in new sheets."""
import re
import subprocess
import sys
import unittest
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
UI=ROOT/"pak/ui"
class RecordTests(unittest.TestCase):
    def setUp(self):
        self.text=(UI/"parazit_menu_records.menu").read_text()
        self.pages=re.split(r"(?m)^menuDef \{",self.text)[1:]
    def test_generated_and_registered(self):
        subprocess.run([sys.executable,str(ROOT/"build-tools/generate_parazit_records_menus.py"),"--check"],check=True)
        registry=(UI/"parazit_menu_registry.txt").read_text()
        self.assertEqual(registry.count("ui/parazit_menu_records.menu"),1)
        for file in ("parazit_playerprofile","parazit_leaderboard","parazit_report","parazit_evidence","parazit_welcome","credits_parazit","parazit_website","parazit_discord"):
            self.assertNotIn(f'"ui/{file}.menu"',registry)
        self.assertEqual(len(self.pages),13)
        names=[]
        for page in self.pages:
            names.append(re.search(r'name "(parazit_menu_\w+)"',page)[1])
            items=re.findall(r'itemDef \{ name "(\w+)" rect ([\d ]+) ',page)
            self.assertTrue(items)
            self.assertLess(len(items),128)
            self.assertEqual(len(items),len(set(name for name,rect in items)),names[-1])
            for name,rect in items:
                x,y,w,h=map(int,rect.split())
                self.assertTrue(x>=0 and y>=0 and w>0 and h>0 and x+w<=600 and y+h<=400,(name,rect))
        self.assertEqual(len(names),len(set(names)))
        all_menu=self.text+(UI/"parazit_menu_dossier.menu").read_text()
        all_names=re.findall(r'(?m)^    name "(parazit_menu_\w+)"',all_menu)
        for target in re.findall(r'\bopen (parazit_menu_\w+)',all_menu):
            self.assertIn(target,all_names)
        self.assertLess(registry.count("loadMenu")+len(all_names)-2,114)
    def test_fields_actions_and_guards(self):
        for old in ("parazit_playerprofile","parazit_leaderboard","parazit_report","parazit_evidence","parazit_welcome"):
            content=(UI/(old+".menu")).read_text()
            for cv in set(re.findall(r'"(ui_parazit\w+)"',content)):
                self.assertIn('"'+cv+'"',self.text,(old,cv))
            for action in set(re.findall(r'uiScript (parazit\w+)',content)):
                self.assertIn("uiScript "+action,self.text,(old,action))
        for marker in ('maxChars 120','maxChars 32','UI_PARAZIT_PROFILE_BAR','UI_PARAZIT_PROFILE_AVATAR','UI_PARAZIT_PROFILE_FLAG','FEEDER_PLAYER_LIST','reportclear','uiScript parazitReportSelect','uiScript parazitReportSubmit','uiScript parazitEvidenceClose','Snapshot expires after 30s'):
            self.assertIn(marker,self.text)
        self.assertIn('focused != Menus_FindByName("parazit_evidence")',(ROOT/"src/ui/ui_main.cpp").read_text())
if __name__=="__main__": unittest.main()
