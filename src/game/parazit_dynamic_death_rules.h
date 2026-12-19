#pragma once

namespace parazit {

enum DynamicDeathAnimation {
	DYNAMIC_DEATH_ANIMATION_DEFAULT = 0,
	DYNAMIC_DEATH_ANIMATION_PRONE,
	DYNAMIC_DEATH_ANIMATION_HEADSHOT,
	DYNAMIC_DEATH_ANIMATION_EXPLOSIVE,
	DYNAMIC_DEATH_ANIMATION_MELEE
};

inline int DynamicDeathAnimationFor(bool prone, bool headshot, bool explosive, bool melee) {
	if (prone) {
		return DYNAMIC_DEATH_ANIMATION_PRONE;
	}
	if (headshot) {
		return DYNAMIC_DEATH_ANIMATION_HEADSHOT;
	}
	if (explosive) {
		return DYNAMIC_DEATH_ANIMATION_EXPLOSIVE;
	}
	if (melee) {
		return DYNAMIC_DEATH_ANIMATION_MELEE;
	}
	return DYNAMIC_DEATH_ANIMATION_DEFAULT;
}

inline const char* DynamicDeathAnimationName(int animation) {
	switch (animation) {
	case DYNAMIC_DEATH_ANIMATION_PRONE:
		return "prone_die1";
	case DYNAMIC_DEATH_ANIMATION_HEADSHOT:
		return "death_rifle_head_2";
	case DYNAMIC_DEATH_ANIMATION_EXPLOSIVE:
		return "death_gut";
	case DYNAMIC_DEATH_ANIMATION_MELEE:
		return "death_machinegun_2";
	case DYNAMIC_DEATH_ANIMATION_DEFAULT:
	default:
		return "death_machinegun_1";
	}
}

} // namespace parazit
