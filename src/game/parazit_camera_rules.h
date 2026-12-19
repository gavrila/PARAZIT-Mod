#pragma once

#include <cmath>

inline bool PARAZIT_ObjectiveCameraRequestAllowed( bool enabled, bool spectator,
													 bool inLimbo, int objectiveIndex ) {
	if ( objectiveIndex == -1 ) {
		return true;
	}
	return objectiveIndex >= 0 && enabled && ( spectator || inLimbo );
}

constexpr int PARAZIT_ArtillerySpotterDelay = 5000;

constexpr int PARAZIT_ArtilleryCameraAfterImpact = 350;

constexpr int PARAZIT_ArtilleryCameraEnd(int start, int advertisedEnd) {
	return advertisedEnd > start ? advertisedEnd : start + PARAZIT_ArtillerySpotterDelay;
}

constexpr float PARAZIT_ArtilleryCameraHeight(int elapsed, int duration) {
	constexpr float start = 650.0f;
	constexpr float end = 500.0f;
	if (elapsed <= 0) return start;
	if (elapsed >= duration) return end;
	const float progress = static_cast<float>(elapsed) / duration;
	return start - (start - end) * progress * progress;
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

// A kill-camera event belongs only to one completed local life. Reject clock
// rewinds and stale events; progress never extends the server-authorized view.
constexpr int PARAZIT_DeathCameraDuration = 2500;
inline bool PARAZIT_DeathCameraLive(int now, int start) {
    const long long age = static_cast<long long>(now) - start;
    return age >= 0 && age < PARAZIT_DeathCameraDuration;
}
inline float PARAZIT_DeathCameraProgress(int now, int start) {
    if (!PARAZIT_DeathCameraLive(now, start))
        return now < start ? 0.f : 1.f;
    return static_cast<float>(static_cast<long long>(now) - start) /
        PARAZIT_DeathCameraDuration;
}
inline float PARAZIT_DeathCameraFovScale(float progress) {
    const float t = progress < 0.f ? 0.f : progress > 1.f ? 1.f : progress;
    return 1.f - .12f * t * t * (3.f - 2.f * t);
}
