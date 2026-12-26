// Offline microbenchmark for server hot-path loop changes and pure guards.
// Build with CMake target parazit_hotpath_benchmark (Release). This does not
// measure engine rendering, network I/O or full game frame time.
#include <bgame/ncs_transport.h>
#include <bgame/parazit_artillery_warning_rules.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr int MaxEntities = 1024;
constexpr int MaxClients = 64;
constexpr int ETMissile = 4;
constexpr int ETBomb = 8;
constexpr int ModLandmine = 1;
constexpr int ModTripMine = 2;
constexpr int ModPoisonGas = 3;
constexpr int WpLandminePgas = 1;
constexpr int WpArty = 2;
constexpr int TeamAxis = 1;
constexpr int TeamAllies = 2;

struct Entity {
    bool inuse;
    int eType;
    int methodOfDeath;
    int poisonGasWeaponType;
    int weapon;
    int teamNum;
    int nextthink;
    float origin[3];
};

struct Counts {
    int landmines[4];
    int tripmines[4];
    bool operator==(const Counts& other) const {
        return !std::memcmp(landmines, other.landmines, sizeof(landmines)) &&
               !std::memcmp(tripmines, other.tripmines, sizeof(tripmines));
    }
};

void LegacyCountTeamExplosives(const Entity* entities, int numEntities, Counts& out) {
    std::memset(&out, 0, sizeof(out));
    for (int team = TeamAxis; team <= TeamAllies; ++team) {
        for (int i = MaxClients; i < numEntities; ++i) {
            const Entity& e = entities[i];
            if (!e.inuse || e.eType != ETMissile) continue;
            switch (e.methodOfDeath) {
                case ModLandmine: break;
                case ModPoisonGas:
                    if (e.poisonGasWeaponType != WpLandminePgas) continue;
                    break;
                default: continue;
            }
            if (e.teamNum % 4 == team && e.teamNum < 4) out.landmines[team]++;
        }
        for (int i = MaxClients; i < numEntities; ++i) {
            const Entity& e = entities[i];
            if (!e.inuse || e.eType != ETBomb || e.methodOfDeath != ModTripMine) continue;
            if (e.teamNum % 4 == team) out.tripmines[team]++;
        }
    }
}

void CombinedCountTeamExplosives(const Entity* entities, int numEntities, Counts& out) {
    std::memset(&out, 0, sizeof(out));
    for (int i = MaxClients; i < numEntities; ++i) {
        const Entity& e = entities[i];
        if (!e.inuse) continue;
        if (e.eType == ETMissile) {
            switch (e.methodOfDeath) {
                case ModLandmine: break;
                case ModPoisonGas:
                    if (e.poisonGasWeaponType != WpLandminePgas) continue;
                    break;
                default: continue;
            }
            if (e.teamNum < 4) {
                const int slot = e.teamNum % 4;
                if (slot == TeamAxis || slot == TeamAllies) out.landmines[slot]++;
            }
        } else if (e.eType == ETBomb && e.methodOfDeath == ModTripMine) {
            const int slot = e.teamNum % 4;
            if (slot == TeamAxis || slot == TeamAllies) out.tripmines[slot]++;
        }
    }
}

bool LegacyArtilleryInZone(const Entity* entities, int numEntities, int levelTime,
                           const float position[3], int team) {
    for (int i = MaxClients; i < numEntities; ++i) {
        const Entity& e = entities[i];
        if (!e.inuse || e.eType != ETMissile || e.weapon != WpArty) continue;
        if (e.teamNum != team) continue;
        if (e.nextthink <= levelTime) continue;
        const float dx = position[0] - e.origin[0];
        const float dy = position[1] - e.origin[1];
        const float dz = position[2] - e.origin[2];
        if (dx * dx + dy * dy + dz * dz <= 650.0f * 650.0f) return true;
    }
    return false;
}

void GatherArtilleryThreats(const Entity* entities, int numEntities, int levelTime,
                            std::vector<parazit::ArtilleryThreat>& threats) {
    threats.clear();
    for (int i = MaxClients; i < numEntities; ++i) {
        const Entity& e = entities[i];
        if (!e.inuse || e.eType != ETMissile || e.weapon != WpArty) continue;
        if (e.nextthink <= levelTime) continue;
        parazit::ArtilleryThreat threat;
        std::memcpy(threat.origin, e.origin, sizeof(threat.origin));
        threat.team = e.teamNum;
        threats.push_back(threat);
    }
}

template <typename Fn>
double MedianMs(Fn fn, int iterations) {
    std::vector<double> samples;
    samples.reserve(iterations);
    for (int i = 0; i < iterations; ++i) {
        const auto start = std::chrono::steady_clock::now();
        fn();
        const auto stop = std::chrono::steady_clock::now();
        samples.push_back(std::chrono::duration<double, std::milli>(stop - start).count());
    }
    std::sort(samples.begin(), samples.end());
    return samples[samples.size() / 2];
}

std::string JsonNumber(double value) {
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.6f", value);
    return buffer;
}

} // namespace

int main(int argc, char** argv) {
    const char* jsonPath = nullptr;
    for (int i = 1; i + 1 < argc; ++i) {
        if (!std::strcmp(argv[i], "--json")) jsonPath = argv[i + 1];
    }

    // Synthetic map-sized entity set: mostly general entities with mines,
    // gas mines, bombs and pending artillery mixed in.
    const int numEntities = MaxEntities;
    std::vector<Entity> entities(numEntities);
    for (int i = 0; i < numEntities; ++i) {
        Entity e{};
        e.inuse = (i % 3) != 0;
        e.eType = (i % 11 == 0) ? ETMissile : (i % 17 == 0) ? ETBomb : 2;
        e.methodOfDeath = (i % 2) ? ModLandmine : (i % 7 == 0) ? ModPoisonGas : ModTripMine;
        e.poisonGasWeaponType = (i % 5 == 0) ? 0 : WpLandminePgas;
        e.weapon = (i % 43 == 0) ? WpArty : 0;
        e.teamNum = i % 4;
        e.nextthink = (i % 2) ? 200000 : 0;
        e.origin[0] = static_cast<float>((i * 37) % 900) - 450.0f;
        e.origin[1] = static_cast<float>((i * 53) % 900) - 450.0f;
        e.origin[2] = 32.0f;
        if (i % 97 == 0) {
            // Pending friendly artillery shells, separate from mine counters.
            e.inuse = true;
            e.eType = ETMissile;
            e.weapon = WpArty;
            e.methodOfDeath = 0;
            e.teamNum = (i / 97) % 2 ? TeamAxis : TeamAllies;
            e.nextthink = 200000;
            e.origin[0] = static_cast<float>((i * 13) % 700) - 350.0f;
            e.origin[1] = static_cast<float>((i * 19) % 700) - 350.0f;
        }
        entities[i] = e;
    }
    const int levelTime = 100000;

    Counts legacy{}, combined{};
    LegacyCountTeamExplosives(entities.data(), numEntities, legacy);
    CombinedCountTeamExplosives(entities.data(), numEntities, combined);
    if (!(legacy == combined)) {
        std::fprintf(stderr, "FAIL: explosive counter implementations disagree\n");
        return 1;
    }

    float positions[MaxClients][3];
    int teams[MaxClients];
    for (int c = 0; c < MaxClients; ++c) {
        positions[c][0] = static_cast<float>((c * 71) % 1000) - 500.0f;
        positions[c][1] = static_cast<float>((c * 29) % 1000) - 500.0f;
        positions[c][2] = 24.0f;
        teams[c] = (c % 2) ? TeamAxis : TeamAllies;
    }

    const int scanIterations = 4000;
    volatile int sink = 0;
    double legacyCountMs = MedianMs([&]() {
        Counts out{};
        LegacyCountTeamExplosives(entities.data(), numEntities, out);
        sink += out.landmines[TeamAxis] + out.tripmines[TeamAllies];
    }, scanIterations);
    double combinedCountMs = MedianMs([&]() {
        Counts out{};
        CombinedCountTeamExplosives(entities.data(), numEntities, out);
        sink += out.landmines[TeamAxis] + out.tripmines[TeamAllies];
    }, scanIterations);

    std::vector<parazit::ArtilleryThreat> threats;
    threats.reserve(numEntities);
    bool legacyHits[MaxClients];
    bool newHits[MaxClients];
    for (int c = 0; c < MaxClients; ++c)
        legacyHits[c] = LegacyArtilleryInZone(entities.data(), numEntities, levelTime, positions[c], teams[c]);
    GatherArtilleryThreats(entities.data(), numEntities, levelTime, threats);
    for (int c = 0; c < MaxClients; ++c)
        newHits[c] = parazit::ArtilleryThreatNear(threats.data(), static_cast<int>(threats.size()),
                                                  positions[c], teams[c], 650.0f * 650.0f);
    for (int c = 0; c < MaxClients; ++c) {
        if (legacyHits[c] != newHits[c]) {
            std::fprintf(stderr, "FAIL: artillery threat cache disagrees for client %d\n", c);
            return 1;
        }
    }

    const int artilleryIterations = 2000;
    double legacyArtilleryMs = MedianMs([&]() {
        int hits = 0;
        for (int c = 0; c < MaxClients; ++c)
            hits += LegacyArtilleryInZone(entities.data(), numEntities, levelTime, positions[c], teams[c]) ? 1 : 0;
        sink += hits;
    }, artilleryIterations);
    double cachedArtilleryMs = MedianMs([&]() {
        GatherArtilleryThreats(entities.data(), numEntities, levelTime, threats);
        int hits = 0;
        for (int c = 0; c < MaxClients; ++c)
            hits += parazit::ArtilleryThreatNear(threats.data(), static_cast<int>(threats.size()),
                                                 positions[c], teams[c], 650.0f * 650.0f) ? 1 : 0;
        sink += hits;
    }, artilleryIterations);

    const int ncsIterations = 200;
    std::string sampleNcs = "models/parazit/weapons/kar98/kar98.md3";
    double ncsMs = MedianMs([&]() {
        int accepted = 0;
        for (int i = 0; i < 10000; ++i)
            accepted += ParazitNcsValueFits(i % 256, sampleNcs.c_str()) ? 1 : 0;
        sink += accepted;
    }, ncsIterations);

    const double legacyCountUs = legacyCountMs * 1000.0;
    const double combinedCountUs = combinedCountMs * 1000.0;
    const double legacyArtUs = legacyArtilleryMs * 1000.0;
    const double cachedArtUs = cachedArtilleryMs * 1000.0;
    const double ncsNsPerCall = ncsMs * 1000000.0 / 10000.0;

    std::printf("PARAZIT hot-path microbenchmark (synthetic entities=%d, clients=%d, artillery_threats=%zu)\n",
                numEntities, MaxClients, threats.size());
    std::printf("explosive_count_4scans: %.3f us/frame\n", legacyCountUs);
    std::printf("explosive_count_single_pass: %.3f us/frame (%.2fx faster)\n",
                combinedCountUs, combinedCountUs > 0.0 ? legacyCountUs / combinedCountUs : 0.0);
    std::printf("artillery_hint_per_client_scan: %.3f us/frame\n", legacyArtUs);
    std::printf("artillery_hint_cached: %.3f us/frame (%.2fx faster)\n",
                cachedArtUs, cachedArtUs > 0.0 ? legacyArtUs / cachedArtUs : 0.0);
    std::printf("ncs_value_validation: %.2f ns/call\n", ncsNsPerCall);

    if (jsonPath) {
#ifdef _MSC_VER
        FILE* file = nullptr;
        if (fopen_s(&file, jsonPath, "wb") != 0) file = nullptr;
#else
        FILE* file = std::fopen(jsonPath, "wb");
#endif
        if (!file) {
            std::fprintf(stderr, "Could not open %s for writing\n", jsonPath);
            return 2;
        }
        std::fprintf(file,
            "{\n"
            "  \"scope\": \"Synthetic offline CPU microbenchmark of server hot-path loop patterns; not full game frame time\",\n"
            "  \"entities\": %d,\n"
            "  \"clients\": %d,\n"
            "  \"artillery_threats\": %zu,\n"
            "  \"explosive_counter\": {\n"
            "    \"legacy_four_scans_us_per_frame\": %s,\n"
            "    \"single_pass_us_per_frame\": %s,\n"
            "    \"speedup_x\": %s,\n"
            "    \"iterations\": %d\n"
            "  },\n"
            "  \"artillery_hint\": {\n"
            "    \"legacy_per_client_scan_us_per_frame\": %s,\n"
            "    \"cached_threats_us_per_frame\": %s,\n"
            "    \"speedup_x\": %s,\n"
            "    \"iterations\": %d\n"
            "  },\n"
            "  \"ncs_value_validation_ns_per_call\": %s,\n"
            "  \"generated_by\": \"tests/parazit_hotpath_benchmark.cpp\"\n"
            "}\n",
            numEntities, MaxClients, threats.size(),
            JsonNumber(legacyCountUs).c_str(), JsonNumber(combinedCountUs).c_str(),
            JsonNumber(combinedCountUs > 0.0 ? legacyCountUs / combinedCountUs : 0.0).c_str(), scanIterations,
            JsonNumber(legacyArtUs).c_str(), JsonNumber(cachedArtUs).c_str(),
            JsonNumber(cachedArtUs > 0.0 ? legacyArtUs / cachedArtUs : 0.0).c_str(), artilleryIterations,
            JsonNumber(ncsNsPerCall).c_str());
        fclose(file);
    }
    return 0;
}
