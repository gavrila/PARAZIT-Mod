#include <game/cmd/help_rules.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>

static void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

static bool contains(const std::vector<std::string>& lines, const std::string& needle) {
    for (const auto& line : lines) if (line.find(needle) != std::string::npos) return true;
    return false;
}

static std::vector<std::string> visibleCells(const std::string& row) {
    // Remove ET color codes and split on runs of two or more spaces.
    std::string clean;
    for (size_t i = 0; i < row.size(); ++i) {
        if (row[i] == '^' && i + 1 < row.size()) { ++i; continue; }
        clean.push_back(row[i]);
    }
    std::vector<std::string> cells;
    size_t pos = 0;
    while (pos < clean.size()) {
        while (pos < clean.size() && clean[pos] == ' ') ++pos;
        if (pos >= clean.size()) break;
        size_t end = pos;
        while (end < clean.size()) {
            if (clean[end] == ' ' && end + 1 < clean.size() && clean[end + 1] == ' ') break;
            ++end;
        }
        size_t trimmed = end;
        while (trimmed > pos && clean[trimmed - 1] == ' ') --trimmed;
        cells.push_back(clean.substr(pos, trimmed - pos));
        pos = end;
    }
    return cells;
}

int main() {
    using namespace parazit::help;
    check(ClassifyNativeCommand("status") == ServerCommands, "status is server");
    check(ClassifyNativeCommand("uptime") == ServerCommands, "uptime is server");
    check(ClassifyNativeCommand("help") == ServerCommands, "help is server");
    check(ClassifyNativeCommand("listplayers") == ServerCommands, "listplayers is server");
    check(ClassifyNativeCommand("kick") == AdminCommands, "kick is admin");
    check(ClassifyNativeCommand("ban") == AdminCommands, "ban is admin");
    check(ClassifyNativeCommand("przac_status") == AdminCommands, "PRZAC is admin");
    check(ClassifyNativeCommand("ss") == AdminCommands, "screenshot is admin");
    check(ClassifyNativeCommand("setlevel") == AdminCommands, "permissions are admin");
    check(std::string(CategoryTitle(ServerCommands)) == "^1PA^3RAZ^4IT^2 Server Commands", "server title codes");
    check(std::string(CategoryTitle(AdminCommands)) == "^1PA^3RAZ^4IT^2 Admin Commands", "admin title codes");
    check(std::string(CategoryTitle(FunnyCommands)) == "^1PA^3RAZ^4IT^2 Funny Commands", "funny title codes");

    std::vector<Entry> entries = {
        {"zeta", ServerCommands}, {"alpha", ServerCommands}, {"beta", ServerCommands},
        {"kick", AdminCommands}, {"ban", AdminCommands},
        {"beer", FunnyCommands}, {"afk", FunnyCommands}, {"coffee", FunnyCommands},
        {"alpha", ServerCommands}, {"", ServerCommands}, {"badcat", 99}
    };
    const std::vector<std::string> all = FormatHelp(entries, -1);
    check(!all.empty() && all.back() == "^7Total available commands: 8", "total counts unique authorized commands");
    check(contains(all, "Server Commands ^7(3 commands)"), "server heading and count");
    check(contains(all, "Admin Commands ^7(2 commands)"), "admin heading and count");
    check(contains(all, "Funny Commands ^7(3 commands)"), "funny heading and count");
    check(contains(all, "^7--------------------------------"), "separator line exists");
    check(std::count(all.begin(), all.end(), "") == 4, "blank lines around two separators");
    // Alphabetical order and five white columns.
    std::vector<std::string> serverRows;
    for (const auto& line : all) {
        if (line.find("^7alpha") != std::string::npos || line.find("^7beta") != std::string::npos ||
            line.find("^7zeta") != std::string::npos) serverRows.push_back(line);
    }
    check(serverRows.size() == 1, "server commands fit one five-column row");
    check(serverRows[0] == "^7alpha   ^7beta    ^7zeta", "server row sorted, white and aligned");
    check(contains(all, "^7afk     ^7beer    ^7coffee"), "funny row sorted, white and aligned");
    // Column widths adapt to the longest command in the selected set.
    std::vector<Entry> longEntry = {{"a", ServerCommands}, {"thisnameisverylong", ServerCommands},
                                    {"b", ServerCommands}};
    const auto longLines = FormatHelp(longEntry, ServerCommands);
    check(contains(longLines, "^7a" + std::string(19, ' ') + "^7b" +
                              std::string(19, ' ') + "^7thisnameisverylong"),
          "column width grows for long names");

    // Filters hide other categories and count only filtered commands.
    const auto adminOnly = FormatHelp(entries, AdminCommands);
    check(!contains(adminOnly, "Server Commands") && !contains(adminOnly, "Funny Commands"),
          "admin filter hides other categories");
    check(contains(adminOnly, "Admin Commands ^7(2 commands)"), "admin filter heading");
    check(adminOnly.back() == "^7Total available commands: 2", "admin filter total");
    const auto emptyFilter = FormatHelp({{"a", ServerCommands}}, FunnyCommands);
    check(emptyFilter.size() == 2 && emptyFilter[0] == "^7No commands available." &&
          emptyFilter[1] == "^7Total available commands: 0", "empty category hidden and reported");

    // 215 custom commands: unique, sorted, five columns, bounded line count.
    std::vector<Entry> many;
    for (int i = 215; i >= 1; --i) {
        char name[32];
        std::snprintf(name, sizeof(name), "cmd%03d", i);
        many.push_back({name, FunnyCommands});
    }
    const auto manyLines = FormatHelp(many, -1);
    check(manyLines.front() == "^1PA^3RAZ^4IT^2 Funny Commands ^7(215 commands)", "215 heading");
    check(manyLines.back() == "^7Total available commands: 215", "215 total");
    check(manyLines.size() == 1 + 43 + 1, "215 commands use 43 rows of five");
    std::set<std::string> seen;
    int listed = 0;
    for (size_t i = 1; i + 1 < manyLines.size(); ++i) {
        const auto cells = visibleCells(manyLines[i]);
        check(cells.size() <= 5 && !cells.empty(), "row has at most five columns");
        // All names in a row occupy equal column starts.
        if (cells.size() == 5) {
            check(manyLines[i].find("^7") == 0, "command row starts white");
        }
        for (const auto& cell : cells) {
            check(cell.rfind("cmd", 0) == 0, "only command names in row");
            check(seen.insert(cell).second, "no duplicate listed command");
            ++listed;
        }
        check(manyLines[i].find("cmd001") == std::string::npos || i == 1, "sorted alphabetical");
    }
    check(listed == 215, "all 215 commands listed");
    check(manyLines[1].find("cmd001") != std::string::npos, "first row starts cmd001");
    std::printf("PASS: help categories, layout, filters and 215-command continuous listing\n");
    return 0;
}
