#ifndef CGAME_PRZAC_ANTITAMPER_H
#define CGAME_PRZAC_ANTITAMPER_H

namespace przac {

// Renderer integrity checks reported only to the connected game server.
class AntiTamper {
public:
    static void init();
    static void shutdown();
    static void check();
    static void observeRenderSubmission(int before, int after);
    static void observePlayerHead(int before, int after);

private:
    static void reportTamper(const char* details);
};

} // namespace przac

#endif // CGAME_PRZAC_ANTITAMPER_H
