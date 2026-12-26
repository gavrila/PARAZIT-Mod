#include <base/public.h>
#include <base/text/static.cpp.inc>
#include <game/cmd/help_rules.h>

int main() {
    using namespace parazit::help;
    std::vector<Entry> entries;
    for (int i = 0; i < 229; ++i) {
        char name[32];
        std::snprintf(name, sizeof(name), "funny%03d", i);
        entries.push_back({name, FunnyCommands});
    }
    const auto lines = FormatHelp(entries, FunnyCommands);
    text::Buffer buffer;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i) buffer << '\n';
        buffer << lines[i];
    }
    std::list<std::string> commands;
    buffer.toCommands("xpr", commands);
    if (commands.size() < 2 || commands.size() >= 64) return EXIT_FAILURE;
    std::string received;
    size_t index = 0;
    for (const auto& cmd : commands) {
        ++index;
        const bool last = index == commands.size();
        if (cmd.size() > 1022 || cmd.compare(0, 4, last ? "xpr " : "xpR ") != 0)
            return EXIT_FAILURE;
        unsigned char decoded[1024]{};
        int bytes = base64::decode(reinterpret_cast<const unsigned char*>(cmd.c_str() + 4),
                                   decoded, sizeof(decoded));
        if (bytes < 0) return EXIT_FAILURE;
        received.append(reinterpret_cast<const char*>(decoded), bytes);
    }
    if (received.size() != buffer.length ||
        std::memcmp(received.data(), buffer.data, buffer.length) != 0) return EXIT_FAILURE;
    text::Buffer reconstructed(reinterpret_cast<const uint8*>(received.data()), received.size());
    text::ETDevice console(76, 24, 2);
    std::list<std::string> output;
    console.format(reconstructed, output);
    std::string rendered;
    for (const auto& line : output) rendered += line;
    for (const auto& entry : entries) {
        if (rendered.find(entry.name) == std::string::npos) return EXIT_FAILURE;
    }
    if (rendered.find("Total available commands: 229") == std::string::npos ||
        rendered.find("--page") != std::string::npos) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
