#ifndef BGAME_PARAZIT_PROGRESSION_H
#define BGAME_PARAZIT_PROGRESSION_H

#include <cstdint>

namespace parazit {

struct LifetimeMedal {
    const char* name;
    int64_t creditedKills;
};

constexpr LifetimeMedal lifetimeMedals[] = {
    {"Field Recruit", 1},
    {"Field Veteran", 25},
    {"Centurion", 100},
    {"Elite", 500},
    {"Legend", 1000}
};

constexpr int lifetimeMedalCount = sizeof(lifetimeMedals) / sizeof(lifetimeMedals[0]);

inline bool lifetimeMedalUnlocked(int64_t creditedKills, int medalIndex) {
    return medalIndex >= 0 && medalIndex < lifetimeMedalCount &&
           creditedKills >= lifetimeMedals[medalIndex].creditedKills;
}

} // namespace parazit

#endif // BGAME_PARAZIT_PROGRESSION_H
