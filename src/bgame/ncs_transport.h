#pragma once
#include <cstdio>
#include <cstring>

// ET reliable commands permit 1022 payload bytes, excluding the terminator.
inline bool ParazitReliableCommandFits(const char* command) {
    return command && std::strlen(command) <= 1022u;
}

// ncsblock/ncsack epoch. Client and server parsers require a positive epoch;
// a map started at levelTime 0 keeps startTime 0, so add one everywhere.
inline int ParazitNcsEpoch(int startTime) {
    return startTime >= 0 ? startTime + 1 : 1;
}

// A single NCS entry is sent as: ncs <index> "<value>"
// Reject quoting/control characters and values that would make the complete
// command exceed the engine's reliable command payload limit.
inline bool ParazitNcsValueFits(int index, const char* value) {
    if (index < 0 || !value) return false;
    // One pass validates quoting/control characters and measures the value.
    size_t length = 0;
    for (const char* p = value; *p; ++p, ++length) {
        const unsigned char c = static_cast<unsigned char>(*p);
        if (c == '"' || c < 0x20 || c == 0x7f) return false;
    }
    // Printed length of "ncs <index> \"" without formatting a prefix on every
    // entry during a full NCS resync.
    size_t digits = 1;
    for (unsigned n = (unsigned)index; n >= 10u; n /= 10u) ++digits;
    return length <= 1022u - (4u + digits + 2u) - 1u;
}

// Validate a quoted XCS value for a given command prefix (e.g. "xcs 1 \"").
// Values containing quotes, control bytes or line breaks could inject reliable commands.
inline bool ParazitReliableValueFits(const char* prefix, const char* value) {
    if (!prefix || !value) return false;
    for (const char* p = value; *p; ++p) {
        const unsigned char c = static_cast<unsigned char>(*p);
        if (c == '"' || c < 0x20 || c == 0x7f) return false;
    }
    const size_t prefixLength = std::strlen(prefix);
    const size_t valueLength = std::strlen(value);
    if (prefixLength > 1022u || valueLength > 1022u) return false;
    const size_t total = prefixLength + valueLength + 1u;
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
