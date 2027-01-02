#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Generate original PARAZIT native UI definitions. No stock menu artwork copied."""
from pathlib import Path
import argparse

from parazit_dossier_preferences import PREFERENCES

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
MENU_ART = "gfx/parazit/menu/"

def quote(s): return '"' + s + '"'
def item(name, rect, fields):
    return f'    itemDef {{ name "{name}" rect {" ".join(map(str,rect))} {fields} visible 1 }}\n'
def picture(name, rect, path):
    return item(name,rect,f'style WINDOW_STYLE_SHADER background "{path}" decoration')
def fill(name,rect,color):
    return item(name,rect,f'style WINDOW_STYLE_FILLED backcolor {color} decoration')
def label(name,rect,text,color=INK,scale=".28"):
    return item(name,rect,f'type ITEM_TYPE_TEXT text "{text}" textfont UI_FONT_ARIBLK_16 textscale {scale} textalign ITEM_ALIGN_LEFT textalignx 3 textaligny {rect[3]-3} forecolor {color} decoration')
def button(name,rect,text,action,selected=False,extra="",icon=None):
    color=GREEN if selected else DARK
    align="ITEM_ALIGN_LEFT" if icon else "ITEM_ALIGN_CENTER"
    textx=32 if icon else rect[2]/2
    font="UI_FONT_COURBD_21" if icon else "UI_FONT_ARIBLK_16"
    scale=".22" if icon and rect[2]<140 else ".26"
    result=item(name,rect,f'type ITEM_TYPE_BUTTON text "{text}" textfont {font} textscale {scale} fitText 1 textalign {align} textalignx {textx:g} textaligny {rect[3]/2+4:g} style WINDOW_STYLE_FILLED background "{MENU_ART}button_grain.tga" backcolor {color} forecolor {CREAM} border WINDOW_BORDER_FULL bordercolor {GOLD} mouseEnter {{ setitemcolor "{name}" backcolor {GREEN} }} mouseExit {{ setitemcolor "{name}" backcolor {color} }} action {{ {action} }} {extra}')
    if icon:
        result+=item(name+"_icon",(rect[0]+7,rect[1]+(rect[3]-20)//2,20,20),f'style WINDOW_STYLE_SHADER background "{MENU_ART+icon}.tga" decoration {extra}')
    return result
def nav(src,target): return f'close {PREFIX+src} ; open {target}'
def go(src,dst): return nav(src,PREFIX+dst)
def ctrl(name,y,label_,cvar,kind,values="",tip=""):
    properties=f'cvar "{cvar}" {values}' if kind!="SLIDER" else f'cvarFloat "{cvar}" {values}'
    rule=fill(name+"_rule",(323,y+25,249,1),"0.43 0.32 0.17 .35")
    if kind in ("MULTI","YESNO"):
        # Native selection remains a left/right click cycle. Separate the
        # caption from its value so the parchment and dark value box contrast.
        return (rule+label(name+"_caption",(325,y+2,112,19),label_,INK,".25")+
                item(name,(442,y,129,24),f'type ITEM_TYPE_{kind} text " " textfont UI_FONT_COURBD_21 textscale .26 textalign ITEM_ALIGN_LEFT textalignx 3 textaligny 16 forecolor {CREAM} style WINDOW_STYLE_FILLED backcolor {DARK} border WINDOW_BORDER_FULL bordercolor {GOLD} {properties} tooltip "{tip}"'))
    return rule+item(name,(325,y,246,24),f'type ITEM_TYPE_{kind} text "{label_}" textfont UI_FONT_COURBD_21 textscale .27 textalign ITEM_ALIGN_RIGHT textalignx 113 textaligny 16 forecolor {INK} {properties} tooltip "{tip}"')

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
    back='uiScript closeingame' if page=="main" else go(page,"main")
    s=f'menuDef {{\n    name "{menu}" visible 0 fullscreen 0 rect 20 34 600 400\n    focuscolor .72 .46 .14 1 disablecolor .45 .40 .30 1\n    onOpen {{ {open_script or "clearFocus"} }}\n    onESC {{ {back} }}\n'
    s+=picture("canvas",(0,0,181,358),MENU_ART+"esc_left.jpg")
    s+=picture("settings_header",(181,0,419,74),MENU_ART+"esc_header.jpg")
    s+=picture("settings_paper",(181,74,419,282),MENU_ART+"esc_paper.jpg")
    s+=picture("settings_footer",(181,356,419,44),MENU_ART+"esc_footer.jpg")
    s+=picture("dog_tags",(522,335,78,65),MENU_ART+"esc_tags.jpg")
    s+=picture("logo",(15,18,57,51),"ui/przclean/logo")
    s+=label("brand",(72,25,109,20),"PARAZIT-MOD",CREAM,".33")
    s+=label("main_title",(72,45,105,14),"MAIN MENU",CREAM,".23")
    pictograms={"resume":"helmet","limbo":"map","vote":"vote","options":"gear","profile":"profile","minimize":"screen","exit":"exit"}
    main=[("resume","RESUME GAME","uiScript closeingame"),("limbo","LIMBO MENU",'uiScript closeingame ; exec "openlimbomenu"'),("vote","VOTE",go(page,"vote")),("options","OPTIONS",go(page,"video")),("profile","PLAYER PROFILE",f"uiScript parazitProfileNavigate {menu} parazit_playerprofile"),("minimize","MINIMIZE GAME",'uiScript closeingame ; exec "minimize"'),("exit","EXIT GAME",nav(page,"quit"))]
    for i,(ident,text,action) in enumerate(main):
        y=76+i*37
        if ident=="vote":
            # Maintain the original client authorization/disabled-vote checks.
            s+=button("vote_public",(13,y,163,32),text,f'uiScript clientCheckVote ; conditionalScript cg_ui_novote 0 ( "clearFocus ; open ingame_votedisabled" ) ( "{action}" )',page=="vote",'cvarTest "authLevel" showCVar { RL_NONE }',icon="vote")
            s+=button("vote_admin",(13,y,163,32),text,action,page=="vote",'cvarTest "authLevel" showCVar { RL_REFEREE RL_RCON }',icon="vote")
        else:
            s+=button(ident,(13,y,163,32),text,action,category and ident=="options",icon=pictograms[ident])
    s+=label("settings_title",(207,20,360,34),"SETTINGS" if category else title,INK,".48")
    s+=fill("title_rule",(206,55,132,1),GOLD)
    if category:
        s+=label("section_title",(327,57,240,17),title.split(" / ")[-1],INK,".29")
    if category:
        icons=("profile","screen","speaker","keyboard","crosshair","network","gear")
        for i,(dst,text) in enumerate(CATEGORIES):
            s+=button("category_"+dst,(199,75+i*36,119,31),text,go(page,dst),dst==page,icon=icons[i])
    return s
def end(s): return s+"}\n"
def full_button(page,name,y,text,target): return button(name,(327,y,242,28),text,nav(page,target))
def footer(page): return button("back",(440,326,79,28),"BACK",go(page,"main"))
BIND_GROUPS = [[('Sandbags:', 'sandbags', 'Engineer on clear ground'), ('Medic CPR:', 'cpr', 'Medic with full charge near a teammate'), ('Weapon melee:', 'weaponmelee', 'Strike at close range'), ('Tactical ping:', 'tacticalping', 'Mark a surface for teammates'), ('Throw back:', 'throwback', 'Redirect a nearby grenade without resetting the fuse'), ('Inspect:', 'inspect', 'Inspect your weapon'), ('Push player:', 'parazit_playershove', 'Push a nearby teammate (assign an unused key)'), ('Kick player:', 'parazit_playerkick', 'Kick a nearby player (assign an unused key)'), ('Play dead:', 'playdead', 'Toggle fake death'), ('Drop objective:', 'dropobj', 'Release the carried objective'), ('Drop weapon:', 'dropweapon', 'Drop primary weapon'), ('Share clip:', 'shareclip', 'Give ammo to a teammate'), ('Drop magazine:', 'dropmagazine', 'Leave a spare clip on the ground')], [('Scoreboard:', '+scores', 'Hold to show the scores'), ('Next page:', 'scorePage', 'Press while holding the scoreboard key'), ('My profile:', 'parazitprofile', 'Open player profile'), ('Map records:', 'records', 'View current map records'), ('Hit regions:', 'hitregions', 'See where shots landed'), ('SMG ranking:', 'smgranks', 'Top five SMG players'), ('My reports:', 'myreports', 'Review your reports'), ('Mod info:', 'parazitinfo', 'Client and server versions'), ('Player IDs:', 'players', 'List player slots in the console'), ('Weapon stats:', '+stats', 'Hold to view statistics'), ('Top shots:', '+topshots', 'Hold to view best accuracy'), ('Start timer:', 'reinfTimer preset', 'Start a repeating countdown'), ('Restart timer:', 'reinfTimer', 'Resync the countdown'), ('Stop timer:', 'reinfTimer 0', 'Cancel the countdown'), ('Game Assistant:', 'messagemodeai', 'Open private AI chat (assign an unused key)')], [('MultiView:', 'mvactivate', 'May move you to spectator mode'), ('Axis feeds:', 'mvaxis', 'Watch Axis players'), ('Allies feeds:', 'mvallies', 'Watch Allies players'), ('All feeds:', 'mvall', 'Enter spectator mode and fill feeds'), ('Close feeds:', 'mvnone', 'Auto mode refills cameras'), ('Add player:', 'mvadd selected', 'Add selected slot'), ('Remove player:', 'mvdel selected', 'Remove selected slot'), ('Follow next:', 'follownext', 'Watch next player'), ('Follow previous:', 'followprev', 'Watch previous player'), ('Follow ID:', 'follow selected', 'Watch selected slot'), ('Spectate:', 'team s', 'Leave your team for spectator mode')]]
BIND_GROUPS[0].extend([("Alternate fire:", "+attack2", "Use the weapon alternate action"), ("Private message:", "messagemode4", "Open private-message chat")])
BIND_PAGES = [("bind_combat","COMBAT & SUPPORT"),("bind_stats","SCORE & STATS"),("bind_spectator","SPECTATOR & CAMERAS")]
def binding_page(index):
    page,title=BIND_PAGES[index]
    name=PREFIX+page
    s=f'menuDef {{\n    name "{name}" visible 0 fullscreen 0 rect 20 34 600 400\n    focuscolor .72 .46 .14 1 disablecolor .45 .40 .30 1\n    onOpen {{ uiScript parazitKeysOpen }}\n    onESC {{ {go(page,"keys")} }}\n'
    s+=picture("bind_canvas",(0,0,600,400),CANVAS)
    s+=picture("bind_paper",(13,12,574,363),PAPER)
    s+=label("bind_title",(39,16,520,34),"KEY BINDINGS / "+title,INK,".43")
    for n,(dst,text) in enumerate(BIND_PAGES):
        s+=button("tab_"+dst,(24+n*185,57,177,28),text,go(page,dst),n==index)
    for n,(label_,command,tip) in enumerate(BIND_GROUPS[index]):
        x=26+(n//8)*283; y=98+(n%8)*26
        s+=fill("line_"+str(n),(x,y+24,272,1),"0.43 0.32 0.17 .35")
        s+=item("bind_"+str(n),(x,y,272,24),f'type ITEM_TYPE_BIND text "{label_}" textfont UI_FONT_COURBD_21 textscale .26 textalign ITEM_ALIGN_RIGHT textalignx 130 textaligny 16 forecolor {INK} cvar "{command}" tooltip "{tip}"')
    if index==1:
        s+=item("timer_seconds",(309,307,264,22),f'type ITEM_TYPE_NUMERICFIELD text "Timer (1-120s):" cvar "ui_parazitTimerSeconds" maxChars 3 maxPaintChars 3 textfont UI_FONT_COURBD_21 textscale .26 textalign ITEM_ALIGN_RIGHT textalignx 130 textaligny 15 forecolor {INK}')
    if index==2:
        s+=item("target_slot",(309,307,264,22),f'type ITEM_TYPE_NUMERICFIELD text "Player ID (0-31):" cvar "ui_parazitTargetSlot" maxChars 2 maxPaintChars 2 textfont UI_FONT_COURBD_21 textscale .26 textalign ITEM_ALIGN_RIGHT textalignx 130 textaligny 15 forecolor {INK}')
    s+=item("key_hint",(25,333,550,16),f'type ITEM_TYPE_TEXT cvar "ui_parazitKeyHint" textfont UI_FONT_COURBD_21 textscale .23 textaligny 12 forecolor {INK} decoration')
    s+=button("reset_keys",(25,350,166,25),"RESET 36 KEYS","uiScript parazitKeysReset")
    s+=button("player_ids",(218,350,166,25),"PLAYER IDS",'exec "players"')
    s+=button("done",(410,350,166,25),"DONE",go(page,"keys"),True)
    return end(s)

# Original full-width dossier sheets for dense preferences. All values are
# existing native CVARs; no evaluation or server-side settings are introduced.
DISPLAY_SHEETS = [
    ("effects", "BATTLEFIELD EFFECTS", ("DRAW","COMBAT EFFECTS")),
    ("hud_style", "HUD APPEARANCE", ("HUD",)),
    ("names", "CROSSHAIR & NAMES", ("CROSSHAIR & NAMES",)),
    ("indicators", "MAP & STATUS INDICATORS", ("UTILITIES",)),
    ("popups", "MESSAGES & FIRETEAM", ("POPUPS","FIRETEAM & LOCATION")),
    ("combat_hud", "COMBAT FEEDBACK", ("COMBAT FEEDBACK",)),
]
TWEAK_SHEETS = [
    ("view", "VIEW & MOVEMENT", ("VIEW","MOVEMENT")),
    ("connection", "CONNECTION & DOWNLOADS", ("ANTILAG","HTTP DOWNLOADS","CONNECTION")),
    ("memory", "MEMORY & MESSAGES", ("MEMORY (Needs SAVE & Restart)","PRIVATE MESSAGES")),
]
def wide_shell(page,title,parent,open_script=""):
    name=PREFIX+page
    s=f'menuDef {{\n    name "{name}" visible 0 fullscreen 0 rect 20 34 600 400\n    focuscolor .72 .46 .14 1 disablecolor .45 .40 .30 1\n    onOpen {{ {open_script or "clearFocus"} }}\n    onESC {{ {go(page,parent)} }}\n'
    s+=picture("sheet_canvas",(0,0,600,400),CANVAS)
    s+=picture("sheet_paper",(13,12,574,363),PAPER)
    s+=label("sheet_title",(30,16,541,35),title,INK,".42")
    s+=fill("sheet_rule",(28,54,544,1),GOLD)
    return s

def sheet_control(name,rect,data,scale=".24",align=132):
    kind,caption,cvar,args,tip=data
    p=f'cvarFloat "{cvar}" {args}' if kind=="SLIDER" else f'cvar "{cvar}" {args}'
    return fill(name+"_rule",(rect[0],rect[1]+rect[3],rect[2],1),"0.43 0.32 0.17 .35")+item(name,rect,f'type ITEM_TYPE_{kind} text "{caption}" textfont UI_FONT_COURBD_21 textscale {scale} textalign ITEM_ALIGN_RIGHT textalignx {align} textaligny 15 forecolor {INK} {p} tooltip "{tip}"')

def sheet_page(page,title,groups,parent):
    s=wide_shell(page,title,parent)
    controls=[v for g in groups for v in PREFERENCES[g]]
    if page=="connection":
        controls.append(("MULTI","Packet duplication:","cl_packetdup",'cvarFloatList { "0" 0 "1" 1 "2" 2 }',"Duplicate outgoing packets."))
    assert len(controls)<=20
    # Longer value text gets the entire row when the group fits in one column.
    if len(controls)<=10:
        for i,v in enumerate(controls):
            s+=sheet_control("pref_"+str(i),(50,66+i*26,500,24),v,align=235)
    else:
        split=(len(controls)+1)//2
        for i,v in enumerate(controls):
            s+=sheet_control("pref_"+str(i),(26+(i//split)*283,66+(i%split)*26,272,24),v,scale=".22",align=129)
    if page=="view":
        s+=button("restart",(25,345,170,27),"VIDEO RESTART",f'close {PREFIX+page} ; exec "vid_restart"')
    if page=="memory":
        s+=label("restart_note",(26,314,530,18),"Memory changes require saving and restarting the game.",INK,".25")
        s+=button("save",(25,345,220,27),"SAVE AUTOEXEC.CFG",'exec "set cl_noprint 1;writeconfig autoexec.cfg;set cl_noprint 0"')
    s+=button("sheet_back",(405,345,170,27),"BACK",go(page,parent),True)
    return end(s)

def hud_editor():
    page="hud_editor"
    s=wide_shell(page,"MESSAGE HUD EDITOR","display","uiScript parazitHudLoad 0")
    for i,title in enumerate(("KILL FEED","OBJECTIVES","CENTER PRINT","GAME NOTICES","CHAT","ANNOUNCEMENTS","PERSONAL KILL")):
        s+=button("hud_category_"+str(i),(27+(i%4)*137,62+(i//4)*29,131,25),title,"uiScript parazitHudLoad "+str(i))
    s+=item("category_label",(438,91,135,25),f'type ITEM_TYPE_TEXT cvar "ui_przHudLabel" textfont UI_FONT_ARIBLK_16 textscale .24 textaligny 17 forecolor {INK} decoration')
    for i,v in enumerate(PREFERENCES["POSITION PREVIEW"]):
        s+=sheet_control("hud_field_"+str(i),(25,119+i*20,271,18),v,scale=".23",align=124)
    s+=label("preview_label",(307,119,266,20),"POSITION PREVIEW",INK,".26")
    s+=item("hud_preview",(307,141,266,179),"ownerdraw UI_PARAZIT_HUD_PREVIEW decoration")
    s+=item("hud_status",(26,325,550,16),f'type ITEM_TYPE_TEXT cvar "ui_przHudStatus" textfont UI_FONT_COURBD_21 textscale .22 textaligny 13 forecolor {INK} decoration')
    s+=button("apply_hud",(25,345,172,27),"APPLY","uiScript parazitHudApply",True)
    s+=button("reset_hud",(215,345,172,27),"RESET CATEGORY","uiScript parazitHudReset")
    s+=button("hud_back",(403,345,172,27),"BACK",go(page,"display"))
    return end(s)

def generate():
    all_pages=[]
    s=shell("main","SESSION",open_script='conditionalScript ROldModeCheck 2 ( "clearFocus ; open vid_confirm" ) ( "clearFocus" )')
    for i,(ident,text,action) in enumerate([
        ("server","SERVER INFO","clearFocus ; open ingame_serverinfo"),("score","SCOREBOARD KEY",go("main","bind_stats")),("console","CONSOLE",'uiScript closeingame ; exec "toggleconsole"'),("disconnect","DISCONNECT","clearFocus ; open ingame_disconnect"),("credits","CREDITS","setcvar ui_przCreditsBack 1 ; close parazit_menu_main ; open credits_parazit"),("report","REPORT PLAYER",nav("main","parazit_report"))]):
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
    s+=button("apply",(326,326,63,28),"APPLY",'uiScript vidSave ; uiScript systemCvarsApply ; close parazit_menu_video ; exec "vid_restart"',True)
    s+=button("defaults",(391,326,63,28),"DEFAULTS","setcvar ui_r_picmip 0 ; setcvar ui_r_lodbias 0 ; setcvar ui_r_subdivisions 4 ; setcvar ui_r_gamma 1")
    s+=button("back",(456,326,63,28),"BACK",go("video","main")); all_pages.append(end(s))
    s=shell("player","SETTINGS / PLAYER",True)
    s+=edit("player_name",86,"Name:","name")
    s+=slider("sensitivity",120,"Mouse sensitivity:","sensitivity","5 0.1 15")
    s+=slider("field_of_view",154,"Field of view:","cg_fov","90 90 120")
    s+=full_button("player","weapon_visual",188,"WEAPON VISUALS",PREFIX+"effects")
    s+=full_button("player","game_settings",231,"GAME SETTINGS","options_customise_game")
    s+=full_button("player","profile_custom",270,"PROFILE CUSTOMIZATION","parazit_playerprofile")
    all_pages.append(end(s+footer("player")))
    s=shell("audio","SETTINGS / AUDIO",True)
    s+=slider("effects",87,"Effects volume:","s_volume",".7 0 1")
    s+=slider("music",123,"Music volume:","s_musicvolume",".25 0 1")
    s+=full_button("audio","sound",183,"PARAZIT SOUND / VOICE",PREFIX+"sound")
    s+=full_button("audio","advanced",223,"ADVANCED AUDIO / SYSTEM","options_system")
    all_pages.append(end(s+footer("audio")))
    s=shell("keys","SETTINGS / KEY BINDINGS",True)
    s+=full_button("keys","standard",88,"STANDARD CONTROLS","options_controls")
    for i,(text,target) in enumerate([("COMBAT & SUPPORT",PREFIX+"bind_combat"),("SCORE & STATS",PREFIX+"bind_stats"),("SPECTATOR & CAMERAS",PREFIX+"bind_spectator")]):
        s+=full_button("keys","keys_"+str(i),136+43*i,text,target)
    all_pages.append(end(s+footer("keys")))
    s=shell("hud","SETTINGS / HUD",True)
    s+=yes("fps_display",87,"FPS counter:","cg_drawFPS")
    s+=yes("names",123,"Crosshair names:","cg_drawCrosshairNames")
    s+=yes("limbo_style",159,"Dossier Limbo:","cg_parazitLimboStyle")
    s+=full_button("hud","editor",202,"HUD / MESSAGE EDITOR",PREFIX+"hud_editor")
    s+=full_button("hud","standard",242,"STANDARD HUD SETTINGS","options_customise_hud")
    all_pages.append(end(s+footer("hud")))
    s=shell("network","SETTINGS / NETWORK",True)
    s+=full_button("network","connection",85,"CONNECTION & DOWNLOADS",PREFIX+"connection")
    s+=full_button("network","memory",125,"MEMORY & MESSAGES",PREFIX+"memory")
    s+=full_button("network","view",165,"VIEW & MOVEMENT",PREFIX+"view")
    all_pages.append(end(s+footer("network")))
    s=shell("parazit","SETTINGS / PARAZIT",True)
    for i,(text,target) in enumerate([("HUD & COMBAT EFFECTS",PREFIX+"display"),("CAMERAS",PREFIX+"camera"),("SOUND & VOICE",PREFIX+"sound"),("CLIENT TWEAKS",PREFIX+"tweaks"),("AI ASSISTANT",PREFIX+"assistant"),("SUPPORT & REPORTS",PREFIX+"support")]):
        s+=full_button("parazit","feature_"+str(i),79+i*39,text,target)
    all_pages.append(end(s+footer("parazit")))
    s=shell("assistant","SETTINGS / AI",True)
    s+=yes("ai_hud",88,"Assistant HUD:","cg_parazitAIAssistantHUD")
    s+=full_button("assistant","bot_sound",138,"SOUND & VOICE OPTIONS",PREFIX+"sound")
    s+=label("server_note1",(326,191,243,21),"Bot behavior is server controlled.",INK,".25")
    s+=label("server_note2",(326,216,243,21),"Use !aihelp for assistance.",INK,".25")
    all_pages.append(end(s+footer("assistant")))
    s=shell("support","SETTINGS / SUPPORT",True)
    for i,(text,target) in enumerate([("REPORT PLAYER","parazit_report"),("EVIDENCE REVIEW","parazit_evidence"),("WELCOME","parazit_welcome"),("WEBSITE","parazit_website"),("DISCORD","parazit_discord"),("CREDITS","credits_parazit")]):
        if target=="credits_parazit":
            s+=button("credits",(327,79+i*39,242,28),text,"setcvar ui_przCreditsBack 0 ; "+nav("support",target))
        else:s+=full_button("support","support_"+str(i),79+i*39,text,target)
    all_pages.append(end(s+footer("support")))
    # Camera settings preserve all six existing preference controls.
    s=shell("camera","SETTINGS / CAMERAS",True)
    s+=yes("killcam",82,"Kill camera:","cg_parazitKillCam","Server authorization required")
    s+=yes("missile",112,"Missile camera:","cg_drawCam","Server authorization required")
    s+=multi("feed",142,"Camera feed:","cg_parazitMissileCamTypes",[("All allowed",47),("Panzer",1),("Mortar",2),("Rifle grenade",4),("Grenade",8),("Artillery",32)])
    s+=yes("objective",172,"Objective camera:","cg_parazitObjectiveCam")
    s+=yes("support",202,"Support preview:","cg_parazitSupportCam")
    s+=yes("cinematic",232,"Cinematic kill cam:","cg_parazitCinematicDeathCam")
    s+=button("camera_defaults",(327,282,242,28),"RESTORE DEFAULTS","setcvar cg_parazitKillCam 1 ; setcvar cg_drawCam 1 ; setcvar cg_parazitMissileCamTypes 47 ; setcvar cg_parazitObjectiveCam 1 ; setcvar cg_parazitSupportCam 0 ; setcvar cg_parazitCinematicDeathCam 0")
    all_pages.append(end(s+footer("camera")))
    s=shell("sound","SETTINGS / SOUND",True)
    s+=multi("mute",76,"Game sound:","s_mute",[("On",0),("Off",1)])
    s+=yes("hit",103,"Hitsounds:","cg_hitsounds")
    s+=yes("killspree",130,"Killing spree:","cg_killspreesounds")
    s+=yes("teamkill",157,"Teamkill sound:","cg_tkSounds")
    s+=multi("goat",184,"Knife sounds:","cg_goatSound",[("Off",0),("Stab",1),("Throw",2),("Both",3)])
    s+=yes("shove",211,"Shove sounds:","cg_shoveSounds")
    s+=yes("elimination",238,"Eliminations:","cg_hitmarkerEliminationSound")
    s+=multi("voice",265,"Chat voice:","cg_noVoiceChats",[("On",0),("Off",1)])
    s+=multi("text_chat",292,"Chat text:","cg_noVoiceText",[("On",0),("Off",1)])
    all_pages.append(end(s+footer("sound")))
    s=shell("display","SETTINGS / DISPLAY",True)
    for i,(page,title,_) in enumerate(DISPLAY_SHEETS):
        s+=full_button("display","display_"+str(i),75+i*35,title,PREFIX+page)
    s+=full_button("display","editor",285,"MESSAGE HUD EDITOR",PREFIX+"hud_editor")
    all_pages.append(end(s+footer("display")))
    for page,title,groups in DISPLAY_SHEETS: all_pages.append(sheet_page(page,title,groups,"display"))
    s=shell("tweaks","SETTINGS / CLIENT",True)
    for i,(page,title,_) in enumerate(TWEAK_SHEETS):
        s+=full_button("tweaks","tweaks_"+str(i),85+i*43,title,PREFIX+page)
    s+=full_button("tweaks","controls",214,"KEY BINDINGS",PREFIX+"bind_combat")
    all_pages.append(end(s+footer("tweaks")))
    for page,title,groups in TWEAK_SHEETS: all_pages.append(sheet_page(page,title,groups,"tweaks"))
    all_pages.append(hud_editor())
    all_pages.extend(binding_page(i) for i in range(len(BIND_PAGES)))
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
