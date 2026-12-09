#ifndef GAME_CMD_PRZACSCREENSHOT_H
#define GAME_CMD_PRZACSCREENSHOT_H

///////////////////////////////////////////////////////////////////////////////

class PrzacScreenshot : public AbstractBuiltin
{
protected:
    PostAction doExecute( Context& );

public:
    PrzacScreenshot();
    ~PrzacScreenshot();
};

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_CMD_PRZACSCREENSHOT_H
