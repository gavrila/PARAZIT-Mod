// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#include "../src/game/parazit_geoip_rules.h"
#include <cassert>
#include <initializer_list>
#include <string_view>

using namespace parazit::geoip;

static void put(unsigned char* p, std::uint32_t node) {
    p[0] = static_cast<unsigned char>(node);
    p[1] = static_cast<unsigned char>(node >> 8u);
    p[2] = static_cast<unsigned char>(node >> 16u);
}

int main() {
    std::uint32_t ip = 0;
    assert(ipv4("8.8.4.4:27960", ip) && ip == 0x08080404u);
    assert(ipv4("[::ffff:8.8.4.4]:27960", ip) && ip == 0x08080404u);
    assert(ipv4("::FFFF:8.8.4.4", ip) && ip == 0x08080404u);
    assert(host("2001:db8::1") == "2001:db8::1");
    assert(host("[2001:db8::1]:27960") == "2001:db8::1");
    assert(host("[::1]:27960") == "::1");
    assert(host("1.2.3.4:65536") == "1.2.3.4:65536");
    for (auto s : {"", ".1.2.3", "1..2.3", "1.2.3.", "256.1.1.1",
                   "42949672960.2.3.4", "1.2.3.4:bad", "1.2.3.4:",
                   "1.2.3.4:999999999", "2001:db8::1", "1.2.3.4x"}) {
        assert(!ipv4(s, ip));
    }
    assert(loopback("::1", 0));
    assert(loopback("[::1]:27960", 0));
    assert(loopback("127.0.0.2", 0x7f000002));
    assert(privateNetwork(0xc0a80101));
    assert(privateNetwork(0xac1f0001));
    for (auto bad : {0u, 0x7f000001u, 0x0a000001u, 0xa9fe0001u,
                     0xc0a80101u, 0x64400001u, 0xe0000001u, 0xffffffffu})
        assert(!canLookup(bad));

    unsigned char db[12]{};
    put(db, countryBegin + 184);
    put(db + 3, 1);
    put(db + 6, countryBegin + 225);
    put(db + 9, countryBegin + 51);
    assert(lookup(db, 6, 0x08080404u) == 184);
    assert(lookup(db, 12, 0x81000001u) == 225);
    assert(lookup(db, 12, 0xc8010001u) == 51);
    assert(lookup(db, 11, 0xc8010001u) == unknown);
    assert(lookup(db, 5, 0x08080404u) == unknown);
    assert(lookup(nullptr, 12, 0x08080404u) == unknown);
    assert(lookup(db, maxDatabaseBytes + 1, 0x08080404u) == unknown);
    assert(lookup(db, 12, 0x7f000001u) == unknown);
    for (auto n : {countryBegin, countryBegin + 254, countryBegin + 255, 0u, 0x010000u}) {
        put(db, n);
        assert(lookup(db, 12, 0x08080404u) == unknown);
    }
}
