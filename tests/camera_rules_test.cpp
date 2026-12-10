#include "game/parazit_camera_rules.h"

#include <cassert>

int main() {
	assert( PARAZIT_ObjectiveCameraRequestAllowed( true, false, true, 0 ) );
	assert( PARAZIT_ObjectiveCameraRequestAllowed( true, true, false, 2 ) );
	assert( !PARAZIT_ObjectiveCameraRequestAllowed( true, false, false, 0 ) );
	assert( !PARAZIT_ObjectiveCameraRequestAllowed( false, false, true, 0 ) );
	assert( PARAZIT_ObjectiveCameraRequestAllowed( false, false, false, -1 ) );
	assert( !PARAZIT_ObjectiveCameraRequestAllowed( true, true, true, -2 ) );
	return 0;
}
