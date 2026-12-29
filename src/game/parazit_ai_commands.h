#ifndef PARAZIT_AI_COMMANDS_H
#define PARAZIT_AI_COMMANDS_H
// PARAZIT-Mod 4.1.1 - deterministic, localized answers for the extended
// assistant commands (!aijoke, !airoast, !aistats, !airank, !aitactic,
// !aistory, !aibot, !aimatch, !aiabout). Pure rules: callers pass verified
// game facts; no engine state is read here and no facts are invented.
#include "parazit_ai_assistant_rules.h"
#include "parazit_ai_personality.h"
#include <string>

namespace parazit { namespace assistant {

struct PlayerFacts {
    bool valid = false;
    int kills = 0;
    int deaths = 0;
    int score = 0;
    int rank = 0;
    int skillPoints = 0;
};
struct MatchFacts {
    std::string map;
    int timeLeftSeconds = 0;
    int elapsedSeconds = 0;
    int alliesScore = 0;
    int axisScore = 0;
    int objectivesComplete = 0;
    int objectivesTotal = 0;
    bool objectivesKnown = false;
    int humans = 0;
    int bots = 0;
};

inline std::string JokeAnswer(Language lang, std::uint32_t variant) {
    static constexpr const char* jokes[8][4] = {
        {"Why did the soldier bring a ladder? Because the objectives were on another level.",
         "Why do programmers prefer dark mode? Because light attracts bugs!",
         "What did the grenade say to the wall? Nothing, it just blew up the conversation.",
         "I told my rifle a joke. It did not laugh, but it clicked."},
        {"De ce a venit soldatul cu o scara? Pentru ca obiectivele erau la alt nivel.",
         "De ce prefera programatorii modul intunecat? Pentru ca lumina atrage bug-uri!",
         "Ce i-a spus grenada peretelui? Nimic, doar a schimbat subiectul cu zgomot.",
         "I-am spus o gluma puscii. Nu a ras, dar a facut click."},
        {"Miert hozott a katona letrat? Mert a celok egy masik szinten voltak.",
         "Miert szeretik a programozok a sotet modot? Mert a feny bogarakat vonz!",
         "Mit mondott a granat a falnak? Semmit, csak uj temara tert."},
        {"Dlaczego zolnierz przyniosl drabine? Bo cele byly na innym poziomie.",
         "Dlaczego programisci lubia ciemny motyw? Bo swiatlo przyciaga bledy!",
         "Co powiedzial granat do sciany? Nic, tylko zmienil temat."},
        {"Warum kam der Soldat mit einer Leiter? Weil die Ziele auf einer anderen Ebene lagen.",
         "Warum moegen Programmierer den Dunkelmodus? Weil Licht Bugs anzieht!"},
        {"Pourquoi le soldat a-t-il pris une echelle? Parce que les objectifs etaient a un autre niveau.",
         "Pourquoi les programmeurs preferent le mode sombre? Parce que la lumiere attire les bugs!"},
        {"Perche il soldato ha portato una scala? Perche gli obiettivi erano a un altro livello.",
         "Perche i programmatori preferiscono la modalita scura? Perche la luce attira i bug!"},
        {"Por que el soldado trajo una escalera? Porque los objetivos estaban en otro nivel.",
         "Por que los programadores prefieren el modo oscuro? Porque la luz atrae a los insectos!"}
    };
    const auto idx = static_cast<std::size_t>(lang);
    const std::size_t l = idx < 8 ? idx : 0;
    static constexpr std::size_t counts[8] = {4,4,3,3,2,2,2,2};
    return jokes[l][variant % counts[l]];
}

inline std::string RoastAnswer(Language lang, const std::string& name, const PlayerFacts& f,
                               std::uint32_t variant) {
    const std::string who = name.empty() ? LocalWide(lang, {{"Soldier","Soldat","Katona","Zolnierz","Soldat","Soldat","Soldato","Soldado"}}) : name;
    const std::string lead = LocalWide(lang, {{"Roast for ","Roast pentru ","Roast ","Roast dla ","Roast fuer ","Roast pour ","Roast per ","Roast para "}});
    if (f.valid) {
        const std::string stats = std::to_string(f.kills) + "/" + std::to_string(f.deaths);
        if (f.kills == 0 && f.deaths > 0) {
            static const std::array<const char*,8> suffix = {{
                " K/D. You are not dying, you are donating.",
                " K/D. Nu mori, sponsorizezi.",
                " K/D. Nem meghalsz, csak tamogatsz.",
                " K/D. Nie giniesz, sponsorujesz.",
                " K/D. Du stirbst nicht, du spendest.",
                " K/D. Tu ne meurs pas, tu sponsorises.",
                " K/D. Non muori, sponsorizzi.",
                " K/D. No mueres, patrocinas."}};
            return lead + who + ": " + stats + LocalWide(lang, suffix);
        }
        if (f.kills > f.deaths && f.kills >= 3) {
            static const std::array<const char*,8> suffix = {{
                " K/D. Too bad the bots are not allowed to complain.",
                " K/D. Pacat ca botii nu au dreptul sa se planga.",
                " K/D. Kar a botok nem panaszkodhatnak.",
                " K/D. Szkoda, ze boty nie moga narzekac.",
                " K/D. Schade, dass die Bots sich nicht beschweren duerfen.",
                " K/D. Dommage que les bots ne puissent pas se plaindre.",
                " K/D. Peccato che i bot non possano lamentarsi.",
                " K/D. Lastima que los bots no puedan quejarse."}};
            return lead + who + ": " + stats + LocalWide(lang, suffix);
        }
        const std::string score = LocalWide(lang, {{"Stats ","Statistici ","Statisztika ","Statystyki ","Werte ","Stats ","Statistiche ","Datos "}}) + stats + ".";
        const std::string quip = LocalWide(lang, {{
            " Not great, not terrible.", " Nu e grozav, dar nici dezastru.", " Nem nagy, de nem is szornyu.",
            " Nie jest zle, ale nie jest super.", " Nicht gross, aber nicht schlimm.", " Pas terrible, pas dramatique.",
            " Non male, non male.", " Ni tan mal, ni tan bien."}});
        return lead + who + ": " + score + quip;
    }
    static constexpr const char* generic[8][3] = {
        {"even the toaster aims faster.", "your crosshair files complaints.", "you bring enthusiasm, the enemy brings skill."},
        {"chiar si prajitorul tinteste mai repede.", "tinta ta depune plangere.", "tu aduci entuziasm, inamicul aduce skill."},
        {"meg a kenyersuto is gyorsabban celoz.", "a celkereszted panaszt nyujt be.", "te lelkesedest hozol, az ellenfel tudast."},
        {"nawet toster celuje szybciej.", "twoj celownik sklada skarge.", "ty przynosisz entuzjazm, wrog umiejetnosci."},
        {"sogar der Toaster zielt schneller.", "dein Fadenkreuz reicht Beschwerde ein.", "du bringst Begeisterung, der Gegner Koennen."},
        {"meme le grille-pain vise plus vite.", "ta mirette depose plainte.", "tu apportes l enthousiasme, l ennemi le talent."},
        {"perfino il tostapane mira piu veloce.", "il tuo mirino presenta reclamo.", "tu porti entusiasmo, il nemico abilita."},
        {"hasta la tostadora apunta mas rapido.", "tu mira presenta una queja.", "tu pones el entusiasmo, el enemigo la habilidad."}
    };
    const auto idx = static_cast<std::size_t>(lang);
    const std::size_t l = idx < 8 ? idx : 0;
    static constexpr std::size_t counts[8] = {3,3,3,3,3,3,3,3};
    return lead + who + ": " + generic[l][variant % counts[l]];
}

inline std::string StatsAnswer(Language lang, const PlayerFacts& f) {
    if (!f.valid)
        return LocalWide(lang, {{
            "No verified statistics are available for you on this slot.",
            "Nu exista statistici verificate pentru tine pe acest slot.",
            "Ehhez a slotkoz nincs ellenorzott statisztikad.",
            "Brak zweryfikowanych statystyk dla tego slotu.",
            "Fuer diesen Slot liegen keine geprueften Statistiken vor.",
            "Aucune statistique verifiee pour ce slot.",
            "Nessuna statistica verificata per questo slot.",
            "No hay estadisticas verificadas para este slot."}});
    const int kd = f.deaths > 0 ? (f.kills * 100) / f.deaths : f.kills * 100;
    return LocalWide(lang, {{
        "Your stats: kills=","Statisticile tale: eliminari=","Statisztikaid: kiloves=","Twoje statystyki: zabojstwa=",
        "Deine Statistik: Kills=","Tes stats: eliminations=","Le tue statistiche: uccisioni=","Tus estadisticas: bajas="}}) +
        std::to_string(f.kills) + LocalWide(lang, {{" deaths="," decese="," halalok="," zgony="," Tode="," morts="," morti="," muertes="}}) +
        std::to_string(f.deaths) + LocalWide(lang, {{" score="," scor="," pont="," wynik="," Punkte="," score="," punteggio="," puntuacion="}}) +
        std::to_string(f.score) + LocalWide(lang, {{" K/D x100="," K/D x100="," K/D x100="," K/D x100="," K/D x100="," K/D x100="," K/D x100="," K/D x100="}}) +
        std::to_string(kd) + ".";
}

inline std::string RankAnswer(Language lang, const PlayerFacts& f) {
    if (!f.valid)
        return LocalWide(lang, {{
            "No verified rank data is available for this slot. Rank follows your server XP progress.",
            "Nu exista date verificate de rang pentru acest slot. Rangul urmeaza progresul XP pe server.",
            "Ehhez a slotkoz nincs ellenorzott rangadat. A rang a szerver XP haladasat koveti.",
            "Brak zweryfikowanych danych rangi. Ranga wynika z postepu XP na serwerze.",
            "Keine geprueften Rangdaten. Der Rang folgt deinem Server-XP.",
            "Aucune donnee de rang verifiee. Le rang suit ta progression XP.",
            "Nessun dato di grado verificato. Il grado segue i tuoi XP sul server.",
            "No hay datos de rango verificados. El rango sigue tu progreso de XP."}});
    return LocalWide(lang, {{
        "Your current rank number is ","Numarul rangului tau actual este ","A jelenlegi rangszamod ","Twoj obecny numer rangi to ",
        "Deine aktuelle Rangnummer ist ","Ton numero de rang actuel est ","Il tuo numero di grado attuale e ","Tu numero de rango actual es "}}) +
        std::to_string(f.rank) + LocalWide(lang, {{" with "," cu "," es "," z "," mit "," avec "," con "," con "}}) +
        std::to_string(f.skillPoints) + LocalWide(lang, {{" skill points. Ask an admin about the exact rank title and XP step."," puncte de skill. Intreaba un admin despre titlul exact si pasul XP."," skill pont. Kerdezz adminot a pontos rangcimert es XP lepesert."," punktow umiejetnosci. Zapytaj admina o dokladny tytul i prog XP."," Skillpunkten. Frag einen Admin nach Titel und XP-Schritt."," points de competence. Demande a un admin le titre exact."," punti abilita. Chiedi a un admin il titolo esatto."," puntos de habilidad. Pregunta a un admin por el titulo exacto."}});
}

inline std::string MatchAnswer(Language lang, const MatchFacts& m) {
    std::string map = m.map.empty() ? "current" : m.map;
    std::string out = LocalWide(lang, {{
        "Match on ","Meci pe ","Meccs: ","Mecz na ","Match auf ","Match sur ","Partita su ","Partida en "}}) + map +
        LocalWide(lang, {{": Allies ",": Aliati ",": Szovetsegesek ",": Alianci ",": Alliierte ",": Allies ",": Alleati ",": Aliados "}}) + std::to_string(m.alliesScore) +
        LocalWide(lang, {{" - Axis "," - Axa "," - Tengely "," - Os "," - Achse "," - Axe "," - Asse "," - Eje "}}) + std::to_string(m.axisScore) + ".";
    const int mins = (m.timeLeftSeconds > 0 ? m.timeLeftSeconds : 0) / 60;
    if (m.timeLeftSeconds > 0)
        out += LocalWide(lang, {{" Time left about "," Timp ramas aproximativ "," Hatralevo ido kb. "," Pozostalo okolo "," Restzeit etwa "," Temps restant environ "," Tempo rimasto circa "," Tiempo restante aprox. "}}) +
            std::to_string(m.timeLeftSeconds / 60) + ":" + (m.timeLeftSeconds % 60 < 10 ? "0" : "") + std::to_string(m.timeLeftSeconds % 60) + ".";
    (void)mins;
    if (m.objectivesKnown)
        out += LocalWide(lang, {{" Objectives: "," Obiective: "," Celok: "," Cele: "," Ziele: "," Objectifs: "," Obiettivi: "," Objetivos: "}}) +
            std::to_string(m.objectivesComplete) + "/" + std::to_string(m.objectivesTotal) + ".";
    out += LocalWide(lang, {{" Players: "," Jucatori: "," Jatekosok: "," Gracze: "," Spieler: "," Joueurs: "," Giocatori: "," Jugadores: "}}) +
        std::to_string(m.humans) + LocalWide(lang, {{" humans, "," oameni, "," ember, "," ludzi, "," Menschen, "," humains, "," umani, "," humanos, "}}) +
        std::to_string(m.bots) + LocalWide(lang, {{" bots."," boti."," bot."," boty."," Bots."," bots."," bot."," bots."}});
    return out;
}

inline std::string TacticAnswer(Language lang, int team, const MatchFacts& m,
                                const ai::knowledge::Fact* mapFact) {
    std::string objective;
    if (mapFact) objective = ai::knowledge::Answer(mapFact->topic, mapFact->key, lang);
    if (objective.empty() && m.objectivesKnown)
        objective = std::to_string(m.objectivesComplete) + "/" + std::to_string(m.objectivesTotal);
    std::string out = LocalWide(lang, {{
        "Tactical tip: ","Sfat tactic: ","Taktikai tipp: ","Wskazowka taktyczna: ","Taktischer Tipp: ","Conseil tactique: ","Consiglio tattico: ","Consejo tactico: "}});
    if (team == 1 || team == 2)
        out += LocalWide(lang, {{
            "push with your Engineer and Medic, cover the objective and do not rush alone.",
            "avanseaza cu Inginerul si Medicul, acopera obiectivul si nu alerga singur.",
            "nyomulj a Mernokkel es a Mediccel, fedezd a celt es ne rohanj egyedul.",
            "napieraj z Inzynierem i Medykiem, oslaniaj cel i nie biegaj sam.",
            "ruecke mit Pionier und Sanitaeter vor, decke das Ziel und renne nicht allein.",
            "avance avec l Ingenieur et le Medecin, couvre l objectif et ne cours pas seul.",
            "avanza con Geniere e Medico, copri l obiettivo e non correre da solo.",
            "avanza con Ingeniero y Medico, cubre el objetivo y no corras solo."}});
    else
        out += LocalWide(lang, {{
            "join a team first, then check the command map for live objectives.",
            "intra mai intai intr-o echipa, apoi verifica harta pentru obiectivele live.",
            "eloszor lepj be egy csapatba, aztan nezd a terkepet az elo celokert.",
            "najpierw dolacz do druzyny, potem sprawdz mape z celami.",
            "tritt zuerst einem Team bei und pruefe dann die Lagekarte.",
            "rejoins d abord une equipe puis consulte la carte des objectifs.",
            "entra prima in una squadra poi controlla la mappa degli obiettivi.",
            "unete primero a un equipo y luego revisa el mapa de objetivos."}});
    if (!objective.empty()) out += " " + objective;
    return out;
}

inline std::string StoryAnswer(Language lang, const MatchFacts& m, std::uint32_t variant) {
    const std::string map = m.map.empty() ? std::string("current") : m.map;
    const std::string score = std::to_string(m.alliesScore) + "-" + std::to_string(m.axisScore);
    const std::string lead = LocalWide(lang, {{
        "Match story: ","Povestea meciului: ","A meccs tortenete: ","Historia meczu: ","Match-Story: ","Histoire du match: ","Storia della partita: ","Historia de la partida: "}});
    const std::string allies = LocalWide(lang, {{"Allies ","Aliatii ","Szovetsegesek ","Alianci ","Alliierte ","les Allies ","gli Alleati ","los Aliados "}});
    const std::string axis = LocalWide(lang, {{"Axis ","Axa ","Tengely ","Os ","die Achse ","l Axe ","l Asse ","el Eje "}});
    std::string out = lead;
    if (m.alliesScore > m.axisScore)
        out += allies + LocalWide(lang, {{"lead ","conduc ","vezetnek ","prowadza ","fuehren ","menent ","conducono ","ganan "}}) +
            score + " on " + map + "." +
            LocalWide(lang, {{
                " The other team swears the radio is broken.",
                " Cealalta echipa spune ca le e stricat radioul.",
                " A masik csapat szerint a radio rossz.",
                " Druga druzyna twierdzi, ze radio sie zepsulo.",
                " Das andere Team sagt, das Radio sei kaputt.",
                " L autre equipe accuse la radio.",
                " L altra squadra da la colpa alla radio.",
                " El otro equipo culpa a la radio."}});
    else if (m.axisScore > m.alliesScore)
        out += axis + LocalWide(lang, {{"lead ","conduc ","vezetnek ","prowadza ","fuehren ","menent ","conducono ","ganan "}}) +
            score + " on " + map + "." +
            LocalWide(lang, {{
                " The other team blames the ping.",
                " Cealalta echipa da vina pe ping.",
                " A masik csapat a pinget okolja.",
                " Druga druzyna winia ping.",
                " Das andere Team beschuldigt den Ping.",
                " L autre equipe accuse le ping.",
                " L altra squadra da la colpa al ping.",
                " El otro equipo culpa al ping."}});
    else
        out += LocalWide(lang, {{"deadlock ","egalitate ","dontetlen ","remis ","Unentschieden ","egalite ","parita ","empate "}}) +
            score + " on " + map + "." +
            LocalWide(lang, {{
                " Nobody admits who is camping.",
                " Nimeni nu recunoaste cine campeaza.",
                " Senki nem vallja be, ki taborozik.",
                " Nikt nie przyzna, kto obozuje.",
                " Niemand gibt zu, wer campt.",
                " Personne n avoue qui campe.",
                " Nessuno ammette chi campeggia.",
                " Nadie admite quien acampa."}});
    if ((variant & 1u) && m.humans + m.bots > 0)
        out += " " + LocalWide(lang, {{"Meanwhile ","Intre timp ","Kozben ","Tymczasem ","Unterdessen ","Pendant ce temps ","Intanto ","Mientras tanto "}}) +
            std::to_string(m.humans) + LocalWide(lang, {{" humans and "," oameni si "," ember es "," ludzi i "," Menschen und "," humains et "," umani e "," humanos y "}}) +
            std::to_string(m.bots) + LocalWide(lang, {{" bots write history."," boti scriu istoria."," bot irja a tortenelmet."," botow pisze historie."," Bots schreiben Geschichte."," bots ecrivent l histoire."," bot scrivono la storia."," bots escriben la historia."}});
    return out;
}

inline std::string BotAnswer(Language lang, const std::string& botName, ai::Persona persona, int funnyPersonality) {
    (void)funnyPersonality;
    return botName + LocalWide(lang, {{
        " plays with the ", " joaca cu personalitatea ", " ezzel a szemelyiseggel jatszik: ", " gra z osobowoscia ",
        " spielt mit der Persoenlichkeit ", " joue avec la personnalite ", " gioca con la personalita ", " juega con la personalidad "}}) +
        ai::PersonaName(persona) + LocalWide(lang, {{
            " personality. Style: ", ". Stil: ", ". Stilus: ", ". Styl: ", ". Stil: ", ". Style: ", ". Stile: ", ". Estilo: "}}) +
        ai::StyleName(static_cast<int>(ai::StyleForPersona(persona)));
}

inline std::string AboutAnswer(Language lang) {
    return LocalWide(lang, {{
        "PARAZIT AI 4.1.1: local CPU-only Qwen3 assistant on the game server, optional loopback fallback, private replies, deterministic game help, automatic language detection and configurable profanity/style. No cloud APIs or player commands executed.",
        "PARAZIT AI 4.1.1: asistent local Qwen3 pe CPU pe serverul de joc, fallback local optional, raspunsuri private, ajutor determinist, detectie automata a limbii si profanitate/stil configurabile. Fara API cloud si fara comenzi executate.",
        "PARAZIT AI 4.1.1: helyi CPU-s Qwen3 asszisztens a szerveren, opcionalis helyi fallback, privat valaszok, determinisztikus segitseg, automatikus nyelvfelismeres es beallithato profanitas/stilus. Nincs felho API.",
        "PARAZIT AI 4.1.1: lokalny asystent Qwen3 na CPU serwera, opcjonalny lokalny fallback, prywatne odpowiedzi, deterministyczna pomoc, automatyczne wykrywanie jezyka i konfigurowalna profanacja/styl. Bez chmury.",
        "PARAZIT AI 4.1.1: lokaler Qwen3-Assistent auf CPU, optionaler lokaler Fallback, private Antworten, deterministische Hilfe, automatische Spracherkennung und konfigurierbare Profanitaet/Stil. Keine Cloud-APIs.",
        "PARAZIT AI 4.1.1: assistant Qwen3 local sur CPU, fallback local optionnel, reponses privees, aide deterministe, detection automatique de la langue et profanite/style configurables. Pas d API cloud.",
        "PARAZIT AI 4.1.1: assistente Qwen3 locale su CPU, fallback locale opzionale, risposte private, aiuto deterministico, rilevamento automatico della lingua e profanita/stile configurabili. Nessuna API cloud.",
        "PARAZIT AI 4.1.1: asistente local Qwen3 en CPU, fallback local opcional, respuestas privadas, ayuda determinista, deteccion automatica de idioma y profanidad/estilo configurables. Sin APIs en la nube."}});
}
} }
#endif
