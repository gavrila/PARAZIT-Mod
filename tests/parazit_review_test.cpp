#include "../src/game/parazit_review_rules.h"
#include <cassert>
#include <iostream>

using namespace parazit;

int main() {
    ReviewCounters c = {};
    assert(ReviewCountersValid(c) && !ReviewEnough(c) && ReviewHints(c) == 0);
    assert(ReviewPercent(0,0) == 0 && ReviewPercent(3,2) == 0);
    for (unsigned i=0; i<ReviewMinShots-1; ++i) ReviewRecord(c, 1 + i%3, true);
    assert(c.shots == 199 && c.hits == 199 && c.heads == 199);
    assert(ReviewOpponentCount(c) == 3 && !ReviewEnough(c) && !ReviewHints(c));
    ReviewRecord(c, 1, true);
    assert(ReviewEnough(c) && ReviewHints(c) == (ReviewHighHits | ReviewHighHeads));

    ReviewCounters one = {};
    for (unsigned i=0; i<400; ++i) ReviewRecord(one, 1, true);
    assert(ReviewOpponentCount(one) == 1 && !ReviewEnough(one) && !ReviewHints(one));
    ReviewRecord(one, 2, true);
    assert(!ReviewEnough(one));
    ReviewRecord(one, 3, true);
    assert(ReviewEnough(one) && ReviewHints(one) == 3);
    ReviewRecord(one, 4, true);
    assert(ReviewOpponentCount(one) == ReviewMinOpponents); // bounded identities

    ReviewCounters sparse = {};
    for (unsigned i=0; i<300; ++i) ReviewRecord(sparse, i<99 ? 1+i%3 : 0, true);
    assert(sparse.shots == 300 && sparse.hits == 99 && sparse.heads == 99 && !ReviewHints(sparse));
    ReviewRecord(sparse, 1, true);
    assert(ReviewHints(sparse) == ReviewHighHeads);

    ReviewCounters boundary = {};
    for (unsigned i=0; i<200; ++i) ReviewRecord(boundary, i<150 ? 1+i%3 : 0, i<105);
    assert(ReviewPercent(boundary.hits,boundary.shots)==75);
    assert(ReviewPercent(boundary.heads,boundary.hits)==70);
    assert(ReviewHints(boundary)==3);
    ReviewRecord(boundary, 0, true); // no hit => no bogus headshot
    assert(boundary.shots==201 && boundary.heads==105 && ReviewHints(boundary)==ReviewHighHeads);
    ReviewRecord(boundary, 2, false);
    assert(ReviewHints(boundary)==0);

    ReviewCounters normal = {};
    for (unsigned i=0; i<300; ++i) ReviewRecord(normal, i<135 ? 1+i%3 : -1, i<45);
    assert(ReviewEnough(normal) && !ReviewHints(normal));
    ReviewCounters cap = {ReviewShotCap, ReviewShotCap, ReviewShotCap, {1,2,3}};
    ReviewRecord(cap, 2, true);
    assert(cap.shots==ReviewShotCap && cap.hits==ReviewShotCap && cap.heads==ReviewShotCap);
    ReviewCounters corrupt = {10,11,12,{1,2,3}};
    assert(!ReviewCountersValid(corrupt) && !ReviewHints(corrupt));
    ReviewRecord(corrupt,3,true);
    assert(corrupt.shots==10);
    std::cout << "SMG review counters and conservative sample rules passed\n";
}
