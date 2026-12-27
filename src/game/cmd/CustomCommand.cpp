#include <bgame/impl.h>
#include <bgame/parazit_chat_shortcuts.h>
#include <game/g_parazit.h>
#include <game/parazit_funny_bot_rules.h>

namespace cmd {

///////////////////////////////////////////////////////////////////////////////

CustomCommand::CustomCommand( const string& name, const string& exec, const string& desc, const set<int>& levels )
    : AbstractCommand( Privilege::TYPE_CUSTOM, name.c_str(), false )
    , _exec   ( exec )
    , _levels ( levels )
{
    __usage << xvalue( "!" + _name ) << " [arguments]";
    __descr << desc;
}

///////////////////////////////////////////////////////////////////////////////

CustomCommand::~CustomCommand()
{
}

///////////////////////////////////////////////////////////////////////////////

bool
CustomCommand::hasPermission( const Context& txt )
{
    // Check if user's auth level is in the allowed levels set
    return _levels.find( txt._user.authLevel ) != _levels.end();
}

///////////////////////////////////////////////////////////////////////////////

string CustomCommand::publicFunnySoundPath() const {
    // Bots never execute custom command strings or inherit admin rights.
    if (_levels.find(0) == _levels.end()) return {};
    return string(parazit::funnybot::PublicSoundPath(_exec));
}

bool CustomCommand::publicFunnyInstructions( std::vector<FunnyCommandInstruction>& instructions ) const {
    instructions.clear();
    if (_levels.find(0) == _levels.end()) return false;
    parazit::funnybot::PublicFunny parsed;
    if (!parazit::funnybot::ParsePublicFunnyCommand(_exec, parsed)) return false;
    instructions.reserve(parsed.count);
    for (unsigned int i = 0; i < parsed.count; ++i) {
        FunnyCommandInstruction instruction;
        instruction.kind = parsed.instructions[i].kind == parazit::funnybot::PublicFunnyKind::Chat ?
            FunnyCommandInstruction::Chat : FunnyCommandInstruction::Sound;
        instruction.value.assign(parsed.instructions[i].value);
        instructions.push_back(instruction);
    }
    return !instructions.empty();
}

bool CustomCommand::funnyInstructions( Client* actor, std::vector<FunnyCommandInstruction>& instructions ) const {
    instructions.clear();
    if (!actor) return false;
    std::vector<FunnyCommandInstruction> raw;
    if (!publicFunnyInstructions(raw)) return false;
    // Expand the complete command exactly like a real player's invocation,
    // then revalidate every resulting segment before executing anything.
    Context txt(actor, true);
    const string expanded = substituteVariables(_exec, txt);
    parazit::funnybot::PublicFunny parsed;
    if (!parazit::funnybot::ParsePublicFunnyCommand(expanded, parsed)) return false;
    instructions.reserve(parsed.count);
    for (unsigned int i = 0; i < parsed.count; ++i) {
        FunnyCommandInstruction instruction;
        instruction.kind = parsed.instructions[i].kind == parazit::funnybot::PublicFunnyKind::Chat ?
            FunnyCommandInstruction::Chat : FunnyCommandInstruction::Sound;
        instruction.value.assign(parsed.instructions[i].value);
        instructions.push_back(instruction);
    }
    return !instructions.empty();
}

AbstractCommand::PostAction
CustomCommand::doExecute( Context& txt )
{
    // Substitute variables in the exec string
    string cmdStr = substituteVariables( _exec, txt );
    
    if ( cmdStr.empty() ) {
        return PA_NONE;
    }
    
    // Split the command string by semicolons and process each part
    // This allows mixing server console commands with admin ! commands
    size_t start = 0;
    
    while ( start < cmdStr.length() ) {
        // Find next semicolon or end of string
        size_t pos = cmdStr.find( ';', start );
        if ( pos == string::npos ) {
            pos = cmdStr.length();
        }
        
        // Extract this command segment
        string segment = cmdStr.substr( start, pos - start );
        
        // Trim leading/trailing whitespace
        size_t first = segment.find_first_not_of( " \t\r\n" );
        if ( first != string::npos ) {
            size_t last = segment.find_last_not_of( " \t\r\n" );
            segment = segment.substr( first, last - first + 1 );
        }
        else {
            segment.clear();
        }
        
        if ( !segment.empty() ) {
            // Check if this is an admin command (starts with !)
            if ( segment[0] == '!' ) {
                // Process as an admin command through cmd::process
                // Pass the command as the actor's command (simulates them typing it)
                process( txt._client, false, &segment );
            }
            else {
                // Send to server console
                segment += '\n';
                trap_SendConsoleCommand( EXEC_APPEND, segment.c_str() );
            }
        }
        
        // Move past the semicolon (or end of string)
        start = pos + 1;
    }
    
    return PA_NONE;
}

///////////////////////////////////////////////////////////////////////////////

string
CustomCommand::substituteVariables( const string& str, Context& txt ) const
{
    parazit::CustomCommandExpansion values;
    values.hasPlayer = txt._client != NULL;
    values.shortcutsEnabled = values.hasPlayer && g_shortcuts.integer != 0;
    values.initialColor = '7'; // commands.db text controls its own ET colors
    if ( txt._client ) {
        values.legacyName = txt._client->gclient.pers.netname;
        if ( values.shortcutsEnabled )
            G_FillChatShortcutValues( &txt._client->gentity, values.chat );
        // Legacy [d] target placeholder: valid first-argument player wins the
        // placeholder conflict; otherwise [d] is the chat last-killer shortcut.
        if ( txt._args.size() > 1 ) {
            Client* target = NULL;
            Buffer dummy;
            if ( !matchClient( txt._args[1], target, dummy ) && target ) {
                values.hasLegacyTarget = true;
                values.legacyTarget = target->gclient.pers.netname;
            }
        }
    }
    else {
        // RCON/server console has no player context: leave chat-only shortcuts
        // literal and keep the historical [n] = Server placeholder.
        values.legacyName = "Server";
    }
    for ( size_t i = 1; i < txt._args.size() && i <= 9; ++i )
        values.args.push_back( txt._args[i] );
    return parazit::ExpandCustomCommand( str, values, 1000 );
}

///////////////////////////////////////////////////////////////////////////////

} // namespace cmd
