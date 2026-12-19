#ifndef PARAZIT_BEST_KILL_RULES_H
#define PARAZIT_BEST_KILL_RULES_H

#include <cmath>

inline int ParazitBestKillDistance(float units) {
    if (!std::isfinite(units) || units < 0.0f) return 0;
    // Game-unit separation, displayed as approximate metres.
    const float metres = units * 0.0254f;
    return metres >= 2000.0f ? 2000 : static_cast<int>(metres + 0.5f);
}

inline int ParazitBestKillScore(int criteria, int metres, bool headshot) {
    if (criteria < 1 || criteria > 3 || metres < 0 || metres > 2000) return 0;
    return ((criteria & 1) ? metres : 0) + ((criteria & 2) && headshot ? 100 : 0);
}

inline bool ParazitBestKillEligibleTime(int now, int victimSpawn, int previousPairKill) {
    return victimSpawn > 0 && now >= victimSpawn && now - victimSpawn >= 10000 &&
        (previousPairKill == 0 || (now >= previousPairKill && now - previousPairKill >= 30000));
}

#endif
