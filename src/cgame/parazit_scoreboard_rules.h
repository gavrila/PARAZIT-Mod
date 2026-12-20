#ifndef PARAZIT_SCOREBOARD_RULES_H
#define PARAZIT_SCOREBOARD_RULES_H

namespace parazit {

// Both team columns use the same vertical budget but can use different
// row heights, depending on how many players need to fit.
struct ScoreboardRows {
    int capacity;
    bool compact;
};

constexpr ScoreboardRows ScoreboardTeamRows(int count, int available,
                                             int normalLimit, int compactLimit,
                                             int normalHeight, int compactHeight) {
    if (available <= 0) return {0, false};
    const int normal = available / normalHeight < normalLimit
        ? available / normalHeight : normalLimit;
    if (count <= normal) return {normal, false};
    const int compact = available / compactHeight < compactLimit
        ? available / compactHeight : compactLimit;
    return {compact, true};
}

constexpr unsigned ScoreboardPages(int count, int capacity) {
    return count > 0 && capacity > 0 ? 1u + (count - 1) / capacity : 1u;
}

constexpr unsigned ScoreboardClampPage(unsigned page, unsigned pages) {
    return pages == 0 ? 0u : (page < pages ? page : pages - 1);
}

constexpr unsigned ScoreboardNextPage(unsigned page, unsigned pages) {
    return ScoreboardClampPage(page, pages) + 1 < pages
        ? ScoreboardClampPage(page, pages) + 1 : 0u;
}

} // namespace parazit
#endif
