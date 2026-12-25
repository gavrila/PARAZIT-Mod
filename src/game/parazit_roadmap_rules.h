// PARAZIT-Mod 3.5.0-3.6.0 pure gameplay/progression rules.
// Header-only so the same logic is covered by standalone regression tests.
#ifndef GAME_PARAZIT_ROADMAP_RULES_H
#define GAME_PARAZIT_ROADMAP_RULES_H

#include <cstdint>
#include <cstddef>
#include <string>

namespace parazit {
namespace roadmap {

inline int ClampInt(int value, int low, int high) {
    return value < low ? low : (value > high ? high : value);
}

// 0 or negative keeps the historical +1 (<50 damage) / +2 (>=50 damage) assist
// reward. A positive value configures a fixed reward capped to 1-50.
inline int AssistXp(int damage, int configured) {
    if (damage <= 0) return 0;
    if (configured > 0) return ClampInt(configured, 1, 50);
    return damage < 50 ? 1 : 2;
}

// Returns XP when the kill count reaches a configured streak interval.
inline int KillstreakReward(int kills, int every, int xp) {
    if (kills <= 0 || every <= 0 || xp <= 0) return 0;
    if (kills % ClampInt(every, 1, 100) != 0) return 0;
    return ClampInt(xp, 1, 100);
}

inline bool SquadBonusEligible(int distanceSquared, int radius) {
    if (distanceSquared < 0 || radius <= 0) return false;
    const int64_t r = ClampInt(radius, 64, 4096);
    return int64_t(distanceSquared) <= r * r;
}

// Deterministic season identifier shared by server and web tooling.
inline int64_t SeasonIndex(int64_t now, int durationDays) {
    if (now <= 0) return 0;
    const int days = ClampInt(durationDays, 1, 3650);
    return now / (int64_t(days) * 86400);
}

inline std::string SeasonId(int64_t now, int durationDays) {
    return "S" + std::to_string(SeasonIndex(now, durationDays));
}

inline int ClampElo(int elo) { return ClampInt(elo, 100, 5000); }

// Returns the new rating. kFactor is clamped to 1-128.
inline int UpdatedElo(int rating, int opponentRating, bool won, int kFactor) {
    rating = ClampElo(rating);
    opponentRating = ClampElo(opponentRating);
    const int k = ClampInt(kFactor, 1, 128);
    // Elo expected score using 10^((opponent - rating) / 400). The exponent is
    // computed with a bounded Taylor series so the same header works in the
    // game module and in minimal regression hosts.
    double diff = double(opponentRating - rating) / 400.0;
    // 10^diff using integer-friendly approximation of exp(ln(10)*diff).
    double tenPow = 1.0;
    const double x = diff * 2.302585092994046;
    if (x > 20.0) tenPow = 485165195.0;
    else if (x < -20.0) tenPow = 0.000002;
    else {
        // Taylor series for exp(x) is stable in [-20,20]; 24 terms suffice.
        double term = 1.0, sum = 1.0;
        for (int i = 1; i < 24; ++i) { term *= x / i; sum += term; }
        tenPow = sum;
    }
    const double expectedWin = 1.0 / (1.0 + tenPow);
    const double score = won ? 1.0 : 0.0;
    const int delta = static_cast<int>((k * (score - expectedWin) >= 0 ?
        k * (score - expectedWin) + 0.5 : k * (score - expectedWin) - 0.5));
    return ClampElo(rating + delta);
}

inline int MasteryLevel(int64_t kills) {
    static const int64_t thresholds[] = {10, 50, 150, 500, 1500, 5000, 15000};
    int level = 0;
    for (int64_t threshold : thresholds) {
        if (kills >= threshold) ++level;
        else break;
    }
    return level;
}

inline const char* MasteryTitle(int level) {
    switch (ClampInt(level, 0, 7)) {
        case 0: return "Recruit";
        case 1: return "Bronze";
        case 2: return "Silver";
        case 3: return "Gold";
        case 4: return "Platinum";
        case 5: return "Diamond";
        case 6: return "Master";
        default: return "Legend";
    }
}

// Extract a simple leading clan tag such as [PRZ], {PRZ} or (PRZ). ET color
// prefixes are ignored; only bounded printable tag characters are returned.
inline std::string ExtractClanTag(const std::string& name) {
    std::string clean;
    for (size_t i = 0; i < name.size() && clean.size() < 64; ++i) {
        unsigned char c = static_cast<unsigned char>(name[i]);
        if (c == '^' && i + 1 < name.size()) { ++i; continue; }
        if (c < 32 || c == 127 || c == '"' || c == '\\' || c == ';') continue;
        clean.push_back(static_cast<char>(c));
    }
    size_t i = 0;
    while (i < clean.size() && clean[i] == ' ') ++i;
    if (i >= clean.size()) return std::string();
    char open = clean[i];
    char close = open == '[' ? ']' : open == '{' ? '}' : open == '(' ? ')' : 0;
    if (!close) return std::string();
    std::string tag;
    for (size_t j = i + 1; j < clean.size() && tag.size() < 16; ++j) {
        char c = clean[j];
        if (c == close) return tag.empty() ? std::string() : tag;
        const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                        (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.';
        if (!ok) return std::string();
        tag.push_back(c);
    }
    return std::string();
}

inline int WeatherType(int configured) {
    return configured == 1 || configured == 2 ? configured : 0;
}

inline bool ValidMapRating(int rating) { return rating >= 1 && rating <= 5; }

inline int RankFromElo(int elo) {
    elo = ClampElo(elo);
    if (elo < 900) return 1;
    if (elo < 1050) return 2;
    if (elo < 1200) return 3;
    if (elo < 1350) return 4;
    if (elo < 1500) return 5;
    if (elo < 1700) return 6;
    if (elo < 1900) return 7;
    return 8;
}

inline const char* RankName(int elo) {
    static const char* const names[] = {
        "Recruit", "Private", "Corporal", "Sergeant", "Lieutenant",
        "Captain", "Major", "General"
    };
    return names[ClampInt(RankFromElo(elo), 1, 8) - 1];
}

inline const char* WeatherEffectString(int type) {
    if (type == 1) return "T=RAIN,B=5 10,C=0.5,G=0.5 2,BV=50 50,GV=200 200,W=1 2,D=1000";
    if (type == 2) return "T=SNOW,B=5 10,C=0.5,G=0.3 2,BV=20 30,GV=25 40,W=3 5,D=2000";
    return "";
}

} // namespace roadmap
} // namespace parazit

#endif // GAME_PARAZIT_ROADMAP_RULES_H
