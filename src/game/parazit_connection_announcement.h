// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#ifndef PARAZIT_CONNECTION_ANNOUNCEMENT_H
#define PARAZIT_CONNECTION_ANNOUNCEMENT_H

#include <cstdio>
#include "parazit_geoip_rules.h"

namespace parazit {

inline void MaskConnectionIPv4(const char *address, char (&masked)[32]) {
    std::snprintf(masked, sizeof(masked), "Hidden");
    if (!address) return;
    std::uint32_t ip = 0;
    // Keep IPv6 addresses hidden, including IPv4-mapped IPv6 endpoints.
    if (geoip::parseIPv4(geoip::host(address), ip)) {
        std::snprintf(masked, sizeof(masked), "%u.%u.xxx.xxx",
                      static_cast<unsigned>(ip >> 24u),
                      static_cast<unsigned>((ip >> 16u) & 255u));
    }
}

struct PendingConnectionAnnouncement {
    char message[192];
    bool pending;

    void prepare(bool firstTime, bool bot, const char *name, const char *address,
                 const char *location) {
        pending = firstTime && !bot;
        if (!pending) {
            return;
        }
        char masked[32];
        MaskConnectionIPv4(address, masked);
        if (location && *location) {
            std::snprintf(message, sizeof(message), "^1PA^3RAZ^4IT ^7%s^7 connected from ^3%s ^7(^2%s^7)", name, location, masked);
        } else {
            std::snprintf(message, sizeof(message), "^1PA^3RAZ^4IT ^7%s^7 connected (^2%s^7)", name, masked);
        }
    }

    const char *take() {
        if (!pending) {
            return nullptr;
        }
        pending = false;
        return message;
    }
};

} // namespace parazit

#endif
