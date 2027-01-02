#include <bgame/impl.h>

namespace cvar {

///////////////////////////////////////////////////////////////////////////////

void
cb_g_kickTime( Cvar& cvar )
{
    static const string varName = "$TIME";

    string s = objects::g_kickMessage.svalue;
    const string::size_type fpos = s.find( varName );
    if (fpos == string::npos)
        return;

    cache::kickTime = str::toSeconds( cvar.svalue );
    cache::kickDuration = str::toStringSecondsRemaining( cache::kickTime, true );

    s.replace( fpos, varName.length(), cache::kickDuration );
    cache::kickMessage = s;

    // also set this cvar for ET engine generated messages when reconnecting after kick
    objects::sv_tempBanMessage.set( cache::kickMessage );
}

///////////////////////////////////////////////////////////////////////////////

void
cb_g_warmup( Cvar& cvar )
{
    // CheckWolfMP owns the countdown and updates it only in COUNTDOWN state.
    // Publishing a deadline while waiting for Ready can start a match early.
    (void)cvar;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace str
