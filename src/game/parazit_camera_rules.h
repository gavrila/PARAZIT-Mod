#pragma once

#include <cmath>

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

// A near-vertical projectile keeps its last horizontal heading.
struct PARAZIT_CombatCameraHeading {
	int entity = -1;
	int weapon = -1;
	float yaw = 0;

	float update(int entityNum, int weaponNum, float vx, float vy,
	             float launchX, float launchY, float viewerYaw) {
		constexpr float radiansToDegrees = 57.29577951308232f;
		if (vx*vx + vy*vy >= 64.0f) {
			yaw = std::atan2(vy, vx) * radiansToDegrees;
		} else if (entity != entityNum || weapon != weaponNum) {
			yaw = launchX*launchX + launchY*launchY >= 64.0f
				? std::atan2(launchY, launchX) * radiansToDegrees : viewerYaw;
		}
		entity = entityNum;
		weapon = weaponNum;
		return yaw;
	}

	void reset() { entity = -1; }
};
