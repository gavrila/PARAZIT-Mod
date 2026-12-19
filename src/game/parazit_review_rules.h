#ifndef GAME_PARAZIT_REVIEW_RULES_H
#define GAME_PARAZIT_REVIEW_RULES_H

#include <cstdint>

namespace parazit {

// Descriptive, deliberately conservative review hints, never enforcement.
// Each sample is one direct-trace classic SMG shot, with at most one human hit.
constexpr int ReviewWeaponCount = 3;
constexpr unsigned ReviewShotCap = 1000000;
constexpr unsigned ReviewMinShots = 200;
constexpr unsigned ReviewMinHits = 100;
constexpr unsigned ReviewMinOpponents = 3;
constexpr unsigned ReviewHighHitRate = 75;
constexpr unsigned ReviewHighHeadRate = 70;
enum ReviewHint : unsigned { ReviewHighHits = 1u, ReviewHighHeads = 2u };

struct ReviewCounters {
    unsigned shots, hits, heads;
    int opponents[ReviewMinOpponents]; // Internal account IDs, never transmitted.
};

struct ReviewSample {
    int userId, team;
    ReviewCounters weapon[ReviewWeaponCount];
};

// Passed only along the original direct bullet trace; recursion and unrelated
// damage paths never receive this observation.
struct ReviewShot {
    int userId, team, weaponIndex, generation, targetId;
    bool head;
};

inline unsigned ReviewOpponentCount(const ReviewCounters& c) {
    unsigned count = 0;
    for (int id : c.opponents) if (id > 0) ++count;
    return count;
}

inline bool ReviewCountersValid(const ReviewCounters& c) {
    return c.shots <= ReviewShotCap && c.heads <= c.hits && c.hits <= c.shots;
}

inline void ReviewRecord(ReviewCounters& c, int targetId, bool head) {
    if (!ReviewCountersValid(c) || c.shots == ReviewShotCap) return;
    ++c.shots;
    if (targetId <= 0) return;
    ++c.hits;
    if (head) ++c.heads;
    for (int& id : c.opponents) {
        if (id == targetId) break;
        if (!id) { id = targetId; break; }
    }
}

inline unsigned ReviewPercent(unsigned numerator, unsigned denominator) {
    return denominator && numerator <= denominator
        ? static_cast<unsigned>(std::uint64_t(numerator) * 100 / denominator) : 0;
}

inline bool ReviewEnough(const ReviewCounters& c) {
    return ReviewCountersValid(c) && c.shots >= ReviewMinShots &&
        c.hits >= ReviewMinHits && ReviewOpponentCount(c) >= ReviewMinOpponents;
}

inline unsigned ReviewHints(const ReviewCounters& c) {
    if (!ReviewEnough(c)) return 0;
    unsigned hints = 0;
    if (ReviewPercent(c.hits, c.shots) >= ReviewHighHitRate) hints |= ReviewHighHits;
    if (ReviewPercent(c.heads, c.hits) >= ReviewHighHeadRate) hints |= ReviewHighHeads;
    return hints;
}

} // namespace parazit
#endif
