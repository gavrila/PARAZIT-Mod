#pragma once

namespace parazit {

inline int BodyInjuryMinDamage(int value) {
	return value < 1 ? 1 : value > 100 ? 100 : value;
}

inline int BodyInjuryDuration(int value) {
	return value < 1000 ? 1000 : value > 30000 ? 30000 : value;
}

inline int BodyInjuryMaximumDuration(int duration, int value) {
	const int bounded = value < 1000 ? 1000 : value > 60000 ? 60000 : value;
	return bounded < duration ? duration : bounded;
}

inline int BodyInjurySeverityAfterHit(int current, bool active) {
	const int severity = current < 0 ? 0 : current > 3 ? 3 : current;
	return !active || severity == 0 ? 1 : severity < 3 ? severity + 1 : 3;
}

inline int BodyInjuryRefreshEndTime(int now, int startTime, int currentEndTime,
	int duration, int maximumDuration) {
	const int maximumEndTime = startTime + maximumDuration;
	const int proposedEndTime = now + duration;
	const int refreshedEndTime = currentEndTime > proposedEndTime
		? currentEndTime : proposedEndTime;
	return refreshedEndTime < maximumEndTime ? refreshedEndTime : maximumEndTime;
}

inline int LegInjurySpeedPercent(int severity, int penaltyPerSeverity) {
	const int boundedSeverity = severity < 0 ? 0 : severity > 3 ? 3 : severity;
	const int boundedPenalty = penaltyPerSeverity < 0 ? 0 :
		penaltyPerSeverity > 20 ? 20 : penaltyPerSeverity;
	const int penalty = boundedSeverity * boundedPenalty;
	return penalty > 60 ? 40 : 100 - penalty;
}

inline int ArmInjurySpreadPercent(int severity, int penaltyPerSeverity) {
	const int boundedSeverity = severity < 0 ? 0 : severity > 3 ? 3 : severity;
	const int boundedPenalty = penaltyPerSeverity < 0 ? 0 :
		penaltyPerSeverity > 50 ? 50 : penaltyPerSeverity;
	const int spread = 100 + boundedSeverity * boundedPenalty;
	return spread > 250 ? 250 : spread;
}

} // namespace parazit
