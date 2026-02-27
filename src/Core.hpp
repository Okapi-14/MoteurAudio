#pragma once
#include <glfw3.h>
#include "AudioManager.hpp"

class Core {
public:
    bool init(int width, int height, const char* title);
    void run();
    void cleanup();

private:
    void renderUI();

    GLFWwindow* m_window = nullptr;
    AudioManager m_audio;
    float m_volume = 0.5f;
};