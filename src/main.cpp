#include "Core.hpp"

int main() {
    Core core;

    if (core.init(800, 600, "Moteur G5 - Vulkan Project")) {
        core.run();
    }

    core.cleanup();
    return 0;
}