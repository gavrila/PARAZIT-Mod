#ifndef PARAZIT_COMBAT_REWARDS_H
#define PARAZIT_COMBAT_REWARDS_H

#include <climits>

inline bool ParazitConsumeRevengeTarget(int& target, int victimSlot) {
	if (target < 0 || target != victimSlot) return false;
	target = -1;
	return true;
}

struct parazitBountyUpdate_t {
	bool claimed;
	int claimedStreak;
	bool promoted;
};

inline int ParazitClampCombatSetting(int value, int minimum, int maximum) {
	return value < minimum ? minimum : value > maximum ? maximum : value;
}

inline parazitBountyUpdate_t ParazitUpdateBounty(int& target, int& highestStreak,
		int attacker, int victim, int attackerStreak, int minimumStreak) {
	parazitBountyUpdate_t result = { false, 0, false };
	if (target == victim) {
		result.claimed = true;
		result.claimedStreak = highestStreak;
		target = -1;
		highestStreak = 0;
	}
	if (attackerStreak >= minimumStreak && attackerStreak > highestStreak) {
		target = attacker;
		highestStreak = attackerStreak;
		result.promoted = true;
	}
	return result;
}

inline bool ParazitRecordNemesisKill(unsigned short& count, int threshold) {
	if (count < USHRT_MAX) ++count;
	return count == threshold;
}

inline int ParazitSelectMVP(const int* scores, const bool* eligible, int count) {
	int winner = -1;
	int bestScore = 0;
	for (int slot = 0; slot < count; ++slot) {
		if (eligible[slot] && scores[slot] > bestScore) {
			winner = slot;
			bestScore = scores[slot];
		}
	}
	return winner;
}

#endif
