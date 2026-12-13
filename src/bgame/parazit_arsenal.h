#pragma once

#include <bgame/bg_public.h>

// Stable mod IDs. These values never index engine ammo or ownership arrays.
enum class ArsenalWeapon : unsigned char {
	None = 0,
	Bar = 1,
	Bazooka = 2,
	Enfield = 3,
	Dp27 = 4,
	Carbine = 5,
	Mp38 = 6,
	Mp41 = 7,
	Panzerschreck = 8,
	Beretta = 9
};

enum class ArsenalFamily { Rifle, Automatic, Scoped, Launcher };

inline constexpr char parazitArsenalConfigKey[] = "ar";

struct ArsenalDefinition {
	ArsenalWeapon id;
	team_t team;
	int playerClass;
	ArsenalFamily family;
	const char *displayName;
	const char *assetStem;
};

inline constexpr ArsenalDefinition parazitArsenal[] = {
	{ArsenalWeapon::Bar, TEAM_ALLIES, PC_SOLDIER, ArsenalFamily::Automatic, "M1918A2 BAR", "bar_m1918a2"},
	{ArsenalWeapon::Bazooka, TEAM_ALLIES, PC_SOLDIER, ArsenalFamily::Launcher, "M1 Bazooka", "bazooka_m1"},
	{ArsenalWeapon::Enfield, TEAM_ALLIES, PC_COVERTOPS, ArsenalFamily::Scoped, "Lee-Enfield No.4 (T)", "enfield_no4t"},
	{ArsenalWeapon::Dp27, TEAM_ALLIES, PC_SOLDIER, ArsenalFamily::Automatic, "DP-27", "dp27"},
	{ArsenalWeapon::Carbine, TEAM_ALLIES, PC_ENGINEER, ArsenalFamily::Rifle, "M1 Carbine", "m1_carbine"},
	{ArsenalWeapon::Mp38, TEAM_AXIS, PC_MEDIC, ArsenalFamily::Automatic, "MP38", "mp38"},
	{ArsenalWeapon::Mp41, TEAM_AXIS, PC_FIELDOPS, ArsenalFamily::Automatic, "MP41", "mp41"},
	{ArsenalWeapon::Panzerschreck, TEAM_AXIS, PC_SOLDIER, ArsenalFamily::Launcher, "Panzerschreck", "panzerschreck"},
	{ArsenalWeapon::Beretta, TEAM_AXIS, PC_ENGINEER, ArsenalFamily::Automatic, "Beretta M38A", "beretta_m38a"},
};

inline constexpr int parazitArsenalCount = sizeof(parazitArsenal) / sizeof(parazitArsenal[0]);

constexpr const ArsenalDefinition *BG_ArsenalDefinition(int id) {
	return id >= 1 && id <= parazitArsenalCount ? &parazitArsenal[id - 1] : nullptr;
}

constexpr bool BG_ArsenalAvailable(ArsenalWeapon id, team_t team, int playerClass) {
	const auto *definition = BG_ArsenalDefinition(static_cast<int>(id));
	return definition && definition->team == team && definition->playerClass == playerClass;
}

constexpr ArsenalWeapon BG_ParseArsenalWeapon(const char *text, team_t team, int playerClass) {
	if (!text || text[0] < '1' || text[0] > '9' || text[1]) return ArsenalWeapon::None;

	const auto id = static_cast<ArsenalWeapon>(text[0] - '0');
	return BG_ArsenalAvailable(id, team, playerClass) ? id : ArsenalWeapon::None;
}

// Shared wire slots identify weapon families. Unknown or unimplemented IDs have no carrier.
constexpr weapon_t BG_ArsenalCarrier(int id) {
	const auto *definition = BG_ArsenalDefinition(id);
	if (!definition) return WP_NONE;
	if (definition->family == ArsenalFamily::Automatic) return WP_PARAZIT_AUTOMATIC;
	if (definition->id == ArsenalWeapon::Enfield) return WP_PARAZIT_SCOPED;
	if (definition->family == ArsenalFamily::Launcher) return WP_PARAZIT_LAUNCHER;
	return definition->id == ArsenalWeapon::Carbine ? WP_PARAZIT_RIFLE : WP_NONE;
}

constexpr bool BG_IsArsenalCarrier(int weapon) {
	return weapon == WP_PARAZIT_RIFLE || weapon == WP_PARAZIT_AUTOMATIC ||
	       weapon == WP_PARAZIT_SCOPED || weapon == WP_PARAZIT_LAUNCHER;
}

constexpr bool BG_ArsenalNeedsVariantSelection(int weapon) {
	return BG_IsArsenalCarrier(weapon) && weapon != WP_PARAZIT_RIFLE;
}

inline bool BG_IsArsenalScopeActive(const playerState_t &ps) {
	return ps.weapon == WP_PARAZIT_SCOPED && ps.stats[STAT_PARAZIT_SCOPE] &&
	       ps.stats[STAT_PARAZIT_ARSENAL] == static_cast<int>(ArsenalWeapon::Enfield);
}

struct ArsenalLauncherProfile {
	int damage;
	int splashDamage;
	int splashRadius;
	float speed;
	meansOfDeath_t mod;
};

constexpr ArsenalLauncherProfile BG_ArsenalLauncherProfile(int id) {
	if (id == static_cast<int>(ArsenalWeapon::Bazooka)) return {300, 240, 240, 1800.0f, MOD_PARAZIT_BAZOOKA};
	if (id == static_cast<int>(ArsenalWeapon::Panzerschreck)) return {330, 260, 260, 1650.0f, MOD_PARAZIT_PANZERSCHRECK};
	return {};
}

static_assert(BG_ArsenalLauncherProfile(2).mod == MOD_PARAZIT_BAZOOKA &&
              BG_ArsenalLauncherProfile(8).mod == MOD_PARAZIT_PANZERSCHRECK &&
              BG_ArsenalLauncherProfile(5).mod == MOD_UNKNOWN);

struct ArsenalAutomaticProfile {
	int clipSize;
	int spawnReserve;
	int reloadMilliseconds;
	int shotIntervalMilliseconds;
	int damage;
	int spread;
	meansOfDeath_t mod;
};

constexpr ArsenalAutomaticProfile BG_ArsenalAutomaticProfile(int id) {
	if (!BG_ArsenalDefinition(id)) return {};
	switch (static_cast<ArsenalWeapon>(id)) {
		case ArsenalWeapon::Bar: return {20, 60, 2600, 130, 26, 450, MOD_PARAZIT_BAR};
		case ArsenalWeapon::Dp27: return {47, 94, 3600, 120, 25, 480, MOD_PARAZIT_DP27};
		case ArsenalWeapon::Mp38: return {32, 64, 2300, 125, 18, 620, MOD_PARAZIT_MP38};
		case ArsenalWeapon::Mp41: return {32, 64, 2200, 120, 18, 590, MOD_PARAZIT_MP41};
		case ArsenalWeapon::Beretta: return {40, 80, 2500, 105, 17, 580, MOD_PARAZIT_BERETTA};
		default: return {};
	}
}

inline int BG_PlayerWeaponClipSize(const playerState_t &ps, int weapon) {
	return weapon == WP_PARAZIT_AUTOMATIC
	       ? BG_ArsenalAutomaticProfile(ps.stats[STAT_PARAZIT_ARSENAL]).clipSize
	       : GetAmmoTableData(weapon)->maxclip;
}

inline int BG_PlayerWeaponReserveLimit(const playerState_t &ps, weapon_t ammo, int *skill) {
	return ammo == WP_PARAZIT_AUTOMATIC
	       ? BG_ArsenalAutomaticProfile(ps.stats[STAT_PARAZIT_ARSENAL]).spawnReserve
	       : BG_MaxAmmoForWeapon(ammo, skill);
}

constexpr bool BG_ArsenalAutomaticProfilesMatchRoster() {
	for (const auto &definition : parazitArsenal) {
		const auto profile = BG_ArsenalAutomaticProfile(static_cast<int>(definition.id));
		if (definition.family == ArsenalFamily::Automatic) {
			if (profile.clipSize <= 0 || profile.spawnReserve < profile.clipSize ||
			    profile.reloadMilliseconds <= 0 || profile.shotIntervalMilliseconds <= 0 ||
			    profile.damage <= 0 || profile.spread <= 0 || profile.mod == MOD_UNKNOWN) return false;
		} else if (profile.clipSize != 0) {
			return false;
		}
	}
	return true;
}

static_assert(BG_ArsenalAutomaticProfilesMatchRoster(), "Automatic profiles must match the arsenal roster");

constexpr int BG_ArsenalIdForMod(int mod) {
	switch (mod) {
		case MOD_PARAZIT_BAR: return static_cast<int>(ArsenalWeapon::Bar);
		case MOD_PARAZIT_BAZOOKA: return static_cast<int>(ArsenalWeapon::Bazooka);
		case MOD_PARAZIT_ENFIELD: return static_cast<int>(ArsenalWeapon::Enfield);
		case MOD_PARAZIT_DP27: return static_cast<int>(ArsenalWeapon::Dp27);
		case MOD_PARAZIT_RIFLE: return static_cast<int>(ArsenalWeapon::Carbine);
		case MOD_PARAZIT_MP38: return static_cast<int>(ArsenalWeapon::Mp38);
		case MOD_PARAZIT_MP41: return static_cast<int>(ArsenalWeapon::Mp41);
		case MOD_PARAZIT_PANZERSCHRECK: return static_cast<int>(ArsenalWeapon::Panzerschreck);
		case MOD_PARAZIT_BERETTA: return static_cast<int>(ArsenalWeapon::Beretta);
		default: return 0;
	}
}

constexpr bool BG_ArsenalIdsAreSequential() {
	int expected = 1;
	for (const auto &definition : parazitArsenal) {
		if (static_cast<int>(definition.id) != expected++) return false;
	}
	return true;
}

static_assert(BG_ArsenalIdsAreSequential(), "Arsenal IDs must match their registry positions");

static_assert(BG_ArsenalCarrier(5) == WP_PARAZIT_RIFLE && BG_ArsenalCarrier(9) == WP_PARAZIT_AUTOMATIC &&
              BG_ArsenalCarrier(2) == WP_PARAZIT_LAUNCHER && BG_ArsenalCarrier(257) == WP_NONE);
static_assert(BG_ParseArsenalWeapon("5", TEAM_ALLIES, PC_ENGINEER) == ArsenalWeapon::Carbine);
static_assert(BG_ParseArsenalWeapon("5", TEAM_AXIS, PC_ENGINEER) == ArsenalWeapon::None);
static_assert(BG_ParseArsenalWeapon("5x", TEAM_ALLIES, PC_ENGINEER) == ArsenalWeapon::None);
