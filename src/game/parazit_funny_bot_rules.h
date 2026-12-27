#pragma once

#pragma push_macro("byte")
#pragma push_macro("min")
#pragma push_macro("max")
#undef byte
#undef min
#undef max
#include <array>
#include <cstdint>
#include <string_view>
#include "parazit_funny_messages.h"
#pragma pop_macro("max")
#pragma pop_macro("min")
#pragma pop_macro("byte")

namespace parazit {
namespace funnybot {

enum Mode { Recap = 1, LiveChat = 2, CelebrationHop = 4, Personalities = 8, Gestures = 16, CustomSounds = 32 };
inline int Modes(int value) { return value < 0 ? 0 : value & 63; }
inline int Chance(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }
// Allow short staging/test intervals while still preventing chat floods.
inline int Interval(int value) { return value < 1000 ? 1000 : value > 120000 ? 120000 : value; }
inline int DebugLevel(int value) { return value < 0 ? 0 : value > 2 ? 2 : value; }

enum class Reaction { None, Win, Headshot, Knife, Streak, SerialVictim, Revenge, EpicFail, Medic, Thanks, Panic, Rage, Surrender };
struct Moment {
    int bot = -1;
    Reaction reaction = Reaction::None;
    unsigned int variant = 0;
    bool killedRival = false;
    bool newRivalry = false;
};
struct RivalMemory {
    int bot = -1;
    int hostility = 0;
    int encounters = 0;
    std::uint32_t lastTime = 0;
};
inline int Priority(Reaction r) {
    // Support is more notable than an ordinary kill, but keep the rare combat
    // moments above support rather than relying on enum numbering.
    switch (r) {
        case Reaction::Medic: case Reaction::Thanks: return 2;
        case Reaction::Panic: return 3;
        case Reaction::Rage: case Reaction::Surrender: return 6;
        case Reaction::None: return 0;
        case Reaction::Win: return 1;
        default: return static_cast<int>(r) + 1;
    }
}
inline const char* Text(Reaction r, unsigned int variant) {
    constexpr const char* lines[][3] = {
        {"", "", ""},
        {"Calculated. Probably.", "My pixels are feeling lucky.", "One point for the toaster."},
        {"Precision mode: accidentally enabled.", "That was a very good pixel.", "Aim calibration complete."},
        {"I brought a knife to a gunfight.", "Low-tech solution found.", "No bullets were harmed."},
        {"Someone turn my difficulty down.", "The toaster is on a roll.", "Temporary genius detected."},
        {"I know the respawn room by heart.", "Respawn is my cardio.", "My warranty does not cover this."},
        {"Revenge subroutine complete.", "We are even now. Probably.", "The rematch has been processed."},
        {"Gravity one, bot zero.", "I forgot the part about landing.", "Physics has rejected my application."},
        {"Emergency reboot complete.", "You have been patched back in.", "Medic.exe: operation successful."},
        {"Thanks! Reboot successful.", "My warranty has been extended.", "Back online. Thanks, medic!"},
        {"Grenade delivery refused!", "Who ordered the extra spicy grenade?", "That was NOT a potato!"},
        {"I demand a rematch!", "My keyboard is innocent!", "Respawn again? Seriously?"},
        {"I surrender! Send snacks!", "Truce? My toaster needs a break.", "Okay okay, you win this one!"}
    };
    const int index = static_cast<int>(r);
    return index >= 0 && index < 13 ? lines[index][variant % 3] : "";
}
inline const char* ReactionName(Reaction r) {
    switch (r) {
        case Reaction::None: return "None";
        case Reaction::Win: return "Win";
        case Reaction::Headshot: return "Headshot";
        case Reaction::Knife: return "Knife";
        case Reaction::Streak: return "Streak";
        case Reaction::SerialVictim: return "SerialVictim";
        case Reaction::Revenge: return "Revenge";
        case Reaction::EpicFail: return "EpicFail";
        case Reaction::Medic: return "Medic";
        case Reaction::Thanks: return "Thanks";
        case Reaction::Panic: return "Panic";
        case Reaction::Rage: return "Rage";
        case Reaction::Surrender: return "Surrender";
    }
    return "Unknown";
}
// Accept only public playsound/chat command segments. Never accept admin
// commands, argument substitution in sound paths or command chaining outside
// the short allow-list. Every segment is preserved in definition order so a
// command can contain several sound and chat actions; bots consume only these
// validated instructions and never execute the raw command string.
enum class PublicFunnyKind : unsigned char { Sound, Chat };
struct PublicFunnyInstruction {
    PublicFunnyKind kind = PublicFunnyKind::Sound;
    std::string_view value;
};
constexpr unsigned int kMaxPublicFunnyInstructions = 32;
struct PublicFunny {
    std::array<PublicFunnyInstruction, kMaxPublicFunnyInstructions> instructions{};
    unsigned int count = 0;
    std::string_view sound; // first sound, kept for sound selection compatibility
    std::string_view chat;  // first chat, kept for compatibility
    bool valid = false;
    bool Add(PublicFunnyKind kind, std::string_view value) {
        if (count >= instructions.size() || value.empty()) return false;
        instructions[count].kind = kind;
        instructions[count].value = value;
        ++count;
        if (kind == PublicFunnyKind::Sound && sound.empty()) sound = value;
        if (kind == PublicFunnyKind::Chat && chat.empty()) chat = value;
        return true;
    }
};
inline std::string_view TrimFunny(std::string_view text) {
    constexpr std::string_view space = " \t\r\n";
    const auto first = text.find_first_not_of(space);
    if (first == std::string_view::npos) return {};
    const auto last = text.find_last_not_of(space);
    return text.substr(first, last - first + 1);
}
inline bool TokenIs(std::string_view token, std::string_view expected) {
    if (token.size() != expected.size()) return false;
    for (std::size_t i = 0; i < token.size(); ++i) {
        char c = token[i];
        if (c >= 'A' && c <= 'Z') c = char(c + ('a' - 'A'));
        if (c != expected[i]) return false;
    }
    return true;
}
inline std::string_view PublicSoundSegment(std::string_view command) {
    constexpr std::string_view space = " \t";
    command = TrimFunny(command);
    const auto end = command.find_first_of(space);
    if (end == std::string_view::npos || !TokenIs(command.substr(0, end), "playsound")) return {};
    command.remove_prefix(end);
    const auto start = command.find_first_not_of(space);
    if (start == std::string_view::npos) return {};
    command.remove_prefix(start);
    command = TrimFunny(command);
    if (command.size() >= 2 && command.front() == '"' && command.back() == '"')
        command = command.substr(1, command.size() - 2);
    if (command.size() >= 64 || command.size() <= 10 || command.substr(0, 6) != "sound/" ||
        command.substr(command.size() - 4) != ".wav" ||
        command.find("..") != std::string_view::npos || command.find("//") != std::string_view::npos) return {};
    for (char c : command) {
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '/' || c == '.' || c == '\'')) return {};
    }
    return command;
}
inline bool ParsePublicFunnyCommand(std::string_view command, PublicFunny& out) {
    out = PublicFunny{};
    while (!command.empty()) {
        const auto separator = command.find(';');
        const auto segment = TrimFunny(separator == std::string_view::npos ? command : command.substr(0, separator));
        command = separator == std::string_view::npos ? std::string_view{} : command.substr(separator + 1);
        if (segment.empty()) continue;
        const auto wordEnd = segment.find_first_of(" \t");
        const auto word = segment.substr(0, wordEnd);
        if (TokenIs(word, "playsound")) {
            const auto path = PublicSoundSegment(segment);
            if (path.empty() || !out.Add(PublicFunnyKind::Sound, path)) return false;
        } else if (TokenIs(word, "chat") || TokenIs(word, "qsay")) {
            if (wordEnd == std::string_view::npos) return false;
            const auto text = TrimFunny(segment.substr(wordEnd));
            if (text.empty() || text.find_first_of("\"\r\n") != std::string_view::npos) return false;
            if (!out.Add(PublicFunnyKind::Chat, text)) return false;
        } else {
            return false;
        }
    }
    out.valid = out.count > 0;
    return out.valid;
}
inline std::string_view PublicSoundPath(std::string_view command) {
    PublicFunny parsed;
    if (!ParsePublicFunnyCommand(command, parsed)) return {};
    return parsed.sound;
}

// All 57 bot voice-menu entries from the three Gavrila (Sounds) categories,
// including both submenus of every category. The client resolves each ID to
// its original sound and chat line from scripts/wm_axis_chat.voice and
// scripts/wm_allies_chat.voice in the separate media packages.
enum class GavrilaVoiceMode : unsigned char { All, Team };
struct GavrilaVoiceEntry {
    const char* id;
    const char* category;
    const char* submenu;
    GavrilaVoiceMode mode;
};
inline constexpr std::size_t kGavrilaVoiceCount = 57;
inline constexpr std::size_t kGavrilaVoicesPerCategory = 19;
inline constexpr GavrilaVoiceEntry kGavrilaVoices[kGavrilaVoiceCount] = {
    // Gavrila (Sounds) #1: wm_quickemt_alt (9) + wm_quickemt2_alt (10)
    {"g1", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g2", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g3", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g4", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g5", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g6", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g7", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g8", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g9", "#1", "wm_quickemt_alt", GavrilaVoiceMode::All},
    {"g10", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g11", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g12", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g13", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g14", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g15", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g16", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g17", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g18", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    {"g19", "#1", "wm_quickemt2_alt", GavrilaVoiceMode::All},
    // Gavrila (Sounds) #2: wm_quickm3_alt (9) + wm_quicke4_alt (10)
    {"53", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"51", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"59", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"96", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"64", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"68", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"93", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"67", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"69", "#2", "wm_quickm3_alt", GavrilaVoiceMode::All},
    {"85", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"08-2", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"08-1", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"29", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"20", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"27", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"26", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"84", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"01", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    {"15", "#2", "wm_quicke4_alt", GavrilaVoiceMode::All},
    // Gavrila (Sounds) #3: wm_quickm77_alt (9) + wm_quicke1_alt (10)
    {"n14", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"n6", "#3", "wm_quickm77_alt", GavrilaVoiceMode::Team},
    {"99", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"06", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"89", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"17", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"02", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"35", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"14", "#3", "wm_quickm77_alt", GavrilaVoiceMode::All},
    {"97", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"03", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"13", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"05", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"n5", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"07", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"34", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"n4", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"33", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
    {"22", "#3", "wm_quicke1_alt", GavrilaVoiceMode::All},
};
enum class Gesture { None, Dance, Salute, FakeDeath };
enum class GestureStep { None, LeanLeft, LeanRight, Jump, Crouch, PlayDead };
inline const char* GestureName(Gesture g) {
    switch (g) {
        case Gesture::None: return "None";
        case Gesture::Dance: return "Dance";
        case Gesture::Salute: return "Salute";
        case Gesture::FakeDeath: return "FakeDeath";
    }
    return "Unknown";
}
inline const char* GestureStepName(GestureStep s) {
    switch (s) {
        case GestureStep::None: return "None";
        case GestureStep::LeanLeft: return "LeanLeft";
        case GestureStep::LeanRight: return "LeanRight";
        case GestureStep::Jump: return "Jump";
        case GestureStep::Crouch: return "Crouch";
        case GestureStep::PlayDead: return "PlayDead";
    }
    return "Unknown";
}
struct Stamp {
    std::uint32_t time = 0;
    bool valid = false;
    bool Ready(std::uint32_t now, std::uint32_t interval) const {
        return !valid || now - time >= interval;
    }
    void Mark(std::uint32_t now) { time = now; valid = true; }
};

template <int Slots>
struct Round {
    struct Slot {
        int lastKiller = -1;
        int kills = 0;
        int deaths = 0;
        Stamp chat, hop, sound, gestureCooldown;
        Gesture gesture = Gesture::None;
        std::uint32_t gestureTime = 0;
        unsigned int gestureStep = 0;
        bool funnyFeign = false;
        std::uint32_t feignTime = 0;
        bool pendingHop = false;
        std::uint32_t hopTime = 0;
        Moment best{};
        bool debugDeniedLogged = false;
        bool debugInputLogged = false;
        GestureStep lastStep = GestureStep::None;
        // Individual memory, rivalries and emotions. Fixed-size, map-local.
        Emotion emotion = Emotion::Neutral;
        std::uint32_t emotionTime = 0;
        std::array<int, 4> recentVictims{{-1, -1, -1, -1}};
        unsigned int recentVictimNext = 0;
        std::array<int, 4> recentKillers{{-1, -1, -1, -1}};
        unsigned int recentKillerNext = 0;
        std::array<RivalMemory, 4> rivals{};
        unsigned int memoryEvents = 0;
        unsigned int emotionShifts = 0;
    };
    std::array<Slot, Slots> slots{};
    Stamp globalChat{}, globalSound{};
    int modes = 0;
    std::uint32_t random = 1;
    bool recapSent = false;

    bool Valid(int slot) const { return slot >= 0 && slot < Slots; }
    void Reset(std::uint32_t seed) {
        *this = Round{};
        random = seed ? seed : 1;
    }
    void ClearMemory(Slot& s) {
        s.emotion = Emotion::Neutral;
        s.emotionTime = 0;
        s.recentVictims = {{-1, -1, -1, -1}};
        s.recentVictimNext = 0;
        s.recentKillers = {{-1, -1, -1, -1}};
        s.recentKillerNext = 0;
        s.rivals = {};
        s.memoryEvents = 0;
        s.emotionShifts = 0;
    }
    void ClearAllMemory() {
        for (auto& s : slots) ClearMemory(s);
    }
    void ResetSlot(int slot) {
        if (!Valid(slot)) return;
        slots[slot] = Slot{};
        for (auto& s : slots) {
            if (s.lastKiller == slot) s.lastKiller = -1;
            for (int& recent : s.recentVictims) if (recent == slot) recent = -1;
            for (int& recent : s.recentKillers) if (recent == slot) recent = -1;
            for (auto& rival : s.rivals) if (rival.bot == slot) rival = RivalMemory{};
        }
    }
    void SetModes(int value) {
        const int next = Modes(value);
        if (modes == next) return;
        modes = next;
        for (auto& s : slots) {
            if (!(modes & CelebrationHop)) s.pendingHop = false;
            if (!(modes & Gestures)) s.gesture = Gesture::None;
            if (s.gesture == Gesture::None) s.lastStep = GestureStep::None;
            if (!(modes & Recap)) s.best = Moment{};
            if (!modes) {
                s.kills = s.deaths = 0;
                s.lastKiller = -1;
                ClearMemory(s);
            }
        }
        // Keep cooldowns and recapSent across live CVAR changes.
    }
    Emotion EmotionOf(int slot) const {
        return Valid(slot) ? slots[slot].emotion : Emotion::Neutral;
    }
    bool SetEmotion(int slot, Emotion emotion, std::uint32_t now = 0) {
        if (!Valid(slot)) return false;
        auto& s = slots[slot];
        if (s.emotion == emotion) {
            s.emotionTime = now;
            return false;
        }
        s.emotion = emotion;
        s.emotionTime = now;
        ++s.emotionShifts;
        return true;
    }
    const RivalMemory* FindRival(int slot, int other) const {
        if (!Valid(slot) || !Valid(other) || slot == other) return nullptr;
        for (const auto& rival : slots[slot].rivals)
            if (rival.bot == other) return &rival;
        return nullptr;
    }
    bool IsRival(int slot, int other) const {
        const RivalMemory* rival = FindRival(slot, other);
        return rival && rival->hostility >= 2;
    }
    bool AreRivals(int a, int b) const { return IsRival(a, b) || IsRival(b, a); }
    int Nemesis(int slot) const {
        if (!Valid(slot)) return -1;
        const RivalMemory* best = nullptr;
        for (const auto& rival : slots[slot].rivals) {
            if (rival.bot < 0) continue;
            if (!best || rival.hostility > best->hostility ||
                (rival.hostility == best->hostility && rival.lastTime > best->lastTime))
                best = &rival;
        }
        return best ? best->bot : -1;
    }
    static void RememberRecent(std::array<int, 4>& ring, unsigned int& next, int value) {
        ring[next % ring.size()] = value;
        next = (next + 1) % static_cast<unsigned int>(ring.size());
    }
    // Returns true when this encounter newly establishes a rivalry (hostility >= 2)
    // for the owner. The first encounter stores hostility 1; a repeat adds 2.
    bool NoteRivalry(int owner, int other, std::uint32_t now) {
        if (!Valid(owner) || !Valid(other) || owner == other) return false;
        auto& rivals = slots[owner].rivals;
        RivalMemory* target = nullptr;
        RivalMemory* replace = &rivals[0];
        for (auto& rival : rivals) {
            if (rival.bot == other) { target = &rival; break; }
            if (rival.bot < 0) { replace = &rival; break; }
            if (rival.hostility < replace->hostility) replace = &rival;
        }
        const int before = target ? target->hostility : 0;
        if (!target) {
            target = replace;
            *target = RivalMemory{};
            target->bot = other;
            target->hostility = 1;
            target->encounters = 1;
            target->lastTime = now;
        } else {
            target->hostility += 2;
            target->encounters += 1;
            target->lastTime = now;
        }
        return before < 2 && target->hostility >= 2;
    }
    void CancelHop(int slot) {
        if (Valid(slot)) {
            slots[slot].pendingHop = false;
            slots[slot].gesture = Gesture::None;
            slots[slot].funnyFeign = false;
            slots[slot].debugDeniedLogged = false;
            slots[slot].debugInputLogged = false;
            slots[slot].lastStep = GestureStep::None;
        }
    }
    unsigned int Next() {
        // Independent random stream: never perturb combat or bot navigation RNG.
        random ^= random << 13;
        random ^= random >> 17;
        random ^= random << 5;
        return random;
    }
    bool Roll(int chance) {
        return Chance(chance) > 0 && (Chance(chance) == 100 ||
            Next() % 100 < static_cast<unsigned int>(Chance(chance)));
    }
    void Remember(Moment m) {
        if (!(modes & Recap) || !Valid(m.bot)) return;
        auto& best = slots[m.bot].best;
        if (Priority(m.reaction) > Priority(best.reaction)) best = m;
    }
    Moment EnemyKill(int killer, int victim, bool killerBot, bool victimBot,
                     bool knife, bool headshot, std::uint32_t now = 0) {
        if (!Valid(killer) || !Valid(victim) || killer == victim || (!killerBot && !victimBot))
            return {};
        Moment result{};
        bool newRivalry = false;
        if (victimBot) {
            auto& v = slots[victim];
            CancelHop(victim);
            v.kills = 0;
            v.deaths = (v.deaths + 1) % 3;
            v.lastKiller = killer;
            ++v.memoryEvents;
            RememberRecent(v.recentKillers, v.recentKillerNext, killer);
            if (NoteRivalry(victim, killer, now)) newRivalry = true;
            SetEmotion(victim, v.deaths == 0 ? Emotion::Sad :
                IsRival(victim, killer) ? Emotion::Angry : Emotion::Scared, now);
            if (v.deaths == 0) {
                result = {victim, Reaction::SerialVictim, Next() % 3};
                Remember(result);
            }
        }
        if (killerBot) {
            auto& k = slots[killer];
            const bool revenge = k.lastKiller == victim;
            if (revenge) k.lastKiller = -1;
            k.deaths = 0;
            k.kills = (k.kills + 1) % 3;
            ++k.memoryEvents;
            RememberRecent(k.recentVictims, k.recentVictimNext, victim);
            if (NoteRivalry(killer, victim, now)) newRivalry = true;
            SetEmotion(killer, (revenge || k.kills == 0) ? Emotion::Cocky : Emotion::Happy, now);
            const Reaction r = revenge ? Reaction::Revenge : k.kills == 0 ? Reaction::Streak :
                knife ? Reaction::Knife : headshot ? Reaction::Headshot : Reaction::Win;
            Moment m{killer, r, Next() % 3};
            m.killedRival = IsRival(killer, victim);
            Remember(m);
            if (Priority(m.reaction) >= Priority(result.reaction)) result = m;
        }
        result.newRivalry = newRivalry;
        if (killerBot) result.killedRival = IsRival(killer, victim);
        return result;
    }
    Moment Revive(int medic, int patient, bool medicBot, bool patientBot, std::uint32_t now = 0) {
        if (!Valid(medic) || !Valid(patient) || medic == patient || (!medicBot && !patientBot))
            return {};
        ++slots[medic].memoryEvents;
        if (patientBot) ++slots[patient].memoryEvents;
        SetEmotion(medic, Emotion::Happy, now);
        SetEmotion(patient, Emotion::Happy, now);
        Moment m{medicBot ? medic : patient,
            medicBot ? Reaction::Medic : Reaction::Thanks, Next() % 3};
        Remember(m);
        return m;
    }
    Moment OtherDeath(int slot, bool epicFail, std::uint32_t now = 0) {
        if (!Valid(slot)) return {};
        auto& s = slots[slot];
        CancelHop(slot);
        s.kills = s.deaths = 0;
        s.lastKiller = -1;
        ++s.memoryEvents;
        SetEmotion(slot, epicFail ? Emotion::Sad : Emotion::Angry, now);
        if (!epicFail) return {};
        Moment m{slot, Reaction::EpicFail, Next() % 3};
        Remember(m);
        return m;
    }
    bool AllowChat(Moment m, std::uint32_t now, int interval, int chance) {
        if (!Valid(m.bot) || m.reaction == Reaction::None) return false;
        auto& s = slots[m.bot];
        if (!globalChat.Ready(now, Interval(interval)) || !s.chat.Ready(now, 30000) || !Roll(chance))
            return false;
        globalChat.Mark(now);
        s.chat.Mark(now);
        return true;
    }
    bool AllowSound(int slot, std::uint32_t now, int chance) {
        if (!Valid(slot) || !(modes & CustomSounds)) return false;
        auto& s = slots[slot];
        if (!globalSound.Ready(now, 45000) || !s.sound.Ready(now, 60000) || !Roll(chance)) return false;
        globalSound.Mark(now); s.sound.Mark(now); return true;
    }
    void QueueGesture(int slot, Gesture gesture, std::uint32_t now, int chance) {
        if (!Valid(slot) || !(modes & Gestures) || gesture == Gesture::None) return;
        auto& s = slots[slot];
        if (s.funnyFeign || !s.gestureCooldown.Ready(now, 30000) || !Roll(chance)) return;
        s.gesture = gesture; s.gestureTime = now; s.gestureStep = 0; s.gestureCooldown.Mark(now);
        s.pendingHop = false;
        s.debugDeniedLogged = false;
        s.debugInputLogged = false;
        s.lastStep = GestureStep::None;
    }
    // A gesture is held long enough to be visible: lean left 250 ms, lean
    // right 250 ms, jump 300 ms (dance), or crouch 300 ms (salute). The whole
    // queue expires after 2 s if the bot never becomes safe to emote.
    GestureStep TakeGesture(int slot, std::uint32_t now, bool safe) {
        if (!Valid(slot)) return GestureStep::None;
        auto& s = slots[slot];
        if (s.gesture == Gesture::None) return GestureStep::None;
        const auto elapsed = now - s.gestureTime;
        if (elapsed > 2000) { s.gesture = Gesture::None; s.lastStep = GestureStep::None; return GestureStep::None; }
        if (!safe) return GestureStep::None;
        if (s.gesture == Gesture::Dance) {
            GestureStep next = GestureStep::None;
            if (elapsed < 250) next = GestureStep::LeanLeft;
            else if (elapsed < 500) next = GestureStep::LeanRight;
            else if (elapsed < 800) next = GestureStep::Jump;
            else { s.gesture = Gesture::None; s.lastStep = GestureStep::None; return GestureStep::None; }
            s.lastStep = next;
            return next;
        }
        if (s.gesture == Gesture::Salute) {
            if (elapsed < 300) { s.lastStep = GestureStep::Crouch; return GestureStep::Crouch; }
            s.gesture = Gesture::None; s.lastStep = GestureStep::None;
            return GestureStep::None;
        }
        s.gesture = Gesture::None;
        s.lastStep = GestureStep::None;
        return GestureStep::PlayDead;
    }
    void QueueHop(int slot, std::uint32_t now, int chance) {
        if (!Valid(slot)) return;
        auto& s = slots[slot];
        if (!s.hop.Ready(now, 30000) || !Roll(chance)) return;
        s.pendingHop = true;
        s.hopTime = now;
        s.hop.Mark(now);
        s.debugDeniedLogged = false;
        s.debugInputLogged = false;
    }
    bool HasHop(int slot) const { return Valid(slot) && slots[slot].pendingHop; }
    bool TakeHop(int slot, std::uint32_t now, bool safe) {
        if (!Valid(slot)) return false;
        auto& s = slots[slot];
        if (!s.pendingHop) return false;
        if (now - s.hopTime > 3000) { s.pendingHop = false; return false; }
        if (!safe) return false;
        s.pendingHop = false;
        return true;
    }
    template <typename Eligible>
    Moment Finish(bool enabled, Eligible eligible) {
        if (recapSent) return {};
        recapSent = true;
        Moment best{};
        if (!enabled) return best;
        for (const auto& s : slots) {
            if (Valid(s.best.bot) && Priority(s.best.reaction) > Priority(best.reaction) &&
                eligible(s.best.bot))
                best = s.best;
        }
        return best;
    }
    Moment Finish(bool enabled) { return Finish(enabled, [](int) { return true; }); }
};

} // namespace funnybot
} // namespace parazit
