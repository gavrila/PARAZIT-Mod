#include "../src/game/parazit_combat_rewards.h"
#include "../src/game/parazit_best_kill_rules.h"
#include "../src/cgame/parazit_objective_rules.h"
#include "../src/game/parazit_projectile_rules.h"
#include "../src/bgame/round_awards.h"
#include <cstdio>
#include <cstdlib>

static void check(bool condition, const char* message) {
	if (!condition) {
		std::fprintf(stderr, "FAIL: %s\n", message);
		std::exit(1);
	}
}

int main() {
	roundAwardDisplay_t awards[PARAZIT_ROUND_AWARDS];
	const char valid[] = ";Player ^7(2); 1 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ";
	check(ParseRoundAwards(valid, awards) && awards[0].team == 1 && awards[1].team == 0,
	      "the combat page accepts valid winners and empty rows");
	check(!ParseRoundAwards(";Player; 1 ", awards) && !awards[0].name[0],
	      "an incomplete awards message is rejected and clears stale rows");
	check(ParazitGrenadeKickCooldown(-1) == 0 &&
	      ParazitGrenadeKickCooldown(500) == 500 &&
	      ParazitGrenadeKickCooldown(5001) == 5000,
	      "grenade kick cooldown stays within its documented range");
	int revengeTarget = 7;
	check(!ParazitConsumeRevengeTarget(revengeTarget, 5) && revengeTarget == 7,
	      "an unrelated kill preserves the revenge target");
	check(ParazitConsumeRevengeTarget(revengeTarget, 7) && revengeTarget == -1,
	      "a revenge kill consumes the target");
	check(!ParazitConsumeRevengeTarget(revengeTarget, 7),
	      "a consumed revenge target cannot be rewarded again");

	check(!ParazitCanKickDynamite(1) && !ParazitCanKickDynamite(3),
	      "armed dynamite stays fixed as an objective");
	check(ParazitCanKickDynamite(5) && ParazitCanKickDynamite(6),
	      "only loose unarmed dynamite can be kicked");

	int target = -1;
	int highestStreak = 0;
	auto update = ParazitUpdateBounty(target, highestStreak, 2, 1, 5, 5);
	check(update.promoted && !update.claimed && target == 2 && highestStreak == 5,
	      "a player reaches the configurable bounty threshold");
	update = ParazitUpdateBounty(target, highestStreak, 3, 2, 2, 5);
	check(update.claimed && update.claimedStreak == 5 && !update.promoted && target == -1,
	      "an eligible opponent claims and clears the bounty");
	update = ParazitUpdateBounty(target, highestStreak, 3, 2, 7, 5);
	check(!update.claimed && update.promoted && target == 3 && highestStreak == 7,
	      "a new qualifying streak can become the next bounty");

	unsigned short nemesisKills = 0;
	check(!ParazitRecordNemesisKill(nemesisKills, 3) && nemesisKills == 1,
	      "nemesis progress remains below threshold");
	check(!ParazitRecordNemesisKill(nemesisKills, 3) && nemesisKills == 2,
	      "nemesis progress increments exactly once per eligible kill");
	check(ParazitRecordNemesisKill(nemesisKills, 3) && nemesisKills == 3,
	      "nemesis announcement triggers at the configured threshold");
	check(!ParazitRecordNemesisKill(nemesisKills, 3),
	      "nemesis announcement does not repeat after its threshold");

	const int scores[] = { 12, 12, 40, 100 };
	const bool eligible[] = { true, true, false, false };
	check(ParazitSelectMVP(scores, eligible, 4) == 0,
	      "MVP selection excludes ineligible players and resolves ties deterministically");
	const bool noneEligible[] = { false, false, false, false };
	check(ParazitSelectMVP(scores, noneEligible, 4) == -1,
	      "MVP is not awarded when no eligible human has points");

	check(ParazitClampCombatSetting(-1, 0, 100) == 0 &&
	      ParazitClampCombatSetting(150, 0, 100) == 100,
	      "reward settings remain within their documented ranges");
    check(ParazitBestKillDistance(1000.f) == 25 &&
          ParazitBestKillDistance(-1.f) == 0 &&
          ParazitBestKillDistance(10000000.f) == 2000, "bounded game-distance conversion");
    check(ParazitBestKillScore(1, 25, true) == 25 &&
          ParazitBestKillScore(2, 25, true) == 100 &&
          ParazitBestKillScore(2, 25, false) == 0 &&
          ParazitBestKillScore(3, 25, true) == 125 &&
          ParazitBestKillScore(4, 25, true) == 0, "configurable score");
    check(!ParazitBestKillEligibleTime(10999, 1000, 0) &&
          ParazitBestKillEligibleTime(11000, 1000, 0) &&
          !ParazitBestKillEligibleTime(30999, 1000, 1000) &&
          ParazitBestKillEligibleTime(31000, 1000, 1000) &&
          !ParazitBestKillEligibleTime(1000, 2000, 0), "spawn and pair cooldown boundaries");
    check(ParseRoundAwards(";; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;; 0 ;Player ^7[Thompson 25m HS @1:02]; 2 ;; 0 ;; 0 ;; 0 ;; 0 ", awards)
          && awards[7].team == 2, "highlight uses the existing performance row");
    check(ParazitObjectiveCount("8", 8) == 8 && ParazitObjectiveCount("0", 8) == 0 &&
          ParazitObjectiveCount("9", 8) == 0 && ParazitObjectiveCount("1junk", 8) == 0 &&
          ParazitObjectiveCount("", 8) == 0 && ParazitObjectiveCount(nullptr, 8) == 0,
          "objective counts are strict and bounded");
    check(ParazitParseObjectiveState("0") == ParazitObjectiveState::Open &&
          ParazitParseObjectiveState("1") == ParazitObjectiveState::Complete &&
          ParazitParseObjectiveState("2") == ParazitObjectiveState::Failed &&
          ParazitParseObjectiveState("") == ParazitObjectiveState::Unknown &&
          ParazitParseObjectiveState("1x") == ParazitObjectiveState::Unknown &&
          ParazitObjectiveSymbol(ParazitObjectiveState::Unknown) == '?',
          "map script states do not guess missing values");
    return 0;
}
