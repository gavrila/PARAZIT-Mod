#pragma once

namespace parazit {

enum WoundRegion {
	WOUND_REGION_TORSO = 0,
	WOUND_REGION_HEAD = 1,
	WOUND_REGION_LIMB = 2
};

inline int WoundIntensityPercent(int value) {
	return value < 25 ? 25 : value > 200 ? 200 : value;
}

inline int WoundMinInterval(int value) {
	return value < 40 ? 40 : value > 500 ? 500 : value;
}

inline int WoundRegionForHit(float impactHeight, float bodyHeight,
	float headHeight, bool headshot) {
	if (headshot) {
		return WOUND_REGION_HEAD;
	}
	if (headHeight <= bodyHeight) {
		return WOUND_REGION_TORSO;
	}
	if (impactHeight < bodyHeight + 4.f) {
		return WOUND_REGION_LIMB;
	}
	if (impactHeight > headHeight - 6.f) {
		return WOUND_REGION_HEAD;
	}
	return WOUND_REGION_TORSO;
}

inline int WoundSpurtBursts(int region, int intensityPercent) {
	const int intensity = WoundIntensityPercent(intensityPercent);
	const int base = region == WOUND_REGION_HEAD ? 3
		: region == WOUND_REGION_LIMB ? 1 : 2;
	const int value = base + (intensity >= 150 ? 2 : intensity >= 75 ? 1 : 0);
	return value > 5 ? 5 : value;
}

inline int WoundTrailsPerBurst(int region, int intensityPercent) {
	const int intensity = WoundIntensityPercent(intensityPercent);
	const int value = (region == WOUND_REGION_HEAD ? 2 : 2) +
		(intensity >= 150 ? 1 : 0);
	return value > 3 ? 3 : value;
}

inline int WoundSpurtDurationMs(int region, int intensityPercent) {
	const int intensity = WoundIntensityPercent(intensityPercent);
	const int base = region == WOUND_REGION_HEAD ? 500
		: region == WOUND_REGION_LIMB ? 280 : 380;
	const int value = (base * intensity) / 100;
	return value < 200 ? 200 : value > 900 ? 900 : value;
}

inline int WoundTrailSpeed(int region, int intensityPercent) {
	const int intensity = WoundIntensityPercent(intensityPercent);
	const int base = region == WOUND_REGION_HEAD ? 140
		: region == WOUND_REGION_LIMB ? 90 : 110;
	const int value = (base * intensity) / 100;
	return value < 60 ? 60 : value > 200 ? 200 : value;
}

inline int WoundMistPuffs(int region, int intensityPercent) {
	const int intensity = WoundIntensityPercent(intensityPercent);
	const int base = region == WOUND_REGION_HEAD ? 2
		: region == WOUND_REGION_LIMB ? 0 : 1;
	const int value = base + (intensity >= 150 ? 1 : 0);
	return value > 3 ? 3 : value;
}

inline bool WoundThrottleAllows(int now, int lastTime, int intervalMs) {
	const int interval = WoundMinInterval(intervalMs);
	return lastTime <= 0 || now < lastTime || now - lastTime >= interval;
}

} // namespace parazit
