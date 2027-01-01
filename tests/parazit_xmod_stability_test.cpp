#include "../src/bgame/parazit_snapshot_xp.h"
#include "../src/bgame/parazit_warmup.h"
#include "../src/bgame/parazit_private_chat.h"
#include "../src/bgame/parazit_download_boost.h"
#include <cassert>
#include <climits>
#include <cstdint>

int main() {
    using namespace parazit;
    for (int xp : {INT_MIN, -65537, -65536, -32769, -535, -1, 0, 32767, 32768,
                   65535, 65536, 1000000, INT_MAX}) {
        const unsigned low = static_cast<unsigned>(xp) & 0xffffu;
        const int signedLow = static_cast<int>(low & 0x7fffu) - static_cast<int>(low & 0x8000u);
        assert(snapshotxp::decode(signedLow, snapshotxp::highWord(xp), snapshotxp::format) == xp);
    }
    assert(snapshotxp::decode(-1, 0, 0) == -1);
    assert(snapshotxp::decode(-32768, 0, 0) == 32768);
    assert(warmup::deadline(1000, 0) == 11000);
    assert(warmup::deadline(1000, 30) == 31000);
    assert(warmup::deadline(INT_MAX - 100, INT_MAX) == INT_MAX);
    assert(!warmup::due(1000, 2000, 0));
    assert(!warmup::due(2000, 2000, 3000));
    assert(warmup::due(3000, 2000, 3000));
    using privatechat::Route;
    assert(privatechat::route("  /M  player secret") == Route::Message);
    assert(privatechat::route("/ma secret") == Route::Admin);
    assert(privatechat::route("/PMHISTORY") == Route::History);
    assert(privatechat::route("/map radar") == Route::Public);
    assert(privatechat::route("text /m") == Route::Public);
    assert(downloadboost::parseFPS("250") == 250);
    assert(downloadboost::parseFPS("500garbage") == -1);
    assert(downloadboost::parseFPS("99999999999999999") == -1);
    assert(downloadboost::target(1, 500) == 250);
    assert(downloadboost::target(2, 200) == 200);
    assert(downloadboost::target(2, 0) == 0);
    assert(downloadboost::target(2, -1) == 0);
    assert(downloadboost::target(3, 500) == 0);
    assert(downloadboost::shouldRaise(125, 250));
    assert(!downloadboost::shouldRaise(333, 250));
    assert(!downloadboost::shouldRaise(0, 250));
    assert(!downloadboost::validRecovery(1000, 125));
}
