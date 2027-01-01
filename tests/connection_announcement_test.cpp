// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#include <game/parazit_connection_announcement.h>
#include <game/parazit_geoip_names.h>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

static void expectMessage(parazit::PendingConnectionAnnouncement &state, const char *expected) {
    const char *message = state.take();
    if (!message || std::strcmp(message, expected) != 0 || state.take() != nullptr) {
        std::abort();
    }
}

int main() {
    const struct { unsigned int id; const char *name; } countries[] = {
        {51, "Cuba"}, {183, "Reunion"}, {184, "Romania"}, {225, "United States"}
    };
    for (const auto &country : countries) {
        const auto *name = parazit::legacyGeoIPCountryName(country.id);
        if (!name || std::strcmp(name, country.name) != 0) {
            std::abort();
        }
    }
    for (const auto id : {0u, 254u, 255u}) {
        if (parazit::legacyGeoIPCountryName(id)) {
            std::abort();
        }
    }

    parazit::PendingConnectionAnnouncement state{};
    if (state.take() != nullptr) {
        std::abort();
    }

    state.prepare(true, false, "^1Probe", "198.51.100.27:27960", parazit::legacyGeoIPCountryName(184));
    expectMessage(state, "^1PA^3RAZ^4IT ^7^1Probe^7 connected from ^3Romania ^7(^2198.51.xxx.xxx^7)");

    state.prepare(false, false, "Probe", "198.51.100.27", "Romania");
    if (state.take() != nullptr) {
        std::abort();
    }

    state.prepare(true, true, "Bot", "198.51.100.27", "Romania");
    if (state.take() != nullptr) {
        std::abort();
    }

    state.prepare(true, false, "Probe", "198.51.100.27", nullptr);
    expectMessage(state, "^1PA^3RAZ^4IT ^7Probe^7 connected (^2198.51.xxx.xxx^7)");
    state.prepare(true, false, "Probe", "127.0.0.1:27960", "the local machine");
    expectMessage(state, "^1PA^3RAZ^4IT ^7Probe^7 connected from ^3the local machine ^7(^2127.0.xxx.xxx^7)");
    state.prepare(true, false, "Probe", "192.168.10.5", "the local network");
    expectMessage(state, "^1PA^3RAZ^4IT ^7Probe^7 connected from ^3the local network ^7(^2192.168.xxx.xxx^7)");

    for (const char *invalid : {"198.51.100.256", "198.51.100.27:bad", "198.51.100.27:65536",
                                "198.51.100.27!", "2001:db8::1", "", "localhost",
                                "0000000000000.1.1.1", "::ffff:198.51.100.27"}) {
        state.prepare(true, false, "Probe", invalid, nullptr);
        expectMessage(state, "^1PA^3RAZ^4IT ^7Probe^7 connected (^2Hidden^7)");
    }

    state.prepare(true, false, "Probe", nullptr, nullptr);
    expectMessage(state, "^1PA^3RAZ^4IT ^7Probe^7 connected (^2Hidden^7)");

    state.prepare(true, false, "Probe", "198.51.100.27", "Romania");
    state.prepare(false, false, "Probe", "198.51.100.27", "Romania");
    if (state.take() != nullptr) {
        std::abort();
    }
    state.prepare(true, false, "Probe", "198.51.100.27", "Romania");
    expectMessage(state, "^1PA^3RAZ^4IT ^7Probe^7 connected from ^3Romania ^7(^2198.51.xxx.xxx^7)");
}
