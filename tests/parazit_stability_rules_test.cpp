#include <bgame/parazit_stability_rules.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

static void check(bool condition, const char *message)
{
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

int main()
{
    char out[256];

    // Two complete maps of seven fields each; keep the newest map when the
    // older one no longer fits.
    const char* history = " 1 2 3 4 5 6 7 8 9 10 11 12 13 14";
    ParazitTrimMapXpHistory(history, out, sizeof(out), 7, 18);
    check(!std::strcmp(out, "8 9 10 11 12 13 14"), "trim keeps latest complete map");
    ParazitTrimMapXpHistory(history, out, sizeof(out), 7, 10);
    check(out[0] == '\0', "trim drops all complete maps when none fits");
    ParazitTrimMapXpHistory(history, out, sizeof(out), 7, 32);
    check(!std::strcmp(out, "1 2 3 4 5 6 7 8 9 10 11 12 13 14"), "trim keeps both complete maps when they fit");

    // Incomplete trailing/leading token groups are discarded instead of
    // producing a truncated or half-map history.
    ParazitTrimMapXpHistory("1 2 3 4 5 6 7 8 9", out, sizeof(out), 7, 100);
    check(!std::strcmp(out, "1 2 3 4 5 6 7"), "partial map record discarded");

    ParazitTrimMapXpHistory("", out, sizeof(out), 7, 100);
    check(out[0] == '\0', "empty history stays empty");
    ParazitTrimMapXpHistory(nullptr, out, sizeof(out), 7, 100);
    check(out[0] == '\0', "null history rejected safely");

    const char* first[7] = {"1", "2", "3", "4", "5", "6", "7"};
    const char* second[7] = {"8", "9", "10", "11", "12", "13", "14"};
    ParazitAppendMapXpHistory(nullptr, first, 7, out, sizeof(out), 100);
    check(!std::strcmp(out, "1 2 3 4 5 6 7"), "append first map");
    ParazitAppendMapXpHistory(out, second, 7, out, sizeof(out), 100);
    check(!std::strcmp(out, "1 2 3 4 5 6 7 8 9 10 11 12 13 14"), "append second map in place");
    ParazitAppendMapXpHistory(out, second, 7, out, sizeof(out), 18);
    check(!std::strcmp(out, "8 9 10 11 12 13 14"), "append trims oldest map at limit");

    const char* huge[7] = {"123456789", "123456789", "123456789", "123456789",
                           "123456789", "123456789", "123456789"};
    ParazitAppendMapXpHistory(out, huge, 7, out, sizeof(out), 20);
    check(out[0] == '\0', "oversized single map is rejected without corrupting output");

    std::puts("PASS: campaign map XP history keeps latest complete maps within buffers");
    return 0;
}
