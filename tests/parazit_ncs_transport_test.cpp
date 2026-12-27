#include <bgame/ncs_transport.h>
#include <cstdio>
#include <cstdlib>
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
    check(ParazitReliableCommandFits(""), "empty reliable command fits");
    check(ParazitReliableCommandFits(std::string(1021, 'a').c_str()), "1021-byte command fits");
    check(ParazitReliableCommandFits(std::string(1022, 'a').c_str()), "1022-byte command fits");
    check(!ParazitReliableCommandFits(std::string(1023, 'a').c_str()), "1023-byte command rejected");
    check(!ParazitReliableCommandFits(nullptr), "null command rejected");

    check(ParazitNcsValueFits(0, ""), "empty NCS value accepted");
    check(ParazitNcsValueFits(0, "models/foo/bar.md3"), "normal model path accepted");
    check(!ParazitNcsValueFits(-1, "x"), "negative NCS index rejected");
    check(!ParazitNcsValueFits(0, "bad\"quote"), "NCS quote rejected");
    check(!ParazitNcsValueFits(0, "bad\rline"), "NCS CR rejected");
    check(!ParazitNcsValueFits(0, "bad\nline"), "NCS LF rejected");
    check(!ParazitNcsValueFits(0, "bad\x01" "control"), "NCS control byte rejected");
    check(!ParazitNcsValueFits(0, "bad\x7f" "del"), "NCS DEL byte rejected");
    check(!ParazitNcsValueFits(0, nullptr), "null NCS value rejected");

    // Exact byte boundaries for the complete reliable command (1021/1022 ok, 1023 rejected).
    {
        const std::string ncsPrefix = "ncs 123 \"";
        const size_t maxValue = 1022u - ncsPrefix.size() - 1u;
        check(ParazitNcsValueFits(123, std::string(maxValue, 'a').c_str()), "1022-byte NCS command accepted");
        check(ParazitNcsValueFits(123, std::string(maxValue - 1u, 'a').c_str()), "1021-byte NCS command accepted");
        check(!ParazitNcsValueFits(123, std::string(maxValue + 1u, 'a').c_str()), "1023-byte NCS command rejected");
    }

    // Exact byte boundary depends on the decimal index width.
    char prefix[32];
    std::snprintf(prefix, sizeof(prefix), "ncs %d \"", 123);
    const size_t maxValue = 1022u - std::strlen(prefix) - 1u;
    check(ParazitNcsValueFits(123, std::string(maxValue, 'a').c_str()), "exact NCS boundary accepted");
    check(!ParazitNcsValueFits(123, std::string(maxValue + 1, 'a').c_str()), "NCS boundary + 1 rejected");
    const size_t maxLargeIndex = 1022u - std::strlen("ncs 99999 \"") - 1u;
    check(ParazitNcsValueFits(99999, std::string(maxLargeIndex, 'a').c_str()), "large index exact boundary accepted");
    check(!ParazitNcsValueFits(99999, std::string(maxLargeIndex + 1, 'a').c_str()), "large index boundary + 1 rejected");

    check(ParazitReliableValueFits("xcs 1 \"", "abc"), "XCS value fits");
    check(!ParazitReliableValueFits("xcs 1 \"", "bad\"quote"), "XCS quote rejected");
    check(!ParazitReliableValueFits("xcs 1 \"", "bad\nline"), "XCS newline rejected");
    check(!ParazitReliableValueFits("xcs 1 \"", "bad\rline"), "XCS carriage return rejected");
    check(!ParazitReliableValueFits("xcs 1 \"", "bad\tline"), "XCS tab rejected");
    check(!ParazitReliableValueFits("xcs 1 \"", "bad\x01" "line"), "XCS control byte rejected");
    check(!ParazitReliableValueFits(nullptr, "abc"), "XCS null prefix rejected");
    check(!ParazitReliableValueFits("xcs 1 \"", nullptr), "XCS null value rejected");
    {
        const std::string xcsPrefix = "xcs e \"";
        const size_t xcsMax = 1022u - xcsPrefix.size() - 1u;
        check(ParazitReliableValueFits(xcsPrefix.c_str(), std::string(xcsMax, 'a').c_str()), "1022-byte XCS command accepted");
        check(ParazitReliableValueFits(xcsPrefix.c_str(), std::string(xcsMax - 1u, 'a').c_str()), "1021-byte XCS command accepted");
        check(!ParazitReliableValueFits(xcsPrefix.c_str(), std::string(xcsMax + 1u, 'a').c_str()), "1023-byte XCS command rejected");
    }
    const size_t xcsMax = 1022u - std::strlen("xcs e \"") - 1u;
    check(ParazitReliableValueFits("xcs e \"", std::string(xcsMax, 'a').c_str()), "XCS exact boundary accepted");
    check(!ParazitReliableValueFits("xcs e \"", std::string(xcsMax + 1, 'a').c_str()), "XCS boundary + 1 rejected");

    // ncsblock/ncsack epochs must always be positive, including a map that
    // starts at levelTime 0 (the original silent Funny sound regression).
    check(ParazitNcsEpoch(0) == 1, "epoch for map time 0 is positive");
    check(ParazitNcsEpoch(1) == 2, "epoch for map time 1");
    check(ParazitNcsEpoch(12345) == 12346, "epoch for normal map time");
    check(ParazitNcsEpoch(-5) == 1, "negative map time still yields positive epoch");
    check(ParazitNcsParseRequest("1") == 1, "parse request 1");
    check(ParazitNcsParseRequest("1073741824") == 0x40000000, "parse maximum request");
    check(ParazitNcsParseRequest("0") == -1, "zero request rejected");
    check(ParazitNcsParseRequest("-1") == -1, "negative request rejected");
    check(ParazitNcsParseRequest("12x") == -1, "malformed request rejected");
    check(ParazitNcsParseRequest("") == -1, "empty request rejected");
    check(ParazitNcsParseRequest("1073741825") == -1, "oversized request rejected");

    check(ParazitNcsNewRequest(1, 0), "first request accepted");
    check(ParazitNcsNewRequest(5, 1), "newer request accepted");
    check(!ParazitNcsNewRequest(5, 5), "duplicate request ignored");
    check(!ParazitNcsNewRequest(1, 5), "older request ignored");
    check(ParazitNcsNewRequest(1, 0x3fffffff), "sequence wrap accepted");
    check(!ParazitNcsNewRequest(0, 5), "zero request never fresh");

    int previous = 0;
    int retries = 0;
    check(!ParazitNcsRetryAck(100, previous, retries), "retry before interval rejected");
    check(ParazitNcsRetryAck(2000, previous, retries) && retries == 1, "first retry accepted");
    check(!ParazitNcsRetryAck(3999, previous, retries), "second retry too early");
    check(ParazitNcsRetryAck(4000, previous, retries) && retries == 2, "second retry accepted");
    check(ParazitNcsRetryAck(6000, previous, retries) && retries == 3, "third retry accepted");
    check(!ParazitNcsRetryAck(8000, previous, retries), "retries bounded to three");

    std::puts("PASS: NCS/XCS transport boundaries, malformed values, request sequence and bounded ACK retries");
    return 0;
}
