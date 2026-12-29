// Source-grounded, read-only game help. Independent of a model or engine state.
// Only deliberately curated public settings are exposed; never read live
// server/user config files, arbitrary CVARs, RCON credentials or private data.
#ifndef PARAZIT_AI_KNOWLEDGE_H
#define PARAZIT_AI_KNOWLEDGE_H
#include <array>
#include <string>
#include <string_view>

namespace parazit {
namespace ai {
namespace knowledge {

enum class Language { English = 0, Romanian, Hungarian, Polish, German, French, Italian, Spanish, Count };
enum class Topic {
    ClientCvar, ServerCvar, Bind, Config, Class, Weapon, Map, Command, Feature, Guide, Version
};

struct Fact {
    Topic topic;
    const char* key;
    std::array<const char*, 4> answer;
};

// Validated against docs/CLIENT_CVARS.md, docs/SERVER_CVARS.md,
// parazit/parazit-bind.cfg and docs/CONFIGURATION_GUIDE.md. Values refer
// to defaults/shipped templates, never imply that they are the current values.
// ASCII transliteration is intentional for the legacy ET font.
inline constexpr Fact Facts[] = {
    {Topic::ClientCvar, "cg_drawFPS", {"Show FPS: /seta cg_drawFPS 1. Off: 0.",
        "Arata FPS: /seta cg_drawFPS 1. Oprit: 0.",
        "FPS kijelzes: /seta cg_drawFPS 1. Ki: 0.",
        "Pokaz FPS: /seta cg_drawFPS 1. Wylacz: 0."}},
    {Topic::ClientCvar, "cg_lagometer", {"Show network graph: /seta cg_lagometer 1. Off: 0.",
        "Arata graficul de retea: /seta cg_lagometer 1. Oprit: 0.",
        "Halozati grafikon: /seta cg_lagometer 1. Ki: 0.",
        "Pokaz wykres sieci: /seta cg_lagometer 1. Wylacz: 0."}},
    {Topic::ClientCvar, "cg_fov", {"Field of view: /seta cg_fov 100. Shipped PRZAC range: 90-120.",
        "Camp vizual: /seta cg_fov 100. Interval PRZAC livrat: 90-120.",
        "Latomezo: /seta cg_fov 100. Mellekelt PRZAC tartomany: 90-120.",
        "Pole widzenia: /seta cg_fov 100. Zakres w dostarczonym PRZAC: 90-120."}},
    {Topic::ClientCvar, "cg_drawCompass", {"Compass: /seta cg_drawCompass 1. Off: 0.",
        "Busola: /seta cg_drawCompass 1. Oprit: 0.",
        "Iranytu: /seta cg_drawCompass 1. Ki: 0.",
        "Kompas: /seta cg_drawCompass 1. Wylacz: 0."}},
    {Topic::ClientCvar, "cg_drawGun", {"Show weapon model: /seta cg_drawGun 1. Hide: 0.",
        "Arata arma: /seta cg_drawGun 1. Ascunde: 0.",
        "Fegyvermodell: /seta cg_drawGun 1. Elrejt: 0.",
        "Pokaz model broni: /seta cg_drawGun 1. Ukryj: 0."}},
    {Topic::ClientCvar, "cg_crosshairSize", {"Crosshair size: /seta cg_crosshairSize 48 (registered default).",
        "Dimensiune tinta: /seta cg_crosshairSize 48 (implicit).",
        "Celkereszt merete: /seta cg_crosshairSize 48 (alapertek).",
        "Rozmiar celownika: /seta cg_crosshairSize 48 (domyslnie)."}},
    {Topic::ClientCvar, "cg_autoReload", {"Automatic reload: /seta cg_autoReload 1. Off: 0.",
        "Reincarcare automata: /seta cg_autoReload 1. Oprit: 0.",
        "Automatikus ujratoltes: /seta cg_autoReload 1. Ki: 0.",
        "Automatyczne przeladowanie: /seta cg_autoReload 1. Wylacz: 0."}},
    {Topic::ClientCvar, "cg_parazitSoundDebug", {"Sound diagnostics: /seta cg_parazitSoundDebug 1. Normal: 0.",
        "Diagnostic sunet: /seta cg_parazitSoundDebug 1. Normal: 0.",
        "Hangdiagnosztika: /seta cg_parazitSoundDebug 1. Normal: 0.",
        "Diagnostyka dzwieku: /seta cg_parazitSoundDebug 1. Normalnie: 0."}},
    {Topic::ServerCvar, "g_parazitFunnyBots", {"Server-only bitmask: 0 off, 63 all six Funny Bot modes. Not a client setting.",
        "Doar server: 0 oprit, 63 toate cele sase moduri Funny Bot. Nu e CVAR client.",
        "Szerverbeallitas: 0 ki, 63 mind a hat Funny Bot mod. Nem kliensbeallitas.",
        "Tylko serwer: 0 wylacza, 63 wszystkie szesc trybow Funny Bot."}},
    {Topic::ServerCvar, "g_parazitFunnyBotLanguage", {"Server: 0 off, 1 EN, 2 RO, 3 HU, 4 PL, 5 mixed.",
        "Server: 0 oprit, 1 EN, 2 RO, 3 HU, 4 PL, 5 amestecat.",
        "Szerver: 0 ki, 1 EN, 2 RO, 3 HU, 4 PL, 5 vegyes.",
        "Serwer: 0 wyl., 1 EN, 2 RO, 3 HU, 4 PL, 5 mieszane."}},
    {Topic::ServerCvar, "g_parazitFunnyBotInterval", {"Server per-bot chat cooldown: 1000-120000 ms, default 20000.",
        "Server, pauza chat per bot: 1000-120000 ms, implicit 20000.",
        "Szerver, botonkenti chat szunet: 1000-120000 ms, alap 20000.",
        "Serwer, przerwa czatu bota: 1000-120000 ms, domyslnie 20000."}},
    {Topic::ServerCvar, "g_parazitFunnyBotChance", {"Server reaction chance: 0-100 percent, default 25.",
        "Sansa reactie pe server: 0-100 procente, implicit 25.",
        "Szerver reakcio esely: 0-100 szazalek, alap 25.",
        "Szansa reakcji serwera: 0-100 procent, domyslnie 25."}},
    {Topic::ServerCvar, "g_parazitFunnyBotCommands", {"Server: 1 allows safe public Funny commands, 0 disables.",
        "Server: 1 permite comenzi Funny publice sigure, 0 opreste.",
        "Szerver: 1 engedi a biztonsagos nyilvanos Funny parancsokat, 0 ki.",
        "Serwer: 1 wlacza bezpieczne publiczne komendy Funny, 0 wylacza."}},
    {Topic::ServerCvar, "g_parazitFunnyBotSounds", {"Server: 1 allows registered Funny sounds, 0 disables.",
        "Server: 1 permite sunete Funny inregistrate, 0 opreste.",
        "Szerver: 1 engedi a regisztralt Funny hangokat, 0 ki.",
        "Serwer: 1 wlacza zarejestrowane dzwieki Funny, 0 wylacza."}},
    {Topic::ServerCvar, "g_playDead", {"Server: 1 enables Play Dead, 0 disables. Player command: /playdead.",
        "Server: 1 activeaza Play Dead, 0 opreste. Comanda jucator: /playdead.",
        "Szerver: 1 Play Dead be, 0 ki. Jatekos parancs: /playdead.",
        "Serwer: 1 wlacza Play Dead, 0 wylacza. Komenda gracza: /playdead."}},
    {Topic::Bind, "playdead", {"Optional template key: P for Play Dead. Change in PARAZIT Options > Key Bindings.",
        "Tasta optionala din template: P pentru Play Dead. Modifica din Key Bindings.",
        "Opcionalis sablonbillentyu: P a Play Deadhez. Modositas: Key Bindings.",
        "Opcjonalny klawisz z szablonu: P dla Play Dead. Zmien w Key Bindings."}},
    {Topic::Bind, "cpr", {"Optional template key: J for CPR. Change in Key Bindings.",
        "Tasta optionala din template: J pentru CPR. Modifica din Key Bindings.",
        "Opcionalis sablonbillentyu: J a CPR-hez. Modositas: Key Bindings.",
        "Opcjonalny klawisz z szablonu: J dla CPR. Zmien w Key Bindings."}},
    {Topic::Bind, "tacticalping", {"Optional template key: MOUSE4 for tactical ping. Change in Key Bindings.",
        "Tasta optionala: MOUSE4 pentru marcaj tactic. Modifica din Key Bindings.",
        "Opcionalis billentyu: MOUSE4 a taktikai jelzeshez. Modositas: Key Bindings.",
        "Opcjonalny klawisz: MOUSE4 dla znacznika taktycznego. Zmien w Key Bindings."}},
    {Topic::Bind, "parazitprofile", {"Optional template key: F6 for player profile. Change in Key Bindings.",
        "Tasta optionala: F6 pentru profil. Modifica din Key Bindings.",
        "Opcionalis billentyu: F6 a profilhoz. Modositas: Key Bindings.",
        "Opcjonalny klawisz: F6 dla profilu. Zmien w Key Bindings."}},
    {Topic::Config, "backup", {"Save your config manually: /writeconfig backup_parazit-bind.cfg.",
        "Salveaza manual: /writeconfig backup_parazit-bind.cfg.",
        "Kezi mentes: /writeconfig backup_parazit-bind.cfg.",
        "Zapisz konfiguracje recznie: /writeconfig backup_parazit-bind.cfg."}},
    {Topic::Config, "binds", {"Back up existing keys first. Optional template: /exec parazit-bind.cfg.",
        "Salveaza tastele existente. Template optional: /exec parazit-bind.cfg.",
        "Eloszor mentsd a billentyuket. Opcionalis sablon: /exec parazit-bind.cfg.",
        "Najpierw zapisz klawisze. Opcjonalny szablon: /exec parazit-bind.cfg."}},
#include "parazit_ai_knowledge_generated.inc"
};

inline bool EqualKey(std::string_view a, std::string_view b) {
    if (a.size() != b.size() || a.size() > 64) return false;
    auto lower = [](unsigned char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c; };
    for (std::size_t n = 0; n < a.size(); ++n)
        if (lower(a[n]) != lower(b[n])) return false;
    return true;
}

inline const Fact* Find(Topic topic, std::string_view key) {
    for (const auto& fact : Facts)
        if (fact.topic == topic && EqualKey(fact.key, key)) return &fact;
    return nullptr;
}

inline std::string Answer(Topic topic, std::string_view key, Language language) {
    // Curated facts are translated in EN/RO/HU/PL; other detected languages
    // safely receive the English source-grounded entry instead of failing.
    const auto index = static_cast<std::size_t>(language);
    if (index >= static_cast<std::size_t>(Language::Count)) return {};
    const auto tableIndex = index < 4 ? index : 0;
    auto fact = Find(topic, key);
    if (fact) return fact->answer[tableIndex];
    static constexpr std::array<const char*, 4> unknown = {
        "No verified public help entry for that setting.",
        "Nu exista o intrare publica verificata pentru aceasta setare.",
        "Ehhez a beallitashoz nincs ellenorzott nyilvanos leiras.",
        "Brak zweryfikowanego publicznego opisu tego ustawienia."
    };
    return unknown[tableIndex];
}

} // namespace knowledge
} // namespace ai
} // namespace parazit
#endif
