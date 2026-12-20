#ifndef PARAZIT_FORCED_CVARS_H
#define PARAZIT_FORCED_CVARS_H

#include <map>
#include <string>
#include <cstdlib>
#include <cmath>
#include <bgame/numeric_text.h>

// Shared validation keeps configuration files and incoming rules consistent.
inline bool ParazitCvarNameValid(const std::string& name) {
    if (name.empty() || name.size() >= 64) return false;
    for (unsigned char c : name)
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '.')) return false;
    return true;
}

inline bool ParazitCvarNumber(const std::string& text, double& value) {
    return ParazitParseFiniteDecimal(text.c_str(), value);
}

// The deferred server policy stream is independent of anti-cheat scanning.
// Cursor 0 sends a clear; positive cursors send one rule; -1 is idle.
constexpr int ParazitForceCvarNoCommand = -2;
constexpr int ParazitForceCvarClear = -1;
inline int ParazitNextForcedCvar(int& cursor, int count) {
    if (cursor < 0) return ParazitForceCvarNoCommand;
    if (cursor == 0) {
        cursor = count > 0 ? 1 : -1;
        return ParazitForceCvarClear;
    }
    if (cursor > count) {
        cursor = -1;
        return ParazitForceCvarNoCommand;
    }
    const int index = cursor - 1;
    if (++cursor > count) cursor = -1;
    return index;
}

class ParazitForcedCvars {
    struct Rule { std::string value, minimum, maximum; bool range; };
    std::map<std::string, Rule> rules;
public:
    void clear() { rules.clear(); }
    bool set(std::string name, const std::string& value, const std::string& maximum = "", bool range = false) {
        if (!ParazitCvarNameValid(name) || value.size() >= 128 || maximum.size() >= 128) return false;
        for (char& c : name) if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (rules.size() >= 256 && rules.find(name) == rules.end()) return false;
        if (range) {
            double lo, hi;
            if (!ParazitCvarNumber(value, lo) || !ParazitCvarNumber(maximum, hi) || lo > hi) return false;
        }
        Rule rule = {value, value, maximum, range};
        rules[name] = rule;
        return true;
    }
    template<class Read, class Write>
    void enforce(Read read, Write write) const {
        for (const auto& item : rules) {
            const Rule& rule = item.second;
            const std::string current = read(item.first.c_str());
            if (!rule.range) {
                if (current != rule.value) write(item.first.c_str(), rule.value.c_str());
            } else {
                double value, lo, hi;
                ParazitCvarNumber(rule.minimum, lo);
                ParazitCvarNumber(rule.maximum, hi);
                if (!ParazitCvarNumber(current, value) || value < lo)
                    write(item.first.c_str(), rule.minimum.c_str());
                else if (value > hi)
                    write(item.first.c_str(), rule.maximum.c_str());
            }
        }
    }
};

#endif
