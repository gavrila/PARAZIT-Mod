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
#pragma pop_macro("max")
#pragma pop_macro("min")
#pragma pop_macro("byte")

namespace parazit {
namespace funnybot {

enum Mode { Recap = 1, LiveChat = 2, CelebrationHop = 4, Personalities = 8, Gestures = 16, CustomSounds = 32 };
inline int Modes(int value) { return value < 0 ? 0 : value & 63; }
inline int Chance(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }
inline int Interval(int value) { return value < 10000 ? 10000 : value > 120000 ? 120000 : value; }

enum class Reaction { None, Win, Headshot, Knife, Streak, SerialVictim, Revenge, EpicFail, Medic, Thanks, Panic, Rage, Surrender };
struct Moment {
    int bot = -1;
    Reaction reaction = Reaction::None;
    unsigned int variant = 0;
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
enum class Personality { Joker, Angry, Chicken, KnifeMaster, CrazySoldier, HeroMedic, Professional, Clumsy };
inline Personality PersonalityForName(std::string_view name) {
    // Stable across reconnects, bot slot changes and color changes.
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
    if (contains("angry") || contains("rage")) return Personality::Angry;
    if (contains("chicken") || contains("panic")) return Personality::Chicken;
    if (contains("knife") || contains("ninja")) return Personality::KnifeMaster;
    if (contains("medic") || contains("doctor") || contains("syringe") || contains("nurse") ||
        contains("bandage") || contains("heal") || contains("drrespawn")) return Personality::HeroMedic;
    if (contains("panzer") || contains("boom") || contains("frag") || contains("dyna")) return Personality::CrazySoldier;
    if (contains("joker")) return Personality::Joker;
    if (contains("clumsy") || contains("oops") || contains("aimless")) return Personality::Clumsy;
    return static_cast<Personality>(hash % 8);
}
inline const char* PersonalityText(Personality p, Reaction r, unsigned int variant) {
    if (r == Reaction::SerialVictim) {
        if (p == Personality::Angry) return Text(Reaction::Rage, variant);
        if (p == Personality::Chicken) return Text(Reaction::Surrender, variant);
    }
    if (r == Reaction::Headshot && p == Personality::Joker) return "Please restart your helmet!";
    if (r == Reaction::Knife && p == Personality::KnifeMaster) return "Welcome to my kitchen!";
    if (r == Reaction::Thanks && p == Personality::HeroMedic) return "Reboot successful. Thanks, medic!";
    if (r == Reaction::Win) {
        constexpr const char* lines[] = {
            "Comedy.exe has entered the battlefield!", "That felt PERSONAL!",
            "Is it safe to come out now?", "My kitchen is officially open!",
            "The fireworks budget is adequate!", "Anybody else need a reboot?",
            "Target eliminated. Back to work.", "I meant to do that. Honest!"
        };
        return lines[static_cast<unsigned int>(p) % 8];
    }
    return Text(r, variant);
}
inline int PersonalityChance(Personality p, int chance) {
    const int c = Chance(chance);
    if (!c || c == 100) return c;
    return p == Personality::Professional ? c / 2 :
        p == Personality::Joker || p == Personality::Angry ? Chance(c + 10) : c;
}
// Accept only a single public playsound command, never execute a command
// string. Optional quotes around the path, no arguments or substitutions.
inline std::string_view PublicSoundPath(std::string_view command) {
    constexpr std::string_view space = " \t";
    const auto first = command.find_first_not_of(space);
    if (first == std::string_view::npos) return {};
    command.remove_prefix(first);
    const auto end = command.find_first_of(space);
    if (end == std::string_view::npos || command.substr(0, end) != "playsound") return {};
    command.remove_prefix(end);
    const auto start = command.find_first_not_of(space);
    if (start == std::string_view::npos) return {};
    command.remove_prefix(start);
    command = command.substr(0, command.find_last_not_of(space) + 1);
    if (command.size() >= 2 && command.front() == '"' && command.back() == '"')
        command = command.substr(1, command.size() - 2);
    if (command.size() >= 64 || command.size() <= 10 || command.substr(0, 6) != "sound/" ||
        command.substr(command.size() - 4) != ".wav" ||
        command.find("..") != std::string_view::npos || command.find("//") != std::string_view::npos) return {};
    for (char c : command) {
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '/' || c == '.')) return {};
    }
    return command;
}
enum class Gesture { None, Dance, Salute, FakeDeath };
enum class GestureStep { None, LeanLeft, LeanRight, Jump, Crouch, PlayDead };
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
    void ResetSlot(int slot) {
        if (!Valid(slot)) return;
        slots[slot] = Slot{};
        for (auto& s : slots)
            if (s.lastKiller == slot) s.lastKiller = -1;
    }
    void SetModes(int value) {
        const int next = Modes(value);
        if (modes == next) return;
        modes = next;
        for (auto& s : slots) {
            if (!(modes & CelebrationHop)) s.pendingHop = false;
            if (!(modes & Gestures)) s.gesture = Gesture::None;
            if (!(modes & Recap)) s.best = Moment{};
            if (!modes) {
                s.kills = s.deaths = 0;
                s.lastKiller = -1;
            }
        }
        // Keep cooldowns and recapSent across live CVAR changes.
    }
    void CancelHop(int slot) {
        if (Valid(slot)) { slots[slot].pendingHop = false; slots[slot].gesture = Gesture::None; slots[slot].funnyFeign = false; }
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
                     bool knife, bool headshot) {
        if (!Valid(killer) || !Valid(victim) || killer == victim || (!killerBot && !victimBot))
            return {};
        Moment result{};
        if (victimBot) {
            auto& v = slots[victim];
            CancelHop(victim);
            v.kills = 0;
            v.deaths = (v.deaths + 1) % 3;
            v.lastKiller = killer;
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
            const Reaction r = revenge ? Reaction::Revenge : k.kills == 0 ? Reaction::Streak :
                knife ? Reaction::Knife : headshot ? Reaction::Headshot : Reaction::Win;
            Moment m{killer, r, Next() % 3};
            Remember(m);
            if (Priority(m.reaction) >= Priority(result.reaction)) result = m;
        }
        return result;
    }
    Moment Revive(int medic, int patient, bool medicBot, bool patientBot) {
        if (!Valid(medic) || !Valid(patient) || medic == patient || (!medicBot && !patientBot))
            return {};
        Moment m{medicBot ? medic : patient,
            medicBot ? Reaction::Medic : Reaction::Thanks, Next() % 3};
        Remember(m);
        return m;
    }
    Moment OtherDeath(int slot, bool epicFail) {
        if (!Valid(slot)) return {};
        auto& s = slots[slot];
        CancelHop(slot);
        s.kills = s.deaths = 0;
        s.lastKiller = -1;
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
    }
    GestureStep TakeGesture(int slot, std::uint32_t now, bool safe) {
        if (!Valid(slot)) return GestureStep::None;
        auto& s = slots[slot];
        if (s.gesture == Gesture::None) return GestureStep::None;
        const auto elapsed = now - s.gestureTime;
        if (elapsed > 1500 || (!safe && s.gestureStep != 0)) { s.gesture = Gesture::None; return GestureStep::None; }
        if (!safe || elapsed < s.gestureStep * 250) return GestureStep::None;
        if (s.gesture == Gesture::Dance) {
            constexpr GestureStep steps[] = {GestureStep::LeanLeft, GestureStep::LeanRight, GestureStep::Jump};
            const auto result = steps[s.gestureStep++];
            if (s.gestureStep >= 3) s.gesture = Gesture::None;
            return result;
        }
        const auto result = s.gesture == Gesture::Salute ? GestureStep::Crouch : GestureStep::PlayDead;
        s.gesture = Gesture::None;
        return result;
    }
    void QueueHop(int slot, std::uint32_t now, int chance) {
        if (!Valid(slot)) return;
        auto& s = slots[slot];
        if (!s.hop.Ready(now, 30000) || !Roll(chance)) return;
        s.pendingHop = true;
        s.hopTime = now;
        s.hop.Mark(now);
    }
    bool HasHop(int slot) const { return Valid(slot) && slots[slot].pendingHop; }
    bool TakeHop(int slot, std::uint32_t now, bool safe) {
        if (!Valid(slot)) return false;
        auto& s = slots[slot];
        if (!s.pendingHop) return false;
        if (now - s.hopTime > 1500) { s.pendingHop = false; return false; }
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
