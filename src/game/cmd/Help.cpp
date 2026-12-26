#include <bgame/impl.h>
#include <game/cmd/help_rules.h>
#include <set>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

Help::Help()
    : AbstractBuiltin( "help", true )
{
    __usage << xvalue( "!" + _name ) << ' ' << _ovalue( "[server|admin|funny|COMMAND]" );
    __descr << "Show all Admin System commands you are authorized to use, grouped into Server, Admin and Funny categories, and gives descriptions.";
}

///////////////////////////////////////////////////////////////////////////////

Help::~Help()
{
}

///////////////////////////////////////////////////////////////////////////////

static bool HelpCollectAuthorized( AbstractCommand::Context& txt, std::vector<parazit::help::Entry>& entries )
{
    entries.clear();
    std::map<std::string, bool> seenNames;
    std::set<const AbstractCommand*> seenCommands;
    const Registry::iterator end = registry.end();
    for (Registry::iterator it = registry.begin(); it != end; ++it) {
        AbstractCommand& command = *it->second;
        if (!command.hasPermission(txt))
            continue;
        const std::string lower = parazit::help::LowerAscii(command._name);
        if (lower.empty() || seenNames.find(lower) != seenNames.end() ||
            seenCommands.find(&command) != seenCommands.end())
            continue;
        seenNames[lower] = true;
        seenCommands.insert(&command);
        parazit::help::Entry entry;
        entry.name = command._name;
        entry.category = command._privilege._type == Privilege::TYPE_CUSTOM
            ? parazit::help::FunnyCommands
            : parazit::help::ClassifyNativeCommand(command._name);
        entries.push_back(entry);
    }
    return !entries.empty();
}

static void HelpPrintLines( Client* client, const std::vector<std::string>& lines )
{
    Buffer buf;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i) buf << '\n';
        buf << lines[i];
    }
    // The existing print transport splits the complete buffer into bounded
    // reliable commands. Keep !page reports for other commands untouched.
    print(client, buf);
}

///////////////////////////////////////////////////////////////////////////////

AbstractCommand::PostAction
Help::doExecute( Context& txt )
{
    if (txt._args.size() > 2)
        return PA_USAGE;

    if (txt._args.size() == 2) {
        const string& rawKey = txt._args[1];
        const string key = parazit::help::LowerAscii(rawKey);

        int filter = -1;
        if (key == "server") filter = parazit::help::ServerCommands;
        else if (key == "admin") filter = parazit::help::AdminCommands;
        else if (key == "funny") filter = parazit::help::FunnyCommands;

        if (filter >= 0) {
            std::vector<parazit::help::Entry> entries;
            HelpCollectAuthorized(txt, entries);
            HelpPrintLines(txt._client, parazit::help::FormatHelp(entries, filter));
            return PA_NONE;
        }

        string lookup = rawKey;
        if (!lookup.empty() && lookup[0] == '!')
            lookup.erase(0, 1);
        AbstractCommand* command = commandForName(lookup);
        // Never reveal the description/usage of an unauthorized command.
        if (!command || !command->hasPermission(txt)) {
            txt._ebuf << "Invalid command: " << xvalue(rawKey);
            return PA_ERROR;
        }

        Buffer buf;
        buf << xheader( "-NAME" )
            << '\n' << xlindent << xvalue( command->_name ) << xlunindent
            << '\n' << xheader( "-PRIVILEGE" )
            << '\n' << xlindent << xvalue( command->_privilege._name );

        if (command->_privilege._grantAlways)
            buf << " (" << xbold( "always granted" ) << ')';

        buf << xlunindent
            << '\n' << xheader( "-SYNOPSIS" )
            << '\n' << xlindent << command->_usage << xlunindent
            << '\n' << xheader( "-DESCRIPTION" )
            << '\n' << xlindent << command->_descr << xlunindent;

        print( txt._client, buf );
        return PA_NONE;
    }

    std::vector<parazit::help::Entry> entries;
    HelpCollectAuthorized(txt, entries);
    HelpPrintLines(txt._client, parazit::help::FormatHelp(entries, -1));
    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
