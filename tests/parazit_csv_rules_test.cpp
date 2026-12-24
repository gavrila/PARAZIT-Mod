#include <bgame/parazit_csv_rules.h>
#include <cassert>
#include <string>

using namespace parazit;

int main() {
    assert(CsvField("Alice") == "\"Alice\"");
    assert(CsvField("=cmd|' /C calc'!A0") == "\"'=cmd|' /C calc'!A0\"");
    assert(CsvField("+1+1") == "\"'+1+1\"");
    assert(CsvField("-2") == "\"'-2\"");
    assert(CsvField("@SUM(A1)") == "\"'@SUM(A1)\"");
    assert(CsvField("^1Name;with\"quote\\slash\nnewline") == "\"Name with quote slash newline\"");
    assert(CsvField(std::string(300, 'a'), 8) == "\"aaaaaaaa\"");
    assert(CsvField("   ") == "\"\"");
    assert(CsvInteger(123456789) == "123456789");

    PlayerReport row;
    row.id = 7;
    row.created = 1700000000;
    row.status = 1;
    row.category = 2;
    row.reporterName = "^1Alice";
    row.targetName = "=Bob";
    row.map = "oasis";
    row.matchSeconds = 42;
    row.description = "line1\nline2; quote\"";
    const std::string csv = CsvReportRow(row);
    assert(csv.find("7,1700000000,\"Reviewing\",\"Harassment\",\"Alice\",\"'=Bob\",\"oasis\",42,\"") == 0);
    assert(csv.find('\n') == csv.size() - 1);
    assert(csv.find("line1 line2  quote") != std::string::npos);
    assert(CsvReportHeader() == "id,created_utc,status,category,reporter,target,map,match_seconds,description\n");
    return 0;
}
