#include <bgame/impl.h>
#include <game/przac/przac_server.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

PrzacScreenshotAll::PrzacScreenshotAll()
    : AbstractBuiltin( "przac_screenshotall" )
{
    __usage << xvalue( "!" + _name ) << ' ' << _ovalue( "QUALITY" );
    __descr << "Request screenshot from all connected players (PRZAC).";
}

///////////////////////////////////////////////////////////////////////////////

PrzacScreenshotAll::~PrzacScreenshotAll()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
PrzacScreenshotAll::doExecute( Context& txt )
{
    if (txt._args.size() > 2)
        return PA_USAGE;

    // Get quality parameter (optional)
    int quality = PRZAC_SS_QUALITY_DEFAULT;
    if (txt._args.size() > 1) {
        quality = atoi( txt._args[1].c_str() );
        if (quality < PRZAC_SS_QUALITY_MIN || quality > PRZAC_SS_QUALITY_MAX) {
            txt._ebuf << "Quality must be between " << PRZAC_SS_QUALITY_MIN << " and " << PRZAC_SS_QUALITY_MAX << ".";
            return PA_ERROR;
        }
    }

    // Request screenshots from all players
    przac::Server::requestScreenshotAll( quality );

    Buffer buf;
    buf << _name << ": Screenshots requested from all players (quality: " << quality << ")";
    printCpm( txt._client, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
