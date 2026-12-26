#ifndef GAME_CMD_HELP_RULES_H
#define GAME_CMD_HELP_RULES_H

#include <map>
#include <string>
#include <vector>

// Header-only !help classification and layout so it can be regression-tested
// without linking the game module.
namespace parazit {
namespace help {

enum Category {
    ServerCommands = 0,
    AdminCommands = 1,
    FunnyCommands = 2
};

inline std::string LowerAscii(const std::string& input) {
    std::string out;
    out.reserve(input.size());
    for (unsigned char c : input) {
        if (c >= 'A' && c <= 'Z') out.push_back(static_cast<char>(c - 'A' + 'a'));
        else out.push_back(static_cast<char>(c));
    }
    return out;
}

// Native administration, moderation, permissions, database and PRZAC commands.
// Everything else native is server/gameplay management or information.
inline bool IsAdminNativeCommand(const std::string& name) {
    static const char* const adminNames[] = {
        "aa", "addxp", "admintest", "adminaudit", "antirush", "ban", "baninfo",
        "banlist", "banuser", "cancelvote", "dbload", "dbsave", "freeze", "kick",
        "levadd", "levdelete", "levedit", "levinfo", "levlist", "lock", "mute",
        "nospam", "przac_reload", "przac_screenshotall", "przac_status", "putteam",
        "rename", "resetmyxp", "resetxp", "seen", "setlevel", "setxp", "slap",
        "smite", "spec999", "ss", "unban", "unfreeze", "unlock", "unmute",
        "unnospam", "userdelete", "useredit", "userinfo", "userlist", "vpn"
    };
    const std::string lower = LowerAscii(name);
    for (const char* admin : adminNames) {
        if (lower == admin) return true;
    }
    return false;
}

inline int ClassifyNativeCommand(const std::string& name) {
    return IsAdminNativeCommand(name) ? AdminCommands : ServerCommands;
}

inline const char* CategoryTitle(int category) {
    switch (category) {
        case ServerCommands: return "^1PA^3RAZ^4IT^2 Server Commands";
        case AdminCommands: return "^1PA^3RAZ^4IT^2 Admin Commands";
        case FunnyCommands: return "^1PA^3RAZ^4IT^2 Funny Commands";
        default: return "^1PA^3RAZ^4IT^2 Commands";
    }
}

inline const char* CategoryKeyword(int category) {
    switch (category) {
        case ServerCommands: return "server";
        case AdminCommands: return "admin";
        case FunnyCommands: return "funny";
        default: return "";
    }
}

struct Entry {
    std::string name;
    int category = ServerCommands;
};

// Formats authorized commands only. filter: -1 = all categories, otherwise a
// Category value. Emits ET color strings ready for text::Buffer.
inline std::vector<std::string> FormatHelp(const std::vector<Entry>& entries, int filter = -1) {
    std::map<std::string, std::string> buckets[3];
    for (const Entry& entry : entries) {
        if (entry.category < ServerCommands || entry.category > FunnyCommands) continue;
        if (entry.name.empty()) continue;
        const std::string key = LowerAscii(entry.name);
        auto found = buckets[entry.category].find(key);
        if (found == buckets[entry.category].end() || entry.name < found->second)
            buckets[entry.category][key] = entry.name;
    }

    size_t maxLength = 1;
    for (int category = ServerCommands; category <= FunnyCommands; ++category) {
        if (filter >= 0 && filter != category) continue;
        for (const auto& item : buckets[category]) {
            if (item.second.size() > maxLength) maxLength = item.second.size();
        }
    }
    const size_t columnWidth = maxLength + 2;
    const char* separator = "^7------------------------------------------------------------";

    std::vector<std::string> lines;
    bool firstBlock = true;
    int total = 0;
    for (int category = ServerCommands; category <= FunnyCommands; ++category) {
        if (filter >= 0 && filter != category) continue;
        if (buckets[category].empty()) continue;
        if (!firstBlock) {
            lines.push_back("");
            lines.push_back(separator);
            lines.push_back("");
        }
        firstBlock = false;
        const int count = static_cast<int>(buckets[category].size());
        total += count;
        lines.push_back(std::string(CategoryTitle(category)) + " ^7(" +
                        std::to_string(count) + (count == 1 ? " command)" : " commands)"));
        std::vector<std::string> names;
        names.reserve(buckets[category].size());
        for (const auto& item : buckets[category]) names.push_back(item.second);
        for (size_t start = 0; start < names.size(); start += 5) {
            std::string row;
            for (size_t column = 0; column < 5; ++column) {
                const size_t index = start + column;
                if (index >= names.size()) break;
                row += "^7";
                row += names[index];
                if (index + 1 < names.size() && column < 4) {
                    const size_t pad = columnWidth > names[index].size()
                        ? columnWidth - names[index].size() : 1;
                    row.append(pad, ' ');
                }
            }
            lines.push_back(row);
        }
    }
    if (lines.empty()) lines.push_back("^7No commands available.");
    lines.push_back("^7Total available commands: " + std::to_string(total));
    return lines;
}

} // namespace help
} // namespace parazit

#endif // GAME_CMD_HELP_RULES_H
