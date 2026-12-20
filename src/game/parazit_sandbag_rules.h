#pragma once
namespace parazit {
constexpr int SandbagTeamLimit = 2;
constexpr int SandbagGlobalLimit = 4;
constexpr int SandbagLifetime = 30000;
constexpr int SandbagHealth = 180;
constexpr int SandbagRadius = 31;
constexpr int SandbagHeight = 32;
inline bool SandbagCapacity(bool engineCapacity, int owned, int team, int global) {
    return engineCapacity && owned < 1 && team < SandbagTeamLimit && global < SandbagGlobalLimit;
}
inline bool SandbagGround(bool world, bool blocked, float normalZ) {
    return world && !blocked && normalZ >= .9f;
}
}
