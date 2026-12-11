#include <bgame/parazit_gamemodes.h>
#include <cstdlib>

int main() {
    using namespace parazit;
    if (gunGameStageCount != 10 || clampGunGameStage(-1) != 0 ||
        clampGunGameStage(gunGameFinalStage + 1) != gunGameFinalStage) return EXIT_FAILURE;
    if (clampGunGameKillsPerLevel(0) != 1 || clampGunGameKillsPerLevel(10) != 10 ||
        clampGunGameKillsPerLevel(11) != 10) return EXIT_FAILURE;
    int stage = -4;
    int stageKills = -1;
    if (recordGunGameKill(stage, stageKills, 2) || stage != 0 || stageKills != 1 ||
        !recordGunGameKill(stage, stageKills, 2) || stage != 1 || stageKills != 0) return EXIT_FAILURE;
    if (!recordGunGameKill(stage, stageKills, 0) || stage != 2 || stageKills != 0) return EXIT_FAILURE;
    stage = gunGameFinalStage;
    stageKills = 4;
    if (recordGunGameKill(stage, stageKills, 1) || stage != gunGameFinalStage || stageKills != 0)
        return EXIT_FAILURE;

    if (!isGunGameWinningKill(gunGameFinalStage, true, false) ||
        isGunGameWinningKill(gunGameFinalStage, false, false) ||
        isGunGameWinningKill(gunGameFinalStage - 1, true, false) ||
        isGunGameWinningKill(gunGameFinalStage, true, true)) return EXIT_FAILURE;

    const int candidates[] = {2, 4, 6};
    const int humans[] = {4, 6};
    if (zombieRoundCanStart(1) || !zombieRoundCanStart(2) ||
        selectInitialZombie(candidates, 3, humans, 2, 0) != 4 ||
        selectInitialZombie(candidates, 3, humans, 2, 3) != 6 ||
        selectInitialZombie(candidates, 3, 0, 0, 2) != 6 ||
        selectInitialZombie(candidates, 0, humans, 0, 0) != -1) return EXIT_FAILURE;
    if (!shouldQueueZombieInfection(true, true, false, true) ||
        shouldQueueZombieInfection(false, true, false, true) ||
        shouldQueueZombieInfection(true, false, false, true) ||
        shouldQueueZombieInfection(true, true, true, true) ||
        shouldQueueZombieInfection(true, true, false, false)) return EXIT_FAILURE;
    if (shouldApplyZombieInfection(false, true, 5000, 4000) ||
        shouldApplyZombieInfection(true, false, 5000, 4000) ||
        shouldApplyZombieInfection(true, true, 3999, 4000) ||
        !shouldApplyZombieInfection(true, true, 4000, 4000)) return EXIT_FAILURE;
    if (shouldEndZombieRound(1, 2, true) || shouldEndZombieRound(0, 0, true) ||
        shouldEndZombieRound(0, 2, false) || !shouldEndZombieRound(0, 1, true)) return EXIT_FAILURE;

    if (zombieInfectionDeadline(1000, -2) != 1000 ||
        zombieInfectionDeadline(1000, 3) != 4000 ||
        zombieInfectionDeadline(1000, 61) != 61000) return EXIT_FAILURE;
    if (randomEventTypeForChoice(0, 0) != 0 || randomEventTypeForChoice(7, 0) != 1 ||
        randomEventTypeForChoice(7, 1) != 2 || randomEventTypeForChoice(7, 2) != 3 ||
        randomEventTypeForChoice(5, 1) != 3 || randomEventTypeForChoice(2, 0) != 2 ||
        randomEventTypeForChoice(7, -1) != 3 ||
        randomEventTypeForChoice(1 << 9, 0) != PARAZIT_EVENT_DOUBLE_XP ||
        randomEventTypeForChoice(1 << 8, 0) != PARAZIT_EVENT_RANDOM_WEAPON ||
        randomEventTypeForChoice((1 << PARAZIT_EVENT_COUNT) - 1, 9) != PARAZIT_EVENT_DOUBLE_XP ||
        randomEventTypeForChoice((1 << PARAZIT_EVENT_COUNT) - 1, -1) != PARAZIT_EVENT_DOUBLE_XP ||
        randomEventTypeForChoice((1 << 10) | 1, 1) != PARAZIT_EVENT_LOW_GRAVITY) return EXIT_FAILURE;
    if (clampRandomEventInterval(10) != 60 || clampRandomEventInterval(180) != 180 ||
        clampRandomEventInterval(4000) != 3600 || clampRandomEventDuration(0) != 5 ||
        clampRandomEventDuration(30) != 30 || clampRandomEventDuration(500) != 300) return EXIT_FAILURE;
    if (applyRandomEventXP(2.5f, false) != 2.5f || applyRandomEventXP(2.5f, true) != 5.0f)
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
