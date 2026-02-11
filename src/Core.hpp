#pragma once
#include <glfw3.h>
#include "AudioManager.hpp"
#include "InputManager.hpp"

class Core {
public:
    bool init(int width, int height, const char* title);
    void run();
    void cleanup();

    // Accesseur pour que les collègues puissent utiliser le son partout
    static AudioManager& getAudio() { return instance->audio; }

private:
    static Core* instance; // Pour le callback
    GLFWwindow* window = nullptr;
    AudioManager audio;

    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
};