#ifndef PARAZIT_GAMEMODES_H
#define PARAZIT_GAMEMODES_H

namespace parazit {

constexpr int gunGameStageCount = 10;
constexpr int gunGameFinalStage = gunGameStageCount - 1;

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
    const int allowed[3] = { mask & 1 ? 1 : 0, mask & 2 ? 2 : 0, mask & 4 ? 3 : 0 };
    int count = 0;
    for (int type : allowed) if (type) ++count;
    if (!count) return 0;
    int selected = choice % count;
    if (selected < 0) selected += count;
    for (int type : allowed) {
        if (type && selected-- == 0) return type;
    }
    return 0;
}

inline int clampRandomEventInterval(int seconds) {
    return seconds < 60 ? 60 : seconds > 3600 ? 3600 : seconds;
}

inline int clampRandomEventDuration(int seconds) {
    return seconds < 5 ? 5 : seconds > 300 ? 300 : seconds;
}

} // namespace parazit

#endif
