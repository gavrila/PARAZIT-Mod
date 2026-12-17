#include "../src/game/parazit_bleeding_rules.h"
#include "../src/game/parazit_body_injury_rules.h"

#include <cstdio>
#include <cstdlib>

static void check(bool condition, const char* message) {
	if (!condition) {
		std::fprintf(stderr, "FAIL: %s\n", message);
		std::exit(1);
	}
}

int main() {
	using namespace parazit;

	check(BleedMinimumDamage(-1) == 1 && BleedMinimumDamage(101) == 100,
		"bleeding eligibility threshold is bounded");
	check(BleedDamage(0) == 1 && BleedDamage(30) == 10,
		"each server tick has bounded health loss");
	check(BleedInterval(0) == 1000 && BleedInterval(9000) == 5000,
		"bleed interval is bounded to one through five seconds");
	check(BleedDuration(0) == 1000 && BleedDuration(20000) == 15000,
		"bleed duration is bounded to one through fifteen seconds");
	check(BleedMaximumDuration(6000, 1000) == 6000 &&
		BleedMaximumDuration(6000, 40000) == 30000,
		"maximum duration cannot be shorter than one duration or exceed thirty seconds");

	check(BleedRefreshEndTime(2000, 1000, 7000, 6000, 12000) == 8000,
		"repeated qualifying hits refresh one active bleed without stacking damage");
	check(BleedRefreshEndTime(10000, 1000, 8000, 6000, 12000) == 13000,
		"repeated hits cannot extend one bleed beyond its per-life cap");

	check(BodyInjuryMinDamage(-1) == 1 && BodyInjuryMinDamage(101) == 100,
		"body-injury eligibility threshold is bounded");
	check(BodyInjuryDuration(0) == 1000 && BodyInjuryDuration(90000) == 30000,
		"body-injury duration is bounded");
	check(BodyInjuryMaximumDuration(10000, 5000) == 10000 &&
		BodyInjuryMaximumDuration(10000, 90000) == 60000,
		"body-injury maximum duration is bounded and not shorter than one duration");
	check(BodyInjurySeverityAfterHit(0, false) == 1 &&
		BodyInjurySeverityAfterHit(1, true) == 2 &&
		BodyInjurySeverityAfterHit(3, true) == 3,
		"injury severity increases to a fixed cap rather than stacking without limit");
	check(BodyInjuryRefreshEndTime(2000, 1000, 7000, 10000, 30000) == 12000 &&
		BodyInjuryRefreshEndTime(25000, 1000, 12000, 10000, 30000) == 31000,
		"repeated hits refresh injuries only to their per-life cap");
	check(LegInjurySpeedPercent(1, 15) == 85 &&
		LegInjurySpeedPercent(3, 15) == 55 &&
		LegInjurySpeedPercent(3, 100) == 40,
		"leg-mobility penalties are severity-scaled and bounded");
	check(ArmInjurySpreadPercent(1, 15) == 115 &&
		ArmInjurySpreadPercent(3, 15) == 145 &&
		ArmInjurySpreadPercent(3, 100) == 250,
		"arm-spread penalties are severity-scaled and bounded");
	return 0;
}
