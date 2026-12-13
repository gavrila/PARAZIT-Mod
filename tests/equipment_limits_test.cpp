#include <game/parazit_equipment_rules.h>

static_assert(!ParazitHasOptionalEntityCapacity(0), "No free slots");
static_assert(!ParazitHasOptionalEntityCapacity(8), "Preserve the reserve");
static_assert(ParazitHasOptionalEntityCapacity(9), "Allow one optional spawn");
static_assert(ParazitAlarmRadius(-1) == 48 && ParazitAlarmRadius(999) == 160 &&
              ParazitAlarmRadius(96) == 96, "Clamp activation distance");
static_assert(ParazitAlarmLifetime(-1) == 5 && ParazitAlarmLifetime(999) == 120 &&
              ParazitAlarmLifetime(30) == 30, "Clamp lifetime");

int main() {}
