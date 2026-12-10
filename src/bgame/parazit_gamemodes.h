#ifndef PARAZIT_GAMEMODES_H
#define PARAZIT_GAMEMODES_H

namespace parazit {

constexpr int gunGameStageCount = 10;
constexpr int gunGameFinalStage = gunGameStageCount - 1;

enum randomEventType_t {
    PARAZIT_EVENT_NONE = 0,
    PARAZIT_EVENT_LOW_GRAVITY = 1,
    PARAZIT_EVENT_SPEED_MADNESS = 2,
    PARAZIT_EVENT_GRAVITY_AND_SPEED = 3,
    PARAZIT_EVENT_KNIFE_PARTY = 4,
    PARAZIT_EVENT_SNIPER_WAR = 5,
    PARAZIT_EVENT_PANZER_MADNESS = 6,
    PARAZIT_EVENT_UNLIMITED_AMMO = 7,
    PARAZIT_EVENT_HEADSHOT_ONLY = 8,
    PARAZIT_EVENT_RANDOM_WEAPON = 9,
    PARAZIT_EVENT_DOUBLE_XP = 10,
    PARAZIT_EVENT_COUNT = 10
};

inline int clampGunGameStage(int stage) {
    return stage < 0 ? 0 : stage >= gunGameStageCount ? gunGameFinalStage : stage;
}

inline int clampGunGameKillsPerLevel(int kills) {
    return kills < 1 ? 1 : kills > 10 ? 10 : kills;
}

inline int zombieInfectionDeadline(int now, int delaySeconds) {
    const int delay = delaySeconds < 0 ? 0 : delaySeconds > 60 ? 60 : delaySeconds;
    return now + delay * 1000;
}

inline int randomEventTypeForChoice(int mask, int choice) {
    int count = 0;
    for (int type = 1; type <= PARAZIT_EVENT_COUNT; ++type)
        if (mask & (1 << (type - 1))) ++count;
    if (!count) return 0;
    int selected = choice % count;
    if (selected < 0) selected += count;
    for (int type = 1; type <= PARAZIT_EVENT_COUNT; ++type) {
        if ((mask & (1 << (type - 1))) && selected-- == 0) return type;
    }
    return 0;
}

inline int clampRandomEventInterval(int seconds) {
    return seconds < 60 ? 60 : seconds > 3600 ? 3600 : seconds;
}

inline int clampRandomEventDuration(int seconds) {
    return seconds < 5 ? 5 : seconds > 300 ? 300 : seconds;
}

inline float applyRandomEventXP(float points, bool doubleXP) {
    return doubleXP ? points * 2.0f : points;
}

} // namespace parazit

#endif
