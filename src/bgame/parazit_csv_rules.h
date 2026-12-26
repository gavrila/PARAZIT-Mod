#ifndef BGAME_PARAZIT_CSV_RULES_H
#define BGAME_PARAZIT_CSV_RULES_H

#include <bgame/parazit_report_rules.h>
#include <game/parazit_report_store.h>
#include <string>

namespace parazit {

// Safe single CSV field: plain ASCII printable characters only, bounded length,
// always quoted uniformly, and formula-prefixed values neutralized for spreadsheet
// applications. ReportClean already strips quotes, backslashes, semicolons and
// color escapes, so no unescaped delimiter can be introduced.
inline std::string CsvField(const std::string& input, size_t maxBytes = 180) {
    std::string cleaned = ReportClean(input.c_str(), maxBytes);
    if (!cleaned.empty()) {
        const char first = cleaned[0];
        if (first == '=' || first == '+' || first == '-' || first == '@' || first == '\t' || first == '\r')
            cleaned.insert(cleaned.begin(), '\'');
    }
    return "\"" + cleaned + "\"";
}

inline std::string CsvInteger(int64_t value) {
    return std::to_string(value);
}

inline std::string CsvReportHeader() {
    return "id,created_utc,status,category,reporter,target,map,match_seconds,description\n";
}

inline std::string CsvReportRow(const PlayerReport& row) {
    const char* status = ReportStatus(row.status);
    const char* category = ReportCategory(row.category);
    std::string line;
    line += CsvInteger(row.id);
    line += ',';
    line += CsvInteger(row.created);
    line += ',';
    line += CsvField(status ? status : "Unknown", 32);
    line += ',';
    line += CsvField(category ? category : "Unknown", 48);
    line += ',';
    line += CsvField(row.reporterName, 64);
    line += ',';
    line += CsvField(row.targetName, 64);
    line += ',';
    line += CsvField(row.map, 64);
    line += ',';
    line += CsvInteger(row.matchSeconds);
    line += ',';
    line += CsvField(row.description, ReportDescriptionMax);
    line += '\n';
    return line;
}

} // namespace parazit

#endif
