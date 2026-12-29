#include <chrono>
#include <bgame/impl.h>
#include <bgame/chat_text.h>
#include <game/parazit_globals.h>
#include <game/parazit_ai_assistant.h>
#include <game/parazit_ai_assistant_rules.h>
#include <game/parazit_ai_chat_rules.h>
#include <game/parazit_ai_bridge.h>
#include <bgame/parazit_ai_hud.h>
#include <cgame/parazit_objective_rules.h>
extern vmCvar_t g_parazitAIAssistant;
extern vmCvar_t g_parazitAIOllama;
extern vmCvar_t g_parazitAIOllamaModel;
extern vmCvar_t g_parazitAIHud;
extern vmCvar_t g_parazitAIHudDuration;
extern vmCvar_t g_parazitAIHudFadeTime;
extern vmCvar_t g_parazitAIHudScale;
extern vmCvar_t g_parazitAIChat;
extern vmCvar_t g_parazitAILlamaPort;

namespace parazit { namespace assistant {
namespace {
struct ChatTurn { std::string user, assistant; };
struct ClientState {
    std::uint64_t connection=0, pending=0;
    std::chrono::steady_clock::time_point pendingStart{};
    int last=-1;
    Language language=Language::English;
    const ai::knowledge::Fact* fact=nullptr;
    Role role=Role::None;
    std::string pendingPrompt, pendingQuestion;
    bool pendingGeneral=false;
    std::array<ChatTurn,4> memory{};
    int memoryCount=0, memoryNext=0;
};
std::array<ClientState,MAX_CLIENTS> clients;
SelectionCache selectionCache;
struct ChatCacheEntry { std::string key,answer; std::uint32_t time=0; };
struct ChatCache {
    static constexpr std::size_t Capacity=32;
    static constexpr std::uint32_t TtlMs=900000;
    std::array<ChatCacheEntry,Capacity> entries{}; std::size_t next=0;
    std::string Get(const std::string& key,std::uint32_t now) const {
        for(const auto& e:entries) if(!e.key.empty()&&e.key==key&&now>=e.time&&now-e.time<TtlMs) return e.answer;
        return {};
    }
    void Put(const std::string& key,const std::string& answer,std::uint32_t now){
        if(key.empty()||answer.empty())return;
        for(auto& e:entries) if(e.key==key){e.answer=answer;e.time=now;return;}
        entries[next]={key,answer,now}; next=(next+1)%Capacity;
    }
    void Clear(){for(auto& e:entries) e=ChatCacheEntry{}; next=0;}
};
ChatCache chatCache;
std::uint64_t mapEpoch=0, connectionEpoch=0;
int mode=0, advertised=-1, globalLast=-1, healthyUntil=0, retryAt=0;
int lastPlayerActivity=-1000000;
int hudStart=-1;
std::string hudInfoAdvertised;
bool worker=false;
constexpr std::uint64_t BotChatTag=0xB07C0DE000000000ULL;
std::vector<BotReply> botReplies;
const char* routes[]={"ai","ask","aihelp","aicvar","aibind","aiconfig","aiobjective","aimap","aifunny"};
bool Collision(){for(auto name:routes) if(cmd::registry.find(name)!=cmd::registry.end()) return true; return false;}
bool Eligible(int slot) {
    return slot>=0 && slot<level.maxclients && slot<MAX_CLIENTS && g_entities[slot].inuse &&
        g_entities[slot].client && !(g_entities[slot].r.svFlags&SVF_BOT) &&
        g_entities[slot].client->pers.connected==CON_CONNECTED && !::parazit::isClientMuted(slot);
}
void State(int value){if(advertised!=value){advertised=value;trap_Cvar_Set("parazit_aiAssistant",value==2?"2":value==1?"1":"0");}}
void SyncHudInfo(bool force){
    char value[64];
    const int enabled=g_parazitAIHud.integer!=0?1:0;
    const int duration=ClampHudDuration(g_parazitAIHudDuration.integer);
    const int fade=ClampHudFade(g_parazitAIHudFadeTime.integer);
    const float rawScale=g_parazitAIHudScale.value;
    const int scale=ClampHudScaleMilli(static_cast<int>(rawScale*1000.f+(rawScale>=0.f?0.5f:-0.5f)));
    Com_sprintf(value,sizeof(value),"%d %d %d %d %d",enabled,duration,fade,hudStart,scale);
    if(force||hudInfoAdvertised!=value){hudInfoAdvertised=value;trap_Cvar_Set(HudInfoKey,value);}
}
void UpdateHudStart(){
    if(hudStart<0&&cvars::gameState.ivalue==GS_PLAYING){hudStart=level.time;G_Printf("[PARAZIT-AI] HUD_START time=%d duration=%d fade=%d\n",hudStart,ClampHudDuration(g_parazitAIHudDuration.integer),ClampHudFade(g_parazitAIHudFadeTime.integer));}
}
void Send(int slot,const std::string& answer){
    if(!Eligible(slot)||answer.empty())return;
    // Existing tchat transport, sent only to the requesting human. No fake player identity,
    // chat shortcuts, public broadcast, admin parsing, Omni-Bot hook or question log.
    trap_SendServerCommand(slot,ParazitChatCommand("tchat",prefix,answer," -1 0 -1").c_str());
    G_Printf("[PARAZIT-AI] ANSWER SLOT=%d TEXT=\"%s\"\n",slot,answer.c_str());
}
std::string MapName(){
    std::string map=level.rawmapname;
    for(char& c:map)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'))c='_';
    return map;
}
std::string MapAnswer(Language lang,const std::string& question){
    const auto lower=Lower(question);
    if(const auto* fact=FindMap(lower)) return ai::knowledge::Answer(fact->topic,fact->key,lang);
    std::string map=MapName();
    const auto* current=ai::knowledge::Find(Topic::Map,Lower(map));
    if(current) return ai::knowledge::Answer(current->topic,current->key,lang);
    return Local(lang,{{"Current map: ","Harta curenta: ","Jelenlegi palya: ","Aktualna mapa: "}})+map+
        Local(lang,{{". Ask !aiobjective for live progress or !aimap <map>.",". Cere !aiobjective pentru progres sau !aimap <harta>.",". Progres: !aiobjective vagy !aimap <terkep>.",". Postep: !aiobjective lub !aimap <mapa>."}});
}
std::string MapObjectives(Language lang){
    const auto* fact=ai::knowledge::Find(Topic::Map,Lower(MapName()));
    return fact?ai::knowledge::Answer(fact->topic,fact->key,lang):std::string();
}
std::string Objective(int slot,Language lang){
    const int team=g_entities[slot].client->sess.sessionTeam;
    if(team!=TEAM_AXIS&&team!=TEAM_ALLIES)return Local(lang,{{"Join a team to see your own team's objectives.","Intra intr-o echipa pentru obiectivele ei.","Lepj be egy csapatba a celokhoz.","Dolacz do druzyny, aby zobaczyc jej cele."}});
    char info[MAX_STRING_CHARS],status[MAX_STRING_CHARS];
    trap_GetConfigstring(CS_MULTI_INFO,info,sizeof(info));trap_GetConfigstring(CS_MULTI_OBJECTIVE,status,sizeof(status));
    const int count=ParazitObjectiveCount(Info_ValueForKey(info,"numobjectives"),MAX_OBJECTIVES); int known=0,complete=0;
    for(int i=1;i<=count;++i){char key[4];Com_sprintf(key,sizeof(key),"%c%d",team==TEAM_AXIS?'x':'a',i);auto value=ParazitParseObjectiveState(Info_ValueForKey(status,key));if(value!=ParazitObjectiveState::Unknown)++known;if(value==ParazitObjectiveState::Complete)++complete;}
    const std::string guide=MapObjectives(lang);
    if(!known)return Local(lang,{{"This map does not report verified objective progress. Check the command map.","Harta nu raporteaza progres verificat. Consulta harta tactica.","A palya nem jelent ellenorzott celallapotot. Nezd a taktikai terkepet.","Mapa nie zglasza sprawdzonego postepu celow. Sprawdz mape taktyczna."}})+(guide.empty()?std::string():" "+guide);
    return Local(lang,{{"Your team's completed objectives: ","Obiective finalizate de echipa ta: ","Csapatod teljesitett celjai: ","Ukonczone cele twojej druzyny: "}})+std::to_string(complete)+"/"+std::to_string(count)+". "+Local(lang,{{"Check command map for details.","Consulta harta tactica pentru detalii.","Reszletek a taktikai terkepen.","Szczegoly na mapie taktycznej."}})+(guide.empty()?std::string():" "+guide);
}
// Fast Response Engine: explicit recall questions are answered directly from the
// player's own bounded memory without spending an LLM inference.
std::string MemoryRecallAnswer(Language lang,const std::string& question,const ClientState& c){
    if(!c.memoryCount||!AsksMemoryRecall(Lower(question)))return {};
    const int idx=(c.memoryNext-1+static_cast<int>(c.memory.size()))%static_cast<int>(c.memory.size());
    const std::string remembered=ExtractRememberedWord(c.memory[idx].user);
    if(remembered.empty())return {};
    return Local(lang,{{"I remember: ","Imi amintesc: ","Emlkszem: ","Pamietam: "}})+remembered+".";
}
}
void AddMemory(ClientState& c,const std::string& user,const std::string& answer){
    if(user.empty()||answer.empty())return;
    c.memory[c.memoryNext]={user.substr(0,110),answer.substr(0,110)};
    c.memoryNext=(c.memoryNext+1)%static_cast<int>(c.memory.size());
    if(c.memoryCount<static_cast<int>(c.memory.size()))++c.memoryCount;
}
std::string OfflineGeneral(Language lang,const std::string& question,int slot){
    const auto fallback=ChatFallback(lang,question,static_cast<std::uint32_t>(slot));
    return fallback.empty()?Unknown(lang):fallback;
}
void ResetClient(int slot){if(slot>=0&&slot<MAX_CLIENTS){clients[slot]=ClientState{};clients[slot].connection=++connectionEpoch;}}
void Init(){
    StopBridge(); ++mapEpoch; botReplies.clear();
    for(int i=0;i<MAX_CLIENTS;++i){
        auto& c=clients[i]; c.pending=0; c.last=-1; c.fact=nullptr; c.role=Role::None;
        c.pendingPrompt.clear(); c.pendingQuestion.clear(); c.pendingGeneral=false;
        // Individual conversation memory survives map changes and clears on disconnect.
    }
    selectionCache.Clear(); chatCache.Clear();
    lastPlayerActivity=-1000000;
    mode=g_parazitAIAssistant.integer; if(mode<0||mode>2)mode=0;
    std::string ollamaModel;
    if(g_parazitAIOllama.integer&&g_parazitAIOllamaModel.string[0])
        ollamaModel=g_parazitAIOllamaModel.string;
    worker=mode==2&&StartBridge(ollamaModel,g_parazitAILlamaPort.integer); advertised=-1; globalLast=-1; healthyUntil=retryAt=0; State(0);
    hudStart=-1; UpdateHudStart();
    SyncHudInfo(true);
    if(mode==2) G_Printf("PARAZIT AI: mode=2 worker=%d ollama_fallback=%d\n",worker?1:0,ollamaModel.empty()?0:1);
}
void Shutdown(){State(0);SyncHudInfo(false);StopBridge();worker=false;mode=0;selectionCache.Clear();chatCache.Clear();botReplies.clear();for(int i=0;i<MAX_CLIENTS;++i)ResetClient(i);}
void Frame(){
    UpdateHudStart(); SyncHudInfo(false);
    if(!mode){State(0);return;}
    const bool collision=Collision();
    if(worker)for(auto& r:PollBridge()){
        if((r.connection&0xFF00000000000000ULL)==BotChatTag){
            if(r.ok&&!r.choice.empty()&&r.slot>=0&&r.slot<MAX_CLIENTS)botReplies.push_back({r.slot,r.choice});
            continue;
        }
        if(r.slot<0||r.slot>=MAX_CLIENTS||r.map!=mapEpoch)continue;
        auto& c=clients[r.slot];if(c.connection!=r.connection||c.pending!=r.id)continue;
        const long long elapsedMs=c.pendingStart.time_since_epoch().count()
            ? std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-c.pendingStart).count() : 0;
        G_Printf("[PARAZIT-AI-PERF] slot=%d ok=%d selection=%d total_ms=%lld\n",r.slot,r.ok?1:0,r.selectionOnly?1:0,elapsedMs);
        c.pending=0;
        if(collision||!Eligible(r.slot)){c.pendingPrompt.clear();c.pendingQuestion.clear();c.pendingGeneral=false;continue;}
        if(r.selectionOnly){
            const std::string prompt=c.pendingPrompt; c.pendingPrompt.clear(); c.pendingGeneral=false;
            const bool valid=r.ok&&IsRoleId(r.choice)&&SelectedRole(r.choice)!=Role::None;
            if(valid){healthyUntil=level.time+60000;c.role=SelectedRole(r.choice);selectionCache.Put(prompt,r.choice[0],static_cast<std::uint32_t>(level.time));Send(r.slot,RoleAnswer(c.role,c.language));}
            else{healthyUntil=0;retryAt=level.time+30000;Send(r.slot,Unknown(c.language));}
        }else{
            const std::string question=c.pendingQuestion; c.pendingQuestion.clear(); c.pendingPrompt.clear(); c.pendingGeneral=false;
            if(r.ok&&!r.choice.empty()){
                healthyUntil=level.time+60000; AddMemory(c,question,r.choice); chatCache.Put(ChatCacheKey(question,c.language),r.choice,static_cast<std::uint32_t>(level.time)); Send(r.slot,r.choice);
            }else{
                healthyUntil=0; retryAt=level.time+5000; Send(r.slot,OfflineGeneral(c.language,question,r.slot));
            }
        }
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
    if(q.route==Route::Map||(q.route==Route::Ask&&(Word(s,"map")||Word(s,"harta")||Word(s,"terkep")||Word(s,"mapa")))){
        if(q.route==Route::Map) { Send(slot,MapAnswer(q.language,q.text)); return true; }
        if(const auto* fact=FindFact(q)){c.fact=fact;c.role=Role::None;Send(slot,ai::knowledge::Answer(fact->topic,fact->key,q.language));return true;}
        if(const auto* map=FindMap(s)){c.fact=map;c.role=Role::None;Send(slot,ai::knowledge::Answer(map->topic,map->key,q.language));return true;}
        Send(slot,MapAnswer(q.language,q.text));return true;
    }
    if(q.route==Route::Objective||(q.route==Route::Ask&&(Word(s,"objective")||Word(s,"obiectiv")||Word(s,"celok")))){Send(slot,Objective(slot,q.language));return true;}
    if(q.route==Route::Funny){
        if(const auto* fact=FindFact(q)){c.fact=fact;c.role=Role::None;Send(slot,ai::knowledge::Answer(fact->topic,fact->key,q.language));return true;}
        Send(slot,Local(q.language,{{"Funny Bot reactions, messages and sounds depend on server configuration. Ask !aicvar g_parazitFunnyBots or !aifunny <command>.","Reactiile si sunetele Funny Bot depind de server. Intreaba !aicvar g_parazitFunnyBots sau !aifunny <comanda>.","A Funny Bot reakciok a szerver beallitasaitol fuggenek. !aicvar g_parazitFunnyBots vagy !aifunny <parancs>.","Reakcje Funny Bot zaleza od serwera. !aicvar g_parazitFunnyBots lub !aifunny <komenda>."}}));return true;
    }
    if(const auto* fact=FindFact(q)){c.fact=fact;c.role=Role::None;Send(slot,ai::knowledge::Answer(fact->topic,fact->key,q.language));return true;}
    if(q.route==Route::Ask){
        bool calculated=false;
        const auto calc=CalculateAnswer(q.text,q.language,calculated);
        if(calculated){Send(slot,calc);return true;}
        if(const auto* map=FindMap(s)){c.fact=map;c.role=Role::None;Send(slot,ai::knowledge::Answer(map->topic,map->key,q.language));return true;}
        if(auto role=DetectRole(s);role!=Role::None){c.role=role;c.fact=nullptr;Send(slot,RoleAnswer(role,q.language));return true;}
        if(s=="again"||s=="repeta"||s=="repeat"||s=="ismetel"||s=="powtorz"||
           (c.fact&&(Word(s,"disable")||Word(s,"off")||Word(s,"opresc")||Word(s,"dezactivez")||Word(s,"kikapcsol")||Word(s,"wylaczyc")))){
            if(c.fact){Send(slot,ai::knowledge::Answer(c.fact->topic,c.fact->key,q.language));return true;}
            if(c.role!=Role::None){Send(slot,RoleAnswer(c.role,q.language));return true;}
        }
        if(const auto remembered=MemoryRecallAnswer(q.language,q.text,c);!remembered.empty()){c.role=Role::None;c.fact=nullptr;Send(slot,remembered);return true;}
        if(worker&&NeedsClassSelection(s)){
            const std::string prompt=SelectionPrompt(q.text);
            const std::string cacheKey=Lower(prompt);
            const char cached=selectionCache.Get(cacheKey,static_cast<std::uint32_t>(level.time));
            if(cached){const auto role=SelectedRole(std::string(1,cached));if(role!=Role::None){healthyUntil=level.time+60000;c.role=role;c.fact=nullptr;Send(slot,RoleAnswer(role,q.language));return true;}}
            if(level.time>=retryAt){
                lastPlayerActivity=level.time;
                const auto id=SubmitSelection(mapEpoch,slot,c.connection,prompt);
                if(id){
                    c.pending=id; c.pendingPrompt=cacheKey; c.pendingGeneral=false; c.pendingStart=std::chrono::steady_clock::now();
                    Send(slot,Local(q.language,{{"Checking verified class help...","Verific ajutorul despre clase...","Osztalyinformacio ellenorzese...","Sprawdzam informacje o klasach..."}}));
                    return true;
                }
            }
        }
        if(worker&&g_parazitAIChat.integer){
            const std::string cacheKey=ChatCacheKey(q.text,q.language);
            const std::string cached=chatCache.Get(cacheKey,static_cast<std::uint32_t>(level.time));
            if(!cached.empty()){healthyUntil=level.time+60000;c.role=Role::None;c.fact=nullptr;AddMemory(c,q.text,cached);Send(slot,cached);return true;}
            std::string history[4]; int historyCount=0;
            for(int i=0;i<c.memoryCount;++i){
                const int idx=(c.memoryNext-c.memoryCount+i+16)%4;
                history[historyCount++]="User: "+c.memory[idx].user+"\nAssistant: "+c.memory[idx].assistant;
            }
            const std::string prompt=BuildGeneralPrompt(q.text,q.language,slot,history,historyCount);
            lastPlayerActivity=level.time;
            const auto id=SubmitGeneral(mapEpoch,slot,c.connection,prompt);
            if(id){
                c.pending=id; c.pendingGeneral=true; c.pendingQuestion=q.text; c.pendingPrompt.clear(); c.pendingStart=std::chrono::steady_clock::now();
                Send(slot,Local(q.language,{{"Thinking...","Gandesc...","Gondolkodom...","Mysle..."}}));
                return true;
            }
        }
        Send(slot,OfflineGeneral(q.language,q.text,slot));return true;
    }
    Send(slot,Unknown(q.language));return true;
}
bool PlayerRecentlyActive(int windowMs){
    for(const auto& c:clients) if(c.pending) return true;
    return windowMs>0&&lastPlayerActivity>=0&&level.time>=lastPlayerActivity&&level.time-lastPlayerActivity<windowMs;
}
bool SubmitBotChat(int slot,const std::string& prompt){
    if(!worker||mode!=2||slot<0||slot>=MAX_CLIENTS)return false;
    // Smart queue management: never spend worker time on ambient bot chat while
    // a real player's question is pending.
    for(const auto& c:clients) if(c.pending) return false;
    const std::uint64_t tag=BotChatTag|static_cast<std::uint64_t>(slot&0xFF);
    const auto id=SubmitAmbient(mapEpoch,slot,tag,prompt);
    return id!=0;
}
std::vector<BotReply> PollBotChat(){
    std::vector<BotReply> out;
    out.swap(botReplies);
    return out;
}
} }
