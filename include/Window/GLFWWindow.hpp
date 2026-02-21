#pragma once
#include "Window.hpp"
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

class GLFWWindow : public Window
{
public:
	GLFWWindow();

	void* GetNativeHandle() override;

	std::vector<const char*> GetRequiredExtensions() override;

	void cleanUp() override;
private:
	GLFWwindow* window = nullptr;
};
