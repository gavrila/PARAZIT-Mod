#include <bgame/impl.h>
#include <game/przac/przac_server.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

PrzacStatus::PrzacStatus()
    : AbstractBuiltin( "przac_status" )
{
    __usage << xvalue( "!" + _name ) << ' ' << _ovalue( "PLAYER" );
    __descr << "Show PRZAC status for all players or a specific player.";
}

///////////////////////////////////////////////////////////////////////////////

PrzacStatus::~PrzacStatus()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
PrzacStatus::doExecute( Context& txt )
{
    if (txt._args.size() > 2)
        return PA_USAGE;

    if (txt._args.size() == 1) {
        // Show status for all players
        przac::Server::printStatusAll(txt._client ? txt._client->slot : -1);
    } else {
        // Show status for specific player
        Client* target;
        if (lookupPLAYER( txt._args[1], txt, target ))
            return PA_ERROR;

        przac::Server::printStatus(target->slot, txt._client ? txt._client->slot : -1);
    }

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
