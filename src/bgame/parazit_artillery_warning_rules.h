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

// One threat sample per server frame replaces a full entity scan per client.
struct ArtilleryThreat {
    float origin[3];
    int team;
};

inline bool ArtilleryThreatNear(const ArtilleryThreat* threats, int count, const float position[3],
                                int team, float radiusSquared) {
    if (!threats || count <= 0 || !position || radiusSquared < 0.0f) return false;
    for (int i = 0; i < count; ++i) {
        const ArtilleryThreat& threat = threats[i];
        if (threat.team != team) continue;
        const float dx = position[0] - threat.origin[0];
        const float dy = position[1] - threat.origin[1];
        const float dz = position[2] - threat.origin[2];
        if (dx * dx + dy * dy + dz * dz <= radiusSquared) return true;
    }
    return false;
}
}
