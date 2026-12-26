#include <bgame/parazit_tinfo_rules.h>
#include <cstdio>
#include <cstdlib>

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

int main() {
    // 64 entries of 26 bytes each: legacy fits 38 entries in 1000 bytes.
    int entries[64];
    for (int i = 0; i < 64; ++i) entries[i] = 26;
    check(ParazitTinfoLegacyCount(entries, 64, 1000) == 38, "legacy prefix bounded to 1000 bytes");
    check(ParazitTinfoLegacyCount(entries, 10, 1000) == 10, "short team fits legacy command");
    check(ParazitTinfoLegacyCount(entries, 0, 1000) == 0, "empty team legacy count");

    int starts[64], items[64];
    const int chunks = ParazitTinfoChunks(entries, 64, starts, items, 64, 976);
    check(chunks == 2, "64 entries split into two chunks");
    check(starts[0] == 0 && items[0] == 37 && starts[1] == 37 && items[1] == 27, "chunk boundaries cover all entries");

    int oversize[3] = {1200, 20, 20};
    check(ParazitTinfoLegacyCount(oversize, 3, 1000) == 0, "oversized leading entry stops legacy prefix");
    const int oversizeChunks = ParazitTinfoChunks(oversize, 3, starts, items, 64, 976);
    check(oversizeChunks == 2 && starts[0] == 0 && items[0] == 1 && starts[1] == 1 && items[1] == 2,
          "oversized entry still makes progress without dropping following entries");

    check(ParazitTinfoChunks(entries, 0, starts, items, 64, 976) == 1 && items[0] == 0,
          "empty team still emits one reset chunk");
    check(ParazitTinfoChunks(nullptr, 5, starts, items, 64, 976) == 1 && items[0] == 0,
          "null entry list handled safely");
    check(ParazitTinfoChunks(entries, 5, nullptr, items, 64, 976) == 0, "null start array rejected");
    check(ParazitTinfoLegacyCount(nullptr, 5, 1000) == 0, "null legacy list rejected");
    std::printf("PASS: team-info legacy truncation and chunk boundaries\n");
    return 0;
}
