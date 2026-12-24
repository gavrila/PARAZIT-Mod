#pragma once
#include <cstdio>
#include <cstring>

// ET reliable commands permit 1022 payload bytes, excluding the terminator.
inline bool ParazitReliableCommandFits(const char* command) {
    return command && std::strlen(command) <= 1022u;
}

// A single NCS entry is sent as: ncs <index> "<value>"
// Reject quoting/control characters and values that would make the complete
// command exceed the engine's reliable command payload limit.
inline bool ParazitNcsValueFits(int index, const char* value) {
    if (index < 0 || !value || std::strpbrk(value, "\"\r\n")) return false;
    char prefix[32];
    const int size = std::snprintf(prefix, sizeof(prefix), "ncs %d \"", index);
    return size > 0 && size < (int)sizeof(prefix) &&
        std::strlen(value) <= 1022u - (unsigned)size - 1u;
}

// Validate a quoted XCS value for a given command prefix (e.g. "xcs 1 \"").
// Values containing quotes or line breaks could inject reliable commands.
inline bool ParazitReliableValueFits(const char* prefix, const char* value) {
    if (!prefix || !value || std::strpbrk(value, "\"\r\n")) return false;
    const size_t total = std::strlen(prefix) + std::strlen(value) + 1u;
    return total <= 1022u;
}

// Request IDs use the low 30 bits of the server message number, plus one.
inline bool ParazitNcsNewRequest(int request, int previous) {
    if (request <= 0 || request > 0x40000000) return false;
    if (!previous) return true;
    const unsigned delta = ((unsigned)request - (unsigned)previous) & 0x3fffffffu;
    return delta != 0 && delta < 0x20000000u;
}

inline int ParazitNcsParseRequest(const char* text) {
    if (!text || !*text) return -1;
    unsigned value = 0;
    for (const char* p = text; *p; ++p) {
        if (*p < '0' || *p > '9' || value > 0x40000000u / 10u) return -1;
        value = value * 10u + (unsigned)(*p - '0');
        if (value > 0x40000000u) return -1;
    }
    return value ? (int)value : -1;
}

inline bool ParazitNcsRetryAck(int now, int& previous, int& retries) {
    if (retries >= 3 || (unsigned)now - (unsigned)previous < 2000u) return false;
    previous = now;
    ++retries;
    return true;
}
