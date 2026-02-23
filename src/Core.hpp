#pragma once
#include <GLFW/glfw3.h>
#include "AudioManager.hpp"
#include "InputManager.hpp"

class Core {
public:
    bool init(int width, int height, const char* title);
    void run();
    void cleanup();

    static AudioManager& getAudio() { return instance->audio; }

private:
    static Core* instance;
    GLFWwindow* window = nullptr;
    AudioManager audio;
    bool imguiInitialized = false;

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
};
