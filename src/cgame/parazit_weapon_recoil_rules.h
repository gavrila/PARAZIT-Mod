#pragma once

namespace parazit {

inline int WeaponRecoilScalePercent(int value) {
	return value < 0 ? 0 : value > 200 ? 200 : value;
}

inline int WeaponRecoilRecoveryPercent(int value) {
	return value < 25 ? 25 : value > 200 ? 200 : value;
}

inline int WeaponRecoilMaxAngle(int value) {
	return value < 4 ? 4 : value > 25 ? 25 : value;
}

inline float WeaponRecoilScaledImpulse(float impulse, int scalePercent) {
	return impulse * (WeaponRecoilScalePercent(scalePercent) * 0.01f);
}

inline float WeaponRecoilAddVelocity(float current, float impulse, float limit) {
	if (limit <= 0.f) {
		return 0.f;
	}
	const float value = current + impulse;
	return value < -limit ? -limit : value > limit ? limit : value;
}

inline float WeaponRecoilCenterSpeed(float baseSpeed, int recoveryPercent) {
	const float value = baseSpeed * (WeaponRecoilRecoveryPercent(recoveryPercent) * 0.01f);
	return value < 1.f ? 1.f : value;
}

} // namespace parazit
