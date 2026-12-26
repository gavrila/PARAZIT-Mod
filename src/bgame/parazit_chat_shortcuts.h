#ifndef BGAME_PARAZIT_CHAT_SHORTCUTS_H
#define BGAME_PARAZIT_CHAT_SHORTCUTS_H

#include <cstddef>
#include <string>
#include <vector>

namespace parazit {

struct ChatShortcutValues {
    std::string lastAmmo;
    std::string lastKilled;
    std::string lastHealth;
    std::string lastKill;
    std::string location;
    std::string name;
    std::string target;
    std::string lastRevive;
    int health = 0;
    int ammo = 0;
    std::string weapon;
    bool hasWeapon = false;
};

enum ChatShortcutKind {
    CHAT_SHORTCUT_NONE = 0,
    CHAT_SHORTCUT_AMMO,
    CHAT_SHORTCUT_KILLED,
    CHAT_SHORTCUT_HEALTH_GIVER,
    CHAT_SHORTCUT_KILL,
    CHAT_SHORTCUT_LOCATION,
    CHAT_SHORTCUT_NAME,
    CHAT_SHORTCUT_TARGET,
    CHAT_SHORTCUT_REVIVER,
    CHAT_SHORTCUT_HEALTH,
    CHAT_SHORTCUT_AMMO_COUNT,
    CHAT_SHORTCUT_WEAPON
};

inline bool ValidChatShortcutReference(int slot, int connectTime, int maxClients,
                                       bool connected, int currentConnectTime) {
    return slot >= 0 && slot < maxClients && connected && connectTime == currentConnectTime;
}

inline ChatShortcutKind ChatShortcutKindFor(char letter) {
    switch (letter) {
        case 'a': case 'A': return CHAT_SHORTCUT_AMMO;
        case 'd': case 'D': return CHAT_SHORTCUT_KILLED;
        case 'h': case 'H': return CHAT_SHORTCUT_HEALTH_GIVER;
        case 'k': case 'K': return CHAT_SHORTCUT_KILL;
        case 'l': case 'L': return CHAT_SHORTCUT_LOCATION;
        case 'n': case 'N': return CHAT_SHORTCUT_NAME;
        case 'p': case 'P': return CHAT_SHORTCUT_TARGET;
        case 'r': case 'R': return CHAT_SHORTCUT_REVIVER;
        case 's': case 'S': return CHAT_SHORTCUT_HEALTH;
        case 't': case 'T': return CHAT_SHORTCUT_AMMO_COUNT;
        case 'w': case 'W': return CHAT_SHORTCUT_WEAPON;
        default: return CHAT_SHORTCUT_NONE;
    }
}

inline bool IsPlayerNameShortcut(ChatShortcutKind kind) {
    switch (kind) {
        case CHAT_SHORTCUT_AMMO:
        case CHAT_SHORTCUT_KILLED:
        case CHAT_SHORTCUT_HEALTH_GIVER:
        case CHAT_SHORTCUT_KILL:
        case CHAT_SHORTCUT_NAME:
        case CHAT_SHORTCUT_TARGET:
        case CHAT_SHORTCUT_REVIVER:
            return true;
        default:
            return false;
    }
}

inline bool IsEtColorStart(const std::string& text, size_t position) {
    // Matches Q_IsColorString: '^' followed by a non-null byte other than '^'.
    return position + 1 < text.size() && text[position] == '^' && text[position + 1] != '^';
}

inline size_t Utf8SequenceLength(const std::string& text, size_t position) {
    if (position >= text.size()) return 0;
    const unsigned char c = static_cast<unsigned char>(text[position]);
    if (c < 0x80) return 1;
    size_t count = 1;
    if (c >= 0xc2 && c <= 0xdf) count = 2;
    else if (c >= 0xe0 && c <= 0xef) count = 3;
    else if (c >= 0xf0 && c <= 0xf4) count = 4;
    if (position + count > text.size()) return 1;
    for (size_t i = 1; i < count; ++i) {
        if ((static_cast<unsigned char>(text[position + i]) & 0xc0) != 0x80) return 1;
    }
    return count;
}

inline bool AppendChatUnit(std::string& output, const std::string& source, size_t position,
                           size_t limit, bool sanitize, size_t& consumed) {
    if (IsEtColorStart(source, position)) {
        if (output.size() + 2 > limit) { consumed = 0; return false; }
        output.push_back('^');
        output.push_back(source[position + 1]);
        consumed = 2;
        return true;
    }
    const size_t length = Utf8SequenceLength(source, position);
    if (output.size() + length > limit) { consumed = 0; return false; }
    if (sanitize && length == 1) {
        const unsigned char c = static_cast<unsigned char>(source[position]);
        if (c < 32 || c == 127) output.push_back(' ');
        else if (c == '"') output.push_back('\'');
        else if (c == '\\') output.push_back('/');
        else output.push_back(source[position]);
    } else {
        output.append(source, position, length);
    }
    consumed = length;
    return true;
}

inline bool AppendChatValue(std::string& output, const std::string& value,
                            size_t limit, bool sanitize) {
    size_t position = 0;
    while (position < value.size()) {
        size_t consumed = 0;
        if (!AppendChatUnit(output, value, position, limit, sanitize, consumed)) return false;
        position += consumed;
    }
    return true;
}

inline bool AppendChatLiteral(std::string& output, const std::string& input,
                              size_t& position, size_t limit, bool sanitize) {
    size_t consumed = 0;
    if (!AppendChatUnit(output, input, position, limit, sanitize, consumed)) return false;
    position += consumed;
    return true;
}

inline std::string ChatShortcutField(const ChatShortcutValues& values, ChatShortcutKind kind) {
    switch (kind) {
        case CHAT_SHORTCUT_AMMO: return values.lastAmmo.empty() ? "nobody" : values.lastAmmo;
        case CHAT_SHORTCUT_KILLED: return values.lastKilled.empty() ? "nobody" : values.lastKilled;
        case CHAT_SHORTCUT_HEALTH_GIVER: return values.lastHealth.empty() ? "nobody" : values.lastHealth;
        case CHAT_SHORTCUT_KILL: return values.lastKill.empty() ? "nobody" : values.lastKill;
        case CHAT_SHORTCUT_LOCATION: return values.location;
        case CHAT_SHORTCUT_NAME: return values.name.empty() ? "nobody" : values.name;
        case CHAT_SHORTCUT_TARGET: return values.target.empty() ? "nobody" : values.target;
        case CHAT_SHORTCUT_REVIVER: return values.lastRevive.empty() ? "nobody" : values.lastRevive;
        case CHAT_SHORTCUT_HEALTH: return std::to_string(values.health);
        case CHAT_SHORTCUT_AMMO_COUNT: return std::to_string(values.ammo);
        case CHAT_SHORTCUT_WEAPON: return values.hasWeapon && !values.weapon.empty() ? values.weapon : "nothing";
        default: return std::string();
    }
}

// Expand the fixed 11 bracketed shortcuts once, without rescanning inserted
// values. Bracketed player names keep their ET color codes and are followed by
// the surrounding chat color so literal text after the shortcut keeps its
// original color. Invalid text is sanitized only in inserted values; user
// literal text is preserved except for bounded truncation that never splits
// a color pair or UTF-8 character.
inline std::string ExpandChatShortcuts(const std::string& input, char initialColor,
                                       const ChatShortcutValues& values,
                                       size_t limit = 1000) {
    if (limit == 0) return std::string();
    char chatColor = (initialColor == '^' || initialColor == '\0') ? '7' : initialColor;
    std::string output;
    output.reserve(input.size() < limit ? input.size() : limit);
    size_t position = 0;
    while (position < input.size() && output.size() < limit) {
        if (input[position] == '[' && position + 2 < input.size() &&
            input[position + 2] == ']') {
            const ChatShortcutKind kind = ChatShortcutKindFor(input[position + 1]);
            if (kind != CHAT_SHORTCUT_NONE) {
                const std::string value = ChatShortcutField(values, kind);
                if (!AppendChatValue(output, value, limit, true)) break;
                if (IsPlayerNameShortcut(kind)) {
                    if (output.size() + 2 > limit) break;
                    output.push_back('^');
                    output.push_back(chatColor);
                }
                position += 3;
                continue;
            }
        }
        if (IsEtColorStart(input, position)) {
            if (output.size() + 2 > limit) break;
            output.push_back('^');
            output.push_back(input[position + 1]);
            chatColor = input[position + 1];
            position += 2;
            continue;
        }
        if (!AppendChatLiteral(output, input, position, limit, false)) break;
    }
    return output;
}

// Inserted custom-command values retain ET color codes but never control
// characters, quotes, backslashes or command separators. Command substitution
// therefore cannot inject extra console commands or break quoting.
inline bool AppendCustomCommandValue(std::string& output, const std::string& value,
                                     size_t limit) {
    size_t position = 0;
    while (position < value.size()) {
        if (IsEtColorStart(value, position)) {
            if (output.size() + 2 > limit) return false;
            output.push_back('^');
            output.push_back(value[position + 1]);
            position += 2;
            continue;
        }
        const size_t length = Utf8SequenceLength(value, position);
        if (output.size() + length > limit) return false;
        if (length == 1) {
            const unsigned char c = static_cast<unsigned char>(value[position]);
            if (c < 32 || c == 127 || c == ';') output.push_back(' ');
            else if (c == '"') output.push_back('\'');
            else if (c == '\\') output.push_back('/');
            else output.push_back(value[position]);
        } else {
            output.append(value, position, length);
        }
        position += length;
    }
    return true;
}

// Shared custom-command expansion context. Existing commands.db placeholders
// [1]..[9], [n] and [d] remain supported. When g_shortcuts is enabled and the
// command is invoked by a connected player, every player chat shortcut uses
// that player's live context. [d] conflict rule: a valid first-argument player
// keeps the legacy target semantics; otherwise [d] is the chat "last killer"
// shortcut. Without player context (RCON/server console), chat-only shortcuts
// remain literal and legacy [n]/[d]/numeric placeholders keep legacy behavior.
struct CustomCommandExpansion {
    bool hasPlayer = false;
    bool shortcutsEnabled = false;
    bool hasLegacyTarget = false;
    char initialColor = '7';
    std::string legacyName = "Server";
    std::string legacyTarget;
    ChatShortcutValues chat;
    std::vector<std::string> args; // index 0 -> [1], index 8 -> [9]
};

inline std::string ExpandCustomCommand(const std::string& input,
                                       const CustomCommandExpansion& values,
                                       size_t limit = 1000) {
    if (limit == 0) return std::string();
    char chatColor = (values.initialColor == '^' || values.initialColor == '\0') ? '7' : values.initialColor;
    std::string output;
    output.reserve(input.size() < limit ? input.size() : limit);
    size_t position = 0;
    while (position < input.size() && output.size() < limit) {
        if (input[position] == '[' && position + 2 < input.size() &&
            input[position + 2] == ']') {
            const char letter = input[position + 1];
            if (letter >= '1' && letter <= '9') {
                const size_t index = static_cast<size_t>(letter - '1');
                if (index < values.args.size()) {
                    if (!AppendCustomCommandValue(output, values.args[index], limit)) break;
                }
                position += 3;
                continue;
            }
            if (letter == 'n' || letter == 'N') {
                if (values.shortcutsEnabled && values.hasPlayer) {
                    const std::string value = ChatShortcutField(values.chat, CHAT_SHORTCUT_NAME);
                    if (!AppendCustomCommandValue(output, value, limit)) break;
                    if (output.size() + 2 > limit) break;
                    output.push_back('^');
                    output.push_back(chatColor);
                } else if (!AppendCustomCommandValue(output, values.legacyName, limit)) {
                    break;
                }
                position += 3;
                continue;
            }
            if (letter == 'd' || letter == 'D') {
                if (values.hasLegacyTarget) {
                    if (!AppendCustomCommandValue(output, values.legacyTarget, limit)) break;
                } else if (values.shortcutsEnabled && values.hasPlayer) {
                    const std::string value = ChatShortcutField(values.chat, CHAT_SHORTCUT_KILLED);
                    if (!AppendCustomCommandValue(output, value, limit)) break;
                    if (output.size() + 2 > limit) break;
                    output.push_back('^');
                    output.push_back(chatColor);
                }
                // Legacy fallback: no target -> empty replacement.
                position += 3;
                continue;
            }
            const ChatShortcutKind kind = ChatShortcutKindFor(letter);
            if (kind != CHAT_SHORTCUT_NONE && values.shortcutsEnabled && values.hasPlayer) {
                const std::string value = ChatShortcutField(values.chat, kind);
                if (!AppendCustomCommandValue(output, value, limit)) break;
                if (IsPlayerNameShortcut(kind)) {
                    if (output.size() + 2 > limit) break;
                    output.push_back('^');
                    output.push_back(chatColor);
                }
                position += 3;
                continue;
            }
            // Disabled chat shortcut or unknown placeholder: preserve literal.
        }
        if (IsEtColorStart(input, position)) {
            if (output.size() + 2 > limit) break;
            output.push_back('^');
            output.push_back(input[position + 1]);
            chatColor = input[position + 1];
            position += 2;
            continue;
        }
        if (!AppendChatLiteral(output, input, position, limit, false)) break;
    }
    return output;
}

} // namespace parazit

#endif // BGAME_PARAZIT_CHAT_SHORTCUTS_H
