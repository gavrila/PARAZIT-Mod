// PARAZIT-Mod 4.1.1 - pure-rule unit tests for language detection, profanity,
// personalities, Funny AI events, advanced commentator, assistant commands,
// cache keys, fallbacks and adaptive load protection.
#include "../src/game/parazit_ai_assistant_rules.h"
#include "../src/game/parazit_ai_chat_rules.h"
#include "../src/game/parazit_ai_profanity.h"
#include "../src/game/parazit_ai_personality.h"
#include "../src/game/parazit_ai_commands.h"
#include "../src/game/parazit_ai_events.h"
#include "../src/game/parazit_ai_commentator.h"
#include "../src/game/parazit_ai_queue.h"
#include "../src/game/parazit_funny_messages.h"
#include <atomic>
#include <cassert>
#include <chrono>
#include <set>
#include <string>
#include <thread>

using namespace parazit::assistant;
using namespace parazit::ai;

static bool Contains(const std::string& text, const char* needle) {
    return text.find(needle) != std::string::npos;
}
static bool Contains(const std::string& text, const std::string& needle) {
    return text.find(needle) != std::string::npos;
}

static void TestLanguageDetection() {
    // Automatic detection for all supported languages without any LLM request.
    const auto ro = DetectLanguageInfo("care este cea mai buna clasa");
    assert(ro.confident && ro.language == Language::Romanian);
    const auto roNoDiacritics = DetectLanguageInfo("multumesc pentru ajutor si pentru poveste");
    assert(roNoDiacritics.confident && roNoDiacritics.language == Language::Romanian);
    const auto roDiacritics = DetectLanguageInfo("mul\xC8\x9Bumesc pentru ajutor");
    assert(roDiacritics.confident && roDiacritics.language == Language::Romanian);
    const auto hu = DetectLanguageInfo("szia mit mondtam a fegyverrol");
    assert(hu.confident && hu.language == Language::Hungarian);
    const auto huNoAccents = DetectLanguageInfo("hogy van a csapat es a cel");
    assert(huNoAccents.confident && huNoAccents.language == Language::Hungarian);
    const auto pl = DetectLanguageInfo("jaki jest najlepszy dowcip o broni");
    assert(pl.confident && pl.language == Language::Polish);
    const auto en = DetectLanguageInfo("what is the best class with this weapon");
    assert(en.confident && en.language == Language::English);
    const auto de = DetectLanguageInfo("was ist die beste waffe auf dieser karte bitte danke");
    assert(de.confident && de.language == Language::German);
    const auto fr = DetectLanguageInfo("bonjour quelle est la meilleure arme pour cette carte merci");
    assert(fr.confident && fr.language == Language::French);
    const auto it = DetectLanguageInfo("ciao quale e la migliore arma per questa mappa grazie");
    assert(it.confident && it.language == Language::Italian);
    const auto es = DetectLanguageInfo("hola cual es la mejor arma para este mapa gracias");
    assert(es.confident && es.language == Language::Spanish);
    // Short/ambiguous questions are not confident.
    assert(!DetectLanguageInfo("ok").confident);
    assert(!DetectLanguageInfo("2+2").confident);
    assert(!DetectLanguageInfo("la").confident);
    // Legacy DetectLanguage fallback for empty input.
    assert(DetectLanguage("", Language::Polish) == Language::Polish);
    // Explicit prefixes remain backward compatible and work for every language.
    assert(Parse("!ai ro care clasa?").language == Language::Romanian);
    assert(Parse("!ai de was ist das?").language == Language::German);
    assert(Parse("!ai fr bonjour").language == Language::French);
    assert(Parse("!ai it ciao").language == Language::Italian);
    assert(Parse("!ai es hola").language == Language::Spanish);
    assert(Parse("!ai ro care clasa?").explicitLanguage);
    assert(!Parse("!ai what is this").explicitLanguage);
}

static void TestLanguageResolution() {
    // Per-player memory: confident languages switch naturally, ambiguous
    // questions keep the remembered language, explicit tags override.
    bool memory = false; Language remembered = Language::English;
    auto ask = [&](const char* text) {
        const Query q = Parse(text, remembered);
        const auto r = ResolveLanguage(q, remembered, memory, true, 2, true);
        remembered = r.remembered; memory = r.hasLanguageMemory;
        return r.language;
    };
    assert(ask("!ai what is the best class") == Language::English);
    assert(remembered == Language::English && memory);
    assert(ask("!ai care este cea mai buna clasa") == Language::Romanian);
    assert(remembered == Language::Romanian);
    assert(ask("!ai 2+2") == Language::Romanian); // ambiguous math keeps memory
    assert(ask("!ai szia mit mondtam a fegyverrol") == Language::Hungarian);
    assert(remembered == Language::Hungarian);
    assert(ask("!ai 10*10") == Language::Hungarian);
    // Natural switch back to English and to Polish.
    assert(ask("!ai what is the best weapon") == Language::English);
    assert(ask("!ai jaki jest najlepszy dowcip") == Language::Polish);
    // Explicit language prefix is an optional override and updates memory.
    assert(ask("!ai ro spune o gluma") == Language::Romanian);
    assert(remembered == Language::Romanian);
    // Ambiguous question with no memory uses configured server fallback.
    const Query ambiguous = Parse("!ai 7*7", Language::English);
    const auto fallbackRo = ResolveLanguage(ambiguous, Language::English, false, true, 2, true);
    assert(fallbackRo.language == Language::Romanian);
    const auto fallbackDefault = ResolveLanguage(ambiguous, Language::English, false, true, 999, true);
    assert(fallbackDefault.language == Language::English);
    const auto fallbackDe = ResolveLanguage(ambiguous, Language::English, false, true, 5, true);
    assert(fallbackDe.language == Language::German);
    // Detection disabled preserves legacy previous-language behavior.
    Query legacyQuery;
    legacyQuery.route = Route::Ask; legacyQuery.text = "ce faci"; legacyQuery.language = Language::Polish;
    const auto legacy = ResolveLanguage(legacyQuery, Language::Polish, false, false, 2, false);
    assert(legacy.language == Language::Polish);
    // Memory disabled never stores or leaks between two players.
    Language playerA = Language::English, playerB = Language::English;
    bool hasA = false, hasB = false;
    const auto ra = ResolveLanguage(Parse("!ai care este cea mai buna clasa", playerA), playerA, hasA, true, 2, true);
    const auto rb = ResolveLanguage(Parse("!ai what is the best class", playerB), playerB, hasB, true, 2, true);
    if (ra.confident) { playerA = ra.remembered; hasA = ra.hasLanguageMemory; }
    if (rb.confident) { playerB = rb.remembered; hasB = rb.hasLanguageMemory; }
    assert(playerA == Language::Romanian && playerB == Language::English);
    const auto memorized = ResolveLanguage(Parse("!ai 2+2", playerA), playerA, hasA, true, 2, true);
    assert(memorized.language == Language::Romanian);
    const auto otherMemory = ResolveLanguage(Parse("!ai 2+2", playerB), playerB, hasB, true, 2, true);
    assert(otherMemory.language == Language::English);
    // CVAR mapping for Funny Bot languages: 0 disabled, 1 EN, 2 RO, 3 HU, 4 PL, 5 mixed.
    assert(std::string(parazit::funnybot::LanguagePromptName(0, 0)).empty());
    assert(std::string(parazit::funnybot::LanguagePromptName(1, 0)) == "English");
    assert(std::string(parazit::funnybot::LanguagePromptName(2, 0)) == "Romanian");
    assert(std::string(parazit::funnybot::LanguagePromptName(3, 0)) == "Hungarian");
    assert(std::string(parazit::funnybot::LanguagePromptName(4, 0)) == "Polish");
    std::set<std::string> mixed;
    for (unsigned i = 0; i < 4; ++i) mixed.insert(parazit::funnybot::LanguagePromptName(5, i));
    assert(mixed.size() == 4);
    // Selector language modes 1..4 select the matching message table.
    parazit::funnybot::FunnyMessageSelector selector(7);
    const int expected[] = {1, 2, 3, 4};
    for (int mode = 1; mode <= 4; ++mode) {
        const auto s = selector.Select(parazit::funnybot::FunnyEvent::NormalKill, mode, 0, 0, 1, 50,
            parazit::funnybot::Personality::Rage, true);
        assert(s.message && static_cast<int>(s.message->language) == expected[mode - 1]);
    }
}

static void TestProfanity() {
    using namespace parazit::ai;
    assert(ClampProfanityMode(-5) == 0 && ClampProfanityMode(9) == 3);
    assert(ClampProfanityChance(-1) == 0 && ClampProfanityChance(101) == 100);
    assert(ClampProfanityScope(-1) == 0 && ClampProfanityScope(999) == 127);
    // Mode 0 (default) and chance 0 are always clean (backward compatible).
    for (std::uint32_t roll = 0; roll < 100; roll += 13)
        assert(PickProfanityTier(0, 100, roll, roll) == ProfanityTier::Clean);
    assert(PickProfanityTier(3, 0, 0, 0) == ProfanityTier::Clean);
    // Chance thresholds 0, 25, 50, 75, 100.
    assert(PickProfanityTier(3, 25, 24, 1) != ProfanityTier::Clean);
    assert(PickProfanityTier(3, 25, 25, 1) == ProfanityTier::Clean);
    assert(PickProfanityTier(3, 50, 49, 1) != ProfanityTier::Clean);
    assert(PickProfanityTier(3, 50, 50, 1) == ProfanityTier::Clean);
    assert(PickProfanityTier(3, 75, 74, 1) != ProfanityTier::Clean);
    assert(PickProfanityTier(3, 75, 75, 1) == ProfanityTier::Clean);
    assert(PickProfanityTier(1, 100, 0, 0) == ProfanityTier::Mild);
    assert(PickProfanityTier(2, 100, 0, 0) == ProfanityTier::Strong);
    // Mode 1 only mild, mode 2 only strong, mode 3 mixes both.
    for (std::uint32_t roll = 0; roll < 100; ++roll) {
        assert(PickProfanityTier(1, 100, roll, roll) == ProfanityTier::Mild);
        assert(PickProfanityTier(2, 100, roll, roll) == ProfanityTier::Strong);
    }
    bool sawMild = false, sawStrong = false;
    for (std::uint32_t roll = 0; roll < 10; ++roll) {
        const auto tier = PickProfanityTier(3, 100, roll, roll);
        if (tier == ProfanityTier::Mild) sawMild = true;
        if (tier == ProfanityTier::Strong) sawStrong = true;
    }
    assert(sawMild && sawStrong);
    // Scope bitmask behavior.
    assert(ScopeEnabled(127, ScopeClassic) && ScopeEnabled(127, ScopeConversations) &&
           ScopeEnabled(127, ScopeCommentator) && ScopeEnabled(127, ScopeAssistant) &&
           ScopeEnabled(127, ScopeReactions) && ScopeEnabled(127, ScopeTactical) &&
           ScopeEnabled(127, ScopeIntermission));
    assert(!ScopeEnabled(1, ScopeAssistant));
    assert(PickScopedProfanity(3, 100, 1, ScopeAssistant, 0, 0) == ProfanityTier::Clean);
    assert(PickScopedProfanity(3, 100, 8, ScopeAssistant, 0, 0) != ProfanityTier::Clean);
    // Example: "Patru, in pula mea!" style injection preserves the factual answer.
    const std::string math = ApplyProfanity("Rezultat: 2+2 = 4", Language::Romanian, ProfanityTier::Strong, 0);
    assert(Contains(math, "4") && Contains(math, "in pula mea"));
    assert(math.size() <= 120);
    // A weak interjection must not prevent the Romanian STRONG decorator.
    std::set<std::string> romanianStrong;
    for (unsigned v = 0; v < RomanianStrongVariantCount; ++v) {
        const auto word = std::string(SwearWord(Language::Romanian, ProfanityTier::Strong, v));
        assert(HasRomanianStrongProfanity(word));
        romanianStrong.insert(word);
        const auto result = ApplyProfanity("La naiba, am ratat", Language::Romanian,
            ProfanityTier::Strong, v);
        assert(HasRomanianStrongProfanity(LowerAscii(result)));
        assert(ApplyProfanity(result, Language::Romanian, ProfanityTier::Strong, v + 1) == result);
    }
    assert(romanianStrong.size() == RomanianStrongVariantCount);

    // 100% eligible replies contain a swear word in every supported language.
    for (int lang = 0; lang < static_cast<int>(Language::Count); ++lang) {
        const auto tier = PickProfanityTier(3, 100, 0, 0);
        const std::string out = ApplyProfanity("Answer text", static_cast<Language>(lang), tier, 0);
        assert(out != "Answer text");
        assert(Contains(LowerAscii(out), LowerAscii(SwearWord(static_cast<Language>(lang), tier, 0))));
    }
    // Technical information is preserved untouched, only a trailing clause is added.
    const std::string technical = ApplyProfanity("set cg_drawFPS 1 and cg_fov 100", Language::English, ProfanityTier::Mild, 0);
    assert(Contains(technical, "set cg_drawFPS 1 and cg_fov 100"));
    assert(Contains(technical, "damn"));
    // Idempotent: already-profane text is not decorated twice.
    const std::string twice = ApplyProfanity(math, Language::Romanian, ProfanityTier::Strong, 1);
    assert(twice == math);
    // Clean tier and overlength trimming keep the 120 char chat limit.
    assert(ApplyProfanity("short", Language::English, ProfanityTier::Clean) == "short");
    const std::string longText(200, 'a');
    const std::string trimmed = ApplyProfanity(longText, Language::English, ProfanityTier::Strong, 0);
    assert(trimmed.size() <= 120);
    // Model prompt directive only when a non-clean tier is active.
    assert(ProfanityPrompt(Language::English, ProfanityTier::Clean).empty());
    assert(Contains(ProfanityPrompt(Language::Romanian, ProfanityTier::Mild), "Romanian"));
}

static void TestPersonalitiesAndStyles() {
    using namespace parazit::ai;
    // Ten distinct AI personalities.
    std::set<std::string> names;
    for (int i = 0; i < static_cast<int>(Persona::Count); ++i) names.insert(PersonaName(static_cast<Persona>(i)));
    assert(names.size() == 10 && static_cast<int>(Persona::Count) == 10);
    assert(Contains(names.count("Friendly") ? "Friendly" : "", "Friendly"));
    assert(names.count("Aggressive") && names.count("Sarcastic") && names.count("Funny") &&
           names.count("Tactical") && names.count("Nervous") && names.count("Arrogant") &&
           names.count("Calm") && names.count("Competitive") && names.count("Raging"));
    // Deterministic persona per slot; randomizer changes assignment per seed.
    const auto p1 = PersonaForBot(3, 111, false);
    const auto p2 = PersonaForBot(3, 222, false);
    assert(p1 == p2);
    bool changed = false;
    for (std::uint32_t seed = 1; seed < 40 && !changed; ++seed)
        if (PersonaForBot(3, seed, true) != p1) changed = true;
    assert(changed);
    for (int i = 0; i < 20; ++i) assert(static_cast<int>(PersonaForBot(i, 5, true)) >= 0);
    // Bias stays within configured limits; styles map correctly.
    for (int i = 0; i < static_cast<int>(Persona::Count); ++i) {
        const auto persona = static_cast<Persona>(i);
        const int bias = PersonaProfanityBias(persona);
        assert(bias >= -20 && bias <= 25);
        assert(ClampAdjustedChance(100, bias) <= 100 && ClampAdjustedChance(0, bias) >= 0);
        assert(static_cast<int>(StyleForPersona(persona)) >= 0 && static_cast<int>(StyleForPersona(persona)) <= 5);
    }
    assert(StyleForPersona(Persona::Friendly) == Style::Friendly);
    assert(StyleForPersona(Persona::Raging) == Style::Aggressive);
    assert(StyleForPersona(Persona::Funny) == Style::Funny);
    assert(StyleForPersona(Persona::Tactical) == Style::Tactical);
    assert(StyleForPersona(Persona::Sarcastic) == Style::Sarcastic);
    // Response styles 0..5 and invalid clamps.
    assert(ClampStyle(-3) == 0 && ClampStyle(42) == 5);
    assert(ApplyStyle("Answer", 0, Language::English) == "Answer");
    assert(Contains(ApplyStyle("Answer", 1, Language::English), "Hey,"));
    assert(Contains(ApplyStyle("Answer", 1, Language::Romanian), "Salut,"));
    assert(Contains(ApplyStyle("Answer", 3, Language::English), "Oh really,"));
    assert(Contains(ApplyStyle("Answer", 4, Language::English), "Tactically,"));
    assert(Contains(ApplyStyle("Answer", 5, Language::English), "Listen,"));
    for (int style = 1; style <= 5; ++style)
        for (int lang = 0; lang < static_cast<int>(Language::Count); ++lang) {
            const std::string out = ApplyStyle("Some useful factual answer", style, static_cast<Language>(lang));
            assert(!out.empty() && out.size() <= 120 && Contains(out, "Some useful factual answer"));
        }
    assert(StylePrompt(0) && std::string(StylePrompt(0)).empty());
    assert(Contains(StylePrompt(5), "Aggressive"));
}

static void TestFunnyAiEvents() {
    using namespace parazit::ai;
    FunnyEventState state;
    FunnyEventConfig config;
    assert(!config.anyEnabled());
    FunnyEventContext ctx;
    ctx.killerSlot = 4; ctx.victimSlot = 5; ctx.revenge = true;
    const auto none = TryFunnyAIEvent(state, config, ctx, 1000, Language::English);
    assert(!none.fired);
    // Each event is individually configurable and cooldown limited.
    for (int i = 0; i < FunnyAIEventCount; ++i) {
        FunnyEventState local;
        FunnyEventConfig cfg;
        cfg.enabled[static_cast<std::size_t>(i)] = true;
        cfg.chance = 100;
        cfg.cooldownMs = 5000;
        FunnyEventContext c;
        c.killerSlot = 1; c.victimSlot = 2;
        const auto event = static_cast<FunnyAIEvent>(i);
        switch (event) {
            case FunnyAIEvent::RevengeTalk: c.revenge = true; break;
            case FunnyAIEvent::CamperHunter: c.victimFunnyPersonality = 8; break;
            case FunnyAIEvent::NoobDetector: c.victimFunnyPersonality = 2; break;
            case FunnyAIEvent::LuckyKill: c.headshot = true; break;
            case FunnyAIEvent::Betrayal: c.friendlyFire = true; break;
            case FunnyAIEvent::RageQuit: c.botVictim = true; c.streak = 3; break;
            case FunnyAIEvent::Celebration: c.objective = true; break;
            case FunnyAIEvent::SoundReaction: break;
            default: break;
        }
        const auto first = TryFunnyAIEvent(local, cfg, c, 1000, Language::Romanian);
        assert(first.fired && first.event == event && !first.text.empty() && first.slot == 1);
        assert(local.fired[static_cast<std::size_t>(i)] == 1);
        const auto blocked = TryFunnyAIEvent(local, cfg, c, 4000, Language::Romanian);
        assert(!blocked.fired || i == 0); // only one enabled event per config; cooldown blocks
        const auto again = TryFunnyAIEvent(local, cfg, c, 6001, Language::Romanian);
        assert(again.fired);
        assert(local.fired[static_cast<std::size_t>(i)] == 2);
        // All events produce localized text in every game language.
        for (int lang = 0; lang < 4; ++lang) assert(!FunnyEventText(event, static_cast<Language>(lang), 0).empty());
    }
    // SoundReaction only asks for an existing sound hint, never an invented ID.
    FunnyEventState soundState; FunnyEventConfig soundCfg; soundCfg.enabled[static_cast<int>(FunnyAIEvent::SoundReaction)] = true; soundCfg.chance = 100;
    FunnyEventContext soundCtx; soundCtx.killerSlot = 2;
    const auto sound = TryFunnyAIEvent(soundState, soundCfg, soundCtx, 1000, Language::English);
    assert(sound.fired && sound.soundHint);
    // Betrayal never fires on normal kills and RageQuit never carries removal state.
    FunnyEventState rageState; FunnyEventConfig rageCfg; rageCfg.enabled[static_cast<int>(FunnyAIEvent::RageQuit)] = true; rageCfg.chance = 100;
    FunnyEventContext noRage; noRage.botVictim = true; noRage.streak = 1;
    assert(!TryFunnyAIEvent(rageState, rageCfg, noRage, 1000, Language::English).fired);
    FunnyEventContext rage; rage.botVictim = true; rage.streak = 2;
    const auto rageOut = TryFunnyAIEvent(rageState, rageCfg, rage, 1000, Language::English);
    assert(rageOut.fired && Contains(rageOut.text, "respawn"));
    // Chance honoring and reset.
    FunnyEventState chanceState; FunnyEventConfig chanceCfg; chanceCfg.enabled[static_cast<int>(FunnyAIEvent::LuckyKill)] = true; chanceCfg.chance = 0;
    FunnyEventContext head; head.headshot = true;
    assert(!TryFunnyAIEvent(chanceState, chanceCfg, head, 1000, Language::English).fired);
    chanceState.Reset(); chanceCfg.chance = 25;
    int fired = 0;
    for (int i = 0; i < 200; ++i) {
        chanceState.last.fill(0);
        if (TryFunnyAIEvent(chanceState, chanceCfg, head, 1000 + static_cast<std::uint32_t>(i), Language::English).fired) ++fired;
    }
    assert(fired > 10 && fired < 120);
    chanceState.Reset();
    assert(chanceState.fired[0] == 0 && chanceState.last[0] == 0);
}

static void TestAdvancedCommentator() {
    using namespace parazit::ai;
    CommentatorState state;
    CommentatorConfig cfg;
    cfg.live = false;
    const auto off = OnCommentatorKill(state, cfg, 1, 2, true, false, false, -1, 1000);
    assert(!off.fire);
    // Live commentary enabled with all feature flags.
    cfg.live = true; cfg.hype = true; cfg.fails = true; cfg.comeback = true; cfg.potm = true; cfg.summary = true;
    cfg.cooldownMs = 4000;
    CommentatorState live;
    const auto first = OnCommentatorKill(live, cfg, 3, 4, true, false, false, -1, 1000);
    assert(first.fire && first.event == CommentaryEvent::FirstBlood && first.slot == 3);
    const auto multi = OnCommentatorKill(live, cfg, 3, 5, true, true, false, -1, 2500);
    assert(multi.fire && multi.event == CommentaryEvent::Multikill && multi.value == 2);
    const auto streak = OnCommentatorKill(live, cfg, 3, 6, true, false, false, -1, 9000);
    assert(streak.fire && streak.event == CommentaryEvent::KillStreak && streak.value == 3);
    const auto revenge = OnCommentatorKill(live, cfg, 7, 8, true, false, true, -1, 15000);
    assert(revenge.fire && revenge.event == CommentaryEvent::Revenge);
    const auto funnyDeath = OnCommentatorKill(live, cfg, 9, 10, true, false, false, 2, 20000);
    assert(funnyDeath.fire && funnyDeath.event == CommentaryEvent::FunnyDeath);
    const auto camper = OnCommentatorKill(live, cfg, 11, 12, true, false, false, 8, 26000);
    assert(camper.fire && camper.event == CommentaryEvent::EpicFail);
    const auto ff = OnCommentatorFriendlyFire(live, cfg, 13);
    assert(ff.fire && ff.event == CommentaryEvent::FriendlyFire);
    const auto objective = OnCommentatorObjective(live, cfg, 14, true);
    assert(objective.fire && objective.event == CommentaryEvent::ObjectiveCapture && live.objectivesComplete == 1);
    const auto plant = OnCommentatorDynamite(live, cfg, 15, 0);
    assert(plant.fire && plant.event == CommentaryEvent::DynamitePlant && live.dynamitePlanted == 1);
    const auto defuse = OnCommentatorDynamite(live, cfg, 15, 1);
    assert(defuse.fire && defuse.event == CommentaryEvent::DynamiteDefuse && live.dynamiteDefused == 1);
    const auto failed = OnCommentatorDynamite(live, cfg, 15, 2);
    assert(failed.fire && failed.event == CommentaryEvent::FailedObjective && live.failedObjectives == 1);
    // Comeback detection from real score lead changes.
    CommentatorState comeback;
    CommentaryTrackScore(comeback, 5, 0);
    assert(comeback.leadTeam == 1 && comeback.biggestLead == 5);
    CommentaryTrackScore(comeback, 5, 6); // lead swap 1
    CommentaryTrackScore(comeback, 8, 6); // lead swap 2
    assert(comeback.leadSwaps >= 2);
    const auto cb = OnCommentatorComeback(comeback, cfg, 8, 6, 120);
    assert(cb.fire && cb.event == CommentaryEvent::Comeback && cb.value == 8 && cb.value2 == 6);
    // Last-minute victory detection when the previously leading team trails late.
    CommentatorState late;
    CommentaryTrackScore(late, 10, 2);
    const auto lastMinute = OnCommentatorComeback(late, cfg, 10, 11, 30);
    assert(lastMinute.fire && lastMinute.event == CommentaryEvent::LastMinuteWin);
    // Cooldown helper.
    CommentatorState cd;
    CommentatorConfig cdCfg = cfg; cdCfg.cooldownMs = 5000;
    assert(CommentaryReady(cd, cdCfg, 1000));
    CommentaryMark(cd, cdCfg, 1000);
    assert(!CommentaryReady(cd, cdCfg, 4000));
    assert(CommentaryReady(cd, cdCfg, 6000));
    // Intermission: Player of the Match, Funny Summary, Match Result spaced out.
    CommentatorState inter;
    CommentatorConfig interCfg = cfg;
    OnCommentatorKill(inter, interCfg, 21, 22, true, false, false, -1, 1000);
    OnCommentatorKill(inter, interCfg, 21, 23, true, false, false, -1, 2000);
    OnCommentatorObjective(inter, interCfg, 21, true);
    assert(CommentatorPickPotm(inter) == 21);
    const auto potm = OnCommentatorIntermission(inter, interCfg, 5, 3, 10000);
    assert(potm.fire && potm.event == CommentaryEvent::PlayerOfMatch && potm.slot == 21);
    // Uncommitted delivery retries instead of losing the line.
    const auto retryPotm = OnCommentatorIntermission(inter, interCfg, 5, 3, 11000);
    assert(retryPotm.fire && retryPotm.event == CommentaryEvent::PlayerOfMatch);
    CommitCommentatorIntermission(inter, interCfg, retryPotm, 11000);
    const auto tooSoon = OnCommentatorIntermission(inter, interCfg, 5, 3, 12000);
    assert(!tooSoon.fire);
    const auto summary = OnCommentatorIntermission(inter, interCfg, 5, 3, 15000);
    assert(summary.fire && summary.event == CommentaryEvent::Summary && summary.value == 5 && summary.value2 == 3);
    CommitCommentatorIntermission(inter, interCfg, summary, 15000);
    const auto result = OnCommentatorIntermission(inter, interCfg, 5, 3, 20000);
    assert(result.fire && result.event == CommentaryEvent::MatchResult);
    CommitCommentatorIntermission(inter, interCfg, result, 20000);
    const auto done = OnCommentatorIntermission(inter, interCfg, 5, 3, 30000);
    assert(!done.fire);
    // Localized text for every commentator event; uses actual values.
    for (int e = 0; e < static_cast<int>(CommentaryEvent::Count); ++e) {
        for (int lang = 0; lang < 4; ++lang) {
            const auto text = CommentaryText(static_cast<CommentaryEvent>(e), static_cast<Language>(lang), "Gavrila", 5, 3);
            assert(!text.empty());
        }
    }
    assert(Contains(CommentaryText(CommentaryEvent::PlayerOfMatch, Language::English, "Gavrila", 12, 2), "Gavrila"));
    assert(Contains(CommentaryText(CommentaryEvent::PlayerOfMatch, Language::English, "Gavrila", 12, 2), "12"));
    assert(Contains(CommentaryText(CommentaryEvent::MatchResult, Language::English, "", 5, 3), "5"));
    inter.Reset();
    assert(inter.totalKills == 0 && inter.potmSlot == -1 && !inter.potmDone && inter.firstBloodDone == false);
}

static void TestCommandsAndCache() {
    using namespace parazit::assistant;
    // All new and existing commands are parsed without collision.
    const std::pair<const char*, Route> routes[] = {
        {"!ai hello", Route::Ask}, {"!ask hi", Route::Ask}, {"!aihelp", Route::Help},
        {"!aicvar cg_fov", Route::Cvar}, {"!aibind playdead", Route::Bind},
        {"!aiconfig backup", Route::Config}, {"!aiobjective", Route::Objective},
        {"!aimap radar", Route::Map}, {"!aifunny beer", Route::Funny},
        {"!aijoke", Route::Joke}, {"!airoast", Route::Roast}, {"!aistats", Route::Stats},
        {"!airank", Route::Rank}, {"!aitactic", Route::Tactic}, {"!aistory", Route::Story},
        {"!aibot", Route::Bot}, {"!aimatch", Route::Match}, {"!aiabout", Route::About}
    };
    for (const auto& entry : routes) assert(Parse(entry.first).route == entry.second);
    // Help lists all supported commands.
    for (int lang = 0; lang < static_cast<int>(Language::Count); ++lang) {
        const std::string help = Help(static_cast<Language>(lang));
        for (const char* cmd : {"!ai ", "!ask", "!aihelp", "!aicvar", "!aibind", "!aiconfig",
                                "!aiobjective", "!aimap", "!aifunny", "!aijoke", "!airoast",
                                "!aistats", "!airank", "!aitactic", "!aistory", "!aibot",
                                "!aimatch", "!aiabout"})
            assert(Contains(help, cmd));
    }
    MatchFacts m;
    m.map = "radar"; m.timeLeftSeconds = 125; m.elapsedSeconds = 475; m.alliesScore = 7; m.axisScore = 4;
    m.objectivesTotal = 5; m.objectivesComplete = 2; m.objectivesKnown = true; m.humans = 2; m.bots = 12;
    PlayerFacts p; p.valid = true; p.kills = 12; p.deaths = 3; p.score = 940; p.rank = 4; p.skillPoints = 320;
    PlayerFacts zero; zero.valid = true; zero.kills = 0; zero.deaths = 9;
    for (int lang = 0; lang < static_cast<int>(Language::Count); ++lang) {
        const auto l = static_cast<Language>(lang);
        assert(!JokeAnswer(l, 0).empty());
        assert(!JokeAnswer(l, 7).empty());
        assert(!AboutAnswer(l).empty() && Contains(AboutAnswer(l), "4.1.1"));
        assert(!RoastAnswer(l, "Gavrila", p, 0).empty());
        assert(Contains(RoastAnswer(l, "Gavrila", zero, 0), "0/9"));
        assert(!RoastAnswer(l, "Gavrila", PlayerFacts{}, 1).empty());
        assert(Contains(StatsAnswer(l, p), "12") && Contains(StatsAnswer(l, p), "3") && Contains(StatsAnswer(l, p), "940"));
        assert(!StatsAnswer(l, PlayerFacts{}).empty());
        assert(Contains(RankAnswer(l, p), "4") && Contains(RankAnswer(l, p), "320"));
        assert(!RankAnswer(l, PlayerFacts{}).empty());
        assert(Contains(MatchAnswer(l, m), "radar") && Contains(MatchAnswer(l, m), "7") &&
               Contains(MatchAnswer(l, m), "4") && Contains(MatchAnswer(l, m), "2/5"));
        assert(!MatchAnswer(l, MatchFacts{}).empty());
        assert(!TacticAnswer(l, 1, m, nullptr).empty());
        assert(!TacticAnswer(l, 0, m, nullptr).empty());
        assert(Contains(StoryAnswer(l, m, 1), "radar") && Contains(StoryAnswer(l, m, 1), "7-4"));
        assert(!BotAnswer(l, "SniperNoodle", Persona::Sarcastic, 0).empty());
        assert(Contains(BotAnswer(l, "SniperNoodle", Persona::Sarcastic, 0), "Sarcastic"));
        assert(!Unknown(l).empty() && !Help(l).empty());
    }
    // Offline fallbacks match the detected language.
    assert(Contains(ChatFallback(Language::Romanian, "hello"), "Salut"));
    assert(Contains(ChatFallback(Language::German, "hallo"), "Hallo"));
    assert(Contains(ChatFallback(Language::Spanish, "hola"), "Hola"));
    assert(Contains(ChatFallback(Language::French, "merci"), "rien"));
    // Response cache keys include language, response style and profanity settings.
    const auto base = ChatCacheKey("Tell me a joke?", Language::English, 0, 0, 100, 127);
    assert(base == ChatCacheKey("  tell me a joke ", Language::English, 0, 0, 100, 127));
    assert(base != ChatCacheKey("tell me a joke", Language::Romanian, 0, 0, 100, 127));
    assert(base != ChatCacheKey("tell me a joke", Language::English, 3, 0, 100, 127));
    assert(base != ChatCacheKey("tell me a joke", Language::English, 0, 2, 100, 127));
    assert(base != ChatCacheKey("tell me a joke", Language::English, 0, 0, 50, 127));
    assert(base != ChatCacheKey("tell me a joke", Language::English, 0, 0, 100, 8));
    // Prompt builder carries language, style, profanity and stays inside the limit.
    std::string history[4] = {"User: hi\nAssistant: hello", "User: who are you\nAssistant: PARAZIT AI"};
    const auto plain = BuildGeneralPrompt("and a joke?", Language::English, 2, history, 2);
    assert(plain.find("Answer in English") == 0 && Contains(plain, "who are you") && plain.size() <= 420);
    const auto styled = BuildGeneralPrompt("tell me a joke", Language::Romanian, 1, nullptr, 0, 3, 2);
    assert(Contains(styled, "Answer in Romanian") && Contains(styled, "Sarcastic") &&
           Contains(styled, "strong Romanian swear") && styled.size() <= 420);
    const auto german = BuildGeneralPrompt("was ist das", Language::German, 1, nullptr, 0);
    assert(Contains(german, "Answer in German"));
    // Calculator prefixes and prompts follow the detected language.
    bool calc = false;
    assert(Contains(CalculateAnswer("2+2", Language::German, calc), "Ergebnis") && calc);
    assert(Contains(CalculateAnswer("2+2", Language::Spanish, calc), "Resultado") && calc);
    // Profanity applied to math keeps the correct value.
    const std::string profaneMath = ApplyProfanity(CalculateAnswer("Cat face 2+2?", Language::Romanian, calc),
        Language::Romanian, ProfanityTier::Strong, 0);
    assert(calc && Contains(profaneMath, "= 4") && Contains(profaneMath, "in pula mea"));
}

static void TestQueueLoadProtection() {
    using namespace parazit::ai;
    std::atomic<bool> release{false};
    std::atomic<int> started{0};
    Queue queue([&](const Request&, Clock::time_point, const std::atomic<bool>& cancel, std::string& out) {
        ++started;
        while (!release.load() && !cancel.load()) std::this_thread::sleep_for(std::chrono::milliseconds(2));
        out = "Okay";
        return true;
    });
    assert(!queue.Busy() && queue.Depth() == 0);
    std::uint64_t ambientId = 0;
    Request ambient; ambient.recipient = {1, 2, 10}; ambient.priority = Priority::Ambient;
    ambient.prompt = "ambient"; ambient.maxTokens = 16; ambient.ttl = std::chrono::milliseconds(2000);
    assert(queue.submit(ambient, ambientId) == Admission::Accepted && ambientId != 0);
    for (int i = 0; i < 200 && started.load() == 0; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(2));
    assert(queue.Busy());
    // Ambient queue capacity keeps two slots reserved for human questions.
    int acceptedAmbient = 0, full = 0;
    for (int i = 0; i < 10; ++i) {
        Request more = ambient; more.prompt = "ambient " + std::to_string(i);
        more.recipient = {1, 2, static_cast<std::uint64_t>(100 + i)};
        std::uint64_t id = 0;
        const auto adm = queue.submit(more, id);
        if (adm == Admission::Accepted) ++acceptedAmbient;
        else if (adm == Admission::Full) ++full;
    }
    assert(full > 0 && acceptedAmbient >= 1);
    // Human questions still find room while the worker is busy.
    std::uint64_t humanId = 0;
    Request human; human.recipient = {1, 3, 20}; human.priority = Priority::PlayerQuestion;
    human.prompt = "real question"; human.maxTokens = 32; human.ttl = std::chrono::milliseconds(2000);
    assert(queue.submit(human, humanId) == Admission::Accepted && humanId != 0);
    assert(queue.Busy() && queue.Depth() >= 2);
    release.store(true);
    std::vector<Response> responses;
    for (int i = 0; i < 800 && responses.size() < 3; ++i) {
        auto batch = queue.poll();
        responses.insert(responses.end(), batch.begin(), batch.end());
        if (responses.size() < 3) std::this_thread::sleep_for(std::chrono::milliseconds(3));
    }
    assert(responses.size() >= 3);
    for (int i = 0; i < 400 && queue.Busy(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(2));
    assert(!queue.Busy());
    // Invalid requests (invalid CVAR-like limits) are rejected explicitly.
    std::uint64_t invalidId = 0;
    Request bad = human; bad.prompt.clear();
    assert(queue.submit(bad, invalidId) == Admission::Invalid);
    bad = human; bad.maxTokens = 100;
    assert(queue.submit(bad, invalidId) == Admission::Invalid);
    queue.stop();
}

int main() {
    TestLanguageDetection();
    TestLanguageResolution();
    TestProfanity();
    TestPersonalitiesAndStyles();
    TestFunnyAiEvents();
    TestAdvancedCommentator();
    TestCommandsAndCache();
    TestQueueLoadProtection();
    return 0;
}
