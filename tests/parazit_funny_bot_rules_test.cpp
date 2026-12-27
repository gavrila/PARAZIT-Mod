#define byte qbyte
#include "../src/game/parazit_funny_bot_rules.h"
#ifndef byte
#error Legacy engine macro was not restored
#endif
#undef byte
#include <cassert>
#include <cstring>
#include <limits>

using namespace parazit::funnybot;
int main() {
    assert(Modes(-1) == 0 && Modes(8) == 0 && Modes(7) == 7);
    assert(Chance(-1) == 0 && Chance(101) == 100);
    assert(Interval(0) == 10000 && Interval(999999) == 120000);

    Round<64> r;
    r.Reset(1234);
    assert(r.EnemyKill(-1, 0, true, false, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(0, 64, true, false, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(1, 1, true, true, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(1, 2, false, false, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(1, 2, true, false, false, true).reaction == Reaction::Headshot);
    assert(r.EnemyKill(1, 2, true, false, true, false).reaction == Reaction::Knife);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction == Reaction::Streak);
    assert(r.EnemyKill(2, 1, false, true, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(2, 1, false, true, false, false).reaction == Reaction::None);
    assert(r.EnemyKill(2, 1, false, true, false, false).reaction == Reaction::SerialVictim);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction == Reaction::Revenge);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction != Reaction::Revenge);
    r.EnemyKill(2, 1, false, true, false, false);
    r.ResetSlot(2);
    assert(r.EnemyKill(1, 2, true, false, false, false).reaction != Reaction::Revenge);

    auto event = r.OtherDeath(1, true);
    assert(event.reaction == Reaction::EpicFail);
    assert(!r.AllowChat(event, 0, 0, 0));
    assert(r.AllowChat(event, 0, 0, 100));
    auto other = r.OtherDeath(3, true);
    assert(!r.AllowChat(other, 9999, 0, 100));
    assert(r.AllowChat(other, 10000, 0, 100));
    assert(!r.AllowChat(event, 29999, 0, 100));
    assert(r.AllowChat(event, 30000, 0, 100));
    assert(std::strlen(Text(event.reaction, event.variant)) > 0);
    assert(r.Finish(true).reaction == Reaction::EpicFail);
    assert(r.Finish(true).reaction == Reaction::None);
    r.ResetSlot(1);
    assert(r.best.reaction == Reaction::None);

    r.Reset(12);
    r.QueueHop(1, 0, 0);
    assert(!r.TakeHop(1, 10, true));
    r.QueueHop(1, 0, 100);
    assert(!r.TakeHop(1, 100, false)); // Never override a busy bot.
    assert(r.TakeHop(1, 1500, true));
    assert(!r.TakeHop(1, 1500, true));
    r.QueueHop(1, 2000, 100);
    assert(!r.TakeHop(1, 2000, true));
    r.QueueHop(1, 30000, 100);
    assert(!r.TakeHop(1, 31501, true));
    r.QueueHop(1, 60000, 100);
    r.CancelHop(1);
    assert(!r.TakeHop(1, 60001, true));
    r.QueueHop(1, 90000, 100);
    r.EnemyKill(2, 1, false, true, false, false);
    assert(!r.TakeHop(1, 90001, true));
    r.QueueHop(1, 120000, 100);
    r.ResetSlot(1);
    assert(!r.TakeHop(1, 120001, true));

    // Unsigned elapsed times handle timer wrap without signed overflow.
    r.Reset(0);
    const auto nearWrap = std::numeric_limits<std::uint32_t>::max() - 10;
    r.QueueHop(1, nearWrap, 100);
    assert(r.TakeHop(1, 10, true));
    auto m = r.OtherDeath(1, true);
    assert(r.AllowChat(m, nearWrap, 10000, 100));
    assert(!r.AllowChat(m, 10, 10000, 100));
    assert(r.AllowChat(m, 30000, 10000, 100));

    r.Reset(0);
    for (int i = 0; i < 100000; ++i) {
        const int a = i % 64, b = (i + 1) % 64;
        auto event = r.EnemyKill(a, b, true, true, false, false);
        assert(event.bot >= 0 && event.bot < 64);
        r.AllowChat(event, i, 10000, 100);
        r.QueueHop(a, i, 100);
        r.TakeHop(a, i, (i % 3) == 0);
    }
    assert(r.Finish(false).reaction == Reaction::None);
    assert(r.Finish(true).reaction == Reaction::None);
}
