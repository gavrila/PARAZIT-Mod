#pragma once

inline bool PARAZIT_ObjectiveCameraRequestAllowed( bool enabled, bool spectator,
													 bool inLimbo, int objectiveIndex ) {
	if ( objectiveIndex == -1 ) {
		return true;
	}
	return objectiveIndex >= 0 && enabled && ( spectator || inLimbo );
}
