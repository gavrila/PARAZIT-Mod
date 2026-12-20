#include <bgame/parazit_text_rules.h>

#include <cassert>
#include <string>

int main() {
    using parazit::DisplayName;

    // Complete ET colour escapes are preserved for the renderer.
    assert(DisplayName("^1PA^3RA^4ZIT^7Name") == "^1PA^3RA^4ZIT^7Name");

    // A dangling caret must never be forwarded to a menu or console.
    assert(DisplayName("Player^") == "Player");
    assert(DisplayName("Player^7") == "Player^7");

    // Command/control metacharacters are neutralised; colour escapes are not.
    assert(DisplayName("A\"B\\C;D") == "A B C D");
    assert(DisplayName(std::string("A\tB\nC")) == "A B C");
    assert(DisplayName(std::string("A\0B", 3)).size() == 3);

    // The bound counts visible characters, not escape bytes.
    const std::string longName = "^1ABCDEFGHIJ";
    assert(DisplayName(longName, 4) == "^1ABCD");

    // A colour escape at the cut boundary is either complete or absent.
    const std::string cut = DisplayName("^1AB^2CD", 2);
    assert(cut == "^1AB");

    return 0;
}
