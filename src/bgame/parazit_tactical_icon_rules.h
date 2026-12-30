#pragma once
// Original PARAZIT 4.2.0 tactical indicator policy. Standalone C++11 helper.
// Map actual engine team/class enums explicitly; never cast raw engine integers.
#include <cctype>
#include <cstddef>

namespace parazit_tactical {
enum class Team { None, Axis, Allies, Spectator };
enum class Role { Any, Soldier, Medic, Engineer, FieldOps, CovertOps, Invalid };
enum class Trigger { Voice, ServerEvent, ServerState };
enum class Icon : unsigned {
    NeedMedic = 0,
    NeedAmmo = 1,
    Engineer = 2,
    Soldier = 3,
    Medic = 4,
    FieldOps = 5,
    CovertOps = 6,
    NeedEngineer = 7,
    NeedBackup = 8,
    FollowMe = 9,
    HoldFire = 10,
    FallBack = 11,
    Attack = 12,
    Defend = 13,
    Affirmative = 14,
    Negative = 15,
    DynamitePlanted = 16,
    DisarmDynamite = 17,
    MineSpotted = 18,
    EnemySpotted = 19,
    ObjectiveSecured = 20,
    RepairNeeded = 21,
    CriticalHealth = 22,
    ReviveNeeded = 23,
    LowAmmo = 24,
    PlayerOnFire = 25,
    KillingSpree = 26,
    BestPlayer = 27,
    Count = 28
};
struct Rule {
    const char* shader;
    const char* candidateVoiceMacro; // Confirmed primary macro; aliases are handled by voiceIcon().
    Role receiver;
    Role requiredSenderRole;
    unsigned durationMs;
    bool throughWall;
    Trigger trigger;
};
// Primary voice macros are the real IDs present in scripts/wm_*_chat.voice.
// Server-event/state icons may additionally be requested by real voice macros
// (for example EnemyWeak -> EnemySpotted and RepairVehicle -> RepairNeeded).
static const Rule rules[] = {
    {"gfx/parazit/tactical/need_medic", "Medic", Role::Medic, Role::Any, 15000, true, Trigger::Voice},
    {"gfx/parazit/tactical/need_ammo", "NeedAmmo", Role::FieldOps, Role::Any, 15000, true, Trigger::Voice},
    {"gfx/parazit/tactical/engineer", "IamEngineer", Role::Any, Role::Engineer, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/soldier", "IamSoldier", Role::Any, Role::Soldier, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/medic", "IamMedic", Role::Any, Role::Medic, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/field_ops", "IamFieldOps", Role::Any, Role::FieldOps, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/covert_ops", "IamCovertOps", Role::Any, Role::CovertOps, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/need_engineer", "NeedEngineer", Role::Engineer, Role::Any, 15000, false, Trigger::Voice},
    {"gfx/parazit/tactical/need_backup", "NeedBackup", Role::Any, Role::Any, 8000, false, Trigger::Voice},
    {"gfx/parazit/tactical/follow_me", "FollowMe", Role::Any, Role::Any, 8000, false, Trigger::Voice},
    {"gfx/parazit/tactical/hold_fire", "HoldFire", Role::Any, Role::Any, 8000, false, Trigger::Voice},
    {"gfx/parazit/tactical/fall_back", "FTFallBack", Role::Any, Role::Any, 8000, false, Trigger::Voice},
    {"gfx/parazit/tactical/attack", "FTAttack", Role::Any, Role::Any, 8000, false, Trigger::Voice},
    {"gfx/parazit/tactical/defend", "DefendObjective", Role::Any, Role::Any, 8000, false, Trigger::Voice},
    {"gfx/parazit/tactical/affirmative", "Affirmative", Role::Any, Role::Any, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/negative", "Negative", Role::Any, Role::Any, 5000, false, Trigger::Voice},
    {"gfx/parazit/tactical/dynamite_planted", nullptr, Role::Any, Role::Any, 10000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/disarm_dynamite", nullptr, Role::Engineer, Role::Any, 10000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/mine_spotted", nullptr, Role::Any, Role::Any, 10000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/enemy_spotted", "EnemyWeak", Role::Any, Role::Any, 8000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/objective_secured", nullptr, Role::Any, Role::Any, 10000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/repair_needed", "RepairVehicle", Role::Engineer, Role::Any, 10000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/critical_health", nullptr, Role::Medic, Role::Any, 15000, true, Trigger::ServerState},
    {"gfx/parazit/tactical/revive_needed", nullptr, Role::Medic, Role::Any, 15000, true, Trigger::ServerState},
    {"gfx/parazit/tactical/low_ammo", nullptr, Role::FieldOps, Role::Any, 10000, false, Trigger::ServerState},
    {"gfx/parazit/tactical/player_on_fire", nullptr, Role::Any, Role::Any, 5000, false, Trigger::ServerState},
    {"gfx/parazit/tactical/killing_spree", nullptr, Role::Any, Role::Any, 5000, false, Trigger::ServerEvent},
    {"gfx/parazit/tactical/best_player", nullptr, Role::Any, Role::Any, 5000, false, Trigger::ServerEvent},
};
static_assert(sizeof(rules) / sizeof(rules[0]) == static_cast<unsigned>(Icon::Count), "rule count mismatch");

struct VoiceAlias {
    const char* id;
    unsigned icon;
};
// Existing / localized ET voice IDs plus the established PARAZIT spellings.
static const VoiceAlias voiceAliases[] = {
    {"IamFieldOp", 5},
    {"FallBack", 11},
    {"Attack", 12},
    {"Defend", 13},
    {"DisarmDynamite", 17},
    {"DisarmDynamiteObjective", 17},
    {"MineSpotted", 18},
    {"EnemySpotted", 19},
    {"EnemyDisguised", 19},
    {"RepairNeeded", 21},
    {"RepairVehicle", 21},
};

struct Player {
    Team team;
    Role role;
    bool connected;
    bool alive;
    bool limbo;
    bool following;
};

inline const Rule* rule(Icon icon) {
    const auto i = static_cast<unsigned>(icon);
    return i < static_cast<unsigned>(Icon::Count) ? &rules[i] : nullptr;
}
inline bool playingTeam(Team team) { return team == Team::Axis || team == Team::Allies; }
inline bool validRole(Role role) {
    return role == Role::Soldier || role == Role::Medic || role == Role::Engineer ||
           role == Role::FieldOps || role == Role::CovertOps;
}
inline bool sameTextNoCase(const char* a, const char* b) {
    if (!a || !b) return false;
    while (*a && *b) {
        if (std::tolower(static_cast<unsigned char>(*a)) !=
            std::tolower(static_cast<unsigned char>(*b))) return false;
        ++a;
        ++b;
    }
    return *a == *b;
}
// Returns the icon triggered by a voice macro, or -1 for unrelated chat.
inline int voiceIcon(const char* id) {
    if (!id || !*id) return -1;
    for (unsigned i = 0; i < static_cast<unsigned>(Icon::Count); ++i) {
        if (rules[i].candidateVoiceMacro && sameTextNoCase(id, rules[i].candidateVoiceMacro))
            return static_cast<int>(i);
    }
    for (const auto& alias : voiceAliases) {
        if (sameTextNoCase(id, alias.id)) return static_cast<int>(alias.icon);
    }
    return -1;
}
// Call on the authoritative server BEFORE serializing any new position/identity.
// Identity, distance, ignore and entitlement must be computed server-side.
inline bool recipientAllowed(Icon icon, const Player& sender, const Player& recipient,
    bool samePlayer, bool ignoresSender, bool matchPlaying, bool withinRange,
    bool lineOfSight, bool throughWallEnabled, bool senderRevivable = false) {
    const auto* r = rule(icon);
    if (!r || !matchPlaying || !withinRange || samePlayer || ignoresSender ||
        !sender.connected || !recipient.connected || !playingTeam(sender.team) ||
        sender.team != recipient.team || !validRole(sender.role) || !validRole(recipient.role) ||
        sender.limbo || sender.following || !recipient.alive || recipient.limbo || recipient.following ||
        (!sender.alive && !(icon == Icon::ReviveNeeded && senderRevivable))) return false;
    if (r->receiver != Role::Any && r->receiver != recipient.role) return false;
    if (r->requiredSenderRole != Role::Any && r->requiredSenderRole != sender.role) return false;
    return lineOfSight || (r->throughWall && throughWallEnabled);
}
// Marker lifetime is bounded per viewer and rate-limited per sender/icon.
inline bool markerRateAllowed(int nowMs, int lastMs, int intervalMs) {
    return lastMs <= 0 || nowMs <= lastMs || nowMs - lastMs >= intervalMs;
}
inline bool markerRectsOverlap(float ax, float ay, float as, float bx, float by, float bs) {
    return ax < bx + bs && bx < ax + as && ay < by + bs && by < ay + as;
}
// Keep the newest aid request visible and never draw duplicate/overlapping art.
inline bool markerSlotFits(int nowMs, int existingUntil, bool sameIcon) {
    return sameIcon ? existingUntil > nowMs : existingUntil <= nowMs;
}
// Requests clear as soon as the recipient class has fulfilled them.
inline bool needMedicFulfilled(int health, int maxHealth) {
    return health > 0 && maxHealth > 0 && health >= maxHealth;
}
inline bool needAmmoFulfilled(int ammo, int clip, int maxAmmo, int maxClip) {
    return maxClip > 0 && clip >= maxClip && (maxAmmo <= 0 || ammo >= maxAmmo);
}
} // namespace parazit_tactical
