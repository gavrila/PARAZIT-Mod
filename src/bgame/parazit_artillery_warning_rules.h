#pragma once

namespace parazit {
constexpr int ArtilleryWarningRefreshMs = 1000;
constexpr int ArtilleryWarningTimeoutMs = 2500;

inline bool ArtilleryWarningRefreshDue(int now, int last) {
    const long long age = static_cast<long long>(now) - last;
    return !last || age < 0 || age >= ArtilleryWarningRefreshMs;
}

inline bool ArtilleryWarningVisible(bool active, int now, int last) {
    const long long age = static_cast<long long>(now) - last;
    return active && age >= 0 && age < ArtilleryWarningTimeoutMs;
}
}
