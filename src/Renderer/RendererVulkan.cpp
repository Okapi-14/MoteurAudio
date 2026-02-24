#include "Renderer/RendererVulkan.hpp"

bool RendererVulkan::initialize(GLFWwindow* window) {
    window_ = window;
    initialized_ = window_ != nullptr;
    return initialized_;
}

void RendererVulkan::beginFrame() {
    // Hook point for future renderer synchronization.
}

void RendererVulkan::endFrame() {
    // Hook point for future presentation logic.
}

void RendererVulkan::cleanup() {
    initialized_ = false;
    window_ = nullptr;
}
