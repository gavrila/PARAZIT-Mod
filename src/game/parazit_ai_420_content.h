#pragma once
// PARAZIT-Mod 4.2.0 - extended AI content catalog and pure rules.
// 8 languages, 5 intimacy/vulgarity levels, 12,800 replies, 2,000 bot
// conversations and 1,600 welcome templates. All output is deterministic,
// ASCII-safe for the ET font, uses full words (no censored abbreviations) and
// never contains slurs, real threats or personal-data attacks.
#include "parazit_ai_knowledge.h"
#include "parazit_ai_profanity.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>

namespace parazit { namespace ai420 {

using Lang = ai::knowledge::Language;
constexpr int LanguageCount = 8;
constexpr int LevelCount = 5;
constexpr int PersonalityCount = 16;
constexpr int EventCount = 20;
constexpr int ContextCount = 10;
constexpr int WelcomeCategoryCount = 8;

enum class Level : std::uint8_t { Clean = 0, Mild, Vulgar, Heavy, Extreme, Count };
enum class Event420 : std::uint8_t {
    NormalKill = 0, NormalDeath, Headshot, Kick, Shove, FriendlyFire, Revenge,
    KillingSpree, Multikill, Panzerfaust, Grenade, Dynamite, Landmine, Revive,
    TeamKill, ObjectiveCapture, Victory, Defeat, Intermission, GenericCombat, Count
};
enum class Context420 : std::uint8_t {
    General = 0, Medic, Ammo, Objective, Death, Combat, Kick, Rival, Victory, Intermission, Count
};
enum class WelcomeCategory : std::uint8_t {
    NewPlayer = 0, KnownPlayer, ReturningPlayer, LongAbsence, Rival, ExperiencedPlayer,
    Admin, ClanMember, Count
};

inline int ClampLevel(int value) { return value < 0 ? 0 : value > 4 ? 4 : value; }
inline const char* LevelName(int level) {
    static constexpr const char* names[] = {"CLEAN", "MILD", "VULGAR", "HEAVY", "EXTREME"};
    return names[ClampLevel(level)];
}
inline const char* LanguageCode(Lang lang) {
    static constexpr const char* codes[] = {"EN", "RO", "HU", "PL", "DE", "FR", "IT", "ES"};
    const auto i = static_cast<std::size_t>(lang);
    return codes[i < LanguageCount ? i : 0];
}
// Explicit, documented compatibility bridge: the legacy 4.1.1 mode is never
// reinterpreted silently. A value >= 0 selects the new 5-level scale; -1
// inherits the old mode for legacy configs.
inline int ResolveLevel(int newLevelCvar, int legacyMode) {
    if (newLevelCvar >= 0) return ClampLevel(newLevelCvar);
    switch (legacyMode < 0 ? 0 : legacyMode > 3 ? 3 : legacyMode) {
        case 0: return 0;
        case 1: return 1;
        case 2: return 2;
        default: return 3;
    }
}
inline bool ParseLanguageCode(std::string_view code, Lang& out) {
    char lower[8]{};
    if (code.empty() || code.size() > 7) return false;
    for (std::size_t i = 0; i < code.size(); ++i)
        lower[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(code[i])));
    static constexpr const char* codes[] = {"en", "ro", "hu", "pl", "de", "fr", "it", "es"};
    for (int i = 0; i < LanguageCount; ++i)
        if (!std::string_view(lower).compare(codes[i])) { out = static_cast<Lang>(i); return true; }
    return false;
}
inline bool ParseWelcomeOptToken(std::string_view token, bool& out) {
    if (token == "1" || token == "on" || token == "yes" || token == "true") { out = true; return true; }
    if (token == "0" || token == "off" || token == "no" || token == "false") { out = false; return true; }
    return false;
}

// Full-word localized profanity banks. No asterisks, no shortened forms and
// no protected-class slurs or real-world threats.
inline const char* SwearWord(Lang lang, int level, unsigned variant) {
    static constexpr const char* bank[LanguageCount][LevelCount][6] = {
        { // English
            {"", "", "", "", "", ""},
            {"damn", "hell", "crap", "blast", "darn", "sucks"},
            {"shit", "bullshit", "ass", "piss", "bastard", "screw"},
            {"fucking hell", "motherfucker", "shitstorm", "dumbass", "clusterfuck", "fuckwad"},
            {"fuck", "fucking", "fuckface", "fucked up", "fucking bullshit", "shithead"}},
        { // Romanian
            {"", "", "", "", "", ""},
            {"naiba", "fir-ar", "la dracu", "dracu", "doamne", "of"},
            {"pula", "cacat", "fraier", "muie", "naibii", "gogoman"},
            {"futu-i jocul", "pula mea", "ce cacat", "bag pula", "ce pula mea", "sa-mi bag pula"},
            {"in pula mea", "sa-mi bag pula", "ce pula mea", "futu-i mortii", "bag pula", "futu-i gura mamei lui"}},
        { // Hungarian
            {"", "", "", "", "", ""},
            {"franc", "csudaba", "fene", "istenem", "pff", "ejnye"},
            {"rohadt", "szar", "geci", "kurva", "barom", "hulye"},
            {"bazd meg", "kurva anyad", "szarhazi", "buzafej", "fasz", "csoves"},
            {"bassza meg", "faszfej", "gecihazi", "kocsog", "faszszopo", "kurva anyad is"}},
        { // Polish
            {"", "", "", "", "", ""},
            {"kurde", "cholera", "psiakrew", "do licha", "jejku", "eh"},
            {"gowno", "dupek", "pierdolic", "cholernie", "kretyn", "bzdura"},
            {"kurwa", "jebac", "chuj", "skurwiel", "pierdolony", "jebany"},
            {"skurwysyn", "pierdol", "przejebany", "gowniarz", "chuj w dupe", "jebac to"}},
        { // German
            {"", "", "", "", "", ""},
            {"verdammt", "Mist", "Donnerwetter", "Himmel", "Kacke", "Mensch"},
            {"Scheisse", "Arsch", "bloede", "Depp", "Kotz", "Miststueck"},
            {"Scheisskerl", "Arschloch", "verdammter", "Wichser", "Kackbratze", "bloder"},
            {"verdammte Scheisse", "verfickt", "Fick", "Arschfresse", "fick dich", "Scheisshaufen"}},
        { // French
            {"", "", "", "", "", ""},
            {"zut", "mince", "flute", "punaise", "bon sang", "la vache"},
            {"merde", "putain", "con", "bordel", "crapaud", "nul"},
            {"putain de merde", "connard", "enfoire", "salaud", "merdier", "putain de bordel"},
            {"enculer", "fils de pute", "bordel de merde", "connard de merde", "sac a merde", "va te faire foutre"}},
        { // Italian
            {"", "", "", "", "", ""},
            {"accidenti", "cavolo", "mannaggia", "perbacco", "uffa", "boh"},
            {"merda", "cazzo", "stronzo", "porca miseria", "cretino", "stupido"},
            {"porca puttana", "vaffanculo", "cazzone", "stronzo di merda", "bastardo", "testa di cazzo"},
            {"cazzo di cane", "merdone", "vai a fare in culo", "porca troia", "figlio di puttana", "stronzo totale"}},
        { // Spanish
            {"", "", "", "", "", ""},
            {"caramba", "demonios", "joder", "vaya", "cachis", "ostras"},
            {"mierda", "cabron", "hostia", "pringado", "capullo", "puneta"},
            {"cojones", "gilipollas", "jodida", "mierda seca", "cabronazo", "cono"},
            {"jodete", "puta", "hijoputa", "cojonuda", "hostiaputa", "hijo de puta"}}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    const auto v = static_cast<std::size_t>(ClampLevel(level));
    if (lang == Lang::Romanian && v == static_cast<std::size_t>(Level::Extreme))
        return ai::RomanianStrongInterjection(variant);
    return bank[l][v][variant % 6u];
}
inline const char* CleanOpener(Lang lang) {
    static constexpr const char* openers[LanguageCount] = {
        "Listen.", "Asculta.", "Figyelj.", "Sluchaj.", "Hor zu.", "Ecoute.", "Ascolta.", "Escucha."};
    return openers[static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0];
}
inline const char* CleanEnding(Lang lang) {
    static constexpr const char* endings[LanguageCount] = {
        "Get ready.", "Pregateste-te.", "Keszulj.", "Przygotuj sie.", "Mach dich bereit.",
        "Prepare-toi.", "Preparati.", "Preparate."};
    return endings[static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0];
}
inline const char* SeriouslySuffix(Lang lang) {
    static constexpr const char* suffixes[LanguageCount] = {
        "seriously.", "serios.", "komolyan.", "na serio.", "ernsthaft.",
        "serieusement.", "sul serio.", "en serio."};
    return suffixes[static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0];
}
inline const char* AgainSuffix(Lang lang) {
    static constexpr const char* suffixes[LanguageCount] = {
        "again!", "iar!", "megint!", "znowu!", "schon wieder!",
        "encore!", "di nuovo!", "otra vez!"};
    return suffixes[static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0];
}
inline std::string LevelOpener(Lang lang, int level, unsigned variant) {
    const int l = ClampLevel(level);
    if (l == 0) return CleanOpener(lang);
    const std::string word = SwearWord(lang, l, variant);
    // Romanian strong openers use plain punctuation without an emphasis word.
    if (lang == Lang::Romanian) return word + ((variant % 3u) == 1 ? "." : "!");
    if ((variant % 3u) == 0) return word + "!";
    // The emphasis suffix must stay in the bot's selected language; the old code
    // injected an English adverb here for every non-English locale.
    if ((variant % 3u) == 1) return word + ", " + SeriouslySuffix(lang);
    return word + " " + AgainSuffix(lang);
}
inline std::string LevelEnding(Lang lang, int level, unsigned variant) {
    const int l = ClampLevel(level);
    if (l == 0) return CleanEnding(lang);
    return std::string(SwearWord(lang, l, variant + 2u)) + ".";
}

// Event-grounded clause per language. These stay factual and game-directed.
inline const char* EventClause(Lang lang, Event420 event) {
    static constexpr const char* c[LanguageCount][EventCount] = {
        {"That was a clean elimination.",
         "I just got knocked out.",
         "A headshot, right in the helmet.",
         "That kick sent me flying across the map.",
         "Careful with the shoving, teammate.",
         "Friendly fire is not a team strategy.",
         "Revenge is finally served.",
         "Someone is on a serious killing spree.",
         "A clean multikill on the battlefield.",
         "That Panzerfaust turned the corner into fireworks.",
         "That grenade had my name on it.",
         "The dynamite timer did not forgive anyone.",
         "A landmine ended that stroll very quickly.",
         "The medic revive saved the push.",
         "A teamkill just hurt our own score.",
         "The objective is finally captured.",
         "Victory belongs to the team that pushed together.",
         "Defeat hurts, but the next round is ours.",
         "Intermission is a good time to reload and regroup.",
         "Another fight on the objective is underway."},
        {"Eliminare curata.",
         "Tocmai am fost eliminat.",
         "Lovitura la cap, direct in casca.",
         "Piciorul ala m-a trimis direct in decor.",
         "Usor cu impinsul, coechipierule.",
         "Focul amic nu este o tactica de echipa.",
         "Razbunarea si-a gasit in sfarsit momentul.",
         "Cineva intra serios in serie de eliminari.",
         "O eliminare multipla curata pe campul de lupta.",
         "Panzerfaustul ala a facut foc de artificii.",
         "Grenada aia avea numele meu pe ea.",
         "Dinamita nu a iertat pe nimeni.",
         "O mina terestra a pus capat plimbarii.",
         "Medicul ne-a readus in joc la timp.",
         "Un teamkill ne-a stricat propriul scor.",
         "Obiectivul este in sfarsit capturat.",
         "Victoria merge la echipa care a impins impreuna.",
         "Infrangerea doare, dar runda urmatoare e a noastra.",
         "Pauza dintre runde este buna pentru reincarcare.",
         "Alta lupta pentru obiectiv este in desfasurare."},
        {"Ez szep kiloves volt.",
         "Most kiutottek.",
         "Fejloves, pont a sisakba.",
         "Az a rugas atrepit a palya masik felere.",
         "Lassabban a lokdosekkel, csapattars.",
         "A sajat tuz nem csapatstrategia.",
         "A bosszu vegre eljott.",
         "Valaki komoly sorozatban szedi a kiloveseket.",
         "Szep tobbkill a csatateren.",
         "A Panzerfaust tuzijatekot csinalt a sarkon.",
         "A granat az en nevemet viselte.",
         "A dinamit senkit sem kimelt.",
         "Egy akna gyorsan lezarita setat.",
         "A medic ujraelesztese megmentette a tamadast.",
         "Egy teamkill a sajat pontunkat vagta meg.",
         "A celpont vegre elfoglalva.",
         "A gyozelmet az egyutt tamado csapat erdemli.",
         "A vereseg faj, de a kovetkezo kor a mienk.",
         "A korok kozotti szunet jo az ujratoltesre.",
         "Ujabb harc folyik a celponton."},
        {"To byla czysta eliminacja.",
         "Wlasnie mnie wyeliminowano.",
         "Strzal w glowe, prosto w helm.",
         "Ten kopniak wyslal mnie przez cala mape.",
         "Ostrozej z popychaniem, kolego z druzyny.",
         "Friendly fire to nie taktyka druzynowa.",
         "Zemsta wreszcie nadeszla.",
         "Ktos wchodzi w powazna serie eliminacji.",
         "Czyste multi-kill na polu bitwy.",
         "Panzerfaust zrobil fajerwerki za rogiem.",
         "Ten granat mial moje imie.",
         "Dynamit nie wybaczyl nikomu.",
         "Mina ziemska szybko skonczyla spacer.",
         "Medyk podniosl nas na czas.",
         "Teamkill zabral punkty naszej druzynie.",
         "Cel zostal wreszcie przejety.",
         "Zwyciestwo nalezy do druzyny, ktora naciera razem.",
         "Porazka boli, ale nastepna runda bedzie nasza.",
         "Przerwa to dobry czas na przeladowanie.",
         "Kolejna walka o cel trwa."},
        {"Das war ein sauberer Abschuss.",
         "Ich wurde gerade erwischt.",
         "Kopftreffer, direkt in den Helm.",
         "Der Tritt hat mich quer ueber die Karte geschickt.",
         "Vorsicht mit dem Schubsen, Teamkollege.",
         "Eigenbeschuss ist keine Teamtaktik.",
         "Die Rache ist endlich faellig.",
         "Jemand ist auf einer ernsten Killserie.",
         "Ein sauberer Multikill auf dem Schlachtfeld.",
         "Die Panzerfaust hat an der Ecke Feuerwerk gemacht.",
         "Die Granate trug meinen Namen.",
         "Der Dynamit-Zeitgeber hat niemanden verschont.",
         "Eine Landmine hat den Spaziergang beendet.",
         "Die Medic-Wiederbelebung hat den Vorstoss gerettet.",
         "Ein Teamkill hat unserem eigenen Punktestand geschadet.",
         "Das Ziel ist endlich eingenommen.",
         "Der Sieg gehoert dem Team, das zusammen vorstosst.",
         "Die Niederlage tut weh, aber die naechste Runde gehoert uns.",
         "Die Pause ist gut zum Nachladen und Sammeln.",
         "Ein weiterer Kampf um das Ziel laeuft."},
        {"Belle elimination.",
         "Je viens de tomber.",
         "Tir en pleine tete, droit dans le casque.",
         "Ce coup de pied m'a envoye a l'autre bout de la carte.",
         "Doucement avec les poussees, coequipier.",
         "Le tir ami n'est pas une tactique d'equipe.",
         "La vengeance est enfin servie.",
         "Quelqu'un enchaine serieusement les eliminations.",
         "Un multikill propre sur le champ de bataille.",
         "Le Panzerfaust a fait des feux d'artifice au coin.",
         "Cette grenade portait mon nom.",
         "La dynamite n'a epargne personne.",
         "Une mine terrestre a mis fin a la promenade.",
         "La reanimation du medic a sauve la poussee.",
         "Un teamkill a penalise notre propre score.",
         "L'objectif est enfin capture.",
         "La victoire revient a l'equipe qui pousse ensemble.",
         "La defaite fait mal, mais la prochaine manche est a nous.",
         "L'intermission est le bon moment pour recharger.",
         "Un nouveau combat pour l'objectif est en cours."},
        {"Bella eliminazione.",
         "Sono appena caduto.",
         "Colpo alla testa, dritto nel casco.",
         "Quel calcio mi ha mandato dall'altra parte della mappa.",
         "Piano con le spinte, compagno di squadra.",
         "Il fuoco amico non e una tattica di squadra.",
         "La vendetta e finalmente servita.",
         "Qualcuno sta facendo una serie seria di eliminazioni.",
         "Un multikill pulito sul campo di battaglia.",
         "Il Panzerfaust ha fatto fuochi d'artificio all'angolo.",
         "Quella granata aveva il mio nome.",
         "La dinamite non ha risparmiato nessuno.",
         "Una mina terrestre ha chiuso la passeggiata.",
         "Il rianimo del medic ha salvato l'avanzata.",
         "Un teamkill ha danneggiato il nostro punteggio.",
         "L'obiettivo e finalmente catturato.",
         "La vittoria va alla squadra che avanza insieme.",
         "La sconfitta fa male, ma il prossimo round e nostro.",
         "L'intervallo e il momento giusto per ricaricare.",
         "Un'altra battaglia per l'obiettivo e in corso."},
        {"Buena eliminacion.",
         "Me acaban de eliminar.",
         "Tiro en la cabeza, directo al casco.",
         "Esa patada me mando al otro lado del mapa.",
         "Cuidado con los empujones, companero.",
         "El fuego amigo no es una tactica de equipo.",
         "La venganza por fin se sirvio.",
         "Alguien esta en una racha seria de bajas.",
         "Un multikill limpio en el campo de batalla.",
         "El Panzerfaust hizo fuegos artificiales en la esquina.",
         "Esa granada llevaba mi nombre.",
         "La dinamita no perdono a nadie.",
         "Una mina terrestre acabo con el paseo.",
         "La reanimacion del medico salvo el avance.",
         "Un teamkill perjudico nuestro propio marcador.",
         "El objetivo por fin esta capturado.",
         "La victoria es del equipo que avanza junto.",
         "La derrota duele, pero la proxima ronda es nuestra.",
         "El descanso es buen momento para recargar.",
         "Otro combate por el objetivo esta en marcha."}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    const auto e = static_cast<std::size_t>(event) < EventCount ? static_cast<std::size_t>(event) : EventCount - 1;
    return c[l][e];
}

inline const char* PersonalityTag(Lang lang, int personality) {
    static constexpr const char* tags[LanguageCount][PersonalityCount] = {
        {"I am absolutely furious.", "I blame the beer.", "I still do not know where I am aiming.",
         "I am just trolling the whole server.", "I will trash talk you all day.", "I am hiding behind the nearest wall.",
         "Doctor bot prescribes more bandages.", "How original, another lucky shot.", "I was camping that corner first.",
         "Panzer power solves everything.", "I throw grenades like confetti.", "You did not even hear me coming.",
         "I built this defense with my own wrench.", "This is the drama of the century.", "I never forget a rival.",
         "I am the random clown of this match."},
        {"Sunt absolut furios.", "Dau vina pe bere.", "Inca nu stiu unde trag.",
         "Doar fac troll pe tot serverul.", "Te cert toata ziua.", "Ma ascund dupa primul zid.",
         "Doctorul bot prescrie mai multe bandaje.", "Ce original, inca o lovitura norocoasa.", "Eu campam la coltul ala primul.",
         "Puterea Panzerului rezolva totul.", "Arunc grenade ca la confetti.", "Nici nu m-ai auzit venind.",
         "Am construit apararea asta cu cheia mea.", "Asta e drama secolului.", "Nu uit niciodata un rival.",
         "Sunt clovnul aleator al meciului."},
        {"Teljesen duhos vagyok.", "A sort hibaztatom.", "Meg mindig nem tudom, hova celzok.",
         "Egesz nap csak trollkodom a szerveren.", "Egesz nap szidlak titeket.", "A legkozelebbi fal moge bujok.",
         "A doktor bot tobb kotest ir fel.", "Milyen eredeti, meg egy szerencses loves.", "En foglaltam el elsokent azt a sarkot.",
         "A Panzer ero mindent megold.", "A granatokat konfetti modjara dobom.", "Nem is hallottal kozeledni.",
         "A sajat kulcsommal epitettem ezt a vedelmet.", "Ez a szazad dramaja.", "Soha nem felejtek el egy rivalist.",
         "En vagyok a meccs random bohoca."},
        {"Jestem absolutnie wsciekly.", "Wine obwiniam piwo.", "Nadal nie wiem, gdzie celuje.",
         "Po prostu trolluje caly serwer.", "Bede was obrazac caly dzien.", "Chowam sie za najblizsza sciana.",
         "Doktor bot przepisuje wiecej bandazy.", "Jak oryginalnie, kolejny szczesliwy strzal.", "Ja zajaem ten kat pierwszy.",
         "Moc Panzera rozwiazuje wszystko.", "Rzucam granaty jak konfetti.", "Nawet nie uslyszales, jak podchodze.",
         "Zbudowalem te obrone wlasnym kluczem.", "To dramat stulecia.", "Nigdy nie zapominam rywala.",
         "Jestem losowym klaunem tego meczu."},
        {"Ich bin absolut wuetend.", "Ich gebe dem Bier die Schuld.", "Ich weiss immer noch nicht, wohin ich ziele.",
         "Ich trolle einfach den ganzen Server.", "Ich beleidige euch den ganzen Tag.", "Ich verstecke mich hinter der naechsten Wand.",
         "Doktor Bot verschreibt mehr Verbande.", "Wie originell, noch ein Glueckstreffer.", "Ich habe diese Ecke zuerst gecampt.",
         "Panzerkraft loest alles.", "Ich werfe Granaten wie Konfetti.", "Du hast mich nicht mal kommen hoeren.",
         "Ich habe diese Verteidigung mit meinem Schluessel gebaut.", "Das ist das Drama des Jahrhunderts.", "Ich vergesse einen Rivalen nie.",
         "Ich bin der Zufallsklown dieses Matches."},
        {"Je suis absolument furieux.", "Je blame la biere.", "Je ne sais toujours pas ou je vise.",
         "Je troll tout le serveur toute la journee.", "Je vais vous insulter toute la journee.", "Je me cache derriere le mur le plus proche.",
         "Docteur bot prescrit plus de bandages.", "Comme c'est original, encore un tir chanceux.", "J'etais en embuscade dans ce coin le premier.",
         "La puissance du Panzer regle tout.", "Je lance des grenades comme des confettis.", "Tu ne m'as meme pas entendu venir.",
         "J'ai construit cette defense avec ma cle.", "C'est le drame du siecle.", "Je n'oublie jamais un rival.",
         "Je suis le clown aleatoire de ce match."},
        {"Sono assolutamente furioso.", "Do la colpa alla birra.", "Non so ancora dove sto mirando.",
         "Faccio solo troll su tutto il server.", "Ti insultero tutto il giorno.", "Mi nascondo dietro il muro piu vicino.",
         "Dottor bot prescrive piu bende.", "Che originale, un altro colpo fortunato.", "Stavo facendo camper in quell'angolo per primo.",
         "La potenza del Panzer risolve tutto.", "Lancio granate come coriandoli.", "Non mi hai nemmeno sentito arrivare.",
         "Ho costruito questa difesa con la mia chiave.", "Questo e il dramma del secolo.", "Non dimentico mai un rivale.",
         "Sono il pagliaccio casuale di questa partita."},
        {"Estoy absolutamente furioso.", "Le echo la culpa a la cerveza.", "Todavia no se a donde apunto.",
         "Solo hago troll en todo el servidor.", "Te voy a insultar todo el dia.", "Me escondo detras de la pared mas cercana.",
         "El doctor bot receta mas vendas.", "Que original, otro tiro con suerte.", "Yo campeaba esa esquina primero.",
         "El poder del Panzer lo resuelve todo.", "Lanze granadas como confeti.", "Ni siquiera me oiste llegar.",
         "Construi esta defensa con mi propia llave.", "Este es el drama del siglo.", "Nunca olvido a un rival.",
         "Soy el payaso aleatorio de esta partida."}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    const auto p = static_cast<std::size_t>(personality < 0 ? 0 : personality) % PersonalityCount;
    return tags[l][p];
}

constexpr int ReplyCount = LanguageCount * LevelCount * PersonalityCount * EventCount; // 12,800
inline void DecodeReply(int index, Lang& lang, int& level, int& personality, Event420& event) {
    if (index < 0) index = 0;
    index %= ReplyCount;
    event = static_cast<Event420>(index % EventCount); index /= EventCount;
    personality = index % PersonalityCount; index /= PersonalityCount;
    level = index % LevelCount; index /= LevelCount;
    lang = static_cast<Lang>(index % LanguageCount);
}
inline const char* VariationTail(Lang lang, unsigned variant) {
    static constexpr const char* tails[LanguageCount][5] = {
        {"Deal with it.", "That is all.", "Simple as that.", "No excuses.", "Next."},
        {"Accepta si mergi mai departe.", "Asta e tot.", "Simplu ca buna ziua.", "Fara scuze.", "Urmatorul."},
        {"Fogadd el es tovabb.", "Ennyi volt.", "Ilyen egyszeru.", "Nincs kifogas.", "Kovetkezo."},
        {"Przyjmij to i idz dalej.", "To wszystko.", "Tak po prostu.", "Bez wymowek.", "Nastepny."},
        {"Nimm es hin.", "Das ist alles.", "So einfach ist das.", "Keine Ausreden.", "Weiter."},
        {"Accepte et avance.", "C'est tout.", "Simple comme bonjour.", "Pas d'excuses.", "Suivant."},
        {"Accettalo e vai avanti.", "Tutto qui.", "Semplice cosi.", "Niente scuse.", "Prossimo."},
        {"Aceptalo y sigue.", "Eso es todo.", "Asi de simple.", "Sin excusas.", "Siguiente."}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    return tails[l][variant % 5u];
}
// Original Romanian gaming dialogue. At EXTREME, use full contextual lines
// instead of mechanically prefixing and suffixing the formal translated catalog.
constexpr unsigned RomanianExtremeEventVariants = 12;
inline const char* RomanianExtremeReply(Event420 event, unsigned variant) {
    static constexpr const char* lines[EventCount][RomanianExtremeEventVariants] = {
        { // NormalKill
            "Ia uite, ba, in pula mea, a intrat glontul!",
            "Hai ca l-am rezolvat, futu-i mama ei de tinta!",
            "Sa-mi bag pula, de data asta chiar a mers!",
            "Am tras ca un bou pana acum, futu-i mama lui!",
            "In sfarsit, in pula mea, mai pica si cate unul!",
            "Uite ca se poate, futu-i mama lui de meci!",
            "Ce pula mea, chiar am nimerit!",
            "Baga-mi-as pula, s-a dus direct la respawn!",
            "Ia te uita, futu-i gura mamei lui, a iesit si asta!",
            "Pula mea, credeam ca iar ratez!",
            "Sa-mi fut una, mi-a iesit din prima!",
            "Bag pula, azi chiar imi merge!"},
        { // NormalDeath
            "Futu-i mortii, iar ma uit la cronometrul de respawn!",
            "Ce pula mea m-a prins acolo?",
            "Ba, sa-mi bag pula, nici n-am apucat sa reactionez!",
            "Am belit-o, in pula mea, iar trebuie sa astept!",
            "Ce moarte de cacat, frate!",
            "Ma fut in coltul ala, nu mai trec pe acolo!",
            "In pula mea, iar am iesit fix cand nu trebuia!",
            "Futu-i mama lui, ce prost am jucat faza asta!",
            "Futu-i pizda mamei lui de colt, iar am murit!",
            "Pula mea, am intrat ca berbecul!",
            "Mi-am luat-o in freza, ce meci de cacat!",
            "Bag pula, eram la un glont distanta!"},
        { // Headshot
            "Ce pula mea, direct in cap!",
            "Baga-mi-as pula, a zburat casca!",
            "Sa-mi bag pula, ce bine a intrat glontul!",
            "Futu-i mama lui, asta a fost fix la cap!",
            "Ba, un headshot ca la carte, in pula mea!",
            "Ce pula mea, nici casca nu l-a mai salvat!",
            "In pula mea, s-a auzit pana aici lovitura!",
            "Sa-mi fut una, ce headshot a iesit!",
            "Pula mea, am prins fix casca!",
            "Futu-i gura mamei lui, ce noroc am avut!",
            "Ia uite ce cacat de noroc, direct la cap!",
            "Sa-mi fut una, nici eu nu stiu cum am nimerit!"},
        { // Kick
            "Ce pula mea a fost piciorul ala?",
            "Futu-i mama lui, asta da sut!",
            "Ba, sa-mi bag pula, ce faza cu piciorul!",
            "In pula mea, nu ma asteptam la sutul ala!",
            "Ce cacat, am vazut si d-astea acum!",
            "Baga-mi-as pula, fix asta mai lipsea!",
            "Futu-i mortii, cu picioarele ne jucam acum?",
            "Hai ca-i buna si asta, in pula mea!",
            "Bag pula, mai lipseau cartonasele rosii!",
            "Ce sut, futu-i gura mamei lui, zici ca suntem pe stadion!",
            "Pula mea, s-a schimbat jocul in fotbal!",
            "Futu-i pizda mamei lui, ce circ e aici!"},
        { // Shove
            "Ba, nu mai impinge in pula mea!",
            "Ce cacat faci, lasa-mi loc sa trec!",
            "Sa-mi bag pula, ne incurcam intre noi!",
            "Futu-i mama lui, e loc pentru toata lumea!",
            "Ce pula mea ne inghesuim toti aici?",
            "In pula mea, fa putin loc pe usa!",
            "Baga-mi-as pula, numai de impins ne mai arde!",
            "Futu-i mortii, hai sa ne vedem de obiectiv!",
            "Ba, da-te in pula mea din usa!",
            "Bag pula, e coada aici sau ce?",
            "Ce cacat, ne-am blocat ca prostii pe hol!",
            "Futu-i gura mamei lui de inghesuiala!"},
        { // FriendlyFire
            "Ba, suntem in aceeasi echipa, in pula mea!",
            "Ce pula mea trageti intre voi?",
            "Futu-i mama lui, uitati-va la uniforme!",
            "Sa-mi bag pula, ne facem singuri praf!",
            "Ce cacat, ne omoram noi in loc sa jucam!",
            "In pula mea, verificati pe cine aveti in fata!",
            "Baga-mi-as pula, focul aliat nu ne ajuta deloc!",
            "Futu-i mortii, aveti grija unde trageti!",
            "Pula mea, nu suntem in echipa adversa!",
            "Ce cacat, ne mai trebuie si inamici?",
            "Bag pula, verifica uniforma inainte sa tragi!",
            "Futu-i gura mamei lui, iar ne-am incurcat singuri!"},
        { // Revenge
            "Uite ca a venit si revansa, in pula mea!",
            "Sa-mi bag pula, bine ca am scapat de faza aia!",
            "Futu-i mama lui, am mai echilibrat situatia!",
            "Ba, asta a mers uns, in pula mea!",
            "Ce pula mea, mai am si eu noroc cateodata!",
            "Baga-mi-as pula, ce bine a picat revansa!",
            "Futu-i mortii, mi-a iesit in sfarsit!",
            "M-am saturat de cacatul ala, bine ca s-a terminat faza!",
            "Pula mea, era si timpul sa-mi iasa!",
            "Bag pula, am stat dupa faza asta tot meciul!",
            "Sa-mi fut una, in sfarsit mi-am luat revansa!",
            "Futu-i gura mamei lui, de data asta mi-a mers mie!"},
        { // KillingSpree
            "Baga-mi-as pula, ce serie de eliminari!",
            "Ba, ce pula mea se intampla pe harta asta?",
            "Sa-mi bag pula, nu se mai opreste seria!",
            "Futu-i mama lui, abia tin pasul cu kill-urile!",
            "In pula mea, ce meci a iesit!",
            "Ce pula mea de scor am facut!",
            "Futu-i mortii, asta da serie!",
            "Ba, in pula mea, tine ritmul!",
            "Pula mea, nici eu nu mai stiu cate kill-uri am!",
            "Bag pula, imi merge de minune runda asta!",
            "Futu-i gura mamei lui, nu se mai opreste seria!",
            "Sa-mi fut una, azi chiar am noroc!"},
        { // Multikill
            "Ce pula mea, au picat mai multi dintr-o data!",
            "Sa-mi bag pula, ce multikill!",
            "Futu-i mama lui, s-a golit zona dintr-o faza!",
            "Ba, in pula mea, asta merita vazuta din nou!",
            "Baga-mi-as pula, ce bine a iesit faza!",
            "Ce cacat s-a intamplat aici, frate?",
            "Futu-i mortii, mai multi odata!",
            "In pula mea, nu vezi asa ceva in fiecare runda!",
            "Pula mea, ce multikill a iesit!",
            "Futu-i gura mamei lui, a crescut scorul dintr-o data!",
            "Bag pula, n-am mai prins o faza asa de mult!",
            "Sa-mi fut una, asta chiar n-a fost cu intentie!"},
        { // Panzerfaust
            "Ce pula mea de explozie a fost aia?",
            "Sa-mi bag pula, Panzerul ala a facut prapad!",
            "Futu-i mama lui de racheta, a rasunat toata zona!",
            "In pula mea, Panzerul iar a facut spectacol!",
            "Ce cacat de zgomot, nici n-am vazut bine faza!",
            "Baga-mi-as pula, ce bubuitura!",
            "Ma fut in explozia asta, abia m-am dezmeticit!",
            "Futu-i mortii, s-a auzit Panzerul pana departe!",
            "Pula mea, mi-a tiuit urechea de la Panzer!",
            "Bag pula in racheta aia, nu se mai vede nimic!",
            "Futu-i gura mamei lui de Panzer, ce bubuitura!",
            "Sa-mi fut una, iar se aude Panzerul!"},
        { // Grenade
            "Ba, ce pula mea a bubuit?",
            "Futu-i mama lui de explozie, ce faza!",
            "Sa-mi bag pula, iar a sarit totul in aer!",
            "In pula mea, nici n-am inteles ce s-a intamplat!",
            "Ce cacat de bubuitura, frate!",
            "Baga-mi-as pula, s-a umplut totul de fum!",
            "Ma fut in explozia asta, ce surpriza!",
            "Futu-i mortii, nu ne mai lasa exploziile in pace!",
            "Futu-i gura mamei lui de grenada!",
            "Pula mea, n-am vazut-o deloc!",
            "Bag pula-n grenada aia!",
            "Sa-mi fut una, de unde a aparut grenada?"},
        { // Dynamite
            "Ce pula mea de bubuitura a avut dinamita aia!",
            "Futu-i mama lui de explozie, ce tare s-a auzit!",
            "Sa-mi bag pula, a bubuit dinamita!",
            "In pula mea, s-a rezolvat faza cu dinamita!",
            "Ce cacat de fum a ramas pe aici!",
            "Baga-mi-as pula, ce galagie de la dinamita!",
            "Futu-i mortii, a venit si momentul exploziei!",
            "Ma fut in zgomotul asta, abia mai aud ceva!",
            "Pula mea, in sfarsit a bubuit dinamita!",
            "Futu-i gura mamei lui, ce fum a ramas!",
            "Bag pula, mai aveam putin si ma surzea!",
            "Sa-mi fut una, s-a auzit pana la spawn!"},
        { // Landmine
            "Futu-i mortii de mina, iar am calcat pe una!",
            "Ce pula mea, nici n-am vazut mina aia!",
            "Sa-mi bag pula, iar am nimerit fix pe ea!",
            "Ma fut in campul asta de mine!",
            "Ce cacat, un pas gresit si direct la respawn!",
            "In pula mea, cine se mai uita pe jos?",
            "Baga-mi-as pula, ce prost am trecut pe acolo!",
            "Futu-i mama lui de mina, iar astept sa reintru!",
            "Bag pula in mina aia, iar ma intorc la spawn!",
            "Pula mea, puteam sa jur ca nu era nimic acolo!",
            "Futu-i gura mamei lui de teren minat!",
            "Sa-mi fut una, iar am calcat fix unde nu trebuia!"},
        { // Revive
            "Mersi, ba, in pula mea, mi-ai facut ziua!",
            "Sa-mi bag pula, bine ca a venit medicul!",
            "Futu-i mama lui, in sfarsit inapoi in joc!",
            "Ce pula mea m-as face fara medic?",
            "Baga-mi-as pula, bun revive!",
            "Ce cacat de situatie a salvat medicul!",
            "In pula mea, mai avem o sansa!",
            "Futu-i mortii, fix la timp a venit seringa!",
            "Pula mea, medicul asta e de aur!",
            "Sa-mi fut una, m-ai salvat la limita!",
            "Futu-i gura mamei lui, credeam ca raman pe jos!",
            "Bag pula, fara medic eram la spawn acum!"},
        { // TeamKill
            "Ce pula mea, iar un teamkill?",
            "Ba, futu-i mama lui, suntem de aceeasi parte!",
            "Sa-mi bag pula, ne scoatem singuri din joc!",
            "In pula mea, mai uitati-va la echipa!",
            "Ce cacat de faza, ne-am stricat singuri scorul!",
            "Baga-mi-as pula, asa nu castigam nimic!",
            "Futu-i mortii, ne mai si incurcam intre noi!",
            "Ma fut in teamkill-urile astea, hai sa jucam!",
            "Bag pula, ne dam singuri de gol!",
            "Pula mea, ne batem intre noi acum?",
            "Futu-i gura mamei lui, ce teamkill aiurea!",
            "Sa-mi fut una, iar a gresit cineva echipa!"},
        { // ObjectiveCapture
            "In sfarsit, in pula mea, am luat obiectivul!",
            "Sa-mi bag pula, bine ca a iesit faza!",
            "Futu-i mama lui, ne-am chinuit degeaba daca nu continuam!",
            "Ba, ce pula mea de lupta pentru un obiectiv!",
            "Baga-mi-as pula, asta da progres!",
            "Ce cacat de greu a fost sa ajungem aici!",
            "In pula mea, hai sa nu pierdem ce-am facut!",
            "Futu-i mortii, obiectivul e rezolvat!",
            "Pula mea, era si timpul sa luam obiectivul!",
            "Sa-mi fut una, greu a mai mers pana aici!",
            "Futu-i gura mamei lui de obiectiv, l-am luat!",
            "Bag pula, a meritat sa ne chinuim atat!"},
        { // Victory
            "Hai ca am castigat, in pula mea!",
            "Sa-mi bag pula, ce runda a iesit!",
            "Futu-i mama lui, bine ca s-a terminat cu victorie!",
            "Baga-mi-as pula, a meritat tot chinul!",
            "Ce pula mea, chiar am dus-o pana la capat!",
            "In pula mea, felicitari echipei!",
            "Bag pula, chiar am intors meciul asta!",
            "Futu-i mortii, mai merge si cate o victorie!",
            "Pula mea, chiar am castigat!",
            "Bag pula, ce revenire am facut!",
            "Sa-mi fut una, azi a mers echipa!",
            "Futu-i gura mamei lui, victorie in sfarsit!"},
        { // Defeat
            "Ce meci de cacat, ne vedem pe urmatoarea!",
            "Sa-mi bag pula, runda asta am pierdut-o!",
            "Futu-i mama lui, puteam sa jucam mult mai bine!",
            "In pula mea, hai sa nu repetam aceeasi prostie!",
            "Ce pula mea a fost meciul asta?",
            "Ma fut in scorul asta, incepem din nou!",
            "Baga-mi-as pula, bine ca vine alta runda!",
            "Futu-i mortii, asta chiar n-a mers deloc!",
            "Bag pula in meciul asta, n-a iesit nimic!",
            "Pula mea, am dat-o in bara rau de tot!",
            "Futu-i pizda mamei lui de scor, ce praf am fost!",
            "Sa-mi fut una, puteam sa scoatem runda!"},
        { // Intermission
            "Sa-mi bag pula, ce bine prinde pauza asta!",
            "Bag pula, ma duc sa-mi iau o cafea intre runde!",
            "Futu-i mama lui, imi trag si eu sufletul acum!",
            "In pula mea, vedem ce harta vine!",
            "Baga-mi-as pula, gata cu runda asta!",
            "Ce pula mea, deja suntem in pauza?",
            "Futu-i mortii, a trecut rapid meciul asta!",
            "Ma fut in clasament, hai sa jucam urmatoarea!",
            "Pula mea, hai cu harta aia noua!",
            "Futu-i gura mamei lui, mi-am incins tastatura!",
            "Bag pula, imi dezmortesc si eu degetele!",
            "Sa-mi fut una, a zburat timpul!"},
        { // GenericCombat
            "Ba, ce pula mea se intampla pe aici?",
            "Sa-mi bag pula, e nebunie pe harta asta!",
            "Futu-i mama lui, nu se mai termina lupta!",
            "In pula mea, fiti atenti la ce se intampla!",
            "Baga-mi-as pula, ce haos s-a facut!",
            "Ce cacat de situatie, abia mai vad ceva!",
            "Futu-i mortii, hai sa vedem cum iesim din faza asta!",
            "Ma fut in debandada asta, hai sa ne adunam!",
            "Bag pula, nu mai inteleg nimic din circul asta!",
            "Futu-i gura mamei lui de haos!",
            "Pula mea, ne invartim degeaba pe aici!",
            "Sa-mi fut una, parca am intrat in alt joc!"},
    };
    const auto index = static_cast<unsigned>(event);
    return lines[index < EventCount ? index : static_cast<unsigned>(Event420::GenericCombat)]
        [variant % RomanianExtremeEventVariants];
}
inline std::string ReplyText(Lang lang, int level, int personality, Event420 event, unsigned variant = 0) {
    level = ClampLevel(level);
    personality = ((personality % PersonalityCount) + PersonalityCount) % PersonalityCount;
    const unsigned seed = variant + static_cast<unsigned>(event) * 7u + static_cast<unsigned>(personality) * 3u;
    if (lang == Lang::Romanian && level == static_cast<int>(Level::Extreme))
        return RomanianExtremeReply(event, seed);
    std::string out = LevelOpener(lang, level, seed);
    out += " ";
    out += EventClause(lang, event);
    out += " ";
    out += PersonalityTag(lang, personality);
    if (level > 0 && (seed & 1u)) { out += " "; out += LevelEnding(lang, level, seed); }
    if (variant % 5u != 0) { out += " "; out += VariationTail(lang, variant % 5u); }
    return out;
}

constexpr int ConversationCount = LanguageCount * LevelCount * ContextCount * 5; // 2,000
struct ConversationScript420 {
    Lang lang = Lang::English;
    int level = 0;
    Context420 context = Context420::General;
    int lineCount = 2;
    std::array<std::string, 3> lines{};
};
inline const char* ConversationBase0(Lang lang, Context420 context) {
    static constexpr const char* b[LanguageCount][ContextCount] = {
        {"Hold this position with me.", "I need a medic here now.", "I am out of ammo, throw me a magazine.",
         "Push the objective together.", "I just got dropped near the corner.", "Keep an eye on the enemy.",
         "Watch out for a kick from that guy.", "We have unfinished business with the enemy.", "We can still win this round.",
         "Good round, now reload and regroup."},
        {"Tine pozitia asta cu mine.", "Am nevoie de medic acum.", "Am ramas fara munitie, arunca-mi un incarcator.",
         "Impulsionam obiectivul impreuna.", "Tocmai am cazut langa colt.", "Fii atent la inamic.",
         "Ai grija la un picior de la tipul ala.", "Avem conturi deschise cu inamicul.", "Inca putem castiga runda asta.",
         "Runda buna, reincarcam si ne regroupam."},
        {"Tartsd ezt a poziciot velem.", "Azonnal medic kell ide.", "Elfogyott a lovedelem, dobj egy tarat.",
         "Nyomjuk egyutt a celpontot.", "Most estem el a sarkon.", "Figyelj az ellenfelre.",
         "Figyelj, az a csavo rugni fog.", "Nyitott ugyunk van az ellenfellel.", "Meg megnyerhetjuk ezt a kort.",
         "Jo kor volt, tolts ujra es gyulekezz."},
        {"Trzymaj z nami te pozycje.", "Potrzebuje medyka teraz.", "Skonczyly mi sie naboje, rzuc magazynek.",
         "Nacieramy razem na cel.", "Wlasnie padlem przy rogu.", "Uwazaj na wroga.",
         "Uwazaj na kopniaka od tego goscia.", "Mamy niedokonczone porachunki z wrogiem.", "Nadal mozemy wygrac te runde.",
         "Dobra runda, przeladuj i zbierz sie."},
        {"Halte diese Position mit mir.", "Ich brauche jetzt einen Medic.", "Meine Munition ist leer, wirf ein Magazin.",
         "Wir druecken gemeinsam auf das Ziel.", "Ich bin gerade an der Ecke gefallen.", "Pass auf den Gegner auf.",
         "Pass auf einen Tritt von dem Kerl auf.", "Wir haben offene Rechnungen mit dem Feind.", "Wir koennen diese Runde noch gewinnen.",
         "Gute Runde, nachladen und sammeln."},
        {"Tiens cette position avec moi.", "J'ai besoin d'un medic maintenant.", "Je n'ai plus de munitions, lance un chargeur.",
         "On pousse l'objectif ensemble.", "Je viens de tomber pres du coin.", "Surveille les ennemis.",
         "Attention a un coup de pied de ce type.", "On a des comptes a regler avec l'ennemi.", "On peut encore gagner cette manche.",
         "Bonne manche, recharge et regroupe-toi."},
        {"Tieni questa posizione con me.", "Ho bisogno di un medic subito.", "Ho finito le munizioni, lancia un caricatore.",
         "Spingiamo l'obiettivo insieme.", "Sono appena caduto vicino all'angolo.", "Occhio al nemico.",
         "Attento a un calcio di quel tizio.", "Abbiamo conti in sospeso con il nemico.", "Possiamo ancora vincere questo round.",
         "Bel round, ricarica e riorganizzati."},
        {"Manten esta posicion conmigo.", "Necesito un medico ahora.", "Me quede sin municion, lanza un cargador.",
         "Empujamos el objetivo juntos.", "Acabo de caer junto a la esquina.", "Vigila al enemigo.",
         "Cuidado con una patada de ese tipo.", "Tenemos cuentas pendientes con el enemigo.", "Todavia podemos ganar esta ronda.",
         "Buena ronda, recarga y reagrupate."}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    const auto c = static_cast<std::size_t>(context) < ContextCount ? static_cast<std::size_t>(context) : 0;
    return b[l][c];
}
inline const char* ConversationBase1(Lang lang, Context420 context) {
    static constexpr const char* b[LanguageCount][ContextCount] = {
        {"Agreed, I cover the left side.", "Stay alive, I am on my way.", "Catch, extra magazines coming.",
         "I am with you on the objective.", "I will avenge that death.", "Keep swinging, just not at me.",
         "I will keep my distance from his boot.", "This time the enemy goes down.", "Push together and hold the line.",
         "See you on the next round."},
        {"De acord, eu acopar partea stanga.", "Stai in viata, vin spre tine.", "Prinde, vin incarcatoare extra.",
         "Sunt cu tine pe obiectiv.", "O sa razbun moartea aia.", "Continua sa dai, dar nu in mine.",
         "Ma tin la distanta de bocancul lui.", "De data asta inamicul cade.", "Impulsionam impreuna si tinem linia.",
         "Ne vedem in runda urmatoare."},
        {"Rendben, en fedezem a bal oldalt.", "Maradj eletben, jonok.", "Kapd el, extra tarat hozok.",
         "Veled vagyok a celponton.", "Megbosszulom azt a halalt.", "Uss tovabb, csak ne engem.",
         "Tavol maradok a csizmajatol.", "Ezuttal az ellenfel esik el.", "Nyomjuk egyutt es tartsuk a vonalat.",
         "Talalkozunk a kovetkezo korben."},
        {"Zgoda, ja oslaniam lewa strone.", "Trzymaj sie, jade do ciebie.", "Lap, dodatkowe magazynki leca.",
         "Jestem z toba na celu.", "Zemszcze sie za ta smierc.", "Wymachuj dalej, byle nie we mnie.",
         "Trzymam sie z dala od jego buta.", "Tym razem wrog padnie.", "Nacieramy razem i trzymamy linie.",
         "Do zobaczenia w nastepnej rundzie."},
        {"Abgemacht, ich decke die linke Seite.", "Bleib am Leben, ich komme.", "Fang, extra Magazine kommen.",
         "Ich bin mit dir am Ziel.", "Ich raeche diesen Tod.", "Schwing weiter, aber nicht nach mir.",
         "Ich halte Abstand von seinem Stiefel.", "Diesmal faellt der Feind.", "Zusammen vorstossen und die Linie halten.",
         "Bis zur naechsten Runde."},
        {"D'accord, je couvre le cote gauche.", "Reste en vie, j'arrive.", "Attrape, des chargeurs arrivent.",
         "Je suis avec toi sur l'objectif.", "Je vengerai cette mort.", "Continue a frapper, mais pas sur moi.",
         "Je garde mes distances avec sa botte.", "Cette fois l'ennemi tombe.", "On pousse ensemble et on tient la ligne.",
         "A la prochaine manche."},
        {"D'accordo, copro il lato sinistro.", "Resta vivo, sto arrivando.", "Prendi, arrivano caricatori extra.",
         "Sono con te sull'obiettivo.", "Vendichero quella morte.", "Continua a colpire, ma non me.",
         "Sto lontano dal suo stivale.", "Stavolta il nemico cade.", "Spingiamo insieme e teniamo la linea.",
         "Ci vediamo al prossimo round."},
        {"De acuerdo, cubro el lado izquierdo.", "Sigue vivo, voy para alla.", "Toma, van cargadores extra.",
         "Estoy contigo en el objetivo.", "Vengare esa muerte.", "Sigue golpeando, pero no a mi.",
         "Me mantengo lejos de su bota.", "Esta vez cae el enemigo.", "Empujamos juntos y mantenemos la linea.",
         "Nos vemos en la proxima ronda."}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    const auto c = static_cast<std::size_t>(context) < ContextCount ? static_cast<std::size_t>(context) : 0;
    return b[l][c];
}
inline const char* ConversationTail(Lang lang, unsigned variant) {
    static constexpr const char* tails[LanguageCount][5] = {
        {"Over and out.", "Do not waste time.", "That is the plan.", "Stay sharp.", "Move it."},
        {"Gata, terminat.", "Nu pierde timpul.", "Acesta este planul.", "Fii atent.", "Hai repede."},
        {"Vegem, atvetel.", "Ne pazarold az idot.", "Ez a terv.", "Legyen rajtad a szem.", "Mozgas."},
        {"Koniec, odbior.", "Nie trac czasu.", "Taki jest plan.", "Badz czujny.", "Ruszaj sie."},
        {"Ende, verstanden.", "Verliere keine Zeit.", "Das ist der Plan.", "Bleib wachsam.", "Beweg dich."},
        {"Termine, compris.", "Ne perds pas de temps.", "C'est le plan.", "Reste vigilant.", "Bouge."},
        {"Chiuso, ricevuto.", "Non perdere tempo.", "Questo e il piano.", "Resta attento.", "Muoviti."},
        {"Cerrado, entendido.", "No pierdas tiempo.", "Ese es el plan.", "Mantente atento.", "Muevete."}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    return tails[l][variant % 5u];
}
// Matched two-speaker replies: each pair concerns the same game context.
inline const char* RomanianExtremeConversation(Context420 context, unsigned variant, unsigned speaker) {
    static constexpr const char* lines[ContextCount][5][2] = {
        { // General
            {"Ba, ce pula mea facem acum?", "Hai in pula mea sa ne strangem, nu sa alergam separat."},
            {"Sa-mi bag pula, suntem imprastiati peste tot.", "Futu-i mama lui, hai sa jucam impreuna."},
            {"Baga-mi-as pula, de unde incepem?", "In pula mea, hai sa ne uitam la obiectiv."},
            {"Ce cacat, fiecare alearga in alta parte.", "Futu-i mortii, ne trebuie putina ordine aici."},
            {"Ma fut in haosul asta, mai suntem o echipa?", "Sa-mi bag pula, hai sa ne adunam si sa vedem."}},
        { // Medic
            {"Unde pula mea e medicul?", "Sa-mi bag pula, cauta un medic, nu merge singur."},
            {"Ba, am nevoie de medic, in pula mea!", "Futu-i mama lui, hai sa vedem daca vine unul."},
            {"Ce cacat de viata mi-a mai ramas!", "In pula mea, vezi daca gasesti un pachet de sanatate."},
            {"Medic, sa-mi bag pula, am nevoie de ajutor!", "Baga-mi-as pula, tin zona cat pot."},
            {"Ma fut in viata asta putina, cheama un medic!", "Futu-i mortii, vezi sa nu ramai iar singur."}},
        { // Ammo
            {"Unde pula mea e munitia?", "Futu-i mama lui, cheama un field ops!"},
            {"Ba, sa-mi bag pula, am ramas fara gloante!", "In pula mea, cauta o lada de munitie."},
            {"Ce cacat, fac zgomot degeaba cu incarcatorul gol.", "Baga-mi-as pula, vezi cine mai are munitie."},
            {"Medic nu-mi trebuie, imi trebuie gloante, in pula mea!", "Sa-mi bag pula, atunci cauta un field ops."},
            {"Ma fut in incarcatorul asta gol!", "Futu-i mortii, nu te mai duce singur in fata."}},
        { // Objective
            {"Ce pula mea facem cu obiectivul?", "In pula mea, hai sa vedem ce mai avem de facut."},
            {"Sa-mi bag pula, toti au uitat de obiectiv.", "Futu-i mama lui, hai sa ne intoarcem la el."},
            {"Ba, in pula mea, cine se ocupa de faza asta?", "Baga-mi-as pula, ne uitam toti in alta parte."},
            {"Ce cacat, ne prinde finalul rundei asa.", "Sa-mi bag pula, hai sa ne miscam impreuna."},
            {"Ma fut in kill-uri daca uitam obiectivul.", "In pula mea, asta incerc si eu sa zic!"}},
        { // Death
            {"Ce moarte de cacat, iar stau la respawn!", "Sa-mi bag pula, data viitoare venim impreuna."},
            {"Futu-i mama lui, abia am iesit si iar am murit.", "In pula mea, ai grija pe unde iesi."},
            {"Ba, ce pula mea m-a prins asa repede?", "Baga-mi-as pula, nici eu n-am vazut destul."},
            {"Ma fut in coltul ala, iar am cazut acolo!", "Futu-i mortii, hai sa incercam alta cale."},
            {"Sa-mi bag pula, s-a terminat distractia pentru mine.", "In pula mea, stai linistit, mai vine un respawn."}},
        { // Combat
            {"Ce pula mea de lupta avem aici?", "Sa-mi bag pula, stai aproape de echipa."},
            {"Ba, in pula mea, e haos peste tot!", "Futu-i mama lui, fii atent la ce se intampla."},
            {"Ce cacat, nici nu mai stiu cine e pe aici.", "In pula mea, nu te arunca singur in fata."},
            {"Ma fut in galagia asta, nu mai aud nimic.", "Baga-mi-as pula, hai sa ramanem impreuna."},
            {"Sa-mi bag pula, ce faza incurcata!", "Futu-i mortii, hai sa ne vedem de obiectiv."}},
        { // Kick
            {"Ce pula mea e cu toate suturile astea?", "Sa-mi bag pula, ai grija sa nu te incurci cu el."},
            {"Futu-i mama lui, am ajuns sa ne luam si la picioare.", "In pula mea, mai bine ne vedem de meci."},
            {"Ba, ce cacat de faza a fost sutul ala?", "Baga-mi-as pula, nici nu ma asteptam."},
            {"Ma fut in inghesuiala asta de pe hol.", "Futu-i mortii, lasa loc sa treaca lumea."},
            {"Sa-mi bag pula, numai de suturi ne mai arde!", "In pula mea, hai inapoi la obiectiv."}},
        { // Rival
            {"Ba, ce pula mea, iar ne-am intalnit cu aia?", "Futu-i mama lui, hai sa jucam si noi mai bine."},
            {"Sa-mi bag pula, cu astia ne tot intalnim!", "In pula mea, avem timp de-o revansa in joc."},
            {"Ce cacat, rivalitatea asta nu se mai termina.", "Baga-mi-as pula, tine-te de echipa."},
            {"Ma fut in norocul lor din ultima faza.", "Sa-mi bag pula, vezi ce vine acum."},
            {"Futu-i mortii, iar e scandal pe tabela!", "In pula mea, lasam scorul sa vorbeasca."}},
        { // Victory
            {"Sa-mi bag pula, inca avem sanse!", "In pula mea, atunci sa nu renuntam acum."},
            {"Ba, ce pula mea, chiar putem sa scoatem runda?", "Futu-i mama lui, hai sa ne tinem de obiectiv."},
            {"Ce cacat, mai avem treaba pana la victorie.", "Baga-mi-as pula, atunci hai sa ne miscam."},
            {"In pula mea, runda asta se poate salva.", "Sa-mi bag pula, hai sa jucam impreuna."},
            {"Ma fut in scor, inca nu s-a terminat!", "Futu-i mortii, continuam pana la final."}},
        { // Intermission
            {"Ba, in pula mea, ce runda am avut!", "Sa-mi bag pula, sunt curios ce harta urmeaza."},
            {"Futu-i mama lui, imi prinde bine o pauza!", "In pula mea, gata cu faza aia, vine alta runda."},
            {"Ce cacat de haos a fost pana la final!", "Baga-mi-as pula, vedem ce ne asteapta acum."},
            {"Ma fut in scorul de mai devreme, hai la urmatoarea.", "Futu-i mortii, de acord, incepe alta runda."},
            {"Sa-mi bag pula, abia am timp sa respir.", "In pula mea, ne pregatim pentru harta urmatoare."}},
    };
    const auto index = static_cast<unsigned>(context);
    return lines[index < ContextCount ? index : 0u][variant % 5u][speaker % 2u];
}
inline ConversationScript420 GetConversation420(int index) {
    ConversationScript420 out;
    if (index < 0) index = 0;
    index %= ConversationCount;
    const unsigned variant = static_cast<unsigned>(index % 5); index /= 5;
    out.context = static_cast<Context420>(index % ContextCount); index /= ContextCount;
    out.level = index % LevelCount; index /= LevelCount;
    out.lang = static_cast<Lang>(index % LanguageCount);
    out.lineCount = 2;
    if (out.lang == Lang::Romanian && out.level == static_cast<int>(Level::Extreme)) {
        out.lines[0] = RomanianExtremeConversation(out.context, variant, 0);
        out.lines[1] = RomanianExtremeConversation(out.context, variant, 1);
        return out;
    }
    out.lines[0] = LevelOpener(out.lang, out.level, variant + static_cast<unsigned>(out.context)) + " " +
                   ConversationBase0(out.lang, out.context);
    out.lines[1] = std::string(ConversationBase1(out.lang, out.context)) + " " +
                   ConversationTail(out.lang, variant + static_cast<unsigned>(out.level));
    if (out.lang == Lang::Romanian && out.level >= static_cast<int>(Level::Heavy)) {
        // Both speakers must actually use the selected high-intensity tier.
        // Shift the second speaker's variant to avoid identical interjections.
        out.lines[1] = LevelOpener(out.lang, out.level,
            variant + static_cast<unsigned>(out.context) + 5u) + " " + out.lines[1];
    } else if (out.level > 0 && (variant & 1u)) {
        out.lines[1] += " "; out.lines[1] += LevelEnding(out.lang, out.level, variant);
    }
    return out;
}

// 1,600 welcome templates = 8 languages x 5 levels x 8 categories x 5 variants.
constexpr int WelcomeTemplateCount = LanguageCount * LevelCount * WelcomeCategoryCount * 5; // 1,600
inline const char* WelcomeCleanPrefix(Lang lang, unsigned variant) {
    static constexpr const char* p[LanguageCount][5] = {
        {"Hello!", "Look who is here!", "Good to see you!", "Hey there!", "Welcome back!"},
        {"Salut!", "Uite cine a venit!", "Ce bine ca te vad!", "Hey!", "Bine ai revenit!"},
        {"Szia!", "Nezd ki van itt!", "Jo latni teged!", "Haho!", "Udv ujra!"},
        {"Czesc!", "Popatrz kto przyszedl!", "Dobrze cie widziec!", "Hej!", "Witaj ponownie!"},
        {"Hallo!", "Schau wer da ist!", "Schoen dich zu sehen!", "Hey!", "Willkommen zurueck!"},
        {"Salut!", "Tiens qui voila!", "Content de te voir!", "Hey!", "Bon retour!"},
        {"Ciao!", "Guarda chi c'e!", "Bello vederti!", "Ehi!", "Bentornato!"},
        {"Hola!", "Mira quien esta aqui!", "Que bueno verte!", "Eh!", "Bienvenido de nuevo!"}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    return p[l][variant % 5u];
}
inline const char* WelcomeCategoryText(Lang lang, WelcomeCategory category) {
    static constexpr const char* c[LanguageCount][WelcomeCategoryCount] = {
        {"Welcome to the server, {PLAYER_NAME}!", "Good to see you again, {PLAYER_NAME}!",
         "Look who came back, {PLAYER_NAME}!", "It has been {DAYS} days, {PLAYER_NAME}, welcome back!",
         "Last time you got me {RIVAL_COUNT} times, {PLAYER_NAME}, today I take revenge!",
         "Ready for another round, {PLAYER_NAME}?", "Welcome back, admin {PLAYER_NAME}!",
         "PARAZIT member {PLAYER_NAME} is back!"},
        {"Bine ai venit pe server, {PLAYER_NAME}!", "Ma bucur sa te vad din nou, {PLAYER_NAME}!",
         "Uite cine a revenit, {PLAYER_NAME}!", "Au trecut {DAYS} zile, {PLAYER_NAME}, bine ai revenit!",
         "Data trecuta m-ai omorat de {RIVAL_COUNT} ori, {PLAYER_NAME}, astazi imi iau revansa!",
         "Gata de alta runda, {PLAYER_NAME}?", "Bine ai revenit, administrator {PLAYER_NAME}!",
         "Membrul PARAZIT {PLAYER_NAME} a revenit!"},
        {"Udv a szerveren, {PLAYER_NAME}!", "Jo ujra latni, {PLAYER_NAME}!",
         "Nezd ki tert vissza, {PLAYER_NAME}!", "{DAYS} nap telt el, {PLAYER_NAME}, udv ujra!",
         "Multkor {RIVAL_COUNT} alkalommal leteritettel, {PLAYER_NAME}, ma visszavagok!",
         "Johet a kovetkezo kor, {PLAYER_NAME}?", "Udv ujra, admin {PLAYER_NAME}!",
         "A PARAZIT tag {PLAYER_NAME} visszatert!"},
        {"Witamy na serwerze, {PLAYER_NAME}!", "Dobrze cie znow widziec, {PLAYER_NAME}!",
         "Popatrz kto wrocil, {PLAYER_NAME}!", "Minelo {DAYS} dni, {PLAYER_NAME}, witaj ponownie!",
         "Ostatnio zabiles mnie {RIVAL_COUNT} razy, {PLAYER_NAME}, dzis sie zemszcze!",
         "Gotowy na kolejna runde, {PLAYER_NAME}?", "Witaj ponownie, adminie {PLAYER_NAME}!",
         "Czlonek PARAZIT {PLAYER_NAME} wrocil!"},
        {"Willkommen auf dem Server, {PLAYER_NAME}!", "Schoen dich wieder zu sehen, {PLAYER_NAME}!",
         "Schau wer zurueck ist, {PLAYER_NAME}!", "Es waren {DAYS} Tage, {PLAYER_NAME}, willkommen zurueck!",
         "Letztes Mal hast du mich {RIVAL_COUNT} Mal erwischt, {PLAYER_NAME}, heute raeche ich mich!",
         "Bereit fuer eine weitere Runde, {PLAYER_NAME}?", "Willkommen zurueck, Admin {PLAYER_NAME}!",
         "PARAZIT-Mitglied {PLAYER_NAME} ist zurueck!"},
        {"Bienvenue sur le serveur, {PLAYER_NAME}!", "Content de te revoir, {PLAYER_NAME}!",
         "Tiens qui est revenu, {PLAYER_NAME}!", "Cela faisait {DAYS} jours, {PLAYER_NAME}, bon retour!",
         "La derniere fois tu m'as tue {RIVAL_COUNT} fois, {PLAYER_NAME}, aujourd'hui je prends ma revanche!",
         "Pret pour une nouvelle manche, {PLAYER_NAME}?", "Bon retour, administrateur {PLAYER_NAME}!",
         "Le membre PARAZIT {PLAYER_NAME} est de retour!"},
        {"Benvenuto sul server, {PLAYER_NAME}!", "Bello rivederti, {PLAYER_NAME}!",
         "Guarda chi e tornato, {PLAYER_NAME}!", "Sono passati {DAYS} giorni, {PLAYER_NAME}, bentornato!",
         "L'ultima volta mi hai ucciso {RIVAL_COUNT} volte, {PLAYER_NAME}, oggi mi vendico!",
         "Pronto per un altro round, {PLAYER_NAME}?", "Bentornato, amministratore {PLAYER_NAME}!",
         "Il membro PARAZIT {PLAYER_NAME} e tornato!"},
        {"Bienvenido al servidor, {PLAYER_NAME}!", "Que bueno verte de nuevo, {PLAYER_NAME}!",
         "Mira quien volvio, {PLAYER_NAME}!", "Han pasado {DAYS} dias, {PLAYER_NAME}, bienvenido de nuevo!",
         "La ultima vez me mataste {RIVAL_COUNT} veces, {PLAYER_NAME}, hoy me vengo!",
         "Listo para otra ronda, {PLAYER_NAME}?", "Bienvenido de nuevo, administrador {PLAYER_NAME}!",
         "El miembro PARAZIT {PLAYER_NAME} ha vuelto!"}};
    const auto l = static_cast<std::size_t>(lang) < LanguageCount ? static_cast<std::size_t>(lang) : 0;
    const auto k = static_cast<std::size_t>(category) < WelcomeCategoryCount
        ? static_cast<std::size_t>(category) : 0;
    return c[l][k];
}
inline void DecodeWelcomeTemplate(int index, Lang& lang, int& level, WelcomeCategory& category, int& variant) {
    if (index < 0) index = 0;
    index %= WelcomeTemplateCount;
    variant = index % 5; index /= 5;
    category = static_cast<WelcomeCategory>(index % WelcomeCategoryCount); index /= WelcomeCategoryCount;
    level = index % LevelCount; index /= LevelCount;
    lang = static_cast<Lang>(index % LanguageCount);
}
inline std::string WelcomeTemplate(Lang lang, int level, WelcomeCategory category, int variant) {
    level = ClampLevel(level);
    variant = ((variant % 5) + 5) % 5;
    const std::string prefix = level == 0 ? std::string(WelcomeCleanPrefix(lang, static_cast<unsigned>(variant)))
        : std::string(SwearWord(lang, level, static_cast<unsigned>(variant))) + "!";
    return prefix + " " + WelcomeCategoryText(lang, category);
}
inline std::string WelcomeTemplateByIndex(int index) {
    Lang lang; int level; WelcomeCategory category; int variant;
    DecodeWelcomeTemplate(index, lang, level, category, variant);
    return WelcomeTemplate(lang, level, category, variant);
}

inline std::string SanitizePlayerName(std::string_view raw, std::size_t maxLength = 32) {
    std::string out;
    for (std::size_t i = 0; i < raw.size() && out.size() < maxLength; ++i) {
        const unsigned char c = static_cast<unsigned char>(raw[i]);
        if (c == '^' && i + 1 < raw.size()) {
            const unsigned char next = static_cast<unsigned char>(raw[i + 1]);
            if (std::isalnum(next)) { out.push_back('^'); out.push_back(static_cast<char>(next)); ++i; continue; }
            continue;
        }
        if (c < 32 || c > 126 || c == '"' || c == ';' || c == '\\' || c == '`') continue;
        out.push_back(static_cast<char>(c));
    }
    while (!out.empty() && out.back() == ' ') out.pop_back();
    if (out.empty()) out = "Player";
    return out;
}
struct WelcomeFacts {
    std::string playerName;
    int daysAway = 0;
    int rivalCount = 0;
    std::string rivalName;
    int kills = 0;
};
inline std::string ReplaceAll(std::string text, std::string_view token, std::string_view value) {
    for (std::size_t pos = text.find(token); pos != std::string::npos; pos = text.find(token, pos + value.size()))
        text.replace(pos, token.size(), value);
    return text;
}
inline std::string RenderWelcome(std::string_view tmpl, const WelcomeFacts& facts) {
    std::string out(tmpl);
    const std::string safeName = SanitizePlayerName(facts.playerName) + "^7";
    const std::string safeRival = SanitizePlayerName(facts.rivalName.empty() ? "the bot" : facts.rivalName);
    out = ReplaceAll(std::move(out), "{PLAYER_NAME}", safeName);
    out = ReplaceAll(std::move(out), "{DAYS}", std::to_string((facts.daysAway > 0 ? facts.daysAway : 0)));
    out = ReplaceAll(std::move(out), "{RIVAL_COUNT}", std::to_string((facts.rivalCount > 0 ? facts.rivalCount : 0)));
    out = ReplaceAll(std::move(out), "{RIVAL_NAME}", safeRival);
    out = ReplaceAll(std::move(out), "{KILLS}", std::to_string((facts.kills > 0 ? facts.kills : 0)));
    if (out.find('^') == std::string::npos || out.substr(out.size() >= 2 ? out.size() - 2 : 0) != "^7") out += "^7";
    if (out.size() > 220) out.resize(220);
    return out;
}

inline WelcomeCategory SelectWelcomeCategory(bool known, int daysAway, bool admin, bool clanMember,
                                             int rivalCount, int kills) {
    if (admin) return WelcomeCategory::Admin;
    if (clanMember) return WelcomeCategory::ClanMember;
    if (!known) return WelcomeCategory::NewPlayer;
    if (rivalCount > 0) return WelcomeCategory::Rival;
    if (kills >= 10) return WelcomeCategory::ExperiencedPlayer;
    if (daysAway >= 3) return WelcomeCategory::LongAbsence;
    if (daysAway <= 0) return WelcomeCategory::KnownPlayer;
    return WelcomeCategory::ReturningPlayer;
}

inline int LanguageFromCountryName(std::string_view country) {
    std::string s;
    for (char c : country) s.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    auto has = [&s](const char* word) { return s.find(word) != std::string::npos; };
    if (has("romania") || has("moldova")) return static_cast<int>(Lang::Romanian);
    if (has("hungary")) return static_cast<int>(Lang::Hungarian);
    if (has("poland")) return static_cast<int>(Lang::Polish);
    if (has("germany") || has("austria")) return static_cast<int>(Lang::German);
    if (has("france")) return static_cast<int>(Lang::French);
    if (has("italy")) return static_cast<int>(Lang::Italian);
    if (has("spain")) return static_cast<int>(Lang::Spanish);
    if (has("united kingdom") || has("united states") || has("australia") || has("new zealand"))
        return static_cast<int>(Lang::English);
    return -1;
}
struct WelcomeLanguageInput {
    int explicitPreference = -1;
    int rememberedLanguage = -1;
    int recentDetectedLanguage = -1;
    const char* countryName = nullptr;
    int fallbackCvar = 1; // 1=English ... 8=Spanish, same order as Language
    bool detectionEnabled = true;
    bool memoryEnabled = true;
    bool geoEnabled = true;
};
// Priority: explicit personal choice > remembered language > recent detected
// language > GeoIP country estimate > configured fallback.
inline Lang ResolveWelcomeLanguage(const WelcomeLanguageInput& in) {
    if (in.explicitPreference >= 0 && in.explicitPreference < LanguageCount)
        return static_cast<Lang>(in.explicitPreference);
    if (in.memoryEnabled && in.rememberedLanguage >= 0 && in.rememberedLanguage < LanguageCount)
        return static_cast<Lang>(in.rememberedLanguage);
    if (in.detectionEnabled && in.recentDetectedLanguage >= 0 && in.recentDetectedLanguage < LanguageCount)
        return static_cast<Lang>(in.recentDetectedLanguage);
    if (in.geoEnabled && in.countryName) {
        const int mapped = LanguageFromCountryName(in.countryName);
        if (mapped >= 0) return static_cast<Lang>(mapped);
    }
    if (in.fallbackCvar >= 1 && in.fallbackCvar <= LanguageCount)
        return static_cast<Lang>(in.fallbackCvar - 1);
    return Lang::English;
}

inline std::string ApplyProfanity420(std::string_view text, Lang lang, int level, unsigned variant,
                                     std::size_t maxLength = 150) {
    if (text.empty() || ClampLevel(level) == 0) return std::string(text);
    const std::string suffix = std::string(", ") + SwearWord(lang, ClampLevel(level), variant) + "!";
    std::string body(text);
    while (!body.empty() && (body.back() == '.' || body.back() == '!' || body.back() == '?' || body.back() == ' '))
        body.pop_back();
    if (body.size() + suffix.size() > maxLength) {
        if (maxLength <= suffix.size() + 8) return std::string(text);
        const std::size_t room = maxLength - suffix.size();
        const std::size_t cut = body.rfind(' ', room);
        body.resize(cut == std::string::npos || cut < room / 2 ? room : cut);
        while (!body.empty() && (body.back() == ' ' || body.back() == ',' || body.back() == ';' || body.back() == '-'))
            body.pop_back();
    }
    return body + suffix;
}
inline std::string ProfanityPrompt420(Lang lang, int level) {
    if (ClampLevel(level) == 0) return std::string();
    const char* langName = "English";
    switch (lang) {
        case Lang::Romanian: langName = "Romanian"; break;
        case Lang::Hungarian: langName = "Hungarian"; break;
        case Lang::Polish: langName = "Polish"; break;
        case Lang::German: langName = "German"; break;
        case Lang::French: langName = "French"; break;
        case Lang::Italian: langName = "Italian"; break;
        case Lang::Spanish: langName = "Spanish"; break;
        default: break;
    }
    static constexpr const char* words[] = {
        "Do not use profanity. ", "Use one mild ", "Use natural vulgar ", "Use heavy ",
        "Use strong extreme "};
    std::string out = words[ClampLevel(level)];
    if (ClampLevel(level) > 0) {
        out += langName;
        out += " profanity with complete full words only, no abbreviations, no asterisks, no censored forms, no threats and no personal attacks. ";
    }
    return out;
}

inline bool ContainsAbbreviatedOrCensored(std::string_view text) {
    std::string s(text);
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    static constexpr const char* bad[] = {"fmm", "plm", "dpm", "nush", " bn ", "f*", "s*", "d*", "p*", "c*"};
    for (const char* token : bad)
        if (s.find(token) != std::string::npos) return true;
    return false;
}

} }

