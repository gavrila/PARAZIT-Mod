#include <chrono>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>
#include <bgame/impl.h>
#include <bgame/chat_text.h>
#include <game/parazit_globals.h>
#include <game/parazit_ai_assistant.h>
#include <game/parazit_ai_420_content.h>
#include <game/parazit_ai_assistant_rules.h>
#include <game/parazit_ai_chat_rules.h>
#include <game/parazit_ai_commands.h>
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
extern vmCvar_t g_parazitAILanguageDetection;
extern vmCvar_t g_parazitAILanguageFallback;
extern vmCvar_t g_parazitAILanguageMemory;
extern vmCvar_t g_parazitAIProfanityMode;
extern vmCvar_t g_parazitAIProfanityChance;
extern vmCvar_t g_parazitAIProfanityScope;
extern vmCvar_t g_parazitAIProfanityLevel;
extern vmCvar_t g_parazitAIFullWords;
extern vmCvar_t g_parazitAIAntiRepeat;
extern vmCvar_t g_parazitAIAntiRepeatHistory;
extern void G_ParazitAI420NoteLanguage(int slot, int languageIndex, bool explicitChoice);
extern vmCvar_t g_parazitAIStyle;
extern vmCvar_t g_parazitAILoadProtection;
extern vmCvar_t g_parazitAIInstantAnswers;
extern vmCvar_t g_timelimit;

namespace parazit { namespace assistant {
namespace {
using namespace parazit::ai;
struct ChatTurn { std::string user, assistant; };
struct ClientState {
    std::uint64_t connection=0, pending=0;
    std::chrono::steady_clock::time_point pendingStart{};
    int last=-1;
    Language language=Language::English;
    bool hasLanguageMemory=false;
    const ai::knowledge::Fact* fact=nullptr;
    Role role=Role::None;
    std::string pendingPrompt, pendingQuestion;
    std::string pendingCacheKey;
    Language pendingLanguage=Language::English;
    int pendingStyle=0;
    int pendingTier=0;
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
const char* routes[]={"ai","ask","aihelp","aicvar","aibind","aiconfig","aiobjective","aimap","aifunny",
    "aijoke","airoast","aistats","airank","aitactic","aistory","aibot","aimatch","aiabout"};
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
    return LocalWide(lang,{{
        "Current map: ","Harta curenta: ","Jelenlegi palya: ","Aktualna mapa: ",
        "Aktuelle Karte: ","Carte actuelle: ","Mappa attuale: ","Mapa actual: "}})+map+
        LocalWide(lang,{{
        ". Ask !aiobjective for live progress or !aimap <map>.",
        ". Cere !aiobjective pentru progres sau !aimap <harta>.",
        ". Progres: !aiobjective vagy !aimap <terkep>.",
        ". Postep: !aiobjective lub !aimap <mapa>.",
        ". Fortschritt: !aiobjective oder !aimap <karte>.",
        ". Progression: !aiobjective ou !aimap <carte>.",
        ". Progressi: !aiobjective o !aimap <mappa>.",
        ". Progreso: !aiobjective o !aimap <mapa>."}});
}
std::string MapObjectives(Language lang){
    const auto* fact=ai::knowledge::Find(Topic::Map,Lower(MapName()));
    return fact?ai::knowledge::Answer(fact->topic,fact->key,lang):std::string();
}
std::string Objective(int slot,Language lang){
    const int team=g_entities[slot].client->sess.sessionTeam;
    if(team!=TEAM_AXIS&&team!=TEAM_ALLIES)return LocalWide(lang,{{
        "Join a team to see your own team's objectives.","Intra intr-o echipa pentru obiectivele ei.","Lepj be egy csapatba a celokhoz.","Dolacz do druzyny, aby zobaczyc jej cele.",
        "Tritt einem Team bei, um die Ziele zu sehen.","Rejoins une equipe pour voir ses objectifs.","Entra in una squadra per vedere gli obiettivi.","Unete a un equipo para ver sus objetivos."}});
    char info[MAX_STRING_CHARS],status[MAX_STRING_CHARS];
    trap_GetConfigstring(CS_MULTI_INFO,info,sizeof(info));trap_GetConfigstring(CS_MULTI_OBJECTIVE,status,sizeof(status));
    const int count=ParazitObjectiveCount(Info_ValueForKey(info,"numobjectives"),MAX_OBJECTIVES); int known=0,complete=0;
    for(int i=1;i<=count;++i){char key[4];Com_sprintf(key,sizeof(key),"%c%d",team==TEAM_AXIS?'x':'a',i);auto value=ParazitParseObjectiveState(Info_ValueForKey(status,key));if(value!=ParazitObjectiveState::Unknown)++known;if(value==ParazitObjectiveState::Complete)++complete;}
    const std::string guide=MapObjectives(lang);
    if(!known)return LocalWide(lang,{{
        "This map does not report verified objective progress. Check the command map.","Harta nu raporteaza progres verificat. Consulta harta tactica.","A palya nem jelent ellenorzott celallapotot. Nezd a taktikai terkepet.","Mapa nie zglasza sprawdzonego postepu celow. Sprawdz mape taktyczna.",
        "Diese Karte meldet keinen geprueften Zielfortschritt. Pruefe die Lagekarte.","Cette carte ne signale aucun progres verifie. Consulte la carte.","Questa mappa non riporta progressi verificati. Controlla la mappa.","Este mapa no informa progreso verificado. Revisa el mapa."}})+(guide.empty()?std::string():" "+guide);
    return LocalWide(lang,{{
        "Your team's completed objectives: ","Obiective finalizate de echipa ta: ","Csapatod teljesitett celjai: ","Ukonczone cele twojej druzyny: ",
        "Abgeschlossene Ziele deines Teams: ","Objectifs termines de ton equipe: ","Obiettivi completati della tua squadra: ","Objetivos completados de tu equipo: "}})+std::to_string(complete)+"/"+std::to_string(count)+". "+LocalWide(lang,{{
        "Check command map for details.","Consulta harta tactica pentru detalii.","Reszletek a taktikai terkepen.","Szczegoly na mapie taktycznej.",
        "Details auf der Lagekarte.","Details sur la carte tactique.","Dettagli sulla mappa tattica.","Detalles en el mapa tactico."}})+(guide.empty()?std::string():" "+guide);
}
// Fast Response Engine: explicit recall questions are answered directly from the
// player's own bounded memory without spending an LLM inference.
std::string MemoryRecallAnswer(Language lang,const std::string& question,const ClientState& c){
    if(!c.memoryCount||!AsksMemoryRecall(Lower(question)))return {};
    const int idx=(c.memoryNext-1+static_cast<int>(c.memory.size()))%static_cast<int>(c.memory.size());
    const std::string remembered=ExtractRememberedWord(c.memory[idx].user);
    if(remembered.empty())return {};
    return LocalWide(lang,{{
        "I remember: ","Imi amintesc: ","Emlkszem: ","Pamietam: ",
        "Ich erinnere mich: ","Je me souviens: ","Ricordo: ","Recuerdo: "}})+remembered+".";
}
Language FallbackLanguage() {
    const int value = g_parazitAILanguageFallback.integer;
    if (value >= 1 && value <= static_cast<int>(Language::Count)) return static_cast<Language>(value - 1);
    return Language::English;
}
std::uint32_t Roll(int slot, std::uint32_t salt) {
    std::uint32_t x = static_cast<std::uint32_t>(level.time) * 2654435761u ^
        (static_cast<std::uint32_t>(slot + 1) * 40503u) ^ (salt * 2246822519u);
    x ^= x >> 15; x *= 2246822519u; x ^= x >> 13;
    return x ? x : 1u;
}
int CurrentStyle() { return ClampStyle(g_parazitAIStyle.integer); }
ProfanityTier TierFor(int slot, int scopeBit, std::uint32_t salt) {
    return PickScopedProfanity(g_parazitAIProfanityMode.integer, g_parazitAIProfanityChance.integer,
        g_parazitAIProfanityScope.integer, scopeBit, Roll(slot, salt), Roll(slot, salt + 17));
}
int Level420For(int slot, int scopeBit, std::uint32_t salt) {
    if (g_parazitAIProfanityLevel.integer < 0 || !g_parazitAIFullWords.integer) return -1;
    if (!parazit::ai::ScopeEnabled(g_parazitAIProfanityScope.integer, scopeBit)) return 0;
    const int chance = parazit::ai::ClampProfanityChance(g_parazitAIProfanityChance.integer);
    if (chance <= 0) return 0;
    if (chance < 100 && static_cast<int>(Roll(slot, salt) % 100u) >= chance) return 0;
    return parazit::ai420::ResolveLevel(g_parazitAIProfanityLevel.integer, g_parazitAIProfanityMode.integer);
}
std::string Decorated(int slot, Language lang, const std::string& answer, int scopeBit, int style,
                      ProfanityTier tier, std::uint32_t salt, bool useStyle) {
    std::string out = answer;
    if (useStyle && style != 0) out = ApplyStyle(out, style, lang);
    const int level420 = Level420For(slot, scopeBit, salt + 5);
    if (level420 >= 0) {
        if (level420 > 0) out = parazit::ai420::ApplyProfanity420(out, static_cast<parazit::ai420::Lang>(lang),
            level420, Roll(slot, salt + 33));
        return out;
    }
    if (tier != ProfanityTier::Clean) out = ApplyProfanity(out, lang, tier, Roll(slot, salt + 33));
    return out;
}
std::string StripColorCodes(const char* input) {
    std::string out;
    if (!input) return out;
    for (const char* p = input; *p; ++p) {
        if (*p == '^' && p[1] >= '0' && p[1] <= '9') { ++p; continue; }
        out += *p;
    }
    return out;
}
PlayerFacts PlayerFactsFor(int slot) {
    PlayerFacts f;
    if (slot < 0 || slot >= level.maxclients || slot >= MAX_CLIENTS) return f;
    auto* cl = g_entities[slot].client;
    if (!cl || cl->pers.connected != CON_CONNECTED) return f;
    f.valid = true;
    f.kills = cl->sess.kills;
    f.deaths = cl->sess.deaths;
    f.score = cl->ps.persistant[PERS_SCORE];
    f.rank = cl->sess.rank;
    for (int i = 0; i < SK_NUM_SKILLS; ++i)
        f.skillPoints += static_cast<int>(cl->sess.skillpoints[i]);
    return f;
}
MatchFacts GatherMatch(int slot) {
    MatchFacts m;
    m.map = MapName();
    m.elapsedSeconds = (level.time - level.startTime) / 1000;
    if (m.elapsedSeconds < 0) m.elapsedSeconds = 0;
    const int limitSeconds = g_timelimit.integer * 60;
    if (limitSeconds > 0) m.timeLeftSeconds = limitSeconds > m.elapsedSeconds ? limitSeconds - m.elapsedSeconds : 0;
    m.alliesScore = level.teamScores[TEAM_ALLIES];
    m.axisScore = level.teamScores[TEAM_AXIS];
    for (int i = 0; i < level.numConnectedClients; ++i) {
        const int clientSlot = level.sortedClients[i];
        if (clientSlot < 0 || clientSlot >= level.maxclients || clientSlot >= MAX_CLIENTS) continue;
        if (g_entities[clientSlot].r.svFlags & SVF_BOT) ++m.bots; else ++m.humans;
    }
    if (slot >= 0 && slot < level.maxclients && g_entities[slot].client) {
        const int team = g_entities[slot].client->sess.sessionTeam;
        if (team == TEAM_AXIS || team == TEAM_ALLIES) {
            char info[MAX_STRING_CHARS] = {}, status[MAX_STRING_CHARS] = {};
            trap_GetConfigstring(CS_MULTI_INFO, info, sizeof(info));
            trap_GetConfigstring(CS_MULTI_OBJECTIVE, status, sizeof(status));
            const int count = ParazitObjectiveCount(Info_ValueForKey(info, "numobjectives"), MAX_OBJECTIVES);
            int known = 0, complete = 0;
            for (int i = 1; i <= count; ++i) {
                char key[4];
                Com_sprintf(key, sizeof(key), "%c%d", team == TEAM_AXIS ? 'x' : 'a', i);
                const auto state = ParazitParseObjectiveState(Info_ValueForKey(status, key));
                if (state != ParazitObjectiveState::Unknown) ++known;
                if (state == ParazitObjectiveState::Complete) ++complete;
            }
            m.objectivesTotal = count;
            m.objectivesComplete = complete;
            m.objectivesKnown = known > 0;
        }
    }
    return m;
}
int FindBotForAnswer(const std::string& question) {
    const auto lower = Lower(question);
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i) {
        if (!(g_entities[i].r.svFlags & SVF_BOT) || !g_entities[i].client) continue;
        const std::string name = Lower(StripColorCodes(g_entities[i].client->pers.netname));
        if (name.size() >= 3 && lower.find(name) != std::string::npos) return i;
    }
    int bots[MAX_CLIENTS]; int count = 0;
    for (int i = 0; i < level.maxclients && i < MAX_CLIENTS; ++i)
        if ((g_entities[i].r.svFlags & SVF_BOT) && g_entities[i].client) bots[count++] = i;
    if (!count) return -1;
    return bots[Roll(level.time, 7) % static_cast<std::uint32_t>(count)];
}
std::string OfflineGeneral(Language lang,const std::string& question,int slot){
    const auto fallback=ChatFallback(lang,question,static_cast<std::uint32_t>(slot));
    return fallback.empty()?Unknown(lang):fallback;
}
// Conversational reply helper: instant local answers still respect configured
// language, response style and profanity scope, while technical routes pass
// scopeBit=0 so literal CVAR/command data is never decorated.
std::string InstantReply(int slot, const Query& q, const std::string& text, int scopeBit, bool useStyle = true) {
    if (text.empty()) return text;
    const int style = CurrentStyle();
    const ProfanityTier tier = scopeBit ? TierFor(slot, scopeBit, 101) : ProfanityTier::Clean;
    return Decorated(slot, q.language, text, scopeBit, style, tier, 131, useStyle);
}
void AddMemory(ClientState& c,const std::string& user,const std::string& answer){
    if(user.empty()||answer.empty())return;
    c.memory[c.memoryNext]={user.substr(0,110),answer.substr(0,110)};
    c.memoryNext=(c.memoryNext+1)%static_cast<int>(c.memory.size());
    if(c.memoryCount<static_cast<int>(c.memory.size()))++c.memoryCount;
}
} // namespace
void ResetClient(int slot){if(slot>=0&&slot<MAX_CLIENTS){clients[slot]=ClientState{};clients[slot].connection=++connectionEpoch;}}
void Init(){
    StopBridge(); ++mapEpoch; botReplies.clear();
    for(int i=0;i<MAX_CLIENTS;++i){
        auto& c=clients[i]; c.pending=0; c.last=-1; c.fact=nullptr; c.role=Role::None;
        c.pendingPrompt.clear(); c.pendingQuestion.clear(); c.pendingCacheKey.clear(); c.pendingGeneral=false;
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
        if((r.connection&~0xFFULL)==BotChatTag){
            if(r.ok&&!r.choice.empty()&&r.slot>=0&&r.slot<MAX_CLIENTS)botReplies.push_back({r.slot,r.choice});
            continue;
        }
        if(r.slot<0||r.slot>=MAX_CLIENTS||r.map!=mapEpoch)continue;
        auto& c=clients[r.slot];if(c.connection!=r.connection||c.pending!=r.id)continue;
        const long long elapsedMs=c.pendingStart.time_since_epoch().count()
            ? std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-c.pendingStart).count() : 0;
        G_Printf("[PARAZIT-AI-PERF] slot=%d ok=%d selection=%d total_ms=%lld\n",r.slot,r.ok?1:0,r.selectionOnly?1:0,elapsedMs);
        c.pending=0;
        if(collision||!Eligible(r.slot)){c.pendingPrompt.clear();c.pendingQuestion.clear();c.pendingCacheKey.clear();c.pendingGeneral=false;continue;}
        if(r.selectionOnly){
            const std::string prompt=c.pendingPrompt; c.pendingPrompt.clear(); c.pendingGeneral=false;
            const bool valid=r.ok&&IsRoleId(r.choice)&&SelectedRole(r.choice)!=Role::None;
            if(valid){healthyUntil=level.time+60000;c.role=SelectedRole(r.choice);selectionCache.Put(prompt,r.choice[0],static_cast<std::uint32_t>(level.time));
                Send(r.slot, InstantReply(r.slot, Query{Route::Ask, std::string(), c.language, false}, RoleAnswer(c.role,c.language), ScopeAssistant, true));}
            else{healthyUntil=0;retryAt=level.time+30000;Send(r.slot,InstantReply(r.slot, Query{Route::Ask, std::string(), c.language, false}, Unknown(c.language), 0, false));}
        }else{
            const std::string question=c.pendingQuestion; const std::string cacheKey=c.pendingCacheKey;
            const Language lang=c.pendingLanguage; const int style=c.pendingStyle; const int tier=c.pendingTier;
            c.pendingQuestion.clear(); c.pendingPrompt.clear(); c.pendingCacheKey.clear(); c.pendingGeneral=false;
            if(r.ok&&!r.choice.empty()){
                const std::string finalAnswer=Decorated(r.slot, lang, r.choice, ScopeAssistant, style,
                    static_cast<ProfanityTier>(tier), 151, true);
                healthyUntil=level.time+60000; AddMemory(c,question,finalAnswer);
                if(!cacheKey.empty())chatCache.Put(cacheKey,finalAnswer,static_cast<std::uint32_t>(level.time));
                Send(r.slot,finalAnswer);
            }else{
                healthyUntil=0; retryAt=level.time+5000;
                const std::string fallback=Decorated(r.slot, lang, OfflineGeneral(lang,question,r.slot), ScopeAssistant,
                    style, static_cast<ProfanityTier>(tier), 157, true);
                Send(r.slot,fallback);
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
    if(c.pending){Send(slot,LocalWide(c.language,{{
        "Your previous AI question is pending.","Intrebarea anterioara este in asteptare.","Az elozo kerdes feldolgozas alatt.","Poprzednie pytanie jest w toku.",
        "Deine vorherige Frage wird bearbeitet.","Ta question precedente est en attente.","La tua domanda precedente e in corso.","Tu pregunta anterior esta pendiente."}}));return true;}
    // Language resolution: explicit prefix > confident local detection >
    // player's remembered language > configured server fallback. Per-player
    // memory is isolated by slot and cleared on disconnect.
    const auto resolution = ResolveLanguage(q, c.language, c.hasLanguageMemory,
        g_parazitAILanguageDetection.integer != 0, g_parazitAILanguageFallback.integer,
        g_parazitAILanguageMemory.integer != 0);
    c.language = resolution.remembered;
    c.hasLanguageMemory = resolution.hasLanguageMemory;
    const Language lang = resolution.language;
    Query query = q; query.language = lang;
    c.language = lang;
    if (resolution.explicitTag) G_ParazitAI420NoteLanguage(slot, static_cast<int>(lang), true);
    else if (resolution.confident) G_ParazitAI420NoteLanguage(slot, static_cast<int>(lang), false);
    const auto s=Lower(query.text);
    const int style = CurrentStyle();
    const bool instant = g_parazitAIInstantAnswers.integer != 0;
    if(query.route==Route::Help||(query.route==Route::Ask&&s.empty())){Send(slot,Help(query.language));return true;}
    // 4.1.1 extended commands: deterministic, localized and instant.
    if (query.route == Route::About) { Send(slot, InstantReply(slot, query, AboutAnswer(lang), ScopeAssistant, true)); return true; }
    if (query.route == Route::Joke) {
        Send(slot, InstantReply(slot, query, JokeAnswer(lang, Roll(slot, 3)), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Roast) {
        const std::string name = StripColorCodes(g_entities[slot].client->pers.netname);
        Send(slot, InstantReply(slot, query, RoastAnswer(lang, name, PlayerFactsFor(slot), Roll(slot, 5)), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Stats) {
        Send(slot, InstantReply(slot, query, StatsAnswer(lang, PlayerFactsFor(slot)), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Rank) {
        Send(slot, InstantReply(slot, query, RankAnswer(lang, PlayerFactsFor(slot)), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Tactic) {
        const MatchFacts m = GatherMatch(slot);
        const auto* fact = ai::knowledge::Find(Topic::Map, Lower(MapName()));
        Send(slot, InstantReply(slot, query, TacticAnswer(lang, g_entities[slot].client->sess.sessionTeam, m, fact), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Story) {
        Send(slot, InstantReply(slot, query, StoryAnswer(lang, GatherMatch(slot), Roll(slot, 11)), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Match) {
        Send(slot, InstantReply(slot, query, MatchAnswer(lang, GatherMatch(slot)), ScopeAssistant, true)); return true;
    }
    if (query.route == Route::Bot) {
        const int botSlot = FindBotForAnswer(query.text);
        std::string answer;
        if (botSlot < 0) answer = LocalWide(lang, {{"No bot is available on this server right now.","Nu exista niciun bot pe server acum.","Most nincs bot a szerveren.","Brak botow na serwerze.","Derzeit ist kein Bot verfuegbar.","Aucun bot disponible.","Nessun bot disponibile.","No hay bots disponibles."}});
        else {
            const std::string name = StripColorCodes(g_entities[botSlot].client->pers.netname);
            const bool randomize = g_parazitAIPersonalityRandomizer.integer != 0;
            const Persona persona = PersonaForBot(botSlot, static_cast<std::uint32_t>(level.time / 1000), randomize);
            answer = BotAnswer(lang, name, persona, 0);
        }
        Send(slot, InstantReply(slot, query, answer, ScopeAssistant, true)); return true;
    }
    if(query.route==Route::Map||(query.route==Route::Ask&&(Word(s,"map")||Word(s,"harta")||Word(s,"terkep")||Word(s,"mapa")||Word(s,"karte")||Word(s,"carte")||Word(s,"mappa")))){
        if(query.route==Route::Map) { Send(slot,MapAnswer(query.language,query.text)); return true; }
        if(const auto* fact=FindFact(query)){c.fact=fact;c.role=Role::None;Send(slot,InstantReply(slot, query, ai::knowledge::Answer(fact->topic,fact->key,query.language), ScopeAssistant, true));return true;}
        if(const auto* map=FindMap(s)){c.fact=map;c.role=Role::None;Send(slot,InstantReply(slot, query, ai::knowledge::Answer(map->topic,map->key,query.language), ScopeAssistant, true));return true;}
        Send(slot,InstantReply(slot, query, MapAnswer(query.language,query.text), ScopeAssistant, true));return true;
    }
    if(query.route==Route::Objective||(query.route==Route::Ask&&(Word(s,"objective")||Word(s,"obiectiv")||Word(s,"celok")||Word(s,"obiettivo")||Word(s,"objectif")||Word(s,"ziel")))){
        Send(slot, query.route==Route::Ask ? InstantReply(slot, query, Objective(slot,query.language), ScopeAssistant, true) : Objective(slot,query.language));
        return true;
    }
    if(query.route==Route::Funny){
        if(const auto* fact=FindFact(query)){c.fact=fact;c.role=Role::None;Send(slot,ai::knowledge::Answer(fact->topic,fact->key,query.language));return true;}
        Send(slot,LocalWide(query.language,{{
            "Funny Bot reactions, messages and sounds depend on server configuration. Ask !aicvar g_parazitFunnyBots or !aifunny <command>.",
            "Reactiile si sunetele Funny Bot depind de server. Intreaba !aicvar g_parazitFunnyBots sau !aifunny <comanda>.",
            "A Funny Bot reakciok a szerver beallitasaitol fuggenek. !aicvar g_parazitFunnyBots vagy !aifunny <parancs>.",
            "Reakcje Funny Bot zaleza od serwera. !aicvar g_parazitFunnyBots lub !aifunny <komenda>.",
            "Funny-Bot-Reaktionen haengen von der Serverkonfiguration ab. !aicvar g_parazitFunnyBots oder !aifunny <befehl>.",
            "Les reactions Funny Bot dependent du serveur. !aicvar g_parazitFunnyBots ou !aifunny <commande>.",
            "Le reazioni Funny Bot dipendono dal server. !aicvar g_parazitFunnyBots o !aifunny <comando>.",
            "Las reacciones Funny Bot dependen del servidor. !aicvar g_parazitFunnyBots o !aifunny <comando>."}}));return true;
    }
    if(const auto* fact=FindFact(query)){
        c.fact=fact;c.role=Role::None;
        const std::string answer=ai::knowledge::Answer(fact->topic,fact->key,query.language);
        Send(slot, query.route==Route::Ask ? InstantReply(slot, query, answer, ScopeAssistant, true) : answer);
        return true;
    }
    if(query.route==Route::Ask){
        bool calculated=false;
        const auto calc=CalculateAnswer(query.text,query.language,calculated);
        if(calculated){
            // Mathematics is conversational: profanity/style apply, facts stay correct.
            Send(slot,InstantReply(slot, query, calc, ScopeAssistant, true));return true;
        }
        if(const auto* map=FindMap(s)){c.fact=map;c.role=Role::None;Send(slot,InstantReply(slot, query, ai::knowledge::Answer(map->topic,map->key,query.language), ScopeAssistant, true));return true;}
        if(auto role=DetectRole(s);role!=Role::None){c.role=role;c.fact=nullptr;Send(slot,InstantReply(slot, query, RoleAnswer(role,query.language), ScopeAssistant, true));return true;}
        if(s=="again"||s=="repeta"||s=="repeat"||s=="ismetel"||s=="powtorz"||s=="nochmal"||s=="encore"||s=="ancora"||s=="otra"||
           (c.fact&&(Word(s,"disable")||Word(s,"off")||Word(s,"opresc")||Word(s,"dezactivez")||Word(s,"kikapcsol")||Word(s,"wylaczyc")))){
            if(c.fact){Send(slot,ai::knowledge::Answer(c.fact->topic,c.fact->key,query.language));return true;}
            if(c.role!=Role::None){Send(slot,InstantReply(slot, query, RoleAnswer(c.role,query.language), ScopeAssistant, true));return true;}
        }
        if(const auto remembered=MemoryRecallAnswer(query.language,query.text,c);!remembered.empty()){c.role=Role::None;c.fact=nullptr;Send(slot,InstantReply(slot, query, remembered, ScopeAssistant, true));return true;}
        // Instant greetings / thanks / identity / local jokes before spending an LLM call.
        if (instant) {
            const auto quick = ChatFallback(query.language, query.text, static_cast<std::uint32_t>(slot));
            if (!quick.empty() && !Word(s, "joke") && !Word(s, "gluma") && !Word(s, "vicc") && !Word(s, "dowcip") &&
                !Word(s, "story") && !Word(s, "poveste") && !Word(s, "tortenet") && !Word(s, "historia")) {
                Send(slot, InstantReply(slot, query, quick, ScopeAssistant, true)); return true;
            }
        }
        if(worker&&NeedsClassSelection(s)){
            const std::string prompt=SelectionPrompt(query.text);
            const std::string cacheKey=Lower(prompt);
            const char cached=selectionCache.Get(cacheKey,static_cast<std::uint32_t>(level.time));
            if(cached){const auto role=SelectedRole(std::string(1,cached));if(role!=Role::None){healthyUntil=level.time+60000;c.role=role;c.fact=nullptr;
                Send(slot,InstantReply(slot, query, RoleAnswer(role,query.language), ScopeAssistant, true));return true;}}
            if(level.time>=retryAt){
                lastPlayerActivity=level.time;
                const auto id=SubmitSelection(mapEpoch,slot,c.connection,prompt);
                if(id){
                    c.pending=id; c.pendingPrompt=cacheKey; c.pendingGeneral=false; c.pendingStart=std::chrono::steady_clock::now();
                    Send(slot,LocalWide(query.language,{{
                        "Checking verified class help...","Verific ajutorul despre clase...","Osztalyinformacio ellenorzese...","Sprawdzam informacje o klasach...",
                        "Pruefe geprueften Klassenhinweis...","Verification de l aide sur les classes...","Controllo aiuto verificato sulle classi...","Comprobando ayuda verificada de clases..."}}));
                    return true;
                }
            }
        }
        if(worker&&g_parazitAIChat.integer){
            std::string cacheKey=ChatCacheKey(query.text,query.language,style,
                g_parazitAIProfanityMode.integer,g_parazitAIProfanityChance.integer,g_parazitAIProfanityScope.integer);
            if (g_parazitAIProfanityLevel.integer >= 0 && g_parazitAIFullWords.integer)
                cacheKey += "/L" + std::to_string(g_parazitAIProfanityLevel.integer);
            const std::string cached=chatCache.Get(cacheKey,static_cast<std::uint32_t>(level.time));
            if(!cached.empty()){healthyUntil=level.time+60000;c.role=Role::None;c.fact=nullptr;AddMemory(c,query.text,cached);Send(slot,cached);return true;}
            std::string history[4]; int historyCount=0;
            for(int i=0;i<c.memoryCount;++i){
                const int idx=(c.memoryNext-c.memoryCount+i+16)%4;
                history[historyCount++]="User: "+c.memory[idx].user+"\nAssistant: "+c.memory[idx].assistant;
            }
            const ProfanityTier tier = TierFor(slot, ScopeAssistant, 211);
            const std::string prompt=BuildGeneralPrompt(query.text,query.language,slot,history,historyCount,
                style, static_cast<int>(tier), std::string());
            lastPlayerActivity=level.time;
            const auto id=SubmitGeneral(mapEpoch,slot,c.connection,prompt);
            if(id){
                c.pending=id; c.pendingGeneral=true; c.pendingQuestion=query.text; c.pendingPrompt.clear();
                c.pendingCacheKey=cacheKey; c.pendingLanguage=query.language; c.pendingStyle=style;
                c.pendingTier=static_cast<int>(tier);
                c.pendingStart=std::chrono::steady_clock::now();
                Send(slot,LocalWide(query.language,{{
                    "Thinking...","Gandesc...","Gondolkodom...","Mysle...","Denke nach...","Je reflechis...","Sto pensando...","Pensando..."}}));
                return true;
            }
        }
        Send(slot,InstantReply(slot, query, OfflineGeneral(query.language,query.text,slot), ScopeAssistant, true));return true;
    }
    Send(slot,Unknown(query.language));return true;
}
bool PlayerRecentlyActive(int windowMs){
    for(const auto& c:clients) if(c.pending) return true;
    return windowMs>0&&lastPlayerActivity>=0&&level.time>=lastPlayerActivity&&level.time-lastPlayerActivity<windowMs;
}
bool SubmitBotChat(int slot,const std::string& prompt){
    if(!worker||mode!=2||slot<0||slot>=MAX_CLIENTS)return false;
    // Smart queue management: never spend worker time on ambient bot chat while
    // a real player's question is pending or the single worker is still busy.
    for(const auto& c:clients) if(c.pending) return false;
    if(g_parazitAILoadProtection.integer && BridgeBusy()) return false;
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
