#ifndef PARAZIT_PROJECTILE_RULES_H
#define PARAZIT_PROJECTILE_RULES_H

// ET encodes an unarmed dynamite charge by adding four to its team number.
inline bool ParazitCanKickDynamite(int teamState) {
	return teamState >= 4;
}

inline int ParazitGrenadeKickCooldown(int milliseconds) {
	return milliseconds < 0 ? 0 : milliseconds > 5000 ? 5000 : milliseconds;
}

inline bool ParazitCanThrowBackGrenade(int now, int fuseTime, int redirectReadyTime, float speedSquared) {
	return fuseTime > now && redirectReadyTime <= now && speedSquared <= 300.0f * 300.0f;
}

#endif
