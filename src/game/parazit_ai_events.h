#ifndef PARAZIT_AI_EVENTS_H
#define PARAZIT_AI_EVENTS_H
// PARAZIT-Mod 4.1.1 - contextual Funny AI events. Deterministic, bounded,
// individually configurable and strictly gameplay-safe: rage quit only talks,
// no player is punished, disconnected or removed, and sound reactions only
// request an already registered public Funny sound (never invent IDs).
#include "parazit_ai_knowledge.h"
#include <array>
#include <cstdint>
#include <string>

namespace parazit { namespace ai {

enum class FunnyAIEvent : std::uint8_t {
    RevengeTalk = 0, CamperHunter, NoobDetector, LuckyKill,
    Betrayal, RageQuit, Celebration, SoundReaction, Count
};
constexpr int FunnyAIEventCount = static_cast<int>(FunnyAIEvent::Count);

inline const char* FunnyAIEventName(FunnyAIEvent event) {
    static constexpr const char* names[] = {
        "revenge_talk", "camper_hunter", "noob_detector", "lucky_kill",
        "betrayal", "rage_quit", "celebration", "sound_reaction"
    };
    const auto index = static_cast<std::size_t>(event);
    return index < static_cast<std::size_t>(FunnyAIEventCount) ? names[index] : "unknown";
}
inline const char* FunnyAIEventSwitch(FunnyAIEvent event) {
    static constexpr const char* cvars[] = {
        "g_parazitAIEventRevenge", "g_parazitAIEventCamperHunter", "g_parazitAIEventNoobDetector",
        "g_parazitAIEventLuckyKill", "g_parazitAIEventBetrayal", "g_parazitAIEventRageQuit",
        "g_parazitAIEventCelebration", "g_parazitAIEventSoundReaction"
    };
    const auto index = static_cast<std::size_t>(event);
    return index < static_cast<std::size_t>(FunnyAIEventCount) ? cvars[index] : "";
}

inline int ClampEventChance(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }
inline int ClampEventCooldown(int value) { return value < 1000 ? 1000 : value > 300000 ? 300000 : value; }

struct FunnyEventConfig {
    std::array<bool, FunnyAIEventCount> enabled{};
    int chance = 25;
    int cooldownMs = 15000;
    bool anyEnabled() const {
        for (bool value : enabled) if (value) return true;
        return false;
    }
};
struct FunnyEventContext {
    int killerSlot = -1;
    int victimSlot = -1;
    bool headshot = false;
    bool friendlyFire = false;
    bool revenge = false;
    bool objective = false;
    bool botVictim = false;
    bool killerBot = false;
    int victimFunnyPersonality = -1; // funnybot::Personality numeric value or -1
    int killerFunnyPersonality = -1;
    int streak = 0;
};
struct FunnyEventResult {
    bool fired = false;
    FunnyAIEvent event = FunnyAIEvent::RevengeTalk;
    bool soundHint = false;
    int slot = -1;
    std::string text;
};
struct FunnyEventState {
    std::uint32_t rng = 0x41c64e6du;
    std::array<std::uint32_t, FunnyAIEventCount> last{};
    std::array<std::uint32_t, FunnyAIEventCount> fired{};
    void Reset() {
        rng = 0x41c64e6du;
        last.fill(0);
        fired.fill(0);
    }
    std::uint32_t Next() {
        std::uint32_t x = rng ? rng : 0x41c64e6du;
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        rng = x ? x : 1u;
        return rng;
    }
};

inline bool FunnyEventEligible(FunnyAIEvent event, const FunnyEventContext& ctx) {
    switch (event) {
        case FunnyAIEvent::RevengeTalk: return ctx.revenge;
        case FunnyAIEvent::CamperHunter:
            return ctx.victimFunnyPersonality == 8 || ctx.killerFunnyPersonality == 8; // Camper
        case FunnyAIEvent::NoobDetector:
            return ctx.victimFunnyPersonality == 2; // Noob
        case FunnyAIEvent::LuckyKill: return ctx.headshot;
        case FunnyAIEvent::Betrayal: return ctx.friendlyFire;
        case FunnyAIEvent::RageQuit: return ctx.botVictim && ctx.streak >= 2;
        case FunnyAIEvent::Celebration: return ctx.objective || ctx.streak >= 3;
        case FunnyAIEvent::SoundReaction: return !ctx.friendlyFire && !ctx.objective;
        default: return false;
    }
}

inline std::string FunnyEventText(FunnyAIEvent event, Language lang, std::uint32_t variant) {
    const std::size_t l = static_cast<std::size_t>(lang) < 4 ? static_cast<std::size_t>(lang) : 0;
    static constexpr const char* lines[FunnyAIEventCount][4] = {
        {"Revenge is a dish best served with a rifle.", "Razbunarea se serveste cel mai bine cu o pusca.", "A bosszu a legjobb puskaval talalva.", "Zemsta najlepiej smakuje z karabinem."},
        {"Camper found. Complaint filed. Grenade sent.", "Camper gasit. Plangere depusa. Grenada trimisa.", "Taborozo megtalalva. Panasz elkuldve. Granat elkuldve.", "Camper znaleziony. Skarga zlozona. Granat wyslany."},
        {"New player detected. Welcome to the respawn queue.", "Jucator nou detectat. Bine ai venit in coada de respawn.", "Uj jatekos eszlelve. Udv a visszaparancsolasi sorban.", "Nowy gracz wykryty. Witaj w kolejce do respawnu."},
        {"That headshot was pure luck. We both know it.", "Lovitura aia in cap a fost nor curat. Stim amandoi.", "Az a fejlovas tiszta szerencse volt. Mindketten tudjuk.", "Ten strzal w glowe to czysty fart. Oboje to wiemy."},
        {"Friendly fire? I will remember that name.", "Foc amic? Imi voi aminti numele asta.", "Barati tuz? Emlekezni fogok erre a nevrel.", "Friendly fire? Zapamietam to nazwisko."},
        {"Fine, I am done! Not really, respawning in 3, 2, 1...", "Gata, m-am saturat! Glumesc, reapar in 3, 2, 1...", "Jo, elegem van! Nem igazan, ujraeledek 3, 2, 1...", "Dobra, mam dosc! Nie naprawde, respawn za 3, 2, 1..."},
        {"Victory dance initiated. Do not tell the enemy.", "Dansul victoriei a inceput. Nu spune inamicului.", "A gyozelmi tanc elkezdodott. Ne mondd el az ellenfelnek.", "Taniec zwyciestwa rozpoczety. Nie mow wrogowi."},
        {"Sound reaction: that one deserved a soundtrack.", "Reactie sonora: asta merita o coloana sonora.", "Hangreakcio: ez egy filmzene volt.", "Reakcja dzwiekowa: to zaslugiwalo na muzyke."}
    };
    const auto index = static_cast<std::size_t>(event);
    const auto line = index < static_cast<std::size_t>(FunnyAIEventCount) ? lines[index][l] : "";
    (void)variant;
    return line ? std::string(line) : std::string();
}

inline FunnyEventResult TryFunnyAIEvent(FunnyEventState& state, const FunnyEventConfig& config,
                                        const FunnyEventContext& ctx, std::uint32_t now,
                                        Language lang) {
    FunnyEventResult result;
    if (!config.anyEnabled()) return result;
    const int chance = ClampEventChance(config.chance);
    const int cooldown = ClampEventCooldown(config.cooldownMs);
    if (chance <= 0) return result;
    // Prefer the most specific eligible event first, then scan in enum order.
    static constexpr FunnyAIEvent order[] = {
        FunnyAIEvent::Betrayal, FunnyAIEvent::RevengeTalk, FunnyAIEvent::CamperHunter,
        FunnyAIEvent::NoobDetector, FunnyAIEvent::RageQuit, FunnyAIEvent::Celebration,
        FunnyAIEvent::LuckyKill, FunnyAIEvent::SoundReaction
    };
    for (FunnyAIEvent event : order) {
        const auto index = static_cast<std::size_t>(event);
        if (index >= static_cast<std::size_t>(FunnyAIEventCount) || !config.enabled[index]) continue;
        if (!FunnyEventEligible(event, ctx)) continue;
        if (state.last[index] && now >= state.last[index] && now - state.last[index] < static_cast<std::uint32_t>(cooldown))
            continue;
        if (now < state.last[index]) continue;
        const bool roll = chance >= 100 || static_cast<int>(state.Next() % 100u) < chance;
        if (!roll) continue;
        state.last[index] = now ? now : 1u;
        ++state.fired[index];
        result.fired = true;
        result.event = event;
        result.soundHint = event == FunnyAIEvent::SoundReaction || event == FunnyAIEvent::Celebration;
        result.slot = ctx.killerSlot >= 0 ? ctx.killerSlot : ctx.victimSlot;
        result.text = FunnyEventText(event, lang, static_cast<std::uint32_t>(state.fired[index]));
        return result;
    }
    return result;
}

} }
#endif
