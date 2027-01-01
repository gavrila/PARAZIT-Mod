// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod project contributions; see LICENSE and LICENSES/ET-COPYING.txt.
// Existing upstream notices and earlier applicable grants remain in force.
#pragma once
#include <string>
namespace parazit { namespace privatechat {
enum class Route { Public, Message, Admin, History };
inline Route route(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return Route::Public;
    const auto last = text.find_first_of(" \t\r\n", first);
    std::string token = text.substr(first, last == std::string::npos ? last : last-first);
    for (char& ch : token) if (ch >= 'A' && ch <= 'Z') ch += 'a'-'A';
    if (token == "/m") return Route::Message;
    if (token == "/ma") return Route::Admin;
    if (token == "/pmhistory") return Route::History;
    return Route::Public;
}
} }
