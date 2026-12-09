#ifndef GAME_CMD_PRZACSTATUS_H
#define GAME_CMD_PRZACSTATUS_H

///////////////////////////////////////////////////////////////////////////////

class PrzacStatus : public AbstractBuiltin
{
protected:
    PostAction doExecute( Context& );

public:
    PrzacStatus();
    ~PrzacStatus();
};

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_CMD_PRZACSTATUS_H
