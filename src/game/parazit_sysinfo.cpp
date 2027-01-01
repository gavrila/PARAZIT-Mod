#include "parazit_sysinfo.h"
#include "parazit_sysinfo_rules.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#if defined(__linux__) && !defined(__EMSCRIPTEN__)
#include <unistd.h>
#endif

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#endif

namespace parazit {

#if defined(_WIN32)
namespace {
using GetProcessMemoryInfoFn = BOOL (WINAPI*)(HANDLE, PROCESS_MEMORY_COUNTERS*, DWORD);
uint64_t FileTimeToU64(const FILETIME& ft) {
    return (uint64_t(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}
} // namespace

ProcessMetrics ReadProcessMetrics() {
    ProcessMetrics metrics;
    PROCESS_MEMORY_COUNTERS counters{};
    counters.cb = sizeof(counters);
    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    auto getMemory = kernel32 ? reinterpret_cast<GetProcessMemoryInfoFn>(
        GetProcAddress(kernel32, "K32GetProcessMemoryInfo")) : nullptr;
    if (getMemory && getMemory(GetCurrentProcess(), &counters, sizeof(counters))) {
        metrics.rssMb = double(counters.WorkingSetSize) / (1024.0 * 1024.0);
        metrics.peakRssMb = double(counters.PeakWorkingSetSize) / (1024.0 * 1024.0);
        metrics.rssAvailable = metrics.rssMb > 0;
        metrics.peakRssAvailable = metrics.peakRssMb > 0;
    }
    FILETIME creation{}, exitTime{}, kernel{}, user{}, now{};
    GetSystemTimeAsFileTime(&now);
    if (GetProcessTimes(GetCurrentProcess(), &creation, &exitTime, &kernel, &user)) {
        const auto created = FileTimeToU64(creation), current = FileTimeToU64(now);
        if (current >= created) {
            metrics.processUptimeSeconds = (current - created) / 10000000ULL;
            metrics.uptimeAvailable = true;
            const double lifetime = double(current - created) / 10000000.0;
            const double cpu = (double(FileTimeToU64(kernel)) + double(FileTimeToU64(user))) / 10000000.0;
            const double wall = std::chrono::duration<double>(
                std::chrono::steady_clock::now().time_since_epoch()).count();
            static CpuSampler sampler;
            metrics.cpuPercent = sampler.sample(cpu, wall, lifetime);
            metrics.cpuAvailable = true;
        }
    }
    return metrics;
}

#else

namespace {
uint64_t ParseKbField(const char* line, const char* key) {
    if (std::strncmp(line, key, std::strlen(key)) != 0) return 0;
    const char* p = line + std::strlen(key);
    while (*p == ' ') ++p;
    return std::strtoull(p, nullptr, 10);
}
}

ProcessMetrics ReadProcessMetrics() {
    ProcessMetrics metrics;
    std::ifstream status("/proc/self/status");
    std::string line;
    while (std::getline(status, line)) {
        if (line.rfind("VmRSS:", 0) == 0) {
            const uint64_t kb = ParseKbField(line.c_str(), "VmRSS:");
            metrics.rssMb = double(kb) / 1024.0;
            metrics.rssAvailable = kb > 0;
        } else if (line.rfind("VmHWM:", 0) == 0) {
            const uint64_t kb = ParseKbField(line.c_str(), "VmHWM:");
            metrics.peakRssMb = double(kb) / 1024.0;
            metrics.peakRssAvailable = kb > 0;
        }
    }
#if defined(__linux__) && !defined(__EMSCRIPTEN__)
    std::ifstream stat("/proc/self/stat");
    std::ifstream uptimeFile("/proc/uptime");
    std::string raw;
    double bootSeconds = 0, uptime = 0, cpuSeconds = 0;
    ProcStat fields;
    if (std::getline(stat, raw) && (uptimeFile >> bootSeconds) &&
        ParseProcStat(raw, fields) &&
        ProcLifetime(fields, bootSeconds, sysconf(_SC_CLK_TCK), uptime, cpuSeconds)) {
        static CpuSampler sampler;
        const double wall = std::chrono::duration<double>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
        metrics.processUptimeSeconds = static_cast<uint64_t>(uptime);
        metrics.cpuPercent = sampler.sample(cpuSeconds, wall, uptime);
        metrics.uptimeAvailable = true;
        metrics.cpuAvailable = true;
    }
#endif
    return metrics;
}
#endif

} // namespace parazit
