#pragma once

namespace parazit {

inline int ShellShockMinDamage(int value) {
	return value < 1 ? 1 : value > 100 ? 100 : value;
}

inline int ShellShockDuration(int value) {
	return value < 1000 ? 1000 : value > 15000 ? 15000 : value;
}

inline int ShellShockMaximumDuration(int duration, int value) {
	const int bounded = value < 1000 ? 1000 : value > 30000 ? 30000 : value;
	return bounded < duration ? duration : bounded;
}

inline int ShellShockSeverityAfterHit(int current, bool active) {
	const int severity = current < 0 ? 0 : current > 3 ? 3 : current;
	return !active || severity == 0 ? 1 : severity < 3 ? severity + 1 : 3;
}

inline int ShellShockRefreshEndTime(int now, int startTime, int currentEndTime,
	int duration, int maximumDuration) {
	const int maximumEndTime = startTime + maximumDuration;
	const int proposedEndTime = now + duration;
	const int refreshedEndTime = currentEndTime > proposedEndTime
		? currentEndTime : proposedEndTime;
	return refreshedEndTime < maximumEndTime ? refreshedEndTime : maximumEndTime;
}

inline int ShellShockIntensity(int value) {
	return value < 0 ? 0 : value > 200 ? 200 : value;
}

inline int ShellShockRemaining(int endTime, int now) {
	return endTime <= now ? 0 : endTime - now;
}

} // namespace parazit
