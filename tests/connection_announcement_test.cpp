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
    expectMessage(state, "^1Probe^7 connected from Romania (198.51.xxx.xxx)");

    state.prepare(false, false, "Probe", "198.51.100.27", "Romania");
    if (state.take() != nullptr) {
        std::abort();
    }

    state.prepare(true, true, "Bot", "198.51.100.27", "Romania");
    if (state.take() != nullptr) {
        std::abort();
    }

    state.prepare(true, false, "Probe", "198.51.100.27", nullptr);
    expectMessage(state, "Probe^7 connected (198.51.xxx.xxx)");
    state.prepare(true, false, "Probe", "127.0.0.1:27960", "the local machine");
    expectMessage(state, "Probe^7 connected from the local machine (127.0.xxx.xxx)");
    state.prepare(true, false, "Probe", "192.168.10.5", "the local network");
    expectMessage(state, "Probe^7 connected from the local network (192.168.xxx.xxx)");

    for (const char *invalid : {"198.51.100.256", "198.51.100.27:bad", "198.51.100.27:65536",
                                "198.51.100.27!", "2001:db8::1", "", "localhost"}) {
        state.prepare(true, false, "Probe", invalid, nullptr);
        expectMessage(state, "Probe^7 connected (Hidden)");
    }

    state.prepare(true, false, "Probe", "198.51.100.27", "Romania");
    state.prepare(false, false, "Probe", "198.51.100.27", "Romania");
    if (state.take() != nullptr) {
        std::abort();
    }
    state.prepare(true, false, "Probe", "198.51.100.27", "Romania");
    expectMessage(state, "Probe^7 connected from Romania (198.51.xxx.xxx)");
}
