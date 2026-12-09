#include <bgame/impl.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

AdminTest::AdminTest()
    : AbstractBuiltin( "admintest", true )
{
    __usage << xvalue( "!" + _name ) << ' ' << _ovalue( "-all" );
    __descr << "Displays your current admin level.";
}

///////////////////////////////////////////////////////////////////////////////

AdminTest::~AdminTest()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
AdminTest::doExecute( Context& txt )
{
    if (txt._args.size() > 2)
        return PA_USAGE;

    // bail if console
    if (txt._user == User::CONSOLE) {
        txt._ebuf << "You are on the console.";
        return PA_ERROR;
    }

    // fetch level
    string err;
    const Level& lev = levelDB.fetchByKey( txt._user.authLevel, err );

    Buffer buf;
    buf << _name << ": " << xvalue( txt._user.namex ) << " is a ";

    if (lev.namex.empty())
        buf << "level " << xvalue( lev.level ) << " admin.";
    else
        buf << xvalue( lev.namex ) << " (level " << xvalue( lev.level ) << " admin).";

    bool broadcast = false;
    if (txt._args.size() > 1) {
        string s = txt._args[1];
        str::toLower( s );
        if (s == "-all" )
            broadcast = true;
        else
            return PA_USAGE;
    }

    printCpm( txt._client, buf, broadcast );
    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

AdminAudit::AdminAudit() : AbstractBuiltin("adminaudit") {
    __usage << "!adminaudit [1-20]";
    __descr << "Show recent command permission decisions without exposing arguments.";
}

AbstractCommand::PostAction AdminAudit::doExecute(Context& context) {
    if (context._args.size() > 2) return PA_USAGE;
    int limit = 10;
    if (context._args.size() == 2) {
        const auto& amount = context._args[1];
        if (amount.empty() || amount.size() > 2 ||
            amount.find_first_not_of("0123456789") != string::npos) return PA_USAGE;
        limit = atoi(amount.c_str());
        if (limit < 1 || limit > 20) return PA_USAGE;
    }
    Buffer output;
    output << "Recent admin command permissions";
    const auto& events = adminLog.recent();
    int written = 0;
    for (auto event = events.rbegin(); event != events.rend() && written < limit; ++event) {
        output << '\n' << *event;
        ++written;
    }
    if (!written) output << '\n' << "No previous command decisions are available.";
    print(context._client, output);
    return PA_NONE;
}

} // namespace cmd
