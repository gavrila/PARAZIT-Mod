#include <bgame/impl.h>
#include <game/xmod_globals.h>

namespace cmd {
Stats::Stats() : AbstractBuiltin("stats", true) {
    __usage << xvalue("!stats") << " [" << xvalue("PLAYER") << ']';
    __usage << '\n' << "!stats --top" << '\n' << "!stats --reset PLAYER (console)";
    __descr << "Show round statistics, stored player totals, or the lifetime kill leaderboard.";
}

AbstractCommand::PostAction Stats::doExecute(Context& txt) {
    if (txt._args.size() == 2 && txt._args[1] == "--top") {
        std::vector<std::pair<std::string, int64_t>> leaders;
        xmod::flushPlayerStatistics();
        if (!xmod::g_database || !xmod::g_database->readPlayerLeaders(leaders)) {
            txt._ebuf << "The statistics database is unavailable.";
            return PA_ERROR;
        }
        Buffer output;
        output << "Lifetime kill leaderboard";
        int place = 0;
        for (const auto& entry : leaders) {
            output << '\n' << ++place << ". " << G_LogSafeText(entry.first.c_str()) << "  "
                   << std::to_string(entry.second);
        }
        if (leaders.empty()) output << '\n' << "No recorded kills.";
        print(txt._client, output);
        return PA_NONE;
    }
    if (txt._args.size() == 3 && txt._args[1] == "--reset") {
        if (txt._client) {
            txt._ebuf << "Only the server console can reset lifetime statistics.";
            return PA_ERROR;
        }
        Client* target;
        if (lookupPLAYER(txt._args[2], txt, target)) return PA_ERROR;
        const int user = xmod::authenticatedPlayerId(target->slot);
        xmod::flushPlayerStatistics();
        if (!user || !xmod::g_database || !xmod::g_database->resetPlayerTotals(user)) {
            txt._ebuf << "Could not reset totals for this authenticated player.";
            return PA_ERROR;
        }
        Buffer output;
        output << "Lifetime statistics reset.";
        print(nullptr, output);
        return PA_NONE;
    }
    if (txt._args.size() > 2) return PA_USAGE;
    Client* target = txt._client;
    if (txt._args.size() == 2 && lookupPLAYER(txt._args[1], txt, target)) return PA_ERROR;
    if (!target) return PA_USAGE;

    const gclient_t& cl = target->gclient;
    int hits = 0, shots = 0;
    for (int i = 0; i < WS_MAX; ++i) {
        hits += cl.sess.aWeaponStats[i].hits;
        shots += cl.sess.aWeaponStats[i].subshots ? cl.sess.aWeaponStats[i].subshots : cl.sess.aWeaponStats[i].atts;
    }
    const int accuracy = shots > 0 ? (int)(100.0 * hits / shots) : 0;
    Buffer buf;
    buf << xheader("-ROUND STATISTICS") << '\n' << xvalue(cl.pers.netname)
        << '\n' << "Kills: " << xvalue(cl.sess.kills) << "  Deaths: " << xvalue(cl.sess.deaths)
        << "  Headshots: " << xvalue(cl.sess.headshots)
        << '\n' << "Spree: " << xvalue(cl.pers.killspreekills)
        << "  Best spree: " << xvalue(cl.pers.roundAwards.bestSpree)
        << '\n' << "Damage given: " << xvalue(cl.sess.damage_given)
        << "  Received: " << xvalue(cl.sess.damage_received)
        << '\n' << "Accuracy: " << xvalue(accuracy) << "% (" << xvalue(hits) << '/' << xvalue(shots) << ')'
        << '\n' << "Revives: " << xvalue(cl.sess.aWeaponStats[WS_SYRINGE].hits)
        << "  Best revive spree: " << xvalue(cl.pers.roundAwards.bestReviveSpree);
    const int user = xmod::authenticatedPlayerId(target->slot);
    xmod::PlayerTotals totals;
    if (user && trap_Cvar_VariableIntegerValue("g_parazitPersistentStats") &&
        xmod::g_database && xmod::g_database->readPlayerTotals(user, totals)) {
        using P = xmod::PlayerTotals;
        const auto& value = totals.values;
        std::ostringstream ratios;
        ratios << std::fixed << std::setprecision(2)
               << (value[P::Deaths] ? double(value[P::Kills]) / value[P::Deaths] : double(value[P::Kills]));
        buf << '\n' << xheader("-LIFETIME STATISTICS")
            << '\n' << "Kills: " << std::to_string(value[P::Kills]) << "  Deaths: "
            << std::to_string(value[P::Deaths]) << "  K/D: " << ratios.str()
            << '\n' << "Headshots: " << std::to_string(value[P::Headshots])
            << "  Accuracy: " << std::to_string(value[P::Shots] ? 100 * value[P::Hits] / value[P::Shots] : 0) << "%"
            << '\n' << "XP earned: " << std::to_string(value[P::Xp] / 100)
            << "  Played: " << std::to_string(value[P::PlayMs] / 1000) << "s"
            << '\n' << "Wins: " << std::to_string(value[P::Wins]) << "  Losses: "
            << std::to_string(value[P::Losses]) << "  Engineer objectives: "
            << std::to_string(value[P::Objectives]);
    }
    print(txt._client, buf);
    return PA_NONE;
}
}
