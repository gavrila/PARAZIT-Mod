// Native smoke probe launched by the Python mock-server test or manual GGUF test.
#include "../src/game/parazit_ai_http.h"
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    using namespace parazit::ai;
    if (argc < 3 || argc > 5) return 2;
    Request request;
    request.recipient = {1, 0, 1};
    request.prompt = "Say in English that you need a medic. One short sentence.";
    request.maxTokens = 24;
    const std::string mode = argc >= 4 ? argv[3] : "";
    if (mode == "select" || mode == "ollama" || mode == "ollama-chat") {
        if (mode != "ollama-chat") {
            request.selectionOnly = true;
            request.maxTokens = 4;
            request.prompt = "Select A for medic, B for engineer. Who revives teammates?";
        } else {
            request.selectionOnly = false;
            request.maxTokens = 24;
            request.prompt = "Tell me a joke";
        }
    }
    std::atomic<bool> cancelled{false};
    std::string output;
    const std::string model = argc == 5 ? argv[4] : "test-model";
    const bool success = (mode == "ollama" || mode == "ollama-chat")
        ? LocalOllamaCompletion(std::stoi(argv[1]), model, request,
              Clock::now() + std::chrono::milliseconds(std::stoi(argv[2])), cancelled, output)
        : LocalCompletion(std::stoi(argv[1]), request,
              Clock::now() + std::chrono::milliseconds(std::stoi(argv[2])), cancelled, output);
    if (!success || DisplayText(output).empty()) return 1;
    std::cout << DisplayText(output) << '\n';
    return 0;
}
