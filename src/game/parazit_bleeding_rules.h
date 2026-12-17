#pragma once

namespace parazit {

inline int BleedMinimumDamage(int value) {
	return value < 1 ? 1 : value > 100 ? 100 : value;
}

inline int BleedDamage(int value) {
	return value < 1 ? 1 : value > 10 ? 10 : value;
}

inline int BleedInterval(int value) {
	return value < 1000 ? 1000 : value > 5000 ? 5000 : value;
}

inline int BleedDuration(int value) {
	return value < 1000 ? 1000 : value > 15000 ? 15000 : value;
}

inline int BleedMaximumDuration(int duration, int value) {
	const int bounded = value < 1000 ? 1000 : value > 30000 ? 30000 : value;
	return bounded < duration ? duration : bounded;
}

inline int BleedRefreshEndTime(int now, int startTime, int currentEndTime,
	int duration, int maximumDuration) {
	const int maximumEndTime = startTime + maximumDuration;
	const int proposedEndTime = now + duration;
	const int refreshedEndTime = currentEndTime > proposedEndTime
		? currentEndTime : proposedEndTime;
	return refreshedEndTime < maximumEndTime ? refreshedEndTime : maximumEndTime;
}

} // namespace parazit
