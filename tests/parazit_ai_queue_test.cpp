#include "../src/game/parazit_ai_queue.h"

#include <cassert>
#include <iostream>

using namespace parazit::ai;
using namespace std::chrono_literals;

static Request Make(const std::string& prompt, Priority priority = Priority::Ambient) {
    return {{1, 2, 3}, priority, prompt, 24, 15000ms};
}

int main() {
    assert(DisplayText(u8"  Am nevoie de medic, mul\u021bumesc!  ") == "Am nevoie de medic, multumesc!");
    assert(DisplayText(u8"Orvosra van sz\u00fcks\u00e9gem!") == "Orvosra van szuksegem!");
    assert(DisplayText(u8"Potrzebuj\u0119 medyka!") == "Potrzebuje medyka!");
    assert(DisplayText("^1Red ^7text") == "^1Red ^7text");
    for (const auto* invalid : {"!rcon", "say \"x\"", "a;b", "^x", "[n]", "a\nb", "a\\b", "   "})
        assert(DisplayText(invalid).empty());
    assert(DisplayText(std::string(121, 'x')).empty());
    assert(CleanModelText("**Hello** `world` [OK]") == "Hello world OK");
    assert(CleanModelText("a\nb") == "a b");
    // Unsupported model symbols (emoji, smart punctuation, stray bytes) are
    // dropped without discarding the reply; supported accents still transliterate.
    assert(CleanModelText(u8"Why don't skeletons fight? They don't have the guts! \U0001f604") ==
           "Why don't skeletons fight? They don't have the guts!");
    assert(CleanModelText(u8"spune ceva \u2014 chiar asa") == "spune ceva chiar asa");
    assert(CleanModelText(std::string("\x80\xff hi", 5)) == "hi");
    assert(DisplayText(CleanModelText(u8"Rom\u00e2n\u0103 \u0219tiin\u021b\u0103 \U0001f604")) == "Romana stiinta");
    assert(DisplayText(CleanModelText(u8"\U0001f604")).empty());
    const std::string longReply = CleanModelText(std::string("word ") + std::string(200, 'x'));
    assert(!longReply.empty() && longReply.size() <= ResponseLimit);

    std::atomic<bool> release{false}, entered{false};
    Queue queue([&](const Request& req, Clock::time_point deadline,
                    const std::atomic<bool>& cancelled, std::string& out) {
        entered.store(true);
        while (!release.load() && !cancelled.load() && Clock::now() < deadline)
            std::this_thread::sleep_for(1ms);
        out = req.prompt == "unsafe" ? "!rcon" : req.prompt;
        return !cancelled.load();
    });

    std::uint64_t id = 0, first = 0, human = 0, expired = 0;
    assert(queue.submit(Make("first"), first) == Admission::Accepted);
    const auto waitUntil = Clock::now() + 2s;
    while (!entered.load() && Clock::now() < waitUntil) std::this_thread::sleep_for(1ms);
    assert(entered.load());
    assert(queue.submit(Make("first"), id) == Admission::Duplicate);
    for (int i = 0; i < 5; ++i)
        assert(queue.submit(Make("ambient " + std::to_string(i)), id) == Admission::Accepted);
    assert(queue.submit(Make("overflow"), id) == Admission::Full);
    assert(queue.submit(Make("question", Priority::PlayerQuestion), human) == Admission::Accepted);
    Request request = Make("expire", Priority::PlayerQuestion);
    request.ttl = 1ms;
    assert(queue.submit(request, expired) == Admission::Accepted);
    assert(queue.submit(Make("extra", Priority::PlayerQuestion), id) == Admission::Full);
    std::this_thread::sleep_for(10ms);
    release.store(true);
    std::vector<Response> results;
    const auto limit = Clock::now() + 2s;
    while (results.size() < 8 && Clock::now() < limit) {
        auto batch = queue.poll();
        results.insert(results.end(), batch.begin(), batch.end());
        std::this_thread::sleep_for(1ms);
    }
    assert(results.size() == 8);
    assert(results[0].id == first && results[0].state == State::Ok);
    assert(results[1].id == human && results[1].state == State::Ok);
    assert(results[2].id == expired && results[2].state == State::Expired);
    assert((results[1].recipient == Identity{1, 2, 3}));
    assert(CanDeliver(results[1], Identity{1, 2, 3}));
    assert(!CanDeliver(results[1], Identity{2, 2, 3}));
    assert(!CanDeliver(results[1], Identity{1, 2, 4}));
    assert(!CanDeliver(results[1], Identity{1, 2, 3}, results[1].deadline));

    assert(queue.submit(Make("unsafe"), id) == Admission::Accepted);
    auto resultDeadline = Clock::now() + 2s;
    results.clear();
    while (results.empty() && Clock::now() < resultDeadline) {
        results = queue.poll();
        std::this_thread::sleep_for(1ms);
    }
    assert(results.size() == 1 && results[0].state == State::UnsafeOutput);
    assert(results[0].text.empty());
    queue.stop();
    assert(queue.submit(Make("stopped"), id) == Admission::Stopped);

    std::atomic<bool> blocking{false};
    Queue cancelled([&](const Request&, Clock::time_point,
                        const std::atomic<bool>& cancel, std::string&) {
        blocking.store(true);
        while (!cancel.load()) std::this_thread::sleep_for(1ms);
        return false;
    });
    assert(cancelled.submit(Make("slow"), id) == Admission::Accepted);
    const auto cancelDeadline = Clock::now() + 2s;
    while (!blocking.load() && Clock::now() < cancelDeadline) std::this_thread::sleep_for(1ms);
    assert(blocking.load());
    const auto before = Clock::now();
    cancelled.stop();
    assert(Clock::now() - before < 1s);
    assert(cancelled.poll().empty());
    std::cout << "PASS: bounded queue, human priority, expiry, cancellation, safe display and identity\n";
}
