#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Original PARAZIT vote and communication dossier layouts."""
import argparse
from generate_parazit_dossier_menus import ROOT, PREFIX, INK, CREAM, DARK, GOLD, PAPER, CANVAS, item, label, fill, picture, button, go, end, wide_shell

OUT=ROOT/"pak/ui/parazit_menu_session.menu"
PUBLIC='cvarTest "authLevel" showCVar { RL_NONE }'
ADMIN='cvarTest "authLevel" showCVar { RL_REFEREE RL_RCON }'
RCON='cvarTest "authLevel" showCVar { RL_RCON }'
FINISH=' ; uiScript closeingame'

def back(page,target="vote"):
    return button("back",(402,346,172,26),"BACK",go(page,target),True)
def listbox(name,rect,feeder):
    return item(name,rect,f'type ITEM_TYPE_LISTBOX style WINDOW_STYLE_FILLED backcolor {DARK} forecolor {CREAM} outlinecolor {GOLD} textfont UI_FONT_COURBD_21 textscale .26 feeder {feeder} elementtype LISTBOX_TEXT elementwidth {rect[2]-22} elementheight 19 columns 1 4 {rect[2]-28} 40')
def textfield(name,rect,cvar,length,paint,extra=""):
    return item(name,rect,f'type ITEM_TYPE_EDITFIELD style WINDOW_STYLE_FILLED backcolor {DARK} forecolor {CREAM} textfont UI_FONT_COURBD_21 textscale .27 textalignx 7 textaligny {rect[3]-8} cvar "{cvar}" maxChars {length} maxPaintChars {paint} {extra}')
def match_page(admin):
    page="vote_admin" if admin else "vote_match"
    auth=ADMIN if admin else PUBLIC
    command="ref" if admin else "callvote"
    prefix="ref" if admin else "vote"
    s=wide_shell(page,"REFEREE / MATCH CONTROL" if admin else "VOTE / MATCH & RULES","vote",
        'uiScript voteInitToggles ; copyCvar g_gametype ui_voteGameType ; conditionalScript ui_voteGameType 3 ( "setcvar ui_voteGameType 2" ) ( "clearFocus" ) 4')
    def cmd(name,rect,title,action,flag="",state=""):
        nonlocal s
        extra=" ".join(x for x in (auth, f"voteFlag CV_SVF_{flag}" if flag else "", state) if x)
        s+=button(name,rect,title,f'exec "cmd {command} {action}"'+FINISH,False,extra)
    basic=[("start","START MATCH","startmatch","STARTMATCH"),("restart","RESTART MAP","maprestart","MATCHRESTART"),("reset","RESET MATCH","matchreset","MATCHRESET"),("next","NEXT MAP / CAMPAIGN","nextmap","NEXTMAP"),("shuffle","SHUFFLE BY XP","shuffleteamsxp","SHUFFLETEAMS"),("swap","SWAP TEAMS","swapteams","SWAPTEAMS"),("comp","COMPETITION SETTINGS","comp","COMP"),("pub","PUBLIC SETTINGS","pub","PUB")]
    for i,(name,title,action,flag) in enumerate(basic):
        cmd(name,(28+(i%2)*276,64+(i//2)*27,268,25),title,action,flag,"settingEnabled CV_SVS_NEXTMAP" if name=="next" else "")
    for i,(name,title,action,flag,setting) in enumerate([
        ("antilag","ANTI-LAG","antilag","ANTILAG","ANTILAG"),("friendly","FRIENDLY FIRE","friendlyfire","FRIENDLYFIRE","FRIENDLYFIRE"),
        ("mute","SPECTATOR MUTE","mutespecs","MUTESPECS","MUTESPECS"),("balance","BALANCED TEAMS","balancedteams","BALANCEDTEAMS","BALANCEDTEAMS")]):
        r=(28+(i%2)*276,173+(i//2)*27,268,25)
        cmd(name+"_on",r,title+" ON",action+" 1",flag,"settingDisabled CV_SVS_"+setting)
        cmd(name+"_off",r,title+" OFF",action+" 0",flag,"settingEnabled CV_SVS_"+setting)
    for i,(name,caption,cvar,kind,values,flag,script) in enumerate([
        ("warmup","Warmup damage:","ui_voteWarmupDamage","MULTI",'cvarFloatList { "None" 0 "Enemies" 1 "Everyone" 2 }',"WARMUPDAMAGE","WarmupDamage"),
        ("time","Time limit:","ui_voteTimelimit","NUMERICFIELD","maxChars 6 maxPaintChars 6","TIMELIMIT","Timelimit"),
        ("gametype","Game type:","ui_voteGameType","MULTI",'cvarFloatList { "Objective" 2 "Stopwatch" 3 "Last Man Standing" 5 }',"GAMETYPE","Game")]):
        y=229+i*27
        extra=f'{auth} voteFlag CV_SVF_{flag}'
        s+=item(name,(28,y,430,23),f'type ITEM_TYPE_{kind} text "{caption}" textfont UI_FONT_COURBD_21 textscale .27 textalign ITEM_ALIGN_RIGHT textalignx 175 textaligny 17 forecolor {INK} cvar "{cvar}" {values} {extra}')
        s+=button(name+"_apply",(466,y,106,23),"APPLY",f'uiScript {prefix}{script}'+FINISH,False,extra)
    if admin:
        for i,(name,title,on,off,setting) in enumerate([("pause","PAUSE","pause","unpause","PAUSE"),("lock","LOCK TEAMS","lock","unlock","LOCKTEAMS"),("spec","LOCK SPECS","speclock","specunlock","LOCKSPECS")]):
            r=(28+i*184,311,176,25)
            cmd(name+"_on",r,title,on,state="settingDisabled CV_SVS_"+setting)
            cmd(name+"_off",r,{"pause":"UNPAUSE","lock":"UNLOCK TEAMS","spec":"UNLOCK SPECS"}[name],off,state="settingEnabled CV_SVS_"+setting)
    else:
        s+=button("question",(28,311,544,25),"ASK A QUESTION",go(page,"vote_question"),False,PUBLIC+" voteFlag CV_SVF_GENERIC")
    return end(s+back(page))

def map_page():
    s=wide_shell("vote_maps","VOTE / SELECT MAP OR CAMPAIGN","vote","uiScript parazitVoteMapsOpen")
    s=s.replace("onOpen { uiScript parazitVoteMapsOpen }","onOpen { uiScript parazitVoteMapsOpen }\n    onClose { uiScript parazitVoteMapsClose }",1)
    s+=label("mode",(28,62,544,23),"Select an entry from the current game mode.",INK,".26")
    s+=listbox("maplist",(28,88,544,238),"FEEDER_ALLMAPS")
    s+=button("vote",(28,346,172,26),"CALL VOTE","uiScript voteMap"+FINISH,True,PUBLIC+" voteFlag CV_SVF_MAP")
    s+=button("ref",(28,346,172,26),"CHANGE NOW","uiScript refMap"+FINISH,True,ADMIN)
    return end(s+back("vote_maps"))

def players_page():
    s=wide_shell("vote_players","VOTE / PLAYERS","vote","uiScript parazitVotePlayersOpen")
    s+=label("instruction",(28,63,544,22),"Select a connected player before choosing an action.",INK,".26")
    s+=listbox("playerlist",(28,88,260,239),"FEEDER_PLAYER_LIST")
    flags=[("kick","KICK","Kick","KICK",""),("mute","MUTE","Mute","MUTING","UI_SHOW_PLAYERNOTMUTED"),("unmute","UNMUTE","UnMute","MUTING","UI_SHOW_PLAYERMUTED"),("ref","MAKE REFEREE","Referee","REFEREE","UI_SHOW_PLAYERNOREFEREE"),("unref","REMOVE REFEREE","UnReferee","REFEREE","UI_SHOW_PLAYERREFEREE")]
    for i,(name,title,script,flag,vis) in enumerate(flags):
        extra=PUBLIC+" voteFlag CV_SVF_"+flag+(" ownerdrawFlag "+vis if vis else "")
        s+=button("public_"+name,(300,88+i*29,272,26),title,"uiScript vote"+script+FINISH,False,extra)
    admin=[("kick","KICK","refKick",ADMIN),("mute","MUTE","refMute",ADMIN),("unmute","UNMUTE","refUnMute",ADMIN),("axis","MOVE TO AXIS","refMakeAxis",ADMIN),("allies","MOVE TO ALLIES","refMakeAllied",ADMIN),("spec","MOVE TO SPECTATOR","refMakeSpec",ADMIN),("ref","MAKE REFEREE","refMakeReferee",ADMIN),("unref","REMOVE REFEREE","refUnReferee",ADMIN),("ban","BAN (RCON)","rconBan",RCON)]
    for i,(name,title,script,auth) in enumerate(admin):
        s+=button("admin_"+name,(300+(i%2)*137,88+(i//2)*29,135,26),title,"uiScript "+script+FINISH,False,auth)
    s+=button("warning",(437,204,135,26),"WARN",go("vote_players","vote_warn"),False,ADMIN)
    s+=button("ignore",(300,240,135,26),"IGNORE","uiScript ignorePlayer")
    s+=button("unignore",(437,240,135,26),"UNIGNORE","uiScript unIgnorePlayer")
    return end(s+back("vote_players"))

def text_page(page,title,parent,cvar,limit,action,guard):
    s=wide_shell(page,title,parent,'setEditFocus "entry"')
    if page=="vote_question":
        s=s.replace("onOpen { setEditFocus \"entry\" }", "onOpen { setEditFocus \"entry\" }\n    onEnter { uiScript voteGeneric ; uiScript closeingame }",1)
    s+=label("prompt",(28,76,544,27), "Write your question:" if page=="vote_question" else "Write the warning for the selected player:",INK,".31")
    s+=textfield("entry",(28,112,544,32),cvar,limit,75,guard)
    s+=button("submit",(28,346,172,26),"SEND",action+FINISH,True,guard)
    return end(s+back(page,parent))

def chat_page(page,title,cvar,private=False):
    # Compact overlay; the game remains visible around it.
    name=PREFIX+page
    action="exec privateSend" if private else "exec messageSend"
    focus="efleftSay:" if private else "efleft"
    cancel=f"close {name}"
    send=cancel+" ; "+action
    s=f'menuDef {{\n    name "{name}" visible 0 fullscreen 0 rect 80 282 480 156\n    focuscolor .72 .46 .14 1 disablecolor .45 .40 .30 1\n    onOpen {{ closeAllOtherMenus ; setEditFocus "{focus}" }}\n    onESC {{ {cancel} }}\n    onEnter {{ {send} }}\n'
    s+=picture("chat_canvas",(0,0,480,156),CANVAS)
    s+=picture("chat_paper",(10,9,460,138),PAPER)
    s+=label("title",(23,13,425,26),title,INK,".34")
    if private:
        s+=label("recipient_label",(22,42,88,21),"TO:",INK,".25")
        s+=textfield("efleftTo: ",(110,40,343,23),"cg_messageRcpt",36,36,f'onEsc {{ {cancel} }}')
    s+=label("message_label",(22,69,88,23),"MESSAGE:",INK,".25")
    s+=textfield(focus,(110,68,343,26),cvar,95 if private else 256,52,f'onEsc {{ {cancel} }}')
    s+=button("cancel",(23,110,210,27),"CANCEL",cancel)
    s+=button("send",(247,110,210,27),"SEND",send,True)
    return end(s)

def generate():
    pages=[match_page(False),match_page(True),map_page(),players_page(),
        text_page("vote_question","VOTE / ASK A QUESTION","vote_match","ui_voteGeneric",128,"uiScript voteGeneric",PUBLIC+" voteFlag CV_SVF_GENERIC"),
        text_page("vote_warn","REFEREE / WARNING","vote_players","ui_warnreason",127,"uiScript refWarning",ADMIN)]
    s=wide_shell("vote_disabled","VOTING UNAVAILABLE","main")
    s+=label("reason",(28,112,540,32),"Voting is disabled by the server.",INK,".34")
    pages.append(end(s+back("vote_disabled","main")))
    pages.extend([chat_page("chat","SEND MESSAGE","cg_messageText"),chat_page("private_chat","PRIVATE MESSAGE","cg_messageText",True),chat_page("admin_chat","ADMIN MESSAGE","cg_messageText")])
    return '// SPDX-License-Identifier: GPL-3.0-or-later\n// Generated original PARAZIT session sheets.\n#include "ui/menudef.h"\n\n'+"\n".join(pages)
if __name__=="__main__":
    p=argparse.ArgumentParser(); p.add_argument("--check",action="store_true"); a=p.parse_args()
    content=generate()
    if a.check:
        if OUT.read_text()!=content: raise SystemExit("Generated session menus are stale")
    else: OUT.write_text(content)
