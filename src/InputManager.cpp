#include "InputManager.hpp"

void InputManager::update(GLFWwindow* window) {
    previousKeyStates_ = currentKeyStates_;

    // Track only the keys needed by the editor for now.
    currentKeyStates_[GLFW_KEY_ESCAPE] = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
}

bool InputManager::isKeyPressed(int key) const {
    const bool wasDown = previousKeyStates_.contains(key) ? previousKeyStates_.at(key) : false;
    const bool isDown = currentKeyStates_.contains(key) ? currentKeyStates_.at(key) : false;
    return isDown && !wasDown;
}
