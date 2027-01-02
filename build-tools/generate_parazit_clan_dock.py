#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Optional PARAZIT Clan dock; not part of the mod PK3."""
import argparse
from generate_parazit_dossier_menus import ROOT, MENU_ART, CREAM, DARK, GOLD, picture, fill, label, button, end
OUT=ROOT/"extras/parazit-clan/pak/ui/parazit_clan_dock.menu"
def generate():
    s='// SPDX-License-Identifier: GPL-3.0-or-later\n// Optional external clan media; core mod does not need this file.\n#include "ui/menudef.h"\nmenuDef {\n    name "parazit_clan_dock_template" visible 0 fullscreen 0 rect 0 0 600 444\n'
    s+=fill("clan_panel",(0,358,344,86),DARK)
    s+=picture("clan_canvas",(0,358,344,86),MENU_ART+"esc_left.jpg")
    s+=label("clan_heading",(15,361,320,18),"PARAZIT CLAN",CREAM,".33")
    for i,(ident,title,target) in enumerate((("rules","CLAN RULES","rules_main"),("website","WEBSITE","website_menu"),("forum","FORUM","forums_menu"),("info","INFO","ingame_serverinfo"))):
        s+=button("clan_"+ident,(6+84*i,382,82,25),title,"closeAll ; open "+target)
    for i,(ident,title,action) in enumerate((("facebook","FACEBOOK","closeAll ; open facebook4_menu"),("cfg","CFG","closeAll ; open configx"),("reconnect","RECONNECT",'uiScript closeingame ; exec "reconnect"'),("download","DOWNLOAD","closeAll ; open download"),("back","BACK","uiScript closeingame"))):
        s+=button("clan_"+ident,(6+67*i,411,65,25),title,action)
    return end(s)
if __name__=="__main__":
    p=argparse.ArgumentParser(); p.add_argument("--check",action="store_true"); a=p.parse_args()
    content=generate()
    if a.check:
        if OUT.read_text()!=content: raise SystemExit("Generated clan dock is stale")
    else:
        OUT.parent.mkdir(parents=True,exist_ok=True); OUT.write_text(content)
