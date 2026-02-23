#include "InputManager.hpp"
#include <GLFW/glfw3.h>

std::map<int, bool> InputManager::keyStates;

void InputManager::handleKeyEvents(int key, int action) {
    if (key < 0) {
        return;
    }

    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        keyStates[key] = true;
    }
    else if (action == GLFW_RELEASE) {
        keyStates[key] = false;
    }
}

bool InputManager::isKeyPressed(int key) {
    auto it = keyStates.find(key);
    if (it != keyStates.end()) {
        return it->second;
    }
    return false;
}
