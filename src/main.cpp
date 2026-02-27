#include "Core.hpp"

int main() {
    Core engine;
    if (engine.init(1280, 720, "Moteur Audio G5 - Interface Unreal Style")) {
        engine.run();
    }
    engine.cleanup();
    return 0;
}