#ifndef PARAZIT_AI_COMMENTATOR_H
#define PARAZIT_AI_COMMENTATOR_H
// PARAZIT-Mod 4.1.1 - advanced live match commentator rules. Every output is
// grounded in actual server events/statistics collected by the hooks; no event
// or statistic is invented. Intermission phrases are delivered as spaced chat
// lines only and never interfere with existing awards or replay cameras.
#include "parazit_ai_knowledge.h"
#include <array>
#include <cstdint>
#include <string>

namespace parazit { namespace ai {

constexpr int CommentatorMaxSlots = 64;

enum class CommentaryEvent : std::uint8_t {
    FirstBlood = 0, Multikill, Revenge, KillStreak, ObjectiveCapture,
    DynamitePlant, DynamiteDefuse, FailedObjective, FriendlyFire, FunnyDeath,
    CloseMatch, Comeback, LastMinuteWin, MatchResult, PlayerOfMatch, EpicFail,
    Summary, Count
};
inline const char* CommentaryEventName(CommentaryEvent event) {
    static constexpr const char* names[] = {
        "first_blood", "multikill", "revenge", "kill_streak", "objective_capture",
        "dynamite_plant", "dynamite_defuse", "failed_objective", "friendly_fire", "funny_death",
        "close_match", "comeback", "last_minute_win", "match_result", "player_of_match", "epic_fail", "summary"
    };
    const auto index = static_cast<std::size_t>(event);
    return index < static_cast<std::size_t>(CommentaryEvent::Count) ? names[index] : "unknown";
}
inline const char* CommentaryEventSwitch(CommentaryEvent event) {
    switch (event) {
        case CommentaryEvent::FirstBlood:
        case CommentaryEvent::Multikill:
        case CommentaryEvent::Revenge:
        case CommentaryEvent::KillStreak: return "g_parazitAICommentatorHype";
        case CommentaryEvent::ObjectiveCapture:
        case CommentaryEvent::DynamitePlant:
        case CommentaryEvent::DynamiteDefuse:
        case CommentaryEvent::FailedObjective: return "g_parazitAICommentatorLive";
        case CommentaryEvent::FriendlyFire: return "g_parazitAICommentatorFails";
        case CommentaryEvent::FunnyDeath:
        case CommentaryEvent::EpicFail: return "g_parazitAICommentatorFails";
        case CommentaryEvent::CloseMatch:
        case CommentaryEvent::Comeback:
        case CommentaryEvent::LastMinuteWin: return "g_parazitAICommentatorComeback";
        case CommentaryEvent::MatchResult: return "g_parazitAICommentatorSummary";
        case CommentaryEvent::PlayerOfMatch: return "g_parazitAICommentatorPotm";
        case CommentaryEvent::Summary: return "g_parazitAICommentatorSummary";
        default: return "";
    }
}

struct CommentatorConfig {
    bool live = false;
    bool hype = true;
    bool fails = true;
    bool comeback = true;
    bool potm = true;
    bool summary = true;
    int cooldownMs = 8000;
};
struct CommentatorSlotStats {
    int kills = 0;
    int deaths = 0;
    int objectives = 0;
    int streak = 0;
    int bestStreak = 0;
    std::uint32_t lastKillTime = 0;
    std::uint32_t multikillStart = 0;
    int multikill = 0;
};
struct CommentatorState {
    std::uint32_t rng = 0x9e3779b9u;
    std::array<CommentatorSlotStats, CommentatorMaxSlots> slots{};
    int totalKills = 0, totalDeaths = 0, totalObjectives = 0;
    int friendlyFire = 0, funnyDeaths = 0, epicFails = 0;
    int dynamitePlanted = 0, dynamiteDefused = 0, failedObjectives = 0;
    bool firstBloodDone = false;
    int objectivesComplete = 0, objectivesTotal = 0;
    int alliesScore = 0, axisScore = 0;
    int biggestLead = 0, leadTeam = 0, leadSwaps = 0;
    int lastLeadTeam = 0;
    std::uint32_t lastSpoken = 0;
    bool potmDone = false, summaryDone = false, resultDone = false;
    int potmSlot = -1;
    std::array<bool, static_cast<std::size_t>(CommentaryEvent::Count)> seen{};
    std::uint32_t Next() {
        std::uint32_t x = rng ? rng : 0x9e3779b9u;
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        rng = x ? x : 1u;
        return rng;
    }
    void Reset() {
        const std::uint32_t seed = rng;
        *this = CommentatorState{};
        rng = seed ? seed : 0x9e3779b9u;
    }
};

struct Commentary {
    bool fire = false;
    CommentaryEvent event = CommentaryEvent::FirstBlood;
    int slot = -1;
    int value = 0;
    int value2 = 0;
    bool soundHint = false;
};

inline int ClampCommentaryCooldown(int value) { return value < 2000 ? 2000 : value > 60000 ? 60000 : value; }

inline bool CommentaryReady(const CommentatorState& state, const CommentatorConfig& config,
                            std::uint32_t now, int cooldownOverride = 0) {
    if (!config.live) return false;
    const int cooldown = cooldownOverride > 0 ? cooldownOverride : ClampCommentaryCooldown(config.cooldownMs);
    if (!state.lastSpoken) return true;
    if (now < state.lastSpoken) return false;
    return now - state.lastSpoken >= static_cast<std::uint32_t>(cooldown);
}
inline void CommentaryMark(CommentatorState& state, CommentatorConfig&, std::uint32_t now) {
    state.lastSpoken = now ? now : 1u;
}
inline void CommentaryTrackScore(CommentatorState& state, int allies, int axis) {
    state.alliesScore = allies;
    state.axisScore = axis;
    const int lead = allies - axis;
    const int team = lead > 0 ? 1 : lead < 0 ? 2 : 0;
    if (team != 0 && team != state.lastLeadTeam) {
        if (state.lastLeadTeam != 0) ++state.leadSwaps;
        state.lastLeadTeam = team;
    }
    const int margin = lead < 0 ? -lead : lead;
    if (margin > state.biggestLead) { state.biggestLead = margin; state.leadTeam = team; }
}

// Actual gameplay hooks. Returned flags are converted to localized chat by
// CommentaryText once the engine applies cooldown and configuration.
inline Commentary OnCommentatorKill(CommentatorState& state, CommentatorConfig& cfg, int killer, int victim,
                                    bool killerBot, bool headshot, bool revenge, int victimFunnyPersonality,
                                    std::uint32_t now) {
    Commentary out;
    ++state.totalKills;
    ++state.totalDeaths;
    if (!cfg.live) return out;
    CommentatorSlotStats* k = (killer >= 0 && killer < CommentatorMaxSlots) ? &state.slots[static_cast<std::size_t>(killer)] : nullptr;
    CommentatorSlotStats* v = (victim >= 0 && victim < CommentatorMaxSlots) ? &state.slots[static_cast<std::size_t>(victim)] : nullptr;
    if (v) ++v->deaths;
    if (k && killer != victim) {
        ++k->kills;
        ++k->streak;
        if (k->streak > k->bestStreak) k->bestStreak = k->streak;
        if (k->lastKillTime && now >= k->lastKillTime && now - k->lastKillTime <= 4000u) {
            if (k->multikillStart == 0 || now - k->multikillStart <= 6000u) { ++k->multikill; }
            else { k->multikill = 2; k->multikillStart = now; }
        } else { k->multikill = 1; k->multikillStart = now; }
        k->lastKillTime = now;
    }
    if (v) v->streak = 0;
    if (!state.firstBloodDone) {
        state.firstBloodDone = true;
        out.fire = cfg.hype;
        out.event = CommentaryEvent::FirstBlood;
        out.slot = killer;
        return out;
    }
    if (k && k->multikill >= 2) {
        out.fire = cfg.hype;
        out.event = CommentaryEvent::Multikill;
        out.slot = killer;
        out.value = k->multikill;
        return out;
    }
    if (revenge) {
        out.fire = cfg.live;
        out.event = CommentaryEvent::Revenge;
        out.slot = killer;
        return out;
    }
    if (k && k->streak >= 3 && k->streak % 3 == 0) {
        out.fire = cfg.hype;
        out.event = CommentaryEvent::KillStreak;
        out.slot = killer;
        out.value = k->streak;
        return out;
    }
    if (victimFunnyPersonality == 2) { // Noob
        ++state.funnyDeaths;
        out.fire = cfg.fails;
        out.event = CommentaryEvent::FunnyDeath;
        out.slot = victim >= 0 ? victim : killer;
        return out;
    }
    if (victimFunnyPersonality == 8) { // Camper
        out.fire = cfg.fails;
        out.event = CommentaryEvent::EpicFail;
        out.slot = victim >= 0 ? victim : killer;
        return out;
    }
    if (killerBot && victim >= 0 && !killerBot) {
        out.fire = false;
    }
    return out;
}

inline Commentary OnCommentatorFriendlyFire(CommentatorState& state, CommentatorConfig& cfg, int attacker) {
    Commentary out;
    ++state.friendlyFire;
    if (cfg.live && cfg.fails) { out.fire = true; out.event = CommentaryEvent::FriendlyFire; out.slot = attacker; }
    return out;
}
inline Commentary OnCommentatorObjective(CommentatorState& state, CommentatorConfig& cfg, int slot, bool captured) {
    Commentary out;
    ++state.totalObjectives;
    if (slot >= 0 && slot < CommentatorMaxSlots) ++state.slots[static_cast<std::size_t>(slot)].objectives;
    if (captured) ++state.objectivesComplete;
    if (cfg.live) { out.fire = true; out.event = CommentaryEvent::ObjectiveCapture; out.slot = slot; out.value = state.objectivesComplete; }
    return out;
}
inline Commentary OnCommentatorDynamite(CommentatorState& state, CommentatorConfig& cfg, int slot, int action) {
    Commentary out;
    if (action == 0) { ++state.dynamitePlanted; out.event = CommentaryEvent::DynamitePlant; }
    else if (action == 1) { ++state.dynamiteDefused; out.event = CommentaryEvent::DynamiteDefuse; }
    else { ++state.failedObjectives; out.event = CommentaryEvent::FailedObjective; }
    if (cfg.live) { out.fire = true; out.slot = slot; }
    return out;
}
inline Commentary OnCommentatorComeback(CommentatorState& state, CommentatorConfig& cfg, int allies, int axis,
                                        int timeLeftSeconds) {
    Commentary out;
    CommentaryTrackScore(state, allies, axis);
    if (!cfg.live || !cfg.comeback) return out;
    if (state.leadSwaps >= 2 && !state.seen[static_cast<std::size_t>(CommentaryEvent::Comeback)]) {
        state.seen[static_cast<std::size_t>(CommentaryEvent::Comeback)] = true;
        out.fire = true; out.event = CommentaryEvent::Comeback; out.value = allies; out.value2 = axis;
        return out;
    }
    if (timeLeftSeconds > 0 && timeLeftSeconds <= 60 && state.biggestLead > 0 &&
        ((state.leadTeam == 1 && axis > allies) || (state.leadTeam == 2 && allies > axis)) &&
        !state.seen[static_cast<std::size_t>(CommentaryEvent::LastMinuteWin)]) {
        state.seen[static_cast<std::size_t>(CommentaryEvent::LastMinuteWin)] = true;
        out.fire = true; out.event = CommentaryEvent::LastMinuteWin; out.value = allies; out.value2 = axis;
    }
    return out;
}
inline int CommentatorPickPotm(const CommentatorState& state) {
    int best = -1, bestScore = -1;
    for (int i = 0; i < CommentatorMaxSlots; ++i) {
        const auto& s = state.slots[static_cast<std::size_t>(i)];
        const int score = s.kills * 3 + s.objectives * 5 + s.bestStreak * 2 - s.deaths;
        if (s.kills || s.objectives) if (score > bestScore) { bestScore = score; best = i; }
    }
    return best;
}
// Intermission sequence: Player of the Match, then Funny Match Summary, then
// Match Result - one line per call, spaced by the supplied cooldown.
inline Commentary OnCommentatorIntermission(CommentatorState& state, CommentatorConfig& cfg,
                                            int allies, int axis, std::uint32_t now) {
    Commentary out;
    CommentaryTrackScore(state, allies, axis);
    if (!cfg.live) return out;
    if (state.potmSlot < 0) state.potmSlot = CommentatorPickPotm(state);
    if (cfg.potm && !state.potmDone && state.potmSlot >= 0 && CommentaryReady(state, cfg, now, 4000)) {
        out.fire = true; out.event = CommentaryEvent::PlayerOfMatch; out.slot = state.potmSlot;
        const auto& s = state.slots[static_cast<std::size_t>(state.potmSlot)];
        out.value = s.kills; out.value2 = s.objectives;
        return out;
    }
    if (cfg.summary && state.potmDone && !state.summaryDone && CommentaryReady(state, cfg, now, 4000)) {
        out.fire = true; out.event = CommentaryEvent::Summary; out.value = allies; out.value2 = axis;
        return out;
    }
    if (cfg.summary && state.summaryDone && !state.resultDone && CommentaryReady(state, cfg, now, 4000)) {
        out.fire = true; out.event = CommentaryEvent::MatchResult; out.value = allies; out.value2 = axis;
        return out;
    }
    return out;
}
// Commit only after the engine actually delivered the intermission line, so a
// temporary spam-quota collision retries instead of silently losing the event.
inline void CommitCommentatorIntermission(CommentatorState& state, CommentatorConfig& cfg,
                                          const Commentary& out, std::uint32_t now) {
    if (!out.fire) return;
    if (out.event == CommentaryEvent::PlayerOfMatch) state.potmDone = true;
    else if (out.event == CommentaryEvent::Summary) state.summaryDone = true;
    else if (out.event == CommentaryEvent::MatchResult) state.resultDone = true;
    else return;
    CommentaryMark(state, cfg, now);
}

inline std::string CommentaryText(CommentaryEvent event, Language lang, const std::string& who,
                                  int a = 0, int b = 0) {
    const std::size_t l = static_cast<std::size_t>(lang) < 4 ? static_cast<std::size_t>(lang) : 0;
    auto L = [l](const char* en, const char* ro, const char* hu, const char* pl) -> const char* {
        static constexpr int none = 0; (void)none;
        const char* values[4] = {en, ro, hu, pl};
        return values[l];
    };
    const std::string name = who.empty() ? L("A player", "Un jucator", "Egy jatekos", "Gracz") : who;
    const std::string sa = std::to_string(a), sb = std::to_string(b);
    switch (event) {
        case CommentaryEvent::FirstBlood:
            return name + L(" draws first blood!", " deschide scorul cu primul sange!", " megszerzi az elso vert!", " przelewa pierwsza krew!");
        case CommentaryEvent::Multikill:
            return name + L(" scores a multikill (", " reuseste un multikill (", " multikillt er el (", " zalicza multikill (") + sa + ")!";
        case CommentaryEvent::Revenge:
            return name + L(" gets revenge!", " isi ia revansa!", " bosszut all!", " bierze odwet!");
        case CommentaryEvent::KillStreak:
            return name + L(" is on a kill streak: ", " este pe serie de eliminari: ", " olose sorozatban: ", " ma serie zabojstw: ") + sa + "!";
        case CommentaryEvent::ObjectiveCapture:
            return L("Objective captured! Total: ", "Obiectiv capturat! Total: ", "Cel elfoglalva! Osszesen: ", "Cel przejety! Razem: ") + sa + ".";
        case CommentaryEvent::DynamitePlant:
            return L("Dynamite planted! Defend it!", "Dinamita a fost amplasata! Aparati-o!", "Dinamit elhelyezve! Vedjetek!", "Dynamit podlozony! Broncie go!");
        case CommentaryEvent::DynamiteDefuse:
            return L("Dynamite defused! Great save!", "Dinamita a fost dezamorsata! Salvare mare!", "Dinamit hatastalanitva! Nagy mentes!", "Dynamit rozbrojony! Swietna obrona!");
        case CommentaryEvent::FailedObjective:
            return L("Objective failed. Regroup and try again.", "Obiectiv esuat. Regrupare si incercam din nou.", "Cel sikertelen. Csoportosulj es probald ujra.", "Cel nieudany. Zbierzcie sie i sprobujcie ponownie.");
        case CommentaryEvent::FriendlyFire:
            return name + L(" hit a teammate! Watch your fire!", " a lovit un coechipier! Atentie la foc!", " csapattarsat talalta el! Figyelem a tuzre!", " trafil sojusznika! Uwazaj na ogien!");
        case CommentaryEvent::FunnyDeath:
            return name + L(" found a very creative way to die.", " a gasit o metoda foarte creativa de a muri.", " nagyon kreativ modon halt meg.", " znalazl bardzo kreatywny sposob na smierc.");
        case CommentaryEvent::EpicFail:
            return L("Epic fail! Even the camper is embarrassed.", "Epic fail! Pana si camperul e stanjenit.", "Epic fail! Meg a taborozo is zavarban van.", "Epic fail! Nawet camper jest zazenowany.");
        case CommentaryEvent::CloseMatch:
            return L("This match is too close to call: ", "Meciul e prea strans ca sa-l ghicesc: ", "Ez a meccs tul szoros: ", "Ten mecz jest zbyt wyrownany: ") + sa + "-" + sb + ".";
        case CommentaryEvent::Comeback:
            return L("What a comeback! The score is now ", "Ce revenire! Scorul este acum ", "Micsoda visszateres! Az allas most ", "Jaki powrot! Wynik to teraz ") + sa + "-" + sb + "!";
        case CommentaryEvent::LastMinuteWin:
            return L("Last-minute drama! Score: ", "Drama pe ultimul minut! Scor: ", "Utolso perces drama! Allas: ", "Dramat w ostatniej minucie! Wynik: ") + sa + "-" + sb + "!";
        case CommentaryEvent::MatchResult:
            return L("Final result: Allies ", "Rezultat final: Aliati ", "Vegeredmeny: Szovetsegesek ", "Wynik koncowy: Alianci ") + sa +
                L(" - Axis ", " - Axa ", " - Tengely ", " - Os ") + sb + ".";
        case CommentaryEvent::PlayerOfMatch:
            return L("Player of the Match: ", "Jucatorul meciului: ", "A meccs jatekosa: ", "Gracz meczu: ") + name +
                L(" with ", " cu ", " ezzel: ", " z wynikiem ") + sa + L(" kills and ", " eliminari si ", " kiloves es ", " zabojstw i ") + sb +
                L(" objective events!", " evenimente de obiectiv!", " cel esemeny!", " zdarzen celu!");
        case CommentaryEvent::Summary:
            return L("Funny match summary: ", "Rezumat haios al meciului: ", "Vicces meccsosszefoglalo: ", "Zabawny skrot meczu: ") + sa + "-" + sb +
                L(" final score. The bots demand a rematch!", " scor final. Botii cer revansa!", " vegeredmeny. A botok visszavagast kovetelnek!", " wynik koncowy. Boty domagaja sie rewanzu!");
        default:
            return {};
    }
}

} }
#endif
