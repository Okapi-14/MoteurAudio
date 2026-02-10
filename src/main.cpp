#include <glfw3.h>
#include "AudioManager.hpp"
#include "InputManager.hpp"

// Le lien entre GLFW et ton InputManager
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    InputManager::handleKeyEvents(key, action);
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(800, 600, "Test Audio & Input", NULL, NULL);
    glfwSetKeyCallback(window, key_callback);

    AudioManager audio;
    audio.init();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (InputManager::isKeyPressed(GLFW_KEY_SPACE)) {
            // Attention : mets un fichier "test.wav" dans ton dossier build/
            audio.play2DSound("test.wav");
        }

        audio.update();
        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
}