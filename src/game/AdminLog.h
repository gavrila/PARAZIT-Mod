#ifndef GAME_ADMINLOG_H
#define GAME_ADMINLOG_H

///////////////////////////////////////////////////////////////////////////////

class AdminLog
{
private:

    string   _filename;
    ofstream _out;
    std::deque<string> _recent;

public:
    AdminLog();
    ~AdminLog();

    void init();
    void log( Client*, const vector<string>&, bool );
    void recompute();
    const std::deque<string>& recent() const { return _recent; }

public:
    static void cvarCallback( Cvar& );
};

///////////////////////////////////////////////////////////////////////////////

extern AdminLog adminLog;

///////////////////////////////////////////////////////////////////////////////

#endif // GAME_ADMINLOG_H
