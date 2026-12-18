#include "game/parazit_camera_rules.h"

#include <cstdlib>

static_assert(PARAZIT_CombatCameraGroundPitch(-85.0f) == 14.0f);
static_assert(PARAZIT_CombatCameraGroundPitch(0.0f) == 14.0f);
static_assert(PARAZIT_CombatCameraGroundPitch(28.0f) == 28.0f);
static_assert(PARAZIT_CombatCameraGroundPitch(89.0f) == 48.0f);

static_assert(PARAZIT_ArtilleryCameraEnd(1000, 0) == 6000);
static_assert(PARAZIT_ArtilleryCameraEnd(1000, 18500) == 18500);
static_assert(PARAZIT_ArtilleryCameraHeight(-1, 20000) == 650.0f);
static_assert(PARAZIT_ArtilleryCameraHeight(10000, 20000) == 612.5f);
static_assert(PARAZIT_ArtilleryCameraHeight(20000, 20000) == 500.0f);
static_assert(PARAZIT_ArtilleryCameraHeight(28000, 26000) == 500.0f);

int main() {
	PARAZIT_CombatCameraHeading heading;
	if ( std::fabs(heading.update(10, 4, 0, 100, 0, 0, 30) - 90) > 0.01f ||
		std::fabs(heading.update(10, 4, 1, 1, 100, 0, 20) - 90) > 0.01f ||
		std::fabs(heading.update(11, 4, 0, 0, 0, -100, 20) + 90) > 0.01f ||
		heading.update(12, 4, 0, 0, 0, 0, 45) != 45 ) {
		return EXIT_FAILURE;
	}
	heading.reset();
	if ( heading.update(12, 4, 0, 0, 0, 0, -45) != -45 ) {
		return EXIT_FAILURE;
	}
	if ( !PARAZIT_ObjectiveCameraRequestAllowed( true, false, true, 0 ) ||
		!PARAZIT_ObjectiveCameraRequestAllowed( true, true, false, 2 ) ||
		PARAZIT_ObjectiveCameraRequestAllowed( true, false, false, 0 ) ||
		PARAZIT_ObjectiveCameraRequestAllowed( false, false, true, 0 ) ||
		!PARAZIT_ObjectiveCameraRequestAllowed( false, false, false, -1 ) ||
		PARAZIT_ObjectiveCameraRequestAllowed( true, true, true, -2 ) ) {
		return EXIT_FAILURE;
	}
    if (!PARAZIT_DeathCameraLive(100, 100) ||
        !PARAZIT_DeathCameraLive(2599, 100) ||
        PARAZIT_DeathCameraLive(2600, 100) ||
        PARAZIT_DeathCameraLive(99, 100) ||
        PARAZIT_DeathCameraProgress(1350, 100) != .5f ||
        PARAZIT_DeathCameraProgress(2600, 100) != 1.f ||
        PARAZIT_DeathCameraProgress(99, 100) != 0.f ||
        PARAZIT_DeathCameraFovScale(-1.f) != 1.f ||
        PARAZIT_DeathCameraFovScale(.5f) >= 1.f ||
        PARAZIT_DeathCameraFovScale(2.f) < .87f ||
        PARAZIT_DeathCameraFovScale(2.f) > .89f) return EXIT_FAILURE;
	return EXIT_SUCCESS;
}
