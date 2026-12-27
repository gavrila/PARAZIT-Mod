#include <bgame/impl.h>
#include <bgame/chat_text.h>
#include <game/parazit_globals.h>
#include <game/parazit_ai_assistant.h>
#include <game/parazit_ai_assistant_rules.h>
#include <game/parazit_ai_bridge.h>
#include <cgame/parazit_objective_rules.h>
extern vmCvar_t g_parazitAIAssistant;

namespace parazit { namespace assistant {
namespace {
struct ClientState {
    std::uint64_t connection=0, pending=0;
    int last=-1;
    Language language=Language::English;
    const ai::knowledge::Fact* fact=nullptr;
    Role role=Role::None;
};
std::array<ClientState,MAX_CLIENTS> clients;
std::uint64_t mapEpoch=0, connectionEpoch=0;
int mode=0, advertised=-1, globalLast=-1, healthyUntil=0, retryAt=0;
bool worker=false;
const char* routes[]={"ai","ask","aihelp","aicvar","aibind","aiconfig","aiobjective","aimap","aifunny"};
bool Collision(){for(auto name:routes) if(cmd::registry.find(name)!=cmd::registry.end()) return true; return false;}
bool Eligible(int slot) {
    return slot>=0 && slot<level.maxclients && slot<MAX_CLIENTS && g_entities[slot].inuse &&
        g_entities[slot].client && !(g_entities[slot].r.svFlags&SVF_BOT) &&
        g_entities[slot].client->pers.connected==CON_CONNECTED && !::parazit::isClientMuted(slot);
}
void State(int value){if(advertised!=value){advertised=value;trap_Cvar_Set("parazit_aiAssistant",value==2?"2":value==1?"1":"0");}}
void Send(int slot,const std::string& answer){
    if(!Eligible(slot)||answer.empty())return;
    // Existing tchat transport, sent only to the requesting human. No fake player identity,
    // chat shortcuts, public broadcast, admin parsing, Omni-Bot hook or question log.
    trap_SendServerCommand(slot,ParazitChatCommand("tchat",prefix,answer," -1 0 -1").c_str());
}
std::string MapAnswer(Language lang){
    std::string map=level.rawmapname;
    for(char& c:map)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))c='_';
    return Local(lang,{{"Current map: ","Harta curenta: ","Jelenlegi palya: ","Aktualna mapa: "}})+map;
}
std::string Objective(int slot,Language lang){
    const int team=g_entities[slot].client->sess.sessionTeam;
    if(team!=TEAM_AXIS&&team!=TEAM_ALLIES)return Local(lang,{{"Join a team to see your own team's objectives.","Intra intr-o echipa pentru obiectivele ei.","Lepj be egy csapatba a celokhoz.","Dolacz do druzyny, aby zobaczyc jej cele."}});
    char info[MAX_STRING_CHARS],status[MAX_STRING_CHARS];
    trap_GetConfigstring(CS_MULTI_INFO,info,sizeof(info));trap_GetConfigstring(CS_MULTI_OBJECTIVE,status,sizeof(status));
    const int count=ParazitObjectiveCount(Info_ValueForKey(info,"numobjectives"),MAX_OBJECTIVES); int known=0,complete=0;
    for(int i=1;i<=count;++i){char key[4];Com_sprintf(key,sizeof(key),"%c%d",team==TEAM_AXIS?'x':'a',i);auto value=ParazitParseObjectiveState(Info_ValueForKey(status,key));if(value!=ParazitObjectiveState::Unknown)++known;if(value==ParazitObjectiveState::Complete)++complete;}
    if(!known)return Local(lang,{{"This map does not report verified objective progress. Check the command map.","Harta nu raporteaza progres verificat. Consulta harta tactica.","A palya nem jelent ellenorzott celallapotot. Nezd a taktikai terkepet.","Mapa nie zglasza sprawdzonego postepu celow. Sprawdz mape taktyczna."}});
    return Local(lang,{{"Your team's completed objectives: ","Obiective finalizate de echipa ta: ","Csapatod teljesitett celjai: ","Ukonczone cele twojej druzyny: "}})+std::to_string(complete)+"/"+std::to_string(count)+". "+Local(lang,{{"Check command map for details.","Consulta harta tactica pentru detalii.","Reszletek a taktikai terkepen.","Szczegoly na mapie taktycznej."}});
}
}
void ResetClient(int slot){if(slot>=0&&slot<MAX_CLIENTS){clients[slot]=ClientState{};clients[slot].connection=++connectionEpoch;}}
void Init(){
    StopBridge(); ++mapEpoch; for(int i=0;i<MAX_CLIENTS;++i)ResetClient(i);
    mode=g_parazitAIAssistant.integer; if(mode<0||mode>2)mode=0;
    worker=mode==2&&StartBridge(); advertised=-1; globalLast=-1; healthyUntil=retryAt=0; State(0);
}
void Shutdown(){State(0);StopBridge();worker=false;mode=0;for(int i=0;i<MAX_CLIENTS;++i)ResetClient(i);}
void Frame(){
    if(!mode){State(0);return;}
    const bool collision=Collision();
    if(worker)for(auto& r:PollBridge()){
        if(r.slot<0||r.slot>=MAX_CLIENTS||r.map!=mapEpoch)continue;
        auto& c=clients[r.slot];if(c.connection!=r.connection||c.pending!=r.id)continue;
        c.pending=0; if(collision||!Eligible(r.slot))continue;
        const bool valid=r.ok&&r.choice.size()==1&&r.choice[0]>='A'&&r.choice[0]<='F';
        if(valid){healthyUntil=level.time+60000;c.role=SelectedRole(r.choice);Send(r.slot,RoleAnswer(c.role,c.language));}
        else{healthyUntil=0;retryAt=level.time+30000;Send(r.slot,Unknown(c.language));}
    }
    State(collision?0:worker&&healthyUntil>level.time?2:1);
}
bool HandleChat(int slot,const char* text){
    if(!mode||!text||slot<0||slot>=MAX_CLIENTS||Collision())return false;
    auto& c=clients[slot];const auto q=Parse(text,c.language);if(q.route==Route::None)return false;
    // Recognized private routes are consumed even on rate-limit, never forwarded to chat/admin.
    if(!Eligible(slot))return true;
    if((c.last>=0&&level.time>=c.last&&level.time-c.last<2000)||(globalLast>=0&&level.time>=globalLast&&level.time-globalLast<160))return true;
    c.last=globalLast=level.time;
    if(c.pending){Send(slot,Local(c.language,{{"Your previous AI question is pending.","Intrebarea anterioara este in asteptare.","Az elozo kerdes feldolgozas alatt.","Poprzednie pytanie jest w toku."}}));return true;}
    c.language=q.language;const auto s=Lower(q.text);
    if(q.route==Route::Help||(q.route==Route::Ask&&s.empty())){Send(slot,Help(q.language));return true;}
    if(q.route==Route::Map||(q.route==Route::Ask&&(Word(s,"map")||Word(s,"harta")))){Send(slot,MapAnswer(q.language));return true;}
    if(q.route==Route::Objective||(q.route==Route::Ask&&(Word(s,"objective")||Word(s,"obiectiv")))){Send(slot,Objective(slot,q.language));return true;}
    if(q.route==Route::Funny){Send(slot,Local(q.language,{{"Funny Bot reactions, messages and sounds depend on server configuration. Ask !aicvar g_parazitFunnyBots.","Reactiile si sunetele Funny Bot depind de server. Intreaba !aicvar g_parazitFunnyBots.","A Funny Bot reakciok a szerver beallitasaitol fuggenek. !aicvar g_parazitFunnyBots.","Reakcje Funny Bot zaleza od serwera. !aicvar g_parazitFunnyBots."}}));return true;}
    if(const auto* fact=FindFact(q)){c.fact=fact;c.role=Role::None;Send(slot,ai::knowledge::Answer(fact->topic,fact->key,q.language));return true;}
    if(q.route==Route::Ask){
        if(auto role=DetectRole(s);role!=Role::None){c.role=role;c.fact=nullptr;Send(slot,RoleAnswer(role,q.language));return true;}
        if(s=="again"||s=="repeta"||s=="repeat"||s=="ismetel"||s=="powtorz"||
           (c.fact&&(Word(s,"disable")||Word(s,"off")||Word(s,"opresc")||Word(s,"dezactivez")||Word(s,"kikapcsol")||Word(s,"wylaczyc")))){
            if(c.fact){Send(slot,ai::knowledge::Answer(c.fact->topic,c.fact->key,q.language));return true;}
            if(c.role!=Role::None){Send(slot,RoleAnswer(c.role,q.language));return true;}
        }
        if(worker&&level.time>=retryAt&&NeedsClassSelection(s)){
            c.pending=SubmitSelection(mapEpoch,slot,c.connection,SelectionPrompt(q.text));
            if(c.pending){Send(slot,Local(q.language,{{"Checking verified class help...","Verific ajutorul despre clase...","Osztalyinformacio ellenorzese...","Sprawdzam informacje o klasach..."}}));return true;}
        }
    }
    Send(slot,Unknown(q.language));return true;
}
} }
