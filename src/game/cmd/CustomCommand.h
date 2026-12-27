#ifndef GAME_CMD_CUSTOMCOMMAND_H
#define GAME_CMD_CUSTOMCOMMAND_H

///////////////////////////////////////////////////////////////////////////////

#include <set>
#include <vector>

///////////////////////////////////////////////////////////////////////////////

struct FunnyCommandInstruction {
    enum Kind { Sound, Chat };
    Kind kind = Sound;
    string value;
};

///////////////////////////////////////////////////////////////////////////////

class CustomCommand : public AbstractCommand
{
public:
    CustomCommand( const string& name, const string& exec, const string& desc, const set<int>& levels );
    ~CustomCommand();

    bool hasPermission( const Context& txt );
    string publicFunnySoundPath() const;
    bool publicFunnyInstructions( std::vector<FunnyCommandInstruction>& instructions ) const;
    bool funnyInstructions( Client* actor, std::vector<FunnyCommandInstruction>& instructions ) const;

protected:
    PostAction doExecute( Context& txt );

private:
    string substituteVariables( const string& str, Context& txt ) const;
    
    string      _exec;     // command to execute
    set<int>    _levels;   // admin levels that have access
};

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_CMD_CUSTOMCOMMAND_H
