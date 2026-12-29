#ifndef PARAZIT_AI_ASSISTANT_RULES_H
#define PARAZIT_AI_ASSISTANT_RULES_H
#include "parazit_ai_knowledge.h"
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>

namespace parazit { namespace assistant {
using ai::knowledge::Language;
using ai::knowledge::Topic;
constexpr auto prefix = "^1PA^3RAZ^4IT ^7AI^7: ";
constexpr int MaxQuestion = 128;
enum class Route { None, Ask, Help, Cvar, Bind, Config, Objective, Map, Funny, Joke, Roast, Stats, Rank, Tactic, Story, Bot, Match, About };
enum class Role { None, Medic, Engineer, FieldOps, CovertOps, Soldier };
struct Query { Route route = Route::None; std::string text; Language language = Language::English; bool explicitLanguage = false; };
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
struct LanguageHit {
    Language language = Language::English;
    int score = 0;
    int runnerUp = 0;
    bool confident = false;
};
inline bool IsWordByte(unsigned char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c >= 128; }
inline bool HasToken(std::string_view lower, std::string_view token) {
    for (auto i = lower.find(token); i != std::string_view::npos; i = lower.find(token, i + 1)) {
        const bool left = i == 0 || !IsWordByte(static_cast<unsigned char>(lower[i - 1]));
        const bool right = i + token.size() == lower.size() ||
            !IsWordByte(static_cast<unsigned char>(lower[i + token.size()]));
        if (left && right) return true;
    }
    return false;
}
inline int CountUtf8(std::string_view text, std::string_view sequence) {
    int count = 0;
    for (auto i = text.find(sequence); i != std::string_view::npos; i = text.find(sequence, i + sequence.size()))
        ++count;
    return count;
}
// Lightweight local heuristic language detection (no LLM request and no
// external service). Supports EN/RO/HU/PL/DE/FR/IT/ES including Romanian and
// Hungarian written without diacritics. Returns the best score and whether the
// hit is confident enough to update a player's remembered language.
inline LanguageHit DetectLanguageInfo(std::string_view text) {
    const auto s = Lower(text);
    static constexpr const char* words[8][64] = {
        {"the","is","are","what","how","why","who","please","thanks","hello","which","can","you","tell","calculate","joke","story","translate","write","code","does","my","your","with","this","that","have","from","about","best","class","weapon","where","when","should","would","could","give","make","remember","word","server","game","player","help"},
        {"este","sunt","imi","multumesc","calculeaza","gluma","poveste","traduce","spune","buna","pentru","dar","meu","mea","tau","poti","vreau","cat","face","bine","rau","misto","ajuta","ajutor","intrebare","clasa","arma","harta","obiectiv","jucator","tine","minte","pula","dracu","naiba","care","cum","ce","si","nu","da","mai","cum"},
        {"hogy","van","nem","igen","mit","kosz","szia","kerlek","miert","milyen","hogyan","szamold","vicc","tortenet","forditsd","irj","nagyon","nincs","lesz","volt","tudom","akarok","segitseg","kerdes","fegyver","terkep","cel","csapat","jatekos","emlekszel","mondtam","magyarul","koszonom","jo","rossz","ez","egy","mint","vagy","csak","meg","kod","az","es","de"},
        {"jest","nie","tak","co","jak","czy","prosze","dziekuje","czesc","jaki","dlaczego","oblicz","dowcip","historia","przetlumacz","napisz","kod","sie","ze","dla","po","ale","bardzo","jestem","mam","chce","wiem","gdzie","kiedy","ktory","ktora","jaka","gre","bron","mape","cel","druzyna","gracz","pamietasz","mowilem","wyraz","slowo","pomoc","pytanie"},
        {"der","die","das","ist","sind","nicht","und","ich","du","wir","sie","was","wie","warum","wer","bitte","danke","hallo","welcher","welche","kann","kannst","erzaehle","berechne","witz","geschichte","uebersetze","schreibe","code","mein","dein","mit","fuer","von","ueber","beste","klasse","waffe","karte","ziel","team","spieler","hilfe","frage"},
        {"le","la","les","est","sont","ne","pas","et","je","tu","vous","nous","il","elle","quoi","comment","pourquoi","qui","bonjour","merci","salut","peux","raconte","calcule","blague","histoire","traduis","ecris","code","mon","ma","ton","avec","pour","dans","sur","meilleur","classe","arme","carte","objectif","equipe","joueur","aide"},
        {"il","lo","la","gli","le","sono","non","che","cosa","come","perche","chi","ciao","grazie","salve","prego","puoi","racconta","calcola","barzelletta","storia","traduci","scrivi","codice","mio","mia","tuo","con","per","nel","migliore","classe","arma","mappa","obiettivo","squadra","giocatore","ricorda","parola","aiuto","domanda","quale","buongiorno"},
        {"el","los","las","es","son","que","como","porque","quien","hola","gracias","buenos","dias","puedes","cuentame","calcula","chiste","historia","traduce","escribe","codigo","mi","tu","con","para","en","mejor","clase","arma","mapa","objetivo","equipo","jugador","recuerdas","palabra","joder","mierda","ayuda","pregunta","cual","buenas","servidor","juego","muy"}
    };
    // Diacritic-specific letters are a strong signal even for short questions.
    static constexpr const char* marks[8][8] = {
        {"", "", "", "", "", "", "", ""},
        {"\xC4\x83", "\xC3\xA2", "\xC3\xAE", "\xC8\x99", "\xC8\x9B", "\xC3\x8E", "\xC3\x82", "\xC8\x9A"},
        {"\xC5\x91", "\xC5\xB1", "\xC3\xB6", "\xC3\xBC", "\xC3\xA1", "\xC3\xA9", "\xC3\xB3", "\xC3\xBA"},
        {"\xC4\x85", "\xC4\x87", "\xC4\x99", "\xC5\x82", "\xC5\x84", "\xC5\x9B", "\xC5\xBA", "\xC5\xBC"},
        {"\xC3\xA4", "\xC3\xB6", "\xC3\xBC", "\xC3\x9F", "", "", "", ""},
        {"\xC3\xA8", "\xC3\xAA", "\xC3\xAB", "\xC3\xA7", "\xC5\x93", "\xC3\xA2", "\xC3\xAE", "\xC3\xB9"},
        {"\xC3\xA0", "\xC3\xA8", "\xC3\xA9", "\xC3\xAC", "\xC3\xB2", "\xC3\xB9", "", ""},
        {"\xC3\xB1", "\xC2\xBF", "\xC2\xA1", "\xC3\xA1", "\xC3\xA9", "\xC3\xAD", "\xC3\xB3", "\xC3\xBA"}
    };
    int score[8] = {0,0,0,0,0,0,0,0};
    for (int lang = 0; lang < 8; ++lang) {
        for (const char* word : words[lang]) {
            if (!word || !*word) continue;
            if (HasToken(s, word)) ++score[lang];
        }
        for (const char* mark : marks[lang]) {
            if (!mark || !*mark) continue;
            if (CountUtf8(text, mark) > 0) score[lang] += 2;
        }
    }
    LanguageHit hit;
    int best = -1;
    for (int lang = 0; lang < 8; ++lang) {
        if (score[lang] > best) { best = score[lang]; hit.language = static_cast<Language>(lang); }
    }
    hit.score = best > 0 ? best : 0;
    hit.runnerUp = 0;
    for (int lang = 0; lang < 8; ++lang) {
        if (static_cast<Language>(lang) == hit.language) continue;
        if (score[lang] > hit.runnerUp) hit.runnerUp = score[lang];
    }
    // A single weak word is ambiguous when another language is close; a
    // distinctive greeting or multi-word sentence is confident.
    hit.confident = hit.score > 0 && hit.score > hit.runnerUp;
    if (hit.score == 0) hit.language = Language::English;
    return hit;
}
inline Language DetectLanguage(std::string_view text, Language fallback = Language::English) {
    const auto info = DetectLanguageInfo(text);
    return info.score == 0 ? fallback : info.language;
}
inline Query Parse(std::string_view input, Language previous = Language::English) {
    auto s = Trim(input); auto end = s.find_first_of(" \t"); auto name = Lower(s.substr(0,end));
    constexpr std::array<std::pair<std::string_view,Route>,18> routes{{
        {"!ai",Route::Ask},{"!ask",Route::Ask},{"!aihelp",Route::Help},{"!aicvar",Route::Cvar},
        {"!aibind",Route::Bind},{"!aiconfig",Route::Config},{"!aiobjective",Route::Objective},
        {"!aimap",Route::Map},{"!aifunny",Route::Funny},{"!aijoke",Route::Joke},
        {"!airoast",Route::Roast},{"!aistats",Route::Stats},{"!airank",Route::Rank},
        {"!aitactic",Route::Tactic},{"!aistory",Route::Story},{"!aibot",Route::Bot},
        {"!aimatch",Route::Match},{"!aiabout",Route::About}}};
    Query q; q.language = previous;
    for (auto r : routes) if (name == r.first) { q.route = r.second; break; }
    if (q.route == Route::None) return q;
    s = end == std::string_view::npos ? std::string_view{} : Trim(s.substr(end));
    const auto tagEnd = s.find_first_of(" \t"); const auto tag = Lower(s.substr(0,tagEnd));
    bool explicitLang = false;
    constexpr std::array<std::string_view,8> tags{{"en","ro","hu","pl","de","fr","it","es"}};
    for (size_t i=0;i<tags.size();++i) if(tag==tags[i]) { q.language=static_cast<Language>(i); explicitLang=true; break; }
    q.explicitLanguage = explicitLang;
    if (explicitLang) s = tagEnd == std::string_view::npos ? std::string_view{} : Trim(s.substr(tagEnd));
    if(s.size()>MaxQuestion) return q;
    // Never pass color escapes, command delimiters, newlines or arbitrary payloads to the model.
    for (unsigned char c : s) if (c<32 || c=='"' || c=='\\' || c==';' || c=='^' || c=='`') return q;
    q.text = std::string(s); const auto lower=Lower(s);
    (void)lower;
    if(!explicitLang) q.language=DetectLanguage(s,q.language);
    return q;
}
inline Language LanguageFromFallbackCvar(int value) {
    if (value >= 1 && value <= static_cast<int>(Language::Count)) return static_cast<Language>(value - 1);
    return Language::English;
}
struct LanguageResolution {
    Language language = Language::English;
    Language remembered = Language::English;
    bool hasLanguageMemory = false;
    bool confident = false;
    bool explicitTag = false;
};
// Testable language resolution shared by the assistant runtime and unit tests:
// explicit prefix > confident local detection > player's remembered language >
// configured server fallback. Each player has an independent remembered slot.
inline LanguageResolution ResolveLanguage(const Query& q, Language remembered, bool hasMemory,
                                          bool detection, int fallbackCvar, bool memoryOn) {
    LanguageResolution r;
    r.remembered = remembered;
    r.hasLanguageMemory = hasMemory;
    r.explicitTag = q.explicitLanguage;
    if (q.explicitLanguage) {
        r.language = q.language;
        if (memoryOn) { r.remembered = r.language; r.hasLanguageMemory = true; r.confident = true; }
        return r;
    }
    if (detection) {
        if (!q.text.empty()) {
            const auto info = DetectLanguageInfo(q.text);
            r.confident = info.confident;
            if (info.confident) {
                r.language = info.language;
                if (memoryOn) { r.remembered = r.language; r.hasLanguageMemory = true; }
                return r;
            }
        }
        r.language = (memoryOn && r.hasLanguageMemory) ? r.remembered : LanguageFromFallbackCvar(fallbackCvar);
        return r;
    }
    r.language = q.language;
    if (memoryOn && !q.text.empty()) { r.remembered = r.language; r.hasLanguageMemory = true; }
    return r;
}
inline std::string Local(Language lang, const std::array<const char*,4>& texts) {
    const auto n=static_cast<size_t>(lang); return texts[n<4?n:0];
}
inline std::string LocalWide(Language lang, const std::array<const char*,8>& texts) {
    const auto n = static_cast<std::size_t>(lang);
    return texts[n < 8 ? n : 0];
}
inline std::string Help(Language l) {
    return LocalWide(l, {{
        "Private help: !ai [en/ro/hu/pl/de/fr/it/es] question; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. Language is detected automatically.",
        "Ajutor privat: !ai [ro] intrebare; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. Limba este detectata automat.",
        "Privat segitseg: !ai [hu] kerdes; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. A nyelvet automatikusan felismeri.",
        "Prywatna pomoc: !ai [pl] pytanie; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. Jezyk jest wykrywany automatycznie.",
        "Private Hilfe: !ai frage; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. Sprache wird automatisch erkannt.",
        "Aide privee: !ai question; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. La langue est detectee automatiquement.",
        "Aiuto privato: !ai domanda; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. La lingua viene rilevata automaticamente.",
        "Ayuda privada: !ai pregunta; !ask; !aihelp; !aicvar FPS; !aibind playdead; !aiconfig backup; !aimap; !aiobjective; !aifunny; !aijoke; !airoast; !aistats; !airank; !aitactic; !aistory; !aibot; !aimatch; !aiabout. El idioma se detecta automaticamente."
    }});
}
inline std::string HelpLegacy(Language l) {
    return Local(l,{{
        "Private help: !ai [en/ro/hu/pl] question. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective | !aifunny. Topics: objectives, maps, classes, weapons, CVARs, config, binds, HUD, audio, network, version.",
        "Ajutor privat: !ai ro intrebare. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective | !aifunny. Teme: obiective, harti, clase, arme, CVAR-uri, config, binds, HUD, audio, retea, versiune.",
        "Privat segitseg: !ai hu kerdes. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective | !aifunny. Temak: celok, terkep, osztalyok, fegyverek, CVAR-ok, config, binds, HUD, hang, halozat, verzio.",
        "Prywatna pomoc: !ai pl pytanie. !aicvar FPS | !aibind playdead | !aiconfig backup | !aimap | !aiobjective | !aifunny. Tematy: cele, mapy, klasy, bronie, CVAR, config, binds, HUD, audio, siec, wersja."}});
}
inline std::string Unknown(Language l) { return LocalWide(l,{{
    "I have no verified answer for this question. Try !aihelp or name the setting/class.",
    "Nu am un raspuns verificat. Incearca !aihelp sau numele setarii/clasei.",
    "Nincs ellenorzott valaszom. Probald: !aihelp vagy a beallitas/osztaly neve.",
    "Nie mam sprawdzonej odpowiedzi. Sprobuj !aihelp lub podaj nazwe ustawienia/klasy.",
    "Dafur habe ich keine geprufte Antwort. Versuche !aihelp oder nenne Einstellung/Klasse.",
    "Je n ai pas de reponse verifiee. Essaie !aihelp ou nomme le reglage/la classe.",
    "Non ho una risposta verificata. Prova !aihelp o indica impostazione/classe.",
    "No tengo una respuesta verificada. Prueba !aihelp o indica ajuste/clase."}}); }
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
    if(Word(s,"medic")||Word(s,"medyk")||Word(s,"revive")||Word(s,"revives")||Word(s,"resusciteaza")||
       Word(s,"reanimeaza")||Word(s,"vindeca")||Word(s,"orvos")||Word(s,"gyogyit")||
       Word(s,"syringe")||Word(s,"lekarz")) return Role::Medic;
    if(Word(s,"engineer")||Word(s,"inginer")||Word(s,"inzynier")||Word(s,"pliers")||Word(s,"cleste")||
       Word(s,"szerelo")||Word(s,"epit")) return Role::Engineer;
    if(Word(s,"ammo")||Word(s,"munitie")||Word(s,"amunicja")||Word(s,"ammunition")||
       Word(s,"loszer")||Word(s,"loszert")||Word(s,"field ops")||Word(s,"artillery")) return Role::FieldOps;
    if(Word(s,"covert ops")||Word(s,"deghizare")||Word(s,"disguise")) return Role::CovertOps;
    if(Word(s,"soldier")||Word(s,"soldat")||Word(s,"katona")) return Role::Soldier;
    return Role::None;
}
inline bool AllowedTopic(Route route, Topic topic) {
    switch (route) {
    case Route::Ask: return true;
    case Route::Cvar: return topic == Topic::ClientCvar || topic == Topic::ServerCvar;
    case Route::Bind: return topic == Topic::Bind;
    case Route::Config: return topic == Topic::Config;
    case Route::Map: return topic == Topic::Map;
    case Route::Funny: return topic == Topic::Command || topic == Topic::Feature ||
        topic == Topic::Guide || topic == Topic::ServerCvar;
    default: return false;
    }
}

inline const ai::knowledge::Fact* FindFact(const Query& q) {
    const auto s=Lower(q.text);
    const auto allowed=[&](Topic t){return AllowedTopic(q.route, t);};
    struct Alias { const char* word; Topic topic; const char* key; };
    static constexpr std::array<Alias,32> aliases{{
        {"fps",Topic::ClientCvar,"cg_drawFPS"},{"fps",Topic::Guide,"fps"},
        {"fov",Topic::ClientCvar,"cg_fov"},{"lagometer",Topic::ClientCvar,"cg_lagometer"},
        {"compass",Topic::ClientCvar,"cg_drawCompass"},{"busola",Topic::ClientCvar,"cg_drawCompass"},
        {"hud",Topic::Guide,"hud"},{"audio",Topic::Guide,"audio"},{"sound",Topic::Guide,"audio"},
        {"network",Topic::Guide,"network"},{"ping",Topic::Guide,"network"},
        {"optimization",Topic::Guide,"optimization"},{"optimize",Topic::Guide,"optimization"},
        {"version",Topic::Version,"version"},{"verzio",Topic::Version,"version"},
        {"funnybot",Topic::Feature,"funnybot"},{"funny",Topic::Feature,"funnybot"},
        {"gavrila",Topic::Feature,"gavrila"},{"assistant",Topic::Feature,"aiassistant"},
        {"ollama",Topic::Feature,"ollama"},{"antirush",Topic::Feature,"antirush"},
        {"mapvote",Topic::Feature,"mapvote"},{"playdead",Topic::Feature,"playdead"},
        {"medic",Topic::Class,"medic"},{"engineer",Topic::Class,"engineer"},
        {"fieldops",Topic::Class,"fieldops"},{"covertops",Topic::Class,"covertops"},
        {"soldier",Topic::Class,"soldier"},{"panzerfaust",Topic::Weapon,"panzerfaust"},
        {"mp40",Topic::Weapon,"mp40"},{"thompson",Topic::Weapon,"thompson"},
        {"syringe",Topic::Weapon,"syringe"}
    }};
    // Prefer curated topic aliases (for example FPS -> cg_drawFPS) before the
    // generic generated key scan so a Guide key cannot shadow a CVAR intent.
    for(const auto& alias:aliases) if(allowed(alias.topic)&&Word(s,alias.word)) {
        if(const auto* fact=ai::knowledge::Find(alias.topic,alias.key)) return fact;
    }
    for(const auto& fact:ai::knowledge::Facts) if(allowed(fact.topic)&&Word(s,Lower(fact.key))) return &fact;
    return nullptr;
}

inline const ai::knowledge::Fact* FindMap(std::string_view text) {
    const auto lower=Lower(text);
    for(const auto& fact:ai::knowledge::Facts)
        if(fact.topic==Topic::Map&&Word(lower,Lower(fact.key))) return &fact;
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
inline bool IsRoleId(std::string_view id) { return id.size()==1 && id[0]>='A' && id[0]<='F'; }
// Small bounded TTL cache for successful constrained selections. Keeps the
// model call asynchronous while repeated identical questions stay instant.
struct SelectionCacheEntry { std::string key; char choice=0; std::uint32_t time=0; };
struct SelectionCache {
    static constexpr std::size_t Capacity=16;
    static constexpr std::uint32_t TtlMs=300000;
    std::array<SelectionCacheEntry,Capacity> entries{};
    std::size_t next=0;
    char Get(const std::string& key,std::uint32_t now) const {
        for(const auto& e:entries)
            if(!e.key.empty()&&e.key==key&&now>=e.time&&now-e.time<TtlMs) return e.choice;
        return 0;
    }
    void Put(const std::string& key,char choice,std::uint32_t now){
        if(key.empty()||choice<'A'||choice>'F') return;
        for(auto& e:entries) if(e.key==key){e.choice=choice;e.time=now;return;}
        entries[next]={key,choice,now}; next=(next+1)%Capacity;
    }
    void Clear(){for(auto& e:entries) e=SelectionCacheEntry{}; next=0;}
};
// Normalized Smart Response Cache key: lowercase, collapsed whitespace, no trailing punctuation.
inline std::string ChatCacheKey(std::string_view question, Language lang) {
    std::string out;
    bool space = false;
    for (char c : question) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') { space = !out.empty(); continue; }
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (space) { out += ' '; space = false; }
        out += c;
    }
    while (!out.empty() && (out.back() == '?' || out.back() == '!' || out.back() == '.')) out.pop_back();
    return out + "/" + std::to_string(static_cast<int>(lang));
}
// Fast Response Engine: detect explicit recall of the player's own stored memory.
inline bool AsksMemoryRecall(const std::string& lower) {
    static constexpr const char* keys[] = {
        "what did i ask", "what did i say", "what did i tell you", "what word did i",
        "do you remember", "remember what", "what should you remember",
        "ce ti am spus", "ce am spus", "ce cuvant", "iti amintesti", "iti mai amintesti", "ce trebuia sa tii minte",
        "emlekszel", "mit mondtam", "mire emlekezz", "milyen szot",
        "pamietasz", "co mowilem", "co mialem zapamietac", "jaki wyraz", "jakie slowo"
    };
    for (const char* key : keys) if (lower.find(key) != std::string::npos) return true;
    return false;
}
inline std::string ExtractRememberedWord(const std::string& user) {
    std::string value = user;
    const auto colon = value.rfind(':');
    if (colon != std::string::npos) value = value.substr(colon + 1);
    while (!value.empty() && (value.front() == ' ' || value.front() == '\t')) value.erase(value.begin());
    while (!value.empty() && (value.back() == ' ' || value.back() == '\t' || value.back() == '.' || value.back() == '!' || value.back() == '?')) value.pop_back();
    if (value.size() > 60) value.resize(60);
    return value;
}
} }
#endif
