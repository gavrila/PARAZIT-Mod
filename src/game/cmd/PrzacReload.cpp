#include <bgame/impl.h>
#include <game/przac/przac_server.h>

namespace cmd {

PrzacReload::PrzacReload() : AbstractBuiltin("przac_reload")
{
    __usage << xvalue("!przac_reload");
    __descr << "Reload PRZAC rules and recheck cached module hashes. "
        "Invalid MD5 files leave the previous list active.";
}

AbstractCommand::PostAction PrzacReload::doExecute(Context& txt)
{
    if (txt._args.size() != 1) return PA_USAGE;
    if (!przac::Server::reloadConfig()) {
        txt._ebuf << "PRZAC MD5 rules could not be reloaded; previous list retained. "
            "Check the server console for details.";
        return PA_ERROR;
    }
    Buffer buf;
    buf << "PRZAC configuration reload finished; active MD5 rules: "
        << xvalue(int(przac::Server::getMd5RuleCount()))
        << ". Cached client modules rechecked. See the server console for other rule-file diagnostics.";
    printChat(txt._client, buf);
    return PA_NONE;
}

} // namespace cmd
