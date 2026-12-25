#include <game/parazit_roadmap_rules.h>
#include <game/parazit_discord_rules.h>
#include <cstdio>
#include <cstdlib>
#include <string>

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

int main() {
    using namespace parazit::roadmap;
    check(ClampInt(-5, 0, 10) == 0 && ClampInt(50, 0, 10) == 10 && ClampInt(4, 0, 10) == 4, "clamp");
    check(AssistXp(0, 0) == 0, "no assist without damage");
    check(AssistXp(49, 0) == 1 && AssistXp(50, 0) == 2, "legacy assist thresholds");
    check(AssistXp(10, 7) == 7 && AssistXp(10, 500) == 50 && AssistXp(10, -3) == 1, "configured assist clamped");
    check(KillstreakReward(0, 5, 3) == 0 && KillstreakReward(4, 5, 3) == 0, "killstreak non-multiple");
    check(KillstreakReward(5, 5, 3) == 3 && KillstreakReward(10, 5, 200) == 100, "killstreak reward clamped");
    check(KillstreakReward(10, 5, 0) == 0, "killstreak disabled at zero xp");
    check(SquadBonusEligible(512 * 512, 512) && !SquadBonusEligible(512 * 512 + 1, 512), "squad radius boundary");
    check(!SquadBonusEligible(-1, 512) && !SquadBonusEligible(1, 0), "squad invalid inputs");
    check(SeasonIndex(0, 30) == 0 && SeasonIndex(29 * 86400, 30) == 0, "season bounds");
    check(SeasonIndex(30 * 86400, 30) == 1 && SeasonId(30 * 86400 + 5, 30) == "S1", "season id");
    check(SeasonId(123456, 0) == "S" + std::to_string(123456 / 86400), "season duration clamped to 1");
    check(UpdatedElo(1000, 1000, true, 32) == 1016 && UpdatedElo(1000, 1000, false, 32) == 984, "elo equal");
    check(UpdatedElo(1000, 1000, true, 0) == 1001, "elo k clamped");
    check(UpdatedElo(1000, 1500, true, 32) - 1000 > UpdatedElo(1500, 1000, true, 32) - 1500,
          "elo underdog gains more");
    check(UpdatedElo(5000, 100, true, 32) <= 5000 && UpdatedElo(100, 5000, false, 32) >= 100, "elo clamps");
    check(MasteryLevel(0) == 0 && MasteryLevel(9) == 0 && MasteryLevel(10) == 1 &&
          MasteryLevel(50) == 2 && MasteryLevel(5000) == 6 && MasteryLevel(20000) == 7, "mastery levels");
    check(std::string(MasteryTitle(0)) == "Recruit" && std::string(MasteryTitle(7)) == "Legend", "mastery titles");
    check(ExtractClanTag("^1[PRZ] ^7Gavrila") == "PRZ", "clan tag with color prefix");
    check(ExtractClanTag("^2{Clan_1} Player") == "Clan_1", "clan tag braces");
    check(ExtractClanTag("(ABC) x") == "ABC", "clan tag parens");
    check(ExtractClanTag("NoTag Player").empty(), "no clan tag");
    check(ExtractClanTag("[bad tag] x").empty() && ExtractClanTag("[too_long_clan_tag_x] x").empty(), "invalid clan tag");
    check(WeatherType(0) == 0 && WeatherType(1) == 1 && WeatherType(2) == 2 && WeatherType(9) == 0, "weather type");
    check(std::string(WeatherEffectString(1)).find("RAIN") != std::string::npos &&
          std::string(WeatherEffectString(2)).find("SNOW") != std::string::npos &&
          std::string(WeatherEffectString(0)).empty(), "weather effects");
    check(ValidMapRating(1) && ValidMapRating(5) && !ValidMapRating(0) && !ValidMapRating(6), "map rating");
    check(RankFromElo(800) == 1 && RankFromElo(2000) == 8 && std::string(RankName(1000)) == "Private", "rank tiers");

    using namespace parazit::discord;
    check(EventEnabled(EventKill | EventJoin, EventKill) && !EventEnabled(EventKill, EventLeave), "event bits");
    check(JsonEscape("a\"b\\c\nd") == "a\\\"b\\\\c\\nd", "json escape");
    const std::string payload = BuildPayload("hello \"world\"");
    check(payload.find("\"content\":\"hello \\\"world\\\"\"") != std::string::npos, "payload content");
    check(payload.find("\"allowed_mentions\":{\"parse\":[]}") != std::string::npos, "payload mentions blocked");
    check(ValidWebhookUrl("https://discord.com/api/webhooks/123/abc"), "discord https webhook");
    check(ValidWebhookUrl("https://canary.discord.com/api/webhooks/1/x"), "canary webhook");
    check(!ValidWebhookUrl("https://discord.com/api/other"), "discord non-webhook path");
    check(!ValidWebhookUrl("http://discord.com/api/webhooks/1/x"), "plain http discord rejected");
    check(!ValidWebhookUrl("https://evil.example/api/webhooks/1/x"), "foreign host rejected");
    check(ValidWebhookUrl("http://127.0.0.1:8080/hook") && ValidWebhookUrl("http://localhost:9000/webhook"),
          "loopback mock allowed");
    check(!ValidWebhookUrl("http://127.0.0.1:8080/hook with space"), "whitespace rejected");
    check(!ValidWebhookUrl(""), "empty url rejected");
    check(BackoffMs(0, 500, 30000) == 500 && BackoffMs(1, 500, 30000) == 1000 &&
          BackoffMs(10, 500, 30000) == 30000, "backoff");
    check(ShouldRetry(429) && ShouldRetry(500) && ShouldRetry(0) && !ShouldRetry(204) && !ShouldRetry(400), "retry policy");
    check(RetryAfterMs("1.5") == 1500 && RetryAfterMs("120") == 60000 && RetryAfterMs("bad") == 0 &&
          RetryAfterMs("-1") == 0, "retry-after parse");
    check(NextSendTime(1000, 1500, 1200) == 2200 && NextSendTime(1000, 2500, 1200) == 0 &&
          NextSendTime(0, 2500, 1200) == 0, "rate limiter timing");
    std::printf("PASS: roadmap rules and discord rules\n");
    return 0;
}
