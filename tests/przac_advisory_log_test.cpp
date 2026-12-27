#include <game/przac/advisory_log.h>
#include <game/parazit_event_log.h>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

static void check(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(1); }
}

int main() {
    namespace fs = std::filesystem;
    const auto root = fs::temp_directory_path() / ("przac-advisory-test-" +
        std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    check(fs::create_directory(root), "create temp directory");
    const auto a = (root / "a.log").string();
    const auto b = (root / "b.log").string();
    przac::AdvisoryLog log;
    log.start();
    for (int i = 0; i < 1500; ++i) {
        check(log.append(a, std::to_string(i) + "\n"), "append");
        if (i % 5 == 0) check(log.append(b, std::to_string(i) + "\n"), "append second path");
    }
    log.drain();
    { std::ofstream critical(a, std::ios::app); critical << "critical\n"; }
    log.stop();
    log.start();
    check(log.append(a, "after-restart\n"), "restart");
    log.stop();
    check(log.takeFailures() == 0, "unexpected failed batch");
    std::ifstream in(a);
    std::string line;
    for (int i = 0; i < 1500; ++i)
        check(static_cast<bool>(std::getline(in, line)) && line == std::to_string(i), "lost or reordered log line");
    check(static_cast<bool>(std::getline(in, line)) && line == "critical", "critical order");
    check(static_cast<bool>(std::getline(in, line)) && line == "after-restart", "restart order");
    check(!std::getline(in, line), "duplicate log line");
    std::ifstream other(b);
    for (int i = 0; i < 1500; i += 5)
        check(static_cast<bool>(std::getline(other, line)) && line == std::to_string(i), "second path order");
    check(!std::getline(other, line), "duplicate second path");
    in.close();
    other.close();
    log.start();
    const bool accepted = log.append((root / "missing-parent" / "bad.log").string(), "failure\n");
    log.stop();
    check(!accepted || log.takeFailures() > 0, "write failure reported");
    const auto events = (root / "events.jsonl").string();
    // Each line is preserved even if the worker has coalesced several writes.
    check(parazit::WriteRotatingEventLog(events, "abc\ndef\nxyz\n", 5), "rotate at line boundary");
    std::ifstream previous(events + ".1");
    check(static_cast<bool>(std::getline(previous, line)) && line == "abc", "first rotated record");
    check(static_cast<bool>(std::getline(previous, line)) && line == "def", "second rotated record");
    check(!std::getline(previous, line), "no partial rotated record");
    previous.close();
    std::ifstream current(events);
    check(static_cast<bool>(std::getline(current, line)) && line == "xyz", "last record in current log");
    check(!std::getline(current, line), "no duplicate after rotation");
    current.close();
    przac::AdvisoryLog eventLog(parazit::EventLogSink);
    eventLog.start();
    for (int i = 0; i < 1000; ++i)
        check(eventLog.append(events, std::to_string(i) + "\n"), "event enqueue");
    eventLog.stop();
    check(eventLog.takeFailures() == 0, "event writer no failures");
    current.open(events);
    check(static_cast<bool>(std::getline(current, line)) && line == "xyz", "preserve preexisting event");
    for (int i = 0; i < 1000; ++i)
        check(static_cast<bool>(std::getline(current, line)) && line == std::to_string(i), "event ordering");
    check(!std::getline(current, line), "event no duplicates");
    current.close();
    const auto blocked = (root / "blocked.jsonl").string();
    check(parazit::WriteRotatingEventLog(blocked, "before\n", 4), "write above rotation threshold");
    check(fs::create_directory(blocked + ".1"), "simulate unavailable rotation target");
    { std::ofstream keep(blocked + ".1/keep"); keep << "preserve"; }
    check(!parazit::WriteRotatingEventLog(blocked, "after\nlast\n", 4), "rotation failure reported");
    std::ifstream retained(blocked);
    check(static_cast<bool>(std::getline(retained, line)) && line == "before", "keep previous event");
    check(static_cast<bool>(std::getline(retained, line)) && line == "after", "no event lost on rotation failure");
    check(static_cast<bool>(std::getline(retained, line)) && line == "last", "keep remainder of batch");
    check(!std::getline(retained, line), "no duplicate after rotation failure");
    retained.close();
    fs::remove_all(root);
    std::cout << "PRZAC advisory log tests passed\n";
}
