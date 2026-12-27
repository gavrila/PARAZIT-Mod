#pragma once

#pragma push_macro("byte")
#pragma push_macro("min")
#pragma push_macro("max")
#undef byte
#undef min
#undef max
#include <array>
#include <cstdint>
#pragma pop_macro("max")
#pragma pop_macro("min")
#pragma pop_macro("byte")

namespace parazit {
namespace funnybot {

enum Mode { Recap = 1, LiveChat = 2, CelebrationHop = 4 };
inline int Modes(int value) { return value < 0 ? 0 : value & 7; }
inline int Chance(int value) { return value < 0 ? 0 : value > 100 ? 100 : value; }
inline int Interval(int value) { return value < 10000 ? 10000 : value > 120000 ? 120000 : value; }

enum class Reaction { None, Win, Headshot, Knife, Streak, SerialVictim, Revenge, EpicFail, Medic, Thanks };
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
        {"Thanks! Reboot successful.", "My warranty has been extended.", "Back online. Thanks, medic!"}
    };
    const int index = static_cast<int>(r);
    return index >= 0 && index < 10 ? lines[index][variant % 3] : "";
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
        Stamp chat, hop;
        bool pendingHop = false;
        std::uint32_t hopTime = 0;
        Moment best{};
    };
    std::array<Slot, Slots> slots{};
    Stamp globalChat{};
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
            if (!(modes & Recap)) s.best = Moment{};
            if (!modes) {
                s.kills = s.deaths = 0;
                s.lastKiller = -1;
            }
        }
        // Keep cooldowns and recapSent across live CVAR changes.
    }
    void CancelHop(int slot) {
        if (Valid(slot)) slots[slot].pendingHop = false;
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
            v.pendingHop = false;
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
        s.pendingHop = false;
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
