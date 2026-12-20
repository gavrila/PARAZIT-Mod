#pragma once

namespace parazit {

// Death scripts may select two different tracks. Use both or fall back together.
inline bool RestoreCorpsePose(int legs, int torso, int toggle, int count,
                              int& bodyLegs, int& bodyTorso) {
    legs &= ~toggle;
    torso &= ~toggle;
    if (legs < 0 || torso < 0 || legs >= count || torso >= count) {
        return false;
    }
    bodyLegs = legs;
    bodyTorso = torso;
    return true;
}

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
