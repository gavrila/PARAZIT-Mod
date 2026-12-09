#ifndef GAME_CMD_PRZACSCREENSHOTALL_H
#define GAME_CMD_PRZACSCREENSHOTALL_H

///////////////////////////////////////////////////////////////////////////////

class PrzacScreenshotAll : public AbstractBuiltin
{
protected:
    PostAction doExecute( Context& );

public:
    PrzacScreenshotAll();
    ~PrzacScreenshotAll();
};

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_CMD_PRZACSCREENSHOTALL_H
