#include "../src/game/parazit_progression_rules.h"
#include "../src/game/parazit_competitive_rules.h"
#include <cassert>
#include <string>
#include <vector>

using namespace parazit::progression;
using namespace parazit::comp;

int main() {
    // 1. Play of the Game scoring, bounded history, reason and replay rules.
    assert(PlayOfGameScore(3, 60, true, true, true, true, 5, true, true, 2) > PlayOfGameScore(1, 10, false, false, false, false, 1, false, false, 0));
    PlayOfGameState potg;
    for (int i = 0; i < 200; ++i) {
        Highlight h; h.slot = i % 16; h.player = "P" + std::to_string(i); h.weapon = "MP40";
        h.points = 100 + (i % 50); h.kills = 3; h.headshot = true; h.distanceM = 55; h.classId = 2;
        potg.Add(h);
    }
    assert(potg.count == HighlightCapacity);
    assert(potg.Best() != nullptr && potg.Best()->points >= 100);
    // Overwriting the best slot must rescan bounded live entries.
    PlayOfGameState wrap; Highlight peak; peak.points = 999; peak.player = "Peak"; wrap.Add(peak);
    for (int i = 0; i < HighlightCapacity - 1; ++i) { Highlight h; h.points = 10 + i; wrap.Add(h); }
    Highlight low; low.points = 5; wrap.Add(low);
    assert(wrap.Best() != nullptr && wrap.Best()->points == 10 + HighlightCapacity - 2);
    Highlight best; best.player = "Hero"; best.weapon = "MP40"; best.kills = 4; best.headshots = 2;
    best.objectives = 1; best.distanceM = 45; best.points = 210; best.classId = 1; best.lastMinute = true;
    const auto reason = PlayOfGameReason(best);
    assert(!reason.empty());
    const auto potgText = PlayOfGameText(best, 99);
    assert(potgText.find("PLAY OF THE GAME") != std::string::npos && potgText.find("Hero") != std::string::npos);
    assert(potgText.find("replay 12s") != std::string::npos);
    assert(ClampReplayDuration(1) == 8 && ClampReplayDuration(30) == 12);
    assert(PlayOfGameReplayAllowed(true, true, false));
    assert(!PlayOfGameReplayAllowed(false, true, true));

    // 1b. Play of the Game cinematic keyframe data bounds (recorded origins).
    best.attackerOrigin[0] = 100.f; best.attackerOrigin[1] = 50.f; best.attackerOrigin[2] = 20.f;
    best.victimOrigin[0] = 220.f; best.victimOrigin[1] = 80.f; best.victimOrigin[2] = 24.f;
    best.attackerYaw = 90.f; best.attackerPitch = 5.f;
    assert(best.attackerOrigin[0] == 100.f && best.victimOrigin[1] == 80.f);
    assert(PlayOfGameText(best, 10).find("replay 10s") != std::string::npos);

    // 2. Kill Cam 3.0 metadata, fallback, replay buffer and progress.
    ReplayBuffer rb;
    for (int i = 0; i < 100; ++i) {
        ReplaySnapshot s; s.timeMs = static_cast<std::uint32_t>(i * 100); s.slot = i % 8;
        s.origin[0] = static_cast<float>(i); s.health = 100 - i % 50; rb.Push(s);
    }
    assert(rb.count == ReplaySnapshotCapacity);
    assert(rb.Around(9500, 2000) != nullptr && rb.Around(9500, 2000)->timeMs >= 7500u);
    KillCamDetails kd; kd.mode = 1; kd.hitLocation = 1; kd.distanceM = 65; kd.attackerHealth = 42; kd.slowMotion = true;
    const auto kcText = KillCam3Text("K98", kd);
    assert(kcText.find("KILL CAM 3.0") != std::string::npos && kcText.find("headshot") != std::string::npos &&
           kcText.find("65m") != std::string::npos && kcText.find("slow-motion") != std::string::npos);
    assert(KillCamProgress(500, 1000, true) > KillCamProgress(500, 1000, false));
    assert(KillCam3Allowed(true, 1, true, true, false, false, false));
    assert(!KillCam3Allowed(true, 3, true, true, false, false, true)); // overload fallback

    // 3/4. Weapon + class mastery and anti-farm.
    MasteryThresholds th;
    WeaponMasteryStats ws; ws.kills = 30; ws.deaths = 5; ws.shots = 100; ws.hits = 50;
    ws.headshots = 12; ws.longshots = 4; ws.usageMs = 600000;
    assert(ws.accuracyPercent() == 50 && ws.points() > 300);
    assert(WeaponLevelForPoints(0) == MasteryLevel::Bronze);
    assert(WeaponLevelForPoints(th.points[1]) == MasteryLevel::Silver);
    assert(WeaponLevelForPoints(th.points[5]) == MasteryLevel::ParazitMaster);
    assert(WeaponLevelForPoints(th.points[5] + 1) == MasteryLevel::ParazitMaster);
    assert(MasteryProgressPercent(th.points[5]) == 100);
    const auto wmText = WeaponMasteryText("MP40", ws);
    assert(wmText.find("mastery") != std::string::npos && wmText.find("Acc 50 pct") != std::string::npos);
    AntiFarmState farm;
    assert(!MasteryKillEligible(farm, 1, 1, TeamAxis, false, false, false, false, false, false, 60000, 1000)); // self kill
    assert(!MasteryKillEligible(farm, 1, 2, TeamAxis, false, false, false, false, true, false, 60000, 1000)); // spectator/warmup
    assert(!MasteryKillEligible(farm, 1, 2, TeamAxis, false, false, false, false, false, true, 60000, 1000)); // same team
    assert(!MasteryKillEligible(farm, 1, 2, TeamAxis, true, false, false, false, false, false, 60000, 1000)); // bot disabled
    assert(MasteryKillEligible(farm, 1, 2, TeamAxis, false, false, false, false, false, false, 60000, 1000));
    assert(MasteryKillEligible(farm, 1, 2, TeamAxis, false, false, false, false, false, false, 60000, 2000));
    assert(MasteryKillEligible(farm, 1, 2, TeamAxis, false, false, false, false, false, false, 60000, 3000));
    assert(!MasteryKillEligible(farm, 1, 2, TeamAxis, false, false, false, false, false, false, 60000, 4000)); // pair abuse
    ClassAntiFarm cf;
    const int64_t c1 = ClassMasteryCredit(cf, PlayerClass::Medic, {1, 1}, 1000, true, false);
    assert(c1 == 36); // revive affinity bonus
    assert(ClassMasteryCredit(cf, PlayerClass::Medic, {1, 1}, 2000, false, false) == 0);
    ClassMasteryStats cs; cs.revives = 5; cs.healing = 40; cs.objectives = 2; cs.combat = 10;
    assert(ClassLevelForPoints(cs.points()) != MasteryLevel::Bronze || cs.points() > 0);
    const auto cmText = ClassMasteryText(PlayerClass::Medic, cs);
    assert(cmText.find("Medic mastery") != std::string::npos);

    // 11. Prestige 2.0.
    PrestigeState ps; ps.current = 0; ps.progressPoints = PrestigeRequiredPoints(1, 100);
    assert(CanPrestige(ps, 100));
    assert(ApplyPrestige(ps, 100) && ps.current == 1);
    assert(!ApplyPrestige(PrestigeState{}, 100));
    assert(std::string(PrestigeBadgeName(50)).find("Diamond") != std::string::npos);
    assert(PrestigeText(ps, 100).find("Prestige 1") != std::string::npos);
    assert(ClampPrestige(500, 99) == 99);

    // 12. Titles: earned only, protected identities rejected, bounded sanitize.
    TitleUnlockFacts tf; tf.prestige = 10; tf.headshots = 300; tf.revives = 120; tf.objectives = 200;
    assert(TitleEarned(TitleId::ParazitLegend, tf) && TitleEarned(TitleId::HeadshotMaster, tf));
    assert(TitleEarned(TitleId::BattlefieldMedic, tf) && TitleEarned(TitleId::ObjectiveHero, tf));
    assert(!TitleEarned(TitleId::SniperMaster, tf));
    assert(ValidateTitleSelection(TitleId::ParazitLegend, tf));
    assert(!ValidateTitleSelection(TitleId::SniperMaster, tf));
    assert(IsProtectedTitle("PARAZIT Admin") && IsProtectedTitle("rcon"));
    assert(SanitizeTitleDisplay("PARAZIT Legend").size() <= 24);
    assert(SanitizeTitleDisplay("bad^1\"text;\\n").find('^') == std::string::npos);
    assert(TitleFromKey("headshot_master") == TitleId::HeadshotMaster);

    // 13. Daily login rewards: UTC day, cycle, streak, duplicate, rollback, playtime.
    DailyLoginState ds;
    const int64_t t0 = 20000 * 86400LL + 3600;
    assert(ClaimDailyReward(ds, t0, 0).claimed == false); // min playtime
    auto d1 = ClaimDailyReward(ds, t0, 600);
    assert(d1.claimed && d1.streak == 1 && d1.cycleDay == 1 && !d1.rewardKey.empty());
    auto d2 = ClaimDailyReward(ds, t0 + 3600, 600);
    assert(!d2.claimed && d2.duplicate);
    auto d3 = ClaimDailyReward(ds, t0 + 86400, 600);
    assert(d3.claimed && d3.streak == 2 && d3.cycleDay == 2);
    auto rollback = ClaimDailyReward(ds, t0 - 86400, 600);
    assert(!rollback.claimed && rollback.rollbackRejected);
    for (int i = 0; i < 8; ++i) ClaimDailyReward(ds, t0 + (2 + i) * 86400LL, 600);
    assert(ds.cycleDay >= 1 && ds.cycleDay <= 7);

    // 10. Match timeline bounded chronological order.
    MatchTimeline tl;
    for (int i = 0; i < TimelineCapacity + 80; ++i) {
        TimelineEvent ev; ev.timeMs = static_cast<std::uint32_t>(i * 10); ev.type = (i == 0) ? TimelineType::MatchStart : TimelineType::Kill;
        ev.slot = i % 64; ev.actor = "A"; tl.Push(ev);
    }
    assert(tl.count == TimelineCapacity);
    const auto ordered = tl.Ordered();
    assert(ordered.size() == static_cast<size_t>(TimelineCapacity));
    assert(ordered.front().timeMs < ordered.back().timeMs);
    assert(tl.CountType(TimelineType::Kill) == TimelineCapacity); // old MatchStart aged out

    // 7. Suppression smoothness + accessibility defaults.
    assert(SuppressionCurve::Level(0.f, 100, 1000) == 0.f);
    assert(SuppressionCurve::Level(1.f, 50, 1000) > 0.f && SuppressionCurve::Level(1.f, 500, 1000) > 0.f);
    assert(SuppressionCurve::Level(1.f, 1500, 1000) == 0.f);
    assert(SuppressionCurve::ClampScale(9.f) <= 1.5f);
    assert(!SuppressionCurve::GameplayEffectAllowed(0));

    // 8. Medic indicators respect team visibility/request/eligibility.
    auto mi = EvaluateMedicIndicator(20, 100, 1200, true, true, false, true, true);
    assert(mi.valid && mi.severity == 2 && mi.request && mi.eligible && mi.distanceM == 30);
    assert(!EvaluateMedicIndicator(20, 100, 1200, false, true, false, true, true).valid);
    assert(!EvaluateMedicIndicator(100, 100, 1200, true, true, false, true, true).valid);

    // 9. Cinematic spectator: safe targets, team locks, tournament restrictions.
    assert(SpectatorTargetAllowed(1, 2, TeamAllies, TeamAllies, true, true, true, false, false));
    assert(!SpectatorTargetAllowed(1, 2, TeamAxis, TeamAllies, true, true, true, false, false));
    assert(SpectatorTargetAllowed(1, 2, TeamAxis, TeamAllies, true, true, true, false, true));
    assert(!SpectatorTargetAllowed(1, 2, TeamAllies, TeamAllies, true, true, false, true, false));
    assert(!SpectatorTargetAllowed(1, 1, TeamAllies, TeamAllies, true, true, false, false, false));
    std::array<int, 64> cand{}; cand[0] = 3; cand[1] = 5; cand[2] = -1;
    assert(PickCinematicTarget(cand, 3, 3, 1, false) == 5);

    // 6. Network decisions and performance monitor bounds.
    NetworkPolicy np; int used = 0; std::uint32_t w = 0;
    for (int i = 0; i < 25; ++i) assert(AllowReliableCommand(np, used, 100, w) == (i < 20));
    int eff = 0, budget = 0; std::uint32_t we = 0;
    int allowed = 0;
    for (int i = 0; i < 100; ++i) if (AllowNonEssentialEffect(np, eff, budget, 200, we, false, true)) ++allowed;
    assert(allowed > 0 && allowed <= 14);
    assert(ChangedSnapshotState(0, 0, 0, 1, 0, 0));
    assert(!ChangedSnapshotState(0, 0, 0, 0.001f, 0, 0));
    PerfMonitor pm;
    for (int i = 0; i < 150; ++i) { PerfSample s; s.timeMs = i; s.frameTimeUs = 20000 + (i % 10) * 1000; s.cpuPermille = 250; s.rssKb = 100000; pm.Add(s); }
    assert(pm.count == PerfMonitor::Capacity);
    const auto perfSum = pm.Summary();
    assert(perfSum.find("frame_p50") != std::string::npos && perfSum.find("ai=") != std::string::npos);

    // 15. Scoreboard sorting pages and bounded rows.
    std::vector<ScoreboardRow> rows(64);
    for (int i = 0; i < 64; ++i) {
        rows[static_cast<size_t>(i)].slot = i; rows[static_cast<size_t>(i)].name = "P" + std::to_string(i);
        rows[static_cast<size_t>(i)].kills = i % 17; rows[static_cast<size_t>(i)].deaths = i % 7;
        rows[static_cast<size_t>(i)].assists = i % 5; rows[static_cast<size_t>(i)].accuracy = (i * 7) % 100;
        rows[static_cast<size_t>(i)].headshots = i % 11; rows[static_cast<size_t>(i)].objectives = i % 3;
        rows[static_cast<size_t>(i)].revives = i % 4; rows[static_cast<size_t>(i)].prestige = i % 6;
    }
    SortScoreboard(rows, 5, ScoreboardPage::Teamwork);
    assert(rows.size() == 64 && rows.front().slot == 5);
    assert(std::string(ScoreboardPageName(ScoreboardPage::Progression)) == "progression");

    // 16/14. Weapon stats HUD and damage direction.
    assert(WeaponStatsHudText("MP40", ws).find("MP40") != std::string::npos);
    assert(DamageDirectionSector(0.f, 0.f) == 0);
    assert(DamageDirectionSector(180.f, 0.f) == 4);
    assert(std::string(DamageDirectionName(2)) == "right");
    DamageIndicatorConfig dc; dc.scale = 99.f; dc.opacity = 5.f; dc.durationMs = 99999; dc.fadeMs = 9999;
    dc = ClampDamageIndicator(dc);
    assert(dc.scale <= 2.f && dc.opacity <= 1.f && dc.durationMs <= 5000 && dc.fadeMs <= 2000);
    assert(IndicatorAlpha(10, 1000, 300) == 1.f && IndicatorAlpha(800, 1000, 300) < 1.f && IndicatorAlpha(1000, 1000, 300) == 0.f);

    // 17. Personal match report handles unavailable accuracy honestly.
    PersonalMatchReport pr; pr.map = "radar"; pr.kills = 12; pr.deaths = 3; pr.headshots = 4;
    pr.bestWeapon = "MP40"; pr.bestWeaponKills = 9; pr.classId = 2; pr.objectives = 2; pr.xp = 450;
    const auto report = PersonalReportText(pr);
    assert(report.find("MATCH REPORT [radar]") != std::string::npos && report.find("acc n/a") != std::string::npos);
    pr.shots = 100; pr.hits = 55;
    assert(PersonalReportText(pr).find("acc 55 pct") != std::string::npos);

    // 20. Dynamic battlefield plan respects map capability, quality budgets.
    BattlefieldConfig bc; bc.weatherMode = 1; bc.intensity = 80; bc.fog = 70; bc.smoke = 50;
    bc.thunderChance = 30; bc.quality = 0; bc.mapSupportsFog = false; bc.mapSupportsSmoke = true; bc.mapSupportsLight = true; bc.lightTransitions = 1;
    const auto plan = PlanBattlefield(bc);
    assert(plan.rain && !plan.snow && plan.fog == 0 && plan.smoke > 0 && plan.lightTransitions && plan.thunderChance == 30);
    assert(plan.particleBudget <= 600 && plan.intensity == 80);

    // 21/22. HUD editor bounds/grid and crosshair editor (no aim assist).
    HudElement he{"health", 99.f, 99.f, 2.f, 1.f, 1, true};
    const auto snapped = SnapHudElement(he, 1.f, 1920, 1080, 100.f, 40.f);
    assert(snapped.x <= 100.f && snapped.y <= 100.f && snapped.scale <= 2.f);
    assert(std::string(HudElementKey(HudElementId::DamageDirection)) == "damagedirection");
    CrosshairConfig cc; cc.size = 999; cc.opacity = 9; cc.thickness = 99; cc.gap = 999;
    cc = ClampCrosshair(cc);
    assert(cc.size <= 80.f && cc.opacity <= 1.f && cc.thickness <= 8.f && cc.gap <= 40.f);
    assert(!CrosshairEditorAllowsAimAssist(true));
    assert(std::string(CrosshairColorHex(0)) == "#ffffff");

    // 19. Web statistics escaping and SVG/JSON generation.
    assert(EscapeHtml("<script>alert('x')</script>") == "&lt;script&gt;alert(&#39;x&#39;)&lt;/script&gt;");
    assert(EscapeJson("a\"b\\c") == "a\\\"b\\\\c");
    const auto page = WebStatsPage("PARAZIT", WebStatsTable("Top", {{"Name", "K"}, {"<b>x</b>", "10"}}), true, 15);
    assert(page.find("http-equiv=\"refresh\" content=\"15\"") != std::string::npos);
    assert(WebStatsPage("PARAZIT", "ok", false, 0).find("http-equiv") == std::string::npos);
    assert(page.find("PARAZIT-Mod 4.2.0") != std::string::npos && page.find("&lt;b&gt;x&lt;/b&gt;") != std::string::npos);
    assert(page.find("<script>alert") == std::string::npos);
    const auto svg = SparklineSvg("cpu", {1, 2, 3, 4});
    assert(svg.find("<svg") != std::string::npos && svg.find("polyline") != std::string::npos);
    const auto json = WebMatchJson("radar\"x", 5, 3, 60, "live");
    assert(json.find("radar\\\"x") != std::string::npos && json.find("\"status\":\"live\"") != std::string::npos);
    return 0;
}
