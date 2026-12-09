#include <bgame/parazit_progression.h>
#include <cstdlib>

int main() {
    using parazit::lifetimeMedalCount;
    using parazit::lifetimeMedals;
    using parazit::lifetimeMedalUnlocked;

    if (lifetimeMedalCount != 5 || lifetimeMedals[0].creditedKills != 1 ||
        lifetimeMedals[4].creditedKills != 1000) return EXIT_FAILURE;
    for (int medal = 0; medal < lifetimeMedalCount; ++medal) {
        const auto threshold = lifetimeMedals[medal].creditedKills;
        if (lifetimeMedalUnlocked(threshold - 1, medal) ||
            !lifetimeMedalUnlocked(threshold, medal) ||
            !lifetimeMedalUnlocked(threshold + 1, medal)) return EXIT_FAILURE;
    }
    if (lifetimeMedalUnlocked(-1, 0) || lifetimeMedalUnlocked(1000, -1) ||
        lifetimeMedalUnlocked(1000, lifetimeMedalCount)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
