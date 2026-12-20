// Regression tests for Info_Validate: the ET:Legacy connect userinfo must be
// accepted (no name yet, ip carries a port), while malformed or spoofed info
// strings must still be rejected.

#include <bgame/impl.h>

#include <cstdio>

static int failures = 0;

static void expect(bool actual, bool expected, const char* label) {
    if (actual != expected) {
        std::printf("FAIL %s: expected %d, got %d\n", label, (int)expected, (int)actual);
        failures++;
    } else {
        std::printf("ok   %s\n", label);
    }
}

static bool validate(const char* s) {
    return Info_Validate(s) != 0;
}

int main() {
    // Actual initial connect userinfo logged by a PARAZIT server for an
    // ET:Legacy 2.86.2 client: no name key yet, ip includes the client port.
    const char* etlConnect =
        "\\cl_guid\\F09EAC126EB4D38F1B744540F286BF94"
        "\\etVersion\\ET Legacy v2.86.2 win-x86 Oct 11 2026"
        "\\cl_wwwDownload\\1\\rate\\25000\\snaps\\20\\protocol\\84"
        "\\ip\\127.0.0.1:27960";
    expect(validate(etlConnect), true, "ETL initial connect userinfo");

    const char* withName =
        "\\name\\Soldier\\rate\\25000\\snaps\\20\\ip\\192.168.1.10:27960";
    expect(validate(withName), true, "userinfo with name and ipv4 port");

    expect(validate("\\name\\Soldier\\ip\\localhost"), true, "localhost ip");
    expect(validate("\\name\\Soldier\\ip\\10.0.0.1"), true, "ipv4 without port");

    expect(validate("\\name\\Soldier\\ip\\999.1.1.1"), false, "out of range ipv4");
    expect(validate("\\name\\Soldier\\ip\\10.0.0.1:0"), false, "zero port");
    expect(validate("\\name\\Soldier\\ip\\10.0.0.1:70000"), false, "port above 65535");
    expect(validate("\\name\\Soldier\\ip\\10.0.0"), false, "incomplete ipv4");
    expect(validate("\\name\\Soldier\\ip\\"), false, "empty ip");

    expect(validate("\\name\\\\rate\\25000"), false, "empty name value");
    expect(validate("\\name\\Sold\xE4\xB4\\rate\\25000"), false, "extended ascii name");
    expect(validate("\\rate\\25000\\name"), false, "odd token count");
    expect(validate("\\rate\\25000\\rate\\10"), false, "duplicate key");
    expect(validate("\\name\\a;b"), false, "semicolon");
    expect(validate("\\name\\a\\\"b"), false, "quote");
    expect(validate("rate\\25000"), false, "missing leading backslash");
    expect(validate("\\name\\test\\"), false, "trailing backslash");
    expect(validate(""), false, "empty string");

    if (failures) {
        std::printf("%d info validation checks failed\n", failures);
        return 1;
    }
    std::printf("All info validation checks passed\n");
    return 0;
}
