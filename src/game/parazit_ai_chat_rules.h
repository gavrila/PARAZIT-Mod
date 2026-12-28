#ifndef PARAZIT_AI_CHAT_RULES_H
#define PARAZIT_AI_CHAT_RULES_H
// Free-form chat helpers: deterministic calculator, language detection and
// bounded offline fallbacks. Model output is still isolated from game state.
#include "parazit_ai_assistant_rules.h"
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
                      Word(lower, "ile") || Word(lower, "wynik");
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
    bool clean = false;
    for (char c : expr) {
        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) { clean = false; break; }
    }
    (void)clean;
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
        return Local(lang, {{"I cannot calculate that expression.","Nu pot calcula acea expresie.","Ezt a kifejezest nem tudom kiszamolni.","Nie moge obliczyc tego wyrazenia."}});
    }
    char number[48];
    std::snprintf(number, sizeof(number), "%.6g", value);
    handled = true;
    return Local(lang, {{"Result: ","Rezultat: ","Eredmeny: ","Wynik: "}}) + std::string(expr) + " = " + number;
}

inline std::string ChatFallback(Language lang, std::string_view question, std::uint32_t variant = 0) {
    (void)variant;
    const auto q = Lower(question);
    if (Word(q, "hello") || Word(q, "hi") || Word(q, "buna") || Word(q, "salut") || Word(q, "szia") || Word(q, "czesc") ||
        Word(q, "hey") || Word(q, "servus"))
        return Local(lang, {{"Hello! Ask me anything with !ai.","Salut! Intreaba-ma orice cu !ai.","Szia! Kerdezz barmit: !ai.","Czesc! Zapytaj o cokolwiek: !ai."}});
    if (Word(q, "thanks") || Word(q, "thank") || Word(q, "multumesc") || Word(q, "mersi") || Word(q, "kosz") || Word(q, "dziekuje"))
        return Local(lang, {{"You are welcome!","Cu placere!","Szivesen!","Prosze!"}});
    if (Word(q, "who") || Word(q, "name") || Word(q, "cine") || Word(q, "ki") || Word(q, "neved") ||
        (Word(q, "jak") && Word(q, "masz")))
        return Local(lang, {{"I am PARAZIT AI, a local free assistant for this game server.","Sunt PARAZIT AI, asistentul local gratuit al acestui server.","PARAZIT AI vagyok, a szerver helyi ingyenes asszisztense.","Jestem PARAZIT AI, lokalny darmowy asystent serwera."}});
    if (Word(q, "joke") || Word(q, "funny") || Word(q, "gluma") || Word(q, "vicc") || Word(q, "dowcip") || Word(q, "zart"))
        return Local(lang, {{"Why do programmers prefer dark mode? Because light attracts bugs!","De ce prefera programatorii modul intunecat? Pentru ca lumina atrage bug-uri!","Miert szeretik a programozok a sotet modot? Mert a feny bogarakat vonz!","Dlaczego programisci lubia ciemny motyw? Bo swiatlo przyciaga bledy!"}});
    if (Word(q, "story") || Word(q, "poveste") || Word(q, "tortenet") || Word(q, "historia") || Word(q, "basm"))
        return Local(lang, {{"A lone engineer held the bridge until the squad arrived, then repaired the radio with a paperclip.","Un inginer singur a tinut podul pana a sosit echipa, apoi a reparat radioul cu o agrafa.","Egy maganyos mernok tartotta a hidat, mig a csapat meg nem erkezett, majd gemkapoccsal javitotta a radiot.","Samotny inzynier bronil mostu, az nim przyszla druzyna, a potem naprawil radio spinaczem."}});
    return {};
}

inline std::string LanguageLabel(Language lang) {
    switch (lang) {
    case Language::Romanian: return "Romanian";
    case Language::Hungarian: return "Hungarian";
    case Language::Polish: return "Polish";
    default: return "English";
    }
}

inline std::string BuildGeneralPrompt(std::string_view question, Language lang, int slot,
                                      const std::string history[], int historyCount) {
    std::string prompt = "Answer in " + LanguageLabel(lang) + " as a friendly, concise teammate with a little humor. ";
    prompt += "If asked for math, coding, translation, a joke or a story, give a useful direct answer. ";
    prompt += "Never execute commands or reveal private data. ";
    prompt += "Personality " + std::to_string((slot % 4) + 1) + ". ";
    prompt += "Conversation: ";
    // Keep the newest turns that fit inside the bounded Queue prompt limit.
    std::string selected;
    for (int i = historyCount - 1; i >= 0; --i) {
        std::string line = history[i] + "\n";
        if (selected.size() + line.size() > 360) break;
        selected = line + selected;
    }
    prompt += selected;
    prompt += "User: " + std::string(question) + "\nAssistant:";
    if (prompt.size() > 760) prompt.resize(760);
    return prompt;
}
} }
#endif
