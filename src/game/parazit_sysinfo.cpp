#include "parazit_sysinfo.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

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
using GetProcessTimesFn = BOOL (WINAPI*)(HANDLE, LPFILETIME, LPFILETIME, LPFILETIME, LPFILETIME);

uint64_t FileTimeToU64(const FILETIME& ft) {
    return (uint64_t(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}

double CpuPercent() {
    static bool initialized = false;
    static uint64_t previousKernel = 0, previousUser = 0, previousWall = 0;
    static uint64_t frequency = 0;
    if (!frequency) {
        LARGE_INTEGER value;
        if (QueryPerformanceFrequency(&value) && value.QuadPart > 0) frequency = static_cast<uint64_t>(value.QuadPart);
        else frequency = 10000000ULL;
    }
    FILETIME creation{}, exitTime{}, kernel{}, user{};
    LARGE_INTEGER wall{};
    if (!QueryPerformanceCounter(&wall)) return 0.0;
    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    auto getTimes = kernel32 ? reinterpret_cast<GetProcessTimesFn>(GetProcAddress(kernel32, "GetProcessTimes")) : nullptr;
    if (!getTimes || !getTimes(GetCurrentProcess(), &creation, &exitTime, &kernel, &user)) return 0.0;
    const uint64_t k = FileTimeToU64(kernel), u = FileTimeToU64(user);
    const uint64_t nowWall = static_cast<uint64_t>(wall.QuadPart);
    if (!initialized) {
        initialized = true;
        previousKernel = k; previousUser = u; previousWall = nowWall;
        return 0.0;
    }
    const uint64_t cpuDelta = (k - previousKernel) + (u - previousUser);
    const uint64_t wallDelta = nowWall - previousWall;
    previousKernel = k; previousUser = u; previousWall = nowWall;
    if (!wallDelta) return 0.0;
    // FILETIME is 100ns; wall is QPC ticks -> convert both to seconds.
    const double cpuSeconds = double(cpuDelta) / 10000000.0;
    const double wallSeconds = double(wallDelta) / double(frequency);
    if (wallSeconds <= 0.0) return 0.0;
    const double percent = 100.0 * cpuSeconds / wallSeconds;
    return percent < 0.0 ? 0.0 : (percent > 100.0 * 64.0 ? 100.0 * 64.0 : percent);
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
    }
    metrics.cpuPercent = CpuPercent();
    metrics.processUptimeSeconds = GetTickCount64() / 1000ULL;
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
    static bool started = false;
    static auto startPoint = std::chrono::steady_clock::now();
    if (!started) { started = true; startPoint = std::chrono::steady_clock::now(); }
    metrics.processUptimeSeconds = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - startPoint).count());
    std::ifstream status("/proc/self/status");
    std::string line;
    while (std::getline(status, line)) {
        if (line.rfind("VmRSS:", 0) == 0) {
            const uint64_t kb = ParseKbField(line.c_str(), "VmRSS:");
            metrics.rssMb = double(kb) / 1024.0;
        }
    }
    // utime+stime ticks (usually 100 Hz) divided by uptime gives average CPU%.
    std::ifstream stat("/proc/self/stat");
    std::string raw;
    if (std::getline(stat, raw)) {
        const size_t close = raw.rfind(')');
        if (close != std::string::npos) {
            const char* p = raw.c_str() + close + 2;
            unsigned long long utime = 0, stime = 0;
            // Fields after comm: state(3) ... utime=14, stime=15 in proc(5).
            // Parse by scanning numeric fields robustly.
            int field = 3;
            while (*p && field <= 15) {
                while (*p == ' ') ++p;
                char* end = nullptr;
                const unsigned long long value = std::strtoull(p, &end, 10);
                if (end == p) { while (*p && *p != ' ') ++p; }
                else p = end;
                if (field == 14) utime = value;
                if (field == 15) stime = value;
                ++field;
                while (*p && *p != ' ') ++p;
            }
            if (metrics.processUptimeSeconds > 0) {
                const double seconds = double(utime + stime) / 100.0;
                metrics.cpuPercent = 100.0 * seconds / double(metrics.processUptimeSeconds);
            }
        }
    }
    return metrics;
}
#endif

} // namespace parazit
