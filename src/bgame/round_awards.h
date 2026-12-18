#ifndef PARAZIT_ROUND_AWARDS_H
#define PARAZIT_ROUND_AWARDS_H

// Wire order is independent of the legacy fourteen ET awards.
enum { PARAZIT_ROUND_AWARDS = 12 };
enum roundCombatAward_t {
    ROUNDAWARD_GOOMBA, ROUNDAWARD_KNIFE, ROUNDAWARD_POISON, ROUNDAWARD_PANZER,
    ROUNDAWARD_RIFLE_GRENADE, ROUNDAWARD_MORTAR, ROUNDAWARD_HAND_GRENADE,
    ROUNDAWARD_LANDMINE, ROUNDAWARD_ARTILLERY, ROUNDAWARD_DYNAMITE,
    ROUNDAWARD_REVENGE, ROUNDAWARD_MULTIKILL, ROUNDAWARD_COMBAT_COUNT
};
struct roundAwardCounters_t {
    int combatKills[ROUNDAWARD_COMBAT_COUNT];
    int longestKill, longestLife, selfKills;
    int bestSpree, reviveSpree, bestReviveSpree;
    int heals, engineerObjectives, uniforms, ammo;
};
static const char* const roundAwardTitles[PARAZIT_ROUND_AWARDS] = {
    "Highest Fragger", "Highest XP", "Best Spree", "Most Headshots",
    "Highest damage", "Highest Accuracy", "Most Revives", "Most Heals",
    "Best Revive Spree", "Best Engineer", "Best CovertOps", "Best FieldOps"
};
static const char* const combatAwardTitles[PARAZIT_ROUND_AWARDS] = {
    "Goomba King", "Knife King", "Poison Master", "Panzer King",
    "Rifle Grenade King", "Mortar King", "Grenade King", "Landmine King",
    "Artillery King", "Dynamite Master", "Revenge King", "Best Multikill"
};
static const char* const performanceAwardTitles[PARAZIT_ROUND_AWARDS] = {
    "Most Unlucky Player", "Selfkill King", "Longest Kill (units)", "Longest Survival (s)",
    "Best Medic", "Best Team Player", "Match MVP", "Best Kill of the Match", "", "", "", ""
};
static const int roundAwardIconIds[PARAZIT_ROUND_AWARDS] = {0,1,3,4,5,7,9,10,11,13,14,15};
#include <cstring>
#include <cstdlib>
struct roundAwardDisplay_t { char name[64]; int team; };
inline bool ParseRoundAwards(const char* text, roundAwardDisplay_t (&out)[PARAZIT_ROUND_AWARDS]) {
    std::memset(out, 0, sizeof(out));
    roundAwardDisplay_t parsed[PARAZIT_ROUND_AWARDS] = {};
    if (!text) return false;
    for (int i = 0; i < PARAZIT_ROUND_AWARDS; ++i) {
        while (*text == ' ') ++text;
        if (*text++ != ';') return false;
        const char* end = std::strchr(text, ';');
        if (!end || end - text >= (int)sizeof(parsed[i].name)) return false;
        std::memcpy(parsed[i].name, text, end - text);
        text = end + 1;
        while (*text == ' ') ++text;
        if (*text < '0' || *text > '2') return false;
        parsed[i].team = *text++ - '0';
        if (*text && *text != ' ') return false;
    }
    while (*text == ' ') ++text;
    if (*text) return false;
    std::memcpy(out, parsed, sizeof(out));
    return true;
}
#endif
