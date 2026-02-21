#include "Renderer/VulkanRenderer.hpp"
#include "Window/GLFWWindow.hpp"

#include <iostream>
#include <stdexcept>

int main() {
	GLFWWindow win;
    VulkanRenderer renderer{ win };

    try {
        
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;

    return 0;
}