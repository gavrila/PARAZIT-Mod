#pragma once

// Layout helpers for bounded team-info commands. A full 64-slot team exceeds
// the engine's 1022-byte reliable command limit, so the server sends a bounded
// legacy prefix or ordered chunks for clients advertising parazit_tinfo=1.

inline int ParazitTinfoLegacyCount(const int* entryLengths, int count, int budget = 1000) {
    if (!entryLengths || count <= 0 || budget <= 0) return 0;
    int total = 0;
    int used = 0;
    for (int i = 0; i < count; ++i) {
        if (entryLengths[i] < 0 || used + entryLengths[i] > budget) break;
        used += entryLengths[i];
        ++total;
    }
    return total;
}

// Fills chunk start indices and item counts; always returns at least one chunk
// so an empty team still emits a reset message for capable clients.
inline int ParazitTinfoChunks(const int* entryLengths, int count, int* starts, int* items,
                              int capacity, int budget = 976) {
    if (!starts || !items || capacity <= 0) return 0;
    if (!entryLengths || count <= 0) {
        starts[0] = 0;
        items[0] = 0;
        return 1;
    }
    int chunks = 0;
    int pos = 0;
    while (pos < count && chunks < capacity) {
        const int start = pos;
        int used = 0;
        while (pos < count) {
            const int length = entryLengths[pos];
            if (length < 0 || used + length > budget) break;
            used += length;
            ++pos;
        }
        if (pos == start) ++pos; // Oversized single entry still makes progress.
        starts[chunks] = start;
        items[chunks] = pos - start;
        ++chunks;
    }
    return chunks;
}
