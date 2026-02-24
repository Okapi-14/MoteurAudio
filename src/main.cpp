#include "Core.hpp"

int main() {
    Core core;
    if (!core.initialize()) {
        return 1;
    }

    core.run();
    core.cleanup();
    return 0;
}
