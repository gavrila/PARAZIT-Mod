#include "game/parazit_camera_rules.h"

#include <cstdlib>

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
