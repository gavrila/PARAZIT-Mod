#ifndef PARAZIT_AI_PROFANITY_H
#define PARAZIT_AI_PROFANITY_H
// PARAZIT-Mod 4.1.1 - unified, deterministic profanity layer.
// Pure rules: no engine state or network calls. Curated localized interjections
// are added as a clause at the end of conversational text only; literal CVARs,
// commands, URLs and factual values are never rewritten. No identity slurs or
// real-world threats are generated.
#include "parazit_ai_knowledge.h"
#include <cstdint>
#include <string>
#include <string_view>

namespace parazit { namespace ai {

using knowledge::Language;

enum class ProfanityTier : std::uint8_t { Clean = 0, Mild = 1, Strong = 2 };
enum ProfanityScopeBits : int {
    ScopeClassic = 1,
    ScopeConversations = 2,
    ScopeCommentator = 4,
    ScopeAssistant = 8,
    ScopeReactions = 16,
    ScopeTactical = 32,
    ScopeIntermission = 64,
    ScopeAll = 127
};

inline int ClampProfanityMode(int value) { return value < 0 ? 0 : value > 3 ? 3 : value; }
inline int ClampProfanityChance(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }
inline int ClampProfanityScope(int value) { return value < 0 ? 0 : value > ScopeAll ? ScopeAll : value; }
inline int ClampStyle(int value) { return value < 0 ? 0 : value > 5 ? 5 : value; }

inline const char* ProfanityModeName(int mode) {
    switch (ClampProfanityMode(mode)) {
        case 0: return "clean";
        case 1: return "mild";
        case 2: return "strong";
        default: return "mixed";
    }
}
inline const char* ProfanityTierName(ProfanityTier tier) {
    switch (tier) {
        case ProfanityTier::Clean: return "CLEAN";
        case ProfanityTier::Mild: return "MILD";
        default: return "STRONG";
    }
}

// Deterministic tier selection. Mode 0 is always clean; chance 0 is always
// clean; chance 100 guarantees a non-clean tier when the mode permits it.
// Mode 1 -> mild, mode 2 -> strong, mode 3 -> mixed mild/strong.
inline ProfanityTier PickProfanityTier(int mode, int chance, std::uint32_t roll, std::uint32_t roll2) {
    mode = ClampProfanityMode(mode);
    chance = ClampProfanityChance(chance);
    if (mode == 0 || chance == 0) return ProfanityTier::Clean;
    const bool eligible = chance >= 100 || static_cast<int>(roll % 100u) < chance;
    if (!eligible) return ProfanityTier::Clean;
    if (mode == 1) return ProfanityTier::Mild;
    if (mode == 2) return ProfanityTier::Strong;
    return (roll2 & 1u) ? ProfanityTier::Strong : ProfanityTier::Mild;
}

// Backward-compatible precedence used by all conversational systems.
// New unified settings apply only when g_parazitAIProfanityMode > 0 AND the
// matching scope bit is enabled; otherwise the legacy Funny Bot tier behavior
// stays authoritative and non-classic systems remain clean.
inline bool ScopeEnabled(int scope, int bit) {
    return (ClampProfanityScope(scope) & bit) != 0;
}
inline ProfanityTier PickScopedProfanity(int mode, int chance, int scope, int bit,
                                         std::uint32_t roll, std::uint32_t roll2) {
    if (!ScopeEnabled(scope, bit)) return ProfanityTier::Clean;
    return PickProfanityTier(mode, chance, roll, roll2);
}

inline std::string LowerAscii(std::string_view input) {
    std::string out(input);
    for (char& c : out) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    return out;
}

struct SwearBank {
    const char* mild[3];
    const char* strong[3];
};

inline const SwearBank& Swears(Language lang) {
    static constexpr SwearBank banks[] = {
        {{"damn", "darn", "crap"}, {"hell", "damn it", "bloody hell"}},             // English
        {{"la naiba", "naiba", "fir-ar sa fie"}, {"in pula mea", "sa-mi bag pula", "ce pula mea"}}, // Romanian
        {{"a francba", "a csudaba", "fenyeget"}, {"az istenit", "a fene egye meg", "rohadtul"}}, // Hungarian
        {{"kurde", "cholera", "psiakrew"}, {"do cholery", "kurwa", "jasna cholera"}}, // Polish
        {{"verdammt", "Mist", "Donnerwetter"}, {"Scheisse", "verflucht", "zum Teufel"}}, // German
        {{"zut", "mince", "flute"}, {"merde", "putain", "bon sang"}},                // French
        {{"accidenti", "cavolo", "mannaggia"}, {"merda", "cazzo", "porca miseria"}},  // Italian
        {{"caramba", "demonios", "joder"}, {"mierda", "joder", "hostia"}}             // Spanish
    };
    const auto index = static_cast<std::size_t>(lang);
    return banks[index < 8 ? index : 0];
}

// Romanian strong profanity is deliberately not drawn from the mild bank.
// Expanded, all-ASCII dictionary (no diacritics) so the ET font renders every
// entry; full words and common idiomatic curses, no slurs or real threats.
constexpr unsigned RomanianStrongVariantCount = 80;
inline const char* RomanianStrongInterjection(std::uint32_t variant) {
    static constexpr const char* words[RomanianStrongVariantCount] = {
        // Dick-based interjections
        "in pula mea", "sa-mi bag pula", "ce pula mea", "bag pula",
        "pula mea", "baga-mi-as pula", "imi bag pula", "du-te in pula mea",
        "sugi pula", "baga-ti-as pula in gura", "sa-mi bag pula in treaba asta", "baga-mi-as pula in jocul asta",
        // Mother-directed curses (full words)
        "futu-i mama lui", "futu-i mama lui de meci", "futu-i mama ei de treaba", "futu-i mama ei de faza",
        "futu-i gatu mamei lui", "futu-i poala mamei lui", "futu-i sufletul lui", "futu-i coliva lui",
        "futu-ti mortii mamei tale", "futu-ti cristelul mamei tale", "futu-ti dumnezeii mamei tale", "futu-ti crucea mamei tale",
        "futu-ti biserica mamei tale", "mortii mamei tale", "futu-ti pizda mamei tale", "du-te in pizda mamei tale",
        // Death / hell curses
        "futu-i mortii", "futu-i mortii de situatie", "futu-ti mortii", "futu-ti mortii de treaba",
        "futu-i norocul", "futu-ti ceasul mamei tale",
        // Scatological
        "ce cacat", "ce cacat de faza", "ce cacat de om", "cacatul de mine",
        "mananca cacat", "du-te si mananca cacat",
        // Body / blowjob / balls
        "ma doare in pula", "ma doare in pula de toata treaba asta", "da-o in muie", "du-te in muie",
        "futu-ti dumnezeul", "futu-ti gatul mamei tale",
        // Blasphemous family, funeral and cosmic curses (full words)
        "futu-ti coliva mamei tale", "futu-ti pasca mamei tale", "futu-ti mamaliga mamei tale", "futu-ti toti sfintii mamei tale",
        "futu-ti lumina mamei tale", "futu-ti sangele mamei tale", "futu-ti neamul mamei tale", "futu-ti soarele si luna",
        "baga-mi-as pula in coliva mamei tale", "slobozi-m-as pe mormantul mamei tale", "sa-mi bag pula in mormantul mamei tale", "sa-mi bag pula in crucea mamei tale",
        "futu-ti mortii si ranitii mamei tale", "sa-i dau muie mamei tale", "futu-ti apa si pamantul mamei tale", "sa-mi bag pula in cripta mamei tale",
        // Extended blasphemous, funeral and scatological curses
        "futu-ti mortii tatalui tau", "futu-ti sufletul mamei tale", "futu-ti mormantul mamei tale", "futu-ti dumnezeul mamei tale",
        "futu-ti pastele si cristosii mamei tale", "futu-ti colindele mamei tale", "fututi soarele, luna si stelele", "futu-ti vantul care a adus norul care a adus ploaia",
        "baga-mi-as pula in lumanarile mamei tale", "slobozi-m-as in gura mamei tale", "fac cacat pe crucea mamei tale", "fac cacat in gura ta",
        "sa-mi mananci cacatul", "ia-mi cacatul la polizor", "cacat cu ochi ce esti", "futu-ti mortii si sarbatorile mamei tale",
        // Fuck-you forms
        "sa-mi fut una", "futu-te in gura"
    };
    return words[variant % RomanianStrongVariantCount];
}
inline bool HasRomanianStrongProfanity(std::string_view lower) {
    // Word roots that only occur in profanity; deliberately no short ambiguous
    // roots such as "cur" that would match "curata"/"curent" in clean text.
    for (const auto* stem : {"pula", "fut", "cacat", "muie", "muist", "pizda", "mortii", "sloboz"})
        if (lower.find(stem) != std::string_view::npos) return true;
    return false;
}

inline const char* SwearWord(Language lang, ProfanityTier tier, std::uint32_t variant) {
    if (tier == ProfanityTier::Clean) return "";
    if (lang == Language::Romanian && tier == ProfanityTier::Strong)
        return RomanianStrongInterjection(variant);
    const auto& bank = Swears(lang);
    return tier == ProfanityTier::Mild ? bank.mild[variant % 3u] : bank.strong[variant % 3u];
}

// Append a curated localized interjection while keeping the original factual
// answer intact and fitting the existing 120-character chat limit.
inline std::string ApplyProfanity(std::string_view text, Language lang, ProfanityTier tier,
                                  std::uint32_t variant = 0, std::size_t maxLength = 120) {
    if (text.empty() || tier == ProfanityTier::Clean) return std::string(text);
    const auto lower = LowerAscii(text);
    if (lang == Language::Romanian && tier == ProfanityTier::Strong) {
        if (HasRomanianStrongProfanity(lower)) return std::string(text);
    } else if (lower.find("pula mea") != std::string::npos || lower.find("dracu") != std::string::npos ||
        lower.find("damn") != std::string::npos || lower.find("hell") != std::string::npos ||
        lower.find("merde") != std::string::npos || lower.find("scheisse") != std::string::npos ||
        lower.find("kurwa") != std::string::npos || lower.find("mierda") != std::string::npos ||
        lower.find("cazzo") != std::string::npos || lower.find("francba") != std::string::npos)
        return std::string(text);
    const std::string suffix = std::string(", ") + SwearWord(lang, tier, variant) + "!";
    std::string body(text);
    while (!body.empty() && (body.back() == '.' || body.back() == '!' || body.back() == '?' || body.back() == ' '))
        body.pop_back();
    if (body.size() + suffix.size() > maxLength) {
        if (maxLength <= suffix.size() + 4) return std::string(text);
        const std::size_t room = maxLength - suffix.size();
        const std::size_t cut = body.rfind(' ', room);
        body.resize(cut == std::string::npos || cut < room / 2 ? room : cut);
        while (!body.empty() && (body.back() == ' ' || body.back() == ',' || body.back() == ';' || body.back() == '-'))
            body.pop_back();
    }
    return body + suffix;
}

// Compact prompt instruction so the model itself stays in the configured tier.
inline std::string ProfanityPrompt(Language lang, ProfanityTier tier) {
    if (tier == ProfanityTier::Clean) return std::string();
    const char* langName = "English";
    switch (lang) {
        case Language::Romanian: langName = "Romanian"; break;
        case Language::Hungarian: langName = "Hungarian"; break;
        case Language::Polish: langName = "Polish"; break;
        case Language::German: langName = "German"; break;
        case Language::French: langName = "French"; break;
        case Language::Italian: langName = "Italian"; break;
        case Language::Spanish: langName = "Spanish"; break;
        default: break;
    }
    if (tier == ProfanityTier::Mild)
        return std::string("Use one mild ") + langName + " swear word naturally. ";
    return std::string("Use one strong ") + langName + " swear word naturally. ";
}

} }
#endif
