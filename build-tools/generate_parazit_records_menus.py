# SPDX-License-Identifier: GPL-3.0-or-later
"""Original PARAZIT record sheets; existing server-controlled data/actions."""
import argparse
from generate_parazit_dossier_menus import ROOT, PREFIX, INK, CREAM, DARK, GOLD, item, label, fill, picture, button, go, end, wide_shell

OUT=ROOT/"pak/ui/parazit_menu_records.menu"
def sheet(page,title,back,open_script=""):
    s=wide_shell(page,title,"main",open_script)
    old=f"onESC {{ {go(page,'main')} }}"
    assert old in s
    return s.replace(old,f"onESC {{ {back} }}",1)

def live(name,rect,cvar,scale=".25"):
    return item(name,rect,f'type ITEM_TYPE_TEXT cvar "{cvar}" textfont UI_FONT_ARIBLK_16 textscale {scale} fitText 1 textaligny {rect[3]-4} forecolor {INK} decoration')

def owner(name,rect,which,special=""):
    return item(name,rect,f'ownerdraw {which} {special} decoration')

def profile_nav(page,target):
    return f"uiScript parazitProfileNavigate {PREFIX+page} {PREFIX+target}"

def profile_back(page):
    return f"close {PREFIX+page} ; uiScript parazitProfileBack"

def back_button(action,title="BACK"):
    return button("return",(402,346,172,26),title,action,True)

def record_row(s,name,y,cvar,w=540):
    s+=fill(name+"_rule",(28,y+23,w,1),"0.43 0.32 0.17 .35")
    return s+live(name,(28,y,w,23),cvar)

def listbox(name,rect):
    return item(name,rect,f'type ITEM_TYPE_LISTBOX style WINDOW_STYLE_FILLED backcolor {DARK} forecolor {CREAM} outlinecolor {GOLD} textfont UI_FONT_COURBD_21 textscale .24 feeder FEEDER_PLAYER_LIST elementtype LISTBOX_TEXT elementwidth {rect[2]-22} elementheight 16 columns 1 4 {rect[2]-28} 40')

def generate():
    pages=[]
    s=sheet("profile","PLAYER SERVICE RECORD",profile_back("profile"),"uiScript parazitProfileRequest")
    s+=owner("avatar",(451,66,100,100),"UI_PARAZIT_PROFILE_AVATAR")
    s+=owner("country",(454,146,24,24),"UI_PARAZIT_PROFILE_FLAG")
    s+=live("player",(35,67,392,25),"name",".34")
    s+=live("title",(35,94,392,21),"ui_parazitProfileTitle")
    s+=owner("rank_icon",(35,119,24,24),"UI_PARAZIT_RANK_ICON","special 0")
    s+=live("rank",(65,118,360,24),"ui_parazitProfileRank")
    s+=live("xp",(35,145,392,21),"ui_parazitProfileXP")
    s+=owner("xp_bar",(35,169,392,6),"UI_PARAZIT_PROFILE_BAR")
    for i,field in enumerate(("Status","Combat","Accuracy","Matches","Playtime","Daily","Weekly")):
        s+=live("record_"+field,(35,181+i*18,534,18),"ui_parazitProfile"+field,".22")
    for i,(title,target) in enumerate((("RANKS","ranks"),("CHALLENGES","challenges"),("MEDALS","medals"),("LEADERS","leaderboard"),("CUSTOMIZE","profilecustomize"))):
        s+=button("profile_"+target,(25+i*111,315,106,25),title,profile_nav("profile",target))
    s+=button("refresh",(25,346,172,26),"REFRESH","uiScript parazitProfileRequest")
    s+=back_button(profile_back("profile"))
    pages.append(end(s))

    for page,title,rows,notes in (
        ("ranks","PERMANENT RANKS",["ui_parazitProfileRank","ui_parazitProfileXP"]+[f"ui_parazitRankList{i}" for i in range(1,5)],["Eligible authenticated human kills count towards permanent rank.","Permanent rank is separate from round XP."]),
        ("challenges","FIELD CHALLENGES",["ui_parazitProfileDaily","ui_parazitProfileWeekly"],["Only eligible live human kills count.","Resets daily and Monday at 00:00 UTC."]),
        ("medals","ACHIEVEMENTS & MEDALS",["ui_parazitProfileRank"]+[f"ui_parazitMedal{i}" for i in range(1,6)],["Field Recruit 1 | Field Veteran 25 | Centurion 100","Elite 500 | Legend 1000"]),
    ):
        action=profile_nav(page,"profile")
        s=sheet(page,title,action,"uiScript parazitProfileRequest")
        for i,cv in enumerate(rows):
            s=record_row(s,"line_"+str(i),68+i*31,cv)
        for i,line in enumerate(notes):
            s+=label("note_"+str(i),(31,277+i*23,534,21),line,INK,".25")
        if page in ("ranks","medals"):
            s+=owner("rank_badge",(529,30,25,25),"UI_PARAZIT_RANK_ICON","special 0")
        if page=="ranks":
            s+=owner("progress_bar",(32,123,527,5),"UI_PARAZIT_PROFILE_BAR")
        s+=back_button(action,"PLAYER PROFILE")
        pages.append(end(s))

    action=profile_nav("profilecustomize","profile")
    s=sheet("profilecustomize","PROFILE CUSTOMIZATION",action)
    s+=live("status",(28,66,544,24),"ui_parazitProfileStatus")
    s+=owner("avatar",(235,101,130,130),"UI_PARAZIT_PROFILE_AVATAR")
    s+=item("edit_title",(40,246,520,26),f'type ITEM_TYPE_EDITFIELD text "Player title:" textfont UI_FONT_COURBD_21 textscale .27 textalign ITEM_ALIGN_RIGHT textalignx 220 textaligny 18 forecolor {INK} cvar "ui_parazitProfileEditTitle" maxChars 32 maxPaintChars 32 tooltip "Profile title"')
    s+=item("avatar_choice",(40,282,520,26),f'type ITEM_TYPE_MULTI text "Avatar:" textfont UI_FONT_COURBD_21 textscale .27 textalign ITEM_ALIGN_RIGHT textalignx 220 textaligny 18 forecolor {INK} cvar "ui_parazitProfileAvatar" cvarFloatList {{ "Clan emblem" 0 "Field badge" 1 "Service badge" 2 }} tooltip "Profile avatar"')
    s+=button("save",(25,346,172,26),"SAVE","uiScript parazitProfileSave",True)
    s+=back_button(action); pages.append(end(s))

    action=profile_nav("leaderboard","profile")
    s=sheet("leaderboard","LIFETIME LEADERBOARD",action,"uiScript parazitLeaderboardRequest")
    s+=live("leader_status",(28,65,544,21),"ui_parazitLeaderboardStatus")
    for i in range(1,11):
        y=90+(i-1)*24
        s+=owner("insignia_"+str(i),(30,y,22,22),"UI_PARAZIT_RANK_ICON",f"special {i}")
        s+=live("leader_"+str(i),(61,y,506,22),"ui_parazitLeaderboard"+str(i))
        s+=fill("leader_rule_"+str(i),(28,y+22,540,1),"0.43 0.32 0.17 .35")
    s+=button("refresh",(25,346,172,26),"REFRESH","uiScript parazitLeaderboardRequest")
    s+=back_button(action); pages.append(end(s))

    back='exec "reportclear" ; '+go("report","support")
    s=sheet("report","PLAYER REPORT",back,"uiScript parazitReportOpen")
    s+=label("instruction",(28,61,544,19),"Private review only. Choose a player, confirm the target, then submit.",INK,".25")
    s+=listbox("reportPlayerList",(28,83,544,108))
    s+=button("confirm_player",(28,198,544,23),"CONFIRM SELECTED PLAYER","uiScript parazitReportSelect")
    s+=item("reason",(28,227,544,23),f'type ITEM_TYPE_MULTI text "Reason:" textfont UI_FONT_COURBD_21 textscale .25 textalignx 7 textaligny 16 forecolor {INK} cvar "ui_parazitReportCategory" cvarFloatList {{ "Suspected cheating" 1 "Harassment" 2 "Griefing" 3 "Abusive name" 4 "Other" 5 }}')
    s+=label("details_label",(28,251,544,18),"Optional details (120 characters):",INK,".22")
    s+=item("reportDescription",(28,271,544,23),f'type ITEM_TYPE_EDITFIELD style WINDOW_STYLE_FILLED backcolor {DARK} forecolor {CREAM} textfont UI_FONT_COURBD_21 textscale .23 textalignx 5 textaligny 16 cvar "ui_parazitReportDescription" maxChars 120 maxPaintChars 61')
    s+=live("feedback",(28,296,544,20),"ui_parazitReportFeedback",".23")
    s+=label("policy",(28,320,544,18),"Signed-in account required. Limits apply; no automatic punishments.",INK,".22")
    s+=button("back",(25,346,172,26),"BACK",back)
    s+=button("my_reports",(214,346,172,26),"MY REPORTS",'exec "myreports"')
    s+=button("submit",(402,346,172,26),"SUBMIT","uiScript parazitReportSubmit",True)
    pages.append(end(s))

    back="uiScript parazitEvidenceClose ; "+go("evidence","support")
    s=sheet("evidence","MODERATOR EVIDENCE REVIEW",back,"uiScript parazitEvidenceOpen")
    s+=label("instruction",(28,60,544,18),"Private moderator view. Select one connected player.",INK,".25")
    s+=listbox("evidencePlayerList",(28,81,544,82))
    s+=button("refresh",(28,169,544,24),"REFRESH SELECTED","uiScript parazitEvidenceRefresh")
    for i,field in enumerate(("Status","Target","PRZAC","Reports")):
        s+=live("evidence_"+field,(28,197+i*21,544,20),"ui_parazitEvidence"+field,".22")
    s+=label("stats_label",(28,281,544,16),"DIRECT SMG HUMAN-HIT STATISTICS (CURRENT MAP)",INK,".21")
    for i,field in enumerate(("MP40","Thompson","Sten")):
        s+=live("evidence_"+field,(28,298+i*14,544,15),"ui_parazitEvidence"+field,".19")
    s+=button("back",(402,346,172,26),"BACK",back,True)
    s+=label("expiry",(28,346,372,25),"Snapshot expires after 30s. No automatic enforcement.",INK,".20")
    pages.append(end(s))

    s=sheet("welcome","WELCOME TO PARAZIT",go("welcome","main"),"uiScript parazitWelcomeInfo")
    s+=live("server",(28,60,544,24),"ui_parazitWelcomeServer")
    for i,line in enumerate(("PLAY THE OBJECTIVE","Use Limbo to choose a team, class and weapon. Work with your fireteam.","Soldier: combat support. Medic: heal and revive.","Engineer: build, repair and complete objectives.","Field Ops: supplies and support. Covert Ops: reconnaissance.","Respect teammates and opponents; follow server rules.","PRZAC supports fair play. Player Profile displays eligible progression.","Camera and display preferences are under PARAZIT Options.")):
        s+=label("brief_"+str(i),(28,91+i*23,544,21),line,INK,".25" if i==0 else ".24")
    for i,(title,act) in enumerate((("SERVER INFO",go("welcome","main")+" ; open ingame_serverinfo"),("PLAYER PROFILE",profile_nav("welcome","profile")),("CAMERAS",go("welcome","camera")),("WEBSITE",'close parazit_menu_welcome ; open parazit_website'),("COMMUNITY",'close parazit_menu_welcome ; open parazit_discord'),("OPTIONS",go("welcome","parazit")))):
        s+=button("welcome_"+str(i),(25+(i%3)*189,281+(i//3)*28,172,25),title,act)
    for i,(title,act) in enumerate((("SHOW NEXT TIME","setcvar ui_parazitWelcomeAuto 1 ; setcvar ui_parazitWelcomeSeen 0"),("DO NOT SHOW AGAIN","setcvar ui_parazitWelcomeAuto 0 ; setcvar ui_parazitWelcomeSeen 1"),("CONTINUE","setcvar ui_parazitWelcomeSeen 1"))):
        s+=button("welcome_done_"+str(i),(25+i*189,346,172,26),title,act+" ; close parazit_menu_welcome",i==2)
    pages.append(end(s))

    # The original website and community entries both used the clan website
    # configured in their respective .cfg files. Do not invent a Discord invite.
    for page,title,urlcfg in (("website","PARAZIT WEBSITE","ui/parazit_website.cfg"),("community","PARAZIT COMMUNITY","ui/parazit_discord.cfg")):
        back=f"close {PREFIX+page} ; uiScript parazitProfileBack"
        s=sheet(page,title,back,f'exec "set cl_noprint 1;exec {urlcfg};set cl_noprint 0"')
        s+=picture("logo",(245,75,110,95),"ui/przclean/logo")
        s+=label("website_label",(30,198,540,27),"www.parazit.ro",INK,".38")
        s+=label("link_note",(30,236,540,22),"Open the configured community website in your browser?",INK,".27")
        s+=button("open_site",(25,346,172,26),"OPEN WEBSITE",f"close {PREFIX+page} ; uiScript validate_openURL",True)
        s+=back_button(back,"CANCEL")
        pages.append(end(s))

    back='close parazit_menu_credits ; conditionalScript ui_przCreditsBack 3 ( "open parazit_menu_main" ) ( ";" ) 1 ; conditionalScript ui_przCreditsBack 3 ( "open main" ) ( ";" ) 2 ; conditionalScript ui_przCreditsBack 3 ( "open parazit_menu_support" ) ( ";" ) 0'
    s=sheet("credits","PARAZIT-MOD CREDITS",back)
    s+=picture("logo",(241,69,118,100),"ui/przclean/logo")
    s+=label("maintainer",(31,180,538,25),"Project creator & maintainer: Gavrila",INK,".34")
    s+=label("upstream",(31,214,538,24),"Built upon ET: Legacy and Wolfenstein: Enemy Territory code.",INK,".26")
    s+=label("omnibot",(31,241,538,24),"Thanks to the Omni-Bot team and community contributors.",INK,".26")
    s+=label("notices",(31,268,538,24),"See the source repository and bundled third-party notices.",INK,".26")
    s+=button("credits_website",(25,346,172,26),"WEBSITE",'setcvar ui_finalURL "https://www.parazit.ro/" ; uiScript validate_openURL')
    s+=button("credits_source",(214,346,172,26),"SOURCE / GITHUB",'setcvar ui_finalURL "https://github.com/gavrila/PARAZIT-Mod" ; uiScript validate_openURL')
    s+=back_button(back)
    pages.append(end(s))

    # The existing front-end injection expects exactly one item.
    s='menuDef {\n    name "parazit_menu_frontend_items" visible 0 fullscreen 0 rect 0 0 640 480\n'
    s+=button("frontend_profile",(6,200,136,18),"PLAYER PROFILE","uiScript parazitProfileNavigate main parazit_menu_profile")
    pages.append(end(s))
    return "// SPDX-License-Identifier: GPL-3.0-or-later\n// Generated original PARAZIT record sheets.\n#include \"ui/menudef.h\"\n\n"+"\n".join(pages)

if __name__=="__main__":
    p=argparse.ArgumentParser(); p.add_argument("--check",action="store_true"); args=p.parse_args()
    generated=generate()
    if args.check:
        if not OUT.exists() or OUT.read_text()!=generated: raise SystemExit("Record menus out of date")
    else: OUT.write_text(generated)
