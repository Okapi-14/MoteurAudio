#define GLFW_INCLUDE_NONE
#include <glfw3.h>
#include <iostream>
#include "AudioManager.hpp"
#include "InputManager.hpp"

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    InputManager::handleKeyEvents(key, action);
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(800, 600, "Test Audio & Input", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwSetKeyCallback(window, key_callback);

    std::cout << "Moteur lance" << std::endl;

    AudioManager audio;
    audio.init();

    bool soundPlayed = false;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (InputManager::isKeyPressed(GLFW_KEY_SPACE)) {
            if (!soundPlayed) {
                audio.play2DSound("assets/sounds/test.wav");
                soundPlayed = true;
                std::cout << "Espace donc son" << std::endl;
            }
        }
        if (InputManager::isKeyPressed(GLFW_KEY_ESCAPE)){
            return 0;
        }
        else {
            soundPlayed = false;
        }

        audio.update();
        glfwSwapBuffers(window);
    }

    std::cout << "Fermeture du programme..." << std::endl;
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;

}