#pragma once

namespace parazit {

// Reserve a heading on every page containing observers. Keep at least one
// observer with the heading even when players fill all but one row.
struct ScoreRows {
    int first, players, observers, pages;
};

inline ScoreRows LiveScoreRows(int players, int observers, int rows, unsigned page) {
    const int full = players / rows;
    const int tail = players % rows;
    const int shared = tail && rows - tail >= 2 ? rows - tail - 1 : 0;
    const int remaining = observers > shared ? observers - shared : 0;
    const int playerPages = full + (tail != 0);
    const int pages = playerPages + (remaining + rows - 2) / (rows - 1);
    const int current = pages ? page % pages : 0;
    if (current < full) return {current * rows, rows, 0, pages ? pages : 1};
    if (current < playerPages) {
        return {current * rows, tail, observers < shared ? observers : shared, pages ? pages : 1};
    }
    const int skipped = shared + (current - playerPages) * (rows - 1);
    const int available = observers - skipped;
    return {players + skipped, 0, available < rows - 1 ? available : rows - 1, pages ? pages : 1};
}

} // namespace parazit
