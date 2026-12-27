#include "../src/game/parazit_funny_messages.h"
#include "../src/game/parazit_funny_names.h"
#include <cassert>
#include <cmath>
#include <cstring>
#include <set>
#include <string>

using namespace parazit::funnybot;

static std::string StripColors(const std::string& value) {
    std::string out;
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '^' && i + 1 < value.size()) { ++i; continue; }
        out.push_back(value[i]);
    }
    return out;
}

int main() {
    const auto& database = Messages();
    assert(database.messages.size() == 2400);
    std::set<std::string> texts, codes;
    int perLanguage[5] = {};
    int cleanCount[5] = {}, mildCount[5] = {}, strongCount[5] = {};
    int categoryTier[5][8][3] = {};
    for (const auto& message : database.messages) {
        assert(message.id >= 1 && message.id <= 2400);
        assert(message.text && *message.text);
        assert(texts.insert(message.text).second);
        assert(codes.insert(message.code).second);
        const std::size_t length = std::strlen(message.text);
        assert(length >= 3 && length <= 160);
        for (std::size_t i = 0; i < length; ++i) {
            const unsigned char c = static_cast<unsigned char>(message.text[i]);
            assert(c >= 32 && c <= 126);
            assert(c != '"' && c != '\\');
        }
        const int lang = static_cast<int>(message.language);
        const int prof = static_cast<int>(message.profanity);
        const int cat = static_cast<int>(message.category);
        assert(lang >= 1 && lang <= 4);
        assert(prof >= 0 && prof <= 2);
        assert(cat >= 0 && cat < 8);
        ++perLanguage[lang];
        if (prof == 0) ++cleanCount[lang];
        else if (prof == 1) ++mildCount[lang];
        else ++strongCount[lang];
        ++categoryTier[lang][cat][prof];
        const char* langCode = LanguageCode(message.language);
        assert(message.code.size() == 7);
        assert(message.code.compare(0, 2, langCode) == 0);
        assert(message.code[2] == '_');
        const char tier = message.code[3];
        assert(tier == (prof == 0 ? 'C' : prof == 1 ? 'M' : 'S'));
        const int index = std::stoi(message.code.substr(4));
        if (prof == 0) assert(index >= 1 && index <= 100);
        else assert(index >= 1 && index <= 250);
    }
    for (int lang = 1; lang <= 4; ++lang) {
        assert(perLanguage[lang] == 600);
        assert(cleanCount[lang] == 100);
        assert(mildCount[lang] == 250);
        assert(strongCount[lang] == 250);
        for (int cat = 0; cat < 8; ++cat)
            for (int prof = 0; prof < 3; ++prof)
                assert(categoryTier[lang][cat][prof] > 0);
    }
    assert(FindMessageByCode("EN_C001") && FindMessageByCode("RO_M250"));
    assert(FindMessageByCode("HU_S250") && FindMessageByCode("PL_C100"));
    assert(!FindMessageByCode("EN_X001"));

    // Conversation scripts cover every language/profanity tier and never mix languages.
    const auto& scripts = ConversationScripts();
    assert(scripts.size() == 400);
    std::set<int> conversationLines;
    int scriptCountByLanguage[5][3] = {};
    int contextCount[5][3][6] = {};
    for (const auto& script : scripts) {
        assert(script.lines >= 2 && script.lines <= 3);
        assert(static_cast<int>(script.language) >= 1 && static_cast<int>(script.language) <= 4);
        assert(static_cast<int>(script.context) >= 0 &&
               static_cast<int>(script.context) < static_cast<int>(ConversationContext::Count));
        ++scriptCountByLanguage[static_cast<int>(script.language)][static_cast<int>(script.profanity)];
        ++contextCount[static_cast<int>(script.language)][static_cast<int>(script.profanity)]
                     [static_cast<int>(script.context)];
        for (int i = 0; i < script.lines; ++i) {
            assert(script.messageIds[i] >= 0 && script.messageIds[i] < 2400);
            const auto& message = database.messages[static_cast<std::size_t>(script.messageIds[i])];
            assert(message.language == script.language);
            assert(message.profanity == script.profanity);
            assert(message.category == MessageCategory::Conversation);
            assert(conversationLines.insert(script.messageIds[i]).second);
        }
    }
    assert(conversationLines.size() == 208 * 4);
    for (int lang = 1; lang <= 4; ++lang) {
        assert(scriptCountByLanguage[lang][0] == 4);
        assert(scriptCountByLanguage[lang][1] == 48);
        assert(scriptCountByLanguage[lang][2] == 48);
        assert(contextCount[lang][0][static_cast<int>(ConversationContext::General)] == 4);
        for (int tier = 1; tier <= 2; ++tier) {
            assert(contextCount[lang][tier][static_cast<int>(ConversationContext::General)] == 3);
            for (int ctx = 1; ctx < static_cast<int>(ConversationContext::Count); ++ctx)
                assert(contextCount[lang][tier][ctx] == 9);
        }
    }
    assert(std::strcmp(ConversationContextName(ConversationContext::Medic), "MEDIC") == 0);
    assert(ConversationContextFromName("voice_ammo") == ConversationContext::Ammo);
    assert(ConversationContextFromName("voice_medic") == ConversationContext::Medic);
    assert(ConversationContextFromName("artillery") == ConversationContext::Artillery);
    assert(ConversationContextFromName("death") == ConversationContext::Death);
    assert(ConversationContextFromName("objective_explosive") == ConversationContext::Objective);
    assert(ConversationContextFromName("unknown") == ConversationContext::General);
    assert(std::strcmp(EmotionName(Emotion::Scared), "Scared") == 0);
    assert(EmotionChancePercent(Emotion::Angry) == 120);
    assert(EmotionChancePercent(Emotion::Scared) == 70);
    assert(EmotionCategory(Emotion::Happy) == MessageCategory::Emote);
    assert(EmotionCategory(Emotion::Sad) == MessageCategory::Death);
    assert(EmotionCategory(Emotion::Scared) == MessageCategory::Support);

    // Every event maps to a populated category and has a unique log code.
    std::set<std::string> eventCodes;
    for (int i = 0; i < static_cast<int>(FunnyEvent::Count); ++i) {
        const auto event = static_cast<FunnyEvent>(i);
        const auto category = CategoryForEvent(event);
        assert(static_cast<unsigned int>(category) < 8u);
        for (int lang = 1; lang <= 4; ++lang)
            for (int prof = 0; prof < 3; ++prof)
                assert(categoryTier[lang][static_cast<int>(category)][prof] > 0);
        const std::string code = EventCode(event);
        assert(!code.empty() && code != "UNKNOWN");
        assert(eventCodes.insert(code).second);
    }
    assert(eventCodes.size() == static_cast<std::size_t>(FunnyEvent::Count));
    assert(EventPriority(FunnyEvent::RevengeKill) > EventPriority(FunnyEvent::NormalKill));
    assert(EventPriority(FunnyEvent::Victory) >= 8);

    // Language filtering, clamps and mixed-language balance.
    FunnyMessageSelector selector(1234567u);
    for (int lang = 1; lang <= 4; ++lang) {
        selector.ResetForTests(1234567u);
        for (int i = 0; i < 60; ++i) {
            const auto s = selector.Select(FunnyEvent::NormalKill, lang, 0, 0, 1, 50, Personality::Rage, true);
            assert(s.message != nullptr);
            assert(static_cast<int>(s.message->language) == lang);
            assert(s.message->profanity == Profanity::Clean);
            assert(s.message->category == MessageCategory::Combat);
        }
    }
    selector.ResetForTests(1234567u);
    assert(selector.Select(FunnyEvent::NormalKill, 0, 0, 0, 1, 50, Personality::Rage, true).message == nullptr);
    assert(selector.Select(FunnyEvent::NormalKill, 99, 0, 0, 1, 50, Personality::Rage, true).message != nullptr);
    selector.ResetForTests(1234567u);
    int mixedCounts[5] = {};
    for (int i = 0; i < 400; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 5, 0, 0, 1, 50, Personality::Rage, true);
        assert(s.message != nullptr);
        ++mixedCounts[static_cast<int>(s.message->language)];
    }
    for (int lang = 1; lang <= 4; ++lang) assert(mixedCounts[lang] == 100);

    // Profanity modes and mixed chance.
    selector.ResetForTests(42);
    for (int i = 0; i < 300; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 100, 1, 50, Personality::Rage, true);
        assert(s.message && s.message->profanity == Profanity::Clean);
    }
    selector.ResetForTests(42);
    int clean = 0, mild = 0, strong = 0;
    for (int i = 0; i < 600; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 1, 100, 1, 50, Personality::Rage, true);
        assert(s.message && s.message->profanity != Profanity::Strong);
        if (s.message->profanity == Profanity::Clean) ++clean; else ++mild;
    }
    assert(clean > 0 && mild > 0);
    selector.ResetForTests(42);
    clean = mild = strong = 0;
    for (int i = 0; i < 900; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 2, 0, 1, 50, Personality::Rage, true);
        assert(s.message != nullptr);
        if (s.message->profanity == Profanity::Clean) ++clean;
        else if (s.message->profanity == Profanity::Mild) ++mild;
        else ++strong;
    }
    assert(clean > 0 && mild > 0 && strong > 0);
    for (int chance : {0, 25, 50, 100}) {
        selector.ResetForTests(777 + chance);
        int obscene = 0;
        const int total = 4000;
        for (int i = 0; i < total; ++i) {
            const auto s = selector.Select(FunnyEvent::NormalKill, 1, 3, chance, 1, 50, Personality::Rage, true);
            assert(s.message != nullptr);
            if (s.message->profanity != Profanity::Clean) ++obscene;
        }
        if (chance == 0) assert(obscene == 0);
        else if (chance == 100) assert(obscene == total);
        else {
            const double ratio = static_cast<double>(obscene) / total * 100.0;
            assert(std::fabs(ratio - chance) < 5.0);
        }
    }

    // Shuffle bag: no repeat until the eligible pool is exhausted, and no
    // immediate repeat after reshuffle.
    selector.ResetForTests(99);
    std::set<int> seen;
    int previous = -1;
    for (int i = 0; i < 22; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 1, 50, Personality::Rage, true);
        assert(s.message != nullptr);
        assert(seen.insert(s.message->id).second);
        assert(s.message->id != previous);
        previous = s.message->id;
        assert(!s.duplicate);
    }
    for (int cycle = 0; cycle < 4; ++cycle) {
        std::set<int> round;
        for (int i = 0; i < 22; ++i) {
            const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 1, 50, Personality::Rage, true);
            assert(s.message != nullptr);
            assert(round.insert(s.message->id).second);
            assert(s.message->id != previous);
            previous = s.message->id;
        }
        assert(round.size() == 22);
    }
    // Very small pools and no-repeat larger than the pool must not block.
    selector.ResetForTests(555);
    previous = -1;
    for (int i = 0; i < 60; ++i) {
        const auto s = selector.Select(FunnyEvent::ObjectivePickup, 1, 0, 0, 1, 800, Personality::Rage, true);
        assert(s.message != nullptr);
        assert(s.message->id != previous);
        previous = s.message->id;
    }
    // Rotation disabled still avoids immediate repeats.
    selector.ResetForTests(222);
    previous = -1;
    for (int i = 0; i < 200; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 0, 50, Personality::Rage, true);
        assert(s.message != nullptr);
        assert(s.message->id != previous);
        assert(!s.rotationActive);
        previous = s.message->id;
    }

    // Cross-map selector state survives a compact serialization round trip and
    // blocks recent repeats after the simulated module reload.
    selector.ResetForTests(777);
    std::set<int> beforeReload;
    for (int i = 0; i < 10; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 1, 50, Personality::Rage, true);
        assert(s.message != nullptr);
        beforeReload.insert(s.message->id);
    }
    const std::string persisted = selector.SerializeState();
    assert(!persisted.empty() && persisted.size() < 255);
    // Simulate game-module reload: a fresh selector starts empty, then restores.
    FunnyMessageSelector reloaded(1);
    assert(reloaded.Select(FunnyEvent::NormalKill, 1, 0, 0, 1, 50, Personality::Rage, true).message != nullptr);
    assert(reloaded.RestoreState(persisted));
    for (int i = 0; i < 12; ++i) {
        const auto s = reloaded.Select(FunnyEvent::NormalKill, 1, 0, 0, 1, 50, Personality::Rage, true);
        assert(s.message != nullptr);
        assert(beforeReload.find(s.message->id) == beforeReload.end());
    }
    assert(!reloaded.RestoreState(""));
    assert(!reloaded.RestoreState("2,1,AA,AA,0,"));
    assert(!reloaded.RestoreState("1,1,AA,AA,1,Z"));
    assert(!reloaded.RestoreState("1,99999999999,AA,AA,0,"));

    // Personalities: stable mapping, distinct names, probability bounds and
    // category/style influence; global language/profanity stay authoritative.
    std::set<std::string> personalityNames;
    for (int i = 0; i < static_cast<int>(Personality::Count); ++i) {
        const auto p = static_cast<Personality>(i);
        assert(personalityNames.insert(PersonalityName(p)).second);
        assert(PersonalityChance(p, 0) == 0);
        assert(PersonalityChance(p, 100) == 100);
        const int adjusted = PersonalityChance(p, 50);
        assert(adjusted >= 0 && adjusted <= 100);
    }
    assert(PersonalityForName("^1Toast^3Master") == PersonalityForName("^4toast^7master"));
    assert(PersonalityForName("^1[BOT]^3Panzer^1Pizza") == Personality::PanzerManiac);
    assert(PersonalityForName("^4[BOT]^3Chicken^3Chuck") == Personality::Coward);
    assert(PersonalityForName("^3Doctor^2Oops") == Personality::CrazyMedic);
    assert(PersonalityForName("^1Camping^7Grandma") == Personality::Camper);
    assert(PersonalityChance(Personality::SilentKiller, 50) < 50);
    assert(PersonalityChance(Personality::DramaQueen, 50) > 50);
    selector.ResetForTests(31337);
    int panzerCombat = 0, panzerExplosive = 0;
    for (int i = 0; i < 600; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 0, 50,
                                       Personality::PanzerManiac, true);
        assert(s.message != nullptr && s.message->profanity == Profanity::Clean);
        assert(s.message->language == Language::English);
        if (s.message->category == MessageCategory::Combat) ++panzerCombat;
        else if (s.message->category == MessageCategory::Explosive) ++panzerExplosive;
        else assert(false);
    }
    assert(panzerCombat > 0 && panzerExplosive > 0);
    selector.ResetForTests(31337);
    for (int i = 0; i < 200; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 0, 50,
                                       Personality::PanzerManiac, false);
        assert(s.message != nullptr && s.message->category == MessageCategory::Combat);
    }

    // Conversation selection respects language, profanity and rotation.
    selector.ResetForTests(2025);
    std::set<std::string> usedConversationScripts;
    for (int i = 0; i < 400; ++i) {
        const auto c = selector.SelectConversation(5, 0, 0, 1, 50, Personality::Rage, true);
        assert(c.script != nullptr);
        assert(c.script->language == Language::English || c.script->language == Language::Romanian ||
               c.script->language == Language::Hungarian || c.script->language == Language::Polish);
        assert(c.script->profanity == Profanity::Clean);
        for (int line = 0; line < c.script->lines; ++line) {
            const auto& msg = database.messages[static_cast<std::size_t>(c.script->messageIds[line])];
            assert(msg.language == c.script->language);
            assert(msg.category == MessageCategory::Conversation);
            assert(msg.profanity == Profanity::Clean);
        }
        usedConversationScripts.insert(std::to_string(reinterpret_cast<std::uintptr_t>(c.script)));
    }
    assert(usedConversationScripts.size() == 16); // 4 clean scripts x 4 languages
    selector.ResetForTests(2026);
    for (int i = 0; i < 300; ++i) {
        const auto c = selector.SelectConversation(1, 3, 100, 1, 50, Personality::Rage, true);
        assert(c.script && c.script->language == Language::English && c.script->profanity != Profanity::Clean);
    }
    selector.ResetForTests(2027);
    for (int i = 0; i < 100; ++i)
        assert(selector.SelectConversation(0, 0, 0, 1, 50, Personality::Rage, true).script == nullptr);
    // Contextual conversation selection keeps language/tier and returns only
    // scripts from the requested context; all 9 scripts per tier (18 total)
    // for each context are reachable under obscene selection.
    for (int ctx = 1; ctx < static_cast<int>(ConversationContext::Count); ++ctx) {
        const auto requested = static_cast<ConversationContext>(ctx);
        selector.ResetForTests(9000 + ctx);
        std::set<std::string> used;
        for (int i = 0; i < 72; ++i) {
            const auto c = selector.SelectConversation(1, 3, 100, 1, 50, Personality::Rage, true, requested);
            assert(c.script != nullptr);
            assert(c.script->context == requested);
            assert(c.script->language == Language::English);
            assert(c.script->profanity == Profanity::Mild || c.script->profanity == Profanity::Strong);
            assert(c.script->lines == 2);
            used.insert(std::to_string(reinterpret_cast<std::uintptr_t>(c.script)));
        }
        assert(used.size() == 18);
    }
    // Clean has no specific contextual scripts: it falls back to general clean scripts.
    selector.ResetForTests(2028);
    const auto cleanContext = selector.SelectConversation(1, 0, 0, 1, 50, Personality::Rage, true,
        ConversationContext::Medic);
    assert(cleanContext.script && cleanContext.script->language == Language::English &&
           cleanContext.script->profanity == Profanity::Clean &&
           cleanContext.script->context == ConversationContext::General);
    // General obscene pool spans legacy and all contextual scripts (48 mild + 48 strong).
    selector.ResetForTests(2029);
    std::set<std::string> generalObscene;
    for (int i = 0; i < 144; ++i) {
        const auto c = selector.SelectConversation(1, 3, 100, 1, 50, Personality::Rage, true);
        assert(c.script && c.script->language == Language::English &&
               (c.script->profanity == Profanity::Mild || c.script->profanity == Profanity::Strong));
        generalObscene.insert(std::to_string(reinterpret_cast<std::uintptr_t>(c.script)));
    }
    assert(generalObscene.size() == 96);
    // Emotion influences category selection only when enabled, and global
    // language/profanity settings remain authoritative.
    selector.ResetForTests(6040);
    bool happyCombat = false, happyEmote = false;
    for (int i = 0; i < 400; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 0, 50, Personality::Rage,
                                       false, Emotion::Happy, true);
        assert(s.message && s.message->language == Language::English &&
               s.message->profanity == Profanity::Clean);
        if (s.message->category == MessageCategory::Combat) happyCombat = true;
        else if (s.message->category == MessageCategory::Emote) happyEmote = true;
        else assert(false);
    }
    assert(happyCombat && happyEmote);
    selector.ResetForTests(6041);
    for (int i = 0; i < 200; ++i) {
        const auto s = selector.Select(FunnyEvent::NormalKill, 1, 0, 0, 0, 50, Personality::Rage,
                                       false, Emotion::Happy, false);
        assert(s.message && s.message->category == MessageCategory::Combat);
    }

    // Original names: at least 100, unique after stripping colors, ET color
    // codes only, and safe ET netname length (including NUL terminator).
    assert(FunnyBotNameCount >= 100);
    std::set<std::string> stripped;
    for (const char* raw : kFunnyBotNames) {
        assert(raw != nullptr);
        const std::string name(raw);
        assert(!name.empty() && name.size() <= 35);
        assert(name.find('^') != std::string::npos);
        for (std::size_t i = 0; i < name.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(name[i]);
            assert(c >= 32 && c <= 126 && c != '"' && c != '\\');
            if (c == '^') {
                ++i;
                assert(i < name.size());
                assert(name[i] >= '1' && name[i] <= '7');
            }
        }
        assert(stripped.insert(StripColors(name)).second);
    }
    return 0;
}
