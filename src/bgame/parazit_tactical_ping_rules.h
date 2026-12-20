#pragma once
namespace parazit {
constexpr int TacticalPingDuration = 5000;
constexpr int TacticalPingSenderDelay = 4000;
constexpr int TacticalPingTeamDelay = 1500;
constexpr float TacticalPingRange = 2048.f;
inline bool TacticalPingCoordinateValid(double value) { return value >= -65536. && value <= 65536.; }
inline bool TacticalPingRecipient(bool enabled, bool alive, bool connected, bool sameTeam, bool ignored) {
    return enabled && alive && connected && sameTeam && !ignored;
}
inline bool TacticalPingVisible(bool eligible, int now, int start) {
    const long long age = static_cast<long long>(now) - start;
    return eligible && age >= 0 && age < TacticalPingDuration;
}
}
