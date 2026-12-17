#include "../src/game/parazit_bleeding_rules.h"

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
	return 0;
}
