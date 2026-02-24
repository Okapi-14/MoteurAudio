#pragma once

class GLFWwindow;

class RendererVulkan {
public:
    bool initialize(GLFWwindow* window);
    void beginFrame();
    void endFrame();
    void cleanup();

private:
    GLFWwindow* window_ = nullptr;
    bool initialized_ = false;
};
