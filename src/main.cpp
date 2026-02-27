#include "Core.hpp"

int main() {
    Core engine;
    if (engine.init(1280, 720, "Fuji Engine")) {
        engine.run();
    }
    engine.cleanup();
    return 0;
}