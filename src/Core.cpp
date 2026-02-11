#include "Core.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>

Core* Core::instance = nullptr;

bool Core::init(int width, int height, const char* title) {
    if (!glfwInit()) return false;
    instance = this;

    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) return false;

    glfwSetKeyCallback(window, key_callback);
    audio.init();

    return true;
}

void Core::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    InputManager::handleKeyEvents(key, action);
}

void Core::run() {
    bool soundPlayed = false;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // --- SECTION TEST (A remplacer par la logique de jeu plus tard) ---
        if (InputManager::isKeyPressed(GLFW_KEY_SPACE)) {
            if (!soundPlayed) {
                audio.play2DSound("assets/sounds/test.wav");
                soundPlayed = true;
                std::cout << "Lecture du son via Engine!" << std::endl;
            }
        }
        else {
            soundPlayed = false;
        }
        // -----------------------------------------------------------------

        audio.update();
        glfwSwapBuffers(window);
    }
}

void Core::cleanup() {
    glfwDestroyWindow(window);
    glfwTerminate();
}