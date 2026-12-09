#include <bgame/impl.h>
#include <game/parazit_globals.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

DbSave::DbSave()
    : AbstractBuiltin( "dbsave" )
{
    __usage << xvalue( "!" + _name );
    __descr << "Save the Admin System database (SQLite auto-saves).";
}

///////////////////////////////////////////////////////////////////////////////

DbSave::~DbSave()
{
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
DbSave::doExecute( Context& txt )
{
    if (txt._args.size() != 1)
        return PA_USAGE;

    // Save legacy level database
    levelDB.save();
    
    // SQLite database auto-saves, but we can report counts
    int userCount = 0;
    int banCount = 0;
    if (::parazit::g_database && ::parazit::g_database->isOpened()) {
        userCount = ::parazit::g_database->getUserCount();
        banCount = ::parazit::g_database->getBanCount();
    }

    Buffer buf;
    buf << "saved: " << xvalue( int(levelDB.mapLEVEL.size()) ) << " levels\n"
        << "SQLite: " << xvalue( userCount ) << " users, " << xvalue( banCount ) << " bans\n";
    printCpm( txt._client, buf, true );

    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
