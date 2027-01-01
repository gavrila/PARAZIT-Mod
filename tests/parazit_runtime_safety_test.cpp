// SPDX-License-Identifier: GPL-3.0-or-later
// PARAZIT-Mod contributors; see LICENSE and LICENSES/ET-COPYING.txt.
#include "../src/game/parazit_runtime_safety.h"
#include <cassert>
#include <limits>
#include <iostream>

int main() {
    using namespace parazit::runtime;
    static_assert(validClient(0, 64, 64));
    static_assert(validClient(63, 64, 64));
    static_assert(!validClient(-1, 64, 64));
    static_assert(!validClient(64, 64, 64));
    static_assert(!validClient(32, 32, 64));
    static_assert(!validClient(0, 0, 64));
    static_assert(!validClient(64, 128, 64));
    static_assert(!validClient((std::numeric_limits<std::intptr_t>::max)(), 64, 64));
    static_assert(!validClient((std::numeric_limits<std::intptr_t>::min)(), 64, 64));
    static_assert(validIndex(1023, 1024));
    static_assert(!validIndex(1024, 1024));
    assert(greeting("^7Welcome [player], [level]!", "^1Alice", "^3Admin") ==
           "^7Welcome ^1Alice, ^3Admin!");
    assert(greeting("[unknown] [player] [player]", "Bob", "Admin") ==
           "[unknown] Bob Bob");
    assert(greeting("[player]", "[level]", "Admin") == "[level]");
    assert(greeting("a\"b\nc\rd\t", "ignored", "ignored") == "a'b c d ");
    assert(greeting("[player] [level]", "a\"\nb", "c\rd") == "a' b c d");
    assert(greeting("", "", "").empty());
    const std::string huge(100000, 'x');
    assert(greeting(huge, "", "").size() == greetingLimit);
    assert(greeting("[player][level]", huge, huge).size() == greetingLimit);
    assert(greeting(std::string(greetingLimit-1, 'a') + "[player]", huge, "").size() == greetingLimit);
    assert(("chat \"" + greeting(huge, "", "") + "\"").size() == 1022);
    const std::string raw{"\x80\xff", 2};
    assert(greeting("[player]", raw, "") == raw);
    assert(greeting(std::string("A\0B", 3), "", "") == "A B");
    std::cout << "PASS: runtime callback bounds and greeting expansion\n";
}
