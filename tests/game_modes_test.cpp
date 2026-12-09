#include <bgame/parazit_gamemodes.h>
#include <cstdlib>

int main() {
    using namespace parazit;
    if (gunGameStageCount != 10 || clampGunGameStage(-1) != 0 ||
        clampGunGameStage(gunGameFinalStage + 1) != gunGameFinalStage) return EXIT_FAILURE;
    if (clampGunGameKillsPerLevel(0) != 1 || clampGunGameKillsPerLevel(10) != 10 ||
        clampGunGameKillsPerLevel(11) != 10) return EXIT_FAILURE;
    if (zombieInfectionDeadline(1000, -2) != 1000 ||
        zombieInfectionDeadline(1000, 3) != 4000 ||
        zombieInfectionDeadline(1000, 61) != 61000) return EXIT_FAILURE;
    if (randomEventTypeForChoice(0, 0) != 0 || randomEventTypeForChoice(7, 0) != 1 ||
        randomEventTypeForChoice(7, 1) != 2 || randomEventTypeForChoice(7, 2) != 3 ||
        randomEventTypeForChoice(5, 1) != 3 || randomEventTypeForChoice(2, 0) != 2 ||
        randomEventTypeForChoice(7, -1) != 3) return EXIT_FAILURE;
    if (clampRandomEventInterval(10) != 60 || clampRandomEventInterval(180) != 180 ||
        clampRandomEventInterval(4000) != 3600 || clampRandomEventDuration(0) != 5 ||
        clampRandomEventDuration(30) != 30 || clampRandomEventDuration(500) != 300) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
