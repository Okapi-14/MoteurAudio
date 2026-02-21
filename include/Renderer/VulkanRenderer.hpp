#pragma once
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan_raii.hpp>

#include "Window/GLFWWindow.hpp"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

// to do : separate window management from Renderer
// add general renderer class as a parent to this class for abstraction
class VulkanRenderer {
public:
    VulkanRenderer(Window& win);

private:
    Window& window;
    vk::raii::Context  context;
    vk::raii::Instance instance = nullptr;
    vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
    vk::raii::SurfaceKHR surface = nullptr;
    vk::raii::PhysicalDevice physicalDevice = nullptr;
    std::vector<const char*> deviceExtensions = { vk::KHRSwapchainExtensionName };
    vk::raii::Device device = nullptr;
    vk::raii::Queue graphicsQueue = nullptr;

    void initVulkan();

    void createInstance();
    void pickPhysicalDevice();
    void createLogicalDevice();
    
    std::vector<const char*> getRequiredExtensions();
    uint32_t findQueueFamilies(vk::raii::PhysicalDevice physicalDevice);

    void setupDebugMessenger();
    static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity, vk::DebugUtilsMessageTypeFlagsEXT type, const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData, void*);
};