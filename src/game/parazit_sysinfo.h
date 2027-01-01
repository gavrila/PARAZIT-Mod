#ifndef PARAZIT_SYSINFO_H
#define PARAZIT_SYSINFO_H

#include <cstdint>

namespace parazit {

struct ProcessMetrics {
    double rssMb = 0.0;
    double peakRssMb = 0.0;
    bool rssAvailable = false;
    bool peakRssAvailable = false;
    double cpuPercent = 0.0;
    uint64_t processUptimeSeconds = 0;
    bool uptimeAvailable = false;
    bool cpuAvailable = false;
};

// Reads memory/CPU for the current process without external dependencies.
ProcessMetrics ReadProcessMetrics();

} // namespace parazit

#endif // PARAZIT_SYSINFO_H
