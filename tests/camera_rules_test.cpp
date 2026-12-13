#include "game/parazit_camera_rules.h"

#include <cstdlib>

static_assert(PARAZIT_CombatCameraGroundPitch(-85.0f) == 14.0f);
static_assert(PARAZIT_CombatCameraGroundPitch(0.0f) == 14.0f);
static_assert(PARAZIT_CombatCameraGroundPitch(28.0f) == 28.0f);
static_assert(PARAZIT_CombatCameraGroundPitch(89.0f) == 48.0f);

int main() {
	if ( !PARAZIT_ObjectiveCameraRequestAllowed( true, false, true, 0 ) ||
		!PARAZIT_ObjectiveCameraRequestAllowed( true, true, false, 2 ) ||
		PARAZIT_ObjectiveCameraRequestAllowed( true, false, false, 0 ) ||
		PARAZIT_ObjectiveCameraRequestAllowed( false, false, true, 0 ) ||
		!PARAZIT_ObjectiveCameraRequestAllowed( false, false, false, -1 ) ||
		PARAZIT_ObjectiveCameraRequestAllowed( true, true, true, -2 ) ) {
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
