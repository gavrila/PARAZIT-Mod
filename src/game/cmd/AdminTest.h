#ifndef GAME_CMD_ADMINTEST_H
#define GAME_CMD_ADMINTEST_H

///////////////////////////////////////////////////////////////////////////////

class AdminTest : public AbstractBuiltin
{
protected:
    PostAction doExecute( Context& );

public:
    AdminTest();
    ~AdminTest();
};

class AdminAudit final : public AbstractBuiltin {
public:
    AdminAudit();

protected:
    PostAction doExecute(Context&) override;
};

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_CMD_ADMINTEST_H
