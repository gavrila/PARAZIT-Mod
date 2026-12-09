#include <bgame/impl.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Mute::Mute()
    : AbstractBuiltin( "mute" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << _ovalue( "REASON" );
    __usage << '\n' << "!mute PLAYER -duration TIME [REASON]";
    __descr << "Mute someone so he/she cannot talk. No voice commands, nor chat, nor admin commands.";
}

///////////////////////////////////////////////////////////////////////////////

Mute::~Mute()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Mute::doExecute( Context& txt )
{
    if (txt._args.size() < 2)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    // Use session-aware helpers for player data
    const std::string& targetNamex = getPlayerNamex(target->slot);
    
    // Self-mute check using GUID comparison (only if user is a client, not console)
    if (txt._client) {
        const std::string& targetGuid = getPlayerGuid(target->slot);
        const std::string& userGuid = getPlayerGuid(txt._client->slot);
        if (!targetGuid.empty() && !userGuid.empty() && targetGuid == userGuid) {
            txt._ebuf << "You cannot mute yourself.";
            return PA_ERROR;
        }
    }

    if (isHigherLevelError( *target, txt ))
        return PA_ERROR;

    // bail if already muted
    if (isPlayerMuted(target->slot)) {
        txt._ebuf << "Player is already muted.";
        return PA_ERROR;
    }

    // compute reason text
    int duration = -1;
    size_t reasonStart = 2;
    if (txt._args.size() > 2 && !Q_stricmp(txt._args[2].c_str(), "-duration")) {
        const std::string amount = txt._args.size() >= 4 ? txt._args[3] : "";
        const size_t unit = amount.find_first_not_of("0123456789");
        if (unit == 0 || unit > 3 || unit + 1 != amount.size() ||
            std::string("smhdSMHD").find(amount[unit]) == std::string::npos ||
            (duration = str::toSeconds(amount)) <= 0 || duration > 365 * 86400) {
            txt._ebuf << "Specify a positive duration such as 30s or 10m.";
            return PA_ERROR;
        }
        reasonStart = 4;
    }
    string reason;
    if (txt._args.size() > reasonStart)
        str::concatArgs(txt._args, reason, reasonStart);

    if (reason.empty())
        reason = "none";

    G_MutePlayer(&target->gentity, txt._user.namex.c_str(), reason, duration);
    trap_SendServerCommand( target->slot, "cp \"^xYou've been muted.\n\"" );

    Buffer buf;
    buf << _name << ": " << xvalue( targetNamex ) << " was muted.";
    printCpm( txt._client, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
