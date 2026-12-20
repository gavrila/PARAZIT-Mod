#include "cgame/parazit_scoreboard_rules.h"
#include <cassert>
#include <climits>
#include <initializer_list>

using namespace parazit;

int main() {
    // All supported row budgets, including no space and a full 64-slot server.
    for (int count = 0; count <= 64; ++count) {
        for (int available = -16; available <= 400; ++available) {
            for (int normalLimit : {8, 9, 25}) {
                const int compactLimit = normalLimit == 8 ? 10 : normalLimit == 9 ? 12 : 33;
                const auto rows = ScoreboardTeamRows(count, available, normalLimit, compactLimit, 16, 12);
                assert(rows.capacity >= 0);
                assert(rows.capacity <= (rows.compact ? compactLimit : normalLimit));
                if (rows.capacity > 0) {
                    assert(rows.capacity * (rows.compact ? 12 : 16) <= available);
                    const unsigned pages = ScoreboardPages(count, rows.capacity);
                    assert(pages >= 1);
                    assert(pages * rows.capacity >= static_cast<unsigned>(count));
                    if (pages > 1) assert((pages - 1) * rows.capacity < static_cast<unsigned>(count));
                    for (unsigned page = 0; page < pages; ++page) {
                        assert(ScoreboardClampPage(page, pages) == page);
                        assert(ScoreboardNextPage(page, pages) == (page + 1) % pages);
                    }
                }
            }
        }
    }
    // Smaller lists stay on their last page while larger lists advance.
    assert(ScoreboardClampPage(3, 2) == 1);
    assert(ScoreboardClampPage(3, 1) == 0);
    assert(ScoreboardClampPage(UINT_MAX, 5) == 4);
    assert(ScoreboardNextPage(UINT_MAX, 5) == 0);
    assert(ScoreboardNextPage(0, 0) == 0);
    assert(ScoreboardPages(64, 4) == 16);
}
