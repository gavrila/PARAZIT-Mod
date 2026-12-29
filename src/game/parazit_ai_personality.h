#ifndef PARAZIT_AI_PERSONALITY_H
#define PARAZIT_AI_PERSONALITY_H
// PARAZIT-Mod 4.1.1 - AI response styles and ten conversational personas.
// Pure deterministic rules used by the game assistant, AIHuman systems and
// prompt builders. Style decoration never changes literal command, CVAR or URL
// tokens; it only adds a short localized conversational opener / flavor clause.
#include "parazit_ai_profanity.h"
#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace parazit { namespace ai {

using knowledge::Language;

// Assistant response styles (g_parazitAIStyle):
// 0 Normal, 1 Friendly, 2 Funny, 3 Sarcastic, 4 Tactical, 5 Aggressive.
enum class Style : std::uint8_t { Normal = 0, Friendly, Funny, Sarcastic, Tactical, Aggressive, Count };

inline const char* StyleName(int style) {
    switch (style) {
        case 0: return "normal";
        case 1: return "friendly";
        case 2: return "funny";
        case 3: return "sarcastic";
        case 4: return "tactical";
        case 5: return "aggressive";
        default: return "normal";
    }
}
inline const char* StylePrompt(int style) {
    switch (style) {
        case 1: return "Friendly warm tone. ";
        case 2: return "Funny playful tone. ";
        case 3: return "Sarcastic witty tone. ";
        case 4: return "Tactical concise advice tone. ";
        case 5: return "Aggressive blunt tone, no threats. ";
        default: return "";
    }
}

// Ten AI personalities: Friendly, Aggressive, Sarcastic, Funny, Tactical,
// Nervous, Arrogant, Calm, Competitive, Raging.
enum class Persona : std::uint8_t {
    Friendly = 0, Aggressive, Sarcastic, Funny, Tactical,
    Nervous, Arrogant, Calm, Competitive, Raging, Count
};
inline const char* PersonaName(Persona persona) {
    static constexpr const char* names[] = {
        "Friendly", "Aggressive", "Sarcastic", "Funny", "Tactical",
        "Nervous", "Arrogant", "Calm", "Competitive", "Raging"
    };
    const auto index = static_cast<std::size_t>(persona);
    return index < 10 ? names[index] : "Friendly";
}
inline Persona ClampPersona(int value) {
    value %= static_cast<int>(Persona::Count);
    if (value < 0) value += static_cast<int>(Persona::Count);
    return static_cast<Persona>(value);
}
inline Style StyleForPersona(Persona persona) {
    switch (persona) {
        case Persona::Friendly: return Style::Friendly;
        case Persona::Aggressive: return Style::Aggressive;
        case Persona::Sarcastic: return Style::Sarcastic;
        case Persona::Funny: return Style::Funny;
        case Persona::Tactical: return Style::Tactical;
        case Persona::Nervous: return Style::Normal;
        case Persona::Arrogant: return Style::Sarcastic;
        case Persona::Calm: return Style::Normal;
        case Persona::Competitive: return Style::Tactical;
        case Persona::Raging: return Style::Aggressive;
        default: return Style::Normal;
    }
}
// Deterministic per-bot persona derived from the slot and map seed. When the
// randomizer is disabled every bot uses its stable slot persona; enabling it
// rotates the assignment per round seed without external state.
inline Persona PersonaForBot(int slot, std::uint32_t seed, bool randomize) {
    const std::uint32_t mixed = (static_cast<std::uint32_t>(slot < 0 ? 0 : slot) * 2654435761u) ^
        (randomize ? (seed * 2246822519u) : 0x9e3779b9u);
    return static_cast<Persona>((mixed >> 16) % static_cast<std::uint32_t>(Persona::Count));
}
// Profanity bias in [-20, +25] percentage points applied within configured
// mode/chance limits; Raging/Aggressive may ask for stronger tiers, Calm may
// reduce frequency, never bypassing a clean mode or scope bit.
inline int PersonaProfanityBias(Persona persona) {
    switch (persona) {
        case Persona::Raging: return 25;
        case Persona::Aggressive: return 20;
        case Persona::Sarcastic: return 10;
        case Persona::Competitive: return 10;
        case Persona::Arrogant: return 10;
        case Persona::Funny: return 5;
        case Persona::Friendly: return -10;
        case Persona::Calm: return -20;
        case Persona::Nervous: return -5;
        default: return 0;
    }
}
inline int ClampAdjustedChance(int chance, int bias) {
    int value = chance + bias;
    if (value < 0) value = 0;
    if (value > 100) value = 100;
    return value;
}

// Localized short opener for a response style. Applying the opener twice is
// idempotent for common punctuation because callers always work on fresh text.
inline std::string StyleOpener(Style style, Language lang) {
    const auto idx = static_cast<std::size_t>(lang);
    const std::size_t n = idx < 8 ? idx : 0;
    static constexpr const char* openers[6][8] = {
        {"", "", "", "", "", "", "", ""},
        {"Hey, ", "Salut, ", "Szia, ", "Czesc, ", "Hallo, ", "Salut, ", "Ciao, ", "Hola, "},
        {"Haha, ", "Haha, ", "Haha, ", "Haha, ", "Haha, ", "Haha, ", "Haha, ", "Haha, "},
        {"Oh really, ", "Serios, ", "Komolyan, ", "Serio, ", "Ach wirklich, ", "Vraiment, ", "Davvero, ", "En serio, "},
        {"Tactically, ", "Tactic, ", "Taktikailag, ", "Taktycznie, ", "Taktisch, ", "Tactiquement, ", "Tatticamente, ", "Tacticamente, "},
        {"Listen, ", "Asculta, ", "Figyelj, ", "Sluchaj, ", "Hor zu, ", "Ecoute, ", "Ascolta, ", "Escucha, "}
    };
    return openers[static_cast<std::size_t>(ClampStyle(static_cast<int>(style))) % 6][n];
}

// Apply a compact localized style opener while preserving the 120-character
// game chat limit and leaving the original facts intact.
inline std::string ApplyStyle(std::string_view text, int style, Language lang,
                              std::size_t maxLength = 120) {
    style = ClampStyle(style);
    if (style == 0 || text.empty()) return std::string(text);
    const auto lower = LowerAscii(text);
    const std::string opener = StyleOpener(static_cast<Style>(style), lang);
    if (opener.empty() || lower.rfind(LowerAscii(opener), 0) == 0) return std::string(text);
    if (opener.size() + text.size() <= maxLength) return opener + std::string(text);
    if (maxLength <= opener.size() + 8) return std::string(text);
    std::string body(text);
    body.resize(maxLength - opener.size());
    while (!body.empty() && body.back() == ' ') body.pop_back();
    return opener + body;
}

// Short persona flavor clause used by AIHuman bot messages when the persona
// layer is enabled. Returns empty when no decoration is needed.
inline std::string PersonaFlavor(Persona persona, Language lang, std::uint32_t variant) {
    const std::size_t n = static_cast<std::size_t>(lang) < 8 ? static_cast<std::size_t>(lang) : 0;
    const bool first = (variant & 1u) != 0;
    switch (persona) {
        case Persona::Friendly: {
            static constexpr const char* t[2][8] = {
                {"", "", "", "", "", "", "", ""},
                {"", "", "", "", "", "", "", ""}};
            return t[first ? 1 : 0][n];
        }
        case Persona::Nervous:
            return first ? std::array<const char*, 8>{"Um... ", "Hmm... ", "Hmm... ", "Hmm... ", "Ahm... ", "Euh... ", "Ehm... ", "Eh... "}[n] : std::string();
        case Persona::Arrogant:
            return first ? std::array<const char*, 8>{"Obviously, ", "Evident, ", "Nyilvan, ", "Oczywiscie, ", "Offensichtlich, ", "Evidemment, ", "Ovviamente, ", "Obviamente, "}[n] : std::string();
        case Persona::Calm:
            return first ? std::array<const char*, 8>{"Easy. ", "Usor. ", "Nyugalom. ", "Spokojnie. ", "Ruhig. ", "Doucement. ", "Calma. ", "Calma. "}[n] : std::string();
        case Persona::Competitive:
            return first ? std::array<const char*, 8>{"Win it. ", "Castiga. ", "Nyerd meg. ", "Wygrac. ", "Gewinnen. ", "Gagne. ", "Vinci. ", "Gana. "}[n] : std::string();
        case Persona::Raging:
            return first ? std::array<const char*, 8>{"Argh! ", "Argh! ", "Argh! ", "Argh! ", "Argh! ", "Argh! ", "Argh! ", "Argh! "}[n] : std::string();
        default:
            return {};
    }
}

} }
#endif
