#include <bgame/forced_cvars.h>
#include <cassert>
#include <map>
#include <string>

int main() {
    // All configured rules are sent once, independent of anti-cheat state.
    int cursor = 0;
    assert(ParazitNextForcedCvar(cursor, 3) == ParazitForceCvarClear);
    for (int i = 0; i < 3; ++i)
        assert(ParazitNextForcedCvar(cursor, 3) == i);
    assert(cursor == -1 && ParazitNextForcedCvar(cursor, 3) == ParazitForceCvarNoCommand);
    cursor = 0; // reload / reconnect
    assert(ParazitNextForcedCvar(cursor, 0) == ParazitForceCvarClear);
    assert(ParazitNextForcedCvar(cursor, 0) == ParazitForceCvarNoCommand);
    cursor = 4;
    assert(ParazitNextForcedCvar(cursor, 2) == ParazitForceCvarNoCommand && cursor == -1);

    // Independent client policy clamps ranges and enforces exact values.
    ParazitForcedCvars rules;
    std::map<std::string,std::string> values = {{"cg_fov","130"},{"cg_livestats","0"}};
    assert(rules.set("cg_fov", "90", "120", true));
    assert(rules.set("cg_liveStats", "1"));
    auto read = [&](const char* name) { return values[name]; };
    auto write = [&](const char* name, const char* value) { values[name] = value; };
    rules.enforce(read, write);
    assert(values["cg_fov"] == "120" && values["cg_livestats"] == "1");
    values["cg_fov"] = "105";
    rules.enforce(read, write);
    assert(values["cg_fov"] == "105");
    // Reload with different bounds and mixed case. Invalid replacements
    // must not discard the last accepted policy or its original spelling.
    assert(rules.set("CG_FOV", "95.0", "100", true));
    assert(!rules.set("cg_fov", "101", "100", true));
    assert(!rules.set("cg_fov", "NaN", "110", true));
    rules.enforce(read, write);
    assert(values["cg_fov"] == "100");
    values["cg_fov"] = "invalid";
    rules.enforce(read, write);
    assert(values["cg_fov"] == "95.0");
    assert(rules.set("cg_fov", "110"));
    rules.enforce(read, write);
    assert(values["cg_fov"] == "110");
    rules.clear();
    values["cg_livestats"] = "0";
    rules.enforce(read, write);
    assert(values["cg_livestats"] == "0");
}
