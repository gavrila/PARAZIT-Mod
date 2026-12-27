#ifndef PARAZIT_AI_ASSISTANT_RULES_H
#define PARAZIT_AI_ASSISTANT_RULES_H
#include "parazit_ai_knowledge.h"
#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace parazit { namespace assistant {
using ai::knowledge::Language;
using ai::knowledge::Topic;
constexpr auto prefix = "^1PA^3RAZ^4IT ^7AI^7: ";
constexpr int MaxQuestion = 128;
enum class Route { None, Ask, Help, Cvar, Bind, Config, Objective, Map, Funny };
enum class Role { None, Medic, Engineer, FieldOps, CovertOps, Soldier };
struct Query { Route route = Route::None; std::string text; Language language = Language::English; };
inline std::string Lower(std::string_view input) {
    std::string s(input);
    for (char& c : s) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return s;
}
inline std::string_view Trim(std::string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
    return s;
}
inline bool Word(std::string_view text, std::string_view key) {
    auto word = [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_'; };
    for (auto i = text.find(key); i != std::string_view::npos; i = text.find(key, i + 1))
        if ((!i || !word(text[i-1])) && (i+key.size() == text.size() || !word(text[i+key.size()]))) return true;
    return false;
}
inline Query Parse(std::string_view input, Language previous = Language::English) {
    auto s = Trim(input); auto end = s.find_first_of(" \t"); auto name = Lower(s.substr(0,end));
    constexpr std::array<std::pair<std::string_view,Route>,9> routes{{
        {"!ai",Route::Ask},{"!ask",Route::Ask},{"!aihelp",Route::Help},{"!aicvar",Route::Cvar},
        {"!aibind",Route::Bind},{"!aiconfig",Route::Config},{"!aiobjective",Route::Objective},
        {"!aimap",Route::Map},{"!aifunny",Route::Funny}}};
    Query q; q.language = previous;
    for (auto r : routes) if (name == r.first) { q.route = r.second; break; }
    if (q.route == Route::None) return q;
    s = end == std::string_view::npos ? std::string_view{} : Trim(s.substr(end));
    const auto tagEnd = s.find_first_of(" \t"); const auto tag = Lower(s.substr(0,tagEnd));
    bool explicitLang = false;
    constexpr std::array<std::string_view,4> tags{{"en","ro","hu","pl"}};
    for (size_t i=0;i<tags.size();++i) if(tag==tags[i]) { q.language=static_cast<Language>(i); explicitLang=true; break; }
    if (explicitLang) s = tagEnd == std::string_view::npos ? std::string_view{} : Trim(s.substr(tagEnd));
    if(s.size()>MaxQuestion) return q;
    // Never pass color escapes, command delimiters, newlines or arbitrary payloads to the model.
    for (unsigned char c : s) if (c<32 || c=='"' || c=='\\' || c==';' || c=='^' || c=='`') return q;
    q.text = std::string(s); const auto lower=Lower(s);
    if(!explicitLang) {
        if(Word(lower,"cum")||Word(lower,"vreau")||Word(lower,"setari")||Word(lower,"care")) q.language=Language::Romanian;
        else if(Word(lower,"hogyan")||Word(lower,"miert")||Word(lower,"beallitas")) q.language=Language::Hungarian;
        else if(Word(lower,"jak")||Word(lower,"ustawienia")||Word(lower,"gdzie")) q.language=Language::Polish;
        else if(Word(lower,"how")||Word(lower,"what")||Word(lower,"which")) q.language=Language::English;
    }
    return q;
}
inline std::string Local(Language lang, const std::array<const char*,4>& texts) {
    const auto n=static_cast<size_t>(lang); return texts[n<4?n:0];
}
inline std::string Help(Language l) {
    return Local(l,{{"Ask privately: !ai [en/ro/hu/pl] question. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective",
        "Intreaba privat: !ai ro intrebare. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective",
        "Privat kerdes: !ai hu kerdes. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective",
        "Pytaj prywatnie: !ai pl pytanie. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective"}});
}
inline std::string Unknown(Language l) { return Local(l,{{"I have no verified answer for this question. Try !aihelp or name the setting/class.","Nu am un raspuns verificat. Incearca !aihelp sau numele setarii/clasei.","Nincs ellenorzott valaszom. Probald: !aihelp vagy a beallitas/osztaly neve.","Nie mam sprawdzonej odpowiedzi. Sprobuj !aihelp lub podaj nazwe ustawienia/klasy."}}); }
inline std::string RoleAnswer(Role r, Language l) {
    switch(r) {
    case Role::Medic: return Local(l,{{"Medic heals teammates and revives downed teammates with the syringe. Use voice chat to request a medic.","Medicul vindeca si resusciteaza coechipierii cu seringa. Cere medic prin meniul vocal.","A Medic gyogyit es ujraeleszt fecskendovel. Medicet a hangmenuben kerhetsz.","Medyk leczy i wskrzesza strzykawka. Wezwij medyka w menu glosowym."}});
    case Role::Engineer: return Local(l,{{"Engineer builds or repairs objectives with pliers and arms or disarms dynamite in the game.","Inginerul construieste sau repara obiective cu clestele si armeaza/dezarmeaza dinamita in joc.","Az Engineer fogoval epit es javit, valamint kezeli a dinamitot a jatekban.","Inzynier buduje i naprawia cele szczypcami oraz uzbraja lub rozbraja dynamit w grze."}});
    case Role::FieldOps: return Local(l,{{"Field Ops supplies ammunition and calls fire support when available.","Field Ops ofera munitie si cheama sprijin de foc cand este disponibil.","A Field Ops loszert ad es elerheto tuztamogatast ker.","Field Ops dostarcza amunicje i wzywa dostepne wsparcie ogniowe."}});
    case Role::CovertOps: return Local(l,{{"Covert Ops specializes in reconnaissance, disguise and sabotage.","Covert Ops se ocupa de recunoastere, deghizare si sabotaj.","A Covert Ops felderit, alcaz es szabotal.","Covert Ops specjalizuje sie w zwiadzie, przebraniu i sabotazu."}});
    case Role::Soldier: return Local(l,{{"Soldier specializes in heavy weapons. Available weapons depend on server restrictions.","Soldatul foloseste arme grele, in functie de restrictiile serverului.","A Soldier nehezfegyvereket hasznal; a szerver korlatozhatja ezeket.","Zolnierz specjalizuje sie w broni ciezkiej; dostep zalezy od serwera."}});
    default: return Unknown(l);
    }
}
inline Role DetectRole(std::string_view s) {
    if(Word(s,"medic")||Word(s,"medyk")||Word(s,"revive")||Word(s,"resusciteaza")||Word(s,"syringe")) return Role::Medic;
    if(Word(s,"engineer")||Word(s,"inginer")||Word(s,"inzynier")||Word(s,"pliers")) return Role::Engineer;
    if(Word(s,"ammo")||Word(s,"munitie")||Word(s,"ammunition")||Word(s,"field ops")||Word(s,"artillery")) return Role::FieldOps;
    if(Word(s,"covert ops")||Word(s,"disguise")) return Role::CovertOps;
    if(Word(s,"soldier")||Word(s,"soldat")) return Role::Soldier;
    return Role::None;
}
inline const ai::knowledge::Fact* FindFact(const Query& q) {
    const auto s=Lower(q.text);
    const auto allowed=[&](Topic t){return q.route==Route::Ask || (q.route==Route::Cvar&&(t==Topic::ClientCvar||t==Topic::ServerCvar)) || (q.route==Route::Bind&&t==Topic::Bind) || (q.route==Route::Config&&t==Topic::Config);};
    for(const auto& fact:ai::knowledge::Facts) if(allowed(fact.topic)&&Word(s,Lower(fact.key))) return &fact;
    if(allowed(Topic::ClientCvar)) {
        if(Word(s,"fps")) return ai::knowledge::Find(Topic::ClientCvar,"cg_drawFPS");
        if(Word(s,"fov")) return ai::knowledge::Find(Topic::ClientCvar,"cg_fov");
        if(Word(s,"lagometer")) return ai::knowledge::Find(Topic::ClientCvar,"cg_lagometer");
        if(Word(s,"compass")||Word(s,"busola")) return ai::knowledge::Find(Topic::ClientCvar,"cg_drawCompass");
    }
    return nullptr;
}
inline bool NeedsClassSelection(std::string_view s) {
    return Word(s,"class")||Word(s,"clasa")||Word(s,"klasse")||Word(s,"klasa")||Word(s,"osztaly");
}
inline Role SelectedRole(std::string_view id) { return id.size()==1 && id[0]>='A' && id[0]<='E' ? static_cast<Role>(id[0]-'A'+1) : Role::None; }
// Only vetted map-independent role facts can be selected. No free text reaches chat.
inline std::string SelectionPrompt(std::string_view question) {
    return "Choose one role answer ID for the question. A Medic heals/revives. B Engineer repairs/builds objectives. C Field Ops supplies ammo. D Covert Ops disguise/recon. E Soldier heavy weapons. F unknown/not relevant. Question: " + std::string(question);
}
} }
#endif
