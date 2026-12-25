#include <game/przac/jpeg_validation.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

static std::vector<uint8_t> FromHex(const char* hex) {
    std::vector<uint8_t> out;
    const size_t length = std::strlen(hex);
    for (size_t i = 0; i + 1 < length; i += 2) {
        auto nibble = [](char c) -> unsigned {
            if (c >= '0' && c <= '9') return static_cast<unsigned>(c - '0');
            if (c >= 'a' && c <= 'f') return static_cast<unsigned>(c - 'a' + 10);
            return static_cast<unsigned>(c - 'A' + 10);
        };
        out.push_back(static_cast<uint8_t>((nibble(hex[i]) << 4) | nibble(hex[i + 1])));
    }
    return out;
}

int main() {
    using przac::jpeg::valid;
    check(!valid(nullptr, 0), "null buffer rejected");
    check(!valid("", 0), "empty buffer rejected");
    const uint8_t tiny[] = {0xff, 0xd8};
    check(!valid(tiny, sizeof(tiny)), "SOI-only buffer rejected");

    // Valid 1x1 baseline JPEG generated for this test.
    const std::vector<uint8_t> jpeg = FromHex(
        "ffd8ffe000104a46494600010100000100010000ffdb004300100b0c0e0c0a100e0d0e1211101318281a181616183123251d283a333d3c3933383740485c4e404457453738506d51575f626768673e4d71797064785c656763ffdb0043011112121815182f1a1a2f634238426363636363636363636363636363636363636363636363636363636363636363636363636363636363636363636363636363ffc00011080001000103012200021101031101ffc4001f0000010501010101010100000000000000000102030405060708090a0bffc400b5100002010303020403050504040000017d01020300041105122131410613516107227114328191a1082342b1c11552d1f02433627282090a161718191a25262728292a3435363738393a434445464748494a535455565758595a636465666768696a737475767778797a838485868788898a92939495969798999aa2a3a4a5a6a7a8a9aab2b3b4b5b6b7b8b9bac2c3c4c5c6c7c8c9cad2d3d4d5d6d7d8d9dae1e2e3e4e5e6e7e8e9eaf1f2f3f4f5f6f7f8f9faffc4001f0100030101010101010101010000000000000102030405060708090a0bffc400b51100020102040403040705040400010277000102031104052131061241510761711322328108144291a1b1c109233352f0156272d10a162434e125f11718191a262728292a35363738393a434445464748494a535455565758595a636465666768696a737475767778797a82838485868788898a92939495969798999aa2a3a4a5a6a7a8a9aab2b3b4b5b6b7b8b9bac2c3c4c5c6c7c8c9cad2d3d4d5d6d7d8d9dae2e3e4e5e6e7e8e9eaf2f3f4f5f6f7f8f9faffda000c03010002110311003f00c6a28a2b88f40fffd9");
    check(jpeg.size() == 632, "fixture size");
    check(valid(jpeg.data(), jpeg.size()), "valid baseline JPEG accepted");

    // Malformed/truncated mutations must all be rejected without reading out of bounds.
    for (size_t length = 0; length < jpeg.size(); ++length) {
        check(!valid(jpeg.data(), length), "truncated JPEG rejected");
    }
    auto corrupt = jpeg;
    corrupt[0] = 0x00;
    check(!valid(corrupt.data(), corrupt.size()), "bad SOI rejected");
    corrupt = jpeg;
    corrupt.back() = 0x00;
    check(!valid(corrupt.data(), corrupt.size()), "missing EOI rejected");
    corrupt = jpeg;
    corrupt[3] = 0x00;
    check(!valid(corrupt.data(), corrupt.size()), "bad APP0 marker rejected");
    corrupt = jpeg;
    corrupt[20] = corrupt[21] = 0xff;
    check(!valid(corrupt.data(), corrupt.size()), "oversized segment length rejected");

    // Oversized input rejected before scanning (bounded 2 MiB limit).
    std::vector<uint8_t> oversized(2u * 1024u * 1024u + 1u, 0);
    oversized[0] = 0xff;
    oversized[1] = 0xd8;
    check(!valid(oversized.data(), oversized.size()), "oversized input rejected");

    // Structured malformed marker streams (fill bytes, zero markers, bad lengths, restart markers).
    const std::vector<std::vector<uint8_t>> malformed = {
        {0xff, 0xd8, 0xff, 0x00, 0x00, 0x02, 0xff, 0xd9},
        {0xff, 0xd8, 0xff, 0xff, 0xff, 0xd8, 0xff, 0xd9},
        {0xff, 0xd8, 0xff, 0xe0, 0x00, 0x00, 0xff, 0xd9},
        {0xff, 0xd8, 0xff, 0xdb, 0x00, 0x02, 0xff, 0xd9},
        {0xff, 0xd8, 0xff, 0xda, 0x00, 0x06, 0x01, 0x01, 0x00, 0x00, 0x3f, 0x00, 0xff, 0xd9},
        {0xff, 0xd8, 0xff, 0xc0, 0x00, 0x08, 0x08, 0x00, 0x00, 0x00, 0x01, 0x01, 0x11, 0x00, 0xff, 0xd9},
        {0xff, 0xd8, 0xff, 0xd9, 0x00}
    };
    for (const auto& sample : malformed) check(!valid(sample.data(), sample.size()), "malformed marker stream rejected");

    // Deterministic fuzz: random and SOI-prefixed malformed streams must not crash or be accepted.
    uint32_t state = 0x12345678u;
    auto next = [&state]() {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return state;
    };
    for (int iteration = 0; iteration < 5000; ++iteration) {
        const size_t length = 2 + (next() % 2046);
        std::vector<uint8_t> data(length, 0);
        for (size_t i = 0; i < length; ++i) data[i] = static_cast<uint8_t>(next() & 0xff);
        if ((iteration & 1) != 0) {
            data[0] = 0xff;
            data[1] = 0xd8;
        }
        const bool accepted = valid(data.data(), data.size());
        check(!accepted, "fuzzed malformed stream rejected");
    }
    // A valid JPEG with only metadata/appended bytes after EOI must remain rejected.
    auto appended = jpeg;
    appended.push_back(0x00);
    check(!valid(appended.data(), appended.size()), "trailing bytes after EOI rejected");

    std::printf("PASS: PRZAC JPEG structural validator fuzz and malformed input bounds\n");
    return 0;
}
