#include <game/parazit_equipment_rules.h>

static_assert(!ParazitHasOptionalEntityCapacity(0), "No free slots");
static_assert(!ParazitHasOptionalEntityCapacity(8), "Preserve the reserve");
static_assert(ParazitHasOptionalEntityCapacity(9), "Allow one optional spawn");
int main() {}
