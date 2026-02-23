#include "Core.hpp"

int main() {
    Core core;

    if (core.init(800, 600, "Moteur G5 - Core OpenGL (migration Vulkan en cours)")) {
        core.run();
    }

    core.cleanup();
    return 0;
}