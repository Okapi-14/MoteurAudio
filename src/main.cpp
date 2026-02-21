#include "Core.hpp"

int main() {
    Core core;
    if (!core.init(1280, 720, "MoteurAudio - Vulkan")) {
        core.cleanup();
        return 1;
    }

    core.run();
    core.cleanup();
    return 0;
}
