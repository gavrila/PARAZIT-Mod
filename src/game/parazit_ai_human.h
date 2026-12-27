#pragma once
// PARAZIT-Mod 4.1.0 - bounded deterministic human-like AI extension rules.
// Pure rules, no engine syscalls or global state: independently toggleable
// systems extend the existing 4.0.5 Funny Bot/Omni-Bot data. Every output is
// fixed, localized ASCII text or a bounded numeric profile; no invented
// commands, rewards, hidden information or model-controlled admin actions.
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>

namespace parazit {
namespace aihuman {

constexpr int MaxSlots = 64;

enum class System : std::uint8_t {
    Personalities = 0,       // 1 existing 16 personalities + bounded traits
    HumanGameplay,           // 2 bounded rule-driven variation
    DynamicEmotions,         // 3 existing six emotions + contextual reactions
    MemoryRivalry,           // 4 existing memory/rivalry feedback
    TacticalCommander,       // 5 team-aware objective guidance
    NaturalConversation,     // 6 short deterministic conversation prompts
    PlayerRecognition,       // 7 session-local human greeting, no personal data
    ArgumentsDrama,          // 8 rate-limited rival banter
    DynamicSound,            // 9 allowlisted selection bias only
    GameAssistant,           // 10 verified private assistant
    MatchCommentator,        // 11 concise event commentary
    IntermissionShow,        // 12 recap + story at round/map end
    HumanReactions,          // 13 kill/death/medic/ammo/objective reactions
    LearningAdaptation,      // 14 bounded local statistics adaptation
    DynamicChallenges,       // 15 local goals without invented rewards
    HumanHabits,             // 16 deterministic varied habits
    PersonalityEvolution,    // 17 bounded resettable trait drift
    PlayerProfile,           // 18 local-only bot profile summary
    AdminControls,           // 19 status/CVAR read-only control info
    MatchStory,              // 20 brief event-grounded match narrative
    Count
};
constexpr int SystemCount = static_cast<int>(System::Count);

inline constexpr std::uint32_t Bit(System system) {
    return 1u << static_cast<std::uint8_t>(system);
}
inline constexpr std::uint32_t AllSystems = (1u << SystemCount) - 1u;

inline const char* SystemKey(System system) {
    static constexpr const char* names[SystemCount] = {
        "personalities", "human_gameplay", "emotions", "memory_rivalry",
        "tactical_commander", "natural_conversation", "player_recognition",
        "arguments_drama", "dynamic_sound", "game_assistant", "commentator",
        "intermission_show", "human_reactions", "learning_adaptation",
        "challenges", "human_habits", "personality_evolution", "player_profile",
        "admin_controls", "match_story"
    };
    const auto index = static_cast<std::uint8_t>(system);
    return index < SystemCount ? names[index] : "unknown";
}
inline const char* SystemCvar(System system) {
    static constexpr const char* cvars[SystemCount] = {
        "g_parazitFunnyBotPersonality", "g_parazitAIHumanGameplay",
        "g_parazitFunnyBotEmotions", "g_parazitFunnyBotMemory",
        "g_parazitAITacticalCommander", "g_parazitAINaturalChat",
        "g_parazitAIRecognition", "g_parazitAIArguments",
        "g_parazitAIDynamicSound", "g_parazitAIAssistant", "g_parazitAICommentator",
        "g_parazitAIIntermission", "g_parazitAIHumanReactions", "g_parazitAILearning",
        "g_parazitAIChallenges", "g_parazitAIHabits", "g_parazitAIPersonalityEvolution",
        "g_parazitAIProfile", "g_parazitAIAdmin", "g_parazitAIStory"
    };
    const auto index = static_cast<std::uint8_t>(system);
    return index < SystemCount ? cvars[index] : "";
}

enum class Lang : std::uint8_t { En = 0, Ro, Hu, Pl };
inline Lang PickLang(int languageMode, unsigned int variant) {
    if (languageMode >= 1 && languageMode <= 4) return static_cast<Lang>(languageMode - 1);
    if (languageMode == 5) return static_cast<Lang>(variant % 4u);
    return Lang::En;
}
inline std::string Local(Lang lang, const std::array<const char*, 4>& texts) {
    const auto index = static_cast<std::size_t>(lang);
    return texts[index < 4 ? index : 0];
}

struct Traits {
    int aggression = 50;
    int sociability = 50;
    int caution = 50;
    int loyalty = 50;
    int humor = 50;
    int focus = 50;
};
struct Profile {
    int kills = 0;
    int deaths = 0;
    int revives = 0;
    int objectives = 0;
    int ammo = 0;
    int medic = 0;
    int chats = 0;
    int rounds = 0;
};
struct BotState {
    bool initialized = false;
    int personality = 0;
    Traits traits;
    Profile profile;
    int evolutionSteps = 0;
    int adaptationSteps = 0;
    int habitPhase = 0;
};
struct Challenge {
    bool active = false;
    bool completed = false;
    int kind = 0;       // 0 kills, 1 revives, 2 objectives, 3 support
    int target = 0;
    int progress = 0;
    int speaker = -1;
    std::uint32_t started = 0;
};
struct State {
    bool initialized = false;
    std::uint32_t systems = 0;
    std::uint32_t rng = 1;
    int mapNumber = 0;
    int enabledCount = 0;
    std::array<BotState, MaxSlots> bots{};
    std::array<bool, MaxSlots> humanSeen{};
    int humansSeen = 0;
    int totalKills = 0, totalDeaths = 0, totalRevives = 0, totalObjectives = 0;
    int totalSupport = 0;
    std::array<std::uint32_t, SystemCount> lastEmit{};
    std::array<std::uint32_t, SystemCount> emitCount{};
    Challenge challenge;
    bool storyReady = false;
    bool storyShown = false;
    bool intermissionShown = false;
    Challenge lastChallenge;
};

inline std::uint32_t Next(State& state) {
    std::uint32_t x = state.rng ? state.rng : 0x9e3779b9u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    state.rng = x ? x : 0x1u;
    return state.rng;
}
inline int MinInt(int a, int b) { return a < b ? a : b; }
inline int MaxInt(int a, int b) { return a > b ? a : b; }

inline bool Chance(State& state, int percent) {
    percent = MaxInt(0, MinInt(100, percent));
    if (percent <= 0) return false;
    if (percent >= 100) return true;
    return static_cast<int>(Next(state) % 100u) < percent;
}
inline int ClampTrait(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }

inline void CountEnabled(State& state) {
    state.enabledCount = 0;
    for (int i = 0; i < SystemCount; ++i)
        if (state.systems & (1u << i)) ++state.enabledCount;
}
inline bool Enabled(const State& state, System system) {
    return (state.systems & Bit(system)) != 0;
}
inline bool Ready(const State& state, System system, std::uint32_t now, std::uint32_t cooldownMs) {
    const auto index = static_cast<std::size_t>(system);
    if (index >= SystemCount || !Enabled(state, system)) return false;
    const auto last = state.lastEmit[index];
    if (!last) return true;
    if (now < last) return true;
    return now - last >= cooldownMs;
}
inline void Mark(State& state, System system, std::uint32_t now) {
    const auto index = static_cast<std::size_t>(system);
    if (index < SystemCount) {
        state.lastEmit[index] = now ? now : 1u;
        ++state.emitCount[index];
    }
}

inline Traits TraitsForPersonality(int personality, std::uint32_t seed) {
    Traits t;
    const int p = ((personality % 16) + 16) % 16;
    t.aggression = 50 + ((p % 4) - 1) * 10;
    t.sociability = 50 + (((p / 2) % 4) - 1) * 8;
    t.caution = 50 + ((p % 3) - 1) * 9;
    t.loyalty = 50 + ((p % 5) - 2) * 5;
    t.humor = 50 + (((p / 3) % 3) - 1) * 10;
    t.focus = 50 + (((seed ^ static_cast<std::uint32_t>(p * 31)) % 21u) - 10);
    t.aggression = ClampTrait(t.aggression);
    t.sociability = ClampTrait(t.sociability);
    t.caution = ClampTrait(t.caution);
    t.loyalty = ClampTrait(t.loyalty);
    t.humor = ClampTrait(t.humor);
    t.focus = ClampTrait(t.focus);
    return t;
}

inline void ResetAll(State& state) {
    const std::uint32_t systems = state.systems;
    const std::uint32_t seed = state.rng;
    state = State{};
    state.systems = systems;
    state.rng = seed ? seed : 1u;
    state.initialized = true;
    CountEnabled(state);
}
inline void StartMap(State& state, std::uint32_t seed, std::uint32_t systems) {
    const auto oldBots = state.bots;
    const auto oldHumans = state.humanSeen;
    const int oldHumansSeen = state.humansSeen;
    const int mapNumber = state.mapNumber + 1;
    const bool wasInitialized = state.initialized;
    state = State{};
    state.initialized = true;
    state.systems = systems & AllSystems;
    state.rng = seed ? seed : 1u;
    state.mapNumber = mapNumber;
    if (wasInitialized) {
        state.bots = oldBots;
        state.humanSeen = oldHumans;
        state.humansSeen = oldHumansSeen;
    }
    CountEnabled(state);
}
inline void ResetSlot(State& state, int slot) {
    if (slot >= 0 && slot < MaxSlots) state.bots[slot] = BotState{};
}
inline void InitBot(State& state, int slot, int personality, std::uint32_t now) {
    (void)now;
    if (slot < 0 || slot >= MaxSlots) return;
    auto& bot = state.bots[slot];
    if (bot.initialized && bot.personality == personality) return;
    const bool hadTraits = bot.initialized && bot.personality == personality;
    Traits traits = hadTraits ? bot.traits : TraitsForPersonality(personality, state.rng ^ static_cast<std::uint32_t>(slot + 1));
    Profile profile = hadTraits ? bot.profile : Profile{};
    bot = BotState{};
    bot.initialized = true;
    bot.personality = personality;
    bot.traits = traits;
    bot.profile = profile;
    bot.habitPhase = static_cast<int>((state.rng + static_cast<std::uint32_t>(slot * 7)) % 16u);
}
inline int ChanceModifier(const State& state, int slot) {
    if (!state.initialized || slot < 0 || slot >= MaxSlots) return 0;
    const auto& bot = state.bots[slot];
    if (!bot.initialized) return 0;
    int delta = 0;
    if (Enabled(state, System::HumanGameplay)) delta += (bot.traits.sociability - 50) / 10;
    if (Enabled(state, System::HumanHabits)) delta += (bot.traits.humor - 50) / 15 + (bot.habitPhase % 3) - 1;
    if (Enabled(state, System::LearningAdaptation)) delta += (bot.profile.rounds > 0 ? 1 : 0);
    if (Enabled(state, System::PersonalityEvolution)) delta += (bot.evolutionSteps > 0 ? 1 : 0);
    return MaxInt(-8, MinInt(8, delta));
}
inline unsigned int AdjustIndex(const State& state, int slot, unsigned int index, unsigned int count) {
    if (!count) return 0;
    if (!state.initialized || slot < 0 || slot >= MaxSlots || !Enabled(state, System::DynamicSound)) return index % count;
    const auto& bot = state.bots[slot];
    if (!bot.initialized) return index % count;
    const unsigned int offset = static_cast<unsigned int>(MaxInt(0, bot.traits.humor / 20 + bot.profile.kills / 3 + bot.habitPhase));
    return (index + offset) % count;
}

struct Outcome {
    std::uint32_t suggest = 0;
    int slot = -1;
    int variant = 0;
    int value = 0;
    bool challengeCompleted = false;
};

inline void AdvanceChallenge(State& state, int kind, int amount, int speaker, Outcome& outcome) {
    auto& ch = state.challenge;
    if (!ch.active || ch.kind != kind || amount <= 0) return;
    ch.progress = MinInt(ch.target, ch.progress + amount);
    if (ch.progress >= ch.target) {
        ch.active = false;
        ch.completed = true;
        state.lastChallenge = ch;
        outcome.challengeCompleted = true;
        outcome.suggest |= Bit(System::DynamicChallenges);
        outcome.variant = ch.kind;
        outcome.slot = speaker >= 0 ? speaker : ch.speaker;
    }
}
inline bool StartChallenge(State& state, std::uint32_t now) {
    if (!state.initialized || state.challenge.active || !Enabled(state, System::DynamicChallenges)) return false;
    int members = 0;
    for (int i = 0; i < MaxSlots; ++i) if (state.bots[i].initialized) ++members;
    if (members < 2) return false;
    auto& ch = state.challenge;
    const int kind = static_cast<int>((state.mapNumber + Next(state) + state.totalKills + state.totalRevives + state.totalObjectives) % 4);
    static constexpr int targets[4] = {3, 2, 1, 2};
    ch = Challenge{};
    ch.active = true;
    ch.kind = kind;
    ch.target = targets[kind];
    ch.progress = 0;
    ch.started = now ? now : 1u;
    for (int i = 0; i < MaxSlots; ++i) if (state.bots[i].initialized) { ch.speaker = i; break; }
    if (state.challenge.speaker >= 0) {
        state.bots[state.challenge.speaker].habitPhase = (state.bots[state.challenge.speaker].habitPhase + 1) % 16;
    }
    return true;
}

inline void Adapt(State& state, int slot, int aggression, int sociability, int focus, int loyalty) {
    if (slot < 0 || slot >= MaxSlots) return;
    auto& bot = state.bots[slot];
    if (!bot.initialized) return;
    if (Enabled(state, System::LearningAdaptation)) {
        bot.profile.chats = MinInt(100000, bot.profile.chats);
        bot.traits.aggression = ClampTrait(bot.traits.aggression + aggression);
        bot.traits.sociability = ClampTrait(bot.traits.sociability + sociability);
        bot.traits.focus = ClampTrait(bot.traits.focus + focus);
        bot.traits.loyalty = ClampTrait(bot.traits.loyalty + loyalty);
        ++bot.adaptationSteps;
    }
    if (Enabled(state, System::PersonalityEvolution)) {
        const int step = (bot.evolutionSteps % 2 == 0) ? 1 : -1;
        bot.traits.aggression = ClampTrait(bot.traits.aggression + step * (aggression ? 1 : 0));
        bot.traits.sociability = ClampTrait(bot.traits.sociability + step * (sociability ? 1 : 0));
        bot.traits.focus = ClampTrait(bot.traits.focus + step * (focus ? 1 : 0));
        ++bot.evolutionSteps;
    }
}

inline Outcome OnDeath(State& state, int victim, bool victimBot, std::uint32_t now) {
    (void)now;
    Outcome out;
    ++state.totalDeaths;
    if (victimBot && victim >= 0 && victim < MaxSlots && state.bots[victim].initialized) {
        ++state.bots[victim].profile.deaths;
        Adapt(state, victim, -1, 0, -1, 0);
        out.slot = victim;
        out.suggest |= Bit(System::HumanReactions);
    }
    return out;
}
inline Outcome OnKill(State& state, int killer, int victim, bool killerBot, bool victimBot,
                      bool rival, bool headshot, std::uint32_t now) {
    Outcome out;
    ++state.totalKills;
    const int speaker = killerBot ? killer : victim;
    if (killerBot && killer >= 0 && killer < MaxSlots && state.bots[killer].initialized) {
        ++state.bots[killer].profile.kills;
        Adapt(state, killer, 1, 0, headshot ? 1 : 0, 0);
        out.slot = killer;
        out.suggest |= Bit(System::MatchCommentator) | Bit(System::HumanReactions);
        if (rival) out.suggest |= Bit(System::ArgumentsDrama) | Bit(System::MemoryRivalry);
    }
    if (victimBot && victim >= 0 && victim < MaxSlots && state.bots[victim].initialized) {
        ++state.bots[victim].profile.deaths;
        Adapt(state, victim, 0, 0, -1, 0);
        if (out.slot < 0) out.slot = victim;
    }
    out.variant = rival ? 2 : headshot ? 1 : 0;
    AdvanceChallenge(state, 0, 1, speaker, out);
    (void)now;
    return out;
}
inline Outcome OnRevive(State& state, int medic, int patient, bool medicBot, std::uint32_t now) {
    (void)patient; (void)now;
    Outcome out;
    ++state.totalRevives;
    if (medicBot && medic >= 0 && medic < MaxSlots && state.bots[medic].initialized) {
        ++state.bots[medic].profile.revives;
        Adapt(state, medic, 0, 1, 0, 1);
        out.slot = medic;
    }
    out.suggest |= Bit(System::MatchCommentator) | Bit(System::HumanReactions) | Bit(System::NaturalConversation);
    out.variant = 1;
    AdvanceChallenge(state, 1, 1, out.slot, out);
    return out;
}
inline Outcome OnObjective(State& state, int slot, bool bot, std::uint32_t now) {
    (void)now;
    Outcome out;
    ++state.totalObjectives;
    if (bot && slot >= 0 && slot < MaxSlots && state.bots[slot].initialized) {
        ++state.bots[slot].profile.objectives;
        Adapt(state, slot, 0, 1, 1, 1);
        out.slot = slot;
    }
    out.suggest |= Bit(System::MatchCommentator) | Bit(System::TacticalCommander) | Bit(System::HumanReactions);
    out.variant = 2;
    AdvanceChallenge(state, 2, 1, out.slot, out);
    return out;
}
inline Outcome OnVoiceRequest(State& state, int slot, bool medicRequest, bool bot, std::uint32_t now) {
    (void)now;
    Outcome out;
    ++state.totalSupport;
    if (bot && slot >= 0 && slot < MaxSlots && state.bots[slot].initialized) {
        if (medicRequest) ++state.bots[slot].profile.medic;
        else ++state.bots[slot].profile.ammo;
        out.slot = slot;
    }
    out.suggest |= Bit(System::HumanReactions) | Bit(System::NaturalConversation);
    out.variant = medicRequest ? 3 : 4;
    AdvanceChallenge(state, 3, 1, out.slot, out);
    return out;
}
inline Outcome OnRoundEnd(State& state, int winningTeam, std::uint32_t now) {
    (void)winningTeam; (void)now;
    Outcome out;
    for (auto& bot : state.bots) if (bot.initialized) ++bot.profile.rounds;
    state.storyReady = true;
    state.storyShown = false;
    state.intermissionShown = false;
    state.challenge = Challenge{};
    out.suggest |= Bit(System::IntermissionShow) | Bit(System::MatchStory) | Bit(System::MatchCommentator);
    out.variant = 3;
    return out;
}
inline Outcome OnHumanConnect(State& state, int slot, std::uint32_t now) {
    (void)now;
    Outcome out;
    const bool returning = slot >= 0 && slot < MaxSlots && state.humanSeen[slot];
    if (slot >= 0 && slot < MaxSlots && !state.humanSeen[slot]) {
        state.humanSeen[slot] = true;
        ++state.humansSeen;
    }
    out.variant = returning ? 1 : 0;
    out.suggest |= Bit(System::PlayerRecognition);
    return out;
}

inline std::string CommanderText(Lang lang, int complete, int total, bool known) {
    if (!known) return Local(lang, {
        "Objective guidance: check the command map and push with your team.",
        "Indrumare obiectiv: verifica harta tactica si avanseaza cu echipa.",
        "Celiranyitas: nezd a taktikai terkepet es haladj a csapattal.",
        "Wskazowka celu: sprawdz mape taktyczna i idz z druzyna."});
    return Local(lang, {"Objective update: ", "Actualizare obiectiv: ", "Cel allapot: ", "Stan celu: "}) +
        std::to_string(complete) + "/" + std::to_string(total) +
        Local(lang, {" completed. Keep moving as a team.", " finalizate. Avanseaza cu echipa.",
                     " teljesitve. Haladj a csapattal.", " ukonczone. Dzialaj z druzyna."});
}
inline std::string CommentatorText(Lang lang, int variant) {
    switch (((variant % 4) + 4) % 4) {
    case 1: return Local(lang, {"Headshot! Clean finish.", "Lovitura in cap! Executie curata.", "Fejlovas! Tiszta befejezes.", "Strzal w glowe! Czyste wykonczenie."});
    case 2: return Local(lang, {"Rivalry settled for now!", "Rivalitatea s-a rezolvat deocamdata!", "A rivalizalas egy idore lezarva!", "Rywalizacja chwilowo rozstrzygnieta!"});
    case 3: return Local(lang, {"Strong team play this round!", "Joc de echipa puternic in runda asta!", "Eros csapatjatek ebben a korben!", "Mocna gra zespolowa w tej rundzie!"});
    default: return Local(lang, {"Good kill! Keep the pressure on.", "Eliminare buna! Mentine presiunea.", "Jo kiloves! Tartsd a nyomast.", "Dobre zabicie! Utrzymaj presje."});
    }
}
inline std::string DramaText(Lang lang, int variant) {
    return (variant & 1)
        ? Local(lang, {"This is not over! Rematch next life.", "Nu s-a terminat! Revansa in viata urmatoare.", "Ennek meg nincs vege! Visszavagas a kovetkezo eletben.", "To jeszcze nie koniec! Rewanz w nastepnym zyciu."})
        : Local(lang, {"We will settle this on the battlefield.", "Ne vom rezolva contul pe campul de lupta.", "Ezt a csatateren rendezzuk.", "Wyjasnimy to na polu bitwy."});
}
inline std::string ReactionText(Lang lang, int variant) {
    switch (((variant % 5) + 5) % 5) {
    case 1: return Local(lang, {"Thanks for the revive!", "Multumesc pentru reanimare!", "Koszi az ujraelesztest!", "Dzieki za reanimacje!"});
    case 2: return Local(lang, {"Objective secured. Good work!", "Obiectiv asigurat. Buna treaba!", "Cel biztositva. Szep munka!", "Cel zabezpieczony. Dobra robota!"});
    case 3: return Local(lang, {"Medic on the way! Hold on.", "Medicul vine! Rezista.", "A medic jon! Tartsd ki.", "Medyk juz idzie! Trzymaj sie."});
    case 4: return Local(lang, {"Ammo coming up!", "Munitia vine!", "A loszer jon!", "Amunicja juz idzie!"});
    default: return Local(lang, {"Tough fight. Regroup and push.", "Lupta grea. Regrupeaza-te si avanseaza.", "Kemeny harc. Csoportosulj es nyomulj.", "Ciezka walka. Zbierz sie i napieraj."});
    }
}
inline std::string NaturalText(Lang lang, int variant) {
    switch (((variant % 4) + 4) % 4) {
    case 1: return Local(lang, {"Good call. Let us push together.", "Buna decizie. Avansam impreuna.", "Jo dontes. Nyomuljunk egyutt.", "Dobra decyzja. Naprzod razem."});
    case 2: return Local(lang, {"I will cover this side.", "Acopar partea asta.", "Ezt az oldalt fedezem.", "Oslonie te strone."});
    case 3: return Local(lang, {"Stay close and watch the corners.", "Stai aproape si pazeste colturile.", "Maradj kozel es figyeld a sarkokat.", "Trzymaj sie blisko i uwazaj na rogi."});
    default: return Local(lang, {"Nice work, keep it up.", "Buna treaba, continua asa.", "Szep munka, folytasd.", "Dobra robota, tak trzymaj."});
    }
}
inline std::string ChallengeText(const State& state, Lang lang) {
    const auto& ch = state.challenge;
    const char* names = ch.kind == 0 ? "eliminations" : ch.kind == 1 ? "revives" :
        ch.kind == 2 ? "objective events" : "support calls";
    const char* namesRo = ch.kind == 0 ? "eliminari" : ch.kind == 1 ? "reanimari" :
        ch.kind == 2 ? "obiective" : "apeluri de sprijin";
    const char* namesHu = ch.kind == 0 ? "kilovesek" : ch.kind == 1 ? "ujraelesztesek" :
        ch.kind == 2 ? "cel esemenyek" : "tamogato hivasok";
    const char* namesPl = ch.kind == 0 ? "eliminacje" : ch.kind == 1 ? "reanimacje" :
        ch.kind == 2 ? "zdarzenia celu" : "wezwania wsparcia";
    switch (lang) {
    case Lang::Ro: return std::string("Provocare locala: ") + namesRo + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ". Fara recompense inventate.";
    case Lang::Hu: return std::string("Helyi kihivas: ") + namesHu + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ". Nincs kitalalt jutalom.";
    case Lang::Pl: return std::string("Lokalne wyzwanie: ") + namesPl + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ". Bez wymyslonych nagrod.";
    default: return std::string("Local challenge: ") + names + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ". No invented rewards.";
    }
}
inline std::string ChallengeCompleteText(const State& state, Lang lang) {
    const Challenge& ch = (state.challenge.completed ? state.challenge : state.lastChallenge);
    const char* names = ch.kind == 0 ? "eliminations" : ch.kind == 1 ? "revives" :
        ch.kind == 2 ? "objective events" : "support calls";
    switch (lang) {
    case Lang::Ro: return std::string("Provocare finalizata: ") + names + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ".";
    case Lang::Hu: return std::string("Kihivas teljesitve: ") + names + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ".";
    case Lang::Pl: return std::string("Wyzwanie ukonczone: ") + names + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ".";
    default: return std::string("Challenge complete: ") + names + " " + std::to_string(ch.progress) + "/" + std::to_string(ch.target) + ".";
    }
}
inline std::string StoryText(const State& state, Lang lang) {
    switch (lang) {
    case Lang::Ro: return "Povestea meciului: " + std::to_string(state.totalKills) + " elimina in total, " +
        std::to_string(state.totalRevives) + " reanimari si " + std::to_string(state.totalObjectives) + " evenimente de obiectiv.";
    case Lang::Hu: return "A meccs tortenete: " + std::to_string(state.totalKills) + " osszes kiloves, " +
        std::to_string(state.totalRevives) + " ujraelesztes es " + std::to_string(state.totalObjectives) + " cel esemeny.";
    case Lang::Pl: return "Historia meczu: " + std::to_string(state.totalKills) + " eliminacji, " +
        std::to_string(state.totalRevives) + " reanimacji i " + std::to_string(state.totalObjectives) + " zdarzen celu.";
    default: return "Match story: " + std::to_string(state.totalKills) + " total eliminations, " +
        std::to_string(state.totalRevives) + " revives and " + std::to_string(state.totalObjectives) + " objective events.";
    }
}
inline std::string ProfileText(const State& state, int slot, Lang lang) {
    if (slot < 0 || slot >= MaxSlots || !state.bots[slot].initialized) return std::string();
    const auto& bot = state.bots[slot];
    const auto& p = bot.profile;
    switch (lang) {
    case Lang::Ro: return "Profil bot: eliminari=" + std::to_string(p.kills) + " decese=" + std::to_string(p.deaths) +
        " reanimari=" + std::to_string(p.revives) + " obiective=" + std::to_string(p.objectives) + " evolutie=" + std::to_string(bot.evolutionSteps) + ".";
    case Lang::Hu: return "Bot profil: kilovesek=" + std::to_string(p.kills) + " halalok=" + std::to_string(p.deaths) +
        " ujraelesztesek=" + std::to_string(p.revives) + " celok=" + std::to_string(p.objectives) + " fejlodes=" + std::to_string(bot.evolutionSteps) + ".";
    case Lang::Pl: return "Profil bota: eliminacje=" + std::to_string(p.kills) + " zgony=" + std::to_string(p.deaths) +
        " reanimacje=" + std::to_string(p.revives) + " cele=" + std::to_string(p.objectives) + " ewolucja=" + std::to_string(bot.evolutionSteps) + ".";
    default: return "Bot profile: kills=" + std::to_string(p.kills) + " deaths=" + std::to_string(p.deaths) +
        " revives=" + std::to_string(p.revives) + " objectives=" + std::to_string(p.objectives) + " evolution=" + std::to_string(bot.evolutionSteps) + ".";
    }
}
inline std::string RecognitionText(Lang lang, bool returning) {
    if (returning) return Local(lang, {
        "Welcome back, commander. Good to see you again.",
        "Bine ai revenit, comandante. Ma bucur sa te vad din nou.",
        "Udv ujra, parancsnok. Jo ujra latni.",
        "Witaj ponownie, dowodco. Dobrze cie widziec."});
    return Local(lang, {
        "Welcome, commander. The team is ready.",
        "Bine ai venit, comandante. Echipa este pregatita.",
        "Udvozollek, parancsnok. A csapat kesz.",
        "Witaj, dowodco. Druzyna jest gotowa."});
}
inline std::string AdminText(const State& state, Lang lang) {
    switch (lang) {
    case Lang::Ro: return "Sisteme AI active: " + std::to_string(state.enabledCount) + "/" + std::to_string(SystemCount) + ". Control doar prin CVAR si status; fara comenzi RCON din model.";
    case Lang::Hu: return "Aktiv AI rendszerek: " + std::to_string(state.enabledCount) + "/" + std::to_string(SystemCount) + ". Vezerles csak CVAR es status; nincs modell RCON parancs.";
    case Lang::Pl: return "Aktywne systemy AI: " + std::to_string(state.enabledCount) + "/" + std::to_string(SystemCount) + ". Kontrola tylko CVAR i status; brak komend RCON z modelu.";
    default: return "AI systems enabled: " + std::to_string(state.enabledCount) + "/" + std::to_string(SystemCount) + ". Control via CVAR/status only; no model-issued RCON commands.";
    }
}

} // namespace aihuman
} // namespace parazit
