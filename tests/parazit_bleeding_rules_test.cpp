#include "../src/bgame/parazit_display_name.h"
#include "../src/cgame/parazit_score_rows.h"
#include "../src/game/parazit_bleeding_rules.h"
#include "../src/game/parazit_last_stand_rules.h"
#include "../src/cgame/parazit_weapon_inspect_rules.h"
#include "../src/cgame/parazit_helmet_physics_rules.h"
#include "../src/game/parazit_sandbag_rules.h"
#include "../src/cgame/parazit_tracer_rules.h"
#include "../src/bgame/parazit_tactical_ping_rules.h"
#include "../src/game/parazit_body_injury_rules.h"
#include "../src/game/parazit_explosion_slowdown_rules.h"
#include "../src/game/parazit_shell_shock_rules.h"
#include "../src/game/parazit_dynamic_death_rules.h"
#include "../src/cgame/parazit_weapon_recoil_rules.h"
#include "../src/cgame/parazit_wound_effects_rules.h"
#include "../src/cgame/parazit_killfeed_rules.h"
#include "../src/cgame/parazit_suppression_rules.h"
#include "../src/bgame/parazit_artillery_warning_rules.h"
#include "../src/cgame/parazit_disguise_rules.h"
#include "../src/bgame/parazit_melee_rules.h"
#include "../src/bgame/parazit_sniper_breath_rules.h"
#include "../src/bgame/parazit_multiview_rules.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

static void check(bool condition, const char* message) {
	if (!condition) {
		std::fprintf(stderr, "FAIL: %s\n", message);
		std::exit(1);
	}
}

int main() {
	check(parazit::DisplayName("^1Red^2AB", 40, 6) == "^1Red^2AB ", "color codes do not count as name columns");
	check(parazit::DisplayName("AB^2C", 3) == "AB_", "no dangling color escape");
	check(parazit::DisplayName("^;a\"b\\c\n", 40) == "__a_b_c_", "name cannot inject a command");

	for (int players = 0; players <= 64; ++players) {
		for (int spectators = 0; spectators <= 64 - players; ++spectators) {
			for (int rows = 20; rows <= 33; ++rows) {
				int seen = 0;
				unsigned page = 0;
				do {
					const auto r = parazit::LiveScoreRows(players, spectators, rows, page++);
					check(r.first == seen && r.players + r.observers + (r.observers != 0) <= rows,
					      "score pages stay bounded and contiguous");
					check(r.players == (players > seen ? (players-seen < rows ? players-seen : rows) : 0),
					      "players precede spectators");
					seen += r.players + r.observers;
				} while (seen < players + spectators && page < 8);
				check(seen == players + spectators &&
				      parazit::LiveScoreRows(players, spectators, rows, page).first == 0,
				      "all scores shown once before wrap");
			}
		}
	}

	using namespace parazit;
	check(TacticalPingRecipient(true,true,true,true,false) &&
		!TacticalPingRecipient(true,true,true,false,false) &&
		!TacticalPingRecipient(true,true,true,true,true) &&
		!TacticalPingRecipient(true,false,true,true,false) &&
		!TacticalPingRecipient(true,true,false,true,false) &&
		!TacticalPingRecipient(false,true,true,true,false),
		"tactical ping recipients are live connected same-team players not ignoring the sender");
	check(TacticalPingVisible(true,5099,100) && !TacticalPingVisible(true,5100,100) &&
		!TacticalPingVisible(true,99,100) && !TacticalPingVisible(false,100,100) &&
		TacticalPingCoordinateValid(65536.) && !TacticalPingCoordinateValid(65537.),
		"tactical ping validates bounded coordinates and expires");
	check(TracerLengthValid(160.f) && !TracerLengthValid(0.f) && !TracerLengthValid(9000.f) &&
		TracerWidthValid(.8f) && !TracerWidthValid(-1.f) &&
		TracerTravelMs(450.f,4500.f) == 100 && !TracerTravelMs(450.f,0.f) &&
		!TracerTravelMs(450.f,.1f) && !TracerTravelMs(-1.f,4500.f),
		"tracer bounds prevent invalid dimensions, speed and excessive lifetime");
	check(SandbagCapacity(true,0,1,3) && !SandbagCapacity(false,0,0,0) &&
		!SandbagCapacity(true,1,0,0) && !SandbagCapacity(true,0,2,2) &&
		!SandbagCapacity(true,0,0,4), "sandbags have per-player, team, global and engine capacity limits");
	check(SandbagGround(true,false,1.f) && !SandbagGround(false,false,1.f) &&
		!SandbagGround(true,true,1.f) && !SandbagGround(true,false,.8f),
		"sandbags require clear flat world support");
	check(HelmetBounceSpin(100.f, false) > 54.f && HelmetBounceSpin(100.f, false) < 56.f &&
		HelmetBounceSpin(-100.f, false) < -54.f && HelmetBounceSpin(-100.f, false) > -56.f &&
		HelmetBounceSpin(5.f, false) == 0.f && HelmetBounceSpin(100.f, true) == 0.f,
		"helmet bounce damps angular velocity and stops spin on resting contact");

	check(WeaponInspectAmount(0, 0) == 0.f &&
		WeaponInspectAmount(450, 0) == 1.f &&
		WeaponInspectAmount(900, 0) == 1.f &&
		WeaponInspectAmount(1200, 0) == .5f &&
		WeaponInspectAmount(1500, 0) == 0.f &&
		WeaponInspectAmount(99, 100) == 0.f,
		"inspection pose smoothly returns to idle and handles rewound time");
	check(WeaponInspectContinue(true, 3, 3, 100, 100) &&
		!WeaponInspectContinue(false, 3, 3, 100, 100) &&
		!WeaponInspectContinue(true, 4, 3, 100, 100) &&
		!WeaponInspectContinue(true, 3, 3, 1600, 100),
		"inspection cancels for lost eligibility, weapon switch and timeout");

	check(LastStandCanTrigger(true, false, 25, 30, -175) &&
		LastStandCanTrigger(true, false, 25, 25, -175),
		"Last Stand permits one ordinary lethal hit");
	check(!LastStandCanTrigger(false, false, 25, 30, -175) &&
		!LastStandCanTrigger(true, true, 25, 30, -175) &&
		!LastStandCanTrigger(true, false, 1, 10, -175) &&
		!LastStandCanTrigger(true, false, 25, 24, -175) &&
		!LastStandCanTrigger(true, false, 5, 180, -175) &&
		!LastStandCanTrigger(true, false, 100, 191, -175),
		"Last Stand excludes disabled, repeated, already-critical, nonlethal and gibbing hits");
	check(LastStandDuration(0) == 1000 && LastStandDuration(50000) == 10000 &&
		LastStandActive(true, 1, 100, 100, 4000) &&
		LastStandActive(true, 1, 4099, 100, 4000) &&
		!LastStandActive(true, 1, 4100, 100, 4000) &&
		!LastStandActive(true, 1, 99, 100, 4000) &&
		!LastStandActive(true, 2, 100, 100, 4000) &&
		!LastStandActive(false, 1, 100, 100, 4000),
		"Last Stand movement penalty bounds, healing, disable and clock rewind");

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

	check(ExplosionSlowdownMinDamage(-1) == 1 && ExplosionSlowdownMinDamage(101) == 100,
		"explosion-slowdown eligibility threshold is bounded");
	check(ExplosionSlowdownDuration(0) == 1000 && ExplosionSlowdownDuration(90000) == 15000,
		"explosion-slowdown duration is bounded");
	check(ExplosionSlowdownMaximumDuration(4000, 1000) == 4000 &&
		ExplosionSlowdownMaximumDuration(4000, 90000) == 30000,
		"explosion-slowdown maximum duration is bounded and not shorter than one duration");
	check(ExplosionSlowdownSeverityAfterHit(0, false) == 1 &&
		ExplosionSlowdownSeverityAfterHit(1, true) == 2 &&
		ExplosionSlowdownSeverityAfterHit(3, true) == 3,
		"explosion-slowdown severity increases to a fixed cap");
	check(ExplosionSlowdownRefreshEndTime(2000, 1000, 7000, 4000, 12000) == 7000 &&
		ExplosionSlowdownRefreshEndTime(2500, 1000, 6000, 4000, 12000) == 6500 &&
		ExplosionSlowdownRefreshEndTime(10000, 1000, 12000, 4000, 12000) == 13000,
		"explosion-slowdown refreshes are bounded per hit and by their per-life cap");
	check(ExplosionSlowdownSpeedPercent(1, 20) == 80 &&
		ExplosionSlowdownSpeedPercent(3, 20) == 40 &&
		ExplosionSlowdownSpeedPercent(3, 100) == 40 &&
		ExplosionSlowdownSpeedPercent(3, -5) == 100,
		"explosion-mobility penalties are severity-scaled and bounded");

	check(ShellShockMinDamage(-1) == 1 && ShellShockMinDamage(101) == 100,
		"shell-shock eligibility threshold is bounded");
	check(ShellShockDuration(0) == 1000 && ShellShockDuration(90000) == 15000,
		"shell-shock duration is bounded");
	check(ShellShockMaximumDuration(3000, 1000) == 3000 &&
		ShellShockMaximumDuration(3000, 90000) == 30000,
		"shell-shock maximum duration is bounded and not shorter than one duration");
	check(ShellShockSeverityAfterHit(0, false) == 1 &&
		ShellShockSeverityAfterHit(1, true) == 2 &&
		ShellShockSeverityAfterHit(3, true) == 3,
		"shell-shock severity increases to a fixed cap");
	check(ShellShockRefreshEndTime(2000, 1000, 6000, 3000, 9000) == 6000 &&
		ShellShockRefreshEndTime(8000, 1000, 9000, 3000, 9000) == 10000 &&
		ShellShockRefreshEndTime(10000, 1000, 10000, 3000, 9000) == 10000,
		"shell-shock refreshes are bounded by hit and per-life cap");
	check(ShellShockIntensity(-1) == 0 && ShellShockIntensity(100) == 100 &&
		ShellShockIntensity(500) == 200,
		"shell-shock intensity is bounded");
	check(ShellShockRemaining(5000, 2000) == 3000 &&
		ShellShockRemaining(2000, 2000) == 0 &&
		ShellShockRemaining(1000, 2000) == 0,
		"shell-shock remaining time never reports expired state");

	check(WeaponRecoilScalePercent(-1) == 0 && WeaponRecoilScalePercent(100) == 100 &&
		WeaponRecoilScalePercent(300) == 200,
		"weapon recoil scale is bounded");
	check(WeaponRecoilRecoveryPercent(0) == 25 && WeaponRecoilRecoveryPercent(100) == 100 &&
		WeaponRecoilRecoveryPercent(300) == 200,
		"weapon recoil recovery is bounded");
	check(WeaponRecoilMaxAngle(0) == 4 && WeaponRecoilMaxAngle(12) == 12 &&
		WeaponRecoilMaxAngle(90) == 25,
		"weapon recoil maximum angle is bounded");
	check(WeaponRecoilScaledImpulse(30.f, 50) > 14.99f &&
		WeaponRecoilScaledImpulse(30.f, 50) < 15.01f &&
		WeaponRecoilScaledImpulse(30.f, 300) > 59.99f &&
		WeaponRecoilScaledImpulse(30.f, 300) < 60.01f,
		"weapon recoil impulse scales with a bounded percentage");
	check(WeaponRecoilAddVelocity(20.f, 30.f, 40.f) > 39.99f &&
		WeaponRecoilAddVelocity(-20.f, -30.f, 40.f) < -39.99f &&
		WeaponRecoilAddVelocity(5.f, 2.f, 40.f) > 6.99f &&
		WeaponRecoilAddVelocity(5.f, 2.f, 0.f) == 0.f,
		"weapon recoil velocity accumulation is bounded");
	check(WeaponRecoilCenterSpeed(2400.f, 0) > 599.99f &&
		WeaponRecoilCenterSpeed(2400.f, 250) > 4799.99f &&
		WeaponRecoilCenterSpeed(1.f, 25) >= 1.f,
		"weapon recoil spring center speed is bounded");

	check(WoundIntensityPercent(0) == 25 && WoundIntensityPercent(100) == 100 &&
		WoundIntensityPercent(900) == 200,
		"wound effect intensity is bounded");
	check(WoundMinInterval(0) == 40 && WoundMinInterval(80) == 80 &&
		WoundMinInterval(900) == 500,
		"wound effect throttle interval is bounded");
	check(WoundRegionForHit(0.f, 10.f, 40.f, true) == WOUND_REGION_HEAD &&
		WoundRegionForHit(8.f, 10.f, 40.f, false) == WOUND_REGION_LIMB &&
		WoundRegionForHit(20.f, 10.f, 40.f, false) == WOUND_REGION_TORSO &&
		WoundRegionForHit(38.f, 10.f, 40.f, false) == WOUND_REGION_HEAD &&
		WoundRegionForHit(20.f, 40.f, 40.f, false) == WOUND_REGION_TORSO,
		"wound region classification uses local hit height only");
	check(WoundSpurtBursts(WOUND_REGION_LIMB, 25) == 1 &&
		WoundSpurtBursts(WOUND_REGION_TORSO, 100) == 3 &&
		WoundSpurtBursts(WOUND_REGION_HEAD, 200) == 5 &&
		WoundSpurtBursts(WOUND_REGION_HEAD, 900) == 5,
		"wound spurt bursts are region-aware and bounded");
	check(WoundTrailsPerBurst(WOUND_REGION_TORSO, 25) == 2 &&
		WoundTrailsPerBurst(WOUND_REGION_HEAD, 200) == 3,
		"wound trails per burst are bounded");
	check(WoundSpurtDurationMs(WOUND_REGION_LIMB, 25) == 200 &&
		WoundSpurtDurationMs(WOUND_REGION_HEAD, 100) == 500 &&
		WoundSpurtDurationMs(WOUND_REGION_HEAD, 900) == 900,
		"wound spurt duration is bounded");
	check(WoundTrailSpeed(WOUND_REGION_LIMB, 25) == 60 &&
		WoundTrailSpeed(WOUND_REGION_TORSO, 100) == 110 &&
		WoundTrailSpeed(WOUND_REGION_HEAD, 900) == 200,
		"wound trail speed is bounded");
	check(WoundMistPuffs(WOUND_REGION_LIMB, 200) == 1 &&
		WoundMistPuffs(WOUND_REGION_TORSO, 100) == 1 &&
		WoundMistPuffs(WOUND_REGION_HEAD, 200) == 3,
		"wound mist puffs are region-aware and bounded");
	check(WoundThrottleAllows(100, 0, 80) &&
		!WoundThrottleAllows(100, 60, 80) &&
		WoundThrottleAllows(140, 60, 80) &&
		WoundThrottleAllows(10, 100, 80),
		"wound effect throttle rejects rapid repeats and handles reset clocks");

	check(DynamicDeathAnimationFor(false, false, false, false) == DYNAMIC_DEATH_ANIMATION_DEFAULT &&
		DynamicDeathAnimationFor(true, false, false, false) == DYNAMIC_DEATH_ANIMATION_PRONE &&
		DynamicDeathAnimationFor(false, true, false, false) == DYNAMIC_DEATH_ANIMATION_HEADSHOT &&
		DynamicDeathAnimationFor(false, false, true, false) == DYNAMIC_DEATH_ANIMATION_EXPLOSIVE &&
		DynamicDeathAnimationFor(false, false, false, true) == DYNAMIC_DEATH_ANIMATION_MELEE,
		"dynamic death animation selection maps each death context");
	check(DynamicDeathAnimationFor(true, true, true, true) == DYNAMIC_DEATH_ANIMATION_PRONE &&
		DynamicDeathAnimationFor(false, true, true, true) == DYNAMIC_DEATH_ANIMATION_HEADSHOT &&
		DynamicDeathAnimationFor(false, false, true, true) == DYNAMIC_DEATH_ANIMATION_EXPLOSIVE &&
		DynamicDeathAnimationFor(false, false, false, true) == DYNAMIC_DEATH_ANIMATION_MELEE,
		"dynamic death animation priority is prone, headshot, explosive, melee, default");
	{
		int legs = 1, torso = 2;
		check(RestoreCorpsePose(73 | 128, 62, 128, 74, legs, torso) &&
		      legs == 73 && torso == 62, "corpse keeps distinct scripted tracks without restart bits");
		check(!RestoreCorpsePose(-1, 0, 128, 74, legs, torso) &&
		      !RestoreCorpsePose(0, 74, 128, 74, legs, torso) &&
		      !RestoreCorpsePose(0, 0, 128, 0, legs, torso) &&
		      legs == 73 && torso == 62, "invalid or absent death pose leaves fallback intact");
	}
	check(std::strcmp(DynamicDeathAnimationName(DYNAMIC_DEATH_ANIMATION_DEFAULT), "death_machinegun_1") == 0 &&
		std::strcmp(DynamicDeathAnimationName(DYNAMIC_DEATH_ANIMATION_PRONE), "prone_die1") == 0 &&
		std::strcmp(DynamicDeathAnimationName(DYNAMIC_DEATH_ANIMATION_HEADSHOT), "death_rifle_head_2") == 0 &&
		std::strcmp(DynamicDeathAnimationName(DYNAMIC_DEATH_ANIMATION_EXPLOSIVE), "death_gut") == 0 &&
		std::strcmp(DynamicDeathAnimationName(DYNAMIC_DEATH_ANIMATION_MELEE), "death_machinegun_2") == 0 &&
		std::strcmp(DynamicDeathAnimationName(999), "death_machinegun_1") == 0,
		"dynamic death animation names use stock animations with a default fallback");
    check(KillFeedAnimationDuration(-1) == 80 && KillFeedAnimationDuration(10000) == 600,
        "kill-feed animation duration is clamped");
    const auto stock = PopupAppearance(100, 100, 1000, 500, false, 200);
    check(stock.alpha == 1.f && stock.offsetX == 0.f,
        "disabled and non-death popups retain stock position and opacity");
    const auto beginning = PopupAppearance(100, 100, 1000, 500, true, 200);
    const auto middle = PopupAppearance(200, 100, 1000, 500, true, 200);
    const auto done = PopupAppearance(300, 100, 1000, 500, true, 200);
    check(beginning.alpha == .25f && beginning.offsetX == 12.f &&
        middle.alpha > beginning.alpha && middle.alpha < 1.f &&
        middle.offsetX > 0.f && middle.offsetX < beginning.offsetX &&
        done.alpha == 1.f && done.offsetX == 0.f,
        "death popup eases in without altering lifetime");
    const auto fade = PopupAppearance(1350, 100, 1000, 500, true, 200);
    const auto stockFade = PopupAppearance(1350, 100, 1000, 500, false, 200);
    check(fade.alpha == .5f && fade.offsetX == 4.f &&
        stockFade.alpha == .5f && stockFade.offsetX == 0.f,
        "exit slide respects configured fade and disabled position");
    check(PopupAppearance(1600, 100, 1000, 500, true, 200).alpha == 0.f &&
        PopupAppearance(1101, 100, 1000, 0, true, 200).alpha == 0.f &&
        PopupAppearance(100, 100, 0, 0, true, 200).alpha == 1.f,
        "normal expiry and zero fade cannot yield invalid opacity");
    const auto rewound = PopupAppearance(0, 200, 1000, 500, true, 200);
    check(rewound.alpha == 1.f && rewound.offsetX == 0.f,
        "rewound popup timestamp does not animate");
    const auto fast = PopupAppearance(60, 0, 50, 500, true, 600);
    check(fast.alpha > 0.f && fast.alpha <= 1.f && fast.offsetX < 8.f,
        "short configured hold bounds entrance animation");
    check(SuppressionImpactStrength(-1.f) == 0.f &&
        SuppressionImpactStrength(160.f * 160.f) == 0.f &&
        SuppressionImpactStrength(0.f) > SuppressionImpactStrength(120.f * 120.f) &&
        SuppressionImpactStrength(120.f * 120.f) > 0.f,
        "suppression only responds to bounded nearby impact distances");
    check(SuppressionLevel(100, 100, 1.f) == 1.f &&
        SuppressionLevel(500, 100, 1.f) == .5f &&
        SuppressionLevel(900, 100, 1.f) == 0.f &&
        SuppressionLevel(99, 100, 1.f) == 0.f &&
        SuppressionLevel(100, 100, 5.f) == 1.f,
        "suppression decays, expires, clamps and handles rewound clocks");
    check(SuppressionCanRefresh(100, 100, 0.f) &&
        !SuppressionCanRefresh(199, 100, 1.f) &&
        SuppressionCanRefresh(200, 100, 1.f) &&
        SuppressionCanRefresh(99, 100, 1.f) &&
        SuppressionAfterImpact(.7f, .5f) == 1.f,
        "suppression rate limits bursts and caps intensity");
    check(ArtilleryWarningRefreshDue(1, 0) && !ArtilleryWarningRefreshDue(1999, 1000) &&
        ArtilleryWarningRefreshDue(2000, 1000) && ArtilleryWarningRefreshDue(10, 1000),
        "friendly artillery hint sends immediately on entry and refreshes once per second");
    check(ArtilleryWarningVisible(true, 0, 0) && ArtilleryWarningVisible(true, 3499, 1000) &&
        !ArtilleryWarningVisible(true, 3500, 1000) && !ArtilleryWarningVisible(false, 1000, 1000) &&
        !ArtilleryWarningVisible(true, 999, 1000),
        "friendly artillery hint expires, clears and handles rewind");
    {
        const float nearAxis[3] = {10.f, 0.f, 0.f};
        const float nearAllies[3] = {1990.f, 10.f, 0.f};
        const float farAway[3] = {700.f, 0.f, 0.f};
        const float origin[3] = {0.f, 0.f, 0.f};
        const ArtilleryThreat threats[2] = {{{0.f, 0.f, 0.f}, 1}, {{2000.f, 0.f, 0.f}, 2}};
        const float radiusSq = 650.f * 650.f;
        check(ArtilleryThreatNear(threats, 2, nearAxis, 1, radiusSq) &&
              ArtilleryThreatNear(threats, 2, nearAllies, 2, radiusSq) &&
              !ArtilleryThreatNear(threats, 2, nearAxis, 2, radiusSq) &&
              !ArtilleryThreatNear(threats, 1, nearAllies, 2, radiusSq) &&
              !ArtilleryThreatNear(threats, 2, farAway, 1, radiusSq) &&
              !ArtilleryThreatNear(nullptr, 2, origin, 1, radiusSq) &&
              !ArtilleryThreatNear(threats, 2, origin, 1, -1.f),
              "cached artillery threats match team, radius and invalid input guards");
    }
    check(DisguiseStatus(true, true, true, false, false, 100, 0) == DisguiseCue::Active &&
        DisguiseStatus(true, true, false, false, true, 1899, 100) == DisguiseCue::Lost &&
        DisguiseStatus(true, true, false, false, true, 1900, 100) == DisguiseCue::None &&
        DisguiseStatus(true, true, false, false, true, 99, 100) == DisguiseCue::None &&
        DisguiseStatus(false, true, true, false, true, 100, 100) == DisguiseCue::None &&
        DisguiseStatus(true, false, true, false, true, 100, 100) == DisguiseCue::None &&
        DisguiseStatus(true, true, true, true, true, 100, 100) == DisguiseCue::None,
        "disguise status is own-only, opt-in, expires and preserves objective priority");
    check(MeleeReady(false, 0, 0) && !MeleeReady(true, 799, 0) &&
        MeleeReady(true, 800, 0) && MeleeReady(true, 0, 100),
        "melee cooldown includes misses, resets and accepts a rewound clock");
    check(MeleeSwingAmount(100, 100) == 0.f &&
        MeleeSwingAmount(244, 100) > .99f &&
        MeleeSwingAmount(440, 100) < .1f &&
        MeleeSwingAmount(460, 100) == 0.f &&
        MeleeSwingAmount(99, 100) == 0.f,
        "melee cosmetic swing peaks, expires and rejects rewound time");
    check(MeleeWeaponLock < MeleeCooldown && MeleeSwingDuration < MeleeWeaponLock,
        "melee gameplay and cosmetic timing remain bounded");
    check(BreathRecoveryMultiplier(false, 20000) == 1.f &&
        BreathRecoveryMultiplier(true, 49) == 1.f &&
        BreathRecoveryMultiplier(true, 50) == 2.f,
        "sniper breath is opt-in and requires available stamina");
    check(BreathRemaining(20000, 1000) == 15000 &&
        BreathRemaining(15000, 1000) == BreathRemaining(20000, 2000) &&
        BreathRemaining(50, 20) == 0 &&
        BreathRemaining(0, 100) == 0 && BreathRemaining(100, -1) == 100,
        "sniper breath stamina cost is time-based, bounded and cannot underflow");
    for (unsigned count = 0; count <= 8; ++count) {
        const unsigned available = (1u << count) - 1;
        for (unsigned humans = 0; humans <= available; ++humans) {
            unsigned seen = 0;
            for (unsigned turn = 0; turn < 8; ++turn) {
                unsigned selected = MultiViewSelection(available & 0x55, available & 0xaa, humans, turn);
                const int real = MultiViewCountMask(humans);
                check(!(selected & ~available) && MultiViewCountMask(selected) == int(count < 4 ? count : 4) &&
                    MultiViewCountMask(selected & humans) == (real < 4 ? real : 4), "human priority before bots");
                seen |= selected;
            }
            check((seen & humans) == humans, "all humans rotate through the four windows");
        }
    }
    int previous[4] = {1, 2, 3, 4};
    const int targets[4] = {0, 1, 2, 3};
    MultiViewOrder(previous, targets, 4, true);
    for (int i = 0; i < 4; ++i) check(previous[i] == (i+1)%4+1, "all windows advance");
    MultiViewOrder(previous, targets, 4, false);
    check(previous[0] == 2 && previous[3] == 1, "stable camera order between turns");
    check(MultiViewSlotAllowed(31, 64) && !MultiViewSlotAllowed(32, 64) &&
        !MultiViewSlotAllowed(-1, 64) && !MultiViewSlotAllowed(8, 8) &&
        MultiViewBit(31) == 0x80000000u && MultiViewBit(32) == 0u &&
        MultiViewBit(-1) == 0u, "MultiView slots and mask are bounded");
    check(MultiViewAccess(true, true, true, true, true) &&
        !MultiViewAccess(false, true, true, true, true) &&
        !MultiViewAccess(true, false, true, true, true) &&
        !MultiViewAccess(true, true, false, true, true) &&
        !MultiViewAccess(true, true, true, false, true) &&
        !MultiViewAccess(true, true, true, true, false),
        "MultiView requires free authorized spectator and permission for both teams");
    check(MultiViewExplicitSpectatorSwitch(true, false, false, false) &&
          !MultiViewExplicitSpectatorSwitch(false, false, false, false) &&
          !MultiViewExplicitSpectatorSwitch(true, true, false, false) &&
          !MultiViewExplicitSpectatorSwitch(true, false, true, false) &&
          !MultiViewExplicitSpectatorSwitch(true, false, false, true),
          "only explicit human activation outside intermission requests spectator team change");
    check(MultiViewCapacity(3, 31, true) && !MultiViewCapacity(4, 31, true) &&
        !MultiViewCapacity(3, 32, true) && !MultiViewCapacity(0, 0, false) &&
        !MultiViewCapacity(-1, 0, true), "MultiView has per-viewer and global portal caps");
    // Separate eligible-team masks are generated by the authoritative server
    // filter. Select fresh slots, preserve valid views and refill lost slots.
    const unsigned int axis = MultiViewBit(0) | MultiViewBit(1) | MultiViewBit(31);
    const unsigned int allies = MultiViewBit(2) | MultiViewBit(3);
    check(MultiViewAutoNextSlot(0, axis, allies) == 0 &&
          MultiViewAutoNextSlot(MultiViewBit(0), axis, allies) == 2 &&
          MultiViewAutoNextSlot(MultiViewBit(0) | MultiViewBit(2), axis, allies) == 1 &&
          MultiViewAutoNextSlot(MultiViewBit(0) | MultiViewBit(1) | MultiViewBit(2), axis, allies) == 3,
          "automatic MultiView selects four distinct slots across both teams");
    check(MultiViewAutoNextSlot(MultiViewBit(0) | MultiViewBit(2) | MultiViewBit(3),
          axis & ~MultiViewBit(1), allies) == 31,
          "automatic MultiView fills a vacancy with a remaining authorized player");
    const unsigned int fourAxis = 0x0fu, twoAllies = 0x30u;
    check(MultiViewAutoDropSlot(fourAxis, fourAxis, twoAllies) == 3 &&
          MultiViewAutoDropSlot(0x17u, fourAxis, twoAllies) == 2 &&
          MultiViewAutoDropSlot(0x33u, fourAxis, twoAllies) == -1 &&
          MultiViewAutoDropSlot(fourAxis, fourAxis, 0) == -1 &&
          MultiViewAutoDropSlot(0x07u, fourAxis, twoAllies) == -1,
          "automatic MultiView rebalances only a full surplus when another team is available");
    check(MultiViewAutoNextSlot(axis | allies, axis, allies) == -1 &&
          MultiViewAutoNextSlot(0, 0, 0) == -1 &&
          MultiViewAutoNextSlot(0, 0, allies) == 2,
          "automatic MultiView handles empty servers, exhausted slots and one team");
	return 0;
}
