#include "Window/GLFWWindow.hpp"


constexpr uint32_t WIDTH = 800;
constexpr uint32_t HEIGHT = 600;

GLFWWindow::GLFWWindow()
{
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan Test", nullptr, nullptr);
}

void* GLFWWindow::GetNativeHandle()
{
	return window;
}

std::vector<const char*> GLFWWindow::GetRequiredExtensions()
{
    uint32_t windowExtensionCount = 0;
    auto windowExtensions = glfwGetRequiredInstanceExtensions(&windowExtensionCount);

    return std::vector(windowExtensions, windowExtensions + windowExtensionCount);
}

void GLFWWindow::cleanUp()
{
    glfwDestroyWindow(window);
	glfwTerminate();
}
