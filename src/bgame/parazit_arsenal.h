#pragma once

#include <bgame/bg_public.h>
#include <array>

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
	RetiredPanzerschreck = 8,
	Beretta = 9,
	StG44 = 10,
	Mp34 = 11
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

inline constexpr std::array<ArsenalDefinition, 0> parazitArsenal{};

// Keep sparse wire IDs and historical stat positions reserved.
inline constexpr int parazitArsenalSlotCount = 11;

constexpr const ArsenalDefinition *BG_ArsenalDefinition(int id) {
	for (const auto &definition : parazitArsenal) {
		if (static_cast<int>(definition.id) == id) return &definition;
	}
	return nullptr;
}

vmCvar_t	g_unlockedWeapons;	// NERVE - SMF - unlocked weapons cvar

constexpr bool BG_ArsenalAvailable(ArsenalWeapon id, team_t team, int playerClass) {
	const auto *definition = BG_ArsenalDefinition(static_cast<int>(id));
	if (g_unlockedWeapons.integer && g_unlockedWeapons.integer != 0) return qtrue;
	return definition && definition->team == team && definition->playerClass == playerClass;
}

constexpr int BG_ParseArsenalId(const char *text) {
	if (!text || text[0] < '1' || text[0] > '9') return 0;
	int id = text[0] - '0';
	if (text[1]) {
		if (text[1] < '0' || text[1] > '9' || text[2]) return 0;
		id = 10 * id + text[1] - '0';
	}
	return BG_ArsenalDefinition(id) ? id : 0;
}

constexpr ArsenalWeapon BG_ParseArsenalWeapon(const char *text, team_t team, int playerClass) {
	const auto id = static_cast<ArsenalWeapon>(BG_ParseArsenalId(text));
	return BG_ArsenalAvailable(id, team, playerClass) ? id : ArsenalWeapon::None;
}

// Shared wire slots identify weapon families. Unknown or unimplemented IDs have no carrier.
constexpr weapon_t BG_ArsenalCarrier(int id) {
	const auto *definition = BG_ArsenalDefinition(id);
	if (!definition) return WP_NONE;
	return definition->family == ArsenalFamily::Automatic ? WP_PARAZIT_AUTOMATIC : WP_PARAZIT_LAUNCHER;
}

constexpr bool BG_IsRetiredArsenalCarrier(int weapon) {
	return weapon == WP_PARAZIT_RIFLE || weapon == WP_PARAZIT_SCOPED ||
	       weapon == WP_PARAZIT_AUTOMATIC || weapon == WP_PARAZIT_LAUNCHER;
}

constexpr bool BG_IsArsenalCarrier(int weapon) {
	return BG_IsRetiredArsenalCarrier(weapon) || weapon == WP_PARAZIT_AUTOMATIC || weapon == WP_PARAZIT_LAUNCHER;
}

constexpr bool BG_ArsenalNeedsVariantSelection(int weapon) {
	return false; // All variant carriers are retired.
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

constexpr ArsenalLauncherProfile BG_ArsenalLauncherProfile(int) { return {}; }

struct ArsenalAutomaticProfile {
	int clipSize;
	int spawnReserve;
	int reloadMilliseconds;
	int shotIntervalMilliseconds;
	int damage;
	int spread;
	meansOfDeath_t mod;
};

constexpr ArsenalAutomaticProfile BG_ArsenalAutomaticProfile(int) { return {}; }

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
		case MOD_PARAZIT_STG44: return static_cast<int>(ArsenalWeapon::StG44);
		case MOD_PARAZIT_MP34: return static_cast<int>(ArsenalWeapon::Mp34);
		case MOD_PARAZIT_BAZOOKA: return static_cast<int>(ArsenalWeapon::Bazooka);
		case MOD_PARAZIT_PANZERSCHRECK: return static_cast<int>(ArsenalWeapon::RetiredPanzerschreck);
		default: return 0;
	}
}

static_assert(BG_ArsenalCarrier(1) == WP_NONE);
static_assert(BG_ParseArsenalId("10") == 0 && BG_ParseArsenalId("11") == 0);
static_assert(BG_ArsenalCarrier(2) == WP_NONE);
static_assert(BG_ArsenalCarrier(8) == WP_NONE);
static_assert(BG_ArsenalCarrier(5) == WP_NONE && BG_ArsenalCarrier(257) == WP_NONE);
static_assert(BG_ParseArsenalWeapon("2", TEAM_ALLIES, PC_SOLDIER) == ArsenalWeapon::None);
static_assert(BG_ParseArsenalWeapon("8", TEAM_AXIS, PC_SOLDIER) == ArsenalWeapon::None);
static_assert(BG_ParseArsenalWeapon("5", TEAM_ALLIES, PC_ENGINEER) == ArsenalWeapon::None);
static_assert(BG_ParseArsenalWeapon("2", TEAM_AXIS, PC_SOLDIER) == ArsenalWeapon::None);
static_assert(BG_ParseArsenalWeapon("8x", TEAM_AXIS, PC_SOLDIER) == ArsenalWeapon::None);
