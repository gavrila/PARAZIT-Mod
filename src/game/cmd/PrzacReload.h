#ifndef GAME_CMD_PRZACRELOAD_H
#define GAME_CMD_PRZACRELOAD_H

class PrzacReload : public AbstractBuiltin
{
protected:
    PostAction doExecute(Context&);

public:
    PrzacReload();
};

#endif
