// Match the engine's legacy byte macro before loading standard headers.
typedef unsigned char qbyte;
#define byte qbyte
#include <game/parazit_perf_rules.h>
#ifndef byte
#error legacy byte macro must be restored
#endif
using LegacyByte = byte;
#undef byte
#include <type_traits>
static_assert(std::is_same<LegacyByte, unsigned char>::value, "engine byte alias");
static_assert(!std::is_same<std::byte, LegacyByte>::value, "standard byte must not be renamed");
#include <game/parazit_sysinfo_rules.h>
#include <game/parazit_sysinfo.h>
#include <cgame/parazit_client_perf.h>
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace parazit;
    using namespace parazit::perf;
    Timing t;
    t.add(10000, 50000);
    t.add(150000, 50000);
    assert(t.samples == 2 && t.overBudget == 1 && t.maxMs() == 150);
    assert(t.averageMs() == 80 && t.recentMaxMs() == 150);
    for (int i = 0; i < 128; ++i) t.add(1000);
    assert(t.recentMaxMs() == 1 && t.maxMs() == 150);
    State state;
    auto now = Clock::time_point(std::chrono::seconds(1));
    state.beginFrame(now, 50000);
    state.beginFrame(now + std::chrono::milliseconds(200), 50000);
    assert(state.stages[FrameGap].overBudget == 1);
    state.network.record(DirectCommand, 40);
    assert(state.network.counters[DirectCommand].calls == 0);
    state.network.setEnabled(true);
    state.network.record(DirectCommand, 40);
    state.network.record(BroadcastCommand, 80);
    state.network.record(ConfigstringWrite, 100);
    assert(state.network.peakIntervalBytes == 220);
    state.beginFrame(now + std::chrono::milliseconds(250), 50000);
    state.network.record(DirectCommand, 60);
    assert(state.network.intervalBytes == 60 && state.network.peakIntervalBytes == 220);
    assert(state.network.counters[DirectCommand].calls == 2);
    assert(state.network.counters[DirectCommand].bytes == 100);
    assert(state.network.counters[DirectCommand].maximum == 60);
    state.network.setEnabled(false);
    state.network.record(DirectCommand, 500);
    assert(state.network.counters[DirectCommand].bytes == 100);
    state.network.setEnabled(true);
    assert(state.network.counters[DirectCommand].calls == 0 && state.network.peakIntervalBytes == 0);
    ClientArrival client;
    client.observe(now, 20);
    client.observe(now + std::chrono::milliseconds(300), 50);
    client.observe(now + std::chrono::milliseconds(320), 999);
    assert(client.gaps.samples == 2 && client.gaps.overBudget == 1);
    assert(client.gaps.maxMs() == 300 && client.pingSamples == 2);
    assert(client.minPing == 20 && client.maxPing == 50 && client.pingDelta == 30);
    namespace cp = parazit::clientperf;
    cp::Begin(false);
    assert(!cp::ShouldReport(now));
    cp::Begin(true);
    assert(cp::ShouldReport(now));
    assert(!cp::ShouldReport(now + std::chrono::seconds(4)));
    assert(cp::ShouldReport(now + std::chrono::seconds(5)));
    { cp::Scope scan(cp::PrzacTrust); }
    assert(cp::Data().stages[cp::PrzacTrust].samples == 1);
    { Scope log(PrzacLog); }
    assert(Data().stages[PrzacLog].samples == 1);
    cp::Begin(false);
    { cp::Scope scan(cp::PrzacTrust); }
    assert(cp::Data().stages[cp::PrzacTrust].samples == 0);
    assert(!cp::Data().enabled && !cp::ShouldReport(now + std::chrono::seconds(10)));
    ProcStat fields;
    assert(ParseProcStat("99 (name with ) spaces) R 4 5 6 7 8 9 10 11 12 13 140 150 16 17 18 19 20 21 2200", fields));
    assert(fields.userTicks == 140 && fields.systemTicks == 150 && fields.startTicks == 2200);
    assert(!ParseProcStat("bad", fields));
    double uptime = 0, cpu = 0;
    assert(ProcLifetime(fields, 100, 100, uptime, cpu));
    assert(uptime == 78 && std::abs(cpu - 2.9) < 0.00001);
    CpuSampler sampler;
    assert(sampler.sample(10, 100, 50) == 20);
    assert(sampler.sample(11, 102, 52) == 50);
    assert(sampler.sample(13, 103, 53) == 200);
#if defined(__linux__) && !defined(__EMSCRIPTEN__)
    const auto real = ReadProcessMetrics();
    assert(real.uptimeAvailable && real.cpuAvailable && real.rssAvailable && real.rssMb > 0);
    assert(real.peakRssAvailable && real.peakRssMb >= real.rssMb);
#endif
    std::cout << "Performance diagnostics tests passed\n";
}
