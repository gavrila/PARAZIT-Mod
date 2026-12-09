#include <bgame/impl.h>
#include <game/przac/przac_server.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

PrzacScreenshot::PrzacScreenshot()
    : AbstractBuiltin( "ss" )
{
    __usage << xvalue( "!" + _name ) << ' ' << xvalue( "PLAYER" ) << ' ' << _ovalue( "QUALITY" );
    __descr << "Request screenshot from player (PRZAC).";
}

///////////////////////////////////////////////////////////////////////////////

PrzacScreenshot::~PrzacScreenshot()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
PrzacScreenshot::doExecute( Context& txt )
{
    if (txt._args.size() < 2)
        return PA_USAGE;

    Client* target;
    if (lookupPLAYER( txt._args[1], txt, target ))
        return PA_ERROR;

    // Get quality parameter (optional)
    int quality = PRZAC_SS_QUALITY_DEFAULT;
    if (txt._args.size() > 2) {
        quality = atoi( txt._args[2].c_str() );
        if (quality < PRZAC_SS_QUALITY_MIN || quality > PRZAC_SS_QUALITY_MAX) {
            txt._ebuf << "Quality must be between " << PRZAC_SS_QUALITY_MIN << " and " << PRZAC_SS_QUALITY_MAX << ".";
            return PA_ERROR;
        }
    }

    // Request screenshot
    przac::Server::requestScreenshot( target->slot, quality );

    Buffer buf;
    buf << _name << ": Screenshot requested from " << xvalue( target->gentity.client->pers.netname ) 
        << " (quality: " << quality << ")";
    printCpm( txt._client, buf, false );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
