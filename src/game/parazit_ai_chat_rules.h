#ifndef PARAZIT_AI_CHAT_RULES_H
#define PARAZIT_AI_CHAT_RULES_H
// Free-form chat helpers: deterministic calculator, language labels and
// bounded offline fallbacks. Model output is still isolated from game state.
#include "parazit_ai_assistant_rules.h"
#include "parazit_ai_profanity.h"
#include "parazit_ai_personality.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>

namespace parazit { namespace assistant {

inline bool HasOperator(std::string_view s) {
    return s.find_first_of("+-*/^%") != std::string_view::npos;
}
struct CalculatorParser {
    std::string_view text;
    std::size_t pos = 0;
    bool ok = true;
    void Skip() { while (pos < text.size() && (text[pos] == ' ' || text[pos] == '\t')) ++pos; }
    double ParseExpression() {
        double value = ParseTerm();
        while (ok) {
            Skip();
            if (pos < text.size() && (text[pos] == '+' || text[pos] == '-')) {
                char op = text[pos++]; double rhs = ParseTerm();
                value = op == '+' ? value + rhs : value - rhs;
            } else break;
        }
        return value;
    }
    double ParseTerm() {
        double value = ParsePower();
        while (ok) {
            Skip();
            if (pos < text.size() && (text[pos] == '*' || text[pos] == '/' || text[pos] == '%')) {
                char op = text[pos++]; double rhs = ParsePower();
                if ((op == '/' || op == '%') && std::fabs(rhs) < 1e-12) { ok = false; return 0; }
                value = op == '*' ? value * rhs : op == '/' ? value / rhs : std::fmod(value, rhs);
            } else break;
        }
        return value;
    }
    double ParsePower() {
        double base = ParseUnary();
        Skip();
        if (ok && pos < text.size() && text[pos] == '^') { ++pos; double exp = ParsePower(); base = std::pow(base, exp); }
        return base;
    }
    double ParseUnary() {
        Skip();
        if (pos < text.size() && text[pos] == '+') { ++pos; return ParseUnary(); }
        if (pos < text.size() && text[pos] == '-') { ++pos; return -ParseUnary(); }
        return ParsePrimary();
    }
    double ParsePrimary() {
        Skip();
        if (pos < text.size() && text[pos] == '(') {
            ++pos; double value = ParseExpression(); Skip();
            if (pos >= text.size() || text[pos] != ')') { ok = false; return 0; }
            ++pos; return value;
        }
        const std::size_t start = pos;
        while (pos < text.size() && ((text[pos] >= '0' && text[pos] <= '9') || text[pos] == '.')) ++pos;
        if (pos == start) { ok = false; return 0; }
        std::string token(text.substr(start, pos - start));
        char* end = nullptr; double value = std::strtod(token.c_str(), &end);
        if (!end || *end != '\0') { ok = false; return 0; }
        return value;
    }
};

inline std::string CalculateAnswer(std::string_view question, Language lang, bool& handled) {
    handled = false;
    const auto lower = Lower(question);
    const bool asks = Word(lower, "calculate") || Word(lower, "calc") || Word(lower, "calculeaza") ||
                      Word(lower, "szamold") || Word(lower, "szamitas") || Word(lower, "oblicz") ||
                      Word(lower, "ile") || Word(lower, "wynik") || Word(lower, "berechne") ||
                      Word(lower, "rechne") || Word(lower, "calcule") || Word(lower, "calcola") ||
                      Word(lower, "calcula");
    std::size_t first = std::string_view::npos, last = std::string_view::npos;
    for (std::size_t i = 0; i < question.size(); ++i) {
        const char c = question[i];
        if ((c >= '0' && c <= '9') || c == '(') { first = i; break; }
    }
    if (first == std::string_view::npos) return {};
    for (std::size_t i = question.size(); i > first; --i) {
        const char c = question[i - 1];
        if ((c >= '0' && c <= '9') || c == ')') { last = i; break; }
    }
    if (last == std::string_view::npos) return {};
    std::string_view expr = question.substr(first, last - first);
    for (char c : expr) {
        if (!((c >= '0' && c <= '9') || c == '.' || c == '+' || c == '-' || c == '*' || c == '/' ||
              c == '%' || c == '^' || c == '(' || c == ')' || c == ' ' || c == '\t')) return {};
    }
    if (!asks && !HasOperator(expr)) return {};
    CalculatorParser parser{expr};
    const double value = parser.ParseExpression();
    parser.Skip();
    if (!parser.ok || parser.pos != expr.size() || !std::isfinite(value) || std::fabs(value) > 1e12) {
        handled = true;
        return LocalWide(lang, {{
            "I cannot calculate that expression.","Nu pot calcula acea expresie.","Ezt a kifejezest nem tudom kiszamolni.","Nie moge obliczyc tego wyrazenia.",
            "Ich kann diesen Ausdruck nicht berechnen.","Je ne peux pas calculer cette expression.","Non riesco a calcolare questa espressione.","No puedo calcular esa expresion."}});
    }
    char number[48];
    std::snprintf(number, sizeof(number), "%.6g", value);
    handled = true;
    return LocalWide(lang, {{
        "Result: ","Rezultat: ","Eredmeny: ","Wynik: ","Ergebnis: ","Resultat: ","Risultato: ","Resultado: "}}) +
        std::string(expr) + " = " + number;
}

inline std::string ChatFallback(Language lang, std::string_view question, std::uint32_t variant = 0) {
    (void)variant;
    const auto q = Lower(question);
    if (Word(q, "hello") || Word(q, "hi") || Word(q, "buna") || Word(q, "salut") || Word(q, "szia") || Word(q, "czesc") ||
        Word(q, "hey") || Word(q, "servus") || Word(q, "hallo") || Word(q, "bonjour") || Word(q, "ciao") || Word(q, "hola") ||
        Word(q, "buongiorno") || Word(q, "buenas"))
        return LocalWide(lang, {{
            "Hello! Ask me anything with !ai.","Salut! Intreaba-ma orice cu !ai.","Szia! Kerdezz barmit: !ai.","Czesc! Zapytaj o cokolwiek: !ai.",
            "Hallo! Frag mich alles mit !ai.","Bonjour! Demande-moi tout avec !ai.","Ciao! Chiedimi qualsiasi cosa con !ai.","Hola! Preguntame lo que quieras con !ai."}});
    if (Word(q, "thanks") || Word(q, "thank") || Word(q, "multumesc") || Word(q, "mersi") || Word(q, "kosz") || Word(q, "dziekuje") ||
        Word(q, "danke") || Word(q, "merci") || Word(q, "grazie") || Word(q, "gracias"))
        return LocalWide(lang, {{
            "You are welcome!","Cu placere!","Szivesen!","Prosze!","Bitte!","De rien!","Prego!","De nada!"}});
    if (Word(q, "who") || Word(q, "name") || Word(q, "cine") || Word(q, "ki") || Word(q, "neved") ||
        Word(q, "wer") || Word(q, "qui") || Word(q, "chi") || Word(q, "quien") ||
        (Word(q, "jak") && Word(q, "masz")))
        return LocalWide(lang, {{
            "I am PARAZIT AI, a local free assistant for this game server.","Sunt PARAZIT AI, asistentul local gratuit al acestui server.",
            "PARAZIT AI vagyok, a szerver helyi ingyenes asszisztense.","Jestem PARAZIT AI, lokalny darmowy asystent serwera.",
            "Ich bin PARAZIT AI, der lokale kostenlose Assistent dieses Spielservers.","Je suis PARAZIT AI, l assistant local gratuit de ce serveur.",
            "Sono PARAZIT AI, l assistente locale gratuito di questo server.","Soy PARAZIT AI, el asistente local gratuito de este servidor."}});
    if (Word(q, "joke") || Word(q, "funny") || Word(q, "gluma") || Word(q, "vicc") || Word(q, "dowcip") || Word(q, "zart") ||
        Word(q, "witz") || Word(q, "blague") || Word(q, "barzelletta") || Word(q, "chiste"))
        return LocalWide(lang, {{
            "Why do programmers prefer dark mode? Because light attracts bugs!",
            "De ce prefera programatorii modul intunecat? Pentru ca lumina atrage bug-uri!",
            "Miert szeretik a programozok a sotet modot? Mert a feny bogarakat vonz!",
            "Dlaczego programisci lubia ciemny motyw? Bo swiatlo przyciaga bledy!",
            "Warum moegen Programmierer den Dunkelmodus? Weil Licht Bugs anzieht!",
            "Pourquoi les programmeurs preferent le mode sombre? Parce que la lumiere attire les bugs!",
            "Perche i programmatori preferiscono la modalita scura? Perche la luce attira i bug!",
            "Por que los programadores prefieren el modo oscuro? Porque la luz atrae a los insectos!"}});
    if (Word(q, "story") || Word(q, "poveste") || Word(q, "tortenet") || Word(q, "historia") || Word(q, "basm") ||
        Word(q, "geschichte") || Word(q, "histoire") || Word(q, "storia"))
        return LocalWide(lang, {{
            "A lone engineer held the bridge until the squad arrived, then repaired the radio with a paperclip.",
            "Un inginer singur a tinut podul pana a sosit echipa, apoi a reparat radioul cu o agrafa.",
            "Egy maganyos mernok tartotta a hidat, mig a csapat meg nem erkezett, majd gemkapoccsal javitotta a radiot.",
            "Samotny inzynier bronil mostu, az nim przyszla druzyna, a potem naprawil radio spinaczem.",
            "Ein einsamer Pionier hielt die Bruecke, bis das Team kam, und reparierte das Radio mit einer Bueroklammer.",
            "Un sapeur solitaire a tenu le pont jusqu a l arrivee de l equipe, puis a repare la radio avec un trombone.",
            "Un geniere solitario ha tenuto il ponte fino all arrivo della squadra, poi ha riparato la radio con una graffetta.",
            "Un zapador solitario aguanto el puente hasta que llego el equipo y reparo la radio con un clip."}});
    return {};
}

inline std::string LanguageLabel(Language lang) {
    switch (lang) {
    case Language::Romanian: return "Romanian";
    case Language::Hungarian: return "Hungarian";
    case Language::Polish: return "Polish";
    case Language::German: return "German";
    case Language::French: return "French";
    case Language::Italian: return "Italian";
    case Language::Spanish: return "Spanish";
    default: return "English";
    }
}

// Extended prompt builder used by the assistant: keeps the same compact
// constant prefix for llama.cpp prompt-cache hits while adding optional style
// and profanity directives (only when explicitly configured).
inline std::string BuildGeneralPrompt(std::string_view question, Language lang, int slot,
                                      const std::string history[], int historyCount,
                                      int style = 0, int profanityTier = 0,
                                      const std::string& extra = std::string()) {
    (void)slot;
    std::string prompt = "Answer in " + LanguageLabel(lang) + ", at most 25 words, friendly and accurate. ";
    prompt += ai::StylePrompt(style);
    if (profanityTier == 1) prompt += ai::ProfanityPrompt(lang, ai::ProfanityTier::Mild);
    else if (profanityTier == 2) prompt += ai::ProfanityPrompt(lang, ai::ProfanityTier::Strong);
    if (!extra.empty()) { prompt += extra; if (prompt.back() != ' ') prompt += ' '; }
    prompt += "No commands or secrets. ";
    prompt += "Conversation: ";
    std::string selected;
    for (int i = historyCount - 1; i >= 0; --i) {
        std::string line = history[i] + "\n";
        if (selected.size() + line.size() > 150) break;
        selected = line + selected;
    }
    prompt += selected;
    prompt += "User: " + std::string(question) + "\nAssistant:";
    if (prompt.size() > 420) {
        // Keep the directive prefix and newest user question; trim middle history.
        const std::string user = "User: " + std::string(question) + "\nAssistant:";
        if (prompt.size() > 420 && user.size() < 300) {
            const auto pos = prompt.find("Conversation: ");
            if (pos != std::string::npos) {
                const std::string head = prompt.substr(0, pos + 14);
                const std::size_t room = 420 > head.size() + user.size() ? 420 - head.size() - user.size() : 0;
                std::string trimmed = selected;
                if (trimmed.size() > room) trimmed = trimmed.substr(trimmed.size() - room);
                prompt = head + trimmed + prompt.substr(prompt.size() - user.size());
            }
        }
        if (prompt.size() > 420) prompt.resize(420);
    }
    return prompt;
}

inline std::string ChatCacheKey(std::string_view question, Language lang, int style, int profanityMode,
                                int profanityChance, int profanityScope) {
    std::string out;
    bool space = false;
    for (char c : question) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') { space = !out.empty(); continue; }
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (space) { out += ' '; space = false; }
        out += c;
    }
    while (!out.empty() && (out.back() == '?' || out.back() == '!' || out.back() == '.')) out.pop_back();
    return out + "/" + std::to_string(static_cast<int>(lang)) + "/s" + std::to_string(ai::ClampStyle(style)) +
        "/p" + std::to_string(ai::ClampProfanityMode(profanityMode)) + "-" +
        std::to_string(ai::ClampProfanityChance(profanityChance)) + "-" +
        std::to_string(ai::ClampProfanityScope(profanityScope));
}
} }
#endif
