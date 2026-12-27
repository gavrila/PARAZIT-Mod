#include <game/parazit_roadmap_rules.h>
#include <game/parazit_stats_schedule.h>
#include <game/parazit_antiwarp_rules.h>
#include <list>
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
    std::list<int> commands;
    for (int i = 0; i < 10000; ++i) parazit::antiwarp::PushBounded(commands, i, 512);
    check(commands.size() == 512 && commands.front() == 9488 && commands.back() == 9999,
          "antiwarp queue remains bounded and preserves newest input");
    check(parazit::antiwarp::AccountForVelocity(0, 81*81) == 1, "account for inertial movement");
    check(parazit::antiwarp::AccountForVelocity(0, 80*80) == 0, "stationary velocity threshold");
    check(parazit::antiwarp::AccountForVelocity(.5f, 100000) == .5f, "preserve real input scale");
    check(!parazit::antiwarp::CanSplit(0, 20) && !parazit::antiwarp::CanSplit(1, 0) &&
          parazit::antiwarp::CanSplit(1, 10), "safe antiwarp split budget");
    parazit::StatisticsFlushSchedule schedule;
    check(!schedule.due(500), "first frame must not flush");
    check(!schedule.due(500 + 3599999u), "no periodic write before one hour");
    check(schedule.due(500 + 3600000u), "periodic write at one hour");
    schedule.complete(500 + 3600000u, false);
    check(!schedule.due(500 + 3659999u), "lock retry backoff");
    check(schedule.due(500 + 3660000u), "retry after one minute");
    schedule.complete(UINT32_MAX - 100, true);
    check(!schedule.due(100), "clock wrap does not trigger a write");
    check(schedule.due(3600000u), "clock wrap still permits hourly flush");
    check(parazit::addPendingStatistic(8, 4) == 12, "profile includes pending totals");
    check(parazit::addPendingStatistic(INT64_MAX - 2, 4) == INT64_MAX, "saturating counter");
    check(parazit::addPendingStatistic(5, -1) == 5, "invalid negative pending counter");
    parazit::StatisticsReadGate readGate;
    check(readGate.allow(0), "first read accepted even at clock zero");
    check(!readGate.allow(0) && !readGate.allow(1999), "repeat reads throttled across commands");
    check(readGate.allow(2000), "read permitted after interval");
    readGate = {};
    check(readGate.allow(UINT32_MAX - 1000), "new client gets clean gate");
    check(!readGate.allow(100), "read gate wrap before interval");
    check(readGate.allow(999), "read gate wrap at interval boundary");
    struct MockWeapon {
        std::string weapon;
        int64_t kills = 0, headshots = 0, hits = 0, shots = 0;
    };
    std::vector<MockWeapon> rows = {{"MP40", 21, 5, 90, 150}, {"THOMPSON", 25, 4, 100, 160}};
    parazit::mergePendingWeapon(rows, "MP40", MockWeapon{"", 7, 2, 8, 10});
    parazit::mergePendingWeapon(rows, "STEN", MockWeapon{"", 30, 1, 60, 120});
    parazit::mergePendingWeapon(rows, "KNIFE", MockWeapon{});
    check(rows.size() == 3, "insert nonempty pending weapon only");
    parazit::rankPendingWeapons(rows, 2);
    check(rows.size() == 2 && rows[0].weapon == "STEN" && rows[1].weapon == "MP40",
          "pending new and existing weapons can enter top rows");
    check(rows[1].kills == 28 && rows[1].headshots == 7 && rows[1].hits == 98 && rows[1].shots == 160,
          "pending weapon counters merged exactly once");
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
    // Exhaustive mask 0..127: every bit position maps to exactly one event.
    const int bits[7] = {EventKill, EventJoin, EventLeave, EventMatchStart, EventMatchEnd, EventChat, EventAudit};
    for (int mask = 0; mask <= 127; ++mask) {
        int enabled = 0;
        for (int bit : bits) if (EventEnabled(mask, bit)) ++enabled;
        check(enabled <= 7, "mask never enables unknown bits");
        check(EventEnabled(mask, EventKill) == ((mask & 1) != 0), "mask bit 0 kill");
        check(EventEnabled(mask, EventJoin) == ((mask & 2) != 0), "mask bit 1 join");
        check(EventEnabled(mask, EventLeave) == ((mask & 4) != 0), "mask bit 2 leave");
        check(EventEnabled(mask, EventMatchStart) == ((mask & 8) != 0), "mask bit 3 match start");
        check(EventEnabled(mask, EventMatchEnd) == ((mask & 16) != 0), "mask bit 4 match end");
        check(EventEnabled(mask, EventChat) == ((mask & 32) != 0), "mask bit 5 chat");
        check(EventEnabled(mask, EventAudit) == ((mask & 64) != 0), "mask bit 6 audit");
    }
    check(EventAll == 127, "EventAll covers bits 0..6");
    // Unicode, ET color codes, mentions and quotes survive JSON encoding.
    const std::string unicode = BuildPayload("^1PA^3RAZ^4IT^2 \xc5\x9fi\xc8\x9b \xe2\x9c\x93 @everyone \"quoted\"\\path\n");
    check(unicode.find("allowed_mentions") != std::string::npos, "mention suppression present");
    check(unicode.find("^1PA^3RAZ^4IT^2") != std::string::npos, "ET color codes preserved");
    check(unicode.find("\xc5\x9fi\xc8\x9b") != std::string::npos && unicode.find("\xe2\x9c\x93") != std::string::npos,
          "UTF-8 content preserved as valid JSON bytes");
    check(unicode.find("\\\"quoted\\\"") != std::string::npos && unicode.find("\\\\path\\n") != std::string::npos,
          "quotes backslash newline escaped");
    check(unicode.find("@everyone") != std::string::npos, "content keeps mention text but parse is disabled");
    check(JsonEscape("a\"b\\c\nd") == "a\\\"b\\\\c\\nd", "json escape");
    const std::string payload = BuildPayload("hello \"world\"");
    check(payload.find("\"content\":\"hello \\\"world\\\"\"") != std::string::npos, "payload content");
    check(payload.find("\"allowed_mentions\":{\"parse\":[]}") != std::string::npos, "payload mentions blocked");
    const std::string forum = BuildPayload("forum message", "PARAZIT-Mod", "[PARAZIT 4.0.0 TEST]");
    check(forum.find("\"thread_name\":\"[PARAZIT 4.0.0 TEST]\"") != std::string::npos,
          "forum webhook thread_name included when configured");
    check(payload.find("thread_name") == std::string::npos, "text webhook payload unchanged without thread name");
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
    check(RetryAfterMs("1.5") == 1500 && RetryAfterMs("0.2") == 200 && RetryAfterMs("120") == 60000 &&
          RetryAfterMs(" 1.25 ") == 1250 && RetryAfterMs("61") == 60000 &&
          RetryAfterMs("bad") == 0 && RetryAfterMs("-1") == 0 && RetryAfterMs("1.5.2") == 0 &&
          RetryAfterMs("+5") == 0 && RetryAfterMs("") == 0 &&
          RetryAfterMs(std::string(33, '1')) == 0, "retry-after parse");
    // Unicode truncation never splits a UTF-8 code point.
    const std::string utf8 = "a\xF0\x9F\x98\x80" "b"; // 'a' + 4-byte emoji + 'b'
    check(TruncateUtf8(utf8, 1) == "a", "utf8 truncate complete prefix");
    check(TruncateUtf8(utf8, 4) == "a", "utf8 truncate does not split 4-byte sequence");
    check(TruncateUtf8(utf8, 5) == "a\xF0\x9F\x98\x80", "utf8 truncate keeps whole emoji");
    check(JsonEscape(utf8, 4) == "a", "json escape truncates before partial emoji");
    check(JsonEscape(utf8, 5) == "a\xF0\x9F\x98\x80", "json escape keeps complete emoji");
    check(JsonEscape("\"\"\"", 2) == "\\\"", "json escape respects byte budget for escapes");
    check(JsonEscape(std::string("\xFF", 1), 6) == "\\ufffd", "invalid UTF-8 replaced in JSON");
    const std::string longUtf8 = std::string(1800, 'a') + std::string(200, 'b');
    const std::string truncatedPayload = BuildPayload(longUtf8);
    check(truncatedPayload.find(std::string(200, 'b')) == std::string::npos, "content bounded in payload");
    check(CurlGlobalInitOk(0) && !CurlGlobalInitOk(5) &&
          CurlGlobalInitFailureDiagnostic(5).find("code 5") != std::string::npos,
          "curl global init result handling");
    check(NextSendTime(1000, 1500, 1200) == 2200 && NextSendTime(1000, 2500, 1200) == 0 &&
          NextSendTime(0, 2500, 1200) == 0, "rate limiter timing");
    std::printf("PASS: roadmap rules and discord rules\n");
    return 0;
}
