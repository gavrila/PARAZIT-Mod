#pragma once
#include <cstddef>
#include <cstdio>
#include <cstring>

// Keep the latest complete map records from a whitespace-separated campaign
// XP history so the result fits maxChars bytes. Each map record consists of
// fieldsPerMap integer tokens. A malformed/truncated record is discarded.
inline void ParazitTrimMapXpHistory(const char* input, char* output, size_t outputSize,
                                    int fieldsPerMap, size_t maxChars) {
    if (!output || outputSize == 0) return;
    output[0] = '\0';
    if (!input || fieldsPerMap <= 0 || outputSize == 1 || maxChars == 0) return;
    if (maxChars > outputSize - 1) maxChars = outputSize - 1;

    const char* starts[256];
    const char* ends[256];
    int count = 0;
    const char* p = input;
    while (*p && count < (int)(sizeof(starts) / sizeof(starts[0]))) {
        while (*p && *p <= ' ') ++p;
        if (!*p) break;
        starts[count] = p;
        while (*p && *p > ' ') ++p;
        ends[count] = p;
        ++count;
    }
    count -= count % fieldsPerMap;
    const int maps = count / fieldsPerMap;
    if (maps <= 0) return;

    // Find the largest suffix of complete maps whose normalized length fits.
    int keepFromMap = maps;
    for (int firstMap = 0; firstMap < maps; ++firstMap) {
        size_t length = 0;
        for (int token = firstMap * fieldsPerMap; token < count; ++token) {
            length += (size_t)(ends[token] - starts[token]);
            if (token + 1 < count) ++length;
        }
        if (length <= maxChars) {
            keepFromMap = firstMap;
            break;
        }
    }
    if (keepFromMap == maps) return;

    char* out = output;
    char* const limit = output + outputSize - 1;
    for (int token = keepFromMap * fieldsPerMap; token < count; ++token) {
        if (out != output && out < limit) *out++ = ' ';
        const size_t length = (size_t)(ends[token] - starts[token]);
        if (length > (size_t)(limit - out)) { output[0] = '\0'; return; }
        std::memcpy(out, starts[token], length);
        out += length;
    }
    *out = '\0';
}

// Append one complete map record (fieldsPerMap space-separated values from
// tokens) while retaining the latest complete records within capacity.
inline void ParazitAppendMapXpHistory(const char* existing, const char* const* tokens,
                                      int fieldsPerMap, char* output, size_t outputSize,
                                      size_t maxChars) {
    if (!output || outputSize == 0) return;
    char prior[1024];
    prior[0] = '\0';
    if (existing && existing != output) {
        std::strncpy(prior, existing, sizeof(prior) - 1);
        prior[sizeof(prior) - 1] = '\0';
    } else if (existing == output && *output) {
        std::strncpy(prior, output, sizeof(prior) - 1);
        prior[sizeof(prior) - 1] = '\0';
    }
    output[0] = '\0';
    if (!tokens || fieldsPerMap <= 0 || outputSize == 1 || maxChars == 0) return;
    if (maxChars > outputSize - 1) maxChars = outputSize - 1;

    char record[512];
    size_t used = 0;
    for (int i = 0; i < fieldsPerMap; ++i) {
        if (!tokens[i]) return;
        const size_t length = std::strlen(tokens[i]);
        if (used + length + (i ? 1u : 0u) >= sizeof(record)) return;
        if (i) record[used++] = ' ';
        std::memcpy(record + used, tokens[i], length);
        used += length;
    }
    record[used] = '\0';
    if (used > maxChars) return;

    char combined[2048];
    if (*prior) {
        const int n = std::snprintf(combined, sizeof(combined), "%s %s", prior, record);
        if (n <= 0 || (size_t)n >= sizeof(combined)) return;
    } else {
        const size_t length = used;
        if (length >= sizeof(combined)) return;
        std::memcpy(combined, record, length + 1);
    }
    ParazitTrimMapXpHistory(combined, output, outputSize, fieldsPerMap,
                            maxChars < sizeof(combined) - 1 ? maxChars : sizeof(combined) - 1);
}
