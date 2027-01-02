#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Generate original PARAZIT native UI definitions. No stock menu artwork copied."""
from pathlib import Path
import argparse

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "pak/ui/parazit_menu_dossier.menu"
CREAM = "0.95 0.87 0.69 1"
INK = "0.17 0.13 0.07 1"
GOLD = "0.63 0.49 0.28 1"
DARK = "0.13 0.15 0.09 1"
GREEN = "0.30 0.36 0.12 1"
CANVAS = "gfx/parazit/limbo/canvas.jpg"
PAPER = "gfx/parazit/limbo/paper.jpg"
PREFIX = "parazit_menu_"

def quote(s): return '"' + s + '"'
def item(name, rect, fields):
    return f'    itemDef {{ name "{name}" rect {" ".join(map(str,rect))} {fields} visible 1 }}\n'
def picture(name, rect, path):
    return item(name,rect,f'style WINDOW_STYLE_SHADER background "{path}" decoration')
def fill(name,rect,color):
    return item(name,rect,f'style WINDOW_STYLE_FILLED backcolor {color} decoration')
def label(name,rect,text,color=INK,scale=".28"):
    return item(name,rect,f'type ITEM_TYPE_TEXT text "{text}" textfont UI_FONT_ARIBLK_16 textscale {scale} textalign ITEM_ALIGN_LEFT textalignx 3 textaligny {rect[3]-3} forecolor {color} decoration')
def button(name,rect,text,action,selected=False,extra=""):
    color=GREEN if selected else DARK
    return item(name,rect,f'type ITEM_TYPE_BUTTON text "{text}" textfont UI_FONT_ARIBLK_16 textscale .26 textalign ITEM_ALIGN_CENTER textalignx {rect[2]/2:g} textaligny {rect[3]/2+4:g} style WINDOW_STYLE_FILLED backcolor {color} forecolor {CREAM} border WINDOW_BORDER_FULL bordercolor {GOLD} mouseEnter {{ setitemcolor "{name}" backcolor {GREEN} }} mouseExit {{ setitemcolor "{name}" backcolor {color} }} action {{ {action} }} {extra}')
def nav(src,target): return f'close {PREFIX+src} ; open {target}'
def go(src,dst): return nav(src,PREFIX+dst)
def ctrl(name,y,label_,cvar,kind,values="",tip=""):
    # Native control positions its value after the label. Ink on parchment.
    properties=f'cvar "{cvar}" {values}' if kind!="SLIDER" else f'cvarFloat "{cvar}" {values}'
    return fill(name+"_rule",(323,y+25,249,1),"0.43 0.32 0.17 .35")+item(name,(325,y,246,24),f'type ITEM_TYPE_{kind} text "{label_}" textfont UI_FONT_COURBD_21 textscale .27 textalign ITEM_ALIGN_RIGHT textalignx 113 textaligny 16 forecolor {INK} {properties} tooltip "{tip}"')
def multi(name,y,label_,cvar,choices,tip=""):
    return ctrl(name,y,label_,cvar,"MULTI","cvarFloatList { "+" ".join(f'"{t}" {v}' for t,v in choices)+" }",tip)
def yes(name,y,label_,cvar,tip=""): return ctrl(name,y,label_,cvar,"YESNO",tip=tip)
def slider(name,y,label_,cvar,values,tip=""): return ctrl(name,y,label_,cvar,"SLIDER",values,tip)
def edit(name,y,label_,cvar):
    return ctrl(name,y,label_,cvar,"EDITFIELD","maxChars 36 maxPaintChars 18","Player display name")
CATEGORIES=[("player","PLAYER"),("video","VIDEO"),("audio","AUDIO"),("keys","KEY BINDINGS"),("hud","HUD & INTERFACE"),("network","NETWORK"),("parazit","^1PA^3RAZ^4IT^7 OPTIONS")]
def shell(page,title,category=False,open_script=""):
    menu=PREFIX+page
    # Fixed engine virtual coordinates are centered automatically on wide displays.
    back=f'close {menu}' if page=="main" else go(page,"main")
    s=f'menuDef {{\n    name "{menu}" visible 0 fullscreen 0 rect 20 34 600 400\n    focuscolor .72 .46 .14 1 disablecolor .45 .40 .30 1\n    onOpen {{ {open_script or "clearFocus"} }}\n    onESC {{ {back} }}\n'
    s+=picture("canvas",(0,0,600,400),CANVAS)
    s+=picture("settings_paper",(181,12,409,365),PAPER)
    s+=picture("logo",(15,18,57,51),"ui/przclean/logo")
    s+=label("brand",(72,25,109,20),"PARAZIT-MOD",CREAM,".33")
    s+=label("main_title",(72,45,105,14),"MAIN MENU",CREAM,".23")
    main=[("resume","RESUME GAME",f"close {menu}"),("limbo","LIMBO MENU",f'close {menu} ; exec "openlimbomenu"'),("vote","VOTE",go(page,"vote")),("options","OPTIONS",go(page,"video")),("profile","PLAYER PROFILE",f"uiScript parazitProfileNavigate {menu} parazit_playerprofile"),("minimize","MINIMIZE GAME",f'close {menu} ; exec "minimize"'),("exit","EXIT GAME",nav(page,"quit"))]
    for i,(ident,text,action) in enumerate(main):
        y=76+i*34
        if ident=="vote":
            # Maintain the original client authorization/disabled-vote checks.
            s+=button("vote_public",(13,y,163,29),text,f'uiScript clientCheckVote ; conditionalScript cg_ui_novote 0 ( "clearFocus ; open ingame_votedisabled" ) ( "{action}" )',page=="vote",'cvarTest "authLevel" showCVar { RL_NONE }')
            s+=button("vote_admin",(13,y,163,29),text,action,page=="vote",'cvarTest "authLevel" showCVar { RL_REFEREE RL_RCON }')
        else:
            s+=button(ident,(13,y,163,29),text,action,category and ident=="options")
    s+=button("session",(13,318,163,27),"SESSION & INFO",go(page,"main"),page=="main")
    s+=label("settings_title",(207,24,360,36),title,INK,".48")
    s+=fill("title_rule",(207,61,361,1),GOLD)
    if category:
        for i,(dst,text) in enumerate(CATEGORIES):
            s+=button("category_"+dst,(199,75+i*36,119,31),text,go(page,dst),dst==page)
    return s
def end(s): return s+"}\n"
def full_button(page,name,y,text,target): return button(name,(327,y,242,28),text,nav(page,target))
def footer(page): return button("back",(490,334,79,28),"BACK",go(page,"main"))
def generate():
    all_pages=[]
    s=shell("main","SESSION",open_script='conditionalScript ROldModeCheck 2 ( "clearFocus ; open vid_confirm" ) ( "clearFocus" )')
    for i,(ident,text,action) in enumerate([
        ("server","SERVER INFO","clearFocus ; open ingame_serverinfo"),("score","SCOREBOARD",'close parazit_menu_main ; exec "+scores"'),("console","CONSOLE",'close parazit_menu_main ; exec "toggleconsole"'),("disconnect","DISCONNECT","clearFocus ; open ingame_disconnect"),("credits","CREDITS","setcvar ui_przCreditsBack 1 ; close parazit_menu_main ; open credits_parazit"),("report","REPORT PLAYER",nav("main","parazit_report"))]):
        s+=button(ident,(210,82+i*40,353,32),text,action)
    all_pages.append(end(s))
    s=shell("video","SETTINGS / VIDEO",True,"uiScript systemCvarsGet")
    s+=multi("resolution",83,"Resolution:","ui_r_mode",[("Custom",-1),("640 x 480",3),("800 x 600",4),("960 x 720",5),("1024 x 768",6),("1152 x 864",7),("1280 x 1024",8),("1600 x 1200",9),("2048 x 1536",10),("856 x 480",11)],"Use advanced video for other installed modes")
    s+=yes("fullscreen",117,"Fullscreen:","ui_r_fullscreen")
    s+=multi("texture",151,"Texture detail:","ui_r_picmip",[("High",0),("Medium",1),("Low",2)])
    s+=slider("gamma",185,"Gamma:","ui_r_gamma","1 0.5 3")
    s+=multi("fps",219,"FPS limit:","com_maxfps",[("Unlimited",0),("76",76),("125",125),("250",250)])
    s+=button("high_video",(326,257,116,29),"HIGH VIDEO","setcvar ui_r_picmip 0 ; setcvar ui_r_lodbias 0 ; setcvar ui_r_subdivisions 4")
    s+=button("low_video",(450,257,119,29),"LOW VIDEO","setcvar ui_r_picmip 2 ; setcvar ui_r_lodbias 2 ; setcvar ui_r_subdivisions 20")
    s+=full_button("video","advanced",294,"ADVANCED VIDEO","options_system")
    s+=button("apply",(326,334,79,28),"APPLY",'uiScript vidSave ; uiScript systemCvarsApply ; close parazit_menu_video ; exec "vid_restart"',True)
    s+=button("defaults",(409,334,77,28),"DEFAULTS","setcvar ui_r_picmip 0 ; setcvar ui_r_lodbias 0 ; setcvar ui_r_subdivisions 4 ; setcvar ui_r_gamma 1")
    s+=footer("video"); all_pages.append(end(s))
    s=shell("player","SETTINGS / PLAYER",True)
    s+=edit("player_name",86,"Name:","name")
    s+=slider("sensitivity",120,"Mouse sensitivity:","sensitivity","5 0.1 15")
    s+=slider("field_of_view",154,"Field of view:","cg_fov","90 90 120")
    s+=yes("draw_gun",188,"Weapon visible:","cg_drawGun")
    s+=full_button("player","game_settings",231,"GAME SETTINGS","options_customise_game")
    s+=full_button("player","profile_custom",270,"PROFILE CUSTOMIZATION","parazit_playerprofile")
    all_pages.append(end(s+footer("player")))
    s=shell("audio","SETTINGS / AUDIO",True)
    s+=slider("effects",87,"Effects volume:","s_volume",".7 0 1")
    s+=slider("music",123,"Music volume:","s_musicvolume",".25 0 1")
    s+=full_button("audio","sound",183,"PARAZIT SOUND / VOICE","parazit_sound")
    s+=full_button("audio","advanced",223,"ADVANCED AUDIO / SYSTEM","options_system")
    all_pages.append(end(s+footer("audio")))
    s=shell("keys","SETTINGS / KEY BINDINGS",True)
    s+=full_button("keys","standard",88,"STANDARD CONTROLS","options_controls")
    for i,(text,target) in enumerate([("COMBAT & SUPPORT","parazit_keys"),("SCORE & STATS","parazit_keys_stats"),("SPECTATOR & CAMERAS","parazit_keys_camera")]):
        s+=full_button("keys","keys_"+str(i),136+43*i,text,target)
    all_pages.append(end(s+footer("keys")))
    s=shell("hud","SETTINGS / HUD",True)
    s+=yes("fps_display",87,"FPS counter:","cg_drawFPS")
    s+=yes("names",123,"Crosshair names:","cg_drawCrosshairNames")
    s+=yes("limbo_style",159,"Dossier Limbo:","cg_parazitLimboStyle")
    s+=full_button("hud","editor",202,"HUD / MESSAGE EDITOR","parazit_display")
    s+=full_button("hud","standard",242,"STANDARD HUD SETTINGS","options_customise_hud")
    all_pages.append(end(s+footer("hud")))
    s=shell("network","SETTINGS / NETWORK",True)
    s+=multi("rate",87,"Rate:","rate",[("25000",25000),("50000",50000),("100000",100000)])
    s+=multi("packets",123,"Max packets:","cl_maxpackets",[("30",30),("60",60),("100",100)])
    s+=multi("dup",159,"Packet duplication:","cl_packetdup",[("0",0),("1",1),("2",2)])
    s+=full_button("network","advanced",208,"NETWORK / CLIENT TWEAKS","parazit_misc")
    all_pages.append(end(s+footer("network")))
    s=shell("parazit","SETTINGS / PARAZIT",True)
    for i,(text,target) in enumerate([("HUD & COMBAT EFFECTS","parazit_display"),("CAMERAS","parazit_camera"),("SOUND / FUNNY BOT","parazit_sound"),("CLIENT TWEAKS","parazit_misc"),("AI ASSISTANT",PREFIX+"assistant"),("SUPPORT & REPORTS",PREFIX+"support")]):
        s+=full_button("parazit","feature_"+str(i),79+i*39,text,target)
    all_pages.append(end(s+footer("parazit")))
    s=shell("assistant","SETTINGS / AI",True)
    s+=yes("ai_hud",88,"Assistant HUD:","cg_parazitAIAssistantHUD")
    s+=full_button("assistant","bot_sound",138,"FUNNY BOT SOUND OPTIONS","parazit_sound")
    s+=label("server_note1",(326,191,243,21),"Bot behavior is server controlled.",INK,".25")
    s+=label("server_note2",(326,216,243,21),"Use !aihelp for assistance.",INK,".25")
    all_pages.append(end(s+footer("assistant")))
    s=shell("support","SETTINGS / SUPPORT",True)
    for i,(text,target) in enumerate([("REPORT PLAYER","parazit_report"),("EVIDENCE REVIEW","parazit_evidence"),("WELCOME","parazit_welcome"),("WEBSITE","parazit_website"),("DISCORD","parazit_discord"),("CREDITS","credits_parazit")]):
        if target=="credits_parazit":
            s+=button("credits",(327,79+i*39,242,28),text,"setcvar ui_przCreditsBack 0 ; "+nav("support",target))
        else:s+=full_button("support","support_"+str(i),79+i*39,text,target)
    all_pages.append(end(s+footer("support")))
    s=shell("vote","VOTE",open_script="uiScript voteInitToggles")
    for i,(ident,text,target,admin,flag) in enumerate([("misc","MATCH & RULES","ingame_vote_misc","ingame_vote_misc_refrcon",""),("maps","MAPS","ingame_vote_map","ingame_vote_map","voteFlag CV_SVF_MAP"),("players","PLAYERS","ingame_vote_players","ingame_vote_players","voteFlag $evalint(CV_SVF_KICK + CV_SVF_REFEREE + CV_SVF_MUTING)")]):
        r=(210,85+i*62,353,47)
        s+=button(ident+"_public",r,text,nav("vote",target),False,f'cvarTest "authLevel" showCVar {{ RL_NONE }} {flag}')
        s+=button(ident+"_admin",r,text,nav("vote",admin),False,'cvarTest "authLevel" showCVar { RL_REFEREE RL_RCON }')
    s+=button("back",(210,290,353,32),"BACK",go("vote","main")); all_pages.append(end(s))
    return "// SPDX-License-Identifier: GPL-3.0-or-later\n// Generated original PARAZIT dossier menu definitions.\n#include \"ui/menudef.h\"\n\n"+ "\n".join(all_pages)

if __name__=="__main__":
    p=argparse.ArgumentParser(); p.add_argument("--check",action="store_true"); args=p.parse_args()
    generated=generate()
    if args.check:
        if not OUT.exists() or OUT.read_text()!=generated: raise SystemExit("Dossier menus out of date")
    else: OUT.write_text(generated)
