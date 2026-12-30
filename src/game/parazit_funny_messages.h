#pragma once

#pragma push_macro("byte")
#pragma push_macro("min")
#pragma push_macro("max")
#undef byte
#undef min
#undef max
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <deque>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>
#pragma pop_macro("max")
#pragma pop_macro("min")
#pragma pop_macro("byte")

namespace parazit {
namespace funnybot {

// ---- Advanced multilingual Funny Bot message database (2400 messages) ----
enum class Language : std::uint8_t { English = 1, Romanian = 2, Hungarian = 3, Polish = 4 };
enum class Profanity : std::uint8_t { Clean = 0, Mild = 1, Strong = 2 };
enum class MessageCategory : std::uint8_t {
    Combat = 0, Death, Explosive, Support, Objective, Emote, Round, Conversation, Count
};
enum class ConversationContext : std::uint8_t {
    General = 0, Medic, Ammo, Artillery, Death, Objective, Count
};
enum class Emotion : std::uint8_t {
    Neutral = 0, Angry, Happy, Sad, Scared, Cocky, Count
};
enum class FunnyEvent : std::uint8_t {
    NormalKill = 0, BotDeath, HeadshotKill, KnifeKill, Suicide, TeamKill, RevengeKill, FirstBlood,
    BountyKill, Multikill, KillingSpree, SerialVictim, EpicFail, KarmaKill, FromDowntown,
    PanzerfaustKill, PanzerschreckKill, BazookaKill, MortarKill, RifleGrenadeKill, HandGrenadeKill,
    LandmineDeath, DynamiteExplosion, MolotovKill, ArtilleryKill, AirstrikeKill, MedicRevive,
    MedicRequest, AmmoRequest, ObjectivePickup, ObjectiveCapture, ObjectiveDestruction, PlayDead,
    BananaTrap, GhostMode, DanceMode, MapStart, MapEnd, Victory, Defeat, Intermission,
    BotToBotConversation, RivalKill, BaseballBatKill, BaseballBatDeath, BaseballBatHeadshot,
    KickKill, PlayerShove, FriendlyFire, Count
};
enum class Personality : std::uint8_t {
    Rage = 0, Drunk, Noob, Troll, Toxic, Coward, CrazyMedic, Sarcastic,
    Camper, PanzerManiac, GrenadeIdiot, SilentKiller, AngryEngineer, DramaQueen,
    RevengeManiac, RandomClown, Count
};

inline int ClampLanguage(int value) { return value < 0 ? 0 : value > 5 ? 5 : value; }
inline int ClampProfanity(int value) { return value < 0 ? 0 : value > 3 ? 3 : value; }
inline int ClampChance(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }
inline int ClampNoRepeat(int value) { return value < 0 ? 0 : value > 2400 ? 2400 : value; }

// Names of the four stored language tables (codes are used for persistent bag keys).
inline const char* LanguageCode(Language language) {
    switch (language) {
        case Language::English: return "EN";
        case Language::Romanian: return "RO";
        case Language::Hungarian: return "HU";
        case Language::Polish: return "PL";
    }
    return "??";
}
// Correct CVAR mapping for AI prompts: 0 disabled, 1 English, 2 Romanian,
// 3 Hungarian, 4 Polish, 5 mixed (cycles deterministically by variant).
inline const char* LanguagePromptName(int languageMode, unsigned int variant) {
    const int mode = ClampLanguage(languageMode);
    if (mode == 0) return "";
    if (mode == 1) return "English";
    if (mode == 2) return "Romanian";
    if (mode == 3) return "Hungarian";
    if (mode == 4) return "Polish";
    static constexpr const char* mixed[] = {"English", "Romanian", "Hungarian", "Polish"};
    return mixed[variant % 4u];
}
inline const char* LanguageName(Language language) {
    switch (language) {
        case Language::English: return "English";
        case Language::Romanian: return "Romanian";
        case Language::Hungarian: return "Hungarian";
        case Language::Polish: return "Polish";
    }
    return "Unknown";
}
inline const char* ProfanityName(Profanity profanity) {
    switch (profanity) {
        case Profanity::Clean: return "CLEAN";
        case Profanity::Mild: return "MILD";
        case Profanity::Strong: return "STRONG";
    }
    return "UNKNOWN";
}
inline const char* CategoryName(MessageCategory category) {
    switch (category) {
        case MessageCategory::Combat: return "COMBAT";
        case MessageCategory::Death: return "DEATH";
        case MessageCategory::Explosive: return "EXPLOSIVE";
        case MessageCategory::Support: return "SUPPORT";
        case MessageCategory::Objective: return "OBJECTIVE";
        case MessageCategory::Emote: return "EMOTE";
        case MessageCategory::Round: return "ROUND";
        case MessageCategory::Conversation: return "CONVERSATION";
        default: return "UNKNOWN";
    }
}
inline const char* ConversationContextName(ConversationContext context) {
    switch (context) {
        case ConversationContext::General: return "GENERAL";
        case ConversationContext::Medic: return "MEDIC";
        case ConversationContext::Ammo: return "AMMO";
        case ConversationContext::Artillery: return "ARTILLERY";
        case ConversationContext::Death: return "DEATH";
        case ConversationContext::Objective: return "OBJECTIVE";
        default: return "UNKNOWN";
    }
}
inline ConversationContext ConversationContextFromName(std::string_view name) {
    if (name == "medic" || name == "voice_medic") return ConversationContext::Medic;
    if (name == "ammo" || name == "voice_ammo") return ConversationContext::Ammo;
    if (name == "artillery" || name == "arty" || name == "explosive") return ConversationContext::Artillery;
    if (name == "death" || name == "killed" || name == "revive") return ConversationContext::Death;
    if (name == "objective" || name == "objective_pickup" || name == "objective_explosive" ||
        name == "objective_constructible" || name == "checkpoint_capture") return ConversationContext::Objective;
    return ConversationContext::General;
}
inline const char* EmotionName(Emotion emotion) {
    switch (emotion) {
        case Emotion::Neutral: return "Neutral";
        case Emotion::Angry: return "Angry";
        case Emotion::Happy: return "Happy";
        case Emotion::Sad: return "Sad";
        case Emotion::Scared: return "Scared";
        case Emotion::Cocky: return "Cocky";
        default: return "Neutral";
    }
}
inline int EmotionChancePercent(Emotion emotion) {
    switch (emotion) {
        case Emotion::Neutral: return 100;
        case Emotion::Angry: return 120;
        case Emotion::Happy: return 110;
        case Emotion::Sad: return 85;
        case Emotion::Scared: return 70;
        case Emotion::Cocky: return 130;
        default: return 100;
    }
}
inline MessageCategory EmotionCategory(Emotion emotion) {
    switch (emotion) {
        case Emotion::Happy: return MessageCategory::Emote;
        case Emotion::Sad: return MessageCategory::Death;
        case Emotion::Scared: return MessageCategory::Support;
        case Emotion::Neutral:
        case Emotion::Angry:
        case Emotion::Cocky:
        default: return MessageCategory::Combat;
    }
}

struct RawLine { MessageCategory category; const char* text; };
namespace data {
constexpr MessageCategory Combat = MessageCategory::Combat;
constexpr MessageCategory Death = MessageCategory::Death;
constexpr MessageCategory Explosive = MessageCategory::Explosive;
constexpr MessageCategory Support = MessageCategory::Support;
constexpr MessageCategory Objective = MessageCategory::Objective;
constexpr MessageCategory Emote = MessageCategory::Emote;
constexpr MessageCategory Round = MessageCategory::Round;
constexpr MessageCategory Conversation = MessageCategory::Conversation;
#include "parazit_funny_en.inc"
#include "parazit_funny_ro.inc"
#include "parazit_funny_hu.inc"
#include "parazit_funny_pl.inc"
} // namespace data

struct FunnyMessage {
    int id = 0;                 // 1..2400
    std::string code;           // e.g. EN_C001 / RO_M014 / HU_S250
    const char* text = "";
    Language language = Language::English;
    Profanity profanity = Profanity::Clean;
    MessageCategory category = MessageCategory::Combat;
};

struct FunnyDatabase {
    std::vector<FunnyMessage> messages;
    std::unordered_map<std::string, int> byCode;

    void addTier(Language language, const char* langCode, char tierCode, Profanity profanity,
                 const RawLine* lines, int count) {
        for (int i = 0; i < count; ++i) {
            char code[16];
            // The small fixed format is stable across compilers and data layouts.
            const char prefix[3] = {langCode[0], langCode[1], '_'};
            code[0] = prefix[0]; code[1] = prefix[1]; code[2] = prefix[2];
            code[3] = tierCode;
            code[4] = char('0' + ((i + 1) / 100) % 10);
            code[5] = char('0' + ((i + 1) / 10) % 10);
            code[6] = char('0' + (i + 1) % 10);
            code[7] = '\0';
            FunnyMessage message;
            message.id = static_cast<int>(messages.size()) + 1;
            message.code = code;
            message.text = lines[i].text;
            message.language = language;
            message.profanity = profanity;
            message.category = lines[i].category;
            byCode[message.code] = static_cast<int>(messages.size());
            messages.push_back(message);
        }
    }

    void addLanguage(Language language, const char* langCode,
                     const RawLine* clean, const RawLine* mild, const RawLine* strong) {
        addTier(language, langCode, 'C', Profanity::Clean, clean, 100);
        addTier(language, langCode, 'M', Profanity::Mild, mild, 250);
        addTier(language, langCode, 'S', Profanity::Strong, strong, 250);
    }

    FunnyDatabase() {
        addLanguage(Language::English, "EN", data::kEnglishClean, data::kEnglishMild, data::kEnglishStrong);
        addLanguage(Language::Romanian, "RO", data::kRomanianClean, data::kRomanianMild, data::kRomanianStrong);
        addLanguage(Language::Hungarian, "HU", data::kHungarianClean, data::kHungarianMild, data::kHungarianStrong);
        addLanguage(Language::Polish, "PL", data::kPolishClean, data::kPolishMild, data::kPolishStrong);
    }
};

inline const FunnyDatabase& Messages() {
    static const FunnyDatabase database;
    return database;
}
inline const FunnyMessage* FindMessageByCode(std::string_view code) {
    const auto& database = Messages();
    const auto found = database.byCode.find(std::string(code));
    return found == database.byCode.end() ? nullptr : &database.messages[found->second];
}

struct ConversationScript {
    Language language = Language::English;
    Profanity profanity = Profanity::Clean;
    ConversationContext context = ConversationContext::General;
    int lines = 0;
    std::array<int, 3> messageIds{{-1, -1, -1}}; // 0-based indexes into Messages().messages
};

inline const std::vector<ConversationScript>& ConversationScripts() {
    static const std::vector<ConversationScript> scripts = [] {
        std::vector<ConversationScript> result;
        const auto& database = Messages();
        auto lookup = [&database](const std::string& code) -> int {
            const auto found = database.byCode.find(code);
            return found == database.byCode.end() ? -1 : found->second;
        };
        const Language languages[] = {Language::English, Language::Romanian, Language::Hungarian, Language::Polish};
        for (Language language : languages) {
            const std::string prefix = LanguageCode(language);
            auto addScript = [&result, &lookup, &prefix](Language lang, Profanity prof,
                                                         char tier, int start, int lines,
                                                         ConversationContext context) {
                ConversationScript script;
                script.language = lang;
                script.profanity = prof;
                script.context = context;
                script.lines = lines;
                bool valid = true;
                for (int i = 0; i < lines; ++i) {
                    char code[16];
                    code[0] = prefix[0]; code[1] = prefix[1]; code[2] = '_'; code[3] = tier;
                    code[4] = char('0' + ((start + i) / 100) % 10);
                    code[5] = char('0' + ((start + i) / 10) % 10);
                    code[6] = char('0' + (start + i) % 10);
                    code[7] = '\0';
                    const int index = lookup(code);
                    if (index < 0) { valid = false; break; }
                    script.messageIds[static_cast<std::size_t>(i)] = index;
                }
                if (valid) result.push_back(script);
            };
            // Legacy clean conversation lines C089-C100: 4 general two/three-line scripts.
            addScript(language, Profanity::Clean, 'C', 89, 3, ConversationContext::General);
            addScript(language, Profanity::Clean, 'C', 92, 3, ConversationContext::General);
            addScript(language, Profanity::Clean, 'C', 95, 3, ConversationContext::General);
            addScript(language, Profanity::Clean, 'C', 98, 3, ConversationContext::General);
            // Legacy mild/strong lines M043-M050 and S043-S050: 3 general scripts each.
            addScript(language, Profanity::Mild, 'M', 43, 3, ConversationContext::General);
            addScript(language, Profanity::Mild, 'M', 46, 3, ConversationContext::General);
            addScript(language, Profanity::Mild, 'M', 49, 2, ConversationContext::General);
            addScript(language, Profanity::Strong, 'S', 43, 3, ConversationContext::General);
            addScript(language, Profanity::Strong, 'S', 46, 3, ConversationContext::General);
            addScript(language, Profanity::Strong, 'S', 49, 2, ConversationContext::General);
            // Contextual conversation blocks M051-M150 and S051-S150: 5 contexts x 20 lines,
            // grouped as Medic, Ammo, Artillery, Death, Objective. Each context yields
            // 9 two-line interactive scripts per profanity tier (45 mild + 45 strong).
            for (int tierIndex = 0; tierIndex < 2; ++tierIndex) {
                const Profanity prof = tierIndex == 0 ? Profanity::Mild : Profanity::Strong;
                const char tier = tierIndex == 0 ? 'M' : 'S';
                for (int ctxIndex = 0; ctxIndex < 5; ++ctxIndex) {
                    const ConversationContext context =
                        static_cast<ConversationContext>(static_cast<int>(ConversationContext::Medic) + ctxIndex);
                    const int base = 51 + ctxIndex * 20;
                    for (int scriptIndex = 0; scriptIndex < 9; ++scriptIndex) {
                        addScript(language, prof, tier, base + scriptIndex * 2, 2, context);
                    }
                }
            }
        }
        return result;
    }();
    return scripts;
}

inline MessageCategory CategoryForEvent(FunnyEvent event) {
    switch (event) {
        case FunnyEvent::BotDeath:
        case FunnyEvent::Suicide:
        case FunnyEvent::TeamKill:
        case FunnyEvent::EpicFail:
        case FunnyEvent::BaseballBatDeath:
        case FunnyEvent::FriendlyFire:
            return MessageCategory::Death;
        case FunnyEvent::PanzerfaustKill:
        case FunnyEvent::PanzerschreckKill:
        case FunnyEvent::BazookaKill:
        case FunnyEvent::MortarKill:
        case FunnyEvent::RifleGrenadeKill:
        case FunnyEvent::HandGrenadeKill:
        case FunnyEvent::LandmineDeath:
        case FunnyEvent::DynamiteExplosion:
        case FunnyEvent::MolotovKill:
        case FunnyEvent::ArtilleryKill:
        case FunnyEvent::AirstrikeKill:
            return MessageCategory::Explosive;
        case FunnyEvent::MedicRevive:
        case FunnyEvent::MedicRequest:
        case FunnyEvent::AmmoRequest:
            return MessageCategory::Support;
        case FunnyEvent::ObjectivePickup:
        case FunnyEvent::ObjectiveCapture:
        case FunnyEvent::ObjectiveDestruction:
            return MessageCategory::Objective;
        case FunnyEvent::PlayDead:
        case FunnyEvent::BananaTrap:
        case FunnyEvent::GhostMode:
        case FunnyEvent::DanceMode:
            return MessageCategory::Emote;
        case FunnyEvent::MapStart:
        case FunnyEvent::MapEnd:
        case FunnyEvent::Victory:
        case FunnyEvent::Defeat:
        case FunnyEvent::Intermission:
            return MessageCategory::Round;
        case FunnyEvent::BotToBotConversation:
            return MessageCategory::Conversation;
        case FunnyEvent::RivalKill:
            return MessageCategory::Combat;
        default:
            return MessageCategory::Combat;
    }
}

inline const char* EventCode(FunnyEvent event) {
    switch (event) {
        case FunnyEvent::NormalKill: return "NORMAL_KILL";
        case FunnyEvent::BotDeath: return "BOT_DEATH";
        case FunnyEvent::HeadshotKill: return "HEADSHOT_KILL";
        case FunnyEvent::KnifeKill: return "KNIFE_KILL";
        case FunnyEvent::Suicide: return "SUICIDE";
        case FunnyEvent::TeamKill: return "TEAM_KILL";
        case FunnyEvent::RevengeKill: return "REVENGE_KILL";
        case FunnyEvent::FirstBlood: return "FIRST_BLOOD";
        case FunnyEvent::BountyKill: return "BOUNTY_KILL";
        case FunnyEvent::Multikill: return "MULTIKILL";
        case FunnyEvent::KillingSpree: return "KILLING_SPREE";
        case FunnyEvent::SerialVictim: return "SERIAL_VICTIM";
        case FunnyEvent::EpicFail: return "EPIC_FAIL";
        case FunnyEvent::KarmaKill: return "KARMA_KILL";
        case FunnyEvent::FromDowntown: return "FROM_DOWNTOWN";
        case FunnyEvent::PanzerfaustKill: return "PANZERFAUST_KILL";
        case FunnyEvent::PanzerschreckKill: return "PANZERSCHRECK_KILL";
        case FunnyEvent::BazookaKill: return "BAZOOKA_KILL";
        case FunnyEvent::MortarKill: return "MORTAR_KILL";
        case FunnyEvent::RifleGrenadeKill: return "RIFLE_GRENADE_KILL";
        case FunnyEvent::HandGrenadeKill: return "HAND_GRENADE_KILL";
        case FunnyEvent::LandmineDeath: return "LANDMINE_DEATH";
        case FunnyEvent::DynamiteExplosion: return "DYNAMITE_EXPLOSION";
        case FunnyEvent::MolotovKill: return "MOLOTOV_KILL";
        case FunnyEvent::ArtilleryKill: return "ARTILLERY_KILL";
        case FunnyEvent::AirstrikeKill: return "AIRSTRIKE_KILL";
        case FunnyEvent::MedicRevive: return "MEDIC_REVIVE";
        case FunnyEvent::MedicRequest: return "MEDIC_REQUEST";
        case FunnyEvent::AmmoRequest: return "AMMO_REQUEST";
        case FunnyEvent::ObjectivePickup: return "OBJECTIVE_PICKUP";
        case FunnyEvent::ObjectiveCapture: return "OBJECTIVE_CAPTURE";
        case FunnyEvent::ObjectiveDestruction: return "OBJECTIVE_DESTRUCTION";
        case FunnyEvent::PlayDead: return "PLAY_DEAD";
        case FunnyEvent::BananaTrap: return "BANANA_TRAP";
        case FunnyEvent::GhostMode: return "GHOST_MODE";
        case FunnyEvent::DanceMode: return "DANCE_MODE";
        case FunnyEvent::MapStart: return "MAP_START";
        case FunnyEvent::MapEnd: return "MAP_END";
        case FunnyEvent::Victory: return "VICTORY";
        case FunnyEvent::Defeat: return "DEFEAT";
        case FunnyEvent::Intermission: return "INTERMISSION";
        case FunnyEvent::BotToBotConversation: return "BOT_TO_BOT_CONVERSATION";
        case FunnyEvent::RivalKill: return "RIVAL_KILL";
        case FunnyEvent::BaseballBatKill: return "BASEBALL_BAT_KILL";
        case FunnyEvent::BaseballBatDeath: return "BASEBALL_BAT_DEATH";
        case FunnyEvent::BaseballBatHeadshot: return "BASEBALL_BAT_HEADSHOT";
        case FunnyEvent::KickKill: return "KICK_KILL";
        case FunnyEvent::PlayerShove: return "PLAYER_SHOVE";
        case FunnyEvent::FriendlyFire: return "FRIENDLY_FIRE";
        default: return "UNKNOWN";
    }
}

inline int EventPriority(FunnyEvent event) {
    switch (event) {
        case FunnyEvent::Victory:
        case FunnyEvent::Defeat:
        case FunnyEvent::Intermission:
        case FunnyEvent::MapEnd:
        case FunnyEvent::ObjectiveCapture:
        case FunnyEvent::ObjectiveDestruction:
            return 9;
        case FunnyEvent::RevengeKill:
        case FunnyEvent::RivalKill:
        case FunnyEvent::EpicFail:
        case FunnyEvent::SerialVictim:
        case FunnyEvent::MedicRevive:
        case FunnyEvent::PlayDead:
            return 8;
        case FunnyEvent::HeadshotKill:
        case FunnyEvent::KnifeKill:
        case FunnyEvent::FirstBlood:
        case FunnyEvent::KillingSpree:
        case FunnyEvent::Multikill:
        case FunnyEvent::BountyKill:
        case FunnyEvent::FromDowntown:
        case FunnyEvent::DanceMode:
        case FunnyEvent::ObjectivePickup:
            return 7;
        case FunnyEvent::PanzerfaustKill:
        case FunnyEvent::PanzerschreckKill:
        case FunnyEvent::BazookaKill:
        case FunnyEvent::MortarKill:
        case FunnyEvent::RifleGrenadeKill:
        case FunnyEvent::HandGrenadeKill:
        case FunnyEvent::DynamiteExplosion:
        case FunnyEvent::MolotovKill:
        case FunnyEvent::ArtilleryKill:
        case FunnyEvent::AirstrikeKill:
        case FunnyEvent::KarmaKill:
            return 6;
        case FunnyEvent::LandmineDeath:
        case FunnyEvent::Suicide:
        case FunnyEvent::TeamKill:
        case FunnyEvent::BotDeath:
        case FunnyEvent::MedicRequest:
        case FunnyEvent::AmmoRequest:
        case FunnyEvent::BotToBotConversation:
            return 5;
        case FunnyEvent::BaseballBatHeadshot:
        case FunnyEvent::BaseballBatKill:
        case FunnyEvent::KickKill:
            return 7;
        case FunnyEvent::BaseballBatDeath:
        case FunnyEvent::FriendlyFire:
        case FunnyEvent::PlayerShove:
            return 5;
        case FunnyEvent::NormalKill:
        case FunnyEvent::MapStart:
            return 4;
        default:
            return 3;
    }
}

inline const char* PersonalityName(Personality personality) {
    switch (personality) {
        case Personality::Rage: return "RageBot";
        case Personality::Drunk: return "DrunkBot";
        case Personality::Noob: return "NoobBot";
        case Personality::Troll: return "TrollBot";
        case Personality::Toxic: return "ToxicBot";
        case Personality::Coward: return "CowardBot";
        case Personality::CrazyMedic: return "CrazyMedic";
        case Personality::Sarcastic: return "SarcasticBot";
        case Personality::Camper: return "CamperBot";
        case Personality::PanzerManiac: return "PanzerManiac";
        case Personality::GrenadeIdiot: return "GrenadeIdiot";
        case Personality::SilentKiller: return "SilentKiller";
        case Personality::AngryEngineer: return "AngryEngineer";
        case Personality::DramaQueen: return "DramaQueen";
        case Personality::RevengeManiac: return "RevengeManiac";
        case Personality::RandomClown: return "RandomClown";
        default: return "RandomClown";
    }
}

inline Personality PersonalityForName(std::string_view name) {
    // Stable across reconnects, slot changes and color changes.
    std::uint32_t hash = 2166136261u;
    char clean[64]{};
    unsigned int length = 0;
    for (std::size_t i = 0; i < name.size(); ++i) {
        char c = name[i];
        if (c == '^' && i + 1 < name.size() && name[i + 1] != '^') { ++i; continue; }
        if (c >= 'A' && c <= 'Z') c = char(c + ('a' - 'A'));
        hash = (hash ^ static_cast<unsigned char>(c)) * 16777619u;
        if (length < sizeof(clean) - 1) clean[length++] = c;
    }
    const std::string_view normalized(clean, length);
    const auto contains = [normalized](std::string_view word) { return normalized.find(word) != std::string_view::npos; };
    if (contains("rage") || contains("angry")) return Personality::Rage;
    if (contains("drunk") || contains("beer") || contains("vodka")) return Personality::Drunk;
    if (contains("noob") || contains("newbie") || contains("aimless") || contains("potato")) return Personality::Noob;
    if (contains("troll") || contains("joker")) return Personality::Troll;
    if (contains("toxic") || contains("trash")) return Personality::Toxic;
    if (contains("chicken") || contains("coward") || contains("panic")) return Personality::Coward;
    if (contains("medic") || contains("doctor") || contains("nurse") || contains("syringe") ||
        contains("bandage") || contains("heal") || contains("drrespawn")) return Personality::CrazyMedic;
    if (contains("sarcastic") || contains("smug")) return Personality::Sarcastic;
    if (contains("camp") || contains("sniper")) return Personality::Camper;
    if (contains("panzer") || contains("faust") || contains("panz")) return Personality::PanzerManiac;
    if (contains("engineer") || contains("wrench") || contains("fix") || contains("toolbox") ||
        contains("dyna") || contains("builder")) return Personality::AngryEngineer;
    if (contains("grenade") || contains("boom") || contains("mine") || contains("frag") ||
        contains("clumsy") || contains("oops")) return Personality::GrenadeIdiot;
    if (contains("silent") || contains("quiet") || contains("knife") || contains("ninja") ||
        contains("ghost") || contains("sneak")) return Personality::SilentKiller;
    if (contains("drama") || contains("queen") || contains("diva")) return Personality::DramaQueen;
    if (contains("revenge") || contains("nemesis") || contains("vengeance")) return Personality::RevengeManiac;
    if (contains("clown") || contains("random") || contains("crazy") || contains("toaster")) return Personality::RandomClown;
    static constexpr Personality all[] = {
        Personality::Rage, Personality::Drunk, Personality::Noob, Personality::Troll,
        Personality::Toxic, Personality::Coward, Personality::CrazyMedic, Personality::Sarcastic,
        Personality::Camper, Personality::PanzerManiac, Personality::GrenadeIdiot, Personality::SilentKiller,
        Personality::AngryEngineer, Personality::DramaQueen, Personality::RevengeManiac, Personality::RandomClown
    };
    return all[hash % 16];
}

inline int PersonalityChance(Personality personality, int chance) {
    const int c = ClampChance(chance);
    if (c == 0 || c == 100) return c;
    int percent = 100;
    switch (personality) {
        case Personality::Rage: percent = 125; break;
        case Personality::Drunk: percent = 110; break;
        case Personality::Noob: percent = 100; break;
        case Personality::Troll: percent = 115; break;
        case Personality::Toxic: percent = 120; break;
        case Personality::Coward: percent = 105; break;
        case Personality::CrazyMedic: percent = 110; break;
        case Personality::Sarcastic: percent = 95; break;
        case Personality::Camper: percent = 85; break;
        case Personality::PanzerManiac: percent = 105; break;
        case Personality::GrenadeIdiot: percent = 115; break;
        case Personality::SilentKiller: percent = 40; break;
        case Personality::AngryEngineer: percent = 95; break;
        case Personality::DramaQueen: percent = 140; break;
        case Personality::RevengeManiac: percent = 120; break;
        case Personality::RandomClown: percent = 100; break;
        default: break;
    }
    return ClampChance((c * percent + 50) / 100);
}

inline MessageCategory PreferredCategory(Personality personality) {
    switch (personality) {
        case Personality::Rage: return MessageCategory::Combat;
        case Personality::Drunk: return MessageCategory::Round;
        case Personality::Noob: return MessageCategory::Death;
        case Personality::Troll: return MessageCategory::Combat;
        case Personality::Toxic: return MessageCategory::Combat;
        case Personality::Coward: return MessageCategory::Death;
        case Personality::CrazyMedic: return MessageCategory::Support;
        case Personality::Sarcastic: return MessageCategory::Round;
        case Personality::Camper: return MessageCategory::Combat;
        case Personality::PanzerManiac: return MessageCategory::Explosive;
        case Personality::GrenadeIdiot: return MessageCategory::Explosive;
        case Personality::SilentKiller: return MessageCategory::Combat;
        case Personality::AngryEngineer: return MessageCategory::Objective;
        case Personality::DramaQueen: return MessageCategory::Death;
        case Personality::RevengeManiac: return MessageCategory::Combat;
        case Personality::RandomClown: return MessageCategory::Emote;
        default: return MessageCategory::Combat;
    }
}

inline bool EventAllowsPersonalityCategory(FunnyEvent event) {
    switch (event) {
        case FunnyEvent::NormalKill:
        case FunnyEvent::BotDeath:
        case FunnyEvent::SerialVictim:
        case FunnyEvent::EpicFail:
        case FunnyEvent::BotToBotConversation:
        case FunnyEvent::Intermission:
        case FunnyEvent::MapStart:
            return true;
        default:
            return false;
    }
}

class FunnyMessageSelector {
public:
    struct Selection {
        const FunnyMessage* message = nullptr;
        bool duplicate = false;
        bool rotationActive = true;
        Language language = Language::English;
        Profanity profanity = Profanity::Clean;
        MessageCategory category = MessageCategory::Combat;
    };
    struct ConversationChoice {
        const ConversationScript* script = nullptr;
        bool duplicate = false;
        bool rotationActive = true;
    };

    explicit FunnyMessageSelector(std::uint32_t seed = 0x9E3779B9u) : random_(seed ? seed : 1u) {}

    void ResetForTests(std::uint32_t seed = 0x9E3779B9u) {
        bags_.clear();
        conversationBags_.clear();
        history_.clear();
        lastMessage_ = -1;
        lastConversation_ = -1;
        languageUses_.fill(0);
        random_ = seed ? seed : 1u;
    }

    std::uint32_t Next() {
        // Independent xorshift32 stream; never touches gameplay RNG.
        random_ ^= random_ << 13;
        random_ ^= random_ >> 17;
        random_ ^= random_ << 5;
        return random_;
    }

    void NoteSpoken(int messageIndex, int noRepeat) {
        if (messageIndex < 0 || messageIndex >= static_cast<int>(Messages().messages.size())) return;
        lastMessage_ = messageIndex;
        PushHistory(messageIndex, ClampNoRepeat(noRepeat));
    }

    // Compact cross-map continuation: recent history, last selections and PRNG
    // state (fits MAX_CVAR_VALUE_STRING). Bags restart from a fresh shuffle with
    // the restored history still blocking recent repeats.
    std::string SerializeState() const {
        auto enc = [](int value) -> std::string {
            static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            if (value < 0 || value >= 4096) return "--";
            return std::string() + table[(value >> 6) & 63] + table[value & 63];
        };
        const int keep = std::min<int>(static_cast<int>(history_.size()), 100);
        std::string out = "1," + std::to_string(random_) + "," + enc(lastMessage_) + "," +
            enc(lastConversation_) + "," + std::to_string(keep) + ",";
        for (auto it = history_.end() - keep; it != history_.end(); ++it)
            out += enc(*it);
        return out;
    }
    bool RestoreState(std::string_view data) {
        auto dec = [](std::string_view text) -> int {
            static const char table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            if (text.size() != 2 || text[0] == '-' || text[1] == '-') return text == "--" ? -1 : -2;
            const char* a = std::strchr(table, text[0]);
            const char* b = std::strchr(table, text[1]);
            if (!a || !b) return -2;
            return static_cast<int>((a - table) * 64 + (b - table));
        };
        auto parseUInt = [](std::string_view text, std::uint32_t& out) -> bool {
            if (text.empty() || text.size() > 10) return false;
            std::uint64_t value = 0;
            for (char c : text) {
                if (c < '0' || c > '9') return false;
                value = value * 10 + static_cast<std::uint64_t>(c - '0');
                if (value > 0xFFFFFFFFull) return false;
            }
            out = static_cast<std::uint32_t>(value);
            return true;
        };
        std::array<std::string_view, 6> parts{};
        int partCount = 0;
        std::size_t start = 0;
        for (std::size_t i = 0; i <= data.size() && partCount < 6; ++i) {
            if (i == data.size() || data[i] == ',') {
                parts[static_cast<std::size_t>(partCount++)] = data.substr(start, i - start);
                start = i + 1;
            }
        }
        if (partCount != 6 || parts[0] != "1") return false;
        std::uint32_t randomValue = 0, count = 0;
        if (!parseUInt(parts[1], randomValue) || !parseUInt(parts[4], count) || count > 100) return false;
        const int last = dec(parts[2]), lastConv = dec(parts[3]);
        if (last < -1 || last >= static_cast<int>(Messages().messages.size()) || lastConv < -1 ||
            lastConv >= 400 || parts[5].size() != count * 2) return false;
        std::deque<int> restored;
        for (std::uint32_t i = 0; i < count; ++i) {
            const int value = dec(parts[5].substr(i * 2, 2));
            if (value < 0 || value >= static_cast<int>(Messages().messages.size())) return false;
            restored.push_back(value);
        }
        bags_.clear();
        conversationBags_.clear();
        history_ = std::move(restored);
        lastMessage_ = last;
        lastConversation_ = lastConv;
        if (randomValue) random_ = randomValue;
        return true;
    }

    Selection Select(FunnyEvent event, int languageMode, int profanityMode, int profanityChance,
                     int rotation, int noRepeat, Personality personality, bool personalityEnabled,
                     Emotion emotion = Emotion::Neutral, bool emotionEnabled = false,
                     int forcedProfanity = -1) {
        Selection result;
        Language language = PickLanguage(languageMode);
        if (static_cast<int>(language) == 0) return result; // language 0 = disabled
        // forcedProfanity lets the unified 4.1.1 profanity layer pick the exact
        // tier while legacy callers keep the historical mixed selector logic.
        Profanity profanity = forcedProfanity >= 0
            ? static_cast<Profanity>(forcedProfanity > 2 ? 2 : forcedProfanity)
            : PickProfanity(profanityMode, profanityChance);
        MessageCategory category = CategoryForEvent(event);
        if (personalityEnabled && EventAllowsPersonalityCategory(event)) {
            const MessageCategory preferred = PreferredCategory(personality);
            if (preferred != category && (Next() % 100) < 25) category = preferred;
        }
        if (emotionEnabled && emotion != Emotion::Neutral && EventAllowsPersonalityCategory(event)) {
            const MessageCategory preferred = EmotionCategory(emotion);
            if (preferred != category && (Next() % 100) < 25) category = preferred;
        }
        std::vector<int> pool = BuildPool(language, profanity, category);
        if (pool.empty() && category != CategoryForEvent(event))
            pool = BuildPool(language, profanity, CategoryForEvent(event));
        if (pool.empty()) { // defensive fallback: clean message in the same category/language
            pool = BuildPool(language, Profanity::Clean, category);
        }
        if (pool.empty()) return result;
        const bool rotate = rotation != 0;
        const int key = static_cast<int>(language) << 5 |
                        static_cast<int>(category) << 2 | static_cast<int>(profanity);
        const int maxRepeat = ClampNoRepeat(noRepeat);
        int chosen = -1;
        if (rotate) {
            Bag& bag = bags_[static_cast<std::uint32_t>(key)];
            if (bag.remaining.empty()) {
                bag.remaining.clear();
                for (int index : pool)
                    if (!InHistory(index)) bag.remaining.push_back(index);
                if (bag.remaining.empty()) bag.remaining = pool;
                Shuffle(bag.remaining);
                PrepareBagTail(bag.remaining, lastMessage_, maxRepeat);
            }
            chosen = bag.remaining.back();
            bag.remaining.pop_back();
            result.duplicate = (chosen == lastMessage_) || InHistory(chosen);
        } else {
            chosen = RandomFromPool(pool, lastMessage_, maxRepeat, result.duplicate);
        }
        result.message = &Messages().messages[chosen];
        result.rotationActive = rotate;
        result.language = language;
        result.profanity = profanity;
        result.category = category;
        lastMessage_ = chosen;
        PushHistory(chosen, maxRepeat);
        return result;
    }

    ConversationChoice SelectConversation(int languageMode, int profanityMode, int profanityChance,
                                          int rotation, int noRepeat, Personality /*personality*/,
                                          bool /*personalityEnabled*/,
                                          ConversationContext context = ConversationContext::General,
                                          int forcedProfanity = -1) {
        ConversationChoice result;
        Language language = PickLanguage(languageMode);
        if (static_cast<int>(language) == 0) return result;
        const Profanity tier = forcedProfanity >= 0
            ? static_cast<Profanity>(forcedProfanity > 2 ? 2 : forcedProfanity)
            : PickProfanity(profanityMode, profanityChance);
        const auto& scripts = ConversationScripts();
        std::vector<int> pool;
        std::vector<int> contextual;
        for (int i = 0; i < static_cast<int>(scripts.size()); ++i) {
            if (scripts[i].language != language || scripts[i].profanity != tier) continue;
            pool.push_back(i);
            if (context != ConversationContext::General && scripts[i].context == context)
                contextual.push_back(i);
        }
        if (!contextual.empty()) pool = contextual;
        if (pool.empty()) {
            // Never violate the requested language/profanity rules: no fallback to another language.
            return result;
        }
        const bool rotate = rotation != 0;
        const int key = (static_cast<int>(language) << 6) |
                        (static_cast<int>(tier) << 4) |
                        static_cast<int>(context);
        int chosen = -1;
        if (rotate) {
            Bag& bag = conversationBags_[static_cast<std::uint32_t>(key)];
            if (bag.remaining.empty()) {
                bag.remaining = pool;
                Shuffle(bag.remaining);
                if (bag.remaining.size() > 1 && bag.remaining.back() == lastConversation_) {
                    std::swap(bag.remaining.front(), bag.remaining.back());
                }
            }
            chosen = bag.remaining.back();
            bag.remaining.pop_back();
            result.duplicate = chosen == lastConversation_;
        } else {
            std::vector<int> filtered;
            for (int index : pool) if (index != lastConversation_) filtered.push_back(index);
            if (filtered.empty()) filtered = pool;
            chosen = filtered[Next() % filtered.size()];
            result.duplicate = chosen == lastConversation_;
        }
        lastConversation_ = chosen;
        result.script = &scripts[chosen];
        result.rotationActive = rotate;
        (void)noRepeat;
        return result;
    }

private:
    struct Bag { std::vector<int> remaining; };

    bool InHistory(int messageIndex) const {
        return std::find(history_.begin(), history_.end(), messageIndex) != history_.end();
    }
    void PushHistory(int messageIndex, int noRepeat) {
        if (noRepeat <= 0) return;
        history_.push_back(messageIndex);
        while (static_cast<int>(history_.size()) > noRepeat) history_.pop_front();
    }
    void Shuffle(std::vector<int>& values) {
        for (std::size_t i = values.size(); i > 1; --i) {
            const std::size_t j = Next() % i;
            std::swap(values[i - 1], values[j]);
        }
    }
    // Bags are popped from the back. Move an immediate repeat or a recently
    // spoken message away from the tail when the pool has alternatives.
    void PrepareBagTail(std::vector<int>& values, int last, int maxHistory) {
        if (values.size() <= 1) return;
        if (values.back() == last) {
            for (std::size_t i = 0; i + 1 < values.size(); ++i)
                if (values[i] != last) { std::swap(values[i], values.back()); break; }
        }
        if (maxHistory > 0 && values.back() != last && InHistory(values.back())) {
            for (std::size_t i = 0; i + 1 < values.size(); ++i) {
                if (values[i] != last && !InHistory(values[i])) {
                    std::swap(values[i], values.back());
                    break;
                }
            }
        }
    }
    int RandomFromPool(const std::vector<int>& pool, int last, int maxHistory, bool& duplicate) {
        std::vector<int> candidates;
        candidates.reserve(pool.size());
        for (int index : pool)
            if (index != last && (maxHistory <= 0 || !InHistory(index)))
                candidates.push_back(index);
        if (candidates.empty()) {
            for (int index : pool) if (index != last) candidates.push_back(index);
        }
        if (candidates.empty()) {
            duplicate = true;
            return pool.empty() ? -1 : pool[Next() % pool.size()];
        }
        const int chosen = candidates[Next() % candidates.size()];
        duplicate = (chosen == last) || InHistory(chosen);
        return chosen;
    }
    Language PickLanguage(int languageMode) {
        const int mode = ClampLanguage(languageMode);
        if (mode == 0) return static_cast<Language>(0);
        if (mode >= 1 && mode <= 4) {
            ++languageUses_[static_cast<std::size_t>(mode - 1)];
            return static_cast<Language>(mode);
        }
        std::uint32_t minimum = languageUses_[0];
        for (int i = 1; i < 4; ++i) minimum = std::min(minimum, languageUses_[static_cast<std::size_t>(i)]);
        std::vector<int> candidates;
        for (int i = 0; i < 4; ++i)
            if (languageUses_[static_cast<std::size_t>(i)] == minimum) candidates.push_back(i);
        const int chosen = candidates[Next() % candidates.size()];
        ++languageUses_[static_cast<std::size_t>(chosen)];
        return static_cast<Language>(chosen + 1);
    }
    Profanity PickProfanity(int profanityMode, int profanityChance) {
        const int mode = ClampProfanity(profanityMode);
        const int chance = ClampChance(profanityChance);
        if (mode == 0) return Profanity::Clean;
        if (mode == 1) return (Next() & 1u) ? Profanity::Mild : Profanity::Clean;
        if (mode == 2) {
            switch (Next() % 3u) {
                case 0: return Profanity::Clean;
                case 1: return Profanity::Mild;
                default: return Profanity::Strong;
            }
        }
        const bool obscene = chance > 0 && (chance == 100 || static_cast<int>(Next() % 100u) < chance);
        if (!obscene) return Profanity::Clean;
        return (Next() & 1u) ? Profanity::Strong : Profanity::Mild;
    }
    std::vector<int> BuildPool(Language language, Profanity profanity, MessageCategory category) const {
        std::vector<int> pool;
        const auto& messages = Messages().messages;
        for (int i = 0; i < static_cast<int>(messages.size()); ++i) {
            const auto& message = messages[static_cast<std::size_t>(i)];
            if (message.language == language && message.profanity == profanity && message.category == category)
                pool.push_back(i);
        }
        return pool;
    }

    std::unordered_map<std::uint32_t, Bag> bags_;
    std::unordered_map<std::uint32_t, Bag> conversationBags_;
    std::deque<int> history_;
    int lastMessage_ = -1;
    int lastConversation_ = -1;
    std::array<std::uint32_t, 4> languageUses_{{0, 0, 0, 0}};
    std::uint32_t random_ = 1;
};

} // namespace funnybot
} // namespace parazit
