#ifndef PARAZIT_CONNECTION_ANNOUNCEMENT_H
#define PARAZIT_CONNECTION_ANNOUNCEMENT_H

#include <cstdio>

namespace parazit {

inline bool ReadConnectionAddressNumber(const char *&cursor, unsigned int limit, unsigned int &value) {
    if (*cursor < '0' || *cursor > '9') {
        return false;
    }
    value = 0;
    do {
        value = value * 10 + (*cursor++ - '0');
        if (value > limit) {
            return false;
        }
    } while (*cursor >= '0' && *cursor <= '9');
    return true;
}

inline void MaskConnectionIPv4(const char *address, char (&masked)[32]) {
    std::snprintf(masked, sizeof(masked), "Hidden");
    unsigned int octets[4];
    for (int i = 0; i < 4; ++i) {
        if ((i != 0 && *address++ != '.') ||
            !ReadConnectionAddressNumber(address, 255, octets[i])) {
            return;
        }
    }
    if (*address == ':') {
        unsigned int port;
        ++address;
        if (!ReadConnectionAddressNumber(address, 65535, port)) {
            return;
        }
    }
    if (*address == '\0') {
        std::snprintf(masked, sizeof(masked), "%u.%u.xxx.xxx", octets[0], octets[1]);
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
