#pragma once

inline bool PARAZIT_ObjectiveCameraRequestAllowed( bool enabled, bool spectator,
													 bool inLimbo, int objectiveIndex ) {
	if ( objectiveIndex == -1 ) {
		return true;
	}
	return objectiveIndex >= 0 && enabled && ( spectator || inLimbo );
}

// Positive pitch looks down. Keep the horizon and nearby ground in the inset.
constexpr float PARAZIT_CombatCameraGroundPitch( float pitch ) {
	return pitch < 14.0f ? 14.0f : pitch > 48.0f ? 48.0f : pitch;
}
