#pragma once

#include <cstdint>
#include <sstream>
#include <string>

namespace parazit {
struct ProcStat {
    uint64_t userTicks = 0, systemTicks = 0, startTicks = 0;
};

// /proc/PID/stat has a parenthesized comm field that may contain spaces and
// parentheses. Use the final closing parenthesis before scanning fields.
inline bool ParseProcStat(const std::string& raw, ProcStat& result) {
    const auto close = raw.rfind(')');
    if (close == std::string::npos) return false;
    std::istringstream input(raw.substr(close + 1));
    std::string ignored;
    ProcStat value;
    for (int field = 3; field <= 22; ++field) {
        if (field == 14) { if (!(input >> value.userTicks)) return false; }
        else if (field == 15) { if (!(input >> value.systemTicks)) return false; }
        else if (field == 22) { if (!(input >> value.startTicks)) return false; }
        else if (!(input >> ignored)) return false;
    }
    result = value;
    return true;
}

inline bool ProcLifetime(const ProcStat& stat, double bootSeconds, long hz,
                         double& uptime, double& cpuSeconds) {
    if (hz <= 0 || !(bootSeconds >= 0)) return false;
    uptime = bootSeconds - double(stat.startTicks) / double(hz);
    cpuSeconds = (double(stat.userTicks) + double(stat.systemTicks)) / double(hz);
    return uptime >= 0;
}

struct CpuSampler {
    double previousCpu = 0, previousWall = 0;
    bool initialized = false;
    double sample(double cpu, double wall, double lifetime) {
        if (!initialized || cpu < previousCpu || wall < previousWall) {
            initialized = true; previousCpu = cpu; previousWall = wall;
            return lifetime > 0 ? 100.0 * cpu / lifetime : 0.0;
        }
        const double elapsed = wall - previousWall;
        if (elapsed < 0.1) return lifetime > 0 ? 100.0 * cpu / lifetime : 0.0;
        const double percent = 100.0 * (cpu - previousCpu) / elapsed;
        previousCpu = cpu; previousWall = wall;
        return percent;
    }
};
} // namespace parazit
