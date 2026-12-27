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
    r.SetModes(7);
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
    assert(r.slots[1].best.reaction == Reaction::None);

    r.Reset(12);
    r.SetModes(7);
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

    // A real teammate revive yields the appropriate bot speaker; human-only
    // and invalid/self events never generate a reaction.
    r.Reset(42);
    r.SetModes(Recap | LiveChat);
    assert(r.Revive(1, 2, false, false).reaction == Reaction::None);
    assert(r.Revive(-1, 2, true, false).reaction == Reaction::None);
    assert(r.Revive(1, 64, true, false).reaction == Reaction::None);
    assert(r.Revive(1, 1, true, true).reaction == Reaction::None);
    auto medic = r.Revive(1, 2, true, false);
    assert(medic.bot == 1 && medic.reaction == Reaction::Medic);
    auto thanks = r.Revive(3, 4, false, true);
    assert(thanks.bot == 4 && thanks.reaction == Reaction::Thanks);
    assert(r.Revive(5, 6, true, true).bot == 5);
    assert(r.AllowChat(medic, 0, 10000, 100));
    assert(!r.AllowChat(thanks, 9999, 10000, 100)); // shared live budget
    assert(r.AllowChat(thanks, 10000, 10000, 100));
    for (unsigned int i = 0; i < 10; ++i) {
        assert(std::strlen(Text(Reaction::Medic, i)) > 0);
        assert(std::strlen(Text(Reaction::Thanks, i)) > 0);
    }
    assert(Priority(Reaction::Win) < Priority(Reaction::Medic));
    assert(Priority(Reaction::Medic) < Priority(Reaction::EpicFail));

    // Retain a different valid bot moment if the best speaker disconnects,
    // moves to spectators or is muted. Emit only one recap.
    r.OtherDeath(0, true);
    r.OtherDeath(7, true);
    r.ResetSlot(0);
    r.EnemyKill(8, 9, true, false, true, false);
    auto fallback = r.Finish(true, [](int slot) { return slot != 7; });
    assert(fallback.bot == 8 && fallback.reaction == Reaction::Knife);
    assert(r.Finish(true).reaction == Reaction::None);

    // Mode changes clear stale recaps/hops, not rate limits.
    r.Reset(42);
    r.SetModes(7);
    auto first = r.Revive(1, 2, true, false);
    assert(r.AllowChat(first, 0, 10000, 100));
    r.QueueHop(1, 0, 100);
    assert(r.HasHop(1));
    r.SetModes(LiveChat);
    assert(!r.HasHop(1));
    assert(r.slots[1].best.reaction == Reaction::None);
    r.Revive(1, 2, true, false);
    assert(r.slots[1].best.reaction == Reaction::None);
    r.SetModes(0);
    r.SetModes(7);
    assert(!r.AllowChat(first, 1, 10000, 100));
    r.QueueHop(1, 1, 100);
    assert(!r.HasHop(1));
    assert(r.Finish(true).reaction == Reaction::None);

    // Streak detection must continue past the old 100-counter saturation.
    r.Reset(42);
    r.SetModes(7);
    for (int i = 1; i <= 330; ++i) {
        const auto m = r.EnemyKill(1, 2, true, false, false, false);
        assert((m.reaction == Reaction::Streak) == (i % 3 == 0));
    }
    for (int i = 1; i <= 330; ++i) {
        const auto m = r.EnemyKill(2, 1, false, true, false, false);
        assert((m.reaction == Reaction::SerialVictim) == (i % 3 == 0));
    }

    // Unsigned elapsed times handle timer wrap without signed overflow.
    r.Reset(0);
    r.SetModes(7);
    const auto nearWrap = std::numeric_limits<std::uint32_t>::max() - 10;
    r.QueueHop(1, nearWrap, 100);
    assert(r.TakeHop(1, 10, true));
    auto m = r.OtherDeath(1, true);
    assert(r.AllowChat(m, nearWrap, 10000, 100));
    assert(!r.AllowChat(m, 10, 10000, 100));
    assert(r.AllowChat(m, 30000, 10000, 100));

    r.Reset(0);
    r.SetModes(7);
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
