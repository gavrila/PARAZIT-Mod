#pragma once
// Shared 4.2.0 interaction timing/damage policy used by game, cgame and tests.
namespace parazit_420 {
constexpr int TacticalMarkerMaxPerViewer = 4;
constexpr int TacticalMarkerRateMs = 3000;
constexpr int TacticalRefreshMs = 250;
constexpr int KickCooldownMinMs = 500;
constexpr int KickCooldownMaxMs = 5000;
constexpr int KickAnimationMs = 380;
constexpr int BatWindupMs = 117;      // anticipation peak, frame 7 of 60 fps swing
constexpr int BatContactMs = 240;     // BatterStance impact frame 14-15 at 60 fps
constexpr int BatDownstrokeEndMs = 283;// follow-through reach, frame 17
constexpr int BatRecoveryEndMs = 640; // frame 38 (633 ms) returns to idle
constexpr int BatFrameRate = 60;
constexpr int BatFrameCount = 39;
constexpr float UnitsPerMeter = 39.37f;
constexpr int BatThrowWindupMs = 267;// release frame 16 of parazit_bat_throw (60 fps MDX)
constexpr int BatThrowMinCooldownMs = 250;
constexpr int BatThrowMaxCooldownMs = 10000;
constexpr int BatThrowMinLifetimeS = 5;
constexpr int BatThrowMaxLifetimeS = 300;
constexpr int BatThrowMaxChargeLimit = 32;
constexpr int BatThrowMaxActive = 32;
constexpr int BatChargesHidden = -2;
constexpr int BatChargesUnlimited = -1;
constexpr int BatCooldownMinMs = 400;
constexpr int BatCooldownMaxMs = 3000;
constexpr int MarkerPacketResultMs = 800;

inline int ClampInt(int value, int lo, int hi) {
    return value < lo ? lo : value > hi ? hi : value;
}
inline float ClampFloat(float value, float lo, float hi) {
    return value < lo ? lo : value > hi ? hi : value;
}
inline int BatThrowMaxNormalize(int value) {
    if (value == -1) return BatChargesUnlimited;
    if (value <= 0) return 0;
    return value > BatThrowMaxChargeLimit ? BatThrowMaxChargeLimit : value;
}
inline bool BatThrowConfigured(bool enabled, int normalizedMax) {
    return enabled && normalizedMax > 0;
}
inline bool BatActive(bool selected, bool serverEnabled) {
    return selected && serverEnabled;
}
inline int BatDamage(bool headshot, int normalDamage, int headshotDamage) {
    return ClampInt(headshot ? headshotDamage : normalDamage, 0, 100);
}
inline int BatCooldown(int configuredMs) {
    return ClampInt(configuredMs, BatCooldownMinMs, BatCooldownMaxMs);
}
inline int KickCooldown(int configuredMs) {
    return ClampInt(configuredMs, KickCooldownMinMs, KickCooldownMaxMs);
}
inline bool CooldownReady(int nowMs, int nextMs) {
    return nextMs <= nowMs;
}
// No direct damage to teammates unless the dedicated off-by-default switch is
// enabled; enemy damage is independently configurable and clamped.
inline int KickDamage(bool sameTeam, bool enemyEnabled, int enemyDamage, bool friendlyDamageEnabled, int friendlyDamage) {
    if (sameTeam) return friendlyDamageEnabled ? ClampInt(friendlyDamage, 0, 50) : 0;
    return enemyEnabled ? ClampInt(enemyDamage, 0, 50) : 0;
}
inline bool BatStrikePendingValid(bool matchPlaying, bool alive, bool batEquipped, bool batSelected, bool batEnabled) {
    return matchPlaying && alive && batEquipped && batSelected && batEnabled;
}
} // namespace parazit_420
