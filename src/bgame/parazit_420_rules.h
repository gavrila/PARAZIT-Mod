#pragma once
// Shared 4.2.0 interaction timing/damage policy used by game, cgame and tests.
namespace parazit_420 {
constexpr int TacticalMarkerMaxPerViewer = 4;
constexpr int TacticalMarkerRateMs = 3000;
constexpr int TacticalRefreshMs = 250;
constexpr int TacticalPositionSendMs = 500;
constexpr int KickCooldownMinMs = 500;
constexpr int KickCooldownMaxMs = 5000;
constexpr int KickAnimationMs = 380;
constexpr float UnitsPerMeter = 39.37f;
constexpr int MarkerPacketResultMs = 800;

// Membership changes (including clears) must not wait for a position refresh.
inline bool TacticalSendDue(bool membershipChanged, int now, int last) {
    return membershipChanged || now < last || static_cast<long long>(now) - last >= TacticalPositionSendMs;
}

inline int ClampInt(int value, int lo, int hi) {
    return value < lo ? lo : value > hi ? hi : value;
}
inline float ClampFloat(float value, float lo, float hi) {
    return value < lo ? lo : value > hi ? hi : value;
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

} // namespace parazit_420
